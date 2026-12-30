#include "GamePhysicalMath.h"
#include "GamePhysicalVector.h"
#include "GameParticleMath.h"
#include "car/VehicleDriver.h"
#include "GameVehicleFactoryHelpers.h"
#include "integration/GameApplicationSceneLoading.h"
#include "integration/GameShaderMaterialSource.h"
#include "integration/GameTrackCamera.h"
#include "integration/GameIniFiles.h"
#include <cfloat>
#include "GameVehicleFlareRenderer.h"
#include "GameLegacyMaterialTextures.h"
#include "GameCubemap.h"
#include "GameTrackStorage.h"
#include "UserPrefs.h"
#include "include/native_dx9_driver_dispatch.h"
#include "include/native_dx9_texture_dispatch.h"
#include "memory/MathCpuDispatch.h"
#include "memory/MathFloatSineCosine.h"
#include <cstring>
#include <stdexcept>

namespace {
using namespace lrc;
using namespace lrc::game;
GameVehicleFlareServices* activeFlares;

// Cars configured from a DataBlock and legacy scene nodes share the same
// angular, distance and fade rules. The two formats spell three keys differently.
template<class Settings, class Real>
void configureFlare(NativePhysicalFactoryFlare& flare, const Settings& settings, Real real,
                    const char* farSizeKey, const char* fadeKey, const char* farRangeKey) {
    auto angles = settings.GetPoint2("angles", {0,90});
    constexpr float radians = .01745329252f;
    const auto cosine = [](double angle) {
        if (angle <= 0) return 1.f;
        if (angle >= 3.14159274f) return -1.f;
        return nativeCos(float(angle));
    };
    const double first = double(angles.x) * radians, second = double(angles.y) * radians;
    flare.minimumAngleCosine = cosine(first >= second ? first : double(float(second)));
    flare.maximumAngleCosine = cosine(float(first >= second ? second : first));
    double size = real("size", .1f) * .5;
    if (size <= 0) size = .01f;
    flare.size = float(size);
    const auto farSize = real(farSizeKey, float(size * 2)) * .5;
    flare.farSize = farSize > 0 ? float(farSize) : .005f;
    const double fade = real(fadeKey, 1);
    flare.decay = fade == 0 ? float(fade) : float(1 / fade);
    auto color = settings.GetColor("color", {255,255,255,255});
    std::memcpy(&flare.color, &color, sizeof(color));
    const auto farRange = real(farRangeKey, 50);
    flare.farRange = farRange > 0 ? float(farRange) : 1;
    double range = real("range", 100);
    if (range <= 0) range = 1;
    if (flare.farRange >= range) range = double(flare.farRange) + 1;
    flare.range = float(range);
    flare.rangeSquared = float(range * range);
    flare.depthOffset = float(real("zofs", flare.size));
}

// Billboard vertices are emitted as a strip. Keep the resident UVs intact.
// Only the first horizontal and last vertical components stay at full
// precision through the first edge, as in the original camera calculation.
bool prepareFlare(NativePhysicalFactoryFlare& flare, const NativeGameCamera& camera,
                  NativePhysicalFlareVertex (&vertices)[4], std::uint32_t& color) {
    using vehicle_math::Vector;
    if (!(flare.intensity > 0)) return false;
    if (flare.type != 4) {
        if (!flare.helper) return false;
        const auto* basis = flare.helper->driverTransform.columns;
        flare.worldPosition = {basis[9], basis[10], basis[11]};
        flare.worldDirection = {basis[6], basis[7], basis[8]};
    }
    const Vector offset = Vector(flare.worldPosition) - camera.position;
    const auto squared = offset.squared();
    if (!(squared < flare.rangeSquared) || !(squared > 0)) return false;
    const double distance = std::sqrt(squared);
    const Vector ray{offset.x / distance, float(offset.y / distance), float(offset.z / distance)};

    float opacity = 1;
    const float lower = flare.minimumAngleCosine;
    const float upper = flare.maximumAngleCosine;
    if (lower > -1 || upper > -1) {
        const Vector direction = flare.worldDirection;
        const float length = float(direction.length());
        const Vector normal = length > 0 ? (direction / length).store() : NativeScoreVector{};
        const double cosine = -normal.dot(ray);
        if (!(cosine > lower)) return false;
        if (cosine < upper) opacity = float((cosine - lower) / (double(upper) - lower));
    }

    const float radius = float((double(flare.farSize) - flare.size) * distance / flare.farRange + flare.size);
    if (distance > flare.farRange)
        opacity = float(opacity * ((flare.range - distance) / (double(flare.range) - flare.farRange)));
    const Vector center = Vector(flare.worldPosition) - ray * flare.depthOffset;
    const auto* axes = camera.inverse.columns;
    const Vector right{double(axes[0]) * radius, float(double(axes[1]) * radius), float(double(axes[2]) * radius)};
    const Vector up{float(double(axes[3]) * radius), float(double(axes[4]) * radius), double(axes[5]) * radius};
    const Vector leftEdge = center - right;
    const Vector rightEdge = Vector(center.store()) + right.store();
    auto write = [&](int index, Vector position) {
        auto& vertex = vertices[index];
        vertex.x = float(position.x);
        vertex.y = float(position.y);
        vertex.z = float(position.z);
    };
    write(0, leftEdge + up);
    write(1, {leftEdge.x - up.x, leftEdge.y - up.y, float(leftEdge.z) - up.z});
    write(2, rightEdge + up);
    write(3, {rightEdge.x - up.x, rightEdge.y - up.y, float(rightEdge.z) - up.z});
    color = (flare.color & 0x00ffffffu) | (PhysicalColorByte(double(opacity) * flare.intensity) << 24);
    return true;
}

void __fastcall flareDelete(NativePhysicalFactoryFlare* self, void*, std::uint32_t flags) {
    DestroyPhysicalFactoryFlare(self, flags);
}
const NativePhysicalFactoryFlareMethods flareBaseMethods{
    reinterpret_cast<decltype(NativePhysicalFactoryFlareMethods::destroy)>(&flareDelete)};
const NativePhysicalFactoryFlareMethods flareDerivedMethods{
    reinterpret_cast<decltype(NativePhysicalFactoryFlareMethods::destroy)>(&flareDelete)};
void destroyFlareBase(NativePhysicalFactoryFlare* self) {
    self->methods = &flareBaseMethods; //00461010 reinstalls009c6b98 before the two releases
    ReleaseLegacyMaterialTexture(static_cast<std::uint16_t>(self->textureId), 0);
    ReleaseLegacyMaterialTexture(static_cast<std::uint16_t>(self->reflectionTextureId), 0);
}
struct FlareName {
    NativeScoreString value{0, 0, nullptr, lrc_score_host::stringAllocator}; //captured009b6a34
    ~FlareName() { track_storage::Release(value); }
    void assign(const char* source, bool nullMeansEmpty) {
        if (!source && !nullMeansEmpty) return;
        if (!source) source = "";
        const auto count = static_cast<std::int32_t>(std::strlen(source)) + 1;
        auto* storage = value.characters;
        if (count > value.capacity) {
            auto* allocator = value.allocator;
            storage = static_cast<char*>(allocator->methods->reallocate(allocator, storage, count));
            const auto bytes = allocator->methods->blockSize(allocator, storage); //also called forNULL
            if (!storage) return;
            value.capacity = bytes;
            value.characters = storage;
        }
        value.count = count;
        std::memmove(storage, source, count);
    }
};
void configureFlareTexture(dagor_native::dx9::TextureResourceRecord* texture,
    NativePhysicalFactoryFlare* primaryOwner = nullptr) {
    auto* driver = GameCubemapServices::Required().state.driver;
    const auto* capabilities = dagor_native::dx9::Methods(*driver).GetDriverCapabilities(driver);
    const auto flags = *reinterpret_cast<const std::uint32_t*>(capabilities);
    if (primaryOwner) texture = primaryOwner->textureOwner;
    const auto& methods = *reinterpret_cast<const dagor_native::dx9::TextureCommonMethods*>(texture->methods);
    if (flags & 0x400u) {
        methods.SetAddress(texture, 4);
        if (primaryOwner) texture = primaryOwner->textureOwner;
        reinterpret_cast<const dagor_native::dx9::TextureCommonMethods*>(texture->methods)
            ->SetBorderColor(texture, 0);
    } else {
        methods.SetAddress(texture, 3);
        if (primaryOwner) texture = primaryOwner->textureOwner;
        reinterpret_cast<const dagor_native::dx9::TextureCommonMethods*>(texture->methods)
            ->SetMipFilter(texture, 1);
    }
}
}

