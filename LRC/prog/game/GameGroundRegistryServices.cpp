#include "GameGroundRegistryServices.h"
#include <cstring>
#include <limits>
#include <new>
#include <stdexcept>

namespace {
using lrc::game::NativeLoadedGroundMesh;
using lrc::game::NativeLoadedGroundMeshMethods;

// Original009b7520 is synchronous relocation scratch, not another mesh owner.
// Each native relocation call writes it before the recursive leaf fixups.
static void* groundRelocationBase = nullptr;
static void* __cdecl groundMemset(void* destination, int value, std::uint32_t bytes) {
    return std::memset(destination, value, bytes); //007be020, actual CRT boundary
}
__declspec(naked) static void __fastcall groundRelocateLeafRanges(
    NativeGroundHierarchyNode*, void*, NativeGroundTree*) {
    __asm {
#include "GameGroundRegistryNative007e0d60.inc"
    }
}
static void __fastcall groundRelocateHierarchy(
    NativeGroundHierarchyNode*, void*, NativeGroundTree*);
__declspec(naked) static void __fastcall groundRelocateRightHierarchy(
    NativeGroundHierarchyNode*, void*, NativeGroundTree*) {
    __asm {
#include "GameGroundRegistryNative007e0d70.inc"
    }
}
__declspec(naked) static void __fastcall groundRelocateHierarchy(
    NativeGroundHierarchyNode*, void*, NativeGroundTree*) {
    __asm {
#include "GameGroundRegistryNative007e0d90.inc"
    }
}
__declspec(naked) static void __fastcall groundRelocateOctree(
    NativeGroundTreeBranch*, void*, std::int32_t, NativeGroundTree*) {
    __asm {
#include "GameGroundRegistryNative007e0dc4.inc"
    }
}
__declspec(naked) static void __fastcall groundRelocateDump(
    NativeVehicleGroundMesh*, void*, void*) {
    __asm {
#include "GameGroundRegistryNative007e07d4.inc"
    }
}

NativeScoreAllocator* visitedAllocator(const NativeVehicleGroundMesh& self) noexcept {
    return reinterpret_cast<NativeScoreAllocator*>(self.unknown20);
}
void __fastcall groundDestroyLoaded(NativeLoadedGroundMesh* self, void*, std::uint32_t flags);
const NativeLoadedGroundMeshMethods loadedMethods{
    reinterpret_cast<decltype(NativeLoadedGroundMeshMethods::destroy)>(&groundDestroyLoaded)};

//007e0cec ->007dd80c, then deleting wrapper007e0e3c. The native free dispatcher
//recognizes the allocator which actually owns the dump/mesh allocation.
void __fastcall groundDestroyLoaded(NativeLoadedGroundMesh* self, void*, std::uint32_t flags) {
    if (self->dump) lrc::game::GameFoundationBridge::Required().ReleaseAnyMemory(self->dump);
    self->dump = nullptr;
    auto& mesh = self->mesh;
    if (mesh.visitedTriangles) {
        auto* allocator = visitedAllocator(mesh);
        allocator->methods->release(allocator, mesh.visitedTriangles);
    }
    if (flags & 1u) lrc::game::GameFoundationBridge::Required().ReleaseAnyMemory(self);
}

void constructLoaded(NativeLoadedGroundMesh& self, NativeScoreAllocator* allocator) {
    auto& mesh = self.mesh; //007dadb8 and007e0ccc: initialize observed fields only
    mesh.unknown00[0] = reinterpret_cast<std::uint32_t>(&loadedMethods);
    mesh.includedTriangleFlags = 3;
    mesh.excludedTriangleFlags = 8;
    mesh.unknown14[0] = mesh.unknown14[1] = 0;
    mesh.visitedTriangles = nullptr;
    mesh.unknown20 = reinterpret_cast<std::uint32_t>(allocator);
    mesh.visitedMinimum = 0;
    mesh.visitedMaximum = -1;
    const auto maximum = std::numeric_limits<float>::max();
    mesh.minimum = {maximum, maximum, maximum};
    mesh.maximum = {-maximum, -maximum, -maximum};
    const std::uint32_t minusOne = 0xbf800000u;
    std::memcpy(mesh.unknown44 + 0x0c, &minusOne, 4); //+50
    std::memcpy(mesh.unknown44 + 0x10, &minusOne, 4); //+54
    for (auto& cell : mesh.cellMinimum) cell = std::numeric_limits<std::int32_t>::max();
    for (auto& cell : mesh.cellMaximum) cell = std::numeric_limits<std::int32_t>::min();
    mesh.vertices = nullptr;
    mesh.unknown80 = 0;
    mesh.triangles = nullptr;
    mesh.triangleCount = 0;
    mesh.triangleBounds = nullptr;
    mesh.unknown90[0] = mesh.unknown90[1] = 0;
    mesh.tree = nullptr;
    self.dump = nullptr;
}

//007e071c, with the original IGenLoad read calls forwarded to a real FileInput.
template<class Input>
bool readPayload(NativeLoadedGroundMesh& self, Input& input,
    lrc::game::GameFoundationBridge& foundation) {
    if (self.dump) foundation.ReleaseAnyMemory(self.dump);
    self.dump = nullptr;
    char signature[6];
    std::uint16_t version = 0;
    input.Read(signature, 6);
    input.Read(&version, 2);
    if (std::memcmp(signature, "RTdump", 6) != 0 || version != 0x0152u) return false;
    std::uint32_t bytes = 0;
    input.Read(&bytes, 4);
    // Valid native RTdump header is0x70 bytes; read's signed count cannot
    // represent a larger-than-INT_MAX payload. Reject malformed bytes before
    // the exact native pointer relocator receives them.
    if (bytes < 0x70u || bytes > static_cast<std::uint32_t>(std::numeric_limits<std::int32_t>::max()))
        throw lrc::foundation::StreamError("invalid native RTdump byte count");
    auto* allocator = foundation.TemporaryAllocator(); //actual009b6a38
    self.dump = allocator->methods->allocate(allocator, bytes);
    if (!self.dump) throw std::bad_alloc();
    input.Read(self.dump, static_cast<std::int32_t>(bytes));
    groundRelocateDump(&self.mesh, nullptr, self.dump); //exact007e07d4
    return true;
}

//007e0ca0. Even a signature/version failure closes the actual frame. Input
//exceptions still propagate; no fake successful empty collision mesh is made.
bool loadFramed(NativeLoadedGroundMesh& self, lrc::foundation::FileInput& input,
    lrc::game::GameFoundationBridge& foundation) {
    input.BeginBlock();
    const auto loaded = readPayload(self, input, foundation);
    input.EndBlock();
    return loaded;
}
void incrementRevision(std::int32_t& revision) noexcept {
    // Native INC wraps the word; signed C++ overflow must not change that.
    auto bits = static_cast<std::uint32_t>(revision) + 1u;
    std::memcpy(&revision, &bits, 4);
}
}

