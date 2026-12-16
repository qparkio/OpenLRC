#include "GameVehicleFactoryLoaders.h"
#include "GameTrackStorage.h"
#include "GameVehicleFactoryVisual.h"
#include "GameVehicleNativeException.h"
#include "integration/GameActorEngine.h"
#include "integration/GameFoundationBridge.h"
#include "recovery/physical_materials.h"
#include <cstdarg>
#include <cstring>
#include <new>

namespace {
using namespace lrc;
using namespace lrc::game;
#include "GameVehicleFactoryLoaderConstants.inc"

void bindLoaderOwners() {
    loaderGlobal009a10e8 = &GamePlayerCarServices::Required().EmptyBlockStorage();
    auto& factory = GameVehicleFactory::Required().state;
    loaderGlobal0092adf8 = &factory.propertyName;
    loaderGlobal009b6a2c = &lrc_score_host::manager2Allocator;
    loaderGlobal009b6a30 = &lrc_score_host::scoreAllocator;
    loaderGlobal009b6a34 = &lrc_score_host::stringAllocator;
    auto& wheel = factory.wheelDefaults;
    loaderGlobal009317f4 = &wheel.springCoefficient;
    loaderGlobal009317f8 = &wheel.springOffset;
    loaderGlobal009317fc = &wheel.positiveResistance;
    loaderGlobal00931800 = &wheel.negativeResistance;
    loaderGlobal00931804 = &wheel.inertia;
    loaderGlobal00931808 = &wheel.maximumSpringOffset;
    loaderGlobal0093180c = &wheel.maximumAmplitudeSpeed;
    loaderGlobal00931810 = &wheel.mobility;
    loaderGlobal00931814 = &wheel.maximumSpeed;
}

void __fastcall loaderResetBlock(foundation::DataBlock* block) { block->Reset(); }
std::int32_t __fastcall loaderFindName(const foundation::DataBlock* block, void*, const char* key) {
    return block->FindName(key); //00686d04,RET04
}
const foundation::DataBlock* __fastcall loaderFindNextBlock(const foundation::DataBlock* block,
    void*, std::int32_t name, std::int32_t after) {
    return block->FindNextBlock(name, after); //00686c78,RET08
}
const foundation::DataBlock* __fastcall loaderGetBlock(const foundation::DataBlock* block,
    void*, std::int32_t index) { return block->GetBlock(index); }
const char* __fastcall loaderBlockName(const foundation::DataBlock* block) {
    return block->BlockName(); //00680a04: semantic adapter for the preceding native+04 name read
}
std::int32_t __fastcall loaderParameterCount(const foundation::DataBlock* block) {
    return block->ParamCount(); //semantic adapter for native+1c
}
std::int32_t __fastcall loaderBlockCount(const foundation::DataBlock* block) {
    return block->BlockCount(); //semantic adapter for native+0c
}
std::int32_t __fastcall loaderBlockNameId(const foundation::DataBlock* block) {
    const auto* name = block->BlockName();
    return name ? block->FindName(name) : -1; //shared NameMap,semantic adapter for native+04
}
const char* __fastcall loaderBlockString(const foundation::DataBlock* block, void*,
    const char* key, const char* fallback) { return block->GetStr(key, fallback); }
float __fastcall loaderBlockReal(const foundation::DataBlock* block, void*,
    const char* key, float fallback) { return block->GetReal(key, fallback); }
std::int32_t __fastcall loaderBlockInteger(const foundation::DataBlock* block, void*,
    const char* key, std::int32_t fallback) { return block->GetInt(key, fallback); }
std::uint8_t __fastcall loaderBlockBool(const foundation::DataBlock* block, void*,
    const char* key, std::uint8_t fallback) { return block->GetBool(key, fallback); }
NativeScoreVector* __fastcall loaderBlockPoint3(const foundation::DataBlock* block, void*,
    NativeScoreVector* result, const char* key, const NativeScoreVector* fallback) {
    const auto value = block->GetPoint3(key, {fallback->x, fallback->y, fallback->z});
    result->x = value.x;
    result->y = value.y;
    result->z = value.z;
    return result;
}
foundation::IntVector2* __fastcall loaderBlockIPoint2(const foundation::DataBlock* block,
    void*, foundation::IntVector2* result, std::int32_t index) {
    *result = block->GetIPoint2(index); //006871c4,RET08
    return result;
}
foundation::DataBlock* __fastcall loaderConstructBlock(void* storage) {
    static_assert(sizeof(foundation::DataBlock) <= 0x30);
    return new (storage) foundation::DataBlock(); //006806e4,storage already allocated by native owner
}
std::int32_t __fastcall loaderFindMaterial(const char* name) {
    return car::VehicleScoreDamageServices::Required().materials.FindMaterial(name); //006b7c18,ECX=name
}
void* __cdecl loaderCopyBytes(void* result, const void* source, std::int32_t count) {
    return std::memmove(result, source, static_cast<std::uint32_t>(count)); //007bde60
}
const char* __cdecl loaderFindCharacter(const char* text, std::int32_t value) {
    return std::strchr(text, value); //007be910
}
NativeScoreAllocator* __cdecl loaderStringAllocator() {
    return lrc_score_host::requiredStringAllocator(); //007a7e50,string-manager getter
}
NativeScoreAllocator* __cdecl loaderDefaultAllocator() {
    return GameFoundationBridge::Required().RequiredDefaultAllocator(); //007a7e2c
}
NativeScoreString* __fastcall loaderConcatString(const NativeScoreString* left, void*,
    NativeScoreString* result, const NativeScoreString* right) {
    track_storage::ConcatConstruct(*result, *left, *right); //00795cc4,captured LEFT allocator
    return result;
}
std::int32_t __fastcall loaderInsertArray(void** entries, std::int32_t* capacity,
    std::int32_t* count, NativeScoreAllocator* allocator, std::int32_t at,
    std::int32_t added, std::int32_t stride, const void* source, std::int32_t growth) {
    return lrc_score_host::insertArray(entries, capacity, count, allocator,
        at, added, stride, source, growth);
}
void __fastcall loaderDiagnosticContext(const char* path, std::int32_t line) {
    GameFoundationBridge::Required().Diagnostics().SetContext(path, line);
}
void __cdecl loaderDiagnosticFatal(const char* text, ...) {
    va_list arguments;
    va_start(arguments, text);
    GameFoundationBridge::Required().Diagnostics().VFatal(1, text,
        reinterpret_cast<const unsigned char*>(arguments));
    va_end(arguments);
}
NativeActorSceneInstance* __fastcall loaderConstructScene(NativeActorSceneInstance* self,
    void*, NativeActorSceneResource* resource) {
    return ConstructActorSceneInstance(self, resource); //canonical0068cc84 source owner
}
void __fastcall loaderAddReference(NativeActorReferenceObject* object) { AddActorReference(object); }
void __fastcall loaderReleaseReference(NativeActorReferenceObject* object) { ReleaseActorReference(object); }
std::int32_t __fastcall loaderFindSceneNode(NativeActorSceneInstance* self, void*,
    const char* name) { return FindActorSceneNode(self, name); }
NativeReplaySegment* __fastcall loaderAddPart(NativePhysicalFactoryCar* self, void*,
    const NativeScoreTransform* transform, const NativeScoreString* name) {
    return AddPhysicalFactoryPart(self, transform, name);
}
void __fastcall loaderUnwindRawTable(const NativePhysicalRawTable* table) {
    if (table->entries) table->allocator->methods->release(table->allocator, table->entries);
    //0044301c/00402470/004136a8 do not clear the original pointer/count words.
}
void __fastcall loaderUnwindAllocation(void* memory, NativeScoreAllocator* unusedAllocator) {
    lrc_score_host::releaseAnyMemory(memory); //00703408→007a792c, ignores EDX
}
void __fastcall loaderUnwindReference(NativeActorReferenceObject** reference) {
    auto* object = *reference;
    *reference = nullptr; //005a3534 clears the pointer before00688104
    if (object) ReleaseActorReference(object);
}
#include "GameVehicleLoaderUnwindActions.inc"
}

