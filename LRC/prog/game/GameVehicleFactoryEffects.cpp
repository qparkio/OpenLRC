#include "GameVehicleFactoryEffects.h"
#include "GameVehicleFactoryGeometry.h"
#include "GameVehicleFactoryHelpers.h"
#include "GameVehicleFactoryVisual.h"
#include "GameVehicleSceneServices.h"
#include "UserPrefs.h"
#include "memory/MathCpuDispatch.h"
#include "GamePhysicalIniBindings.h"
#include "ScoreAffineTransform.h"
#include "memory/MathArctangent.h"
#include <algorithm>
#include <new>
#include <cstring>

namespace {
using namespace lrc;
using namespace lrc::game;

const foundation::DataBlock& effectsChild(const foundation::DataBlock& parent, const char* name) {
    auto& empty = GamePlayerCarServices::Required().EmptyBlock(); //actual lazy009a10e8 and Reset
    const auto* block = parent.GetBlockByName(name);
    return block ? *block : empty;
}
struct CapturedEffectConfigurationString {
    NativeScoreString value{0, 0, nullptr, lrc_score_host::stringAllocator};
    explicit CapturedEffectConfigurationString(const char* source) {
        if (!source) return; //native leaves the empty String without a getter
        const auto count = static_cast<std::int32_t>(std::strlen(source) + 1u);
        auto* allocator = value.allocator;
        auto* data = static_cast<char*>(allocator->methods->reallocate(allocator, nullptr, count));
        const auto capacity = allocator->methods->blockSize(allocator, data);
        if (data) {
            value.count = count;
            value.capacity = capacity;
            value.characters = data;
            std::memmove(data, source, count);
        }
    }
    ~CapturedEffectConfigurationString() {
        if (value.characters) value.allocator->methods->release(value.allocator, value.characters);
    }
    const char* text() const noexcept {
        return value.characters && value.count > 0 ? value.characters : "";
    }
};

using Effects = NativeVehicleImpactEffects;

void resizeFlames(Effects& fx) {
    auto& table = fx.wheelFlameCounters;
    const int count = fx.vehicle->wheelCount;
    if (count > table.capacity) {
        auto* allocator = table.allocator;
        auto* data = static_cast<float*>(allocator->methods->reallocate(
            allocator, table.entries, count * sizeof(float)));
        if (!data) throw std::bad_alloc();
        table.capacity = allocator->methods->blockSize(allocator, data) / sizeof(float);
        table.entries = data;
    }
    table.count = count;
    if (count > 0) std::fill_n(table.entries, count, 0.f);
}

void setChannels(Effects& fx) {
    auto* wheels = reinterpret_cast<NativePhysicalSceneWheel*>(fx.vehicle->wheels);
    for (int i = 0; i < fx.vehicle->wheelCount; ++i) wheels[i].effectIndex = i + 1;
}

void normalColor(float (&out)[4], foundation::Color32 value) {
    out[0] = value.r / 255.f;
    out[1] = value.g / 255.f;
    out[2] = value.b / 255.f;
    out[3] = value.a / 255.f;
}

float projectorAngle(float degrees) {
    auto& cpu = UserPreferenceServices::Required().mathCpuClassification;
    auto mode = math::SelectMathBackend(cpu);
    if (mode == math::MathBackend::Initialize) {
        math::InitializeMathCpu(cpu);
        mode = math::SelectMathBackend(cpu);
    }
    double radians = double(degrees) * 3.14159274f / 180;
    std::uint64_t bits;
    std::memcpy(&bits, &radians, sizeof(bits));
    bits = mode == math::MathBackend::Simd ? math::AtanDoubleSimd(bits) : math::AtanDoubleBaseline(bits);
    std::memcpy(&radians, &bits, sizeof(bits));
    return float(radians);
}

NativeScoreTransform exhaustFrame(const NativeScoreTransform& pose) {
    const auto axes = inverseAxes(pose);
    NativeScoreTransform inverse;
    for (int i = 0; i < 9; ++i) inverse.columns[i] = float(axes[i]);
    // The first four cofactors are stored before calculating the translation.
    const auto* t = pose.columns + 9;
    for (int i = 0; i < 3; ++i) {
        const double a = inverse.columns[i];
        const double b = i == 0 ? inverse.columns[3] : axes[i + 3];
        const double c = axes[i + 6];
        inverse.columns[i+9] = float(-(c*t[2] + b*t[1]) - a*t[0]);
    }
    return inverse;
}

template<class Real, class Color>
void configureExhaust(Effects& fx, bool enabled, Real real, Color color, bool ini) {
    fx.exhaustEnabled = enabled;
    fx.exhaustMinimumParticles = int(real(ini ? "exhaust_minparticles" : "MinParticles", 0));
    fx.exhaustMaximumParticles = int(real(ini ? "exhaust_maxparticles" : "MaxParticles", 0));
    fx.exhaustMinimumPower = float(real(ini ? "exhaust_minpower" : "MinPower", 1900));
    fx.exhaustMaximumPower = float(real(ini ? "exhaust_maxpower" : "MaxPower", 2000));
    fx.exhaustMinimumFrequency = float(real(ini ? "exhaust_minkfreq" : "MinKFreq", 1));
    fx.exhaustMaximumFrequency = float(real(ini ? "exhaust_maxkfreq" : "MaxKFreq", 10));
    normalColor(fx.exhaustMinimumColor, color(ini ? "exhaust_mincolor" : "MinColor", {96,96,96,200}));
    normalColor(fx.exhaustMaximumColor, color(ini ? "exhaust_maxcolor" : "MaxColor", {32,32,32,255}));
    fx.exhaustMinimumLength = float(real(ini ? "exhaust_minlength" : "MinLength", .1f));
    fx.exhaustMaximumLength = float(real(ini ? "exhaust_maxlength" : "MaxLength", 1));
    fx.exhaustFieldf8 = 0;
    NativeScoreTransform pose;
    fx.vehicle->methods->writeTransform(fx.vehicle, &pose);
    auto& ends = fx.exhaustTransforms;
    if (!ends.count) return;
    const auto inverse = exhaustFrame(pose);
    for (int i = 0; i < ends.count; ++i)
        ends.entries[i] = ComposeLocalTransform(inverse, ends.entries[i]);
}

void loadSharedEffects(Effects& fx) {
    foundation::DataBlock settings;
    GamePlayerCarServices::Required().LoadBlock(settings, "resources/game/fx.blk");
    ConfigurePhysicalAttachedTrash(&fx, settings.GetOrAddBlock("crushTrash"));
    ConfigurePhysicalBurnSmoke(&fx, settings.GetOrAddBlock("carBurnSmoke"));
    ConfigurePhysicalNeon(&fx, settings.GetOrAddBlock("neonLight"));
    fx.activeDust = fx.dust;
    fx.activeBurnSmoke = fx.burnSmoke;
    fx.activeSplash = fx.splash;
    fx.activeSource6c = fx.source6c;
    fx.activeTrash = fx.source;
}

NativeVehicleEffectReference* createEmitter(const char* type, const char* file, const char* name) {
    auto* entity = GameVehicleEffectServices::Required().Create(type, file, name, 1);
    return reinterpret_cast<NativeVehicleEffectReference*>(entity);
}

void constructAuxiliary(NativePhysicalCarAuxiliary* self, NativeScoreVehicle* vehicle) {
    self->vehicle = vehicle; //004c5158,all and only the observed stores
    // The initial all-bits-set value compares unordered until the first step.
    std::memset(&self->countdown, 0xff, sizeof(self->countdown));
    self->stationaryTime = 0;
    self->pending = 0;
    self->lastPosition = {};
}
}

