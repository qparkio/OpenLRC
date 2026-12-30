#include "CameraPoseController.h"
#include <cmath>

#include <cstring>
#include <stdexcept>

namespace lrc::core {
namespace {

using lrc::foundation::ContainerAllocator;
using lrc::foundation::RawStorage;

double Square(double value) {
    return value * value;
}

double Difference(float left, float right) {
    return double(left) - double(right);
}

bool EqualOrUnordered(double left, double right) {
    return !(left < right || left > right);
}

double LengthSquared(const std::array<float, 3>& left,
    const std::array<float, 3>& right) {
    return (Square(Difference(left[0], right[0])) + Square(Difference(left[1], right[1]))) + Square(Difference(left[2], right[2]));
}

struct SelectedPose {
    std::array<float, 3> position;
    std::array<double, 4> orientation;
    float lookAt;
};

SelectedPose ReadPose(const CameraPoseKey& key, float& lens) {
    SelectedPose result;
    result.position = key.position;
    for (std::size_t index = 0; index != result.orientation.size(); ++index) {
        result.orientation[index] = double(key.orientation[index]);
    }
    result.lookAt = key.lens30;
    lens = key.lens2C;
    return result;
}

struct SegmentSelection {
    std::int32_t index = -1;
    float squaredDistance = -1.0f;
    float projection = 0.0f;
    bool inside = false;
};

// The inlined scan differs from 006EB384: some differences, normalized Y and
// candidate distance are explicitly stored as float. Keep those stores here.
SegmentSelection FindNearestSegment(const CameraPoseController& controller,
    const std::array<float, 3>& target) {
    SegmentSelection selected;
    const std::array<float, 3> point = {float(double(target[0])),
        float(double(target[1])), float(double(target[2]))};
    const auto zero = 0.0;
    for (std::uint32_t index = 0; index + 1 < controller.count; ++index) {
        const auto& start = controller.keys[index].distancePosition;
        const auto& end = controller.keys[index + 1].distancePosition;
        const auto relativeX = Difference(point[0], start[0]);
        const float relativeY = float(Difference(point[1], start[1]));
        const float relativeZ = float(Difference(point[2], start[2]));
        const auto directionX = Difference(end[0], start[0]);
        const auto directionY = Difference(end[1], start[1]);
        const auto directionZ = Difference(end[2], start[2]);
        const float storedX = float(directionX);
        const float storedY = float(directionY);
        const auto length = std::sqrt(((Square(directionX) + Square(directionY)) + Square(directionZ)));
        auto unitX = zero;
        auto unitY = zero;
        auto unitZ = zero;
        if (!EqualOrUnordered(length, zero)) {
            unitX = double(storedX) / length;
            unitY = double(float(double(storedY) / length));
            unitZ = directionZ / length;
        }
        const auto projection = ((unitX * relativeX) + (unitY * double(relativeY))) + (unitZ * double(relativeZ));
        double distance;
        bool inside = false;
        if (!(projection >= zero)) {
            distance = (Square(relativeX) + Square(double(relativeY))) + Square(double(relativeZ));
        } else {
            const auto segmentSquared = (Square(double(storedX)) + Square(double(storedY))) + Square(directionZ);
            if (!(segmentSquared >= Square(projection))) {
                distance = LengthSquared(point, end);
            } else {
                inside = true;
                distance = ((Square(relativeX) + Square(double(relativeY))) + Square(double(relativeZ))) - Square(projection);
            }
        }
        bool replace = !(double(selected.squaredDistance) >= zero);
        if (!replace) {
            if (distance >= selected.squaredDistance
                || (!inside && selected.inside)) {
                const auto limit = std::sqrt(distance) + std::sqrt(LengthSquared(start, end));
                replace = std::sqrt(double(selected.squaredDistance)) > limit;
            } else {
                replace = true;
            }
        }
        if (replace) {
            selected.index = static_cast<std::int32_t>(index);
            selected.inside = inside;
            selected.squaredDistance = float(distance);
            selected.projection = float(projection);
        }
    }
    return selected;
}

SelectedPose SelectSegmentPose(const CameraPoseController& controller,
    const std::array<float, 3>& target, float& lens,
    CameraPoseControllerEnvironment& environment) {
    const auto selected = FindNearestSegment(controller, target);
    if (selected.index < 0) {
        throw std::invalid_argument("native nearest-segment evaluation needs at least two keys");
    }
    const auto segment = selected.index;
    const auto length = std::sqrt(LengthSquared(controller.keys[segment + 1].distancePosition,
        controller.keys[segment].distancePosition));
    FormatCameraControllerDiagnostic(environment, segment,
        (double(selected.projection) / length),
        std::sqrt(double(selected.squaredDistance)));

    bool previous = false;
    bool next = false;
    float previousDistance = 0.0f, nextDistance = 0.0f;
    float previousProjection = 0.0f, nextProjection = 0.0f;
    const auto threshold = (2.5 * double(selected.squaredDistance)) * 2.5;
    if (segment > 0) {
        const auto measured = MeasureCameraSegmentDistance(target,
            controller.keys[segment - 1].distancePosition,
            controller.keys[segment].distancePosition);
        previousDistance = float(measured.squaredDistance);
        previousProjection = measured.projection;
        previous = measured.inside != 0;
        if (previousDistance > threshold) previous = false;
    }
    if (std::uint32_t(segment + 2) < controller.count) {
        const auto measured = MeasureCameraSegmentDistance(target,
            controller.keys[segment + 1].distancePosition,
            controller.keys[segment + 2].distancePosition);
        nextDistance = float(measured.squaredDistance);
        nextProjection = measured.projection;
        next = measured.inside != 0;
        if (nextDistance > threshold) next = false;
    }
    if (previous && next) {
        if (previousDistance > nextDistance) previous = false;
        else next = false;
    }

    CameraPoseKey primary{};
    InterpolateCameraPoseByDistance(controller.keys[segment], controller.keys[segment + 1],
        selected.projection, primary);
    if (!previous && !next) return ReadPose(primary, lens);
    CameraPoseKey adjacent{}, combined{};
    float adjacentDistance;
    if (previous) {
        InterpolateCameraPoseByDistance(controller.keys[segment - 1], controller.keys[segment],
            previousProjection, adjacent);
        adjacentDistance = previousDistance;
    } else {
        InterpolateCameraPoseByDistance(controller.keys[segment + 1], controller.keys[segment + 2],
            nextProjection, adjacent);
        adjacentDistance = nextDistance;
    }
    const auto fraction = double(selected.squaredDistance) / (double(adjacentDistance) + double(selected.squaredDistance));
    InterpolateCameraPoseByFraction(primary, adjacent, float(fraction), combined);
    return ReadPose(combined, lens);
}

struct ScoredKey {
    float weight;
    std::uint32_t index;
};
static_assert(sizeof(ScoredKey) == 8);

class ScoreStorage {
public:
    explicit ScoreStorage(ContainerAllocator& allocator) : allocator_(allocator) {}
    ~ScoreStorage() {
        if (storage.data) allocator_.release(allocator_.context, storage.data);
    }
    ScoreStorage(const ScoreStorage&) = delete;
    ScoreStorage& operator=(const ScoreStorage&) = delete;

