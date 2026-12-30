#pragma once
#include "integration/GameFoundationBridge.h"
#include "RaceMeshStreams.h"
#include <cmath>

namespace {
namespace mesh {
struct Face {
    int vertices[3];
    Word smoothing;
    unsigned short material, flags;
};
struct TexCoord { float u, v; };
struct Color { float rgba[4]; };
struct Corners { int index[3]; };
struct Channel {
    Table<Corners> corners;
    Table<Byte> values;
    Byte type, stride, usage, index;
};
struct InputMesh {
    Table<NativeScoreVector> positions;
    Table<Face> faces;
    Table<TexCoord> texCoords[10];
    Table<Corners> texCorners[10];
    Table<Color> colors;
    Table<Corners> colorCorners;
    Table<int> faceWords, groupOffsets;
    Table<Corners> groupCorners;
    Table<NativeScoreVector> faceNormals, groupNormals;
    Table<Byte> faceFlags;
    Table<Channel> channels;
};
static_assert(sizeof(Face) == 20 && sizeof(Channel) == 36);
static_assert(offsetof(InputMesh, texCorners) == 0xc0 && offsetof(InputMesh, channels) == 0x1e0);

struct Influence {
    float weight[4];
    Byte bones[4];
    int count;
    int binding;
};
static_assert(sizeof(Influence) == 28);
int __fastcall addInfluences(BoneBinding* palette, void*, const Influence* input, Byte commit) {
    auto& ids = palette->ids;
    int added = 0;
    for (int i = 0; i < input->count; ++i) {
        const auto id = input->bones[i];
        bool found = false;
        for (int j = 0; j < ids.count; ++j) found |= ids.entries[j] == id;
        if (found) continue;
        // A dry run counts each absent bone once without mutating the palette.
        if (commit) ids.append(id);
        else {
            for (int j = 0; j < i; ++j) found |= input->bones[j] == id;
            if (found) continue;
        }
        ++added;
    }
    return added;
}

bool equalAttribute(const TexCoord& a, const TexCoord& b) {
    return a.u == b.u && a.v == b.v;
}
bool equalAttribute(const Color& a, const Color& b) {
    for (int i = 0; i < 4; ++i) if (a.rgba[i] != b.rgba[i]) return false;
    return true;
}

template<class T>
void compactChannel(Table<T>& values, Table<Corners>& faces, std::vector<int>& remap) {
    if (!values.count) return;
    remap.assign(values.count, -1);
    for (int i = 0; i < faces.count; ++i) {
        for (int index : faces.entries[i].index) {
            if (index < 0 || index >= values.count) throw std::out_of_range("Mesh corner index");
            remap[index] = 0;
        }
    }
    int used = 0;
    for (int i = 0; i < values.count; ++i) {
        if (remap[i] < 0) continue;
        // Identical normals may belong to distinct smoothing groups.
        int target = used;
        if constexpr (!std::is_same_v<T, NativeScoreVector>) {
            for (int j = 0; j < used; ++j) {
                if (equalAttribute(values.entries[i], values.entries[j])) {
                    target = j;
                    break;
                }
            }
        }
        remap[i] = target;
        if (target == used) {
            if (used != i) values.entries[used] = values.entries[i];
            ++used;
        }
    }
    if (used == values.count) return;
    values.count = used;
    auto* heap = values.allocator;
    heap->methods->shrink(heap, values.entries, used * sizeof(T));
    values.capacity = heap->methods->blockSize(heap, values.entries) / sizeof(T);
    for (int i = 0; i < faces.count; ++i)
        for (auto& index : faces.entries[i].index) index = remap[index];
}

int __fastcall compactMeshChannels(InputMesh* input) {
    try {
        std::vector<int> remap;
        for (int i = 0; i < 10; ++i) compactChannel(input->texCoords[i], input->texCorners[i], remap);
        compactChannel(input->colors, input->colorCorners, remap);
        compactChannel(input->groupNormals, input->groupCorners, remap);
        return 1;
    } catch (const std::bad_alloc&) {
        return 0;
    } catch (const std::out_of_range&) {
        return 0;
    }
}

// One tangent per triangle. Mirror the U axis when the UV basis has
// opposite handedness to the face normal.
NativeScoreVector faceTangent(const NativeScoreVector& normal,
        const NativeScoreVector& a, const NativeScoreVector& b, const NativeScoreVector& c,
        const TexCoord& uv0, const TexCoord& uv1, const TexCoord& uv2) {
    const double du = double(uv1.u) - uv0.u, dv = double(uv1.v) - uv0.v;
    const double eu = double(uv2.u) - uv0.u, ev = double(uv2.v) - uv0.v;
    const double determinant = du*ev - dv*eu;
    struct Axis {
        double x, y, z;
        void normalize() {
            x = float(x);
            y = float(y);
            const double length = std::sqrt(x*x + y*y + z*z);
            if (!(length > 0)) { x = y = z = 0; return; }
            x /= length;
            y /= length;
            z /= length;
        }
    };
    const Axis ab{double(b.x)-a.x, double(b.y)-a.y, double(b.z)-a.z};
    const Axis ac{double(c.x)-a.x, double(c.y)-a.y, double(c.z)-a.z};
    Axis tangent{-(dv*ac.x-ev*ab.x)/determinant, -(dv*ac.y-ev*ab.y)/determinant,
                 -(dv*ac.z-ev*ab.z)/determinant};
    Axis bitangent{-(ab.x*eu-du*ac.x)/determinant, -(ab.y*eu-du*ac.y)/determinant,
                   -(ab.z*eu-du*ac.z)/determinant};
    tangent.normalize();
    bitangent.normalize();
    const double orientation = (tangent.y*bitangent.z - tangent.z*bitangent.y)*normal.x +
                               (tangent.z*bitangent.x - tangent.x*bitangent.z)*normal.y +
                               (tangent.x*bitangent.y - tangent.y*bitangent.x)*normal.z;
    if (!(orientation >= 0)) return {float(-tangent.x), float(-tangent.y), float(-tangent.z)};
    return {float(tangent.x), float(tangent.y), float(tangent.z)};
}

int createChannel(InputMesh& input, int type, int usage, int index) {
    static_assert(sizeof(InputMesh) == sizeof(lrc::game::NativeGameMeshPacking));
    return lrc::game::CreateGameMeshChannel(reinterpret_cast<lrc::game::NativeGameMeshPacking&>(input),
                                            type, usage, index);
}

void resizeChannel(Channel& channel, int samples, int faces) {
    if (!lrc::game::ResizeGameMeshChannel(reinterpret_cast<lrc::game::NativeGameMeshExtraChannel&>(channel),
                                          samples, channel.type)) throw std::bad_alloc();
    resizeRows(channel.corners, faces);
}

int __fastcall buildFaceTangents(InputMesh* mesh, void*, int usage, int index) {
    for (int i = 0; i < mesh->channels.count; ++i) {
        const auto& channel = mesh->channels.entries[i];
        if (channel.usage == usage && channel.index == index) return 0;
    }
    const int id = createChannel(*mesh, 3, usage, index);
    if (id < 0) return 0;
    auto& channel = mesh->channels.entries[id];
    const int count = mesh->faces.count;
    resizeChannel(channel, count*3, count);
    if (count != mesh->texCorners[0].count) {
        auto& diagnostics = lrc::game::GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext(raceText_prog_engine_core_mesh_cpp, 0x415);
        diagnostics.FatalWithShutdown(raceText_No_texture_channel_or_not_enough_face_in_texture_c);
        return 0;
    }
    const auto* positions = mesh->positions.entries;
    const auto* coords = mesh->texCoords[0].entries;
    auto* values = reinterpret_cast<NativeScoreVector*>(channel.values.entries);
    for (int i = 0; i < count; ++i) {
        const auto* v = mesh->faces.entries[i].vertices;
        const auto* t = mesh->texCorners[0].entries[i].index;
        const auto tangent = faceTangent(mesh->faceNormals.entries[i], positions[v[0]], positions[v[1]],
                                         positions[v[2]], coords[t[0]], coords[t[1]], coords[t[2]]);
        for (int j = 0; j < 3; ++j) {
            channel.corners.entries[i].index[j] = 3*i+j;
            values[3*i+j] = tangent;
        }
    }
    return 1;
}
} // namespace mesh
using mesh::addInfluences;
using mesh::compactMeshChannels;
using mesh::buildFaceTangents;
}
