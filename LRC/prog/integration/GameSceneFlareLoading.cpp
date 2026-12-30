#include "GameSceneFlarePass.h"
#include "GameActorEngine.h"
#include "GameActorStorage.h"
#include "GameApplicationSceneLoading.h"
#include "GameIniFiles.h"
#include "GameShaderMaterialSource.h"
#include "GameShaderStorage.h"
#include "game/GamePhysicalIniBindings.h"
#include "game/GamePhysicalVector.h"
#include "game/GameTrackStorage.h"
#include "include/native_dx9_texture_dispatch.h"
#include "memory/MathCpuDispatch.h"
#include "memory/MathFloatSineCosine.h"
#include <algorithm>
#include <cstdio>

namespace lrc::game {
namespace flares {
namespace {
namespace dx9 = dagor_native::dx9;
using vehicle_math::Vector;

template <class T> T* allocate(NativeScoreAllocator* heap) {
    auto* memory = heap->methods->allocate(heap, sizeof(T));
    if (!memory) throw std::bad_alloc();
    return new (memory) T{};
}

void appendName(Owner& owner, const char* text) {
    auto& names = owner.names;
    const auto at = AppendActorSlot(names, 8);
    auto& name = names.entries[at];
    track_storage::Initialize(name, true);
    AssignActorString(name, text);
}

void create(Owner*& owner) {
    owner = allocate<Owner>(lrc_score_host::scoreAllocator);
    owner->records.initialize(lrc_score_host::scoreAllocator);
    owner->names.initialize(host().process.Bridge().RequiredDefaultAllocator());
    appendName(*owner, "no_name");
}

template <class Load> void loadBoth(Load load) {
    ClearGameSceneFlares();
    auto& s = host().state;
    try {
        create(s.primary);
        create(s.secondary);
        load(*s.primary, *s.secondary);
        RebuildGameSceneFlareBuffers(s.primary);
        RebuildGameSceneFlareBuffers(s.secondary);
    } catch (...) {
        ClearGameSceneFlares();
        throw;
    }
}

void bindVisibility(Flare& f) {
    const auto& methods = GamePortalVisibilityTagMethods();
    f.visibility = allocate<NativeGamePortalVisibilityTag>(lrc_score_host::temporaryAllocator);
    f.visibility->methods = &methods;
    const Vector extent(f.nearSize, f.nearSize, f.nearSize);
    const NativeScoreBoundingBox box{(Vector(f.position) - extent).store(),
                                     (Vector(f.position) + extent).store()};
    BindGamePortalVisibilityTag(f.visibility, &f.position, f.nearSize, &box);
}

void acquire(Flare& f, int id) {
    if (id == -1) return;
    f.texture = resources::AcquireManagedTexture(host().textures, id, 0);
    f.textureId = id;
    if (!f.texture) return;
    auto* texture = reinterpret_cast<dx9::TextureResourceRecord*>(f.texture);
    const auto* sampler = static_cast<const dx9::TextureCommonMethods*>(texture->methods);
    auto* driver = host().state.driver;
    if (dx9::Methods(*driver).GetDriverCapabilities(driver)->flags & 0x400) {
        sampler->SetAddress(texture, 4);
        sampler->SetBorderColor(texture, 0);
    } else {
        sampler->SetAddress(texture, 3);
        sampler->SetMipFilter(texture, 1);
    }
}

template <class T> void readField(NativeCameraInput& input, T& out) {
    input.methods->read(&input, &out, sizeof(T));
}

// Publish only constructed rows, so a failed read releases exactly those rows.
template <class T> int reserveRows(NativeCameraInput& input, ScoreNativeTable<T>& table) {
    int count;
    readField(input, count);
    ResizeGameShaderTable(table, count);
    table.count = 0;
    return count;
}

void readNames(NativeCameraInput& input, Owner& primary) {
    auto& names = primary.names;
    track_storage::Release(names.entries[0]);
    names.count = 0;
    const int count = reserveRows(input, names);
    for (int i = 0; i < count; ++i) {
        ReadGameCameraString(&input, nullptr, names.entries + i);
        ++names.count;
    }
}

void readFlares(NativeCameraInput& input, Owner& owner, const NativeSceneFlareTextureMap& textures) {
    auto& records = owner.records;
    const int count = reserveRows(input, records);
    for (int i = 0; i < count; ++i) {
        auto& f = records.entries[i];
        f = {};
        f.textureId = -1;
        readField(input, f.direction);
        readField(input, f.position);
        readField(input, f.inverseFadeTime);
        readField(input, f.nearSize);
        readField(input, f.farSize);
        readField(input, f.maximumDistance);
        readField(input, f.fadeDistance);
        readField(input, f.positionOffset);
        readField(input, f.minimumAngleCosine);
        readField(input, f.maximumAngleCosine);
        readField(input, f.blinkPeriod);
        readField(input, f.blinkMultiplier);
        readField(input, f.blinkBias);
        readField(input, f.randomBlink); // One byte, no padding in the stream.
        readField(input, f.color);
        int id;
        readField(input, id);
        readField(input, f.nameIndex);
        ++records.count;
        bindVisibility(f);
        if (id >= 0 && id < textures.count) id = textures.entries[id];
        acquire(f, id);
    }
}

float __cdecl flareCosFloat(float value) {
    auto& classification = host().process.MathCpuClassification();
    auto backend = math::SelectMathBackend(classification);
    if (backend == math::MathBackend::Initialize) {
        math::InitializeMathCpu(classification);
        backend = math::SelectMathBackend(classification);
    }
    std::uint32_t bits;
    std::memcpy(&bits, &value, 4);
    bits = backend == math::MathBackend::Simd ? math::CosFloatSimd(bits) : math::CosFloatBaseline(bits);
    std::memcpy(&value, &bits, 4);
    return value;
}

float angleCosine(double angle) {
    if (angle <= 0) return 1;
    if (angle >= 3.1415927f) return -1;
    return flareCosFloat(float(angle));
}

foundation::Color32 materialColor(NativeGameMaterialSource& material) {
    if (material.methods->sourceType(&material) != 3) return {255, 255, 255, 255};
    float rgba[4];
    std::memcpy(rgba, material.parameterWords, sizeof(rgba));
    return {std::uint8_t(colorByte(rgba[2])), std::uint8_t(colorByte(rgba[1])),
            std::uint8_t(colorByte(rgba[0])), std::uint8_t(colorByte(rgba[3]))};
}

void addFlare(Owner& owner, NativeGameSectorNode& node) {
    if (!node.material) return;
    auto* material = node.material->methods->identity(node.material, 0);
    if (!material) return;

    const auto& world = node.world;
    const auto forward = vehicle_math::axis(world, 2);
    const auto scale =
        (vehicle_math::axis(world, 0).length() + vehicle_math::axis(world, 1).length() + forward.length()) /
        3;
    const auto width = material->methods->textureOption(material, 0);
    const auto aspect = material->methods->textureOption(material, 1);
    foundation::IniReader ini;
    ini.LoadText(node.script);
    ini.SelectSection("flare");
    const auto index = AppendActorSlot(owner.records, 8);
    auto& f = owner.records.entries[index];
    f = {};
    f.textureId = -1;
    f.direction = forward.unit().store();
    f.position = vehicle_math::axis(world, 3).store();
    const auto angles = ini.GetPoint2("angles", {180, 180});
    constexpr double radians = double(0.017453292f);
    f.minimumAngleCosine = angleCosine(std::max(angles.x, angles.y) * radians);
    f.maximumAngleCosine = angleCosine(float(std::min(angles.x, angles.y) * radians));
    f.nameIndex = owner.names.count;
    appendName(owner, ini.GetString("name", node.name));

    auto nearSize = ScoreIniReal(ini, "size", width) * 0.5;
    if (nearSize <= 0) nearSize = 0.01f;
    const auto farSize = ScoreIniReal(ini, "farsize", float(2 * nearSize * (aspect > 0 ? aspect : 1))) * 0.5;
    f.nearSize = float(float(nearSize) * scale);
    f.farSize = float(float(farSize > 0 ? farSize : 0.005f) * scale);
    const auto time = ScoreIniReal(ini, "fadetime", 1);
    f.inverseFadeTime = time == 0 ? 0 : float(1 / time);
    const auto fade = ScoreIniReal(ini, "farrange", 50);
    f.fadeDistance = fade > 0 ? float(fade) : 1;
    const auto range = ScoreIniReal(ini, "range", 120);
    f.maximumDistance = float(range > f.fadeDistance ? range : double(f.fadeDistance) + 1);
    auto color = ini.GetColor("color", materialColor(*material));
    if (host().state.swapRedBlue) std::swap(color.r, color.b);
    std::memcpy(&f.color, &color, sizeof(f.color));
    auto token = std::uint16_t(material->methods->textureToken(material, 0));
    acquire(f, resources::RegisterManagedTextureToken(host().textures, token, false));
    f.positionOffset = float(ScoreIniReal(ini, "zofs", float(float(nearSize) * scale)));
    bindVisibility(f);
}

void visit(Owner& owner, NativeGameSectorNode* node) {
    if (!node) return;
    if (node->script && std::strcmp(node->script, "[flare]") != 0) addFlare(owner, *node);
    for (int i = 0; i < node->children.count; ++i)
        visit(owner, node->children.entries[i]);
}

void loadFile(Owner& owner, const char* path) {
    if (!path) return;
    auto& engine = GameApplicationSceneLoadingServices::Required().engine;
    NativeGameSectorTree tree{};
    engine.InitializeSectorTree(tree);
    try {
        engine.LoadSectorTree(path, tree, 12, 1);
        engine.UpdateSectorTree(tree.root);
        visit(owner, tree.root);
    } catch (...) {
        engine.DestroySectorTree(tree);
        throw;
    }
    engine.DestroySectorTree(tree);
}

void configure(Owner& owner, const foundation::IniSection* section, const char* key) {
    loadFile(owner, PhysicalIniSectionString(section, nullptr, key, nullptr));
    for (int i = 1; i <= 100; ++i) {
        char numbered[32];
        std::snprintf(numbered, sizeof(numbered), "%s%d", key, i);
        loadFile(owner, PhysicalIniSectionString(section, nullptr, numbered, nullptr));
    }
}
} // namespace
} // namespace flares

std::uint32_t __fastcall LoadNativeGameSceneFlares(NativeCameraInput* input,
                                                   const NativeSceneFlareTextureMap* textures) {
    flares::loadBoth([&](auto& primary, auto& secondary) {
        flares::readNames(*input, primary);
        flares::readFlares(*input, primary, *textures);
        flares::readFlares(*input, secondary, *textures);
    });
    return 1;
}

void __fastcall ConfigureGameSceneFlares(const foundation::IniSection* section) {
    flares::loadBoth([&](auto& primary, auto& secondary) {
        flares::configure(primary, section, "flares");
        flares::configure(secondary, section, "reflect_flares");
    });
}
} // namespace lrc::game