namespace lrc::game {
GameGroundRegistryServices::GameGroundRegistryServices(NativeVehicleGroundRegistry& registry,
    GameFoundationBridge& foundation, GamePhysicalMaterialViews& materials) noexcept
    : registry_(registry), foundation_(foundation), materials_(materials) {}
GameGroundRegistryServices::~GameGroundRegistryServices() { Destroy(); }
void GameGroundRegistryServices::Initialize() { //006d4e90
    if (initialized_) return;
    registry_.meshes.initialize(foundation_.RequiredScoreAllocator());
    registry_.resourceIds.initialize(foundation_.RequiredScoreAllocator());
    registry_.revision = 0;
    initialized_ = true;
}
void GameGroundRegistryServices::ReleaseMesh(NativeVehicleGroundMeshEntry& entry, GameFoundationBridge& foundation) { //00753ee0
    if (entry.mesh) {
        auto* loaded = reinterpret_cast<NativeLoadedGroundMesh*>(entry.mesh);
        const auto* methods = reinterpret_cast<const NativeLoadedGroundMeshMethods*>(loaded->mesh.unknown00[0]);
        methods->destroy(loaded, 1);
        entry.mesh = nullptr;
    }
    if (entry.triangleMaterials) {
        auto* allocator = foundation.ScoreAllocator(); //actual current009b6a30
        allocator->methods->release(allocator, entry.triangleMaterials);
    }
    entry.triangleMaterials = nullptr;
    entry.unknown08 = 0;
}
void GameGroundRegistryServices::Clear() { //006d49dc
    if (initialized_) ClearMeshes(registry_, foundation_);
}
void GameGroundRegistryServices::ClearMeshes(NativeVehicleGroundRegistry& registry, GameFoundationBridge& foundation) {
    incrementRevision(registry.revision);
    for (std::int32_t at = 0; at < registry.meshes.count; ++at)
        ReleaseMesh(registry.meshes.entries[at], foundation);
    registry.meshes.count = registry.resourceIds.count = 0;
}
void GameGroundRegistryServices::Remove(std::int32_t resourceId) { //006d4a90
    if (initialized_) RemoveMesh(registry_, foundation_, resourceId);
}
void GameGroundRegistryServices::RemoveMesh(NativeVehicleGroundRegistry& registry, GameFoundationBridge& foundation,
    std::int32_t resourceId) {
    auto& meshes = registry.meshes;
    auto& ids = registry.resourceIds;
    for (std::int32_t at = 0; at < meshes.count; ++at) {
        if (!meshes.entries[at].mesh || ids.entries[at] != resourceId) continue;
        incrementRevision(registry.revision);
        ids.entries[at] = -1;
        ReleaseMesh(meshes.entries[at], foundation);
        while (meshes.count > 0 && !meshes.entries[meshes.count - 1].mesh) {
            const auto tail = meshes.count - 1;
            ReleaseMesh(meshes.entries[tail], foundation);
            meshes.erase(tail);
            ids.erase(tail);
        }
        return;
    }
}
std::int32_t GameGroundRegistryServices::AcquireSlot(NativeVehicleGroundRegistry& registry) { //006d3b2c
    auto& meshes = registry.meshes;
    for (std::int32_t at = 0; at < meshes.count; ++at)
        if (!meshes.entries[at].mesh) return at;
    auto at = meshes.count;
    const auto required = at + 1;
    if (meshes.capacity < required) {
        const auto requested = required > meshes.capacity + 8 ? required : meshes.capacity + 8;
        auto* previous = meshes.entries;
        const auto fits = meshes.allocator->methods->hasCapacity(meshes.allocator, previous, requested * 12);
        const auto bytes = meshes.allocator->methods->blockSize(meshes.allocator, previous);
        if (fits) {
            //007a8814 returns bool, never an allocation. Preserve the pointer.
            meshes.capacity = bytes / 12;
            meshes.entries = previous;
            ++meshes.count;
        } else {
            at = lrc_score_host::insertArray(reinterpret_cast<void**>(&meshes.entries),
                &meshes.capacity, &meshes.count, meshes.allocator, meshes.count, 1, 12, nullptr, 8);
            if (at < 0) throw std::bad_alloc();
        }
    } else {
        meshes.count = required;
    }
    meshes.entries[at] = {nullptr, nullptr, 0}; //007a8884, zero native3-word entry
    if (registry.resourceIds.appendUninitialized(1) < 0) throw std::bad_alloc();
    return at;
}
void GameGroundRegistryServices::ReadEntry(NativeVehicleGroundMeshEntry& entry,
    foundation::FileInput& input) { //00753c7c
    ReleaseMesh(entry, foundation_);
    auto* allocator = foundation_.ScoreAllocator();
    auto* storage = allocator->methods->allocate(allocator, 0xa0);
    if (!storage) throw std::bad_alloc();
    auto* loaded = ::new (storage) NativeLoadedGroundMesh;
    constructLoaded(*loaded, allocator);
    try {
        if (!loadFramed(*loaded, input, foundation_)) {
            groundDestroyLoaded(loaded, nullptr, 1);
            return;
        }
    } catch (...) {
        groundDestroyLoaded(loaded, nullptr, 1);
        throw;
    }
    entry.mesh = &loaded->mesh;
    const auto count = loaded->mesh.triangleCount;
    entry.unknown08 = static_cast<std::uint32_t>(count);
    if (count > 0) {
        entry.triangleMaterials = static_cast<std::int32_t*>(
            allocator->methods->allocate(allocator, static_cast<std::uint32_t>(count) * 4));
        if (!entry.triangleMaterials) throw std::bad_alloc();
    }
    input.Read(entry.triangleMaterials, count * 4);
    foundation::NameMap names; //reuse actual00698b98 format reader, no native overlay
    names.Load(input);
    for (std::int32_t at = 0; at < count; ++at) {
        auto& id = entry.triangleMaterials[at];
        id = materials_.FindMaterial(names.Name(id));
        if (id == -1) id = 0;
    }
    auto* packed = reinterpret_cast<std::uint32_t*>(loaded->mesh.unknown90[0]);
    for (auto at = static_cast<std::int32_t>(loaded->mesh.unknown90[1]) - 1; at >= 0; --at) {
        auto* flags = reinterpret_cast<std::uint8_t*>(packed + at) + 3;
        *flags &= 0x0fu;
        const auto materialIndex = packed[at] & 0x00ffffffu;
        const auto* material = materials_.Material(entry.triangleMaterials[materialIndex]);
        if (!material) throw foundation::StreamError("ground RTdump requires real physical materials");
        if (!material->physicsCollision) *flags |= 0x08u;
        if (material->charactersCollision) *flags |= 0x04u;
        if (material->cameraCollision) *flags |= 0x10u;
        if (material->bulletsCollision) *flags |= 0x20u;
    }
}
std::int32_t GameGroundRegistryServices::Load(foundation::FileInput& input,
    std::int32_t resourceId) { //006d4c98
    if (!initialized_) throw std::logic_error("native ground registry must be initialized before load");
    const auto at = AcquireSlot(registry_);
    ReadEntry(registry_.meshes.entries[at], input);
    if (!registry_.meshes.entries[at].mesh) return -1;
    incrementRevision(registry_.revision);
    registry_.resourceIds.entries[at] = resourceId;
    return at;
}
void GameGroundRegistryServices::Destroy() { //006d4ce8
    if (!initialized_) return;
    Clear();
    registry_.meshes.release();
    registry_.resourceIds.release();
    initialized_ = false;
}
}

