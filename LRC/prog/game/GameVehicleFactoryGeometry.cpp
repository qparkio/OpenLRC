#include "GameVehicleFactoryGeometry.h"
#include "GameVehicleSceneServices.h"
#include "GameVehicleFactoryHelpers.h"
#include "GameVehicleWheelEffects.h"
#include "GamePlayerActors.h"
#include "integration/GameFoundationBridge.h"
#include "car/VehicleScoreDamage.h"
#include "recovery/physical_materials.h"
#include <cstdarg>
#include <cstring>

namespace {
using namespace lrc;
using namespace lrc::game;
#include "GameVehiclePreparationConstants.inc"
GameVehicleFactory* lrcPhysicalGeometryFactory;

const foundation::DataBlock& property(const foundation::DataBlock& document) {
    const auto* key = GameVehicleFactory::Required().state.propertyName;
    auto& empty = GamePlayerCarServices::Required().EmptyBlock();
    const auto* selected = document.GetBlockByName(key);
    return selected ? *selected : empty;
}
float wordFloat(std::uint32_t bits) {
    float value;
    std::memcpy(&value, &bits, 4);
    return value;
}
std::int32_t __fastcall geometryInsertArray(void** entries, std::int32_t* capacity,
    std::int32_t* count, NativeScoreAllocator* allocator, std::int32_t at,
    std::int32_t added, std::int32_t stride, const void* source, std::int32_t growth) {
    return lrc_score_host::insertArray(entries, capacity, count, allocator,
        at, added, stride, source, growth);
}
void __fastcall geometryDiagnosticContext(const char* path, std::int32_t line) {
    GameFoundationBridge::Required().Diagnostics().SetContext(path, line);
}
void __cdecl geometryDiagnosticImmediate(const char* text, ...) {
    va_list arguments;
    va_start(arguments, text);
    GameFoundationBridge::Required().Diagnostics().VFatal(0, text,
        reinterpret_cast<const unsigned char*>(arguments));
    va_end(arguments);
}
void __cdecl geometryDiagnosticFatal(const char* text, ...) {
    va_list arguments;
    va_start(arguments, text);
    GameFoundationBridge::Required().Diagnostics().VFatal(1, text,
        reinterpret_cast<const unsigned char*>(arguments));
    va_end(arguments);
}
const char* __fastcall geometrySegmentName(const NativeReplaySegment* self) {
    return self->name.characters && self->name.count > 0
        ? self->name.characters : preparationString009bc520; //0046f64c
}
NativeScoreTransform* __fastcall geometryCopySegmentTransform(
    const NativeReplaySegment* self, void*, NativeScoreTransform* result) {
    const auto* input = reinterpret_cast<const std::uint32_t*>(&self->localTransform);
    auto* output = reinterpret_cast<std::uint32_t*>(result);
    for (std::int32_t i = 0; i < 12; ++i) output[i] = input[i]; //0046f660,word order
    return result;
}
std::int32_t __fastcall geometryFindActorSceneNode(NativeActorSceneInstance* instance,
    void*, const char* name) {
    //0068d078 receives the instance in ECX and consumes only the name (RET04).
    //The recovered semantic FindActorSceneNode is cdecl; native callers need
    //this ABI bridge rather than interpreting their name argument as an instance.
    return FindActorSceneNode(instance, name);
}
std::int32_t __fastcall geometryArrayIndexInRange(const NativePhysicalRawTable* table,
    std::int32_t index) {
    return index >= 0 && index < table->count ? 1 : 0; //0048a530
}
std::uint8_t __fastcall geometryPhysicalObjectsOnly(std::int32_t material) {
    return lrc::car::VehicleScoreDamageServices::Required().materials.Material(material)
        .physicalObjectsOnly; //006b7c8c followed by the only read at+32
}
std::uint8_t __fastcall geometryEnsurePhysics(GameVehicleFactory* owner) {
    return owner->EnsurePhysicsConfiguration();
}
void __fastcall geometrySelectIniSection(GameVehicleFactory* owner, void*, const char* name) {
    owner->PhysicsConfiguration().SelectSection(name);
}
struct GeometryPoint2 { float x, y; };
GeometryPoint2* __fastcall geometryIniPoint2(GameVehicleFactory* owner, void*,
    GeometryPoint2* result, const char* key, const GeometryPoint2* fallback) {
    const auto value = owner->PhysicsConfiguration().GetPoint2(key, {fallback->x, fallback->y});
    result->x = value.x;
    result->y = value.y;
    return result;
}

//0056be04's semantic DataBlock lookup executes outside this kernel. The core
// retains its stack alignment, native allocations, all branch chunks and exact
// x87 register destinations. There is no copied absolute SEH registration.
__declspec(naked) void __fastcall calculateGeometry(NativePhysicalFactoryCar*, void*,
    const foundation::DataBlock*) {
    __asm {
        PUSH EBX
        MOV EBX,ESP
        AND ESP,0xfffffff8
        PUSH EBP
        PUSH EBP
        MOV EBP,dword ptr [EBX+4]
        MOV dword ptr [ESP+4],EBP
        MOV EBP,ESP
        SUB ESP,0x388
        MOV dword ptr [EBP-0x70],EDI
        MOV dword ptr [EBP-0x6c],ESI
        MOV dword ptr [EBP-0x44],ECX
#include "GameVehiclePreparationphysical_geometry.inc"
    }
}
__declspec(naked) std::int32_t __cdecl truncated(float) {
    __asm {
        SUB ESP,8
        FNSTCW word ptr [ESP]
        MOVZX EAX,word ptr [ESP]
        OR EAX,0xc00
        MOV dword ptr [ESP+4],EAX
        FLDCW word ptr [ESP+4]
        FLD dword ptr [ESP+12]
        FISTP dword ptr [ESP+4]
        FLDCW word ptr [ESP]
        MOV EAX,dword ptr [ESP+4]
        ADD ESP,8
        RET
    }
}
__declspec(naked) float __cdecl wheelLifeFallback(float) {
    __asm {
        FLD dword ptr [ESP+4]
        FMUL dword ptr [preparationConstant008fcb30]
        RET
    }
}
__declspec(naked) void __fastcall initializePhysicalUp(NativePhysicalFactoryCar*,
    NativeReplaySegment*) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        SUB ESP,0xd0
        PUSH EBX
        PUSH ESI
        PUSH EDI
        MOV dword ptr [EBP-0x34],ECX
        MOV EAX,EDX
#include "GameVehiclePreparationinitial_up.inc"
        POP EDI
        POP ESI
        POP EBX
        MOV ESP,EBP
        POP EBP
        RET
    }
}
void appendPhysicalWheelIndex(ScoreNativeTable<std::int32_t>& table, std::int32_t index) {
    const auto count = table.count;
    if (count + 1 <= table.capacity) {
        table.entries[count] = index;
        ++table.count;
        return;
    }
    const auto advanced = static_cast<std::int32_t>(static_cast<std::uint32_t>(count) + 8u);
    const auto capacity = static_cast<std::int32_t>(static_cast<std::uint32_t>(advanced / 8) * 8u);
    auto* allocator = table.allocator;
    auto* entries = allocator->methods->reallocate(allocator, table.entries,
        static_cast<std::uint32_t>(capacity) * 4u);
    const auto bytes = allocator->methods->blockSize(allocator, entries); //also queried on null
    if (entries) {
        table.capacity = bytes / 4;
        table.entries = static_cast<std::int32_t*>(entries);
        table.entries[table.count] = index; //reload after both allocator calls
        ++table.count;
    } else lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries), &table.capacity, &table.count,
        table.allocator, table.count, 1, 4, &index, 8);
}
}

