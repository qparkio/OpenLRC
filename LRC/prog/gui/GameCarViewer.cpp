#include "GameCarViewer.h"
#include "integration/GameLuaStrings.h"
#include "game/GamePhysicalVector.h"
#include <new>
#include <cmath>
#include <stdexcept>

namespace lrc::game {
namespace {
GameCarViewerServices* activeViewer;
using vehicle_math::Vector;

NativeScoreTransform viewerBasis(const foundation::Vector3& angles, const foundation::Vector3& pos) {
    // The ini defines inverse rotations about the local X, Y, Z axes.
    const double pitch = -CarViewerRadians(angles.x);
    const double yaw = -CarViewerRadians(angles.y);
    const float roll = float(-CarViewerRadians(angles.z));
    const float sx = float(std::sin(pitch)), cx = float(std::cos(pitch));
    const float sy = float(std::sin(yaw));
    const double cy = std::cos(yaw);
    const Vector x{float(cy), float(double(sx) * sy), float(double(cx) * sy)};
    const Vector y{0, cx, -sx};
    const Vector z{-sy, float(cy * sx), float(cy * cx)};

    const double sine = std::sin(double(roll)), cosine = std::cos(double(roll));
    Vector right = x * cosine - y * float(sine);
    right.z = x.z * float(cosine) - y.z * float(sine);
    const Vector up = x * float(sine) + y * float(cosine);
    return {{float(right.x), float(right.y), float(right.z),
             float(up.x), float(up.y), float(up.z),
             float(z.x), float(z.y), float(z.z), pos.x, pos.y, pos.z}};
}

void initializeViewer(NativeCarViewerOrbit& view, const foundation::IniReader& ini) {
    const auto angles = ini.GetPoint3("ang", {});
    view.radius = view.destinationRadius = ini.GetPoint3("scl", {1, 1, 1}).x;
    view.basis = viewerBasis(angles, ini.GetPoint3("pos", {}));

    const auto radians = [](foundation::Vector3 v) -> NativeScoreVector {
        return {float(CarViewerRadians(v.x)), float(CarViewerRadians(v.y)), float(CarViewerRadians(v.z))};
    };
    view.angles = view.targetAngles = view.originAngles = radians(ini.GetPoint3("origin", {0, 0, 45}));
    view.velocity = view.defaultVelocity = radians(ini.GetPoint3("vel", {30, 30, 25}));
    const auto limits = [](float* out, foundation::Vector2 pair) {
        out[0] = float(CarViewerRadians(pair.x));
        out[1] = float(CarViewerRadians(pair.y));
    };
    limits(view.tetaLimits, ini.GetPoint2("tetaLim", {-8, 70}));
    limits(view.fovLimits, ini.GetPoint2("fovLim", {3, 80}));
}

constexpr double turn = 2.0 * carViewerPi;

double wrapAngle(double value, bool positive) {
    // Limit iterations even if a script passes an exceptionally large angle.
    if (std::abs(value) > turn * 32) value = std::fmod(value, turn);
    if (positive) {
        while (value < 0) value += turn;
        while (value >= turn) value -= turn;
    } else {
        while (value > carViewerPi) value -= turn;
        while (value < -carViewerPi) value += turn;
    }
    return value;
}

void changeAngles(NativeCarViewerOrbit& view, const NativeScoreVector& delta,
                  float noMin, float noMax) {
    const Vector target = Vector(view.angles) + delta;
    auto& angles = view.targetAngles;
    angles = target.store();
    const double start = view.psiLimits[0], end = view.psiLimits[1];
    if (start != noMin || end != noMax) {
        // The permitted arc can straddle zero. Equal distances favour the upper limit.
        if (wrapAngle(target.x - start, true) > wrapAngle(end - start, true))
            angles.x = float(wrapAngle(start - target.x, true) < wrapAngle(target.x - end, true) ? start : end);
    }
    const auto limit = [](double value, const float* bounds) {
        if (value < bounds[0]) return bounds[0];
        return value > bounds[1] ? bounds[1] : float(value);
    };
    angles.y = limit(target.y, view.tetaLimits);
    angles.z = limit(angles.z, view.fovLimits);
}

void setVelocity(NativeCarViewerOrbit& view, float time) {
    if (time > 0) {
        const auto speed = [time](double delta) { return float(std::abs(wrapAngle(delta, false)) / time); };
        const Vector delta = Vector(view.targetAngles) - view.angles;
        view.velocity = {speed(delta.x), speed(float(delta.y)), speed(float(delta.z))};
        view.radiusVelocity = float((double(view.destinationRadius) - view.radius) / time);
    } else {
        view.velocity = view.defaultVelocity;
        view.radiusVelocity = view.destinationRadius < view.radius ? -5.0f : 5.0f;
    }
    const auto velocity = [time](Vector delta) {
        return (time > 0 ? delta / time : delta.unit() * 2).store();
    };
    view.lookVelocity = velocity(Vector(view.destinationLookTo) - view.lookTo);
    view.offsetVelocity = velocity(Vector(view.destinationOffset) - view.offset);
    const auto pair = [&](float* output, const float* target, const float* current) {
        const auto v = velocity({double(target[0])-current[0], double(target[1])-current[1], 0});
        output[0] = v.x;
        output[1] = v.y;
    };
    pair(view.psiLimitVelocity, view.destinationPsiLimits, view.psiLimits);
    pair(view.tetaLimitVelocity, view.destinationTetaLimits, view.tetaLimits);
    pair(view.fovLimitVelocity, view.destinationFovLimits, view.fovLimits);
}

void advanceViewer(NativeCarViewerOrbit& view, float time) {
    const Vector delta = Vector(view.targetAngles) - view.angles;
    const Vector step = Vector(view.velocity) * time;
    const auto increment = [](double value, double maximum) {
        if (value > maximum) return float(maximum);
        return float(value < -maximum ? -maximum : value);
    };
    auto& a = view.angles;
    a.x += increment(wrapAngle(delta.x, false), step.x);
    a.y += increment(float(wrapAngle(delta.y, false)), float(step.y));
    a.z += increment(float(wrapAngle(delta.z, false)), float(step.z));

    const auto move = [time](float& value, float target, float velocity) {
        const double difference = double(target) - value;
        double step = double(time) * velocity;
        if ((step > 0 && step > difference) || (step < 0 && step < difference))
            step = difference;
        value = float(value + step);
        return step;
    };
    const auto translate = [&](NativeScoreVector& position, NativeScoreVector target, NativeScoreVector v) {
        move(position.x, target.x, v.x);
        move(position.y, target.y, v.y);
        move(position.z, target.z, v.z);
    };
    translate(view.lookTo, view.destinationLookTo, view.lookVelocity);
    translate(view.offset, view.destinationOffset, view.offsetVelocity);
    if (move(view.radius, view.destinationRadius, view.radiusVelocity) == 0) view.radiusVelocity = 0;
}

NativeScoreTransform viewerTransform(const NativeCarViewerOrbit& view) {
    using vehicle_math::axis;
    const double psi = view.angles.x, teta = view.angles.y;
    const double horizontal = std::cos(teta);
    const auto direction = Vector{std::cos(psi)*horizontal, std::sin(teta), std::sin(psi)*horizontal}.store();

    const auto& basis = view.basis;
    const Vector target = axis(basis, 3) + vehicle_math::rotate(basis, view.lookTo);
    const Vector x = (axis(basis, 0) * view.radius).store();
    Vector y = axis(basis, 1) * view.radius;
    y.y = float(y.y);
    y.z = float(y.z);
    const Vector z = (axis(basis, 2) * view.radius).store();
    const Vector eye = target + x * direction.x + y * direction.y + z * direction.z;
    // At large world coordinates rounding eye.x before the subtraction visibly
    // changes the orbit. Only y and z used the stored position here.
    const Vector forward = (target - Vector{eye.x, float(eye.y), float(eye.z)}).unit().store();
    Vector right = Vector{forward.z, 0, -forward.x}.unit();
    if (right.x == 0 && right.z == 0) right = {1, 0, 0};
    Vector up = forward.cross(right);
    up.y = float(up.y);
    up.z = float(up.z);
    right = right.store();
    const Vector offset = right * view.offset.x + up * view.offset.y + forward * view.offset.z;
    const Vector position = Vector(eye.store()) + offset;
    return {{float(right.x), float(right.y), float(right.z),
             float(up.x), float(up.y), float(up.z),
             float(forward.x), float(forward.y), float(forward.z),
             float(position.x), float(position.y), float(position.z)}};
}

void setLimits(float* destination, const float* source) {
    destination[0] = source[0];
    destination[1] = source[1];
}
}
GameCarViewerServices::GameCarViewerServices(NativeCarViewerState state,
    GameFoundationBridge& foundation, GameIniFiles& files, math::MathDispatchProvider& math,
    gui::ScreenLog& screenLog) noexcept
    : state(state), foundation(foundation), files(files), math(math), screenLog(screenLog) {}
GameCarViewerServices::~GameCarViewerServices() { Deactivate(); }
void GameCarViewerServices::Activate() {
    if (activeViewer && activeViewer != this) throw std::logic_error("Car viewer already composed");
    activeViewer = this;
}
void GameCarViewerServices::Deactivate() noexcept {
    if (activeViewer != this) return;
    activeViewer = nullptr;
}
GameCarViewerServices& GameCarViewerServices::Required() {
    if (!activeViewer) throw std::logic_error("Car viewer owner is required");
    return *activeViewer;
}
void InitializeCarViewerStatics() {
    auto& state = GameCarViewerServices::Required().state;
    state.initializationWords[0] = 0;
    state.initializationWords[1] = 1;
    for (std::uint32_t i = 0; i != 25; ++i) state.initializationWords[i + 2] = 100 + i;
    state.psiMinimumSentinel = state.psiMaximumSentinel = 0;
    state.staticWord = 0;
}
std::uint32_t __fastcall CarViewerScreenLogCallback(std::uint32_t event, gui::ScreenLogEntry* entry) {
    if (!event) return 1;
    if (event != 1) return 0;
    auto& owner = GameCarViewerServices::Required();
    if (!owner.state.owner) {
        foundation::AssignStringStorage(entry->text, *entry->textAllocator, "no camera");
    } else {
        const auto& angles = owner.state.owner->angles;
        const double values[] = {angles.x * 180.0 / carViewerPi, angles.y * 180.0 / carViewerPi,
                                 angles.z * 180.0 / carViewerPi};
        owner.foundation.FormatScreenLogText(*entry, "pos = %.f, %.f, %.f",
            {reinterpret_cast<const unsigned char*>(values)});
    }
    return 1;
}
void ToggleCarViewerDebug() {
    auto& owner = GameCarViewerServices::Required();
    owner.state.debugEnabled = !owner.state.debugEnabled;
    if (owner.state.debugEnabled)
        owner.screenLog.Append("", reinterpret_cast<std::uint32_t>(&CarViewerScreenLogCallback),
                               0, 0xffffffffu);
}
void CreateCarViewer() {
    auto& services = GameCarViewerServices::Required();
    GameLuaString temporary;
    if (!temporary.value.allocator) temporary.value.allocator = services.foundation.RequiredStringAllocator();
    foundation::IniReader ini;
    ini.LoadFileAndSelect("resources/game/shop_camera.cfg", "shop_car_pos", services.files);
    auto* memory = services.foundation.ScoreAllocator(); //009b6a30, direct native allocation
    void* storage = memory->methods->allocate(memory, sizeof(NativeCarViewerOrbit));
    auto* result = storage ? new (storage) NativeCarViewerOrbit{} : nullptr;
    if (result) initializeViewer(*result, ini);
    services.state.owner = result;
}
void DestroyCarViewer() {
    auto& services = GameCarViewerServices::Required();
    if (services.state.owner) {
        services.foundation.ReleaseAnyMemory(services.state.owner);
        services.state.owner = nullptr;
    }
}
void SetCarViewerDestination(const NativeScoreVector* value) {
    if (auto* self = GameCarViewerServices::Required().state.owner) self->targetAngles = *value;
}
void SetCarViewerPsiLimits(const float* value) {
    if (auto* self = GameCarViewerServices::Required().state.owner) setLimits(self->psiLimits, value);
}
void SetCarViewerTetaLimits(const float* value) {
    if (auto* self = GameCarViewerServices::Required().state.owner) setLimits(self->tetaLimits, value);
}
void SetCarViewerFovLimits(const float* value) {
    if (auto* self = GameCarViewerServices::Required().state.owner) setLimits(self->fovLimits, value);
}
void ChangeCarViewerAngles(const NativeScoreVector* value) {
    auto& state = GameCarViewerServices::Required().state;
    if (state.owner) changeAngles(*state.owner, *value, state.psiMinimumSentinel, state.psiMaximumSentinel);
}
void SetCarViewerLookTo(const NativeScoreVector* value) {
    if (auto* self = GameCarViewerServices::Required().state.owner) self->destinationLookTo = *value;
}
void JumpCarViewerAngles() {
    if (auto* self = GameCarViewerServices::Required().state.owner) self->angles = self->targetAngles;
}
void GetCarViewerTransform(NativeScoreTransform* result) {
    auto& owner = GameCarViewerServices::Required();
    auto& state = owner.state;
    if (!state.owner) return;
    *result = viewerTransform(*state.owner);
    const double halfAngle = state.owner->angles.z * .5;
    state.perspectiveScale = float(1.0 / math::TanDouble(owner.math, halfAngle));
    state.projectionHalfFov = float(halfAngle);
}
void AdvanceCarViewer(float time) {
    if (auto* view = GameCarViewerServices::Required().state.owner) advanceViewer(*view, time);
}
void SetCarViewerVelocityFromTime(float time) {
    if (auto* view = GameCarViewerServices::Required().state.owner) setVelocity(*view, time);
}
void SetCarViewerRadius(float value) {
    if (auto* self = GameCarViewerServices::Required().state.owner)
        self->destinationRadius = value;
}
void SetCarViewerOffset(const NativeScoreVector* value, std::uint8_t immediate) {
    if (auto* self = GameCarViewerServices::Required().state.owner) {
        self->destinationOffset = *value;
        if (immediate) {
            self->offset = *value;
            self->offsetVelocity.x = self->offsetVelocity.y = self->offsetVelocity.z = 0.0f;
        }
    }
}
}
