#include "GameDagSceneData.h"
#include "GameShaderMeshPackingBindings.h"
#include <algorithm>
#include <memory>
#include <string>
#include <vector>

namespace lrc::game {
namespace {
using namespace dagor_native::shaders;
using namespace dag_scene;
constexpr std::uint32_t signature = 0x1a474144u;

std::uint8_t __fastcall isMesh(NativeGameSectorObject*, void*, std::uint32_t id) {
    return id == 2;
}
const NativeGameSectorObjectMethods meshMethods{
    nullptr, 0, reinterpret_cast<decltype(NativeGameSectorObjectMethods::isClass)>(&isMesh), 0
};

struct Mesh {
    NativeGameMeshPacking data{};
    NativeGameSectorObject object{&meshMethods, reinterpret_cast<NativeGameSectorGeometry*>(&data)};
    std::vector<ShaderMeshPoint3> vertices;
    std::vector<ShaderMeshInputFace> faces;

    std::array<std::vector<ShaderMeshTexCoord>, 10> uv;
    std::array<std::vector<ShaderMeshFaceCorners>, 11> corners;
    std::vector<std::array<float, 4>> colors;
    std::vector<std::uint8_t> flags;
    std::vector<ShaderMeshPoint3> normals;
    std::vector<ShaderMeshFaceCorners> normalFaces;

    template<class Index> void readCorners(Chunk& chunk, std::uint32_t count,
                                            std::vector<ShaderMeshFaceCorners>& output) {
        if (faces.size() > chunk.remaining / (3 * sizeof(Index)))
            throw StreamError("Truncated DAG face mapping");
        output.resize(faces.size());
        for (auto& triplet : output) {
            for (auto& corner : triplet.words) {
                const auto index = chunk.take<Index>();
                if (index >= count) throw StreamError("Invalid DAG mapping corner");
                corner = static_cast<std::int32_t>(index);
            }
        }
    }

    template<class Index> void readMappings(Chunk& chunk) {
        const auto channels = chunk.take<std::uint8_t>();
        for (unsigned i = 0; i < channels; ++i) {
            const auto count = chunk.take<Index>();
            const auto dimension = chunk.take<std::uint8_t>();
            const auto id = chunk.take<std::uint8_t>();
            if (!dimension || count > chunk.remaining / (dimension * sizeof(float)))
                throw StreamError("Invalid DAG mapping dimensions");
            if (id >= corners.size()) {
                chunk.skip(count * dimension * sizeof(float));
                chunk.skip(faces.size() * 3 * sizeof(Index));
                continue;
            }
            if (id == 0) {
                colors.resize(count);
                for (auto& color : colors) {
                    const auto n = (std::min)(4, int(dimension));
                    color = {0, 0, 0, 1};
                    chunk.read(color.data(), n * sizeof(float));
                    chunk.skip((dimension - n) * sizeof(float));
                }
                borrow(data.colors, colors);
            } else {
                auto& coordinates = uv[id - 1];
                coordinates.resize(count);
                for (auto& coord : coordinates) {
                    coord.u = chunk.take<float>();
                    coord.v = dimension == 1 ? 0 : 1 - chunk.take<float>();
                    if (dimension > 2) chunk.skip((dimension - 2) * sizeof(float));
                }
                borrow(data.texCoords[id - 1], coordinates);
            }
            readCorners<Index>(chunk, count, corners[id]);
            if (id) borrow(data.texCorners[id - 1], corners[id]);
            else borrow(data.normalCorners, corners[0]); // color-face table at +0x170
        }
    }

    void readAttribute(std::uint32_t kind, Chunk& chunk) {
        if (kind == 6) {
            if (chunk.remaining != faces.size()) throw StreamError("Invalid DAG face flags");
            flags.resize(chunk.remaining);
            chunk.read(flags.data(), chunk.remaining);
            borrow(data.faceFlags, flags);
        } else if (kind == 7) {
            const auto count = chunk.take<std::uint32_t>();
            if (!count) return;
            if (count > chunk.remaining / sizeof(ShaderMeshPoint3))
                throw StreamError("Truncated DAG normals");
            normals.resize(count);
            chunk.read(normals.data(), count * sizeof(ShaderMeshPoint3));
            readCorners<std::uint32_t>(chunk, count, normalFaces);
            borrow(data.groupNormals, normals);
            borrow(data.groupCorners, normalFaces);
        }
    }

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
        if (chunk.remaining) readMappings<Index>(chunk);
    }
};
static_assert(sizeof(ShaderMeshPoint3) == sizeof(NativeScoreVector));
static_assert(offsetof(NativeGameMeshPacking, faces) == 0x10);

struct SceneNode : NativeGameSectorNode {
    std::unique_ptr<Document> document; // root only
    std::string label, properties;
    std::unique_ptr<Mesh> mesh;
    std::unique_ptr<Animation> tracks;
    std::vector<std::uint16_t> materialIds;
    std::vector<NativeGameMaterialSource*> sources;
    std::unique_ptr<NativeGameMaterialGroup> group;
    std::vector<std::unique_ptr<SceneNode>> owned;
    std::vector<NativeGameSectorNode*> references;

    explicit SceneNode(SceneNode* owner) : NativeGameSectorNode{} {
        parent = owner;
        identifier = sceneRowsIndex = -1;
        local.columns[0] = local.columns[4] = local.columns[8] = 1;
    }

    void readNotes(Chunk& field) {
        const auto index = field.take<std::uint16_t>();
        sceneRowsIndex = index == 0xffff ? -1 : index;
    }

