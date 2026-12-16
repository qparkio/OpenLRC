#include "GameVehicleFactoryPreparation.h"
#include "GameVehicleGroundClone.h"
#include "GameVehicleSceneServices.h"
#include "GamePlayerActors.h"
#include "integration/GameActorEngine.h"
#include "integration/GameFoundationBridge.h"
#include "recovery/foundation_datablock.h"
#include <cstdarg>
#include <cstring>
#include <new>

namespace lrc::game {
// Canonical scene owner is reconstructed in GameActorEngine.cpp.
std::int32_t FindActorSceneNode(NativeActorSceneInstance*, const char*);
}

namespace {
using namespace lrc::game;
#include "GameVehiclePreparationConstants.inc"
std::uint32_t* lrcFactoryIndicatorRandom;

struct NativeFactoryHelperTransforms {
    NativeScoreTransform relative;
    NativeScoreTransform configured;
};
static_assert(sizeof(NativeFactoryHelperTransforms) == 0x60);
static_assert(offsetof(NativeFactoryHelperTransforms, configured) == 0x30);

float wordFloat(std::uint32_t word) {
    float value;
    std::memcpy(&value, &word, 4);
    return value;
}

static std::int32_t __fastcall factoryInsertArray(void** entries, std::int32_t* capacity,
    std::int32_t* count, NativeScoreAllocator* allocator, std::int32_t at,
    std::int32_t added, std::int32_t stride, const void* source, std::int32_t growth) {
    return lrc_score_host::insertArray(entries, capacity, count, allocator,
        at, added, stride, source, growth);
}
static void __fastcall factoryDiagnosticContext(const char* path, std::int32_t line) {
    GameFoundationBridge::Required().Diagnostics().SetContext(path, line);
}
static void __cdecl factoryDiagnosticFatal(const char* text, ...) {
    va_list arguments;
    va_start(arguments, text);
    GameFoundationBridge::Required().Diagnostics().VFatal(1, text,
        reinterpret_cast<const unsigned char*>(arguments));
    va_end(arguments);
}
static void __fastcall factoryBindIndicator(NativeVehicleParameterBinding* self,
    void* unused, const char* name, NativeActorSceneInstance* setup,
    const lrc::foundation::DataBlock* block) {
    BindPhysicalIndicator(self, unused, name, setup, block);
}

// The two source regions preserve all original x87 register destinations,
// live intermediate values and stores. The original SEH scaffolding is not
// copied; these arithmetic-only regions cannot call an exception handler.
__declspec(naked) void __cdecl helperRelativeTransform(NativePhysicalFactoryCar*,
    NativeReplaySegment*, NativeDriverTransformOwner*, const NativeScoreVector*) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        SUB ESP,0x100
        PUSH EBX
        PUSH ESI
        PUSH EDI
        MOV EAX,dword ptr [EBP+8]
        MOV dword ptr [EBP-0x40],EAX
        MOV EAX,dword ptr [EBP+0xc]
        MOV dword ptr [EBP-0x44],EAX
        MOV EAX,dword ptr [EBP+0x10]
        MOV dword ptr [EBP-0x54],EAX
        MOV EAX,dword ptr [EBP+0x14]
        MOV ECX,dword ptr [EAX]
        MOV dword ptr [EBP-0xcc],ECX
        MOV ECX,dword ptr [EAX+4]
        MOV dword ptr [EBP-0xc8],ECX
        MOV ECX,dword ptr [EAX+8]
        MOV dword ptr [EBP-0xc4],ECX
#include "GameVehiclePreparationhelper_relative.inc"
        POP EDI
        POP ESI
        POP EBX
        MOV ESP,EBP
        POP EBP
        RET
    }
}
__declspec(naked) void __cdecl partRelativeTransform(const NativeScoreTransform*,
    NativePhysicalFactoryCar*, NativeReplaySegment*) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        SUB ESP,0x90
        PUSH EBX
        PUSH ESI
        PUSH EDI
        MOV EAX,dword ptr [EBP+0xc]
        MOV dword ptr [EBP-0x40],EAX
        MOV EBX,dword ptr [EBP+0x10]
        MOV dword ptr [EBP-0x48],EBX
        MOV dword ptr [EBP-0x5c],0
        XOR ESI,ESI
#include "GameVehiclePreparationpart_relative.inc"
        POP EDI
        POP ESI
        POP EBX
        MOV ESP,EBP
        POP EBP
        RET
    }
}
__declspec(naked) void __fastcall configureIndicators(NativePhysicalFactoryCar*, void*,
    NativeActorSceneInstance*, const lrc::foundation::DataBlock*) {
    __asm {
#include "GameVehiclePreparation005663b8.inc"
    }
}