namespace lrc::game {
__declspec(naked) void __fastcall BuildPhysicalSegmentElement(NativePhysicalSegmentElement*,
    const NativePhysicalBounds*) {
    __asm {
#include "GameVehiclePreparation0048a548.inc"
    }
}
__declspec(naked) void __fastcall ConfigurePhysicalDifferential(NativePhysicalFactoryCar*, void*,
    const foundation::DataBlock*) {
    __asm {
#include "GameVehiclePreparation0056a408.inc"
    }
}
void LoadPhysicalSegmentGeometry(NativePhysicalFactoryCar* self,
    const foundation::DataBlock& document) {
    (void)property(document); //native performs this lookup even though it discards the result
    lrcPhysicalGeometryFactory = &GameVehicleFactory::Required();
    calculateGeometry(self, nullptr, &document);
}
std::int32_t __fastcall PhysicalSegmentMaterial(NativeScoreVehicle* self, void*,
    std::int32_t segment) {
    auto& vehicle = *reinterpret_cast<NativePhysicalVehicleStorage*>(self);
    const auto material = segment == vehicle.base.replayParameter
        ? static_cast<std::int32_t>(vehicle.base.field228) : 0; //00489d3c
    if (material > 0) return material;
    const auto count = vehicle.wheels.count;
    if (count <= 0) return 0;
    const auto* wheels = reinterpret_cast<const NativePhysicalSceneWheel*>(vehicle.wheels.entries);
    for (std::int32_t i = 0; i < count; ++i)
        if (wheels[i].segmentIndex == segment) return static_cast<std::int32_t>(vehicle.field4c4);
    return 0;
}
std::int32_t __fastcall PhysicalWheelIndexByName(NativeScoreVehicle* self, void*, const char* name) {
    if (!name) return -1;
    auto& table = reinterpret_cast<NativePhysicalVehicleStorage*>(self)->wheels;
    for (std::int32_t i = 0; i < table.count; ++i) {
        const auto& text = *reinterpret_cast<const NativeScoreString*>(
            reinterpret_cast<const std::uint8_t*>(table.entries + i) + 4);
        const auto* characters = text.characters && text.count > 0
            ? text.characters : preparationString009bc520;
        if (std::strcmp(characters, name) == 0) return i;
    }
    return -1;
}
void ConfigurePhysicalWheelPresentation(NativePhysicalFactoryCar* self,
    const foundation::DataBlock& document) {
    const auto& configuration = property(document);
    auto& vehicle = self->base.base;
    auto* native = reinterpret_cast<NativeScoreVehicle*>(self);
    vehicle.field4cc = vehicle.field4d0 = -1;
    for (std::int32_t i = 0;; ++i) {
        const auto* wheel = document.GetBlock(i);
        if (!wheel) break;
        const auto* name = wheel->BlockName();
        if (!name || std::strcmp(name, preparationString009c9ca4) != 0 ||
            !wheel->GetBool(preparationString009dd1a0, false)) continue;
        const auto index = native->methods->wheelIndexByName(native,
            wheel->GetStr(preparationString009bd4a4, preparationString009bc520));
        if (vehicle.field4cc == -1) vehicle.field4cc = index;
        else if (vehicle.field4d0 == -1) vehicle.field4d0 = index;
    }
    auto samples = truncated(configuration.GetReal(preparationString009dd1ac, 16));
    if (samples > 200) samples = 200;
    if (samples < 2) samples = 1;
    if (samples > 1) {
        if (vehicle.wheelAngleSamples)
            lrc_score_host::releaseAnyMemory(vehicle.wheelAngleSamples);
        auto* allocator = GameFoundationBridge::Required().RequiredScoreAllocator();
        vehicle.wheelAngleSamples = static_cast<float*>(allocator->methods->allocate(allocator, samples * 4));
        std::memset(vehicle.wheelAngleSamples, 0, samples * 4); //native failed-allocation behavior
        vehicle.wheelAngleSampleCount = samples;
        vehicle.wheelAngleSampleCursor = 0;
        vehicle.wheelAngleSampleValue = 0;
    }
    const auto life = configuration.GetReal(preparationString009dd1c0,
        wheelLifeFallback(wordFloat(vehicle.base.field114)));
    for (std::int32_t i = 0; i < vehicle.base.segments.count; ++i)
        if (i != vehicle.base.replayParameter) vehicle.base.segments.entries[i].coefficient19c = life;
}
void PostInitializePhysicalFactoryGeometry(NativePhysicalFactoryCar* self) {
    LoadPhysicalSegmentGeometry(self, ProfileObject(*self->segmentDefinition));
    auto* native = reinterpret_cast<NativeScoreVehicle*>(self);
    auto* segment = VehicleSelectedSegment(native);
    const auto* translation = reinterpret_cast<const std::uint32_t*>(
        &segment->referenceTransform.columns[9]);
    const auto x = translation[0], y = translation[1], z = translation[2];
    auto& vehicle = self->base.base;
    vehicle.fields2e8[0] = x;
    vehicle.fields2e8[1] = y;
    vehicle.fields2e8[2] = z;
    initializePhysicalUp(self, VehicleSelectedSegment(native)); //second native getter is intentional
    const auto& wheels = ProfileObject(*self->wheelDefinition);
    ConfigurePhysicalDifferential(self, nullptr, &wheels);
    for (std::int32_t index = 0; index < vehicle.wheels.count; ++index) {
        InitializePhysicalWheel(vehicle.wheels.entries + index, nullptr, native);
        appendPhysicalWheelIndex(vehicle.materialControl.storage, index);
    }
    if (vehicle.wheels.count > 8) {
        geometryDiagnosticContext(preparationString009dc8a0, 0x426);
        const auto* name = vehicle.base.name.characters && vehicle.base.name.count > 0
            ? vehicle.base.name.characters : preparationString009bc520;
        geometryDiagnosticImmediate("%s too many wheels %d (only %d allowed)", name,
            vehicle.wheels.count, 8); //009dd0e4; native continues if the diagnostic returns
    }
    ConfigurePhysicalWheelPresentation(self, wheels);
    ConfigurePhysicalFactorySounds(self, property(ProfileObject(*self->definition)));
}
}
