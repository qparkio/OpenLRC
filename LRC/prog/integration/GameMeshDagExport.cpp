#include "GameMeshDagExport.h"
#include <cstdio>
#include <cstring>
#include <stdexcept>
#include <vector>

namespace lrc::game {
namespace {
// A portal dump is a single mesh under the root node. All lengths exclude
// the length field itself and include the 4-byte block type.
class DagStream {
    std::vector<unsigned char> bytes;
public:
    void append(const void* data, std::size_t size) {
        if (!size) return;
        if (!data || size > 0x3fffffffu - bytes.size())
            throw std::length_error("Invalid DAG block");
        auto first = static_cast<const unsigned char*>(data);
        bytes.insert(bytes.end(), first, first + size);
    }
    template<class T> void put(T value) { append(&value, sizeof(value)); }
    template<class Action> void block(std::uint32_t tag, Action writeContent) {
        const auto start = bytes.size();
        put<std::uint32_t>(0);
        put(tag);
        writeContent();
        const auto length = static_cast<std::uint32_t>(bytes.size() - start - 4);
        std::memcpy(bytes.data() + start, &length, sizeof(length));
    }
    bool save(const char* path) const {
        std::FILE* out = nullptr;
        if (fopen_s(&out, path, "wb") || !out) return false;
        const bool complete = std::fwrite(bytes.data(), 1, bytes.size(), out) == bytes.size();
        return std::fclose(out) == 0 && complete;
    }
};

void writeGeometry(DagStream& stream, const NativeGameMeshPacking& mesh) {
    const auto& vertices = mesh.vertices;
    const auto& faces = mesh.faces;
    if (vertices.count < 0 || faces.count < 0 || (faces.count && !faces.entries))
        throw std::invalid_argument("Missing DAG geometry");
    stream.put(vertices.count);
    for (int v = 0; v < vertices.count; ++v) stream.put(vertices.entries[v]);
    stream.put(faces.count);
    for (int i = 0; i < faces.count; ++i) {
        const auto& face = faces.entries[i];
        for (auto index : face.vertices) {
            if (index >= static_cast<unsigned>(vertices.count)) throw std::out_of_range("DAG vertex");
            stream.put(index);
        }
        stream.put(face.unattributed0c); // smoothing mask
        stream.put(face.material);
    }
    std::uint8_t channelCount = 0;
    for (const auto& channel : mesh.texCoords) {
        if (channel.count > 0) ++channelCount;
    }
    stream.put(channelCount);
    for (int ch = 0; ch < 10; ++ch) {
        const auto& uv = mesh.texCoords[ch];
        if (uv.count <= 0) continue;
        const auto& corners = mesh.texCorners[ch];
        if (!uv.entries || corners.count != faces.count || (faces.count && !corners.entries))
            throw std::invalid_argument("Incomplete DAG mapping");
        stream.put(uv.count);
        stream.put<std::uint8_t>(2);
        stream.put<std::uint8_t>(ch + 1);
        for (int v = 0; v < uv.count; ++v) {
            stream.put(uv.entries[v].u);
            stream.put(1.0f - uv.entries[v].v);
        }
        for (int f = 0; f < faces.count; ++f) {
            for (auto index : corners.entries[f].words) {
                if (index < 0 || index >= uv.count) throw std::out_of_range("DAG UV");
                stream.put(index);
            }
        }
    }
}
}

std::uint32_t __fastcall ExportGameMeshDag(const char* filename, NativeGameMeshPacking* mesh,
    const dagor_native::shaders::ShaderAffineMatrix* transform, const char* nodeName) {
    if (!filename || !*filename || !mesh || (mesh->vertices.count && !mesh->vertices.entries)) return 0;
    try {
        constexpr std::uint32_t signature = 0x1a474144u;
        DagStream stream;
        stream.put(signature);
        stream.block(signature, [&] {
            stream.block(1, [&] { // root
                stream.block(2, [&] {
                    stream.put<std::uint16_t>(0);
                    stream.put<std::uint16_t>(1);
                    stream.put<std::uint32_t>(0);
                });
                stream.block(7, [&] { // children
                    stream.block(1, [&] {
                        stream.block(1, [&] {
                            for (int row = 0; row < 4; ++row)
                                for (int col = 0; col < 3; ++col)
                                    stream.put(transform ? transform->value[3 * row + col] :
                                        (row == col ? 1.0f : 0.0f));
                        });
                        stream.block(2, [&] {
                            stream.put<std::uint16_t>(1);
                            stream.put<std::uint16_t>(0);
                            stream.put<std::uint32_t>(1);
                            if (nodeName) stream.append(nodeName, std::strlen(nodeName));
                        });
                        stream.block(4, [&] {
                            stream.block(2, [&] { writeGeometry(stream, *mesh); }); // 32-bit indices
                        });
                    });
                });
            });
            stream.block(0, [] {});
        });
        return stream.save(filename) ? 1u : 0u;
    } catch (const std::exception&) {
        return 0;
    }
}
}