namespace lrc::game {
void ConfigurePhysicalFactoryParticles(NativeVehicleImpactEffects* self,
    const foundation::DataBlock& document) {
    ReleaseVehicleAttachedParticles(self);
    {
        const auto& dust = effectsChild(document, "Dust");
        CapturedEffectConfigurationString prototype(dust.GetStr("Classname",
            "AdvancedJeepDustEntity"));
        CapturedEffectConfigurationString texture(dust.GetStr("File",
            "td/ps/dust.ps"));
        self->dust = reinterpret_cast<NativeVehicleEffectReference*>(
            GameVehicleEffectServices::Required().Create(prototype.text(), texture.text(),
                "JeepDustFX", 1));
    }
    {
        const auto& splash = effectsChild(document, "Splash");
        CapturedEffectConfigurationString prototype(splash.GetStr("Classname",
            "AdvancedJeepDustEntity"));
        CapturedEffectConfigurationString texture(splash.GetStr("File",
            ""));
        self->splash = reinterpret_cast<NativeVehicleEffectReference*>(
            GameVehicleEffectServices::Required().Create(prototype.text(), texture.text(),
                "JeepSplashFX", 1));
    }
    setChannels(*self);
}
void ConfigurePhysicalTrashParameters(NativeTrashParameters* self, foundation::DataBlock& block) {
    self->countScale = block.GetReal("spawnK", 1);
    self->vehicleVelocityScale = block.GetReal("objVelScale", 100) / 100;
    constexpr const char* names[] = {"randVel", "tangVel", "normVel", "wvel", "life", "size",
                                     "gravity", "visc", "wvisc"};
    for (int i = 0; i < 9; ++i)
        ConfigureGameEffectValueVariation(self->valueVariation + 2*i, block.GetOrAddBlock(names[i]),
                                          i == 4 || i == 5 ? 1.f : 0.f, 0);
    const auto& frames = block.GetOrAddBlock("frames");
    self->firstFrame = frames.GetInt("from", 0);
    self->lastFrame = frames.GetInt("to", self->firstFrame);
    if (self->lastFrame < self->firstFrame) std::swap(self->firstFrame, self->lastFrame);
    auto rgb = block.GetPoint3("diffuse", {1,1,1});
    self->colorScale = {rgb.x, rgb.y, rgb.z};
}
void ConfigurePhysicalTrashContainer(NativeVehicleImpactEffectData* self, foundation::DataBlock& block) {
    ConfigurePhysicalTrashParameters(&self->sliding, block.GetOrAddBlock("sliding"));
    ConfigurePhysicalTrashParameters(&self->trash, block.GetOrAddBlock("impact"));
    ConfigurePhysicalTrashParameters(&self->kill, block.GetOrAddBlock("kill"));
    ConfigurePhysicalTrashParameters(&self->windows, block.GetOrAddBlock("windows"));
}
bool ConfigurePhysicalAttachedTrash(NativeVehicleImpactEffects* self, foundation::DataBlock& block) {
    // Build the replacement first. The live effect may still be referenced
    // by the render pass and by the per-car damage dispatcher.
    NativeVehicleImpactEffectData parameters{};
    ConfigurePhysicalTrashContainer(&parameters, block);
    const auto* prototype = block.GetStr("classname", "FlyingTrashEntity");
    const auto* texture = block.GetStr("file", "resources/ps/trash.ps");
    auto* source = reinterpret_cast<NativeTrashSource*>(GameVehicleEffectServices::Required().Create(
        prototype, texture, "JeepTrashFX", 1));
    if (!source && self->source) return false;
    auto* allocator = lrc_score_host::temporaryAllocator;
    auto* data = static_cast<NativeVehicleImpactEffectData*>(
        allocator->methods->allocate(allocator, sizeof(parameters)));
    if (!data) {
        if (source) source->methods->release(source);
        throw std::bad_alloc();
    }
    new (data) NativeVehicleImpactEffectData(parameters);
    ReleaseVehicleAttachedTrash(self);
    self->activeTrash = self->source = source;
    self->data = data;
    return source != nullptr;
}
void ConfigureGameEffectValueVariation(float* values, const foundation::DataBlock& block,
    float defaultValue, float defaultVariation) {
    values[0] = block.GetReal("val", defaultValue);
    values[1] = block.GetReal("dev", defaultVariation);
}

void ConfigurePhysicalBurnSmoke(NativeVehicleImpactEffects* self, const foundation::DataBlock& block) {
    const char* type = block.GetStr("classname", "JeepDustEntity");
    const char* file = block.GetStr("file", "td/ps/jeepsmoke.ps");
    self->burnSmoke = createEmitter(type, file, "BurnSmokeFX");
    self->smokeParticlesPerSecond = block.GetReal("partsPerSec", 20);
    const auto color = [&](float (&out)[4], const char* rgb, const char* alpha) {
        const auto v = block.GetPoint3(rgb, {255,0,255});
        out[0] = v.x / 255;
        out[1] = v.y / 255;
        out[2] = v.z / 255;
        out[3] = block.GetReal(alpha, .2f);
    };
    color(self->smokeMinimumColor, "minColor", "minAlpha");
    color(self->smokeMaximumColor, "maxColor", "maxAlpha");
    self->smokeMinimumDamage = block.GetReal("minDamage", 20) / 100;
}

void ConfigurePhysicalNeon(NativeVehicleImpactEffects* self, const foundation::DataBlock& block) {
    normalColor(self->neonColor, block.GetColor("color", {255,0,255,255}));
    self->neonAngularFrequency = 6.28318548f / block.GetReal("period", .5f);
}

void ConfigurePhysicalFactoryEffects(NativeVehicleImpactEffects* self,
    const foundation::DataBlock& properties, const foundation::DataBlock& projector,
    const foundation::DataBlock& exhaust) {
    resizeFlames(*self);
    ConfigurePhysicalFactoryParticles(self, properties);
    if (self->projectorNode) {
        if (!projector.GetBool("use", true)) self->projectorNode = nullptr;
        auto* p = self->projectorParameters;
        p[0] = projectorAngle(projector.GetReal("azimuth", 20));
        p[1] = projectorAngle(projector.GetReal("elevation", 20));
        p[2] = projector.GetReal("nearDistance", 6);
        p[4] = projector.GetReal("farDistance", 200);
        p[3] = projector.GetReal("brightness", 11);
    }
    auto real = [&](const char* key, float fallback) { return exhaust.GetReal(key, fallback); };
    auto color = [&](const char* key, foundation::Color32 fallback) { return exhaust.GetColor(key, fallback); };
    configureExhaust(*self, exhaust.GetBool("Enable", true), real, color, false);
    loadSharedEffects(*self);
}

// The scene loader passes the original INI handle through the effect table.
void __fastcall LoadPhysicalEffects(NativeVehicleImpactEffects* self, void*, void* ini) {
    resizeFlames(*self);
    if (!ini) return;
    ReleaseVehicleAttachedParticles(self);
    auto section = [&](const char* name) { SelectPhysicalIniSection(ini, nullptr, name); };
    auto emitter = [&](const char* fallback, const char* name) {
        auto* type = PhysicalIniString(ini, nullptr, "classname", "AdvancedJeepDustEntity");
        auto* file = PhysicalIniString(ini, nullptr, "file", fallback);
        return createEmitter(type, file, name);
    };
    section("dust");
    self->dust = emitter("td/ps/dust.ps", "JeepDustFX");
    section("splash");
    self->splash = emitter(nullptr, "JeepSplashFX");
    section("exhaust");
    setChannels(*self);
    auto real = [&](const char* key, float fallback) { return PhysicalIniReal(ini, nullptr, key, fallback); };
    auto color = [&](const char* key, foundation::Color32 fallback) {
        std::uint32_t bits;
        std::memcpy(&bits, &fallback, sizeof(bits));
        foundation::Color32 result;
        PhysicalIniColor(ini, nullptr, &result, key, bits);
        return result;
    };
    if (self->projectorNode) {
        section("projector");
        if (!PhysicalIniBool(ini, nullptr, "use", 1)) self->projectorNode = nullptr;
        auto* p = self->projectorParameters;
        p[0] = float(real("wk", .8f));
        p[1] = float(real("hk", .8f));
        p[2] = float(real("zn", 6));
        p[4] = float(real("zf", 200));
        p[3] = float(real("r", 11));
    }
    section("exhaust");
    configureExhaust(*self, PhysicalIniBool(ini, nullptr, "exhaust_enable", 1) != 0, real, color, true);
    loadSharedEffects(*self);
}
void PostInitializePhysicalFactoryEffects(NativePhysicalFactoryCar* self) {
    PostInitializePhysicalFactoryGeometry(self);
    const auto& definition = ProfileObject(*self->definition);
    const auto* propertyName = GameVehicleFactory::Required().state.propertyName;
    const auto& properties = effectsChild(definition, propertyName);
    const auto& helpers = effectsChild(definition, "helpers");
    const auto& projector = effectsChild(helpers, "projector");
    const auto& exhaust = effectsChild(definition, "exhaust");
    ConfigurePhysicalFactoryEffects(self->base.effects, properties, projector, exhaust);
    ConfigurePhysicalWindows(self->base.property);
    GameVehicleFactory::Required().PhysicsConfiguration().SelectSection("sfx");
    if (!self->base.field9b8) {
        auto* allocator = lrc_score_host::scoreAllocator;
        auto* auxiliary = static_cast<NativePhysicalCarAuxiliary*>(
            allocator->methods->allocate(allocator, 0x1c));
        if (auxiliary) constructAuxiliary(auxiliary, reinterpret_cast<NativeScoreVehicle*>(self));
        self->base.field9b8 = auxiliary;
    }
    QueryFactoryVisualResource(reinterpret_cast<NativeActorSceneInstance*>(self->base.base.base.setup));
    self->base.fields934[0] = 0;
    self->base.fields934[1] = 0;
}
}