#include "GameVehicleLoaderUnwindInfo.inc"

namespace {
__declspec(naked) NativePhysicalSegmentElement* __fastcall loaderInitializeElement(
    NativePhysicalSegmentElement*) {
    __asm {
#include "GameVehicleFactoryLoader00561a34.inc"
    }
}

//Original frame/state writes and all unwind maps remain present. Handler
//addresses resolve to source SafeSEH thunks and the linked MSVC x86 runtime.
__declspec(naked) void __fastcall loadSegments(NativePhysicalFactoryCar*, void*,
    const foundation::DataBlock*) {
    __asm {
#include "GameVehicleFactoryLoader005602c0.inc"
    }
}
__declspec(naked) void __fastcall loadWheels(NativePhysicalFactoryCar*, void*,
    const foundation::DataBlock*) {
    __asm {
#include "GameVehicleFactoryLoader00561d24.inc"
    }
}
__declspec(naked) void __fastcall loadHelperBodyLinks(NativePhysicalFactoryCar*, void*,
    const foundation::DataBlock*, const foundation::DataBlock*) {
    __asm {
#include "GameVehicleFactoryLoader00565840.inc"
    }
}
__declspec(naked) std::int32_t __fastcall loadDamageGroup(VehicleScoreDamage*,
    void*, const foundation::DataBlock*) {
    __asm {
#include "GameVehicleFactoryLoader00561a9c.inc"
    }
}
__declspec(naked) void __fastcall addElement(NativePhysicalFactoryCar*, void*,
    NativeReplaySegment*, const NativePhysicalSegmentElement*, const NativeScoreString*,
    std::int32_t, std::int32_t) {
    __asm {
#include "GameVehicleFactoryLoader005640ac.inc"
    }
}
__declspec(naked) std::int32_t __fastcall addBody(NativePhysicalFactoryCar*, void*,
    const NativeScoreString*, const NativeScoreString*, const foundation::DataBlock*) {
    __asm {
#include "GameVehicleFactoryLoader00564460.inc"
    }
}
__declspec(naked) void __fastcall configureWheel(NativePhysicalFactoryCar*, void*,
    NativePhysicalFactoryWheel*, const char*, const foundation::DataBlock*) {
    __asm {
#include "GameVehicleFactoryLoader00564800.inc"
    }
}
}