void appendHelper(ScoreNativeTable<NativeDriverTransformOwner*>& table,
    NativeDriverTransformOwner* helper) {
    //0055eca7 reloads count after successful reallocation before writing.
    const auto count = table.count;
    if (table.capacity < count + 1) {
        const auto requested = ((count + 8) / 8) * 8;
        auto* allocator = table.allocator;
        auto* entries = static_cast<NativeDriverTransformOwner**>(allocator->methods->reallocate(
            allocator, table.entries, requested * 4));
        const auto bytes = allocator->methods->blockSize(allocator, entries);
        if (!entries) {
            lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
                &table.capacity, &table.count, allocator, table.count, 1, 4, &helper, 8);
            return;
        }
        table.capacity = bytes >> 2;
        table.entries = entries;
    }
    table.entries[table.count] = helper;
    ++table.count;
}
}

namespace lrc::game {

NativeReplaySegment* ConstructPhysicalSegment(NativeReplaySegment* self) {
    self->name.capacity = self->name.count = 0;
    self->name.characters = nullptr;
    self->name.allocator = lrc_score_host::stringAllocator;
    if (!self->name.allocator)
        self->name.allocator = lrc_score_host::requiredStringAllocator();
    self->transformOwner = nullptr;
    self->independentTransform = 0;
    self->bodyIndexCapacity = self->bodyIndexCount = 0;
    self->bodyIndices = nullptr;
    self->bodyIndexAllocator = lrc_score_host::scoreAllocator;
    self->elementCapacity = self->elementCount = 0;
    self->elements = nullptr;
    self->elementAllocator = lrc_score_host::scoreAllocator;
    self->storageCapacity = self->storageCount = 0;
    self->storage = nullptr;
    self->storageAllocator = lrc_score_host::scoreAllocator;
    self->wheelIndex = -1;
    const auto positive = wordFloat(0x7f7fffffu);
    const auto negative = wordFloat(0xff7fffffu);
    self->minimum = {positive, positive, positive};
    self->maximum = {negative, negative, negative};
    self->minimum180 = {positive, positive, positive};
    self->maximum18c = {negative, negative, negative};
    self->link198 = nullptr;
    self->coefficient19c = wordFloat(0x3f800000u);
    self->flag1a0 = 0;
    self->visualNode = -1;
    //0046eeec leaves all three transforms, mass and opaque fields unwritten.
    return self;
}

NativeReplaySegment* AddPhysicalFactoryPart(NativePhysicalFactoryCar* self,
    const NativeScoreTransform* transform, const NativeScoreString* name) {
    auto& table = self->base.base.base.segments;
    auto at = table.count;
    const auto required = at + 1;
    bool construct = true;
    if (table.capacity < required) {
        const auto requested = required <= table.capacity + 8 ? table.capacity + 8 : required;
        auto* allocator = table.allocator;
        auto* oldEntries = table.entries;
        const auto capacity = allocator->methods->hasCapacity(allocator, oldEntries, requested * 0x1a8);
        const auto bytes = allocator->methods->blockSize(allocator, oldEntries);
        if (capacity) {
            //Allocator+1c (007a8814) returns bool. The original00563adf/
            //00563b09 byte-to-pointer store cannot represent its retained
            //allocation; the host's true capacity branch keeps that address.
            table.entries = oldEntries;
            table.capacity = bytes / 0x1a8;
            at = table.count;
            table.count = at + 1;
        } else {
            at = lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
                &table.capacity, &table.count, allocator, table.count, 1, 0x1a8, nullptr, 8);
            construct = at >= 0;
        }
    } else table.count = required;
    if (construct) {
        auto* address = table.entries + at;
        if (address) ConstructPhysicalSegment(address);
    }
    if (at < 0) {
        auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext(preparationString009dc8a0, 0x289);
        diagnostics.FatalWithShutdown(preparationString009bdd44,
            preparationString009dc8a0, 0x289, preparationString009dd2c4, preparationString009c7f0c);
    }
    auto* segment = table.entries + at; //native continues after a returning fatal callback
    segment->transformOwner = reinterpret_cast<NativeReplaySegmentTransformOwner*>(self);
    const auto* text = name->characters && name->count > 0 ? name->characters : preparationString009bc520;
    lrc_score_host::assignString(&segment->name, text);
    partRelativeTransform(transform, self, segment);
    return segment;
}

