#include "GameVehicleFactoryHelpers.h"
#include "GameVehicleFactoryVisual.h"
#include "GameVehicleObjectSounds.h"
#include "GameVehicleEngineSounds.h"
#include "GameGarageVisualServices.h"
#include "GamePlayerActors.h"
#include "integration/GameFoundationBridge.h"
#include <cstdarg>
#include <cstring>

namespace {
using namespace lrc::game;
#include "GameVehicleFactoryHelperConstants.inc"
GameVehicleFactory* helperFactory;

struct CapturedHelperName {
    NativeScoreString value{0, 0, nullptr, lrc_score_host::stringAllocator};
    explicit CapturedHelperName(const char* source) {
        //The two loader call sites capture009b6a34 directly, without a lazy getter.
        if (!source) return;
        const auto count = static_cast<std::int32_t>(std::strlen(source) + 1u);
        auto* allocator = value.allocator;
        auto* data = static_cast<char*>(allocator->methods->reallocate(allocator, nullptr, count));
        const auto capacity = allocator->methods->blockSize(allocator, data);
        if (!data) return;
        value = {static_cast<std::int32_t>(capacity), count, data, allocator};
        std::memmove(data, source, count);
    }
    ~CapturedHelperName() {
        if (value.characters) value.allocator->methods->release(value.allocator, value.characters);
    }
    const char* text() const { return value.characters && value.count > 0 ? value.characters : ""; }
    bool begins(const char* prefix) const { //00795e64,byte comparison until prefix NUL
        auto* data = reinterpret_cast<const unsigned char*>(text());
        auto* pattern = reinterpret_cast<const unsigned char*>(prefix);
        while (*pattern) {
            if (*data++ != *pattern++) return false;
        }
        return true;
    }
    bool ends(const char* suffix) const { //00795eb4 constructs an owned copy of the suffix region
        const auto* data = text();
        const auto sourceLength = std::strlen(data);
        const auto suffixLength = std::strlen(suffix);
        if (sourceLength < suffixLength) return false;
        //The native function repeats both scans after its length comparison.
        const auto offset = std::strlen(data) - std::strlen(suffix);
        CapturedHelperName tail(data + offset);
        return std::strcmp(tail.text(), suffix) == 0;
    }
};

static std::int32_t __fastcall helperInsertArray(void** entries, std::int32_t* capacity,
    std::int32_t* count, NativeScoreAllocator* allocator, std::int32_t at,
    std::int32_t added, std::int32_t stride, const void* source, std::int32_t growth) {
    return lrc_score_host::insertArray(entries, capacity, count, allocator,
        at, added, stride, source, growth);
}
static void __fastcall helperDiagnosticContext(const char* path, std::int32_t line) {
    GameFoundationBridge::Required().Diagnostics().SetContext(path, line);
}
static void __cdecl helperDiagnosticFatal(const char* text, ...) {
    va_list arguments;
    va_start(arguments, text);
    GameFoundationBridge::Required().Diagnostics().VFatal(1, text,
        reinterpret_cast<const unsigned char*>(arguments));
    va_end(arguments);
}
static std::uint8_t __fastcall helperEnsurePhysics(GameVehicleFactory* self, void*) {
    return self->EnsurePhysicsConfiguration();
}
static void __fastcall helperSelectIniSection(GameVehicleFactory* self, void*, const char* section) {
    self->PhysicsConfiguration().SelectSection(section);
}
static const char* __fastcall helperIniString(GameVehicleFactory* self, void*,
    const char* key, const char* fallback) {
    return self->PhysicsConfiguration().GetString(key, fallback);
}
__declspec(naked) void __fastcall normalizeWindow(NativePhysicalCarPropertyStorage*,
    NativeDriverTransformOwner*, std::int32_t) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        SUB ESP,0x30
        PUSH EBX
        PUSH ESI
        PUSH EDI
        MOV dword ptr [EBP-0x28],ECX
        MOV EBX,EDX
        MOV EAX,dword ptr [EBP+8]
        MOV dword ptr [EBP-0x24],EAX
#include "GameVehicleFactoryHelperwindow_normal.inc"
        POP EDI
        POP ESI
        POP EBX
        MOV ESP,EBP
        POP EBP
        RET 4
    }
}
__declspec(naked) void __fastcall configureWindows(NativePhysicalCarPropertyStorage*, void*) {
    __asm {
#include "GameVehicleFactoryHelper004c9abc.inc"
    }
}
}

