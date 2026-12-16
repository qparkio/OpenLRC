#include "CutsceneEditorDrawing.h"
#include "../gui/GuiTextArithmetic.h"
#include <array>

namespace lrc::cutscene {
namespace {
using namespace gui::text_arithmetic;

void StoreCoordinate(Extended value, float& destination) {
    auto* target = &destination;
    __asm fld tbyte ptr value
    __asm mov eax, target
    __asm fstp dword ptr [eax]
}

Vec3 StoredVector(Extended x, Extended y, Extended z) {
    Vec3 result;
    StoreCoordinate(x, result.x);
    StoreCoordinate(y, result.y);
    StoreCoordinate(z, result.z);
    return result;
}

float SignedLength(float value, bool independent) {
    auto extended = Load(value);
    if (!independent) {
        __asm fld tbyte ptr extended
        __asm fchs
        __asm fstp tbyte ptr extended
    }
    return Store(extended);
}

// Rows are stored to float before the local tangent is transformed. In
// particular the diagonal is ((q*q - .5) + w*w)*2, not 1-2*(...).
std::array<float, 9> TangentRotation(Quaternion q) {
    const auto x = Load(q.x), y = Load(q.y), z = Load(q.z), w = Load(q.w);
    const auto xx = Multiply(x, x), yy = Multiply(y, y);
    const auto zz = Multiply(z, z), ww = Multiply(w, w);
    const auto xy = Multiply(x, y), yx = Multiply(y, x);
    const auto xz = Multiply(x, z), yz = Multiply(y, z);
    const auto zw = Multiply(z, w), yw = Multiply(y, w), wx = Multiply(w, x);
    const auto two = Load(2.0f);
    auto scale = [&](Extended value) { return Store(Multiply(value, two)); };
    return {
        scale(Add(AddMemory(xx, -0.5f), ww)),
        scale(Subtract(xy, zw)),
        scale(Add(xz, yw)),
        scale(Add(zw, yx)),
        scale(Add(AddMemory(yy, -0.5f), ww)),
        scale(Subtract(yz, wx)),
        scale(Subtract(xz, yw)),
        scale(Add(yz, wx)),
        scale(Add(ww, AddMemory(zz, -0.5f)))
    };
}

Vec3 ControlPoint(const std::array<float, 9>& rotation, Vec3 position, float length) {
    const float coordinates[] = {position.x, position.y, position.z};
    float transformed[3];
    for (int row = 0; row != 3; ++row) {
        auto value = Add(Multiply(Load(rotation[row * 3]), Load(length)),
            Load(Store(Load(coordinates[row]))));
        value = Add(value, Multiply(Load(rotation[row * 3 + 1]), Load(0.0f)));
        value = Add(value, Multiply(Load(rotation[row * 3 + 2]), Load(0.0f)));
        transformed[row] = Store(value);
    }
    return {transformed[0], transformed[1], transformed[2]};
}

Vec3 EvaluateDrawingSample(const CubicSegment& segment, std::int32_t phase) {
    const auto t = FromInteger(phase);
    const float a[] = {segment.cubic.x, segment.cubic.y, segment.cubic.z};
    const float b[] = {segment.quadratic.x, segment.quadratic.y, segment.quadratic.z};
    const float c[] = {segment.linear.x, segment.linear.y, segment.linear.z};
    const float d[] = {segment.constant.x, segment.constant.y, segment.constant.z};
    float result[3];
    for (int component = 0; component != 3; ++component) {
        auto cubic = Multiply(Multiply(Multiply(Load(a[component]), t), t), t);
        auto quadratic = Multiply(Multiply(Load(b[component]), t), t);
        auto linear = Multiply(Load(c[component]), t);
        result[component] = Store(Add(Add(Add(cubic, quadratic), linear), Load(d[component])));
    }
    return {result[0], result[1], result[2]};
}
} // namespace

void DrawPointConnection(EditorPointSource& first, EditorPointSource& second,
    std::uint32_t color, EditorLineSink& sink) {
    const Vec3 start = first.position();
    const auto outgoing = TangentRotation(first.outgoingOrientation());
    const bool firstIndependent = first.independentTangents();
    const float outgoingLength = SignedLength(first.outgoingLength(), firstIndependent);
    const Vec3 firstControl = ControlPoint(outgoing, start, outgoingLength);

    const Vec3 end = second.position();
    const auto incoming = TangentRotation(second.incomingOrientation());
    const bool secondIndependent = second.independentTangents();
    const float incomingLength = SignedLength(second.incomingLength(), secondIndependent);
    const Vec3 secondControl = ControlPoint(incoming, end, incomingLength);

    const auto segment = CubicSegment::fromBezier(start, firstControl, secondControl, end);
    auto previous = EvaluateDrawingSample(segment, 0);
    for (std::int32_t step = 1; step < 10; ++step) {
        // The native IMUL/SAR computes integer division before FILD. Retaining
        // it also retains the eight repeated phase-zero segments.
        const auto next = EvaluateDrawingSample(segment, step / 9);
        sink.line(previous, next, color);
        previous = next;
    }
}

void DrawPointCross(const Vec3& center, float radius, std::uint32_t color,
    EditorLineSink& sink) {
    const auto zero = Load(0.0f);
    const auto r = Load(radius);
    auto x = Load(center.x), y = Load(center.y), z = Load(center.z);
    auto yZero = Add(y, zero), zZero = Add(zero, z);
    sink.line(StoredVector(Subtract(x, r), yZero, zZero),
        StoredVector(Add(x, r), yZero, zZero), color);

    x = Load(center.x); y = Load(center.y); z = Load(center.z);
    auto xZero = Add(x, zero);
    zZero = Add(zero, z);
    sink.line(StoredVector(xZero, Subtract(y, r), zZero),
        StoredVector(xZero, Add(r, y), zZero), color);

    x = Load(center.x); y = Load(center.y); z = Load(center.z);
    xZero = Add(x, zero); yZero = Add(zero, y);
    sink.line(StoredVector(xZero, yZero, Subtract(z, r)),
        StoredVector(xZero, yZero, Add(r, z)), color);
}
} // namespace lrc::cutscene