NativeDriverTransformOwner* CreatePhysicalFactoryHelper(NativePhysicalFactoryCar* self,
    const foundation::DataBlock& block) {
    auto* vehicle = reinterpret_cast<NativeScoreVehicle*>(self);
    if (!VehicleSelectedSegment(vehicle)) {
        auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext(preparationString009dc8a0, 0x5c8);
        diagnostics.FatalWithShutdown(preparationString009ca538, block.BlockName());
    }
    auto* segment = VehicleSelectedSegment(vehicle); //second native selection after fatal/query
    auto* allocator = lrc_score_host::temporaryAllocator;
    auto* helper = static_cast<NativeDriverTransformOwner*>(allocator->methods->allocate(allocator, 0x60));
    if (!helper) throw std::bad_alloc();
    auto& table = self->base.base.helpers;
    const auto previousCount = table.count;
    try {
        auto& transforms = *reinterpret_cast<NativeFactoryHelperTransforms*>(helper);
        auto first = block.GetPoint3(preparationString009d953c, {1, 0, 0});
        std::memcpy(transforms.configured.columns, &first, 12);
        auto second = block.GetPoint3(preparationString009d9544, {0, 1, 0});
        std::memcpy(transforms.configured.columns + 3, &second, 12);
        auto third = block.GetPoint3(preparationString009d954c, {0, 0, 1});
        std::memcpy(transforms.configured.columns + 6, &third, 12);
        auto point = block.GetPoint3(preparationString009cdc48, {0, 0, 0});
        NativeScoreVector position;
        std::memcpy(&position, &point, 12);
        helperRelativeTransform(self, segment, helper, &position);
        appendHelper(table, helper);
        if (table.count <= previousCount || !table.entries || table.entries[previousCount] != helper)
            throw std::bad_alloc();
    } catch (...) {
        //0055e7fc ends the native allocation FH state before BLK/math/append.
        //The semantic host's allocation/insertion may throw instead of the
        //native fatal path. Contain that exception without changing successful
        //allocation order or x87 math; published records belong to the Car Tab.
        bool published = false;
        if (table.entries)
            for (auto at = previousCount; at < table.count; ++at)
                if (table.entries[at] == helper) { published = true; break; }
        if (!published) lrc_score_host::releaseAnyMemory(helper);
        throw;
    }
    return helper;
}

__declspec(naked) void __fastcall SetPhysicalBodyData(NativeScoreVehicle*, void*,
    std::int32_t, float, const NativeScoreVector*) {
    __asm {
#include "GameVehiclePreparation0055edcc.inc"
    }
}
__declspec(naked) NativePhysicalBodyConstraint* __fastcall SortPhysicalBodyConstraint(
    NativePhysicalBodyConstraint*, void*, std::int32_t, std::int32_t) {
    __asm {
#include "GameVehiclePreparation00561898.inc"
    }
}
__declspec(naked) std::int32_t __fastcall InsertPhysicalBodyConstraint(
    ScoreNativeTable<NativePhysicalBodyConstraint>*, void*, const NativePhysicalBodyConstraint*) {
    __asm {
#include "GameVehiclePreparation005618b8.inc"
    }
}
__declspec(naked) void __fastcall InitializePhysicalSegment(NativeReplaySegment*, void*,
    const NativeReplayBody*) {
    __asm {
#include "GameVehiclePreparation004710bc.inc"
    }
}
__declspec(naked) void CalculatePhysicalConstraintLengths(NativePhysicalFactoryCar*) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        SUB ESP,0x20
        PUSH EBX
        PUSH ESI
        PUSH EDI
        MOV EAX,dword ptr [EBP+8]
        MOV dword ptr [EBP-0x1c],EAX
#include "GameVehiclePreparationconstraint_lengths.inc"
    preparation_kernel_done:
        POP EDI
        POP ESI
        POP EBX
        MOV ESP,EBP
        POP EBP
        RET
    }
}
void __fastcall BindPhysicalIndicator(NativeVehicleParameterBinding* self, void*, const char* name,
    NativeActorSceneInstance* setup, const foundation::DataBlock* range) {
    auto* source = reinterpret_cast<NativeActorReferenceObject*>(setup->resource);
    if (source) AddActorReference(source);
    auto* old = reinterpret_cast<NativeActorReferenceObject*>(self->owner);
    self->owner = reinterpret_cast<NativeVehicleParameterOwner*>(source);
    if (source) AddActorReference(source);
    if (old) ReleaseActorReference(old);
    if (source) ReleaseActorReference(source);
    self->handle = FindActorSceneNode(setup, name);
    self->scale = range->GetReal(name, wordFloat(0x3f800000u));
}
void ConfigurePhysicalIndicators(NativePhysicalFactoryCar* self, NativeActorSceneInstance* setup,
    const foundation::DataBlock& range) {
    lrcFactoryIndicatorRandom = &GameVehicleFactory::Required().state.indicatorRandom;
    configureIndicators(self, nullptr, setup, &range);
}

}
