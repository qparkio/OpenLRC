#include <cstdio>
#include "GameVehicleFactory.h"
#include "integration/GameApplicationSceneLoadingCalls.h"
#include "GameVehiclePhysicalMethods.h"
#include "PlayerTab.h"
#include "car/VehicleScoreDamage.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameIniFiles.h"
#include "integration/LrcLog.h"
#include "recovery/foundation_ini.h"
#include "recovery/game_resources.h"
#include <windows.h>
#include <mmsystem.h>
#include <cstdlib>
#include <cstring>
#include <stdexcept>
#include <new>

#include "GamePhysicalVector.h"

namespace {
using namespace lrc::game;
GameVehicleFactory* activeFactory;
NativeVehiclePlacementRegistry* exitPlacementRegistry;

// The same physical address has the extended factory-facing output/set slots.
// This is a borrowed view, separate from the old C++ Vehicle facade.
struct NativeFactoryVehicleMethods {
    std::uintptr_t unknown00[19];
    void (__thiscall* setTransform)(NativeScoreVehicle*, const NativeScoreTransform*); // +4c
};
struct NativeFactoryVehicleView {
    const NativeFactoryVehicleMethods* methods;
    std::uint8_t unknown04[0x558];
    float height; // +55c
    std::uint8_t unknown560[0x21c];
    NativeScoreVehicleEventSink* eventSink; // +77c
    std::uint8_t soundEnabled; // +780
};
static_assert(offsetof(NativeFactoryVehicleMethods, setTransform) == 0x4c);
static_assert(offsetof(NativeFactoryVehicleView, height) == 0x55c);
static_assert(offsetof(NativeFactoryVehicleView, soundEnabled) == 0x780);

struct FactoryIniFiles final : lrc::foundation::IniFileReader {
    explicit FactoryIniFiles(lrc::foundation::FileSystemRegistry& files) : files(files) {}
    bool Read(const char* name, std::string& text) override {
        auto* file = files.Open(name, 0);
        if (!file) return false;
        struct Close {
            lrc::foundation::FileSystemRegistry& files;
            lrc::foundation::FileHandle* file;
            ~Close() { files.Close(file); }
        } close{files, file};
        const auto length = files.GetSize(*file);
        if (length < 0) return false;
        text.resize(static_cast<std::size_t>(length));
        if (length) lrc::foundation::ReadFile(*file, text.data(), length);
        return true;
    }
    lrc::foundation::FileSystemRegistry& files;
};

struct FactoryString {
    NativeScoreString value{0, 0, nullptr, lrc_score_host::stringAllocator};
    explicit FactoryString(const char* name) {
        //0049d1d9 captures009b6a34 without its lazy getter. Allocation failure
        //leaves the empty header and still reaches the real creation wrapper.
        if (name) lrc_score_host::assignString(&value, name);
    }
    ~FactoryString() {
        if (value.characters) value.allocator->methods->release(value.allocator, value.characters);
    }
    const char* text() const noexcept {
        return value.characters && value.count > 0 ? value.characters : "";
    }
};

void releasePlacementRegistry() {
    //00503f64 ->00503f70 owns only the record storage. Static state supplied to
    //the factory has process lifetime, including this actual CRT exit callback.
    auto& table = exitPlacementRegistry->placements;
    if (table.entries) table.allocator->methods->release(table.allocator, table.entries);
}
// An explicit starting slot has its own position and horizontal heading.
NativeScoreTransform placementTransform(const NativeVehiclePlacementRegistry& registry, int index) {
    using vehicle_math::Vector;
    NativeScoreTransform result{{1,0,0, 0,1,0, 0,0,1}};
    if (index < 0) return result;
    auto* m = result.columns;
    if (index < registry.placements.count && registry.placements.entries[index].enabled) {
        const auto& slot = registry.placements.entries[index];
        const double heading = -std::atan2(double(slot.direction.z), double(slot.direction.x));
        const double c = std::cos(heading), s = std::sin(heading);
        m[0] = m[8] = float(c);
        m[2] = float(-s);
        m[4] = float(c + (1 - c));
        m[6] = float(s);
        m[9] = slot.position.x;
        m[10] = slot.position.y;
        m[11] = slot.position.z;
        return result;
    }

    // The fallback grid advances two cars at a time along its rotated Z axis.
    // Even slots sit one column to the left of the reference position.
    const Vector axis = Vector(registry.direction).unit();
    const double half = .5 * registry.angle;
    const double w = std::cos(half);
    const auto q = axis * std::sin(half);
    const Vector stored = q.store();
    const double diagonal = (w*w)*2 - 1;
    const float yw = float(2*q.y*w);
    const Vector row{float(2*(q.x*q.z + q.y*w)),
        2*(stored.y*stored.z - w*stored.x), float(diagonal) + 2*stored.z*stored.z};
    const Vector column{float(diagonal + 2*q.x*q.x),
        double(float(2*stored.y*stored.x)) + float(2*q.z*w), 2*stored.x*stored.z - yw};
    const Vector base = row * registry.rowSpacing * (index/2) + registry.position;
    const Vector offset = column * registry.columnSpacing * (index%2 - 1);
    m[9] = float(base.x + offset.x);
    m[10] = float(base.y + offset.y);
    m[11] = float(float(base.z) + offset.z);

    if (axis.squared() == 0) return result;
    const double c = std::cos(double(registry.angle)), s = std::sin(double(registry.angle));
    const auto [x,y,z] = axis;
    const double xy = x*y*(1-c), xz = x*z*(1-c), yz = float(y*z)*(1-c);
    m[0] = float(x*x*(1-c) + c);
    m[1] = float(xy + z*s);
    m[2] = float(xz - y*s);
    m[3] = float(xy - z*s);
    m[4] = float(float(y*y)*(1-c) + c);
    m[5] = float(yz + x*s);
    m[6] = float(xz + y*s);
    m[7] = float(yz - x*s);
    m[8] = float(float(z*z)*(1-c) + c);
    return result;
}

NativeScoreTransform garageTransform(const NativeScoreTransform& current,
        NativeScoreVector position, NativeScoreVector angles, const lrc::foundation::Vector2& camera) {
    const double yaw = angles.y;
    const double pitch = double(camera.y) * 0.01745329238474369f + angles.x;
    const double cy = std::cos(yaw), sy = std::sin(yaw);
    const double cp = std::cos(pitch), sp = std::sin(pitch);
    NativeScoreTransform result{};
    for (int i = 0; i < 3; ++i) {
        const double x = current.columns[i], y = current.columns[3+i], z = current.columns[6+i];
        const double c = i == 0 ? cy : float(cy);
        const double s = i == 0 ? sy : float(sy);
        const float side = float(z*cy - x*s);
        result.columns[i] = float(x*c + z*s);
        result.columns[3+i] = float(double(float(cp))*y - double(float(sp))*side);
        result.columns[6+i] = float((i == 0 ? sp : float(sp))*y + double(float(cp))*side);
    }
    result.columns[9] = position.x;
    result.columns[10] = position.y + camera.x;
    result.columns[11] = position.z;
    return result;
}
}

