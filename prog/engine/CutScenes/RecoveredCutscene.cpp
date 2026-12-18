#include "CutsceneDrawingArithmetic.h"
#include "RecoveredCutscene.h"
#include "../recovery/foundation_datablock.h"

#include <cmath>
#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <utility>

namespace lrc::cutscene {
namespace {
constexpr float radiansPerDegree = 0.01745329238474369f;
constexpr float degreesPerRadian = 57.2957763671875f;
// The look-at helper uses this exact double constant, derived from float pi/2.
constexpr double halfPi = 1.5707963705062866;

// 007BC3DC, large positive float branch of the native CRT reducer. A float
// significand times each 28-bit piece of 4/pi is kept separately, so an input
// near FLT_MAX never loses its fractional quadrant to a rounded pi constant.
// This matters on MSVC x86: its current tan(double) loses range-reduction bits
// for large inputs, whereas the original 007B25E8 -> 007BD53C path does not.
struct ReducedTangent { double angle; unsigned quadrant; };
ReducedTangent reduceLargeTangent(float magnitude) {
    constexpr double fourOverPiParts[] = {
        1.0, 0.0, 0.0, 1.2732395380735397, 6.661622947712331e-9,
        4.552020095620272e-18, 5.0536520378005643e-26,
        3.336573531403905e-34, 2.31774265657771e-43,
        1.410791834880859e-51
    }; // Original 0091B9B0; float exponents need entries 2..9 only.
    std::uint32_t bits;
    std::memcpy(&bits, &magnitude, sizeof(bits));
    const int exponent = static_cast<int>((bits >> 23) & 255) - 68;
    const int firstPart = exponent / 28;
    double high = double(magnitude) * fourOverPiParts[firstPart];
    if (exponent >= firstPart * 28 + 19) {
        std::uint64_t highBits;
        std::memcpy(&highBits, &high, sizeof(highBits));
        highBits &= 0xFFFFFFFF00000000ULL;
        double wholeHigh;
        std::memcpy(&wholeHigh, &highBits, sizeof(wholeHigh));
        high -= wholeHigh;
    }
    const double low = double(magnitude) * fourOverPiParts[firstPart + 1];
    const double sum = high + low;
    // 2^52 rounds to an integer while preserving its low quadrant bits.
    const double biasedInteger = sum + 4503599627370496.0;
    std::uint64_t integerBits;
    std::memcpy(&integerBits, &biasedInteger, sizeof(integerBits));
    auto integer = static_cast<std::uint32_t>(integerBits);
    double rounded = biasedInteger - 4503599627370496.0;
    if (rounded > sum) { rounded -= 1; --integer; }
    double fraction = high - rounded + ((integer & 1) ? -1.0 : 0.0);
    fraction += low;
    fraction += double(magnitude) * fourOverPiParts[firstPart + 2];
    fraction += double(magnitude) * fourOverPiParts[firstPart + 3];
    return {fraction * 0.7853981633974483, (integer + 1) & 7};
}

float largeTangent(float argument) {
    const auto reduced = reduceLargeTangent(std::abs(argument));
    const double square = reduced.angle * reduced.angle;
    // These rational/polynomial branches and constants are 007BD771..007BD840,
    // not a replacement approximation selected from a modern math library.
    if (reduced.quadrant & 2) {
        const double fourth = square * square;
        const double signedAngle = std::signbit(argument) ? reduced.angle : -reduced.angle;
        const double odd = (((-2.871270277715112e-8 * fourth - 2.1680769642972983e-6)
            * fourth - 0.00021164038320686189) * fourth - 0.022222222222617802) * square;
        const double even = ((-2.1240512345336475e-7 * fourth - 2.1376719458601846e-5)
            * fourth - 0.0021164021030466275) * fourth - 0.3333333333333314;
        return static_cast<float>(1.0 / signedAngle + signedAngle * odd + signedAngle * even);
    }
    const double signedAngle = std::signbit(argument) ? -reduced.angle : reduced.angle;
    const double numerator = (((-2.0768358111566296e-8 * square + 0.0002845798781871134)
        * square - 0.02492371890322923) * square + 0.387472363268636) * square;
    const double denominator = ((-0.00029754258756833647 * square + 0.028548074528328273)
        * square - 0.5397379926320508) * square + 1.1624170898059079;
    return static_cast<float>(signedAngle + signedAngle * (numerator / denominator));
}

Vec3 subtract(Vec3 a, Vec3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }

} // namespace

Vec3 offsetAlongLocalZ(Vec3 position, Quaternion q, float distance) {
    // Original builds and rounds a quaternion matrix before transforming a
    // (0, 0, distance) vector. It does not normalize the quaternion.
    const float x = static_cast<float>(2.0 * (double(q.x) * q.z + double(q.y) * q.w));
    const float y = static_cast<float>(2.0 * (double(q.y) * q.z - double(q.w) * q.x));
    const float z = static_cast<float>(2.0 * (double(q.z) * q.z - 0.5 + double(q.w) * q.w));
    return {static_cast<float>(double(position.x) + double(x) * distance),
            static_cast<float>(double(position.y) + double(y) * distance),
            static_cast<float>(double(position.z) + double(z) * distance)};
}
DataBlockParameters::DataBlockParameters(foundation::DataBlock& b) : input_(b), output_(&b) {}
DataBlockParameters::DataBlockParameters(const foundation::DataBlock& b) : input_(b), output_(nullptr) {}
foundation::DataBlock& DataBlockParameters::output() {
    if (!output_) throw std::logic_error("cannot save into a read-only DataBlock");
    return *output_;
}
float DataBlockParameters::getReal(const char* n, float v) const { return input_.GetReal(n,v); }
int DataBlockParameters::getInt(const char* n, int v) const { return input_.GetInt(n,v); }
bool DataBlockParameters::getBool(const char* n, bool v) const { return input_.GetBool(n,v ? 1 : 0) != 0; }
Vec3 DataBlockParameters::getVec3(const char* n, Vec3 v) const {
    const auto p=input_.GetPoint3(n,{v.x,v.y,v.z}); return {p.x,p.y,p.z};
}
std::string DataBlockParameters::getString(const char* n, const char* v) const {
    const char* text=input_.GetStr(n,v); return text ? text : "";
}
void DataBlockParameters::setReal(const char* n,float v) { output().SetReal(n,v); }
void DataBlockParameters::setInt(const char* n,int v) { output().SetInt(n,v); }
void DataBlockParameters::setBool(const char* n,bool v) { output().SetBool(n,v ? 1 : 0); }
void DataBlockParameters::setVec3(const char* n,Vec3 v) { output().SetPoint3(n,{v.x,v.y,v.z}); }
void DataBlockParameters::setString(const char* n,const std::string& v) { output().SetStr(n,v.c_str()); }

void ActionTiming::load(const Parameters& p) {
    startTime = p.getReal("startTime", startTime);
    duration = p.getReal("duration", duration);
}
void ActionTiming::save(Parameters& p) const {
    p.setReal("startTime", startTime);
    p.setReal("duration", duration);
}

Quaternion cameraEuler(float pitch, float yaw, float roll) {
    const double sx = std::sin(double(pitch) * 0.5), cx = std::cos(double(pitch) * 0.5);
    const double sy = std::sin(double(yaw) * 0.5), cy = std::cos(double(yaw) * 0.5);
    const double sz = std::sin(double(roll) * 0.5), cz = std::cos(double(roll) * 0.5);
    // Native rounds the intermediate quaternion Y*X to floats.
    const float x = static_cast<float>(cy * sx);
    const float y = static_cast<float>(sy * cx);
    const float z = static_cast<float>(-sy * sx);
    const float w = static_cast<float>(cy * cx);
    return {static_cast<float>(x * cz + y * sz),
            static_cast<float>(y * cz - x * sz),
            static_cast<float>(z * cz + w * sz),
            static_cast<float>(w * cz - z * sz)};
}

Quaternion lookAtDirection(Vec3 d, float roll) {
    const float pitch = static_cast<float>(-std::atan2(double(d.y),
        std::sqrt(double(d.x) * d.x + double(d.z) * d.z)));
    const float yaw = static_cast<float>(halfPi - std::atan2(double(d.z), double(d.x)));
    return cameraEuler(pitch, yaw, roll);
}

Quaternion pointEuler(Vec3 angles) {
    const double sh = std::sin(double(angles.x) * 0.5), ch = std::cos(double(angles.x) * 0.5);
    const double sa = std::sin(double(angles.y) * 0.5), ca = std::cos(double(angles.y) * 0.5);
    const double sb = std::sin(double(angles.z) * 0.5), cb = std::cos(double(angles.z) * 0.5);
    return {static_cast<float>(ch * ca * sb + sh * sa * cb),
            static_cast<float>(sh * ca * cb + ch * sa * sb),
            static_cast<float>(ch * sa * cb - sh * ca * sb),
            static_cast<float>(ch * ca * cb - sh * sa * sb)};
}

Vec3 pointEulerAngles(Quaternion q) {
    const double test = double(q.x) * q.y + double(q.z) * q.w;
    // These are exact equality tests in the original, not epsilon comparisons.
    if (test == 0.5 || test == -0.5)
        return {static_cast<float>(2.0 * std::atan2(double(q.x), double(q.w))),
                test == 0.5 ? 1.5707963705062866f : -1.5707963705062866f, 0};
    const float xSquared = q.x * q.x;
    const float twiceZSquared = static_cast<float>(double(q.z) * q.z * 2);
    const float asinInput = static_cast<float>(2.0 * double(q.x) * q.y + 2.0 * double(q.z) * q.w);
    return {static_cast<float>(std::atan2(2.0 * double(q.y) * q.w - 2.0 * double(q.x) * q.z,
                                        1.0 - 2.0 * double(q.y) * q.y - 2.0 * double(q.z) * q.z)),
            static_cast<float>(std::asin(double(asinInput))),
            static_cast<float>(std::atan2(2.0 * double(q.x) * q.w - 2.0 * double(q.y) * q.z,
                                        1.0 - 2.0 * xSquared - twiceZSquared))};
}

float fovToProjection(float degrees) {
    const float halfAngle = static_cast<float>(double(degrees) * radiansPerDegree * 0.5);
    // Native float tan wrapper returns a float before reciprocal evaluation.
    const float tangent = std::isfinite(halfAngle) && std::abs(halfAngle) >= 8388608.0f
        ? largeTangent(halfAngle) : static_cast<float>(std::tan(double(halfAngle)));
    return static_cast<float>(1.0 / double(tangent));
}
float projectionToFov(float projection) {
    const float inverse = static_cast<float>(1.0 / double(projection));
    const float angle = static_cast<float>(std::atan(double(inverse)));
    return static_cast<float>(double(angle) * 2.0 * degreesPerRadian);
}

void CameraAction::load(const Parameters& p) {
    ActionTiming::load(p);
    movingPointName = p.getString("movingpointname", "");
}
void CameraAction::save(Parameters& p) const {
    ActionTiming::save(p);
    p.setString("movingpointname", movingPointName);
}
void CameraAction::resolve(ActorResolver& actors) {
    source_ = actors.findMovingPoint(movingPointName);
    if (!source_) throw std::runtime_error("moving point actor not found: " + movingPointName);
}
MovingPointSource& CameraAction::source() const {
    if (!source_) throw std::logic_error("camera action requires begin before update/finish");
    return *source_;
}

bool CameraMove::begin(CameraState& c, ActorResolver& a) {
    resolve(a); c.position = source().position(); return true;
}
bool CameraMove::update(CameraState& c, float, float) {
    c.position = source().position(); return true;
}
bool CameraMove::finish(CameraState& c) { c.position = source().position(); return true; }

bool CameraOrientation::begin(CameraState& c, ActorResolver& a) {
    resolve(a); c.orientation = source().orientation(); return true;
}
bool CameraOrientation::update(CameraState& c, float, float) {
    c.orientation = source().orientation(); return true;
}
bool CameraOrientation::finish(CameraState& c) { c.orientation = source().orientation(); return true; }

void CameraPointing::load(const Parameters& p) {
    CameraAction::load(p);
    rollStart = static_cast<float>(double(p.getReal("wheelstart", 0)) * radiansPerDegree);
    rollEnd = static_cast<float>(double(p.getReal("wheelend", 0)) * radiansPerDegree);
}
void CameraPointing::save(Parameters& p) const {
    CameraAction::save(p);
    p.setReal("wheelstart", static_cast<float>(double(rollStart) * degreesPerRadian));
    p.setReal("wheelend", static_cast<float>(double(rollEnd) * degreesPerRadian));
}
bool CameraPointing::begin(CameraState& c, ActorResolver& a) {
    resolve(a);
    c.orientation = lookAtDirection(subtract(source().position(), c.position), rollStart);
    currentRoll = rollStart;
    return true;
}
bool CameraPointing::update(CameraState& c, float, float dt) {
    currentRoll = static_cast<float>((double(rollEnd) - rollStart) * dt / duration + currentRoll);
    c.orientation = lookAtDirection(subtract(source().position(), c.position), currentRoll);
    return true;
}
bool CameraPointing::finish(CameraState& c) {
    c.orientation = lookAtDirection(subtract(source().position(), c.position), rollEnd);
    return true;
}

void CameraChangeFov::load(const Parameters& p) {
    CameraAction::load(p);
    projectionStart = fovToProjection(p.getReal("fovstart", 90));
    projectionEnd = fovToProjection(p.getReal("fovend", 90));
}
void CameraChangeFov::save(Parameters& p) const {
    CameraAction::save(p);
    p.setReal("fovstart", projectionToFov(projectionStart));
    p.setReal("fovend", projectionToFov(projectionEnd));
}
bool CameraChangeFov::begin(CameraState& c, ActorResolver&) {
    c.projectionScale = projectionStart;
    c.position = entryState.position;
    c.orientation = entryState.orientation;
    return true;
}
bool CameraChangeFov::update(CameraState& c, float elapsed, float) {
    c.projectionScale = static_cast<float>((double(projectionEnd) - projectionStart) * elapsed / duration + projectionStart);
    return true;
}
bool CameraChangeFov::finish(CameraState& c) { c.projectionScale = projectionEnd; return true; }

bool CameraActor::begin(CameraAction& a, ActorResolver& r) { a.begin(state, r); return true; }
bool CameraActor::update(CameraAction& a, float elapsed, float dt) { a.update(state, elapsed, dt); return true; }
bool CameraActor::finish(CameraAction& a) { a.finish(state); return true; }

CubicSegment CubicSegment::fromBezier(Vec3 a, Vec3 b, Vec3 c, Vec3 d) {
    using namespace drawing_arithmetic;
    const auto three = Load(3.0f);
    const auto six = Load(6.0f);
    const float start[] = {a.x, a.y, a.z};
    const float firstControl[] = {b.x, b.y, b.z};
    const float secondControl[] = {c.x, c.y, c.z};
    const float end[] = {d.x, d.y, d.z};
    float cubic[3], quadratic[3], linear[3];
    for (int component = 0; component != 3; ++component) {
        const auto startTimesThree = Multiply(Load(start[component]), three);
        const auto firstTimesThree = Multiply(Load(firstControl[component]), three);
        const auto secondTimesThree = Multiply(Load(secondControl[component]), three);
        auto coefficient = SubtractMemory(firstTimesThree, start[component]);
        coefficient = Subtract(coefficient, secondTimesThree);
        cubic[component] = Store(AddMemory(coefficient, end[component]));

        coefficient = Subtract(startTimesThree, Multiply(Load(firstControl[component]), six));
        quadratic[component] = Store(Add(coefficient, secondTimesThree));
        linear[component] = Store(Subtract(firstTimesThree, startTimesThree));
    }
    return {{cubic[0], cubic[1], cubic[2]},
            {quadratic[0], quadratic[1], quadratic[2]},
            {linear[0], linear[1], linear[2]}, a};
}
Vec3 CubicSegment::evaluate(float t) const {
    return {static_cast<float>(((double(cubic.x) * t * t * t + double(quadratic.x) * t * t) + double(linear.x) * t) + constant.x),
            static_cast<float>(((double(cubic.y) * t * t * t + double(quadratic.y) * t * t) + double(linear.y) * t) + constant.y),
            static_cast<float>(((double(cubic.z) * t * t * t + double(quadratic.z) * t * t) + double(linear.z) * t) + constant.z)};
}

void PointKey::refreshEuler() {
    incomingEuler = pointEulerAngles(incomingOrientation);
    outgoingEuler = pointEulerAngles(outgoingOrientation);
}
void PointKey::setIncomingOrientation(Quaternion q, bool deferEuler) {
    if (!independentTangents) outgoingOrientation = q;
    incomingOrientation = q;
    if (!deferEuler) refreshEuler();
}
void PointKey::setOutgoingOrientation(Quaternion q, bool deferEuler) {
    if (!independentTangents) incomingOrientation = q;
    outgoingOrientation = q;
    if (!deferEuler) refreshEuler();
}
void setTangentLength(float& current, float& opposite, bool independent, float value) {
    if (!independent)
        opposite = current > 1e-10f ? static_cast<float>(double(value) / current * opposite) : value;
    current = value;
}
void PointKey::setIncomingLength(float value) {
    setTangentLength(incomingTangentLength, outgoingTangentLength, independentTangents, value);
}
void PointKey::setOutgoingLength(float value) {
    setTangentLength(outgoingTangentLength, incomingTangentLength, independentTangents, value);
}
void linkTangentOrientations(Quaternion& incomingOrientation, Quaternion& outgoingOrientation) {
    const Quaternion a = incomingOrientation;
    Quaternion b = {-outgoingOrientation.x,-outgoingOrientation.y,-outgoingOrientation.z,-outgoingOrientation.w};
    double dot = double(a.x)*b.x + double(a.y)*b.y + double(a.z)*b.z + double(a.w)*b.w;
    if (dot < 0) { dot = -dot; b = {-b.x,-b.y,-b.z,-b.w}; }
    // Original fast quaternion blend polynomial at t=0.5, followed by its
    // approximate inverse-square-root refinement, not std::sqrt normalization.
    const double correction = (1.0 + dot * -0.8227968811988831f);
    const double k = correction * correction * 0.5854921936988831f;
    const double blend = ((0.5 * k * -2.0 + 1.0) + k) * 0.5;
    const double x = (double(b.x)-a.x)*blend+a.x, y = (double(b.y)-a.y)*blend+a.y;
    const double z = (double(b.z)-a.z)*blend+a.z, w = (double(b.w)-a.w)*blend+a.w;
    const double lengthSquared = x*x+y*y+z*z+w*w;
    const auto estimate = [](double v) { return 1.0214351415634155f + (v - 0.9590659737586975f) * -0.5325155854225159f; };
    double inverse = estimate(lengthSquared);
    if (lengthSquared <= 0.91521198) {
        inverse *= estimate(inverse*inverse*lengthSquared);
        if (lengthSquared <= 0.6521197) inverse *= estimate(inverse*inverse*lengthSquared);
    }
    incomingOrientation = {static_cast<float>(x*inverse),static_cast<float>(y*inverse),static_cast<float>(z*inverse),static_cast<float>(w*inverse)};
    outgoingOrientation = {-incomingOrientation.x,-incomingOrientation.y,-incomingOrientation.z,-incomingOrientation.w};
}
void PointKey::setIndependentTangents(bool value) {
    if (independentTangents != value && !value) {
        linkTangentOrientations(incomingOrientation, outgoingOrientation);
        refreshEuler();
    }
    independentTangents = value;
}
void PointKey::load(const Parameters& p) {
    selected = p.getBool("selected", false);
    setIndependentTangents(p.getBool("angleFlag", false));
    setOutgoingLength(p.getReal("outTangentLength", 0));
    setIncomingLength(p.getReal("inTangentLength", 0));
    setOutgoingOrientation(pointEuler(p.getVec3("outOrientInEulerAngles", {})), true);
    setIncomingOrientation(pointEuler(p.getVec3("inOrientInEulerAngles", {})), true);
    position = p.getVec3("pos", {});
    name = p.getString("name", "");
    refreshEuler();
}
void PointKey::save(Parameters& p) const {
    p.setString("name", name);
    p.setVec3("pos", position);
    p.setVec3("inOrientInEulerAngles", pointEulerAngles(incomingOrientation));
    p.setVec3("outOrientInEulerAngles", pointEulerAngles(outgoingOrientation));
    p.setReal("inTangentLength", incomingTangentLength);
    p.setReal("outTangentLenth", outgoingTangentLength); // Original save typo.
    p.setBool("angleFlag", independentTangents);
    p.setBool("selected", selected);
}

void MovingPointAction::load(const Parameters& p) {
    ActionTiming::load(p);
    movingType = p.getInt("movingType", 0);
    setTargetPointName(p.getString("targetPointName", ""));
}
void MovingPointAction::setTargetPointName(std::string name) {
    targetPointName = std::move(name);
    target_ = nullptr;
}
const PointKey& MovingPointAction::target(PointResolver& points) {
    if (!target_) target_ = points.findPoint(targetPointName);
    if (!target_) throw std::runtime_error("cutscene point not found: " + targetPointName);
    return *target_;
}
bool MovingPointActor::begin(MovingPointAction& action, PointResolver& points) {
    if (!(action.duration >= 1.000000013351432e-10f)) return true;
    const PointKey& key = action.target(points);
    const Vec3 fromControl = offsetAlongLocalZ(currentPosition, currentOrientation, outgoingTangentLength);
    const float incoming = key.independentTangents ? key.incomingTangentLength : -key.incomingTangentLength;
    const Vec3 toControl = offsetAlongLocalZ(key.position, key.incomingOrientation, incoming);
    segment = CubicSegment::fromBezier(currentPosition, fromControl, toControl, key.position);
    return true;
}
bool MovingPointActor::update(const MovingPointAction& action, float elapsed, float) {
    currentPosition = segment.evaluate(elapsed / action.duration);
    return true;
}
bool MovingPointActor::finish(const MovingPointAction& action, PointResolver& points) {
    const PointKey* key = points.findPoint(action.targetPointName);
    if (!key) throw std::runtime_error("cutscene point not found: " + action.targetPointName);
    currentPosition = key->position;
    outgoingTangentLength = key->outgoingTangentLength;
    currentOrientation = key->outgoingOrientation;
    return true;
}

} // namespace lrc::cutscene
