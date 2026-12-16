#include <cstdio>
#include "GameVehicleFactoryVisual.h"
#include "integration/GameActorEngine.h"
#include <cstring>

namespace {
using namespace lrc::game;
#include "GameVehiclePreparationConstants.inc"
NativeScoreTransform* lrcFactoryVisualIdentity;
NativeVehicleProjectorState* lrcFactoryVisualProjector;

__declspec(naked) void __fastcall updateVisualNode(NativeFactoryVisualSetup*, void*, std::int32_t) {
    __asm {
#include "GameVehiclePreparation0041e2d0.inc"
    }
}
void __fastcall factoryVisualUpdateNode(NativeFactoryVisualSetup* self, void*, std::int32_t node) {
    lrcFactoryVisualIdentity = &GameVehicleSceneServices::Required().state.identity;
    updateVisualNode(self, nullptr, node);
}
__declspec(naked) const NativeScoreTransform* __fastcall visualNodeTransform(
    NativeFactoryVisualSetup*, void*, std::int32_t) {
    __asm {
#include "GameVehiclePreparation0041e510.inc"
    }
}
const NativeScoreTransform* __fastcall localMatrix(NativeActorSceneInstance* self, void*, std::int32_t node) {
    lrcFactoryVisualIdentity = &GameVehicleSceneServices::Required().state.identity;
    return visualNodeTransform(reinterpret_cast<NativeFactoryVisualSetup*>(self), nullptr, node);
}
void __fastcall setLocalMatrix(NativeActorSceneInstance* prefix, void*, std::int32_t node,
    const NativeScoreTransform* transform) {
    auto* self = reinterpret_cast<NativeFactoryVisualSetup*>(prefix);
    if (node != self->base.centerIndex) return;
    //0041e218 copies words sequentially, including any overlapping view.
    auto* destination = reinterpret_cast<std::uint32_t*>(&self->transform);
    const auto* source = reinterpret_cast<const std::uint32_t*>(transform);
    for (std::int32_t index = 0; index < 12; ++index) destination[index] = source[index];
    for (std::int32_t index = 0; index < self->base.nodeCount; ++index)
        factoryVisualUpdateNode(self, nullptr, index);
}
const NativeActorSceneInstanceMethods& visualMethods();
void __fastcall destroyVisual(NativeActorSceneInstance* self, void*, std::uint32_t flags) {
    self->methods = &visualMethods(); //0041b224 restores the derived table before base cleanup
    DestroyActorSceneInstance(self, flags); //006887ec,then releaseAnyMemory forflags&1
}
const NativeActorSceneInstanceMethods& visualMethods() {
    static const auto methods = [] {
        auto table = ActorSceneInstanceMethods();
        table.localMatrix = reinterpret_cast<decltype(table.localMatrix)>(&localMatrix); //+10
        table.destroy = reinterpret_cast<decltype(table.destroy)>(&destroyVisual); //+20
        table.setLocalMatrix = reinterpret_cast<decltype(table.setLocalMatrix)>(&setLocalMatrix); //+24
        return table;
    }();
    return methods; //009bed60,all other slots share the canonical recovered scene owner
}

__declspec(naked) std::uint32_t __fastcall projectorCull(NativeActorSceneRenderOwner*, void*,
    const NativeActorSceneBounds*, std::uint32_t) {
    __asm {
#include "GameVehiclePreparation00420818.inc"
    }
}
std::uint32_t __fastcall dispatchProjector(NativeActorSceneRenderOwner* self, void*,
    const NativeActorSceneBounds* sphere, std::uint32_t argument) {
    lrcFactoryVisualProjector = &GameVehicleSceneServices::Required().state.projector;
    return projectorCull(self, nullptr, sphere, argument); //420818 ignores second word,RET08
}
void __fastcall enableProjectorFlag(NativeActorSceneRenderOwner*, void*, std::uint8_t) {
    auto& owner = GameVehicleSceneServices::Required();
    owner.SetShaderInteger(owner.state.projectorFlagShaderId, 1); //00420acc,RET04
}
void __fastcall disableProjectorFlag(NativeActorSceneRenderOwner*, void*, std::uint8_t) {
    auto& owner = GameVehicleSceneServices::Required();
    owner.SetShaderInteger(owner.state.projectorFlagShaderId, 0); //00421d70,RET04
}
void __fastcall releaseProjector(NativeActorSceneRenderOwner*, void*) {} //00453994:RET
const NativeActorSceneRenderOwnerMethods projectorMethods{
    reinterpret_cast<decltype(NativeActorSceneRenderOwnerMethods::dispatch00)>(&dispatchProjector),
    reinterpret_cast<decltype(NativeActorSceneRenderOwnerMethods::flag04)>(&enableProjectorFlag),
    reinterpret_cast<decltype(NativeActorSceneRenderOwnerMethods::flag08)>(&disableProjectorFlag),
    reinterpret_cast<decltype(NativeActorSceneRenderOwnerMethods::release)>(&releaseProjector),
};
}

namespace lrc::game {
NativeFactoryVisualSetup* ConstructFactoryVisualSetup(NativeFactoryVisualSetup* self,
    NativeGarageVisualResource* resource) {
    ConstructActorSceneInstance(&self->base, reinterpret_cast<NativeActorSceneResource*>(resource));
    self->base.methods = &visualMethods();
    auto& identity = GameVehicleSceneServices::Required().state.identity;
    auto* source = reinterpret_cast<const std::uint32_t*>(&identity);
    auto* destination = reinterpret_cast<std::uint32_t*>(&self->transform);
    for (std::int32_t i = 0; i < 12; ++i) destination[i] = source[i];
    return self;
}
void InitializeVehicleProjectorRenderer() {
    auto& owner = GameVehicleSceneServices::Required().state;
    owner.projectorRenderer.field04 = 0;
    owner.projectorRenderer.field08 = 1;
    owner.projectorTextureIds[0] = owner.projectorTextureIds[1] = -1;
    owner.projectorTextureIds[2] = owner.projectorTextureIds[3] = -1;
    owner.projectorRenderer.base.methods = &projectorMethods; //00420b64 publishes tablelast
}
NativeActorSceneRenderOwner* VehicleProjectorRenderer() {
    return &GameVehicleSceneServices::Required().state.projectorRenderer.base;
}
NativeActorReferenceObject* QueryFactoryVisualResource(NativeActorSceneInstance* self) {
    auto* object = reinterpret_cast<NativeActorReferenceObject*>(self->resource);
    if (!object) return nullptr;
    const auto accepted = object->methods->isClass(object,
        GameVehicleSceneServices::Required().state.parameterResourceClass);
    return accepted ? object : nullptr;
}
}