    void Resize(std::uint32_t count) {
        if (count > std::uint32_t(storage.capacity)) {
            if (count > UINT32_MAX / sizeof(ScoredKey)) throw std::bad_alloc();
            auto* block = static_cast<unsigned char*>(allocator_.reallocate(
                allocator_.context, storage.data, count * sizeof(ScoredKey)));
            if (!block) throw std::bad_alloc();
            storage.data = block;
            const auto actual = allocator_.getSize(allocator_.context, block);
            storage.capacity = static_cast<std::int32_t>(actual / sizeof(ScoredKey));
        }
        storage.count = static_cast<std::int32_t>(count);
    }
    ScoredKey* Records() { return reinterpret_cast<ScoredKey*>(storage.data); }
    RawStorage storage;

private:
    ContainerAllocator& allocator_;
};

void BlendWeightedQuaternion(std::array<double, 4>& orientation,
    const std::array<float, 4>& next, double fraction) {
    auto dot = orientation[0] * double(next[0]);
    for (std::size_t index = 1; index != 4; ++index) {
        dot = dot + (orientation[index] * double(next[index]));
    }
    const bool reverse = !(dot >= 0.0);
    if (reverse) dot = -dot;
    const double blend = CameraQuaternionBlend(dot, fraction);

    std::array<double, 4> result;
    for (std::size_t index = 0; index != 4; ++index) {
        auto from = orientation[index];
        auto to = double(next[index]);
        if (reverse) {
            to = -to;
            // 006EA69D copies ESI into ECX before the component loads;
            // these bases therefore still belong to the first key.
        }
        result[index] = from + ((to - from) * blend);
        orientation[index] = result[index];
    }
    auto squaredLength = ((Square(result[0]) + Square(result[1])) + Square(result[2])) + Square(result[3]);
    const auto scale = CameraQuaternionScale(squaredLength);
    for (std::size_t index = 0; index != 4; ++index) {
        orientation[index] = orientation[index] * scale;
    }
}

SelectedPose SelectWeightedPose(const CameraPoseController& controller,
    const std::array<float, 3>& target, float& lens,
    CameraPoseControllerEnvironment& environment) {
    ScoreStorage owner(environment.scoreAllocator);
    owner.Resize(controller.count);
    auto* scores = owner.Records();
    float total = 0.0f;
    for (std::uint32_t index = 0; index != controller.count; ++index) {
        const auto& key = controller.keys[index];
        const auto distance = LengthSquared(key.distancePosition, target);
        auto weight = !(distance >= 0.0001)
            ? 10000.0 : (1.0 / distance);
        float multiplier;
        std::memcpy(&multiplier, &key.unspecified28, sizeof(multiplier));
        scores[index] = {float(weight * double(multiplier)), index};
        total = float(double(total) + double(scores[index].weight));
    }
    for (std::int32_t index = owner.storage.count - 1; index >= 0; --index) {
        if (owner.storage.count <= 1) break;
        if (double(total) * 0.001 > scores[index].weight) {
            total = float(double(total) - double(scores[index].weight));
            const auto remaining = owner.storage.count - index - 1;
            if (remaining > 0) {
                std::memmove(scores + index, scores + index + 1,
                    std::size_t(remaining) * sizeof(ScoredKey));
            }
            --owner.storage.count;
        }
    }
    if (owner.storage.count == 1) {
        return ReadPose(controller.keys[scores[0].index], lens);
    }

    const auto& first = controller.keys[scores[0].index];
    auto fraction = double(scores[0].weight) / double(total);
    float positionX = float(double(first.position[0]) * fraction);
    auto positionY = double(first.position[1]) * fraction;
    auto positionZ = double(first.position[2]) * fraction;
    auto lensSum = fraction * double(first.lens2C);
    lens = float(lensSum);
    float lookAt = float(fraction * double(first.lens30));
    for (std::int32_t index = 1; index != owner.storage.count; ++index) {
        const auto& key = controller.keys[scores[index].index];
        fraction = double(scores[index].weight) / double(total);
        positionX = float((double(key.position[0]) * fraction) + double(positionX));
        positionY = positionY + (double(key.position[1]) * fraction);
        positionZ = positionZ + (double(key.position[2]) * fraction);
        lensSum = lensSum + (fraction * double(key.lens2C));
        lens = float(lensSum);
        lookAt = float(double(lookAt) + (fraction * double(key.lens30)));
    }
    SelectedPose pose = ReadPose(first, lens);
    // ReadPose copies the first lens; restore the accumulated output before
    // quaternion selection, exactly where the native summation leaves it.
    lens = float(lensSum);
    pose.position = {positionX, float(positionY), float(positionZ)};
    pose.lookAt = lookAt;
    float accumulated = scores[0].weight;
    for (std::int32_t index = 1; index != owner.storage.count; ++index) {
        const auto sum = double(accumulated) + double(scores[index].weight);
        accumulated = float(sum);
        fraction = double(scores[index].weight) / sum;
        BlendWeightedQuaternion(pose.orientation,
            controller.keys[scores[index].index].orientation, fraction);
    }
    return pose;
}

using FloatVector = std::array<float, 3>;

double CandidateLookAtError(float x, float y, float z, float w,
    const FloatVector& side, const FloatVector& up, const FloatVector& direction,
    bool negativeW) {
    const auto twice = [](double value) { return value * 2.0; };
    const auto oppositeTwice = [](double value) {
        return value * -2.0;
    };
    const auto xy = twice((double(x) * double(y)));
    const auto xyUp = double(float(xy - double(up[0])));
    const auto xySide = double(float(xy - double(side[1])));
    const auto xz = twice((double(x) * double(z)));
    const auto yz = twice((double(y) * double(z)));
    const auto xzDirection = xz - double(direction[0]);
    const auto yzDirection = yz - double(direction[1]);
    const auto xzSide = xz - double(side[2]);
    const auto yzUp = yz - double(up[2]);
    const auto wx = double(w) * double(x);
    const auto wy = double(w) * double(y);
    const auto wz = double(w) * double(z);
    const auto positiveWX = double(float(twice(wx)));
    const auto negativeWX = double(float(oppositeTwice(wx)));
    const auto positiveWY = double(float(twice(wy)));
    const auto negativeWY = double(float(oppositeTwice(wy)));
    const auto first = Square(oppositeTwice(wz) + xyUp);
    const auto second = Square((negativeW ? double(float(xzDirection)) : xzDirection) + positiveWY);
    auto third = Square(twice(wz) + xySide);
    const auto fourth = Square((negativeW ? double(float(yzDirection)) : yzDirection) + negativeWX);
    const auto fifth = Square(negativeWY + xzSide);
    const auto sixth = Square(positiveWX + yzUp);
    if (!negativeW) third = double(float(third));
    auto error = first + second;
    error = error + third;
    // 006E9817 has the fourth residual on the left; the negative-W path
    // instead adds each residual to the running sum in order.
    error = negativeW ? (error + fourth) : (fourth + error);
    error = error + fifth;
    return error + sixth;
}

void ApplyLookAt(SelectedPose& pose, const std::array<float, 3>& target) {
    auto amount = double(pose.lookAt);
    if (amount > 1.0) amount = 1.0;
    const float storedAmount = float(amount);
    if (!(double(storedAmount) > 0.001)) return;

    std::array<double, 3> directionWide;
    for (std::size_t index = 0; index != 3; ++index) {
        directionWide[index] = Difference(target[index], pose.position[index]);
    }
    const auto directionLength = std::sqrt(((Square(directionWide[0]) + Square(directionWide[1])) + Square(directionWide[2])));
    FloatVector direction{};
    if (!EqualOrUnordered(directionLength, 0.0)) {
        for (std::size_t index = 0; index != 3; ++index) {
            direction[index] = float(directionWide[index] / directionLength);
        }
    }
    const auto yZero = double(direction[1]) * 0.0;
    std::array<double, 3> sideWide{
        (double(direction[2]) - yZero),
        ((0.0 * double(direction[0])) + (0.0 * double(direction[2]))),
        (yZero - double(direction[0]))
    };
    const auto sideLength = std::sqrt(((Square(sideWide[0]) + Square(sideWide[1])) + Square(sideWide[2])));
    if (EqualOrUnordered(sideLength, 0.0)) {
        sideWide = {1.0, 0.0, 0.0};
    } else {
        for (auto& component : sideWide) component = component / sideLength;
    }
    FloatVector side;
    for (std::size_t index = 0; index != 3; ++index) side[index] = float(sideWide[index]);
    FloatVector up{
        float((double(direction[1]) * sideWide[2]) + (-sideWide[1] * double(direction[2]))),
        float((-sideWide[2] * double(direction[0])) + (double(direction[2]) * sideWide[0])),
        float((double(direction[0]) * sideWide[1]) + (double(direction[1]) * -sideWide[0]))
    };
    auto determinant = double(direction[2]) * (double(side[0]) * double(up[1]));
    determinant = determinant + ((double(side[1]) * double(up[2])) * double(direction[0]));
    determinant = determinant + ((double(direction[1]) * double(up[0])) * double(side[2]));
    determinant = determinant - ((double(side[2]) * double(up[1])) * double(direction[0]));
    determinant = determinant - ((double(side[1]) * double(up[0])) * double(direction[2]));
    determinant = determinant - ((double(up[2]) * double(direction[1])) * double(side[0]));
    if (!(determinant >= 0.0)) {
        for (auto& component : direction) component = float(-double(component));
    }

    const auto magnitude = [](double value) {
        if (!(value >= 0.0)) return 0.0;
        return std::sqrt(value) * 0.5;
    };
    const auto plusSide = double(side[0]) + 1.0f;
    const auto minusSide = 1.0 - double(side[0]);
    std::array<double, 3> magnitudes{
        magnitude(((plusSide - double(up[1])) - double(direction[2]))),
        magnitude(((double(up[1]) + minusSide) - double(direction[2]))),
        magnitude(((minusSide - double(up[1])) + double(direction[2])))
    };
    std::array<std::array<float, 2>, 3> signs;
    for (std::size_t index = 0; index != 3; ++index) {
        signs[index] = {float(magnitudes[index]), float(-magnitudes[index])};
    }
    const auto wSum = (double(float(plusSide)) + double(up[1])) + double(direction[2]);
    const float positiveW = !(wSum >= 0.0) ? 0.0f
        : float(magnitude(double(float(wSum))));
    const float negativeW = float(-double(positiveW));
    std::array<float, 4> best{};
    float bestError = 3.4028234663852886e38f;
    for (float x : signs[0]) {
        for (float y : signs[1]) {
            for (float z : signs[2]) {
                for (std::size_t sign = 0; sign != 2; ++sign) {
                    const float w = sign == 0 ? positiveW : negativeW;
                    const auto error = CandidateLookAtError(x, y, z, w,
                        side, up, direction, sign != 0);
                    if (!(error >= double(bestError))) {
                        bestError = float(error);
                        best = {x, y, z, w};
                    }
                }
            }
        }
    }
    // The look-at blend rounds the dot and the corrected fraction to float.
    auto dot = pose.orientation[0] * double(best[0]);
    for (std::size_t index = 1; index != 4; ++index) {
        dot = dot + (pose.orientation[index] * double(best[index]));
    }
    dot = double(float(dot));
    if (!(dot >= 0.0)) {
        dot = double(float(-dot));
        for (auto& component : best) component = float(-double(component));
    }
    const double blend = float(CameraQuaternionBlend(dot, storedAmount));
    std::array<double, 4> quaternion;
    for (std::size_t index = 0; index != 4; ++index) {
        const auto from = pose.orientation[index];
        quaternion[index] = from + ((double(best[index]) - from) * blend);
        pose.orientation[index] = quaternion[index];
    }
    const auto squaredLength = ((Square(quaternion[0]) + Square(quaternion[1])) + Square(quaternion[2])) + Square(quaternion[3]);
    const auto scale = CameraQuaternionScale(squaredLength);
    for (std::size_t index = 0; index != 4; ++index) {
        pose.orientation[index] = pose.orientation[index] * scale;
    }
}

struct DiagnosticSink {
    RawStorage& storage;
    ContainerAllocator& allocator;
    std::int32_t position = 0;