namespace lrc::game {
GameVehicleFlareServices::GameVehicleFlareServices(NativePhysicalFlareState value) noexcept : state(value) {}
GameVehicleFlareServices::~GameVehicleFlareServices() { Deactivate(); }
void GameVehicleFlareServices::Activate() {
    if (activeFlares && activeFlares != this) throw std::logic_error("Flare services already active");
    activeFlares = this;
}
void GameVehicleFlareServices::Deactivate() noexcept { if (activeFlares == this) activeFlares = nullptr; }
GameVehicleFlareServices& GameVehicleFlareServices::Required() {
    if (!activeFlares) throw std::logic_error("Flare services are not active");
    return *activeFlares;
}
NativePhysicalFactoryFlare* ConstructPhysicalFactoryFlare(NativePhysicalFactoryFlare* self,
    NativeDriverTransformOwner* helper, const foundation::DataBlock& block) {
    self->methods = &flareBaseMethods;
    self->helper = nullptr;
    self->intensity = 1;
    self->decay = 0;
    self->textureOwner = nullptr;
    self->textureId = self->reflectionTextureId = -1;
    self->type = -1;
    // Both texture IDs must be safe to release if a configuration key is absent.
    try {
        self->methods = &flareDerivedMethods;
        self->offset = self->direction = {};
        self->helper = helper;
        auto real = [&](const char* key, float fallback) { return block.GetReal(key, fallback); };
        configureFlare(*self, block, real, "farSize", "fadeTime", "farRange");
        FlareName name;
        name.assign(block.GetStr("mtex", ""), false);
        if (std::strcmp(track_storage::Text(name.value), "") != 0) {
            self->textureId = static_cast<std::int16_t>(LegacyMaterialTextureId(track_storage::Text(name.value)));
            self->textureOwner = AcquireLegacyMaterialTexture2D(static_cast<std::uint16_t>(self->textureId), 0, 1);
            if (self->textureOwner) configureFlareTexture(self->textureOwner, self);
        }
        name.assign(block.GetStr("rmtex", ""), true);
        if (std::strcmp(track_storage::Text(name.value), "") != 0) {
            self->reflectionTextureId = static_cast<std::int16_t>(LegacyMaterialTextureId(track_storage::Text(name.value)));
            auto* reflection = AcquireLegacyMaterialTexture2D(
                static_cast<std::uint16_t>(self->reflectionTextureId), 0, 1);
            if (reflection) configureFlareTexture(reflection);
        }
    } catch (...) {
        destroyFlareBase(self); //the native base remains active through constructor scope0
        throw;
    }
    return self;
}
void DestroyPhysicalFactoryFlare(NativePhysicalFactoryFlare* self, std::uint32_t flags) {
    destroyFlareBase(self);
    if (flags & 1u) lrc_score_host::releaseAnyMemory(self);
}
const NativePhysicalFactoryFlareMethods& PhysicalFactoryFlareBaseMethods() {
    return flareBaseMethods;
}
void __fastcall DestroyPhysicalFactoryFlareMembers(NativePhysicalFactoryFlare* self) {
    destroyFlareBase(self);
}
void DrawPhysicalFactoryFlare(NativePhysicalFactoryFlare* flare) {
    if (!flare) return;
    auto& vertices = GameVehicleFlareServices::Required().state.vertices;
    auto& render = GameCubemapServices::Required().state;
    std::uint32_t color;
    if (!prepareFlare(*flare, render.camera, vertices, color)) return;
    auto*& driver = render.driver;
    dagor_native::dx9::Methods(*driver).SetTextureFactor(driver, color);
    dagor_native::dx9::Methods(*driver).BindTexture(driver, 0, flare->textureOwner);
    dagor_native::dx9::Methods(*driver).DrawUP(driver, 5, 2, vertices, sizeof(vertices[0]));
}
namespace {
void appendLight(NativeVehicleImpactEffects& effects, NativeGameSectorNode& node,
                 NativeDriverTransformOwner* helper, int type) {
    auto& list = effects.effects;
    const int index = list.append(nullptr);
    if (index < 0) throw std::bad_alloc();
    auto* allocator = lrc_score_host::temporaryAllocator;
    auto* flare = static_cast<NativeVehicleImpactEffect*>(
        allocator->methods->allocate(allocator, sizeof(NativeVehicleImpactEffect)));
    if (!flare) throw std::bad_alloc();
    list.entries[index] = flare;
    flare->methods = &PhysicalFactoryFlareBaseMethods();
    flare->helper = helper;
    flare->offset = flare->direction = {};
    flare->intensity = type == 4 ? 0.f : 1.f;
    flare->decay = 0;
    flare->textureOwner = nullptr;
    flare->textureId = flare->reflectionTextureId = -1;
    flare->type = type;
    foundation::IniReader ini;
    ini.LoadTextAndSelect(node.script, "flare");
    auto real = [&](const char* key, float fallback) { return ScoreIniReal(ini, key, fallback); };
    configureFlare(*flare, ini, real, "farsize", "fadetime", "farrange");
    if (node.material) {
        auto* material = node.material->methods->identity(node.material, 0);
        if (material) {
            flare->textureId = std::int16_t(material->methods->textureToken(material, 0));
            flare->reflectionTextureId = std::int16_t(material->methods->textureToken(material, 1));
            if (material->methods->sourceType(material) == 3) {
                float rgba[4];
                std::memcpy(rgba, material->parameterWords, sizeof(rgba));
                flare->color = (PhysicalColorByte(rgba[3]) << 24) | (PhysicalColorByte(rgba[0]) << 16) |
                               (PhysicalColorByte(rgba[1]) << 8) | PhysicalColorByte(rgba[2]);
            }
        }
    }
    const auto texture = [](std::int16_t id) {
        return AcquireLegacyMaterialTexture2D(std::uint16_t(id), 0, 1);
    };
    flare->textureOwner = texture(flare->textureId);
    if (flare->textureOwner) configureFlareTexture(flare->textureOwner, flare);
    if (auto* reflection = texture(flare->reflectionTextureId)) configureFlareTexture(reflection);
}

NativePhysicalHelperBounds shadowBounds(const NativeGameSectorGeometry& geometry) {
    NativePhysicalHelperBounds box{{FLT_MAX, FLT_MAX, FLT_MAX}, {-FLT_MAX, -FLT_MAX, -FLT_MAX}};
    auto expand = [](float& low, float& high, float value) {
        if (value < low) low = value;
        if (value > high) high = value;
    };
    for (int i = 0; i < geometry.positions.count; ++i) {
        const auto& p = geometry.positions.entries[i];
        expand(box.minimum.x, box.maximum.x, p.x);
        expand(box.minimum.y, box.maximum.y, p.y);
        expand(box.minimum.z, box.maximum.z, p.z);
    }
    return box;
}
} // namespace

std::uint32_t __fastcall AttachPhysicalEffectNode(NativeVehicleImpactEffects* effects, void*,
        NativeGameSectorNode* node, NativeDriverTransformOwner* helper, const char* name, std::uint32_t) {
    if (!std::strncmp(name, "flare_brake", 11)) appendLight(*effects, *node, helper, 0);
    else if (!std::strncmp(name, "flare_reverse", 13)) appendLight(*effects, *node, helper, 1);
    else if (!std::strncmp(name, "flare_headlight", 15)) appendLight(*effects, *node, helper, 2);
    else if (!std::strncmp(name, "new_proj_head", 13)) effects->projectorNode = helper;
    else if (!std::strncmp(name, "flare_sidelight", 15)) appendLight(*effects, *node, helper, 3);
    else if (!_stricmp(name, "flare_laserhit")) {
        for (int i = 0; i < 5; ++i) appendLight(*effects, *node, helper, 4);
    } else if (!std::strncmp(name, "proj_headlight", 14)) return 1;
    else if (!std::strncmp(name, "proj_shadow_box", 10)) {
        if (auto* geometry = GameSectorNodeGeometry(node)) {
            const auto bounds = shadowBounds(*geometry);
            AddPhysicalShadowHelper(effects, nullptr, helper, &bounds);
        }
    } else if (!std::strncmp(name, "exhaust", 7)) AddPhysicalExhaustHelper(effects, nullptr, helper);
    else return node->object && node->object->methods->isClass(node->object, 3);
    return 1;
}

void BeginPhysicalFactoryFlares() {
    //Reload the canonical driver and its methods before each virtual call.
#define FLARE_DRIVER(method, ...) do { \
    auto* driver = GameCubemapServices::Required().state.driver; \
    dagor_native::dx9::Methods(*driver).method(driver, __VA_ARGS__); \
} while (false)
    FLARE_DRIVER(SetFixedVertexFormat, 0x102);
    FLARE_DRIVER(SetCullMode, 1);
    FLARE_DRIVER(EnableDepth, 1);
    FLARE_DRIVER(SetDepthFunction, 4);
    FLARE_DRIVER(EnableDepthWrite, 0);
    FLARE_DRIVER(SetTextureTransformFlags, 0, 0);
    FLARE_DRIVER(SetTextureCoordinateIndex, 0, 0);
    FLARE_DRIVER(SetTextureColorOperation, 0, 4);
    FLARE_DRIVER(SetTextureColorArgument1, 0, 2);
    FLARE_DRIVER(SetTextureColorArgument2, 0, 3);
    FLARE_DRIVER(SetTextureAlphaOperation, 0, 3);
    FLARE_DRIVER(SetTextureAlphaArgument2, 0, 3);
    FLARE_DRIVER(SetTextureColorOperation, 1, 4);
    FLARE_DRIVER(SetTextureColorArgument1, 1, 1);
    FLARE_DRIVER(SetTextureColorArgument2, 1, 0x23);
    FLARE_DRIVER(SetTextureAlphaOperation, 1, 3);
    FLARE_DRIVER(SetTextureAlphaArgument2, 1, 1);
    FLARE_DRIVER(SetTextureColorOperation, 2, 1);
    FLARE_DRIVER(SetAlphaBlend, 2, 2);
    FLARE_DRIVER(EnableAlphaTest, 0);
    FLARE_DRIVER(SetFogColor, 0);
}
void EndPhysicalFactoryFlares() {
    FLARE_DRIVER(SetFogColor, GameVehicleFlareServices::Required().state.fogColor);
    FLARE_DRIVER(EnableDepthWrite, 1);
#undef FLARE_DRIVER
}
}
