#include "GameVehicleFactoryHelpers.h"
#include "GameVehicleFactoryVisual.h"
#include "GameVehicleObjectSounds.h"
#include "GameVehicleEngineSounds.h"
#include "GameGarageVisualServices.h"
#include "GamePlayerActors.h"
#include "integration/GameFoundationBridge.h"
#include "GameVehiclePhysicalDamage.h"
#include "GamePhysicalVector.h"
#include <cstring>

namespace {
using namespace lrc::game;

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

void normalizeWindow(NativePhysicalCarPropertyStorage* self, NativeDriverTransformOwner* helper, int index) {
    auto& window = self->windows[index];
    window.position = vehicle_math::axis(helper->driverTransform, 3).store();
    window.normal = vehicle_math::axis(helper->driverTransform, 2).unit().store();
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
    auto& sounds = GameVehicleEngineSounds::Required();
    physical.sounds.engine = sounds.create("CarEngine", block->GetStr("Engine", "car_7th"));
    physical.sounds.exhaust = self->enabled ? sounds.create("Exhaust", block->GetStr("Exhaust", "")) : nullptr;
    physical.sounds.horn = objectSounds.Load(block->GetStr("Horn", nullptr), 0);
    physical.sounds.alarm = objectSounds.Load(block->GetStr("Alarm", nullptr), 1);
    ConfigurePhysicalMaterialControlSounds(&physical.materialControl, self->enabled);
    auto& factory = GameVehicleFactory::Required();
    factory.PhysicsConfiguration().SelectSection("steering_sounds");
    physical.slipScale = factory.PhysicsConfiguration().GetReal("soundK", physical.slipScale);
    factory.PhysicsConfiguration().SelectSection("wheel_rolling_sounds");
    physical.rollScale = factory.PhysicsConfiguration().GetReal("soundK", physical.rollScale);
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
        if (name.begins("projector")) {
            auto* helper = CreatePhysicalFactoryHelper(car, *block);
            self->projectorNode = helper;
        } else if (name.begins("shadowBox")) {
            const auto minimum = block->GetPoint3("lim0", {0, 0, 0});
            const auto maximum = block->GetPoint3("lim1", {0, 0, 0});
            NativePhysicalHelperBounds bounds{{minimum.x, minimum.y, minimum.z},
                {maximum.x, maximum.y, maximum.z}};
            auto* helper = CreatePhysicalFactoryHelper(car, *block);
            AddPhysicalShadowHelper(self, nullptr, helper, &bounds);
        } else if (name.begins("exhaust")) {
            auto* helper = CreatePhysicalFactoryHelper(car, *block);
            AddPhysicalExhaustHelper(self, nullptr, helper);
        }
    }
}
void LoadPhysicalWindowHelpers(NativePhysicalCarPropertyStorage* self,
    const foundation::DataBlock& helpers) {
    auto* car = reinterpret_cast<NativePhysicalFactoryCar*>(self->vehicle);
    for (std::int32_t at = 0;; ++at) {
        const auto* block = helpers.GetBlock(at);
        if (!block) return;
        CapturedHelperName name(block->BlockName());
        if (!name.begins("Window_pos")) continue;
        auto* helper = CreatePhysicalFactoryHelper(car, *block);
        int selected;
        if (name.ends("Left")) selected = 1;
        else if (name.ends("Right")) selected = 2;
        else if (name.ends("Front")) selected = 0;
        else if (name.ends("Rear")) selected = 3;
        else {
            auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
            diagnostics.SetContext("../..\\LRC/prog/resFactory\\Car.cpp", 0x6d5);
            diagnostics.FatalWithShutdown("Invalid window place name: '%s'", name.text());
            continue;
        }
        normalizeWindow(self, helper, selected);
    }
}
void ConfigurePhysicalWindows(NativePhysicalCarPropertyStorage* self) {
    auto& factory = GameVehicleFactory::Required();
    factory.EnsurePhysicsConfiguration();
    factory.PhysicsConfiguration().SelectSection("windows");
    auto find = [&](const char* key) {
        factory.EnsurePhysicsConfiguration();
        return FindPhysicalWindowVisualName(self, nullptr, factory.PhysicsConfiguration().GetString(key));
    };
    auto configure = [&](int index, const char* intact, const char* broken) {
        auto& window = self->windows[index];
        window.visualNames[0] = find(intact);
        window.visualNames[1] = find(broken);
        window.visualNames[2] = -1;
        window.position = {};
        window.normal = {0, 1, 0};
        window.state = window.visualNames[0] < 0 && window.visualNames[1] < 0 ? -1 : 0;
    };
    configure(0, "front", "frontBroken");
    configure(3, "rear", "rearBroken");
    configure(2, "right", "rightBroken");
    configure(1, "left", "leftBroken");
    for (int i = 0; i < 4; ++i) SetPhysicalWindow(self, nullptr, i, 0);
    // The driver's window starts lowered. Neither glass mesh is visible.
    SetPhysicalWindow(self, nullptr, 1, 2);
}

std::int32_t __fastcall FindPhysicalWindowVisualName(NativePhysicalCarPropertyStorage* self,
    void*, const char* name) {
    if (!name || !*name) return -1;
    auto* physical = reinterpret_cast<NativePhysicalObjectStorage*>(self->vehicle);
    auto* scene = static_cast<NativeActorSceneInstance*>(physical->setup);
    auto* visual = reinterpret_cast<NativeGarageVisualResource*>(scene->resource);
    return FindNativeGameName(*visual->names, name);
}
void __fastcall SetPhysicalVisualNodeExcluded(NativeGarageVisualResource* visual,
    void*, std::int32_t name, std::uint8_t excluded) {
    if (name < 0) return;
    for (int i = 0; i < visual->lodCount; ++i) {
        const auto& lods = visual->lods[i].resource->lods;
        // Only the first matching node in each list is toggled per resource.
        auto update = [&](auto member) {
            for (int j = 0; j < lods.count; ++j) {
                auto& nodes = lods.entries[j].*member;
                for (int k = 0; k < nodes.count; ++k) {
                    auto& node = nodes.entries[k];
                    if (node.nameId == name) {
                        node.excluded = excluded;
                        return;
                    }
                }
            }
        };
        update(&NativeGarageSceneLod::nodes);
        update(&NativeGarageSceneLod::secondaryNodes);
    }
}

std::int32_t __fastcall AddPhysicalExhaustHelper(NativeVehicleImpactEffects* effects,
    void*, NativeDriverTransformOwner* helper) {
    return effects->exhaustTransforms.append(helper->driverTransform);
}

std::int32_t __fastcall AddPhysicalShadowHelper(NativeVehicleImpactEffects* effects,
    void*, NativeDriverTransformOwner* helper, const NativePhysicalHelperBounds* bounds) {
    const auto& lo = bounds->minimum;
    const auto& hi = bounds->maximum;
    const NativePhysicalShadowHelper shadow{
        {{hi.x-lo.x, 0, 0, 0, hi.y-lo.y, 0, 0, 0, hi.z-lo.z, lo.x, lo.y, lo.z}}, helper};
    const int at = effects->shadows.append(shadow);
    if (at < 0) {
        auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext("../..\\LRC/prog/car\\carfx.cpp", 0x3f7);
        diagnostics.FatalWithShutdown("verify failed in %s:%i,%s() :\n\"%s\"\n", "../..\\LRC/prog/car\\carfx.cpp", 0x3f7,
                                      "BaseAttachedFX::add_shadow", "i >= 0");
    }
    return at;
}
} // namespace lrc::game
