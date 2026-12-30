#include "CameraPoseMath.h"
#include <cmath>

namespace lrc::core {
double CameraQuaternionBlend(double dot, double fraction) {
    return QuaternionCurveWeight(dot * QuaternionDotCoefficient, fraction);
}

double CameraQuaternionScale(double squaredLength) {
    double scale = QuaternionScaleStep(squaredLength);
    if (!(squaredLength > 0.91521198)) {
        scale *= QuaternionScaleStep(scale * scale * squaredLength);
        if (!(squaredLength > 0.6521197))
            scale *= QuaternionScaleStep(scale * scale * squaredLength);
    }
    return scale;
}

namespace {
double Square(double value) { return value * value; }

void BlendCameraPose(const CameraPoseKey& first, const CameraPoseKey& second,
    double fraction, bool distanceVariant, CameraPoseKey& output) {
    const auto one = 1.0;
    const auto complement = one - fraction;

    // Compute all three position intermediates before any output write. This
    // preserves the original result when output aliases one of the inputs.
    std::array<double, 3> position;
    for (std::size_t index = 0; index != position.size(); ++index) {
        position[index] = (double(second.position[index]) * fraction) + (double(first.position[index]) * complement);
    }
    for (std::size_t index = 0; index != position.size(); ++index) {
        output.position[index] = float(position[index]);
    }

    if (distanceVariant) {
        output.lens2C = float((double(second.lens2C) * fraction) + (double(first.lens2C) * complement));
    } else {
        output.lens2C = float((double(first.lens2C) * complement) + (double(second.lens2C) * fraction));
    }
    output.lens30 = float((double(first.lens30) * complement) + (double(second.lens30) * fraction));

    double dot = double(first.orientation[0]) * second.orientation[0];
    for (std::size_t i = 1; i < first.orientation.size(); ++i)
        dot += double(first.orientation[i]) * second.orientation[i];
    const bool reverse = !(dot >= 0.0);
    const auto blend = CameraQuaternionBlend(reverse ? -dot : dot, fraction);

    std::array<double, 4> quaternion;
    for (std::size_t index = 0; index != quaternion.size(); ++index) {
        auto from = double(first.orientation[index]);
        auto to = double(second.orientation[index]);
        if (reverse) {
            to = -to;
        }
        quaternion[index] = ((to - from) * blend) + from;
    }

    const double squaredLength = Square(quaternion[0]) + Square(quaternion[1])
        + Square(quaternion[2]) + Square(quaternion[3]);
    const auto normalization = CameraQuaternionScale(squaredLength);
    for (std::size_t index = 0; index != quaternion.size(); ++index) {
        output.orientation[index] = float(quaternion[index] * normalization);
    }
}

double Difference(float left, float right) {
    return double(left) - double(right);
}

} // namespace

void InterpolateCameraPoseByFraction(const CameraPoseKey& first,
    const CameraPoseKey& second, float fraction, CameraPoseKey& output) {
    BlendCameraPose(first, second, double(fraction), false, output);
}

void InterpolateCameraPoseByDistance(const CameraPoseKey& first,
    const CameraPoseKey& second, float distance, CameraPoseKey& output) {
    const auto x = Difference(second.distancePosition[0], first.distancePosition[0]);
    const auto y = Difference(second.distancePosition[1], first.distancePosition[1]);
    const auto z = Difference(second.distancePosition[2], first.distancePosition[2]);
    const auto separation = std::sqrt(((Square(x) + Square(y)) + Square(z)));
    auto fraction = double(distance) / separation;
    if (!(fraction >= 0.0)) {
        fraction = 0.0;
    } else if (!(1.0 >= fraction)) {
        fraction = 1.0;
    }
    BlendCameraPose(first, second, fraction, true, output);
}

CameraSegmentDistance MeasureCameraSegmentDistance(
    const std::array<float, 3>& point,
    const std::array<float, 3>& start,
    const std::array<float, 3>& end) {
    CameraSegmentDistance result{};
    const auto directionX = Difference(end[0], start[0]);
    const auto directionY = Difference(end[1], start[1]);
    const auto directionZ = Difference(end[2], start[2]);
    const auto relativeX = Difference(point[0], start[0]);
    const auto relativeY = Difference(point[1], start[1]);
    const auto relativeZ = Difference(point[2], start[2]);
    const auto zero = 0.0;
    const auto lengthSquared = (Square(directionX) + Square(directionY)) + Square(directionZ);
    const auto length = std::sqrt(lengthSquared);
    const bool degenerate = !(length > 0.0);
    const auto unitX = degenerate ? zero : (directionX / length);
    const auto unitY = degenerate ? zero : (directionY / length);
    const auto unitZ = degenerate ? zero : (directionZ / length);
    const auto projection = ((unitX * relativeX) + (unitY * relativeY)) + (unitZ * relativeZ);
    result.projection = float(projection);

    const auto relativeSquared = (Square(relativeX) + Square(relativeY)) + Square(relativeZ);
    if (!(projection >= zero)) {
        result.squaredDistance = relativeSquared;
        return result;
    }

    // The original compares squared projection against segment length, then
    // subtracts the separately stored float projection on the interior path.
    if (Square(projection) > lengthSquared) {
        const auto endpointX = Difference(point[0], end[0]);
        const auto endpointY = Difference(point[1], end[1]);
        const auto endpointZ = Difference(point[2], end[2]);
        result.squaredDistance = (Square(endpointX) + Square(endpointY)) + Square(endpointZ);
        return result;
    }

    result.inside = 1;
    const auto interiorSquared = (Square(relativeX) + Square(relativeY)) + Square(relativeZ);
    result.squaredDistance = interiorSquared - Square(double(result.projection));
    return result;
}

} // namespace lrc::core
