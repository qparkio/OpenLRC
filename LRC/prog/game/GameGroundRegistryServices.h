#pragma once
#include "GameVehicleGroundTrace.h"
#include "GamePhysicalMaterialViews.h"
#include "integration/GameFoundationBridge.h"
#include "recovery/foundation_file_streams.h"

namespace lrc::game {

// The actual loaded MeshRay has the trace prefix followed by its one owned
// RTdump allocation. The native deleting table is separate from the semantic
// CollisionMesh facade; no C++ virtual object is overlaid on this prefix.
struct NativeLoadedGroundMesh {
    NativeVehicleGroundMesh mesh; //007dadb8 /007e0ccc, actual0x9c prefix
    void* dump; //+9c,007e071c /007e0cec
};
struct NativeLoadedGroundMeshMethods {
    void (__thiscall* destroy)(NativeLoadedGroundMesh*, std::uint32_t); //007e0e3c, RET4
};

// Owns the actual entries of the caller's single canonical native registry.
// World, VehicleFactory and PhysicalRuntime must borrow this same state.
// Foundation and physical material views outlive Destroy and this service.
class GameGroundRegistryServices final {
public:
    GameGroundRegistryServices(NativeVehicleGroundRegistry&, GameFoundationBridge&,
        GamePhysicalMaterialViews&) noexcept;
    ~GameGroundRegistryServices();
    GameGroundRegistryServices(const GameGroundRegistryServices&) = delete;
    GameGroundRegistryServices& operator=(const GameGroundRegistryServices&) = delete;
    // A second world can own the same layout. Operate on the supplied
    // tables without switching the active world or taking ownership of it.
    static void ReleaseMesh(NativeVehicleGroundMeshEntry&, GameFoundationBridge&);
    static void ClearMeshes(NativeVehicleGroundRegistry&, GameFoundationBridge&);
    static void RemoveMesh(NativeVehicleGroundRegistry&, GameFoundationBridge&, std::int32_t resourceId);
    static std::int32_t AcquireSlot(NativeVehicleGroundRegistry&);
    void Initialize(); //006d4e90
    void Clear(); //006d49dc, retains the actual native Tab storage
    void Remove(std::int32_t resourceId); //006d4a90, retains internal holes
    std::int32_t Load(foundation::FileInput&, std::int32_t resourceId); //006d4c98
    void Destroy(); //006d4ce8
    bool Initialized() const noexcept { return initialized_; }
    NativeVehicleGroundRegistry& Registry() const noexcept { return registry_; }
private:
    void ReadEntry(NativeVehicleGroundMeshEntry&, foundation::FileInput&); //00753c7c
    NativeVehicleGroundRegistry& registry_;
    GameFoundationBridge& foundation_;
    GamePhysicalMaterialViews& materials_;
    bool initialized_ = false;
};
static_assert(sizeof(NativeLoadedGroundMesh) == 0xa0);
static_assert(offsetof(NativeLoadedGroundMesh, dump) == 0x9c);
static_assert(sizeof(NativeLoadedGroundMeshMethods) == 4);

}
