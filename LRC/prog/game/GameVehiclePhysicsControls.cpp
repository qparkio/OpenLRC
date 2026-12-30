#include "GameVehiclePhysicsControls.h"
#include "GameVehiclePhysicalStorage.h"
#include "GameVehicleFactoryLoaders.h"
#include "GamePhysicalVector.h"
#include "GamePhysicalSpatialTree.h"
#include "ScoreAffineTransform.h"
#include "ScoreReplayServices.h"
#include "GameVehicleFactory.h"
#include "integration/GameFoundationBridge.h"
#include <algorithm>
#include <stdexcept>

namespace {
using namespace lrc::game;
using vehicle_math::Vector;
using VehicleList = ScoreNativeTable<NativeScoreVehicle*>;
GameVehiclePhysicsControls* activePhysicalControls;

using vehicle_math::findVehicles;

template<class Visit>
void visitCells(const NativePhysicalSpatialState& state, const int* low, const int* high,
                Visit visit) {
    for (int x = low[0]; x <= high[0]; ++x)
        for (int y = low[1]; y <= high[1]; ++y)
            for (int z = low[2]; z <= high[2]; ++z)
                if (auto* list = findVehicles(state, x, y, z)) visit(*list);
}

// Each suspension binds two chassis points, two sliding points and a fifth
// point locating the wheel off the suspension axis. Solve in that order.
void solveSuspension(const NativePhysicalSpatialState& state, NativeReplayBody* bodies,
                     const NativePhysicalFactoryWheel& wheel) {
    const auto& id = wheel.bodyIndices;
    auto& a = bodies[id[0]];
    auto& b = bodies[id[1]];
    auto& c = bodies[id[2]];
    auto& d = bodies[id[3]];
    const Vector start = a.position;
    const Vector span = Vector(b.position) - start;
    if (span.squared() == 0) return;

    const Vector projection = span / span.squared();
    const auto slide = [&](Vector point, Vector direction, Vector gradient) {
        const Vector foot = start + direction * gradient.dot(point - start);
        return foot + (point - foot) * wheel.mobility;
    };
    // The first projection retains the longitudinal component across the
    // dot product. The other components are read back from float storage.
    const Vector firstSpan{span.x, float(span.y), float(span.z)};
    const Vector first = slide(c.position, firstSpan, projection).store();
    const Vector second = slide(d.position, span.store(), projection.store());
    const Vector delta = second - first;
    const float length = float(delta.length());
    if (length == 0) return;
    const Vector correction = Vector(delta.store()) * ((length - double(wheel.sliderLength)) * 0.5 / length);
    const Vector lower = first + correction;
    const Vector upper = Vector{second.x, float(second.y), float(second.z)} - correction;
    c.position = lower.store();
    d.position = upper.store();
    const Vector separation = upper - lower;
    const float distance = float(separation.length());
    const Vector direction = distance == 0 ? Vector{} :
        Vector((Vector(separation.store()) / distance).store());

    // Centre the chassis pair at its fixed spacing along the slider.
    const double from = direction.dot(start - lower);
    const double to = direction.dot(Vector(b.position) - lower);
    const double offset = (to - (wheel.chassisLength + from)) * 0.5;
    float left = float(from + offset), right = float(to - offset);
    const double error = wheel.springPosition - (from + offset);
    const float limit = wheel.maximumSpringOffset;
    float force = std::clamp(float(error), -limit, limit) * wheel.springCoefficient;

    // Project the relative displacement of both pairs onto the spring.
    const Vector origin{float(lower.x), float(lower.y), lower.z};
    const Vector motion = -Vector(a.previous) - b.previous + origin - d.position
        + c.previous + d.previous;
    const double dt = state.timestep;
    const double inverseMass = double(wheel.chassisInverseMass) + wheel.sliderInverseMass;
    const double speed = (motion.dot(direction) + (double(left) + right)) * 0.5 / dt
        - dt * (inverseMass * force);
    const double capped = (std::min)(std::abs(speed), double(wheel.maximumAmplitudeSpeed));
    const double resistance = speed < 0 ? wheel.negativeResistance : wheel.positiveResistance;
    const double drag = (std::min)(std::abs(speed) / (dt * inverseMass), resistance * capped * capped);
    force = float(speed < 0 ? force + drag : force - drag);

    const auto displace = [&](double impulse) {
        const double amount = wheel.chassisInverseMass * impulse;
        const double next = left + amount;
        left = float(next);
        right = float(right + amount);
        const Vector shift = direction * (wheel.sliderInverseMass * impulse);
        c.position = (Vector(c.position) - shift).store();
        d.position = (Vector(d.position) - shift).store();
        return next;
    };
    const double travel = displace((double(state.timestepSquared) / state.physicalMode) * force);
    if (travel < wheel.springMinimum)
        displace((double(wheel.springMinimum) - left) / inverseMass);
    else if (left > wheel.springMaximum)
        displace((double(wheel.springMaximum) - left) / inverseMass);

    a.position = (origin + direction * left).store();
    const Vector end = origin + direction * right;
    b.position = end.store();
    const Vector axle = end - a.position;
    const float size = float(axle.length());
    const Vector unit = size == 0 ? Vector{} : Vector((axle / size).store());
    const Vector reference = wheel.velocity;
    const Vector side = (reference - unit * unit.dot(reference)).unit();
    bodies[id[4]].position = (Vector(axle.store()) * wheel.axleFraction + a.position
        + side * wheel.sideOffset).store();
}
}

