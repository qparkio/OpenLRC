#include "GameApplicationSceneLoadingCalls.h"
#include "game/GameVehiclePhysicalStorage.h"
#include "game/ScoreReplayServices.h"

namespace lrc::game {

namespace {
void refreshPose(NativeScoreVehicle* vehicle, const NativeScoreVector* velocity = nullptr) {
    NativeScoreTransform current;
    vehicle->methods->writeTransform(vehicle, &current);
    if (velocity) {
        auto& physical = *reinterpret_cast<NativePhysicalObjectStorage*>(vehicle);
        physical.velocity = *velocity;
        physical.angularVelocity = {};
    }
    vehicle->methods->refreshPose(vehicle);
}
}

// 004864e8. The solver computes velocity from two samples. Reconstruct
// the previous sample using the same timestep as the next physics tick.
void SetSceneVehicleMotion(NativeScoreVehicle& vehicle, const NativeScoreVector& velocity, float step) {
    const double dx = double(velocity.x) * step;
    const double dy = double(velocity.y) * step;
    const double dz = double(velocity.z) * step;
    for (int index = vehicle.bodyCount; index > 0; --index) {
        auto& body = vehicle.bodies[index - 1];
        body.previous = {float(body.position.x - dx), float(body.position.y - dy),
                         float(body.position.z - dz)};
    }
    refreshPose(&vehicle, &velocity);
}

// The physical solver keeps both samples. Resetting only position would
// introduce an impulse on the first frame after placing the object.
void __fastcall SetSceneVehicleTransform00486438(
    NativeScoreVehicle* vehicle, void*, const NativeScoreTransform* transform) {
    const auto& initial = reinterpret_cast<NativePhysicalObjectStorage*>(vehicle)->initialBodyPositions;
    for (int i = 0; i < vehicle->bodyCount; ++i) {
        auto& body = vehicle->bodies[i];
        body.position = body.previous = initial.entries[i];
    }

    vehicle->methods->applyTransform(vehicle, transform);
    refreshPose(vehicle);
}

}
