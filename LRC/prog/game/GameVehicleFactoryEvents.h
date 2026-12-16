#pragma once

#include "GameVehicleFactory.h"
#include "GameVehicleFlareRenderer.h"

namespace lrc::game {

struct NativePhysicalFactoryEventPart;
struct NativePhysicalFactoryEventSink;
struct NativePhysicalFactoryEventMethods {
    NativeActorReferenceMethods reference; //six canonical DObject slots
    std::uint32_t (__thiscall* query)(NativePhysicalFactoryEventSink*, std::uint32_t); //+18,0048fda8
    void (__thiscall* emit)(NativePhysicalFactoryEventSink*, std::int32_t, std::int32_t); //+1c,00571e08
    void (__thiscall* update)(NativePhysicalFactoryEventSink*); //+20,00571f5c
};
struct NativePhysicalFactoryEventPart {
    NativeActorReferenceObject reference;
    NativeVehicleDamageMesh* mesh; //+0c,referenced
    std::int32_t index; //+10,mesh.findPart
    std::uint8_t enabled; //+14,mesh.partEnabled
    std::uint8_t unknown15[3];
    ScoreNativeTable<NativePhysicalFactoryFlare*> flares; //+18,owned0x70 records
};
struct NativePhysicalFactoryEventSink {
    NativeActorReferenceObject reference;
    NativeVehicleDamageMesh* mesh; //+0c,referenced
    ScoreNativeTable<NativePhysicalFactoryEventPart*> parts; //+10,referenced
    NativePhysicalFactoryEventPart* named[16]; //+20..5c,each separately referenced
};

NativePhysicalFactoryEventSink* ConstructPhysicalFactoryEventSink(
    NativePhysicalFactoryEventSink*, NativePhysicalFactoryCar*, NativeVehicleDamageMesh*,
    const foundation::DataBlock& helpers); //00570684,RET0c
NativePhysicalFactoryEventPart* ConstructPhysicalFactoryEventPart(
    NativePhysicalFactoryEventPart*, const NativeScoreString&, const foundation::DataBlock&,
    NativeVehicleDamageMesh*, NativePhysicalFactoryCar*); //00570a74,RET10
void DestroyPhysicalFactoryEventSink(NativePhysicalFactoryEventSink*, std::uint32_t); //00570194
void DestroyPhysicalFactoryEventPart(NativePhysicalFactoryEventPart*, std::uint32_t); //0057009c
const NativePhysicalFactoryEventMethods& PhysicalFactoryEventMethods(); //source009dda64,size24
void BindPhysicalFactoryNamedEvent(NativePhysicalFactoryEventSink*,
    NativePhysicalFactoryEventPart*, const NativeScoreString&); //00571308,RET08
void EmitPhysicalFactoryEvent(NativePhysicalFactoryEventSink*, std::int32_t,
    std::int32_t); //00571e08,low byte of the second native word
void UpdatePhysicalFactoryEvents(NativePhysicalFactoryEventSink*); //00571f5c

}
static_assert(sizeof(lrc::game::NativePhysicalFactoryEventMethods) == 0x24);
static_assert(offsetof(lrc::game::NativePhysicalFactoryEventMethods, emit) == 0x1c);
static_assert(offsetof(lrc::game::NativePhysicalFactoryEventMethods, update) == 0x20);
static_assert(sizeof(lrc::game::NativePhysicalFactoryEventPart) == 0x28);
static_assert(offsetof(lrc::game::NativePhysicalFactoryEventPart, flares) == 0x18);
static_assert(sizeof(lrc::game::NativePhysicalFactoryEventSink) == 0x60);
static_assert(offsetof(lrc::game::NativePhysicalFactoryEventSink, parts) == 0x10);
static_assert(offsetof(lrc::game::NativePhysicalFactoryEventSink, named) == 0x20);
