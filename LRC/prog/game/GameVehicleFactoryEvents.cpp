#include "GameVehicleFactoryEvents.h"
#include "GameVehicleFactoryPreparation.h"
#include "GameCubemap.h"
#include "GameTrackStorage.h"
#include "integration/GameActorEngine.h"
#include <cstring>

namespace {
using namespace lrc::game;

//Borrowed view of the actual native mesh methods. No semantic mesh overlay.
struct NativeEventMeshMethods {
    std::uintptr_t unknown00[12];
    void (__thiscall* setPartEnabled)(NativeVehicleDamageMesh*, std::int32_t, std::uint8_t); //+30
    std::uint8_t (__thiscall* partHasEvent)(NativeVehicleDamageMesh*, std::int32_t); //+34
    std::uint8_t (__thiscall* partEnabled)(NativeVehicleDamageMesh*, std::int32_t); //+38
    std::uintptr_t unknown3c[4];
    std::int32_t (__thiscall* partCount)(NativeVehicleDamageMesh*); //+4c
    std::int32_t (__thiscall* findPart)(NativeVehicleDamageMesh*, const NativeScoreString*); //+50
    const NativeScoreString* (__thiscall* partName)(NativeVehicleDamageMesh*, std::int32_t); //+54
};
static_assert(offsetof(NativeEventMeshMethods, setPartEnabled) == 0x30);
static_assert(offsetof(NativeEventMeshMethods, partCount) == 0x4c);
static_assert(offsetof(NativeEventMeshMethods, partName) == 0x54);
const NativeEventMeshMethods& meshMethods(NativeVehicleDamageMesh* mesh) {
    return *reinterpret_cast<const NativeEventMeshMethods*>(mesh->methods);
}
NativeActorReferenceObject* meshReference(NativeVehicleDamageMesh* mesh) {
    return reinterpret_cast<NativeActorReferenceObject*>(mesh);
}
template<class T> NativeActorReferenceObject* reference(T* value) {
    return reinterpret_cast<NativeActorReferenceObject*>(value);
}
template<class T> void publishReference(T*& target, T* value) {
    if (value) AddActorReference(reference(value)); //native temporary reference first
    try {
        auto* previous = target;
        target = value;
        if (value) AddActorReference(reference(value));
        if (previous) ReleaseActorReference(reference(previous));
    } catch (...) {
        if (value) ReleaseActorReference(reference(value));
        throw;
    }
    if (value) ReleaseActorReference(reference(value));
}
template<class T> std::int32_t appendPointer(ScoreNativeTable<T*>& table, T* value) {
    auto at = table.count;
    if (table.capacity >= at + 1) {
        table.entries[at] = value;
        ++table.count;
        return at;
    }
    const auto requested = ((at + 8) / 8) * 8;
    auto* allocator = table.allocator;
    auto* entries = static_cast<T**>(allocator->methods->reallocate(
        allocator, table.entries, requested * 4));
    const auto bytes = allocator->methods->blockSize(allocator, entries);
    if (!entries) {
        return lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
            &table.capacity, &table.count, allocator, table.count, 1, 4, &value, 8);
    }
    table.capacity = bytes >> 2;
    table.entries = entries;
    at = table.count; //source reloads count after the allocator calls
    table.entries[at] = value;
    ++table.count;
    return at;
}
template<class T> void releaseTableStorage(const ScoreNativeTable<T>& table) {
    if (table.entries) table.allocator->methods->release(table.allocator, table.entries);
}
void unwindPartMembers(NativePhysicalFactoryEventPart* self) noexcept {
    //00570a74 states2→1→0 destroy embedded members only. The raw flare-pointer
    //Tab releases its allocation; it does not delete the pointees added so far.
    releaseTableStorage(self->flares);
    auto* mesh = self->mesh;
    self->mesh = nullptr;
    if (mesh) ReleaseActorReference(meshReference(mesh));
    DestroyActorReference(self->reference);
}
void unwindSinkMembers(NativePhysicalFactoryEventSink* self) noexcept {
    //00570684 states18..0 match these embedded reference/table cleanups.
    //A second exception during an original FH3 unwind terminates the process.
    DestroyPhysicalFactoryEventSink(self, 0);
}
void __fastcall eventSinkDestroy(NativeActorReferenceObject* self, void*, std::uint32_t flags) {
    DestroyPhysicalFactoryEventSink(reinterpret_cast<NativePhysicalFactoryEventSink*>(self), flags);
}
void __fastcall eventPartDestroy(NativeActorReferenceObject* self, void*, std::uint32_t flags) {
    DestroyPhysicalFactoryEventPart(reinterpret_cast<NativePhysicalFactoryEventPart*>(self), flags);
}
std::uint32_t __fastcall eventQuery(NativePhysicalFactoryEventSink*, void*, std::uint32_t) {
    return 0; //0048fda8,XOR EAX,EAX,RET04
}
void __fastcall eventEmit(NativePhysicalFactoryEventSink* self, void*, std::int32_t event,
    std::int32_t value) { EmitPhysicalFactoryEvent(self, event, value); }
