#include "GameVehicleGroundClone.h"
#include "GameGarageRasterizer.h"
#include "integration/GameFoundationBridge.h"
#include <cstring>

extern "C" int __cdecl _purecall();
namespace {
float storedFloat(std::uint32_t bits) {
    float value;
    std::memcpy(&value, &bits, 4);
    return value;
}
void resetBounds(NativeVehicleGroundClone& self) {
    const auto positive = storedFloat(0x7f7fffffu);
    const auto negative = storedFloat(0xff7fffffu);
    self.minimum = {positive, positive, positive};
    self.maximum = {negative, negative, negative};
}
void __fastcall baseDestroy(NativeVehicleGroundClone*, void*, std::uint32_t);
const NativeVehicleGroundCloneMethods baseMethods{
    reinterpret_cast<decltype(NativeVehicleGroundCloneMethods::destroy)>(&baseDestroy),
    reinterpret_cast<decltype(NativeVehicleGroundCloneMethods::reset)>(&_purecall),
    reinterpret_cast<decltype(NativeVehicleGroundCloneMethods::exceedsRatio)>(&_purecall),
    reinterpret_cast<decltype(NativeVehicleGroundCloneMethods::recordCount)>(&_purecall),
    reinterpret_cast<decltype(NativeVehicleGroundCloneMethods::count10)>(&_purecall),
};
void __fastcall baseDestroy(NativeVehicleGroundClone* self, void*, std::uint32_t flags) {
    self->methods = &baseMethods; //006d3aec
    if (flags & 1u) lrc_score_host::releaseAnyMemory(self);
}
void __fastcall meshDestroy(NativeVehicleGroundClone* self, void*, std::uint32_t flags) {
    lrc::game::DestroyVehicleGroundMeshClone(reinterpret_cast<NativeVehicleGroundMeshClone*>(self), flags);
}
void __fastcall meshReset(NativeVehicleGroundClone* prefix, void*) {
    auto* self = reinterpret_cast<NativeVehicleGroundMeshClone*>(prefix);
    lrc::game::ClearNativeGarageBitMask(&self->visited); //same native bit-array clear
    self->records.count = 0;
    resetBounds(self->base);
    self->ratioDenominator = -1;
}
//007da5fc. The ratio comparison uses live x87 integer conversions and treats
//unordered like the original JNC branch. Do not replace it with float C++ math.
__declspec(naked) std::uint8_t __fastcall meshExceedsRatio(NativeVehicleGroundClone*, void*, float) {
    __asm {
        SUB ESP,0x10
        MOV EDX,dword ptr [ECX + 0x40]
        TEST EDX,EDX
        JL ratioFalse
        MOV EAX,dword ptr [ECX + 0x24]
        CMP EAX,0xa
        JLE ratioFalse
        MOV dword ptr [ESP],EAX
        FILD dword ptr [ESP]
        MOV dword ptr [ESP + 0x8],EDX
        FILD dword ptr [ESP + 0x8]
        FMUL dword ptr [ESP + 0x14]
        FCOMPP
        FNSTSW AX
        SAHF
        JNC ratioFalse
        MOV EAX,1
        ADD ESP,0x10
        RET 4
    ratioFalse:
        XOR EAX,EAX
        ADD ESP,0x10
        RET 4
    }
}
std::int32_t __fastcall meshRecordCount(NativeVehicleGroundClone* self, void*) {
    return reinterpret_cast<NativeVehicleGroundMeshClone*>(self)->records.count; //0077c2bc
}
std::int32_t __fastcall meshCount10(NativeVehicleGroundClone*, void*) { return 0; } //007ef7e8
const NativeVehicleGroundCloneMethods meshMethods{
    reinterpret_cast<decltype(NativeVehicleGroundCloneMethods::destroy)>(&meshDestroy),
    reinterpret_cast<decltype(NativeVehicleGroundCloneMethods::reset)>(&meshReset),
    reinterpret_cast<decltype(NativeVehicleGroundCloneMethods::exceedsRatio)>(&meshExceedsRatio),
    reinterpret_cast<decltype(NativeVehicleGroundCloneMethods::recordCount)>(&meshRecordCount),
    reinterpret_cast<decltype(NativeVehicleGroundCloneMethods::count10)>(&meshCount10),
};
void __fastcall collectionDestroy(NativeVehicleGroundClone* self, void*, std::uint32_t flags) {
    lrc::game::DestroyVehicleGroundCollectionClone(
        reinterpret_cast<NativeVehicleGroundCollectionClone*>(self), flags);
}
void __fastcall collectionReset(NativeVehicleGroundClone* prefix, void*) {
    auto* self = reinterpret_cast<NativeVehicleGroundCollectionClone*>(prefix);
    for (std::int32_t i = 0; i < self->meshes.count; ++i) {
        auto* clone = &self->meshes.entries[i].clone->base;
        clone->methods->reset(clone); //006d4fd4 has no child-null guard
    }
    resetBounds(self->base); //the collection count is retained by reset
}
std::uint8_t __fastcall collectionExceedsRatio(NativeVehicleGroundClone* prefix, void*, float ratio) {
    auto* self = reinterpret_cast<NativeVehicleGroundCollectionClone*>(prefix);
    for (std::int32_t i = 0; i < self->meshes.count; ++i) {
        auto* clone = &self->meshes.entries[i].clone->base;
        if (clone->methods->exceedsRatio(clone, ratio)) return 1;
    }
    return 0; //006d4f94
}
template<bool last> std::int32_t collectionCount(NativeVehicleGroundClone* prefix) {
    auto* self = reinterpret_cast<NativeVehicleGroundCollectionClone*>(prefix);
    std::uint32_t count = 0;
    for (std::int32_t i = 0; i < self->meshes.count; ++i) {
        auto* clone = &self->meshes.entries[i].clone->base;
        count += static_cast<std::uint32_t>(last
            ? clone->methods->count10(clone) : clone->methods->recordCount(clone));
    }
    return static_cast<std::int32_t>(count); //native ADD wraps
}
std::int32_t __fastcall collectionRecordCount(NativeVehicleGroundClone* self, void*) {
    return collectionCount<false>(self); //006d4f4c
}
std::int32_t __fastcall collectionCount10(NativeVehicleGroundClone* self, void*) {
    return collectionCount<true>(self); //006d4f04
}
const NativeVehicleGroundCloneMethods collectionMethods{
    reinterpret_cast<decltype(NativeVehicleGroundCloneMethods::destroy)>(&collectionDestroy),
    reinterpret_cast<decltype(NativeVehicleGroundCloneMethods::reset)>(&collectionReset),
    reinterpret_cast<decltype(NativeVehicleGroundCloneMethods::exceedsRatio)>(&collectionExceedsRatio),
    reinterpret_cast<decltype(NativeVehicleGroundCloneMethods::recordCount)>(&collectionRecordCount),
    reinterpret_cast<decltype(NativeVehicleGroundCloneMethods::count10)>(&collectionCount10),
};
void destroyChildren(NativeVehicleGroundCollectionClone& self) {
    auto count = self.meshes.count;
    for (std::int32_t i = 0; i < count; ++i) {
        auto* clone = self.meshes.entries[i].clone;
        if (clone) {
            clone->base.methods->destroy(&clone->base, 1);
            count = self.meshes.count; //reload only after a non-null deleting call
        }
    }
    self.meshes.count = 0;
    resetBounds(self.base);
}
}
namespace lrc::game {
NativeVehicleGroundMeshClone* CreateVehicleGroundMeshClone(NativeVehicleGroundMesh* mesh) {
    auto* allocator = lrc_score_host::scoreAllocator;
    auto* self = static_cast<NativeVehicleGroundMeshClone*>(allocator->methods->allocate(allocator, 0x44));
    if (!self) return nullptr;
    const auto triangleCount = mesh->triangleCount;
    self->base.methods = &baseMethods;
    self->base.kind = 0x5452465fu;
    resetBounds(self->base);
    self->base.methods = &meshMethods;
    self->records.initialize(lrc_score_host::scoreAllocator); //capture30, no getter
    ConstructNativeGarageBitMask(&self->visited, lrc_score_host::defaultAllocator);
    //007db6d0 inlines the same Bitarray resize/clear template body as006e4eb0.
    //Failure leaves the old bit count; the following clear still uses that count.
    ResizeNativeGarageBitMask(&self->visited, triangleCount);
    ClearNativeGarageBitMask(&self->visited);
    self->records.count = 0;
    resetBounds(self->base);
    self->ratioDenominator = -1;
    if (self->records.capacity < self->records.count + 0x100) {
        auto* memory = self->records.allocator;
        auto* entries = static_cast<NativeVehicleGroundCloneRecord*>(memory->methods->reallocate(
            memory, self->records.entries, self->records.count * 0x80 + 0x8000));
        const auto bytes = memory->methods->blockSize(memory, entries);
        if (entries) {
            self->records.capacity = bytes >> 7;
            self->records.entries = entries;
        }
    }
    return self;
}
NativeVehicleGroundCollectionClone* CreateVehicleGroundCollectionClone(
    NativeVehicleGroundMeshes& source, std::int32_t& revision) {
    auto* allocator = lrc_score_host::scoreAllocator;
    auto* self = static_cast<NativeVehicleGroundCollectionClone*>(allocator->methods->allocate(allocator, 0x34));
    if (self) {
        const auto next = static_cast<std::uint32_t>(revision) + 1u;
        self->base.methods = &baseMethods;
        self->base.kind = 0x54524600u;
        resetBounds(self->base);
        self->base.methods = &collectionMethods;
        self->meshes.initialize(GameFoundationBridge::Required().RequiredScoreAllocator());
        self->revision = static_cast<std::int32_t>(next);
    }
    //006d47d5 dereferences even a failed0x34 allocation. Keep the original
    //allocation contract instead of inventing a successful empty collection.
    if (self->revision != revision) {
        destroyChildren(*self);
        auto count = source.count;
        for (std::int32_t i = 0; i < count; ++i) {
            auto* entry = source.entries + i;
            if (entry->mesh) {
                auto* clone = CreateVehicleGroundMeshClone(entry->mesh);
                self->meshes.append({entry, clone});
                count = source.count; //reload after clone allocation and append
            }
        }
        self->revision = revision;
    }
    return self;
}
void DestroyVehicleGroundMeshClone(NativeVehicleGroundMeshClone* self, std::uint32_t flags) {
    if (self->visited.words) self->visited.allocator->methods->release(self->visited.allocator, self->visited.words);
    if (self->records.entries) self->records.allocator->methods->release(self->records.allocator, self->records.entries);
    self->base.methods = &baseMethods;
    if (flags & 1u) lrc_score_host::releaseAnyMemory(self);
}
void DestroyVehicleGroundCollectionClone(NativeVehicleGroundCollectionClone* self, std::uint32_t flags) {
    self->base.methods = &collectionMethods;
    destroyChildren(*self);
    if (self->meshes.entries) self->meshes.allocator->methods->release(self->meshes.allocator, self->meshes.entries);
    self->base.methods = &baseMethods;
    if (flags & 1u) lrc_score_host::releaseAnyMemory(self);
}
}
