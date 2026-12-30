#include "GameCarPlayerPaths.h"
#include "GamePhysicalVector.h"
#include "GameRoadSpline.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameDebugDrawing.h"
#include "include/native_dx9_driver_dispatch.h"
#include <vector>
#include <limits>
#include <memory>

namespace {
using lrc::game::RoadSplinePoint;
using lrc::game::vehicle_math::Vector;

// The two single-precision writes also round values inside the interval.
// A conventional clamp shifts the cut point of adjoining pieces.
double clampParameter(double distance, double limit) {
    const auto positive = std::max(float(distance), 0.f);
    return limit + std::min(float(positive - limit), 0.f);
}

RoadSplinePoint sample(const NativeCarPathCurve& curve, float distance) {
    return {curve.coefficients, double(distance) * curve.inverseLength};
}
} // namespace

void* NativeScorePathSegment::operator new(std::size_t size) {
    auto* memory = lrc::game::GameFoundationBridge::Required().TemporaryAllocator();
    if (void* data = memory->methods->allocate(memory, size)) return data;
    throw std::bad_alloc();
}

void NativeScorePathSegment::operator delete(void* data) noexcept {
    lrc_score_host::releaseAnyMemory(data);
}

NativeCarPathPiece::NativeCarPathPiece(NativeScoreVector from, NativeScoreVector to,
                                       NativeCarPathWidth start, NativeCarPathWidth end)
    : firstPoint(from), secondPoint(to), firstWidth(start), secondWidth(end) {
    const auto delta = Vector(to) - from;
    const auto length = delta.length();
    unitDirection = length ? (delta / length).store() : NativeScoreVector{};
    span = float(length);
    inverseLength = length ? float(1 / length) : 0;
    uniformWidth = std::abs(double(start.first) - end.first) < .3f &&
                   std::abs(double(start.second) - end.second) < .3f;
}

void NativeCarPathPiece::position(NativeScoreVector* output, float distance) const {
    const auto offset = clampParameter(distance, span);
    *output = (Vector(firstPoint) + (Vector(secondPoint) - firstPoint) * offset * inverseLength).store();
}

float NativeCarPathPiece::closestParameter(const NativeScoreVector* point) const {
    return float(clampParameter((Vector(*point) - firstPoint).dot(unitDirection), span));
}

void NativeCarPathPiece::width(NativeCarPathWidth* output, float distance) const {
    if (uniformWidth) { *output = firstWidth; return; }
    const double t = clampParameter(double(inverseLength) * distance, 1);
    *output = {float(firstWidth.first + (double(secondWidth.first) - firstWidth.first) * t),
               float(firstWidth.second + (double(secondWidth.second) - firstWidth.second) * t)};
}

void NativeCarPathPiece::split(float distance, NativeScorePathSegment** first,
                               NativeScorePathSegment** second) const {
    const auto middle = positionAt(distance);
    const auto width = widthAt(distance);
    auto left = std::make_unique<NativeCarPathPiece>(positionAt(0), middle, widthAt(0), width);
    auto right = std::make_unique<NativeCarPathPiece>(middle, positionAt(span), width, widthAt(span));
    *first = left.release();
    *second = right.release();
}

NativeCarPathCurve::~NativeCarPathCurve() {
    if (coefficients) lrc_score_host::releaseAnyMemory(coefficients);
    widths.release();
}

void NativeCarPathCurve::position(NativeScoreVector* output, float distance) const {
    *output = sample(*this, distance).position();
}

void NativeCarPathCurve::tangent(NativeScoreVector* output, float distance) const {
    *output = sample(*this, distance).tangent();
}

void NativeCarPathCurve::direction(NativeScoreVector* output, float distance) const {
    const auto point = sample(*this, distance);
    const Vector derivative{point.derivative(&NativeScoreVector::x), point.derivative(&NativeScoreVector::y),
                            point.derivative(&NativeScoreVector::z)};
    *output = derivative.unit().store();
}

float NativeCarPathCurve::closestParameter(const NativeScoreVector* point) const {
    double best = std::numeric_limits<float>::max(), parameter = 0;
    if (inverseLength > 0) {
        for (double t = 0; t < 1;) {
            const double distance = RoadSplinePoint{coefficients, t}.squaredDistance(*point);
            if (distance < best) {
                best = distance;
                parameter = t;
            }
            const double next = t + inverseLength;
            if (!(next > t)) break;
            t = next;
        }
    }
    return float(parameter * length());
}