namespace lrc::game {

void ConfigurePhysicalFactorySounds(NativePhysicalFactoryCar* self,
    const foundation::DataBlock& document) {
    auto& empty = GamePlayerCarServices::Required().EmptyBlock();
    const auto* block = document.GetBlockByName("Sounds"); //009dd128
    if (!block) block = &empty;
    auto* mode = GameGarageVisualServices::Required().state.mode; //00931ec0
    if (mode->methods->mode(mode) != 1) return;
    auto& objectSounds = GameVehicleObjectSounds::Required();
    if (!objectSounds.state.system) return; //00930b5c
    auto& physical = self->base.base;
    physical.sounds.engine = CreatePhysicalEngineSound(block->GetStr("Engine", "car_7th"),
        self->enabled, "resources/cars/enginesnd.blk"); //name/default/file9dd130/138/140
    if (self->enabled)
        physical.sounds.exhaust = CreatePhysicalExhaustSound(
            block->GetStr("Exhaust", ""), self->enabled);
    else physical.sounds.exhaust = nullptr;
    physical.sounds.horn = objectSounds.Load(block->GetStr("Horn", nullptr), 0);
    physical.sounds.alarm = objectSounds.Load(block->GetStr("Alarm", nullptr), 1);
    ConfigurePhysicalMaterialControlSounds(&physical.materialControl, self->enabled);
    auto& factory = GameVehicleFactory::Required();
    factory.PhysicsConfiguration().SelectSection("steering_sounds");
    physical.field468 = factory.PhysicsConfiguration().GetReal("soundK", physical.field468);
    factory.PhysicsConfiguration().SelectSection("wheel_rolling_sounds");
    physical.field470 = factory.PhysicsConfiguration().GetReal("soundK", physical.field470);
    ConfigurePhysicalMaterialSoundSelector(&physical.selector394,
        factory.PhysicsConfiguration(), "body_sliding_sounds");
    ConfigurePhysicalMaterialSoundSelector(&physical.selector3ac,
        factory.PhysicsConfiguration(), "body_kick_sounds");
}

void LoadPhysicalAttachedHelpers(NativeVehicleImpactEffects* self,
    const foundation::DataBlock& helpers) {
    auto* car = reinterpret_cast<NativePhysicalFactoryCar*>(self->vehicle);
    for (std::int32_t at = 0;; ++at) {
        const auto* block = helpers.GetBlock(at);
        if (!block) return;
        CapturedHelperName name(block->BlockName());
        if (name.begins(helperString009bf250)) {
            auto* helper = CreatePhysicalFactoryHelper(car, *block);
            self->projectorNode = reinterpret_cast<std::uintptr_t>(helper); //004625fc pointer word+20
        } else if (name.begins(helperString009dd634)) {
            const auto minimum = block->GetPoint3(helperString009dd624, {0, 0, 0});
            const auto maximum = block->GetPoint3(helperString009dd62c, {0, 0, 0});
            NativePhysicalHelperBounds bounds{{minimum.x, minimum.y, minimum.z},
                {maximum.x, maximum.y, maximum.z}};
            auto* helper = CreatePhysicalFactoryHelper(car, *block);
            AddPhysicalShadowHelper(self, nullptr, helper, &bounds);
        } else if (name.begins(helperString009c6d64)) {
            auto* helper = CreatePhysicalFactoryHelper(car, *block);
            AddPhysicalExhaustHelper(self, nullptr, helper);
        }
    }
}
void LoadPhysicalWindowHelpers(NativePhysicalCarPropertyStorage* self,
    const foundation::DataBlock& helpers) {
    auto* car = reinterpret_cast<NativePhysicalFactoryCar*>(self->vehicle);
    //005655d7 keeps the vehicle pointer word as the initial index. The invalid
    //name diagnostic can return and then continues with that same native word.
    auto selected = static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(self->vehicle));
    for (std::int32_t at = 0;; ++at) {
        const auto* block = helpers.GetBlock(at);
        if (!block) return;
        CapturedHelperName name(block->BlockName());
        if (!name.begins(helperString009cbf28)) continue;
        auto* helper = CreatePhysicalFactoryHelper(car, *block);
        if (name.ends(helperString009cbf20)) selected = 1;
        else if (name.ends(helperString009cbf18)) selected = 2;
        else if (name.ends(helperString009cbf10)) selected = 0;
        else if (name.ends(helperString009cbf08)) selected = 3;
        else {
            helperDiagnosticContext(helperString009dc8a0, 0x6d5);
            helperDiagnosticFatal(helperString009cbee8, name.text());
        }
        normalizeWindow(self, helper, selected);
    }
}
void ConfigurePhysicalWindows(NativePhysicalCarPropertyStorage* self) {
    helperFactory = &GameVehicleFactory::Required();
    configureWindows(self, nullptr);
}
std::int32_t __fastcall FindPhysicalWindowVisualName(NativePhysicalCarPropertyStorage* self,
    void*, const char* name) {
    if (!name || !*name) return -1;
    auto* physical = reinterpret_cast<NativePhysicalObjectStorage*>(self->vehicle);
    auto* scene = static_cast<NativeActorSceneInstance*>(physical->setup);
    auto* visual = reinterpret_cast<NativeGarageVisualResource*>(scene->resource);
    return FindNativeGameName(*visual->names, name);
}
__declspec(naked) void __fastcall SetPhysicalVisualNodeExcluded(NativeGarageVisualResource*,
    void*, std::int32_t, std::uint8_t) {
    __asm {
#include "GameVehicleFactoryHelper0068c814.inc"
    }
}
__declspec(naked) std::int32_t __fastcall AddPhysicalExhaustHelper(NativeVehicleImpactEffects*,
    void*, NativeDriverTransformOwner*) {
    __asm {
#include "GameVehicleFactoryHelper00463000.inc"
    }
}
__declspec(naked) std::int32_t __fastcall AddPhysicalShadowHelper(NativeVehicleImpactEffects*,
    void*, NativeDriverTransformOwner*, const NativePhysicalHelperBounds*) {
    __asm {
#include "GameVehicleFactoryHelper0046317c.inc"
    }
}

}