namespace lrc::game {
GameVehiclePhysicsControls::~GameVehiclePhysicsControls() { Deactivate(); }
void GameVehiclePhysicsControls::Activate() {
    if (activePhysicalControls && activePhysicalControls != this)
        throw std::logic_error("The native physical spatial state is already active");
    activePhysicalControls = this;
}
void GameVehiclePhysicsControls::Deactivate() noexcept {
    if (activePhysicalControls == this) activePhysicalControls = nullptr;
}
GameVehiclePhysicsControls& GameVehiclePhysicsControls::Required() {
    if (!activePhysicalControls)
        throw std::logic_error("The native physical spatial state is not bound");
    return *activePhysicalControls;
}
void __fastcall SetPhysicalVehicleResetValue(NativeScoreVehicle* self, void*, float value) {
    GameVehiclePhysicsControls::Required();
    const float next = std::clamp(value, 0.0f, 1.0f);
    if (next != 0) {
        self->resetField260 = 0;
        self->flags250 &= ~0x08000000u;
        self->methods->activate(self);
    }
    self->resetValue = next;
}

void __fastcall SetPhysicalVehicleTurn(NativeScoreVehicle* self, void*, float value) {
    GameVehiclePhysicsControls::Required();
    auto& turn = reinterpret_cast<NativePhysicalVehicleStorage*>(self)->turning;
    const float next = std::clamp(value, -turn.maximumTurn, turn.maximumTurn);
    if (std::abs(double(turn.steeringAngle) - next) > 0.0001) {
        self->methods->activate(self);
        turn.steeringAngle = next;
    }
}

void __fastcall SetPhysicalVehicleFlag300(NativeScoreVehicle* self, void*, float,
    std::uint8_t enabled) {
    GameVehiclePhysicsControls::Required();
    auto& flag = reinterpret_cast<NativePhysicalVehicleStorage*>(self)->boostRequested;
    auto& replay = ScoreReplayServices::Required();
    if (replay.RecordingEnabled() && flag != enabled) {
        struct Change {
            std::uint8_t kind, value;
            std::uint16_t reserved;
            std::int32_t vehicle;
        };
        static_assert(sizeof(Change) == 8);
        const Change event{0xff, enabled, 0, replay.VehicleIndex(self)};
        replay.Emit(0x64726461, &event, sizeof(event));
    }
    flag = enabled;
}

void __fastcall SetPhysicalVehicleResetRates(NativeScoreVehicle* self, void*, float value) {
    std::fill_n(self->resetRates, 8, std::clamp(value, 0.0f, 1.0f));
}

void __fastcall SetPhysicalVehicleResetRate(NativeScoreVehicle* self, void*, std::int32_t index,
    float value) {
    if (index >= 0 && index < 8) self->resetRates[index] = value;
}

void __fastcall QueuePhysicalVehicleUpdate(NativeScoreVehicle* self) {
    auto& queue = GameVehiclePhysicsControls::Required().state.queuedVehicles;
    for (int i = 0; i < queue.count; ++i) {
        if (queue.entries[i] == self) {
            auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
            diagnostics.SetContext("../..\\LRC/prog/car\\physobj.cpp", 0xbae);
            diagnostics.FatalWithShutdown("duplicate object dispose");
        }
    }
    queue.append(self);
}
void __fastcall ActivatePhysicalVehicle(NativeScoreVehicle* self) {
    auto& object = *reinterpret_cast<NativePhysicalObjectStorage*>(self);
    object.enabled05 = 1;
    if ((self->flags250 & 0x10001) != 1) return;
    RemovePhysicalVehicleFromSpatialTree(self);
    auto& active = GameVehiclePhysicsControls::Required().state.activeVehicles;
    active.append(self);
    // Objects flagged 0x800 move behind the new entry in reverse scan order.
    for (int i = active.count - 2; i >= 0; --i) {
        auto* item = active.entries[i];
        if (item->flags250 & 0x800) {
            active.erase(i);
            active.append(item);
        }
    }
    object.wakeTimer = object.wakeDuration;
    if (object.wakeRadius > 0)
        WakePhysicalVehiclesInRadius(&self->position, nullptr, object.wakeRadius);
    self->flags250 = (self->flags250 | 2u) & ~1u;
}

void __fastcall RemovePhysicalVehicleFromSpatialTree(NativeScoreVehicle* self) {
    auto& state = GameVehiclePhysicsControls::Required().state;
    visitCells(state, self->spatialMinimum, self->spatialMaximum, [self](VehicleList& list) {
        for (int i = list.count - 1; i >= 0; --i) {
            if (list.entries[i] == self) {
                list.erase(i);
                break;
            }
        }
    });
}

VehicleList* __fastcall FindPhysicalSpatialLeaf(NativePhysicalSpatialBranch* branch, void*,
    int x, int y, int z, int span) {
    for (int bit = span >> 1; branch && bit > 0; bit >>= 1) {
        const int index = vehicle_math::childIndex(x, y, z, bit);
        const auto& child = branch->children[index];
        if (bit == 1) return child.leaf;
        branch = child.branch;
    }
    return nullptr;
}

void __fastcall WakePhysicalVehiclesInRadius(const NativeScoreVector* position, void*, float radius) {
    auto& state = GameVehiclePhysicsControls::Required().state;
    const auto cell = [&](double value) { return int(std::floor(value / state.cellSize)); };
    const double r = radius;
    const int low[] = {cell(position->x - r), cell(position->y - r), cell(position->z - r)};
    const int high[] = {cell(position->x + r), cell(position->y + r), cell(position->z + r)};
    visitCells(state, low, high, [&](VehicleList& list) {
        for (int i = 0; i < list.count; ) {
            if (auto* object = list.entries[i]) {
                NativeScoreTransform transform;
                object->methods->writeTransform(object, &transform);
                if ((vehicle_math::axis(transform, 3) - *position).length() <= radius) {
                    const int count = list.count;
                    object->methods->activate(object);
                    // Activation normally removes this entry and shifts its neighbours.
                    if (list.count < count || list.entries[i] != object) continue;
                }
            }
            ++i;
        }
    });
}

NativeScoreBoundingBox* __fastcall PhysicalVehicleSegmentBounds(NativeScoreVehicle* self) {
    return reinterpret_cast<NativeScoreBoundingBox*>(&self->segments[self->replayParameter].minimum);
}

void __fastcall RefreshPhysicalVehicleWheelState(NativeScoreVehicle* self) {
    auto& state = GameVehiclePhysicsControls::Required().state;
    auto* wheels = reinterpret_cast<NativePhysicalFactoryWheel*>(self->wheels);
    // Resolve every reference before moving any of the shared body points.
    for (int i = 0; i < self->wheelCount; ++i) {
        auto& wheel = wheels[i];
        auto& segment = self->segments[wheel.referenceSegment];
        NativeScoreTransform body;
        VehicleBodyTransform(&segment, nullptr, &body, self->bodies);
        const auto transform = ComposeLocalTransform(body, segment.captureTransform);
        wheel.velocity = vehicle_math::rotate(transform, wheel.position).store();
    }
    for (int i = 0; i < self->wheelCount; ++i)
        solveSuspension(state, self->bodies, wheels[i]);
}

float __fastcall PhysicalVehicleTorque(NativeScoreVehicle* self, void*, float rpm) {
    const auto& engine = *reinterpret_cast<const NativePhysicalVehicleStorage*>(self);
    const auto& c = engine.engineTorqueCoefficients;
    const double scale = 1.0 + engine.torqueBoost;
    if (rpm <= 0) return 0;
    if (rpm <= engine.engineMinimumRpm) return float((double(c[2]) * rpm + c[3]) * scale);
    if (rpm <= engine.engineMaximumRpm) return float((double(c[0]) * rpm + c[1]) * scale);
    if (rpm >= engine.engineRpmLimit) return 0;
    return float(((double(c[4]) * rpm + c[5]) * rpm + c[6]) * scale);
}
float __fastcall PhysicalVehicleSpeed(NativeScoreVehicle* self) {
    const auto& transform = self->segments[self->replayParameter].referenceTransform;
    const Vector forward = vehicle_math::axis(transform, 2).unit();
    return float(std::abs(forward.dot(self->velocity)) * 3.6f);
}

void __fastcall SetPhysicalVehicleTransform(NativeScoreVehicle* self, void*,
    const NativeScoreTransform* transform, const NativeScoreVector* velocity) {
    SetPhysicalVehicleTransformAndVelocity(self, transform, velocity);
}
void BindPhysicalVehicleControlMethods(NativeScoreVehicleMethods& methods) {
    methods.activate = reinterpret_cast<decltype(NativeScoreVehicleMethods::activate)>(&ActivatePhysicalVehicle);
    methods.speed = reinterpret_cast<decltype(NativeScoreVehicleMethods::speed)>(&PhysicalVehicleSpeed);
    methods.segmentBounds = reinterpret_cast<decltype(NativeScoreVehicleMethods::segmentBounds)>(&PhysicalVehicleSegmentBounds);
    methods.refreshWheelState = reinterpret_cast<decltype(NativeScoreVehicleMethods::refreshWheelState)>(&RefreshPhysicalVehicleWheelState);
}
}