void __fastcall eventUpdate(NativePhysicalFactoryEventSink* self, void*) { UpdatePhysicalFactoryEvents(self); }
const NativeActorReferenceMethods& partReferenceMethods() {
    static const auto value = [] {
        auto methods = ActorReferenceMethods();
        methods.destroy = reinterpret_cast<decltype(methods.destroy)>(&eventPartDestroy);
        return methods;
    }();
    return value;
}
struct PartMethods {
    NativeActorReferenceMethods reference;
    std::uint32_t (__thiscall* query)(NativePhysicalFactoryEventPart*, std::uint32_t);
};
const PartMethods& partMethods() {
    static const PartMethods value{partReferenceMethods(),
        reinterpret_cast<decltype(PartMethods::query)>(&eventQuery)};
    return value;
}
struct EventName {
    NativeScoreString value;
    explicit EventName(const NativeScoreString& source) { track_storage::CopyConstruct(value, source); }
    ~EventName() { track_storage::Release(value); }
};
constexpr const char* eventNames[] = {
    "stopsignals", "headlight", "backlight", "backsignals",
    "leftsignal", "leftsignal_l", "leftsignal_s", "leftsignals_b", "leftsignals_f",
    "rightsignal", "rightsignal_r", "rightsignal_s", "rightsignals_b", "rightsignals_f",
    "alarm", "alarm2"
}; //the literal order in00571308,not a new configuration table
void setPartFlag(NativePhysicalFactoryEventPart* part, std::uint8_t value) {
    if (part) meshMethods(part->mesh).setPartEnabled(part->mesh, part->index, value); //00571f44
}
}