void NativeCarPathCurve::width(NativeCarPathWidth* output, float distance) const {
    if (widths.count <= 0) { *output = {}; return; }
    *output = widths.entries[std::clamp(int(distance), 0, widths.count - 1)];
}

float NativeCarPathCurve::curvature(float distance) const {
    return float(sample(*this, distance).projectedCurvature());
}

void NativeCarPathCurve::split(float, NativeScorePathSegment** first, NativeScorePathSegment** second) const {
    // Only the straight source pieces are split. Joining curves are terminal.
    *first = *second = nullptr;
}

namespace {
constexpr std::uint32_t centerColor = 0xff00c8c8u, centerDim = 0xff003232u;
constexpr std::uint32_t firstColor = 0xff00c800u, firstDim = 0xff003200u;
constexpr std::uint32_t secondColor = 0xff0000c8u, secondDim = 0xff000032u;

void depthFunction(unsigned mode) {
    auto* driver = lrc::game::GameDebugDrawingServices::Required().resources.images.driver;
    dagor_native::dx9::Methods(*driver).SetDepthFunction(driver, mode);
}

template<class Draw>
void drawWithDepth(Draw draw, std::uint32_t normal, std::uint32_t hidden) {
    draw(normal);
    depthFunction(5);
    draw(hidden);
    depthFunction(4);
}

void drawPathLine(NativeScoreVector a, NativeScoreVector b, std::uint32_t normal, std::uint32_t hidden) {
    drawWithDepth([&](unsigned color) {
        lrc::game::EngineDrawDebugLine0067f8e8(a.x, a.y, a.z, b.x, b.y, b.z, color);
    }, normal, hidden);
}

using PointList = std::vector<NativeScoreVector>;
void drawPathPoints(const PointList& points, std::uint32_t normal, std::uint32_t hidden) {
    drawWithDepth([&](unsigned color) {
        lrc::game::EngineDrawDebugPolyline0067f820(points.data(), int(points.size()), color);
    }, normal, hidden);
}
} // namespace

void NativeCarPathPiece::draw() const {
    drawPathLine(firstPoint, secondPoint, centerColor, centerDim);
    const Vector side = Vector{-unitDirection.z, 0, unitDirection.x}.unit().store();
    drawPathLine((Vector(firstPoint) + side * firstWidth.first).store(),
                 (Vector(secondPoint) + side * secondWidth.first).store(), firstColor, firstColor);
    drawPathLine((Vector(firstPoint) + side * firstWidth.second).store(),
                 (Vector(secondPoint) + side * secondWidth.second).store(), secondColor, secondColor);
}

void NativeCarPathCurve::draw() const {
    if (!(length() >= 1)) return;
    PointList center, first, second;
    center.reserve(std::size_t(length()) + 2);
    first.reserve(widths.count + 1);
    second.reserve(widths.count + 1);

    const auto sampleEdges = [&](double t, int index) {
        const RoadSplinePoint point{coefficients, t};
        auto position = point.position();
        position.y = float(point.coordinate(&NativeScoreVector::y) + .02f);
        center.push_back(position);
        if (index >= widths.count) return;
        const double x = point.derivative(&NativeScoreVector::x);
        const double z = point.derivative(&NativeScoreVector::z);
        const double size = std::sqrt(z*z + x*x);
        const Vector side = size ? Vector{float(-z / size), 0, float(float(x) / size)} : Vector{};
        const auto w = widths.entries[index];
        first.push_back((Vector(position) + side * w.first).store());
        second.push_back((Vector(position) + side * w.second).store());
    };

    const double step = 1.0 / length();
    float t = 0;
    for (int i = 0;; ++i) {
        sampleEdges(t, i);
        const double next = t + step;
        if (next >= 1 || float(next) <= t) break;
        t = float(next);
    }
    if (widths.count) sampleEdges(1, widths.count - 1);
    drawPathPoints(center, centerColor, centerDim);
    drawPathPoints(first, firstColor, firstDim);
    drawPathPoints(second, secondColor, secondDim);
}