    void load(Chunk& chunk, int depth, StaticSceneOptions options) {
        if (depth > 128) throw StreamError("DAG nesting limit");
        int expected = -1;
        chunk.visit([&](std::uint32_t tag, Chunk& field) {
            switch (tag) {
            case 1:
                local = field.take<NativeScoreTransform>();
                break;
            case 2:
                identifier = field.take<std::uint16_t>();
                expected = field.take<std::uint16_t>();
                flags = (field.take<std::uint32_t>() & 7u) << 1;
                label = field.text(field.remaining);
                name = label.c_str();
                break;
            case 3:
                properties = field.text(field.remaining);
                script = properties.data();
                break;
            case 4:
                field.visit([&](std::uint32_t kind, Chunk& geometry) {
                    if (kind == 1 || kind == 2) {
                        mesh = std::make_unique<Mesh>();
                        if (kind == 1) mesh->load<std::uint16_t>(geometry);
                        else mesh->load<std::uint32_t>(geometry);
                        object = &mesh->object;
                    } else if (mesh) mesh->readAttribute(kind, geometry);
                });
                break;
            case 5:
                if (options.skipMaterials) break;
                if (field.remaining % 2) throw StreamError("Invalid DAG material list");
                materialIds.resize(field.remaining / 2);
                field.read(materialIds.data(), field.remaining);
                break;
            case 6:
                readNotes(field);
                tracks = std::make_unique<Animation>();
                tracks->load(field);
                animation = &tracks->links;
                break;
            case 7:
                field.visit([&](std::uint32_t kind, Chunk& child) {
                    if (kind != 1) return;
                    auto node = std::make_unique<SceneNode>(this);
                    node->load(child, depth + 1, options);
                    references.push_back(node.get());
                    owned.push_back(std::move(node));
                });
                break;
            case 8:
                readNotes(field);
                break;
            }
        });
        if (tracks) tracks->base = local;
        borrow(children, references);
        if (expected >= 0 && children.count != expected)
            throw StreamError("Invalid DAG child count");
    }

    void bind(const Document& file) {
        if (sceneRowsIndex >= int(file.notes.size())) throw StreamError("Invalid DAG note track index");
        for (const auto index : materialIds) {
            if (index != 0xffff && index >= file.materials.size())
                throw StreamError("Invalid DAG node material");
            sources.push_back(index == 0xffff ? nullptr : file.materials[index].get());
        }
        if (sources.size() == 1) material = sources.front();
        if (sources.size() > 1) {
            group = std::make_unique<NativeGameMaterialGroup>();
            ConstructGameMaterialGroup(group.get());
            borrow(group->sources, sources);
            material = reinterpret_cast<NativeGameMaterialSource*>(group.get());
        }
        for (auto& child : owned) child->bind(file);
    }

    void sample(std::int32_t tick) {
        flags &= ~1u;
        if (tracks) tracks->sample(local, tick);
        for (auto& child : owned) child->sample(tick);
    }
};
}

NativeGameSectorNode* ReadStaticScene(foundation::ByteInput& input, std::int32_t size,
                                      StaticSceneOptions options) {
    if (size < 12) throw foundation::StreamError("Missing DAG header");
    Chunk file{input, static_cast<std::uint32_t>(size)};
    if (file.take<std::uint32_t>() != signature) throw foundation::StreamError("Wrong DAG signature");
    auto document = std::make_unique<Document>();
    std::unique_ptr<SceneNode> root;
    file.visit([&](std::uint32_t type, Chunk& body) {
        if (type != signature) return;
        body.visit([&](std::uint32_t tag, Chunk& data) {
            if (tag != 1) {
                document->load(tag, data, options);
                return;
            }
            if (root) throw foundation::StreamError("Multiple DAG roots");
            root = std::make_unique<SceneNode>(nullptr);
            root->load(data, 0, options);
        });
    });
    if (!root) throw foundation::StreamError("Missing DAG root");
    root->bind(*document);
    document->resolve(options);
    root->document = std::move(document);
    root->sample(0);
    return root.release();
}

void ReleaseStaticScene(NativeGameSectorNode* root) noexcept {
    delete static_cast<SceneNode*>(root);
}

void ReplaceStaticScene(NativeGameSectorTree& tree, NativeGameSectorNode* root) noexcept {
    if (tree.root != root) ReleaseStaticScene(tree.root);
    tree.root = root;
    tree.nameIds = {};
    tree.sceneRows = {};
    if (root) {
        auto& data = *static_cast<SceneNode*>(root)->document;
        borrow(tree.nameIds, data.labelIds);
        borrow(tree.sceneRows, data.rowPointers);
    }
}

const char* StaticSceneKeyLabel(const NativeGameSectorNode* root, int id) noexcept {
    const auto* node = static_cast<const SceneNode*>(root);
    if (!node || !node->document || unsigned(id) >= node->document->labels.size()) return nullptr;
    return node->document->labels[id].c_str();
}
const char* StaticSceneTextureName(const NativeGameSectorNode* root, int index) noexcept {
    const auto* node = static_cast<const SceneNode*>(root);
    if (!node || !node->document || unsigned(index) >= node->document->textures.size()) return nullptr;
    return node->document->textures[index].c_str();
}

void SampleStaticScene(NativeGameSectorNode* root, std::int32_t time) {
    if (!root) return;
    static_cast<SceneNode*>(root)->sample(time);
    UpdateGameSectorTree(root);
}
}