namespace lrc::game {
const NativePhysicalFactoryEventMethods& PhysicalFactoryEventMethods() {
    static const auto value = [] {
        NativePhysicalFactoryEventMethods methods;
        methods.reference = ActorReferenceMethods();
        methods.reference.destroy = reinterpret_cast<decltype(methods.reference.destroy)>(&eventSinkDestroy);
        methods.query = reinterpret_cast<decltype(methods.query)>(&eventQuery);
        methods.emit = reinterpret_cast<decltype(methods.emit)>(&eventEmit);
        methods.update = reinterpret_cast<decltype(methods.update)>(&eventUpdate);
        return methods;
    }();
    return value;
}
void DestroyPhysicalFactoryEventPart(NativePhysicalFactoryEventPart* self, std::uint32_t flags) {
    self->reference.methods = &partMethods().reference;
    for (std::int32_t at = 0; at < self->flares.count; ++at) {
        auto* flare = self->flares.entries[at];
        if (flare) {
            flare->methods->destroy(flare, 1);
            self->flares.entries[at] = nullptr;
        }
    }
    releaseTableStorage(self->flares);
    auto* mesh = self->mesh;
    self->mesh = nullptr;
    if (mesh) ReleaseActorReference(meshReference(mesh));
    DestroyActorReference(self->reference);
    if (flags & 1u) lrc_score_host::releaseAnyMemory(self);
}
void DestroyPhysicalFactoryEventSink(NativePhysicalFactoryEventSink* self, std::uint32_t flags) {
    //00570194 does not reinstall a derived dispatch table before member cleanup.
    for (std::int32_t at = 15; at >= 0; --at) {
        auto* part = self->named[at];
        self->named[at] = nullptr;
        if (part) ReleaseActorReference(reference(part));
    }
    for (std::int32_t at = 0; at < self->parts.count; ++at) {
        auto* part = self->parts.entries[at];
        self->parts.entries[at] = nullptr;
        if (part) ReleaseActorReference(reference(part));
    }
    releaseTableStorage(self->parts);
    auto* mesh = self->mesh;
    self->mesh = nullptr;
    if (mesh) ReleaseActorReference(meshReference(mesh));
    DestroyActorReference(self->reference);
    if (flags & 1u) lrc_score_host::releaseAnyMemory(self);
}
NativePhysicalFactoryEventPart* ConstructPhysicalFactoryEventPart(NativePhysicalFactoryEventPart* self,
    const NativeScoreString& name, const foundation::DataBlock& helpers,
    NativeVehicleDamageMesh* mesh, NativePhysicalFactoryCar* vehicle) {
    ConstructActorReference(self->reference);
    self->reference.methods = &partMethods().reference;
    self->mesh = mesh;
    try { if (mesh) AddActorReference(meshReference(mesh)); }
    catch (...) { DestroyActorReference(self->reference); throw; }
    self->index = -1;
    self->enabled = 0; //the three padding bytes remain untouched
    self->flares = {0, 0, nullptr, lrc_score_host::scoreAllocator};
    try {
        self->index = meshMethods(self->mesh).findPart(self->mesh, &name); //no null mesh guard in the source
        for (std::int32_t at = 0; ; ++at) {
            const auto* block = helpers.GetBlock(at);
            if (!block) break;
            if (std::strcmp(track_storage::Text(name), block->GetStr("partName", ""))) continue;
            auto* allocator = lrc_score_host::temporaryAllocator;
            auto* flare = static_cast<NativePhysicalFactoryFlare*>(
                allocator->methods->allocate(allocator, 0x70));
            if (flare) {
                try { ConstructPhysicalFactoryFlare(flare, CreatePhysicalFactoryHelper(vehicle, *block), *block); }
                catch (...) { lrc_score_host::releaseAnyMemory(flare); throw; }
            }
            appendPointer(self->flares, flare); //allocation failure still appends the null pointer
        }
    } catch (...) { unwindPartMembers(self); throw; }
    return self;
}
NativePhysicalFactoryEventSink* ConstructPhysicalFactoryEventSink(NativePhysicalFactoryEventSink* self,
    NativePhysicalFactoryCar* vehicle, NativeVehicleDamageMesh* mesh,
    const foundation::DataBlock& helpers) {
    ConstructActorReference(self->reference);
    self->reference.methods = &PhysicalFactoryEventMethods().reference;
    self->mesh = mesh;
    try { if (mesh) AddActorReference(meshReference(mesh)); }
    catch (...) { DestroyActorReference(self->reference); throw; }
    self->parts = {0, 0, nullptr, lrc_score_host::scoreAllocator};
    for (auto& part : self->named) part = nullptr;
    try {
        if (mesh) {
            for (std::int32_t at = 0; at < meshMethods(self->mesh).partCount(self->mesh); ++at) {
                if (!meshMethods(self->mesh).partHasEvent(self->mesh, at)) continue;
                EventName name(*meshMethods(self->mesh).partName(self->mesh, at));
                auto* allocator = lrc_score_host::temporaryAllocator;
                auto* part = static_cast<NativePhysicalFactoryEventPart*>(
                    allocator->methods->allocate(allocator, 0x28));
                if (part) {
                    try { ConstructPhysicalFactoryEventPart(part, name.value, helpers, self->mesh, vehicle); }
                    catch (...) { lrc_score_host::releaseAnyMemory(part); throw; }
                }
                const auto index = appendPointer(self->parts, part);
                if (index >= 0 && self->parts.entries[index])
                    AddActorReference(reference(self->parts.entries[index]));
                BindPhysicalFactoryNamedEvent(self, part, name.value);
            }
        }
    } catch (...) { unwindSinkMembers(self); throw; }
    return self;
}
void BindPhysicalFactoryNamedEvent(NativePhysicalFactoryEventSink* self,
    NativePhysicalFactoryEventPart* part, const NativeScoreString& name) {
    for (std::int32_t at = 0; at < 16; ++at) {
        if (!std::strcmp(track_storage::Text(name), eventNames[at])) {
            publishReference(self->named[at], part);
            return;
        }
    }
}
void EmitPhysicalFactoryEvent(NativePhysicalFactoryEventSink* self, std::int32_t event,
    std::int32_t word) {
    if (!self->mesh) return;
    const auto value = static_cast<std::uint8_t>(word);
    switch (event) {
    case 0: setPartFlag(self->named[0], value); break;
    case 1: setPartFlag(self->named[3], value); break;
    case 2: setPartFlag(self->named[1], value); setPartFlag(self->named[2], value); break;
    case 3:
        setPartFlag(self->named[4], value); setPartFlag(self->named[6], value);
        setPartFlag(self->named[5], value); setPartFlag(self->named[8], value);
        setPartFlag(self->named[7], value); break;
    case 4:
        setPartFlag(self->named[9], value); setPartFlag(self->named[11], value);
        setPartFlag(self->named[10], value); setPartFlag(self->named[13], value);
        setPartFlag(self->named[12], value); break;
    case 5: setPartFlag(self->named[14], value); break;
    case 6: setPartFlag(self->named[15], value); break;
    }
}
void UpdatePhysicalFactoryEvents(NativePhysicalFactoryEventSink* self) {
    auto* hdr = GameCubemapServices::Required().state.hdr;
    if (hdr && hdr->fieldc5) return;
    BeginPhysicalFactoryFlares();
    for (std::int32_t at = 0; at < self->parts.count; ++at) {
        auto* part = self->parts.entries[at]; //source does not skip a null allocation result
        part->enabled = meshMethods(part->mesh).partEnabled(part->mesh, part->index);
        if (part->enabled) {
            for (std::int32_t flare = 0; flare < part->flares.count; ++flare)
                DrawPhysicalFactoryFlare(part->flares.entries[flare], 0, 0, 0, 0, 0, 0);
        }
    }
    EndPhysicalFactoryFlares();
}
}
