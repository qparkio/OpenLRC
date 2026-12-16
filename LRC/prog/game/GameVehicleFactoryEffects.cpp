#include "GameVehicleFactoryEffects.h"
#include "GameVehicleFactoryGeometry.h"
#include "GameVehicleFactoryHelpers.h"
#include "GameVehicleFactoryVisual.h"
#include "GameVehicleSceneServices.h"
#include "UserPrefs.h"
#include "memory/MathCpuDispatch.h"
#include <cstdarg>
#include <cstring>

namespace {
using namespace lrc;
using namespace lrc::game;
#include "GameVehicleFactoryEffectConstants.inc"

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
        return value.characters && value.count > 0 ? value.characters : effectsText009bc520;
    }
};

float __fastcall effectsBlockReal(const foundation::DataBlock* block, void*, const char* key,
    float fallback) { return block->GetReal(key, fallback); } //00687524,RET08,liveST0
std::uint8_t __fastcall effectsBlockBool(const foundation::DataBlock* block, void*, const char* key,
    std::uint8_t fallback) { return block->GetBool(key, fallback); } //0068744c,RET08
std::int32_t __fastcall effectsBlockInteger(const foundation::DataBlock* block, void*,
    const char* key, std::int32_t fallback) { return block->GetInt(key, fallback); }
const char* __fastcall effectsBlockString(const foundation::DataBlock* block, void*,
    const char* key, const char* fallback) { return block->GetStr(key, fallback); }
foundation::DataBlock* __fastcall effectsGetOrAddBlock(foundation::DataBlock* block, void*,
    const char* name) { return &block->GetOrAddBlock(name); }
std::uint32_t* __fastcall effectsBlockColor(const foundation::DataBlock* block, void*,
    std::uint32_t* result, const char* key, std::uint32_t fallback) {
    foundation::Color32 color;
    std::memcpy(&color, &fallback, 4);
    color = block->GetColor(key, color);
    std::memcpy(result, &color, 4);
    return result;
}
NativeScoreVector* __fastcall effectsBlockPoint3(const foundation::DataBlock* block, void*,
    NativeScoreVector* result, const char* key, const NativeScoreVector* fallback) {
    const auto value = block->GetPoint3(key, {fallback->x, fallback->y, fallback->z});
    result->x = value.x;
    result->y = value.y;
    result->z = value.z;
    return result;
}
NativeVehicleEffectEntity* __fastcall effectsCreateEntity(const char* prototype,
    const char* resourcePath, const char* texture, std::uint8_t addToWorld) {
    return GameVehicleEffectServices::Required().Create(prototype, resourcePath, texture, addToWorld);
}
void __fastcall effectsDiagnosticContext(const char* path, std::int32_t line) {
    GameFoundationBridge::Required().Diagnostics().SetContext(path, line);
}
void __cdecl effectsDiagnosticFatal(const char* text, ...) {
    va_list arguments;
    va_start(arguments, text);
    GameFoundationBridge::Required().Diagnostics().VFatal(1, text,
        reinterpret_cast<const unsigned char*>(arguments));
    va_end(arguments);
}
void __cdecl effectsInitializeMathCpu() {
    math::InitializeMathCpu(UserPreferenceServices::Required().mathCpuClassification); //007d00f0
}
//These ABI leaves preserve the already recovered Engine algorithm's live ST0.
//Its public uint64 output bridge would add an unobserved final binary64 store.
//No Engine source is changed and009b7508 remains the canonical shared reference.
__declspec(naked) void __fastcall effectsAtanX87(const std::uint64_t*) {
    __asm {
#include "GameVehicleFactoryEffect007b2c5c.inc"
    }
}
__declspec(naked) void __cdecl effectsAtanDouble(double) {
    __asm {
#include "GameVehicleFactoryEffect007abe30.inc"
    }
}
__declspec(naked) void __fastcall effectsValueVariation(float*, void*,
    const foundation::DataBlock*, float, float) {
    __asm {
#include "GameVehicleFactoryEffect0067acb8.inc"
    }
}
__declspec(naked) void __fastcall effectsConfigureTrash(NativeTrashParameters*, void*,
    foundation::DataBlock*) {
    __asm {
#include "GameVehicleFactoryEffect00465520.inc"
    }
}
__declspec(naked) void __fastcall effectsConfigureBurnSmoke(NativeVehicleImpactEffects*, void*,
    const foundation::DataBlock*) {
    __asm {
#include "GameVehicleFactoryEffect00466934.inc"
    }
}
__declspec(naked) void __fastcall effectsConfigureNeon(NativeVehicleImpactEffects*, void*,
    const foundation::DataBlock*) {
    __asm {
#include "GameVehicleFactoryEffect00466878.inc"
    }
}
void __fastcall effectsConfigureParticles(NativeVehicleImpactEffects* self, void*,
    const foundation::DataBlock* block) { ConfigurePhysicalFactoryParticles(self, *block); }
