#include "GamePhysicalVector.h"
#include "ScoreAffineTransform.h"
#include "GameVehicleFactoryVisual.h"
#include "integration/GameActorEngine.h"
#include <cstring>

namespace {
using namespace lrc::game;

const NativeScoreTransform& nodeOffset(NativeFactoryVisualSetup& setup, int node) {
    const auto& owner = *reinterpret_cast<const NativeVehicleParameterOwner*>(setup.base.resource);
    for (int i = 0; i < owner.parameters.count; ++i) {
        const auto& parameter = owner.parameters.entries[i];
        if (parameter.handle == node) return parameter.current;
    }
    return GameVehicleSceneServices::Required().state.identity;
}

const NativeScoreTransform* __fastcall localMatrix(NativeActorSceneInstance* instance, void*, int node) {
    if (node < 0 || node >= instance->nodeCount)
        return &GameVehicleSceneServices::Required().state.identity;
    auto& setup = *reinterpret_cast<NativeFactoryVisualSetup*>(instance);
    auto& local = instance->nodes[node].local;
    local = ComposeLocalTransform(setup.transform, nodeOffset(setup, node));
    return &local;
}
void __fastcall setLocalMatrix(NativeActorSceneInstance* prefix, void*, std::int32_t node,
    const NativeScoreTransform* transform) {
    auto* self = reinterpret_cast<NativeFactoryVisualSetup*>(prefix);
    if (node != self->base.centerIndex) return;
    self->transform = *transform;
    for (int i = 0; i < prefix->nodeCount; ++i) localMatrix(prefix, nullptr, i);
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

std::uint32_t __fastcall dispatchProjector(NativeActorSceneRenderOwner*, void*,
        const NativeActorSceneBounds* sphere, std::uint32_t) {
    const auto& projector = GameVehicleSceneServices::Required().state.projector;
    if (!projector.enabled) return 0;
    const auto& center = sphere->center;
    const double radius = sphere->radius;
    const double range = projector.range + radius;
    const auto offset = vehicle_math::Vector(center) - projector.position;
    if (!(offset.squared() <= range * range)) return 0;

    // Project the sphere's axis-aligned bounds into homogeneous clip space.
    // The renderer only distinguishes "entirely outside" from a possible hit.
    const auto* m = projector.transform;
    const auto coordinate = [&](int row) {
        return double(m[row])*center.x + m[12+row] +
               double(m[4+row])*center.y + double(m[8+row])*center.z;
    };
    const auto extent = [&](int row) { return radius * projector.absoluteBasisSums[row]; };
    const double z = coordinate(2), dz = extent(2);
    if (!(z + dz > 0)) return 0;
    const double w = coordinate(3), dw = extent(3);
    if (!(w - dw >= z - dz)) return 0;
    const double limit = double(float(w)) + float(dw);
    const double x = coordinate(0), dx = extent(0);
    if (!(x + dx > -limit) || double(float(x)) - float(dx) > limit) return 0;
    const double y = coordinate(1), dy = extent(1);
    return y + dy > -float(limit) && y - dy <= float(limit);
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
    self->transform = GameVehicleSceneServices::Required().state.identity;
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
