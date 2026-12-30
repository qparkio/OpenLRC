#include "GameStaticScene.h"
#include "GameShaderMeshPackingBindings.h"
#include <algorithm>
#include <memory>
#include <string>
#include <vector>

namespace lrc::game {
namespace {
using namespace dagor_native::shaders;
constexpr std::uint32_t signature = 0x1a474144u;

struct Chunk {
    foundation::ByteInput& input;
    std::uint32_t remaining;
    void read(void* data, std::uint32_t bytes) {
        if (bytes > remaining) throw foundation::StreamError("Truncated DAG field");
        if (bytes) input.Read(data, static_cast<std::int32_t>(bytes));
        remaining -= bytes;
    }
    template<class T> T take() {
        T result;
        read(&result, sizeof result);
        return result;
    }
    std::string text() {
        std::string value(remaining, '\0');
        read(value.data(), remaining);
        return value;
    }
    template<class Callback> void visit(Callback callback) {
        while (remaining) {
            const auto length = take<std::uint32_t>() & 0x3fffffffu;
            if (length < 4 || length > remaining) throw foundation::StreamError("Invalid DAG block");
            Chunk part{input, length};
            remaining -= length;
            const auto tag = part.take<std::uint32_t>();
            callback(tag, part);
            // A static scene only needs topology, poses and placement metadata.
            // Skip animation, UV, material and unknown extension payloads.
            std::uint8_t buffer[4096];
            while (part.remaining)
                part.read(buffer, (std::min)(part.remaining, static_cast<std::uint32_t>(sizeof buffer)));
        }
    }
};

std::uint8_t __fastcall isMesh(NativeGameSectorObject*, void*, std::uint32_t id) {
    return id == 2;
}
const NativeGameSectorObjectMethods meshMethods{
    nullptr, 0, reinterpret_cast<decltype(NativeGameSectorObjectMethods::isClass)>(&isMesh), 0
};

template<class T> void borrow(ScoreNativeTable<T>& view, std::vector<T>& source) {
    view.count = view.capacity = static_cast<std::int32_t>(source.size());
    view.entries = source.empty() ? nullptr : source.data();
}

struct Mesh {
    NativeGameMeshPacking data{};
    NativeGameSectorObject object{&meshMethods, reinterpret_cast<NativeGameSectorGeometry*>(&data)};
    std::vector<ShaderMeshPoint3> vertices;
    std::vector<ShaderMeshInputFace> faces;

    template<class Index> void load(Chunk& chunk) {
        const auto vertexCount = chunk.take<Index>();
        if (vertexCount > chunk.remaining / sizeof(ShaderMeshPoint3))
            throw foundation::StreamError("Invalid DAG vertex count");
        vertices.resize(vertexCount);
        chunk.read(vertices.data(), vertexCount * sizeof(ShaderMeshPoint3));
        const auto faceCount = chunk.take<Index>();
        if (faceCount > chunk.remaining / (3 * sizeof(Index) + 6))
            throw foundation::StreamError("Invalid DAG face count");
        faces.resize(faceCount);
        for (auto& face : faces) {
            for (auto& corner : face.vertices) {
                corner = chunk.take<Index>();
                if (corner >= vertexCount) throw foundation::StreamError("Invalid DAG corner");
            }
            face.unattributed0c = chunk.take<std::uint32_t>();
            face.material = chunk.take<std::uint16_t>();
        }
        borrow(data.vertices, vertices);
        borrow(data.faces, faces);
    }
};
static_assert(sizeof(ShaderMeshPoint3) == sizeof(NativeScoreVector));
static_assert(offsetof(NativeGameMeshPacking, faces) == 0x10);

struct SceneNode : NativeGameSectorNode {
    std::string label, properties;
    std::unique_ptr<Mesh> mesh;
    std::vector<std::unique_ptr<SceneNode>> owned;
    std::vector<NativeGameSectorNode*> references;

    explicit SceneNode(SceneNode* owner) : NativeGameSectorNode{} {
        parent = owner;
        identifier = sceneRowsIndex = -1;
        local.columns[0] = local.columns[4] = local.columns[8] = 1;
    }
    void load(Chunk& chunk, int depth) {
        if (depth > 128) throw foundation::StreamError("DAG nesting limit");
        int expected = -1;
        chunk.visit([&](std::uint32_t tag, Chunk& field) {
            switch (tag) {
            case 1:
                local = field.take<NativeScoreTransform>();
                break;
            case 2:
                identifier = field.take<std::uint16_t>();
                expected = field.take<std::uint16_t>();
                field.take<std::uint32_t>(); // file flags are separate from world transform validity
                label = field.text();
                name = label.c_str();
                break;
            case 3:
                properties = field.text();
                script = properties.data();
                break;
            case 4:
                field.visit([&](std::uint32_t kind, Chunk& geometry) {
                    if (kind != 1 && kind != 2) return;
                    mesh = std::make_unique<Mesh>();
                    if (kind == 1) mesh->load<std::uint16_t>(geometry);
                    else mesh->load<std::uint32_t>(geometry);
                    object = &mesh->object;
                });
                break;
            case 7:
                field.visit([&](std::uint32_t kind, Chunk& child) {
                    if (kind != 1) return;
                    auto node = std::make_unique<SceneNode>(this);
                    node->load(child, depth + 1);
                    references.push_back(node.get());
                    owned.push_back(std::move(node));
                });
                break;
            }
        });
        borrow(children, references);
        if (expected >= 0 && children.count != expected)
            throw foundation::StreamError("Invalid DAG child count");
    }
};
}

NativeGameSectorNode* ReadStaticScene(foundation::ByteInput& input, std::int32_t size) {
    if (size < 12) throw foundation::StreamError("Missing DAG header");
    Chunk file{input, static_cast<std::uint32_t>(size)};
    if (file.take<std::uint32_t>() != signature) throw foundation::StreamError("Wrong DAG signature");
    std::unique_ptr<SceneNode> root;
    file.visit([&](std::uint32_t type, Chunk& body) {
        if (type != signature) return;
        body.visit([&](std::uint32_t tag, Chunk& data) {
            if (tag != 1) return;
            if (root) throw foundation::StreamError("Multiple DAG roots");
            root = std::make_unique<SceneNode>(nullptr);
            root->load(data, 0);
        });
    });
    if (!root) throw foundation::StreamError("Missing DAG root");
    return root.release();
}

void ReleaseStaticScene(NativeGameSectorNode* root) noexcept {
    delete static_cast<SceneNode*>(root);
}
}