__declspec(naked) void __fastcall effectsConfigureNumeric(NativeVehicleImpactEffects*, void*,
    const foundation::DataBlock*, const foundation::DataBlock*, const foundation::DataBlock*) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        SUB ESP,0x110
        MOV dword ptr [EBP-0x54],EDI
        MOV dword ptr [EBP-0x50],ESI
        MOV dword ptr [EBP-0x4c],EBX
#include "GameVehicleFactoryEffectnumeric.inc"
effectsNumericDone:
        MOV EDI,dword ptr [EBP-0x54]
        MOV ESI,dword ptr [EBP-0x50]
        MOV EBX,dword ptr [EBP-0x4c]
        MOV ESP,EBP
        POP EBP
        RET 0xc
    }
}
void constructAuxiliary(NativePhysicalCarAuxiliary* self, NativeScoreVehicle* vehicle) {
    self->vehicle = vehicle; //004c5158,all and only the observed stores
    self->field04 = -1;
    self->field08 = 0;
    self->field0c = 0;
    self->fields10[0] = self->fields10[1] = self->fields10[2] = 0;
}
void __fastcall initializeAuxiliary(NativePhysicalCarAuxiliary*) {} //004c517c,plainRET
}

namespace lrc::game {
void ConfigurePhysicalFactoryParticles(NativeVehicleImpactEffects* self,
    const foundation::DataBlock& document) {
    ReleaseVehicleAttachedParticles(self);
    {
        const auto& dust = effectsChild(document, effectsText009dd600);
        CapturedEffectConfigurationString prototype(dust.GetStr(effectsText009dd608,
            effectsText009c7024));
        CapturedEffectConfigurationString texture(dust.GetStr(effectsText009dd614,
            effectsText009c703c));
        self->dust = reinterpret_cast<NativeVehicleEffectReference*>(
            GameVehicleEffectServices::Required().Create(prototype.text(), texture.text(),
                effectsText009c704c, 1));
    }
    {
        const auto& splash = effectsChild(document, effectsText009dd61c);
        CapturedEffectConfigurationString prototype(splash.GetStr(effectsText009dd608,
            effectsText009c7024));
        CapturedEffectConfigurationString texture(splash.GetStr(effectsText009dd614,
            effectsText009bc520));
        self->splash = reinterpret_cast<NativeVehicleEffectReference*>(
            GameVehicleEffectServices::Required().Create(prototype.text(), texture.text(),
                effectsText009c7060, 1));
    }
    for (std::int32_t index = 0; index < self->vehicle->wheelCount; ++index)
        reinterpret_cast<NativePhysicalSceneWheel*>(self->vehicle->wheels)[index].effectIndex = index + 1;
}
void ConfigurePhysicalTrashParameters(NativeTrashParameters* self, foundation::DataBlock& block) {
    effectsConfigureTrash(self, nullptr, &block);
}
void ConfigurePhysicalTrashContainer(NativeVehicleImpactEffectData* self, foundation::DataBlock& block) {
    ConfigurePhysicalTrashParameters(&self->sliding, block.GetOrAddBlock(effectsText009c70e4));
    ConfigurePhysicalTrashParameters(&self->trash, block.GetOrAddBlock(effectsText009c70ec));
    ConfigurePhysicalTrashParameters(&self->kill, block.GetOrAddBlock(effectsText009c70f4));
    ConfigurePhysicalTrashParameters(&self->windows, block.GetOrAddBlock(effectsText009c70fc));
}
void ConfigurePhysicalAttachedTrash(NativeVehicleImpactEffects* self, foundation::DataBlock& block) {
    ReleaseVehicleAttachedTrash(self);
    const auto* prototype = block.GetStr(effectsText009c6d6c, effectsText009c6d78);
    const auto* texture = block.GetStr(effectsText009c6d8c, effectsText009c6d94);
    self->source = reinterpret_cast<NativeTrashSource*>(GameVehicleEffectServices::Required().Create(
        prototype, texture, effectsText009c6dac, 1));
    auto* allocator = lrc_score_host::temporaryAllocator;
    auto* data = static_cast<NativeVehicleImpactEffectData*>(allocator->methods->allocate(allocator, 0x1c0));
    if (data) {
        auto* words = reinterpret_cast<std::uint32_t*>(data);
        for (std::int32_t record = 0; record < 4; ++record) {
            const auto at = record * 0x70 / 4;
            words[at + 0x64/4] = 0;
            words[at + 0x54/4] = 0;
            words[at + 0x50/4] = 0;
            words[at + 0x68/4] = 0;
            words[at + 0x6c/4] = 0;
        }
    }
    self->data = data;
    ConfigurePhysicalTrashContainer(data, block); //native also calls through after a null allocation
}
void ConfigureGameEffectValueVariation(float* values, const foundation::DataBlock& block,
    float defaultValue, float defaultVariation) {
    effectsValueVariation(values, nullptr, &block, defaultValue, defaultVariation);
}
void ConfigurePhysicalBurnSmoke(NativeVehicleImpactEffects* self, const foundation::DataBlock& block) {
    effectsConfigureBurnSmoke(self, nullptr, &block);
}
void ConfigurePhysicalNeon(NativeVehicleImpactEffects* self, const foundation::DataBlock& block) {
    effectsConfigureNeon(self, nullptr, &block);
}
void ConfigurePhysicalFactoryEffects(NativeVehicleImpactEffects* self,
    const foundation::DataBlock& properties, const foundation::DataBlock& projector,
    const foundation::DataBlock& exhaust) {
    effectsMathClassification = &UserPreferenceServices::Required().mathCpuClassification;
    effectsConfigureNumeric(self, nullptr, &properties, &projector, &exhaust);
    foundation::DataBlock settings;
    GamePlayerCarServices::Required().LoadBlock(settings, effectsText009be5f4);
    ConfigurePhysicalAttachedTrash(self, settings.GetOrAddBlock(effectsText009c6ff4));
    ConfigurePhysicalBurnSmoke(self, settings.GetOrAddBlock(effectsText009c7000));
    ConfigurePhysicalNeon(self, settings.GetOrAddBlock(effectsText009c7010));
    const auto* dust = self->dust;
    const auto* smoke = self->burnSmoke;
    self->activeDust = const_cast<NativeVehicleEffectReference*>(dust);
    auto* splash = self->splash;
    auto* source = self->source6c;
    self->activeBurnSmoke = const_cast<NativeVehicleEffectReference*>(smoke);
    auto* trash = self->source;
    self->activeSplash = splash;
    self->activeSource6c = source;
    self->activeTrash = trash;
}
void PostInitializePhysicalFactoryEffects(NativePhysicalFactoryCar* self) {
    PostInitializePhysicalFactoryGeometry(self);
    const auto& definition = ProfileObject(*self->definition);
    const auto* propertyName = GameVehicleFactory::Required().state.propertyName;
    const auto& properties = effectsChild(definition, propertyName);
    const auto& helpers = effectsChild(definition, effectsText009dcca8);
    const auto& projector = effectsChild(helpers, effectsText009bf250);
    const auto& exhaust = effectsChild(definition, effectsText009c6d64);
    ConfigurePhysicalFactoryEffects(self->base.effects, properties, projector, exhaust);
    ConfigurePhysicalWindows(self->base.property);
    GameVehicleFactory::Required().PhysicsConfiguration().SelectSection(effectsText009c81f4);
    if (!self->base.field9b8) {
        auto* allocator = lrc_score_host::scoreAllocator;
        auto* auxiliary = static_cast<NativePhysicalCarAuxiliary*>(
            allocator->methods->allocate(allocator, 0x1c));
        if (auxiliary) constructAuxiliary(auxiliary, reinterpret_cast<NativeScoreVehicle*>(self));
        self->base.field9b8 = auxiliary;
        initializeAuxiliary(auxiliary);
    }
    QueryFactoryVisualResource(reinterpret_cast<NativeActorSceneInstance*>(self->base.base.base.setup));
    self->base.fields934[0] = 0;
    self->base.fields934[1] = 0;
}
}
