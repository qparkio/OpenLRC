#include "GameVehicleObjectSounds.h"
#include "GameVehiclePhysicalStorage.h"
#include "ScoreReplayServices.h"
#include "GamePlayerCar.h"
#include "GameVehicleFactory.h"
#include "car/VehicleScoreDamage.h"
#include "recovery/physical_materials.h"
#include "integration/GameFoundationBridge.h"
#include "recovery/foundation_datablock.h"
#include <cstring>
#include <stdexcept>

namespace {
lrc::game::GameVehicleObjectSounds* activeObjectSounds = nullptr;
void __fastcall destroySound(NativeVehicleObjectSound* self, void*, std::uint32_t flags) {
    lrc::game::DestroyVehicleObjectSound(self, flags);
}
const NativeVehicleObjectSoundMethods objectSoundMethods{
    reinterpret_cast<decltype(NativeVehicleObjectSoundMethods::destroy)>(&destroySound)
};
const char* text(const NativeScoreString& value) {
    return value.characters && value.count > 0 ? value.characters : "";
}
void initializeDefinitionString(NativeScoreString& value) {
    value.capacity = value.count = 0;
    value.characters = nullptr;
    value.allocator = lrc_score_host::stringAllocator; //capture009b6a34, no lazy getter
    lrc_score_host::assignString(&value, "");
}
void releaseDefinitionString(NativeScoreString& value) {
    if (value.characters) value.allocator->methods->release(value.allocator, value.characters);
}
void initializeDefinition(NativeVehicleObjectSoundDefinition& value) {
    initializeDefinitionString(value.name);
    try { initializeDefinitionString(value.path); }
    catch (...) { releaseDefinitionString(value.name); throw; }
    value.looping = value.pitch = 0;
    value.sound = nullptr;
    value.field28 = 1.0f;
    value.minimumDistance = 0.0f;
    value.maximumDistance = 1.0f;
    //The two padding bytes at+22 remain unwritten.
}
std::int32_t appendDefinition(NativeVehicleObjectSoundDefinitions& table) {
    auto at = table.count;
    if (table.capacity >= table.count + 1) {
        ++table.count;
    } else {
        auto requested = table.count + 1;
        if (requested <= table.capacity + 8) requested = table.capacity + 8;
        auto* allocator = table.allocator;
        auto* old = table.entries;
        const auto lowByte = static_cast<std::uint8_t>(allocator->methods->hasCapacity(
            allocator, old, requested * 0x34));
        const auto bytes = allocator->methods->blockSize(allocator, old);
        if (lowByte) {
            //00691c33 explicitly MOVZX ECX,CL then stores ECX as entries.
            //Keep this original low-byte allocation quirk; it is not realloc.
            at = table.count;
            table.capacity = bytes / 0x34;
            table.entries = reinterpret_cast<NativeVehicleObjectSoundDefinition*>(
                static_cast<std::uintptr_t>(lowByte));
            ++table.count;
        } else {
            at = lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
                &table.capacity, &table.count, allocator, table.count, 1, 0x34, nullptr, 8);
        }
    }
    if (at >= 0) {
        auto* record = table.entries + at;
        if (record) initializeDefinition(*record);
    }
    return at; //the native caller still addresses this index if insertion failed
}
static const std::uint32_t volumeZero = 0x00000000u; //009042e4
static const std::uint32_t volumeScale = 0x3c23d70au; //009042ec
static const std::uint32_t volumeMinusOne = 0xbf800000u; //009042f0
static const std::uint32_t volumeOne = 0x3f800000u; //009042e0
//00691fd3..00692016: preserve both rounding stores and sign-bit masks.
__declspec(naked) float __fastcall definitionVolume(std::int32_t) {
    __asm {
        PUSH ECX
        FILD dword ptr [ESP]
        FMUL dword ptr [volumeScale]
        FADD dword ptr [volumeZero]
        FSTP dword ptr [ESP]
        MOV EDX,dword ptr [ESP]
        MOV EAX,EDX
        NOT EAX
        SAR EAX,31
        AND EDX,EAX
        MOV dword ptr [ESP],EDX
        FLD dword ptr [volumeMinusOne]
        FADD dword ptr [ESP]
        FSTP dword ptr [ESP]
        MOV EDX,dword ptr [ESP]
        MOV EAX,EDX
        SAR EAX,31
        AND EDX,EAX
        MOV dword ptr [ESP],EDX
        FLD dword ptr [volumeOne]
        FADD dword ptr [ESP]
        ADD ESP,4
        RET
    }
}
}
namespace lrc::game {
GameVehicleObjectSounds::~GameVehicleObjectSounds() { Deactivate(); }
void GameVehicleObjectSounds::Activate() {
    if (activeObjectSounds && activeObjectSounds != this)
        throw std::logic_error("A native vehicle object sound owner is already active");
    activeObjectSounds = this;
}
void GameVehicleObjectSounds::Deactivate() noexcept {
    if (activeObjectSounds == this) activeObjectSounds = nullptr;
}
GameVehicleObjectSounds& GameVehicleObjectSounds::Required() {
    if (!activeObjectSounds) throw std::logic_error("Native vehicle object sounds are not composed");
    return *activeObjectSounds;
}
void GameVehicleObjectSounds::ClearDefinitions() {
    for (std::int32_t index = 0; index < state.definitions.count; ++index) {
        auto* definition = state.definitions.entries + index;
        if (definition->sound) {
            imports.releaseSound(definition->sound);
            definition->sound = nullptr;
        }
        releaseDefinitionString(definition->path);
        releaseDefinitionString(definition->name);
    }
    auto* entries = state.definitions.entries;
    if (entries) state.definitions.allocator->methods->release(state.definitions.allocator, entries);
    state.definitions.entries = nullptr;
    state.definitions.capacity = state.definitions.count = 0;
}
void GameVehicleObjectSounds::LoadDefinitions(const char* filename) {
    foundation::DataBlock root;
    auto& garage = GamePlayerCarServices::Required();
    if (!garage.LoadBlock(root, filename)) {
        auto& diagnostic = GameFoundationBridge::Required().Diagnostics();
        diagnostic.SetContext("../..\\prog/engine/core\\physSoundsFmod.cpp", 0x60);
        diagnostic.FatalWithShutdown("PhysMat sounds: cannot load '%s'!", filename);
    }
    auto& empty = garage.EmptyBlock(); //reset before capturing the presets fallback
    const auto* presets = root.GetBlockByName("presets");
    if (!presets) presets = &empty;
    ClearDefinitions();
    for (std::int32_t index = 0; index < root.BlockCount(); ++index) {
        const auto* block = root.GetBlock(index);
        const auto* blockName = block->BlockName();
        if (blockName && std::strcmp(blockName, "presets") == 0) continue;
        const auto recordIndex = appendDefinition(state.definitions);
        auto* definition = state.definitions.entries + recordIndex;
        lrc_score_host::assignString(&definition->name, blockName);
        lrc_score_host::assignString(&definition->path, block->GetStr("file", nullptr));
        const auto* presetName = block->GetStr("preset", nullptr);
        const auto* parameters = presetName ? presets->GetBlockByName(presetName) : nullptr;
        if (!parameters) parameters = block;
        definition->looping = parameters->GetBool("repeat", false);
        definition->pitch = parameters->GetBool("pitch", false);
        definition->minimumDistance = parameters->GetReal("mindist", 0.0f);
        definition->maximumDistance = parameters->GetReal("maxdist", 10.0f);
        definition->field28 = definitionVolume(parameters->GetInt("vol", 100));
        definition->sound = nullptr;
    }
}
NativeVehicleObjectSound* ConstructVehicleObjectSound(NativeVehicleObjectSound* self,
    NativeVehicleObjectSoundDefinition* definition) {
    self->methods = &objectSoundMethods;
    self->field08 = 0;
    self->sound = definition->sound;
    self->channel = nullptr;
    self->looping = definition->looping;
    self->field0c = definition->field28;
    return self; //native padding bytes remain unwritten
}
void DestroyVehicleObjectSound(NativeVehicleObjectSound* self, std::uint32_t flags) {
    self->methods = &objectSoundMethods;
    if (self->channel) GameVehicleObjectSounds::Required().imports.stopChannel(self->channel);
    //The destructor leaves the channel field intact and never releases the
    //cached FMOD Sound. Cache ownership is distinct from this0x18 wrapper.
    if (flags & 1u) lrc_score_host::releaseAnyMemory(self);
}
NativeVehicleObjectSound* GameVehicleObjectSounds::Load(const char* name, std::uint8_t looping) {
    if (!name || !*name || !state.system) return nullptr;
    for (std::int32_t index = 0; index < state.definitions.count; ++index) {
        auto* definition = state.definitions.entries + index;
        if (::_stricmp(name, text(definition->name)) != 0) continue;
        if (definition->looping != looping) return nullptr;
        if (!definition->sound) {
            if (imports.createSound(state.system, text(definition->path), 0x280050,
                    nullptr, &definition->sound) != 0) {
                definition->sound = nullptr;
            } else {
                imports.setSoundLoopCount(definition->sound, looping ? -1 : 0);
                imports.setSound3DMinMaxDistance(definition->sound,
                    definition->minimumDistance, definition->maximumDistance);
            }
        }
        if (!definition->sound) return nullptr;
        auto* allocator = lrc_score_host::temporaryAllocator;
        auto* result = static_cast<NativeVehicleObjectSound*>(
            allocator->methods->allocate(allocator, 0x18));
        if (result) ConstructVehicleObjectSound(result, definition);
        return result;
    }
    return nullptr;
}
void ConfigurePhysicalMaterialSoundSelector(NativePhysicalMaterialSelector* selector,
    foundation::IniReader& ini, const char* section) {
    //0069125c deletes each occupied slot, then publishes null through the
    //possibly changed native entries pointer. The table storage itself stays.
    for (std::int32_t index = 0; index < selector->classes.count; ++index) {
        auto* value = selector->classes.entries[index];
        if (value) {
            value->methods->destroy(value, 1);
            selector->classes.entries[index] = nullptr;
        }
    }
    auto* fallback = selector->defaultSelection;
    if (fallback) {
        fallback->methods->destroy(fallback, 1);
        selector->defaultSelection = nullptr;
    }
    ini.SelectSection(section);
    const auto* defaultName = ini.GetString("__default", nullptr); //009f9dac
    NativeVehicleObjectSound* defaultSound = nullptr;
    if (defaultName) defaultSound = GameVehicleObjectSounds::Required().Load(defaultName, selector->enabled);
    //Both views describe the actual native deleting-destructor prefix. This
    //does not reinterpret a semantic Engine audio object as a native owner.
    selector->defaultSelection = reinterpret_cast<NativePhysicalMaterialSelection*>(defaultSound);
    for (std::int32_t index = 0; index < selector->classes.count; ++index) {
        selector->classes.entries[index] = nullptr;
        const auto* className = car::VehicleScoreDamageServices::Required().materials.ClassName(index);
        const auto* configuredName = ini.GetString(className, nullptr);
        if (configuredName) {
            auto* selected = GameVehicleObjectSounds::Required().Load(configuredName, selector->enabled);
            //Reload entries after the real loader/allocation calls, as native.
            selector->classes.entries[index] = reinterpret_cast<NativePhysicalMaterialSelection*>(selected);
        }
    }
}
void ConfigurePhysicalMaterialControlSounds(NativePhysicalMaterialControl* control,
    std::uint8_t enabled) {
    auto& factory = GameVehicleFactory::Required();
    ConfigurePhysicalMaterialSoundSelector(control->selectors,
        factory.PhysicsConfiguration(), "steering_sounds"); //009ca5a0
    if (!enabled) return;
    ConfigurePhysicalMaterialSoundSelector(control->selectors + 1,
        factory.PhysicsConfiguration(), "wheel_rolling_sounds"); //009ca5b0
    ConfigurePhysicalMaterialSoundSelector(control->selectors + 2,
        factory.PhysicsConfiguration(), "wheel_kick_sounds"); //009ca5c8
}
}

namespace lrc::game {
bool VehicleAlarmPlaying(NativeScoreVehicle* vehicle) {
    auto* sound = reinterpret_cast<NativePhysicalVehicleStorage*>(vehicle)->sounds.alarm;
    return sound && IsVehicleObjectSoundPlaying(sound);
}

void __fastcall SetVehicleAlarm(NativeScoreVehicle* vehicle, void*, std::uint8_t enabled) {
    auto* sound = reinterpret_cast<NativePhysicalVehicleStorage*>(vehicle)->sounds.alarm;
    if (!sound || (IsVehicleObjectSoundPlaying(sound) != 0) == (enabled != 0)) return;
    if (enabled) PlayVehicleObjectSound(sound, nullptr, 0);
    else StopVehicleObjectSound(sound);

    // The original sound notification ends in the empty 0070310c hook.
    // Preserve the recorder's vehicle lookup, without writing an extra event.
    auto& recorder = ScoreReplayServices::Required();
    if (recorder.RecordingEnabled()) recorder.VehicleIndex(vehicle);
}
}
