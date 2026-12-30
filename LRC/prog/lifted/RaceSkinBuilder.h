#pragma once
#include "RaceMeshChannels.h"
#include "RaceModelReader.h"
#include "integration/GameShaderMeshPackingBindings.h"
#include "integration/GameShaderMaterialBridge.h"
#include "game/GamePlayerActors.h"
#include <array>
#include <memory>
#include <vector>

namespace {
namespace mesh {
namespace skinning {
using Material = lrc::game::NativeGameShaderMaterial;
using PackedMesh = lrc::game::NativeGameMeshPacking;
struct BoneNode {
    Byte prefix[0x88];
    const char* name;
};
struct Skeleton {
    Table<BoneNode*> nodes;
    Table<NativeScoreTransform> bind;
    Table<Word> reserved;
    Table<float> weights; // bone-major
};
static_assert(sizeof(InputMesh) == sizeof(PackedMesh) && offsetof(Skeleton, weights) == 0x30);

Influence selectWeights(const float* weights, int bones, int vertices, int limit, int repeat) {
    Influence result{};
    double total = 0;
    for (int slot = 0; slot < 4 && (limit <= 0 || slot < limit); ++slot) {
        float maximum = 0;
        int best = -1;
        for (int i = 0; i < bones; ++i) {
            const float weight = weights[i*vertices];
            if (weight <= maximum) continue;
            bool selected = false;
            for (int j = 0; j < slot; ++j) selected |= result.bones[j] == i;
            if (!selected) {
                best = i;
                maximum = weight;
            }
        }
        if (best < 0) break;
        result.bones[slot] = Byte(best);
        result.weight[slot] = maximum;
        total += maximum;
        ++result.count;
    }
    if (repeat > 0) {
        result.count = repeat;
        for (int i = 1; i < repeat; ++i) {
            result.bones[i] = result.bones[0];
            result.weight[i] = result.weight[0];
        }
        total = double(repeat) * result.weight[0];
    }
    if (!result.count) result.weight[0] = 1;
    const double scale = total == 0 ? 1 : 1 / total;
    for (int i = 0; i < 4; ++i) {
        if (i >= result.count) result.bones[i] = 0;
        if (i >= result.count && i > 0) result.weight[i] = 0;
        result.weight[i] = float(result.weight[i] * scale);
    }
    return result;
}

struct Blend {
    Word indices, weights;
    bool operator==(const Blend& other) const { return indices == other.indices && weights == other.weights; }
};

// RGBA values occupy B,G,R,A bytes on disk. Quantize cumulative weights
// so that the four integer contributions add up to the rounded total.
Blend encode(const BoneBinding& palette, const Influence& vertex) {
    constexpr int shift[] = {16, 8, 0, 24};
    Blend result{};
    double cumulative = 0;
    int previous = 0;
    for (int i = 0; i < 4; ++i) {
        int id = -1;
        for (int j = 0; j < palette.ids.count; ++j)
            if (palette.ids.entries[j] == vertex.bones[i]) { id = j; break; }
        result.indices |= Word(Byte(id)) << shift[i];
        cumulative += vertex.weight[i];
        const int next = int(std::nearbyint(float(cumulative * 255)));
        result.weights |= Word(Byte(next - previous)) << shift[i];
        previous = next;
    }
    return result;
}

Material* clone(Material* material) {
    using Clone = Material* (__thiscall*)(Material*);
    auto* result = guiMethod<Clone>(material, 0x1c)(material);
    if (!result) throw std::bad_alloc();
    return result;
}

void releaseClone(Material* material) {
    if (material->reference.references) releaseObject(material);
    else guiMethod<void (__thiscall*)(Material*, unsigned)>(material, 0)(material, 1);
}
using CloneOwner = std::unique_ptr<Material, decltype(&releaseClone)>;

void readMaterialName(Material* material) {
    NativeScoreString name{};
    using GetName = NativeScoreString* (__thiscall*)(Material*, NativeScoreString*);
    guiMethod<GetName>(material, 0x84)(material, &name);
    if (name.characters) name.allocator->methods->release(name.allocator, name.characters);
}

// Split each material by the largest number of influencing bones on a face.
// Temporary IDs keep newly assigned groups out of the remaining input range.
constexpr unsigned remapBase = 1000;
void clearMarkers(InputMesh& input) {
    for (int i = 0; i < input.faces.count; ++i) {
        auto& id = input.faces.entries[i].material;
        if (id >= remapBase) id -= remapBase;
    }
}

std::vector<CloneOwner> splitMaterials(InputMesh& input, const std::vector<Influence>& weights,
                                      Material* const* materials, int count) {
    std::vector<CloneOwner> groups;
    const int parameter = reinterpret_cast<int (__fastcall*)(const char*)>(lrcTarget_00646b18)("num_bones");
    std::array<std::vector<int>, 4> levels;
    for (int id = 0; id < count; ++id) {
        for (auto& level : levels) level.clear();
        for (int i = 0; i < input.faces.count; ++i) {
            const auto& face = input.faces.entries[i];
            if (face.material != id) continue;
            int level = 0;
            for (int v : face.vertices) level = (std::max)(level, weights[v].count);
            if (level) levels[level-1].push_back(i);
        }
        for (int j = 0; j < 4; ++j) {
            if (levels[j].empty()) continue;
            CloneOwner group(clone(materials[id]), releaseClone);
            using SetInt = void (__thiscall*)(Material*, int, int);
            guiMethod<SetInt>(group.get(), 0x34)(group.get(), parameter, j+1);
            const int next = int(groups.size());
            if (next != id)
                for (int i : levels[j]) input.faces.entries[i].material = static_cast<unsigned short>(next + remapBase);
            groups.push_back(std::move(group));
        }
    }
    clearMarkers(input);
    return groups;
}

struct PaletteGroup {
    BoneBinding binding{};
    std::vector<int> lookup;
    explicit PaletteGroup(Material* source) {
        binding.ids.initialize(storage());
        binding.material = clone(source);
        retainObject(binding.material);
    }
    ~PaletteGroup() {
        binding.ids.release();
        releaseObject(binding.material);
    }
    PaletteGroup(const PaletteGroup&) = delete;
    PaletteGroup& operator=(const PaletteGroup&) = delete;
};
using Groups = std::vector<std::unique_ptr<PaletteGroup>>;

Groups buildPalettes(InputMesh& input, const std::vector<Influence>& weights,
                     const std::vector<CloneOwner>& materials, int registers) {
    int available = 0;
    for (const auto& source : materials) {
        auto* material = source.get();
        const int reserved = guiMethod<int (__thiscall*)(Material*)>(material, 0x80)(material);
        if (reserved >= 0) available = (std::max)(available, registers - reserved);
    }
    const int limit = available / 3;
    Groups groups;
    for (int id = 0; id < int(materials.size()); ++id) {
        auto* material = materials[id].get();
        groups.push_back(std::make_unique<PaletteGroup>(material));
        for (int i = 0; i < input.faces.count; ++i) {
            auto& face = input.faces.entries[i];
            if (face.material != id) continue;
            auto& palette = groups.back()->binding;
            int required = palette.ids.count;
            for (int v : face.vertices) required += addInfluences(&palette, nullptr, &weights[v], 0);
            if (limit && required >= limit) {
                readMaterialName(material);
                groups.push_back(std::make_unique<PaletteGroup>(material));
            }
            for (int v : face.vertices) addInfluences(&groups.back()->binding, nullptr, &weights[v], 1);
            face.material = static_cast<unsigned short>(remapBase + groups.size() - 1);
        }
    }
    clearMarkers(input);
    if (!groups.empty())
        for (int i = 0; i < input.faces.count; ++i) input.faces.entries[i].material %= groups.size();
    return groups;
}

void writeChannels(InputMesh& input, const std::vector<Influence>& weights, Groups& groups) {
    std::vector<Blend> values;
    for (int id = 0; id < int(groups.size()); ++id) {
        auto& group = *groups[id];
        group.lookup.resize(weights.size());
        for (int i = 0; i < input.faces.count; ++i) {
            const auto& face = input.faces.entries[i];
            if (face.material != id) continue;
            for (int v : face.vertices) {
                const auto pair = encode(group.binding, weights[v]);
                const auto found = std::find(values.begin(), values.end(), pair);
                group.lookup[v] = int(found - values.begin());
                if (found == values.end()) values.push_back(pair);
            }
        }
    }
    const int indices = createChannel(input, 5, 5, 0);
    const int factors = createChannel(input, 5, 5, 1);
    if (indices < 0 || factors < 0) throw std::runtime_error("Missing mesh blend channel");
    auto& ids = input.channels.entries[indices];
    auto& amounts = input.channels.entries[factors];
    resizeChannel(ids, int(values.size()), input.faces.count);
    resizeChannel(amounts, int(values.size()), input.faces.count);
    for (int i = 0; i < int(values.size()); ++i) {
        std::memcpy(ids.values.entries + i*4, &values[i].indices, 4);
        std::memcpy(amounts.values.entries + i*4, &values[i].weights, 4);
    }
    for (int i = 0; i < input.faces.count; ++i) {
        const auto& face = input.faces.entries[i];
        const auto& lookup = groups[face.material]->lookup;
        for (int j = 0; j < 3; ++j)
            ids.corners.entries[i].index[j] = amounts.corners.entries[i].index[j] = lookup[face.vertices[j]];
    }
}

void writeBindings(SkinSource& skin, const Groups& groups) {
    resizeRows(skin.bindings, 0);
    skin.bindings.release();
    resizeRows(skin.bindings, int(groups.size()));
    for (int i = 0; i < skin.bindings.count; ++i) {
        const auto& binding = groups[i]->binding;
        auto& output = skin.bindings.entries[i];
        resizeRows(output.ids, binding.ids.count);
        if (binding.ids.count) std::memcpy(output.ids.entries, binding.ids.entries, binding.ids.count);
        output.material = binding.material;
        retainObject(output.material);
        readMaterialName(static_cast<Material*>(output.material));
    }
}

int __fastcall build(SkinSource* skin, void*, InputMesh* input, const Skeleton* skeleton,
                     Material* const* materials, int count, int registers, SceneNames* names) {
    if (!names || !materials || count <= 0 || !skeleton || !input || skin->secondary > 4) return 0;
    for (int i = 0; i < input->faces.count; ++i) input->faces.entries[i].material %= count;
    using Sort = int (__thiscall*)(InputMesh*);
    using TextureSpace = Byte (__thiscall*)(InputMesh*, int, int, int);
    if (!reinterpret_cast<Sort>(lrcTarget_0069b148)(input)) return 0;
    auto* packed = reinterpret_cast<PackedMesh*>(input);
    if (!compactMeshChannels(input) || !lrc::game::BuildGameMeshNormalGroups(packed) ||
        !lrc::game::BuildGameMeshNormals(packed) || !buildFaceTangents(input, nullptr, 5, 100) ||
        !reinterpret_cast<TextureSpace>(lrcTarget_0069d794)(input, 5, 50, 51)) return 0;
    for (int i = 0; i < input->groupNormals.count; ++i) {
        auto& n = input->groupNormals.entries[i];
        n = {-n.x, -n.y, -n.z};
    }

    const int bones = skeleton->nodes.count;
    const int vertices = input->positions.count;
    if (bones >= 255 || bones < 0 || skeleton->bind.count < bones ||
        std::int64_t(bones)*vertices > skeleton->weights.count) return 0;
    resizeRows(skin->bones, bones);
    for (int i = 0; i < bones; ++i) {
        auto& bone = skin->bones.entries[i];
        std::memcpy(bone.transform, &skeleton->bind.entries[i], sizeof bone.transform);
        auto* node = skeleton->nodes.entries[i];
        bone.id = -1;
        if (node) {
            bone.id = lrc::game::FindNativeGameName(*reinterpret_cast<lrc::foundation::NameMap32*>(names), node->name);
            if (bone.id < 0) bone.id = internSceneName(names, nullptr, node->name);
        }
    }
    std::vector<Influence> weights(vertices);
    for (int i = 0; i < vertices; ++i)
        weights[i] = selectWeights(skeleton->weights.entries + i, bones, vertices, skin->primary, skin->secondary);
    if (registers == -1) {
        namespace dx = dagor_native::dx9;
        auto* driver = raceEditor.get<dx::InitializingDriver*, 0x300c>();
        registers = int(dx::Methods(*driver).GetDriverCapabilities(driver)->maxVertexShaderConstants);
    }
    skin->flags = registers;
    auto variants = splitMaterials(*input, weights, materials, count);
    auto groups = buildPalettes(*input, weights, variants, registers);
    variants.clear();
    if (groups.empty() && input->faces.count) return 0;
    writeChannels(*input, weights, groups);
    std::vector<Material*> passes;
    for (const auto& group : groups) passes.push_back(static_cast<Material*>(group->binding.material));
    using namespace lrc::game;
    BuildGameShaderMeshData(reinterpret_cast<NativeGameShaderMeshData*>(skin->mesh.groups), nullptr,
        packed, passes.data(), int(passes.size()), nullptr, &raceDialogs.get<NativeGameMeshColorTransform, 0x1688>(), 0);
    writeBindings(*skin, groups);
    return 1;
}
} // namespace skinning
} // namespace mesh
}
