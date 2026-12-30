#include "GameGroundRegistryServices.h"
#include <cstring>
#include <limits>
#include <new>
#include <stdexcept>

namespace {
using lrc::game::NativeLoadedGroundMesh;
using lrc::game::NativeLoadedGroundMeshMethods;

// Mesh arrays and leaf ranges use dump-relative offsets. Branches and
// hierarchy links use the address of the embedded tree as their origin.
class GroundDump {
public:
    GroundDump(void* dump, std::uint32_t bytes)
        : base_(static_cast<std::uint8_t*>(dump)), size_(bytes) {}

    void load(NativeVehicleGroundMesh& mesh) {
        constexpr auto bytes = sizeof(mesh) - offsetof(NativeVehicleGroundMesh, minimum);
        static_assert(bytes == 0x70);
        std::memcpy(&mesh.minimum, base_, bytes);
        if (mesh.vertexCount < 0 || mesh.triangleCount < 0) invalid();
        mesh.vertices = resolve(mesh.vertices, mesh.vertexCount);
        mesh.triangles = resolve(mesh.triangles, mesh.triangleCount);
        mesh.triangleBounds = resolve(mesh.triangleBounds, mesh.triangleCount);
        mesh.packedTriangles = resolve(mesh.packedTriangles, mesh.packedTriangleCount);
        mesh.tree = resolve(mesh.tree);
        treeOffset_ = reinterpret_cast<std::uint8_t*>(mesh.tree) - base_;
        auto& tree = *mesh.tree;
        if (tree.count < 0 || (tree.count && tree.span < 2)) invalid();
        tree.roots = resolve(tree.roots, tree.count, treeOffset_);
        for (int i = 0; i < tree.count; ++i) relocate(tree.roots[i].branch, tree.span);
        std::memcpy(base_, &mesh.minimum, bytes);
        resetVisited(mesh);
    }

private:
    std::uint8_t* base_;
    std::uint32_t size_;
    std::uint32_t treeOffset_ = 0;

    [[noreturn]] static void invalid() {
        throw lrc::foundation::StreamError("invalid ground RTdump layout");
    }

    template<class T>
    T* resolve(T* offset, std::uint32_t count = 1, std::uint32_t origin = 0) const {
        const auto start = reinterpret_cast<std::uintptr_t>(offset);
        if (start > size_ - origin || count > (size_ - origin - start) / sizeof(T)) invalid();
        return reinterpret_cast<T*>(base_ + origin + start);
    }

    void relocate(NativeGroundTreeBranch& branch, int span) const {
        for (auto& child : branch.children) {
            if (!child) continue;
            if ((span >> 1) == 1) {
                auto* node = resolve(static_cast<NativeGroundHierarchyNode*>(child), 1, treeOffset_);
                child = node;
                relocate(*node);
            } else {
                auto* next = resolve(static_cast<NativeGroundTreeBranch*>(child), 1, treeOffset_);
                child = next;
                relocate(*next, span >> 1);
            }
        }
    }

    void relocate(NativeGroundHierarchyNode& node) const {
        if (!node.left) {
            node.triangleBegin = resolve(node.triangleBegin, 0);
            node.triangleEnd = resolve(node.triangleEnd, 0);
            if (node.triangleBegin > node.triangleEnd) invalid();
            return;
        }
        node.left = resolve(node.left, 1, treeOffset_);
        relocate(*node.left);
        if (node.right) {
            node.right = resolve(node.right, 1, treeOffset_);
            relocate(*node.right);
        }
    }

    static void resetVisited(NativeVehicleGroundMesh& mesh) {
        const auto words = (std::uint32_t(mesh.triangleCount) + 31) / 32;
        if (words > mesh.visitedCapacity) {
            auto* memory = mesh.visitedAllocator;
            auto* data = memory->methods->reallocate(memory, mesh.visitedTriangles, words * 4);
            if (!data) throw std::bad_alloc();
            mesh.visitedTriangles = static_cast<std::uint32_t*>(data);
            mesh.visitedCapacity = memory->methods->blockSize(memory, data) / 4;
        }
        // Growing or shrinking the bit count always ends in a complete clear.
        mesh.visitedCount = mesh.triangleCount;
        if (words) std::memset(mesh.visitedTriangles, 0, words * 4);
    }
};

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
        auto* allocator = mesh.visitedAllocator;
        allocator->methods->release(allocator, mesh.visitedTriangles);
    }
    if (flags & 1u) lrc::game::GameFoundationBridge::Required().ReleaseAnyMemory(self);
}

void constructLoaded(NativeLoadedGroundMesh& self, NativeScoreAllocator* allocator) {
    auto& mesh = self.mesh; //007dadb8 and007e0ccc: initialize observed fields only
    mesh.methods = reinterpret_cast<std::uint32_t>(&loadedMethods);
    mesh.includedTriangleFlags = 3;
    mesh.excludedTriangleFlags = 8;
    mesh.visitedCapacity = mesh.visitedCount = 0;
    mesh.visitedTriangles = nullptr;
    mesh.visitedAllocator = allocator;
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
    mesh.vertexCount = 0;
    mesh.triangles = nullptr;
    mesh.triangleCount = 0;
    mesh.triangleBounds = nullptr;
    mesh.packedTriangles = nullptr;
    mesh.packedTriangleCount = 0;
    mesh.tree = nullptr;
    self.dump = nullptr;
}

//007e071c, with the original IGenLoad read calls forwarded to a real FileInput.
bool readPayload(NativeLoadedGroundMesh& self, lrc::foundation::FileInput& input,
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
    // resolving any offsets inside the payload.
    if (bytes < 0x70u || bytes > static_cast<std::uint32_t>(std::numeric_limits<std::int32_t>::max()))
        throw lrc::foundation::StreamError("invalid native RTdump byte count");
    auto* allocator = foundation.TemporaryAllocator(); //actual009b6a38
    self.dump = allocator->methods->allocate(allocator, bytes);
    if (!self.dump) throw std::bad_alloc();
    input.Read(self.dump, static_cast<std::int32_t>(bytes));
    GroundDump(self.dump, bytes).load(self.mesh);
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
        const auto* methods = reinterpret_cast<const NativeLoadedGroundMeshMethods*>(loaded->mesh.methods);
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
    try {
        if (registry.resourceIds.appendUninitialized(1) < 0) throw std::bad_alloc();
        registry.resourceIds.entries[at] = -1;
    } catch (...) {
        --meshes.count;
        throw;
    }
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
    if (count < 0 || count > std::numeric_limits<std::int32_t>::max() / 4)
        throw foundation::StreamError("invalid ground triangle count");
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
    auto* packed = loaded->mesh.packedTriangles;
    const auto packedCount = loaded->mesh.packedTriangleCount;
    if (packedCount && !packed) throw foundation::StreamError("missing ground triangle references");
    for (auto at = packedCount; at > 0; ) {
        --at;
        auto* flags = reinterpret_cast<std::uint8_t*>(packed + at) + 3;
        *flags &= 0x0fu;
        const auto materialIndex = packed[at] & 0x00ffffffu;
        if (materialIndex >= static_cast<std::uint32_t>(count))
            throw foundation::StreamError("invalid ground material reference");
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
    try {
        ReadEntry(registry_.meshes.entries[at], input);
    } catch (...) {
        // A truncated material table must not publish a half-loaded mesh.
        ReleaseMesh(registry_.meshes.entries[at], foundation_);
        registry_.resourceIds.entries[at] = -1;
        throw;
    }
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