    void RollBack() {
        if (position == 0) return;
        const auto remaining = storage.count - position;
        if (remaining > 0) std::memmove(storage.data, storage.data + position, remaining);
        storage.count -= position;
    }

    static std::int32_t Write(void* context, const char* bytes, std::int32_t count) {
        auto& sink = *static_cast<DiagnosticSink*>(context);
        if (lrc::foundation::InsertRecords(sink.storage, sink.allocator,
            sink.position, count, 1, bytes, 1024) < 0) {
            sink.RollBack();
            return -1;
        }
        sink.position += count;
        return count;
    }

    static std::int32_t Repeat(void* context, unsigned char byte, std::int32_t count) {
        auto& sink = *static_cast<DiagnosticSink*>(context);
        if (lrc::foundation::InsertRecords(sink.storage, sink.allocator,
            sink.position, count, 1, nullptr, 1024) < 0) {
            sink.RollBack();
            return -1;
        }
        if (count > 0) std::memset(sink.storage.data + sink.position, byte, count);
        sink.position += count;
        return count;
    }
};

} // namespace

void FormatCameraControllerDiagnostic(CameraPoseControllerEnvironment& environment,
    std::int32_t segment, double fraction, double distance) {
    auto& storage = environment.diagnostic;
    lrc::foundation::AssignStringStorage(storage, environment.diagnosticAllocator, nullptr);
    if (storage.count == 0) return;
    unsigned char arguments[20];
    std::memcpy(arguments, &segment, 4);
    std::memcpy(arguments + 4, &fraction, 8);
    std::memcpy(arguments + 12, &distance, 8);
    DiagnosticSink sink{storage, environment.diagnosticAllocator};
    lrc::foundation::FormatTo({&sink, DiagnosticSink::Write, DiagnosticSink::Repeat},
        "seg = %d, k = %.4f, d = %.3f", {arguments}, environment.formatWorkspace);
}

void EvaluateCameraPoseController(const CameraPoseController& controller,
    const std::array<float, 3>& target, CameraPoseControllerOutput output,
    CameraPoseControllerEnvironment& environment) {
    lrc::foundation::AssignStringStorage(environment.diagnostic,
        environment.diagnosticAllocator, nullptr);
    if (environment.diagnostic.data && environment.diagnostic.count > 0) {
        *environment.diagnostic.data = environment.diagnosticContextByte;
    }
    if (!controller.keys || controller.count == 0) {
        throw std::invalid_argument("native camera evaluation requires key storage");
    }
    SelectedPose pose;
    if ((controller.flags & 1) == 0) {
        pose = ReadPose(controller.keys[0], output.lens);
    } else if (controller.nearestSegment) {
        pose = SelectSegmentPose(controller, target, output.lens, environment);
    } else {
        pose = SelectWeightedPose(controller, target, output.lens, environment);
    }
    ApplyLookAt(pose, target);
    output.position = pose.position;
    for (std::size_t index = 0; index != pose.orientation.size(); ++index) {
        output.orientation[index] = float(pose.orientation[index]);
    }
}

} // namespace lrc::core