namespace {
// IGenLoad supplies a Win32 method table. The regular FileInput and the
// native stream both use the same checked RTdump decoder above.
struct RaceMeshInput {
    void* stream;
    void** methods() const { return *static_cast<void***>(stream); }
    void Read(void* bytes, std::int32_t count) {
        using ReadMethod = void (__thiscall*)(void*, void*, std::int32_t);
        reinterpret_cast<ReadMethod>(methods()[1])(stream, bytes, count);
    }
    void begin() {
        using Begin = std::uint32_t (__thiscall*)(void*);
        reinterpret_cast<Begin>(methods()[6])(stream);
    }
    void end() {
        using End = void (__thiscall*)(void*);
        reinterpret_cast<End>(methods()[8])(stream);
    }
};
}

extern "C" lrc::game::NativeLoadedGroundMesh* __fastcall raceConstructMesh(
    lrc::game::NativeLoadedGroundMesh* mesh) {
    constructLoaded(*mesh, lrc::game::GameFoundationBridge::Required().RequiredScoreAllocator());
    return mesh;
}

extern "C" bool __fastcall raceReadMesh(
    lrc::game::NativeLoadedGroundMesh* mesh, void*, void* stream) {
    RaceMeshInput input{stream};
    input.begin();
    const bool ok = readPayload(*mesh, input, lrc::game::GameFoundationBridge::Required());
    input.end();
    return ok;
}
