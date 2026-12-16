#include "CameraPoseMath.h"
#include "../gui/GuiTextArithmetic.h"

namespace lrc::core {
namespace {

// The shared scalar helpers preserve tbyte intermediates and the active x87
// precision mode. Their operations are independent of GUI state.
namespace fp = lrc::gui::text_arithmetic;
using fp::Extended;

Extended SquareRoot(Extended value) {
    Extended result;
    __asm fld tbyte ptr value
    __asm fsqrt
    __asm fstp tbyte ptr result
    return result;
}

double StoreDouble(Extended value) {
    double result;
    __asm fld tbyte ptr value
    __asm fstp result
    return result;
}

Extended Square(Extended value) {
    return fp::Multiply(value, value);
}

Extended LoadDouble(double value) {
    Extended result;
    __asm fld value
    __asm fstp tbyte ptr result
    return result;
}

Extended Negate(Extended value) {
    Extended result;
    __asm fld tbyte ptr value
    __asm fchs
    __asm fstp tbyte ptr result
    return result;
}

Extended NormalizePolynomial(Extended squaredLength) {
    return fp::AddMemory(fp::Multiply(
        fp::AddMemory(squaredLength, -0.9590659737586975f),
        fp::Load(-0.5325155854225159f)), 1.0214351415634155f);
}

Extended NormalizeScale(Extended squaredLength) {
    auto scale = NormalizePolynomial(squaredLength);
    if (!fp::Greater(squaredLength, LoadDouble(0.91521198))) {
        scale = fp::Multiply(NormalizePolynomial(
            fp::Multiply(Square(scale), squaredLength)), scale);
        if (!fp::Greater(squaredLength, LoadDouble(0.6521197))) {
            scale = fp::Multiply(NormalizePolynomial(
                fp::Multiply(Square(scale), squaredLength)), scale);
        }
    }
    return scale;
}

void BlendCameraPose(const CameraPoseKey& first, const CameraPoseKey& second,
    Extended fraction, bool distanceVariant, CameraPoseKey& output) {
    const auto one = fp::Load(1.0f);
    const auto complement = fp::Subtract(one, fraction);

    // Compute all three position intermediates before any output write. This
    // preserves the original result when output aliases one of the inputs.
    std::array<Extended, 3> position;
    for (std::size_t index = 0; index != position.size(); ++index) {
        position[index] = fp::Add(
            fp::Multiply(fp::Load(second.position[index]), fraction),
            fp::Multiply(fp::Load(first.position[index]), complement));
    }
    for (std::size_t index = 0; index != position.size(); ++index) {
        output.position[index] = fp::Store(position[index]);
    }

    if (distanceVariant) {
        output.lens2C = fp::Store(fp::Add(
            fp::Multiply(fp::Load(second.lens2C), fraction),
            fp::Multiply(fp::Load(first.lens2C), complement)));
    } else {
        output.lens2C = fp::Store(fp::Add(
            fp::Multiply(fp::Load(first.lens2C), complement),
            fp::Multiply(fp::Load(second.lens2C), fraction)));
    }
    output.lens30 = fp::Store(fp::Add(
        fp::Multiply(fp::Load(first.lens30), complement),
        fp::Multiply(fp::Load(second.lens30), fraction)));

    const auto dot = fp::Add(fp::Add(fp::Add(
        fp::Multiply(fp::Load(first.orientation[0]), fp::Load(second.orientation[0])),
        fp::Multiply(fp::Load(first.orientation[1]), fp::Load(second.orientation[1]))),
        fp::Multiply(fp::Load(first.orientation[2]), fp::Load(second.orientation[2]))),
        fp::Multiply(fp::Load(first.orientation[3]), fp::Load(second.orientation[3])));
    const bool reverse = fp::LessOrUnordered(dot, fp::Load(0.0f));
    const auto adjustedDot = reverse ? Negate(dot) : dot;
    const auto correction = fp::Multiply(Square(fp::AddMemory(
        fp::Multiply(adjustedDot, fp::Load(-0.8227968811988831f)), 1.0f)),
        fp::Load(0.5854921936988831f));
    const bool upperHalf = fp::Greater(fraction, fp::Load(0.5f));
    const auto parameter = upperHalf ? complement : fraction;
    const auto cubicTerm = fp::Multiply(fp::Multiply(parameter, correction),
        fp::Add(fp::AddMemory(parameter, -3.0f), parameter));

    Extended blend;
    if (upperHalf) {
        blend = fp::Subtract(one, fp::Multiply(parameter, fp::Add(
            correction, fp::AddMemory(cubicTerm, 1.0f))));
    } else if (distanceVariant) {
        blend = fp::Multiply(parameter, fp::Add(correction, fp::Add(one, cubicTerm)));
    } else {
        blend = fp::Multiply(parameter, fp::Add(fp::Add(one, cubicTerm), correction));
    }

    std::array<Extended, 4> quaternion;
    for (std::size_t index = 0; index != quaternion.size(); ++index) {
        auto from = fp::Load(first.orientation[index]);
        auto to = fp::Load(second.orientation[index]);
        if (reverse) {
            to = Negate(to);
            if (!distanceVariant && index == 0) {
                from = LoadDouble(StoreDouble(from));
            }
        }
        quaternion[index] = fp::Add(
            fp::Multiply(fp::Subtract(to, from), blend), from);
    }

    Extended squaredLength;
    if (reverse && distanceVariant) {
        squaredLength = fp::Add(fp::Add(Square(quaternion[2]),
            fp::Add(Square(quaternion[0]), Square(quaternion[1]))), Square(quaternion[3]));
    } else if (reverse) {
        squaredLength = fp::Add(fp::Add(fp::Add(
            Square(quaternion[0]), Square(quaternion[1])),
            Square(quaternion[2])), Square(quaternion[3]));
    } else {
        squaredLength = fp::Add(fp::Add(fp::Add(
            Square(quaternion[1]), Square(quaternion[0])),
            Square(quaternion[2])), Square(quaternion[3]));
    }
    const auto normalization = NormalizeScale(squaredLength);
    for (std::size_t index = 0; index != quaternion.size(); ++index) {
        output.orientation[index] = fp::Store(fp::Multiply(quaternion[index], normalization));
    }
}

Extended Difference(float left, float right) {
    return fp::Subtract(fp::Load(left), fp::Load(right));
}

} // namespace

void InterpolateCameraPoseByFraction(const CameraPoseKey& first,
    const CameraPoseKey& second, float fraction, CameraPoseKey& output) {
    BlendCameraPose(first, second, fp::Load(fraction), false, output);
}

void InterpolateCameraPoseByDistance(const CameraPoseKey& first,
    const CameraPoseKey& second, float distance, CameraPoseKey& output) {
    const auto x = Difference(second.distancePosition[0], first.distancePosition[0]);
    const auto y = Difference(second.distancePosition[1], first.distancePosition[1]);
    const auto z = Difference(second.distancePosition[2], first.distancePosition[2]);
    const auto separation = SquareRoot(fp::Add(fp::Add(Square(x), Square(y)), Square(z)));
    auto fraction = fp::Divide(fp::Load(distance), separation);
    if (fp::LessOrUnordered(fraction, fp::Load(0.0f))) {
        fraction = fp::Load(0.0f);
    } else if (fp::LessOrUnordered(fp::Load(1.0f), fraction)) {
        fraction = fp::Load(1.0f);
    }
    BlendCameraPose(first, second, fraction, true, output);
}

CameraSegmentDistanceExtended MeasureCameraSegmentDistanceExtended(
    const std::array<float, 3>& point,
    const std::array<float, 3>& start,
    const std::array<float, 3>& end) {
    CameraSegmentDistanceExtended result{};
    const auto directionX = Difference(end[0], start[0]);
    const auto directionY = Difference(end[1], start[1]);
    const auto directionZ = Difference(end[2], start[2]);
    const auto relativeX = Difference(point[0], start[0]);
    const auto relativeY = Difference(point[1], start[1]);
    const auto relativeZ = Difference(point[2], start[2]);
    const auto zero = fp::Load(0.0f);
    const auto lengthSquared = fp::Add(
        fp::Add(Square(directionX), Square(directionY)), Square(directionZ));
    const auto length = SquareRoot(lengthSquared);
    const bool degenerate = (fp::Compare(zero, length) & 0x4000) != 0;
    const auto unitX = degenerate ? zero : fp::Divide(directionX, length);
    const auto unitY = degenerate ? zero : fp::Divide(directionY, length);
    const auto unitZ = degenerate ? zero : fp::Divide(directionZ, length);
    const auto projection = fp::Add(fp::Add(
        fp::Multiply(unitX, relativeX), fp::Multiply(unitY, relativeY)),
        fp::Multiply(unitZ, relativeZ));
    result.projection = fp::Store(projection);

    const auto relativeSquared = fp::Add(
        fp::Add(Square(relativeX), Square(relativeY)), Square(relativeZ));
    if (fp::LessOrUnordered(projection, zero)) {
        result.squaredDistance = relativeSquared;
        return result;
    }

    // The original compares squared projection against segment length, then
    // subtracts the separately stored float projection on the interior path.
    if (fp::Greater(Square(projection), lengthSquared)) {
        const auto endpointX = Difference(point[0], end[0]);
        const auto endpointY = Difference(point[1], end[1]);
        const auto endpointZ = Difference(point[2], end[2]);
        result.squaredDistance = fp::Add(fp::Add(
            Square(endpointX), Square(endpointY)), Square(endpointZ));
        return result;
    }

    result.inside = 1;
    const auto interiorSquared = fp::Add(
        fp::Add(Square(relativeX), Square(relativeY)), Square(relativeZ));
    result.squaredDistance = fp::Subtract(
        interiorSquared, Square(fp::Load(result.projection)));
    return result;
}

CameraSegmentDistance MeasureCameraSegmentDistance(
    const std::array<float, 3>& point,
    const std::array<float, 3>& start,
    const std::array<float, 3>& end) {
    const auto measured = MeasureCameraSegmentDistanceExtended(point, start, end);
    return {StoreDouble(measured.squaredDistance), measured.projection, measured.inside};
}

} // namespace lrc::core