namespace lrc::game {

GameVehicleFactory::GameVehicleFactory(NativeVehicleFactoryState runtime,
    GameFoundationBridge& foundation, resources::GameResources& resources,
    GamePlayerCarServices& garage) noexcept
    : state(runtime), foundation_(foundation), resources_(resources), garage_(garage) {}
GameVehicleFactory::~GameVehicleFactory() { Deactivate(); }
void GameVehicleFactory::Activate() {
    if (activeFactory && activeFactory != this)
        throw std::logic_error("A native physical vehicle factory is already active");
    if (exitPlacementRegistry && exitPlacementRegistry != &state.placementRegistry)
        throw std::logic_error("Native placement storage must retain its CRT lifetime");
    activeFactory = this;
    BindPhysicalLifecycleOwners();
}
void GameVehicleFactory::Deactivate() noexcept {
    if (activeFactory == this) activeFactory = nullptr;
}
GameVehicleFactory& GameVehicleFactory::Required() {
    if (!activeFactory) throw std::logic_error("The native physical vehicle factory is not active");
    return *activeFactory;
}
std::uint8_t GameVehicleFactory::EnsurePhysicsConfiguration() {
    if (state.physicsConfigLoaded) return 1;
    GameIniFiles files(foundation_.Files());
    state.physicsConfigLoaded = physicsConfiguration_.LoadFile(state.physicsConfigFile, files, true) != 0;
    if (!state.physicsConfigLoaded) return 0;
    physicsConfiguration_.LoadIncludes(files);
    return state.physicsConfigLoaded;
}
foundation::IniReader& GameVehicleFactory::PhysicsConfiguration() {
    EnsurePhysicsConfiguration();
    return physicsConfiguration_;
}
GameLazyIniConfiguration GameVehicleFactory::PhysicsConfigurationView() noexcept {
    return {state.physicsConfigFile,state.physicsConfigLoaded,physicsConfiguration_};
}
NativeVehiclePlacementRegistry& GameVehicleFactory::PlacementRegistry() {
    auto& registry = state.placementRegistry;
    if ((state.placementInitialized & 1u) == 0) {
        state.placementInitialized |= 1u;
        registry.placements.initialize(lrc_score_host::requiredScoreAllocator());
        auto& table = registry.placements;
        auto* allocator = table.allocator;
        auto* entries = static_cast<NativeVehiclePlacement*>(allocator->methods->reallocate(
            allocator, table.entries, 0x390));
        const auto bytes = allocator->methods->blockSize(allocator, entries);
        if (entries) { table.count = 12; table.capacity = bytes / 0x4c; table.entries = entries; }
        for (std::int32_t index = 0; index < table.count; ++index) {
            auto& record = table.entries[index];
            std::memset(&record, 0, 0x48); // positions and direction are stored zero too
            record.enabled = 0; // padding+49 is left as supplied by the allocator
        }
        exitPlacementRegistry = &registry;
        std::atexit(&releasePlacementRegistry);
    }
    return registry;
}
void GameVehicleFactory::WritePlacementTransform(std::int32_t index, NativeScoreTransform* output) {
    *output = placementTransform(PlacementRegistry(), index);
}
NativeScoreVehicle* GameVehicleFactory::Allocate(const char* name,
    std::uint8_t constructionMode, std::uint8_t enabled) {
    const auto previousConstructing = state.constructing;
    if (constructionMode) state.constructing = 1;
    NativeScoreVehicle* vehicle = nullptr;
    resources::ResourceHandle lease = 0;
    try {
        lease = resources_.Acquire(name, true);
        if (lease) {
            auto* allocator = lrc_score_host::scoreAllocator;
            vehicle = static_cast<NativeScoreVehicle*>(allocator->methods->allocate(allocator, 0xa5c));
            if (!vehicle) throw std::bad_alloc();
            ConstructPhysicalVehicle(vehicle, reinterpret_cast<NativeVehicleFactoryResource*>(lease),
                constructionMode, enabled);
            lease = 0; //completed derived storage owns0054b9dc resource release
        }
    } catch (...) {
        //0055f074 native FH owns the raw allocation;0055f14c owns members.
        //Retain the acquired factory lease until construction adopts it.
        if (vehicle) lrc_score_host::releaseAnyMemory(vehicle);
        if (lease) resources_.Release(lease);
        if (constructionMode) state.constructing = previousConstructing;
        throw;
    }
    if (constructionMode) state.constructing = previousConstructing;
    return vehicle;
}
NativeScoreVehicle* GameVehicleFactory::CreateAt(const char* name,
    const NativeScoreTransform* transform, std::uint8_t constructionMode, std::uint8_t enabled) {
    auto* vehicle = Allocate(name, constructionMode, enabled);
    if (!vehicle) return nullptr;

    // Project the spawn position onto a road within five metres above or below it.
    auto pose = *transform;
    const NativeScoreVector origin{pose.columns[9], pose.columns[10] + 5.0f, pose.columns[11]};
    const NativeScoreVector down{0, -1, 0};
    float distance = 10.0f;
    std::int32_t material;
    auto* body = reinterpret_cast<NativeFactoryVehicleView*>(vehicle);
    if (TracePhysicalGround(&origin, &down, &distance, &material))
        pose.columns[10] = float(5.0 + pose.columns[10] - distance + body->height);
    body->methods->setTransform(vehicle, &pose);
    return vehicle;
}
NativeScoreVehicle* GameVehicleFactory::Create(const char* name, std::int32_t placement,
    std::uint8_t cabrio, std::uint8_t constructionMode, std::uint8_t enabled) {
    NativeScoreTransform transform;
    WritePlacementTransform(placement, &transform);
    NativeScoreVehicle* vehicle;
    {
        FactoryString capturedName(name);
        //0055eed4 reads stack+10/+14; the cabrio word at+0c is unused.
        static_cast<void>(cabrio);
        vehicle = CreateAt(capturedName.text(), &transform, constructionMode, enabled);
        if (!vehicle) {
            LrcLog("[GARAGE_CREATE] Cannot create vehicle resource '%s'\n", capturedName.text());
            // Let the selection owner unwind its pending visual/row before
            // the outer application decides how to report the failed load.
            throw std::runtime_error("Vehicle resource could not be instantiated");
        }
    } //0049d28f releases String before physical registration and the sound event.
    if (vehicle) {
        try {
            garage_.RegisterActiveVehicle(vehicle);
            if (state.toggleSoundOnCreate) {
                auto* native = reinterpret_cast<NativeFactoryVehicleView*>(vehicle);
                native->soundEnabled = native->soundEnabled == 0;
                native->eventSink->methods->emit(native->eventSink, 2, native->soundEnabled);
            }
        } catch (...) {
            // Completed storage owns the factory lease. Use the full native
            // resource release path, including active/constructed registries.
            NativeGarageCarResource failed{nullptr, vehicle};
            garage_.ReleaseResource(failed);
            throw;
        }
    }
    return vehicle;
}
NativeScoreVehicle* GameVehicleFactory::InstantiateModel(NativeScoreEquipment& model,
    std::int32_t placement, bool enabled) {
    const auto* name = model.modelName.characters && model.modelName.count > 0 ? model.modelName.characters : "";
    if (placement >= 0) return Create(name, placement, model.cabrio, 1, enabled);
    if (model.placementVehicle) return model.placementVehicle;
    if (placement != -1) throw std::invalid_argument("Invalid garage placement index");
    auto* vehicle = Create(name, -1, model.cabrio, 0, 1);
    try {
    NativeScoreVector position, angles;
    GaragePlacement(&position, &angles);
    position.y = float(double(position.y) - .45f + reinterpret_cast<NativeFactoryVehicleView*>(vehicle)->height);
    NativeScoreTransform current;
    vehicle->methods->writeTransform(vehicle, &current);
    FactoryIniFiles files(foundation_.Files());
    foundation::IniReader ini;
    ini.LoadFileAndSelect("resources/game/shop_camera.cfg", "car_pos_delta", files);
    const auto camera = ini.GetPoint2(name, {});
    const auto transform = garageTransform(current, position, angles, camera);
    const NativeScoreVector zero{0, 0, 0};
    SetPhysicalVehicleTransformAndVelocity(vehicle, &transform, &zero);
    auto* effects = vehicle->methods->impactEffects(vehicle);
    for (std::int32_t index = 0; index < effects->effects.count; ++index) {
        effects = vehicle->methods->impactEffects(vehicle);
        effects->effects.entries[index]->intensity = 0;
        effects = vehicle->methods->impactEffects(vehicle);
    }
    // resource.vehicle is assigned by the caller on return. Publish this
    // borrowed placement only when every transform/effect step is complete.
    model.placementVehicle = vehicle;
    return vehicle;
    } catch (...) {
        NativeGarageCarResource failed{&model, vehicle};
        garage_.ReleaseResource(failed);
        throw;
    }
}
void SetPhysicalVehicleTransformAndVelocity(NativeScoreVehicle* vehicle,
    const NativeScoreTransform* transform, const NativeScoreVector* velocity) {
    const auto& step = GameVehicleFactory::Required().state.timestep;
    SetSceneVehicleTransform00486438(vehicle, nullptr, transform);
    SetSceneVehicleMotion(*vehicle, *velocity, step);
}

}