namespace lrc::game {
void LoadPhysicalFactorySegments(NativePhysicalFactoryCar* self,
    const foundation::DataBlock& document) {
    bindLoaderOwners();
    loadSegments(self, nullptr, &document);
}
void LoadPhysicalFactoryWheels(NativePhysicalFactoryCar* self,
    const foundation::DataBlock& document) {
    bindLoaderOwners();
    loadWheels(self, nullptr, &document);
}
void LoadPhysicalFactoryHelperBodyLinks(NativePhysicalFactoryCar* self,
    const foundation::DataBlock& segment, const foundation::DataBlock& wheel) {
    bindLoaderOwners();
    loadHelperBodyLinks(self, nullptr, &segment, &wheel);
}
std::int32_t __fastcall LoadPhysicalFactoryDamageGroup(VehicleScoreDamage* self,
    void*, const foundation::DataBlock* document) {
    bindLoaderOwners();
    return loadDamageGroup(self, nullptr, document);
}
void __fastcall AddPhysicalFactoryElement(NativePhysicalFactoryCar* self, void*,
    NativeReplaySegment* segment, const NativePhysicalSegmentElement* element,
    const NativeScoreString* name, std::int32_t material, std::int32_t damageGroup) {
    bindLoaderOwners();
    addElement(self, nullptr, segment, element, name, material, damageGroup);
}
std::int32_t __fastcall AddPhysicalFactoryBody(NativePhysicalFactoryCar* self, void*,
    const NativeScoreString* prefix, const NativeScoreString* suffix,
    const foundation::DataBlock* document) {
    bindLoaderOwners();
    return addBody(self, nullptr, prefix, suffix, document);
}
void __fastcall ConfigurePhysicalFactoryWheel(NativePhysicalFactoryCar* self, void*,
    NativePhysicalFactoryWheel* wheel, const char* name, const foundation::DataBlock* document) {
    bindLoaderOwners();
    configureWheel(self, nullptr, wheel, name, document);
}
}
#include "GameVehicleFactoryLoaders.lifted_thunks.inc"
