#include "CameraPoseController.h"

#include <cstring>
#include <stdexcept>

namespace lrc::core {
namespace {

namespace fp = lrc::gui::text_arithmetic;
using fp::Extended;
using lrc::foundation::ContainerAllocator;
using lrc::foundation::RawStorage;

Extended Root(Extended value) {
    Extended result;
    __asm fld tbyte ptr value
    __asm fsqrt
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

Extended Wide(double value) {
    Extended result;
    __asm fld value
    __asm fstp tbyte ptr result
    return result;
}

double StoreWide(Extended value) {
    double result;
    __asm fld tbyte ptr value
    __asm fstp result
    return result;
}

Extended Square(Extended value) {
    return fp::Multiply(value, value);
}

Extended Difference(float left, float right) {
    return fp::Subtract(fp::Load(left), fp::Load(right));
}

bool EqualOrUnordered(Extended left, Extended right) {
    return (fp::Compare(left, right) & 0x4000) != 0;
}

Extended LengthSquared(const std::array<float, 3>& left,
    const std::array<float, 3>& right) {
    return fp::Add(fp::Add(Square(Difference(left[0], right[0])),
        Square(Difference(left[1], right[1]))), Square(Difference(left[2], right[2])));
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
        result.orientation[index] = StoreWide(fp::Load(key.orientation[index]));
    }
    result.lookAt = fp::Store(fp::Load(key.lens30));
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
    const std::array<float, 3> point = {fp::Store(fp::Load(target[0])),
        fp::Store(fp::Load(target[1])), fp::Store(fp::Load(target[2]))};
    const auto zero = fp::Load(0.0f);
    for (std::uint32_t index = 0; index + 1 < controller.count; ++index) {
        const auto& start = controller.keys[index].distancePosition;
        const auto& end = controller.keys[index + 1].distancePosition;
        const auto relativeX = Difference(point[0], start[0]);
        const float relativeY = fp::Store(Difference(point[1], start[1]));
        const float relativeZ = fp::Store(Difference(point[2], start[2]));
        const auto directionX = Difference(end[0], start[0]);
        const auto directionY = Difference(end[1], start[1]);
        const auto directionZ = Difference(end[2], start[2]);
        const float storedX = fp::Store(directionX);
        const float storedY = fp::Store(directionY);
        const auto length = Root(fp::Add(fp::Add(Square(directionX), Square(directionY)),
            Square(directionZ)));
        auto unitX = zero;
        auto unitY = zero;
        auto unitZ = zero;
        if (!EqualOrUnordered(length, zero)) {
            unitX = fp::Divide(fp::Load(storedX), length);
            unitY = fp::Load(fp::Store(fp::Divide(fp::Load(storedY), length)));
            unitZ = fp::Divide(directionZ, length);
        }
        const auto projection = fp::Add(fp::Add(fp::Multiply(unitX, relativeX),
            fp::Multiply(unitY, fp::Load(relativeY))), fp::Multiply(unitZ, fp::Load(relativeZ)));
        Extended distance;
        bool inside = false;
        if (fp::LessOrUnordered(projection, zero)) {
            distance = fp::Add(fp::Add(Square(relativeX), Square(fp::Load(relativeY))),
                Square(fp::Load(relativeZ)));
        } else {
            const auto segmentSquared = fp::Add(fp::Add(Square(fp::Load(storedX)),
                Square(fp::Load(storedY))), Square(directionZ));
            if (fp::LessOrUnordered(segmentSquared, Square(projection))) {
                distance = LengthSquared(point, end);
            } else {
                inside = true;
                distance = fp::Subtract(fp::Add(fp::Add(Square(relativeX),
                    Square(fp::Load(relativeY))), Square(fp::Load(relativeZ))), Square(projection));
            }
        }
        bool replace = fp::LessOrUnordered(fp::Load(selected.squaredDistance), zero);
        if (!replace) {
            if (!fp::LessOrUnordered(distance, fp::Load(selected.squaredDistance))
                || (!inside && selected.inside)) {
                const auto limit = fp::Add(Root(distance), Root(LengthSquared(start, end)));
                replace = fp::Greater(Root(fp::Load(selected.squaredDistance)), limit);
            } else {
                replace = true;
            }
        }
        if (replace) {
            selected.index = static_cast<std::int32_t>(index);
            selected.inside = inside;
            selected.squaredDistance = fp::Store(distance);
            selected.projection = fp::Store(projection);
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
    const auto length = Root(LengthSquared(controller.keys[segment + 1].distancePosition,
        controller.keys[segment].distancePosition));
    FormatCameraControllerDiagnostic(environment, segment,
        StoreWide(fp::Divide(fp::Load(selected.projection), length)),
        StoreWide(Root(fp::Load(selected.squaredDistance))));

    bool previous = false;
    bool next = false;
    float previousDistance = 0.0f, nextDistance = 0.0f;
    float previousProjection = 0.0f, nextProjection = 0.0f;
    const auto threshold = fp::Multiply(fp::Multiply(Wide(2.5),
        fp::Load(selected.squaredDistance)), Wide(2.5));
    if (segment > 0) {
        const auto measured = MeasureCameraSegmentDistanceExtended(target,
            controller.keys[segment - 1].distancePosition,
            controller.keys[segment].distancePosition);
        previousDistance = fp::Store(measured.squaredDistance);
        previousProjection = measured.projection;
        previous = measured.inside != 0;
        if (fp::Greater(fp::Load(previousDistance), threshold)) previous = false;
    }
    if (std::uint32_t(segment + 2) < controller.count) {
        const auto measured = MeasureCameraSegmentDistanceExtended(target,
            controller.keys[segment + 1].distancePosition,
            controller.keys[segment + 2].distancePosition);
        nextDistance = fp::Store(measured.squaredDistance);
        nextProjection = measured.projection;
        next = measured.inside != 0;
        if (fp::Greater(fp::Load(nextDistance), threshold)) next = false;
    }
    if (previous && next) {
        if (fp::Greater(fp::Load(previousDistance), fp::Load(nextDistance))) previous = false;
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
    const auto fraction = fp::Divide(fp::Load(selected.squaredDistance),
        fp::Add(fp::Load(adjacentDistance), fp::Load(selected.squaredDistance)));
    InterpolateCameraPoseByFraction(primary, adjacent, fp::Store(fraction), combined);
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
            auto* block = static_cast<unsigned char*>(allocator_.reallocate(
                allocator_.context, storage.data, count * sizeof(ScoredKey)));
            const auto actual = allocator_.getSize(allocator_.context, block);
            if (!block) throw std::bad_alloc();
            storage.capacity = static_cast<std::int32_t>(actual / sizeof(ScoredKey));
            storage.data = block;
        }
        storage.count = static_cast<std::int32_t>(count);
    }
    ScoredKey* Records() { return reinterpret_cast<ScoredKey*>(storage.data); }
    RawStorage storage;

private:
    ContainerAllocator& allocator_;
};

SelectedPose SelectWeightedPose(const CameraPoseController& controller,
    const std::array<float, 3>& target, float& lens,
    CameraPoseControllerEnvironment& environment);

Extended QuaternionNormalization(Extended squaredLength) {
    const auto polynomial = [](Extended value) {
        return fp::AddMemory(fp::Multiply(
            fp::AddMemory(value, -0.9590659737586975f),
            fp::Load(-0.5325155854225159f)), 1.0214351415634155f);
    };
    auto scale = polynomial(squaredLength);
    if (!fp::Greater(squaredLength, Wide(0.91521198))) {
        scale = fp::Multiply(scale,
            polynomial(fp::Multiply(Square(scale), squaredLength)));
        if (!fp::Greater(squaredLength, Wide(0.6521197))) {
            scale = fp::Multiply(scale,
                polynomial(fp::Multiply(Square(scale), squaredLength)));
        }
    }
    return scale;
}

// The first pair and later pairs have different stores in the original CFG.
// In particular, the first positive-dot branch stores the blend in a double.
void BlendWeightedQuaternion(std::array<double, 4>& orientation,
    const std::array<float, 4>& next, Extended fraction, bool firstPair) {
    auto dot = fp::Multiply(Wide(orientation[0]), fp::Load(next[0]));
    for (std::size_t index = 1; index != 4; ++index) {
        dot = fp::Add(dot,
            fp::Multiply(Wide(orientation[index]), fp::Load(next[index])));
    }
    const bool reverse = fp::LessOrUnordered(dot, fp::Load(0.0f));
    if (reverse) dot = Negate(dot);
    const auto correction = fp::Multiply(Square(fp::AddMemory(
        fp::Multiply(dot, fp::Load(-0.8227968811988831f)), 1.0f)),
        fp::Load(0.5854921936988831f));
    const bool upperHalf = fp::Greater(fraction, fp::Load(0.5f));
    const auto parameter = upperHalf ? fp::Subtract(fp::Load(1.0f), fraction) : fraction;
    const auto cubic = fp::Multiply(fp::Multiply(parameter, correction),
        fp::Add(fp::AddMemory(parameter, -3.0f), parameter));
    auto blend = fp::Multiply(parameter, firstPair
        ? fp::Add(correction, fp::AddMemory(cubic, 1.0f))
        : fp::Add(fp::AddMemory(cubic, 1.0f), correction));
    if (upperHalf) blend = fp::Subtract(fp::Load(1.0f), blend);
    if (firstPair && !reverse) blend = Wide(StoreWide(blend));

    std::array<Extended, 4> result;
    for (std::size_t index = 0; index != 4; ++index) {
        auto from = Wide(orientation[index]);
        auto to = fp::Load(next[index]);
        if (reverse) {
            to = Negate(to);
            // 006EA69D copies ESI into ECX before the component loads;
            // these bases therefore still belong to the first key.
        }
        result[index] = fp::Add(from, fp::Multiply(fp::Subtract(to, from), blend));
        orientation[index] = StoreWide(result[index]);
    }
    auto squaredLength = fp::Add(fp::Add(fp::Add(
        Square(result[0]), Square(result[1])), Square(result[2])), Square(result[3]));
    const auto scale = QuaternionNormalization(squaredLength);
    for (std::size_t index = 0; index != 4; ++index) {
        orientation[index] = StoreWide(fp::Multiply(Wide(orientation[index]), scale));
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
        auto weight = fp::LessOrUnordered(distance, Wide(0.0001))
            ? fp::Load(10000.0f) : fp::Divide(fp::Load(1.0f), distance);
        float multiplier;
        std::memcpy(&multiplier, &key.unspecified28, sizeof(multiplier));
        scores[index] = {fp::Store(fp::Multiply(weight, fp::Load(multiplier))), index};
        total = fp::Store(fp::Add(fp::Load(total), fp::Load(scores[index].weight)));
    }
    for (std::int32_t index = owner.storage.count - 1; index >= 0; --index) {
        if (owner.storage.count <= 1) break;
        if (fp::Greater(fp::Multiply(fp::Load(total), Wide(0.001)),
            fp::Load(scores[index].weight))) {
            total = fp::Store(fp::Subtract(fp::Load(total), fp::Load(scores[index].weight)));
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
    auto fraction = fp::Divide(fp::Load(scores[0].weight), fp::Load(total));
    float positionX = fp::Store(fp::Multiply(fp::Load(first.position[0]), fraction));
    auto positionY = fp::Multiply(fp::Load(first.position[1]), fraction);
    auto positionZ = fp::Multiply(fp::Load(first.position[2]), fraction);
    auto lensSum = fp::Multiply(fraction, fp::Load(first.lens2C));
    lens = fp::Store(lensSum);
    float lookAt = fp::Store(fp::Multiply(fraction, fp::Load(first.lens30)));
    for (std::int32_t index = 1; index != owner.storage.count; ++index) {
        const auto& key = controller.keys[scores[index].index];
        fraction = fp::Divide(fp::Load(scores[index].weight), fp::Load(total));
        positionX = fp::Store(fp::Add(
            fp::Multiply(fp::Load(key.position[0]), fraction), fp::Load(positionX)));
        positionY = fp::Add(positionY, fp::Multiply(fp::Load(key.position[1]), fraction));
        positionZ = fp::Add(positionZ, fp::Multiply(fp::Load(key.position[2]), fraction));
        lensSum = fp::Add(lensSum, fp::Multiply(fraction, fp::Load(key.lens2C)));
        lens = fp::Store(lensSum);
        lookAt = fp::Store(fp::Add(fp::Load(lookAt),
            fp::Multiply(fraction, fp::Load(key.lens30))));
    }
    SelectedPose pose = ReadPose(first, lens);
    // ReadPose copies the first lens; restore the accumulated output before
    // quaternion selection, exactly where the native summation leaves it.
    lens = fp::Store(lensSum);
    pose.position = {positionX, fp::Store(positionY), fp::Store(positionZ)};
    pose.lookAt = lookAt;
    float accumulated = scores[0].weight;
    for (std::int32_t index = 1; index != owner.storage.count; ++index) {
        const auto sum = fp::Add(fp::Load(accumulated), fp::Load(scores[index].weight));
        accumulated = fp::Store(sum);
        fraction = fp::Divide(fp::Load(scores[index].weight), sum);
        BlendWeightedQuaternion(pose.orientation,
            controller.keys[scores[index].index].orientation, fraction, index == 1);
    }
    return pose;
}

using FloatVector = std::array<float, 3>;

Extended CandidateLookAtError(float x, float y, float z, float w,
    const FloatVector& side, const FloatVector& up, const FloatVector& direction,
    bool negativeW) {
    const auto twice = [](Extended value) { return fp::Multiply(value, fp::Load(2.0f)); };
    const auto oppositeTwice = [](Extended value) {
        return fp::Multiply(value, fp::Load(-2.0f));
    };
    const auto xy = twice(fp::Multiply(fp::Load(x), fp::Load(y)));
    const auto xyUp = fp::Load(fp::Store(fp::Subtract(xy, fp::Load(up[0]))));
    const auto xySide = fp::Load(fp::Store(fp::Subtract(xy, fp::Load(side[1]))));
    const auto xz = twice(fp::Multiply(fp::Load(x), fp::Load(z)));
    const auto yz = twice(fp::Multiply(fp::Load(y), fp::Load(z)));
    const auto xzDirection = fp::Subtract(xz, fp::Load(direction[0]));
    const auto yzDirection = fp::Subtract(yz, fp::Load(direction[1]));
    const auto xzSide = fp::Subtract(xz, fp::Load(side[2]));
    const auto yzUp = fp::Subtract(yz, fp::Load(up[2]));
    const auto wx = fp::Multiply(fp::Load(w), fp::Load(x));
    const auto wy = fp::Multiply(fp::Load(w), fp::Load(y));
    const auto wz = fp::Multiply(fp::Load(w), fp::Load(z));
    const auto positiveWX = fp::Load(fp::Store(twice(wx)));
    const auto negativeWX = fp::Load(fp::Store(oppositeTwice(wx)));
    const auto positiveWY = fp::Load(fp::Store(twice(wy)));
    const auto negativeWY = fp::Load(fp::Store(oppositeTwice(wy)));
    auto first = Square(fp::Add(oppositeTwice(wz), xyUp));
    auto second = Square(fp::Add(negativeW
        ? fp::Load(fp::Store(xzDirection)) : xzDirection, positiveWY));
    auto third = Square(fp::Add(twice(wz), xySide));
    auto fourth = Square(fp::Add(negativeW
        ? fp::Load(fp::Store(yzDirection)) : yzDirection, negativeWX));
    auto fifth = Square(fp::Add(negativeWY, xzSide));
    auto sixth = Square(fp::Add(positiveWX, yzUp));
    if (!negativeW) third = fp::Load(fp::Store(third));
    auto error = fp::Add(first, second);
    error = fp::Add(error, third);
    // 006E9817 has the fourth residual on the left; the negative-W path
    // instead adds each residual to the running sum in order.
    error = negativeW ? fp::Add(error, fourth) : fp::Add(fourth, error);
    error = fp::Add(error, fifth);
    return fp::Add(error, sixth);
}

void ApplyLookAt(SelectedPose& pose, const std::array<float, 3>& target) {
    auto amount = fp::Load(pose.lookAt);
    if (fp::Greater(amount, fp::Load(1.0f))) amount = fp::Load(1.0f);
    const float storedAmount = fp::Store(amount);
    if (!fp::Greater(fp::Load(storedAmount), Wide(0.001))) return;

    std::array<Extended, 3> directionWide;
    for (std::size_t index = 0; index != 3; ++index) {
        directionWide[index] = Difference(target[index], pose.position[index]);
    }
    const auto directionLength = Root(fp::Add(fp::Add(Square(directionWide[0]),
        Square(directionWide[1])), Square(directionWide[2])));
    FloatVector direction{};
    if (!EqualOrUnordered(directionLength, fp::Load(0.0f))) {
        for (std::size_t index = 0; index != 3; ++index) {
            direction[index] = fp::Store(fp::Divide(directionWide[index], directionLength));
        }
    }
    const auto yZero = fp::Multiply(fp::Load(direction[1]), fp::Load(0.0f));
    std::array<Extended, 3> sideWide{
        fp::Subtract(fp::Load(direction[2]), yZero),
        fp::Add(fp::Multiply(fp::Load(0.0f), fp::Load(direction[0])),
            fp::Multiply(fp::Load(0.0f), fp::Load(direction[2]))),
        fp::Subtract(yZero, fp::Load(direction[0]))
    };
    const auto sideLength = Root(fp::Add(fp::Add(Square(sideWide[0]),
        Square(sideWide[1])), Square(sideWide[2])));
    if (EqualOrUnordered(sideLength, fp::Load(0.0f))) {
        sideWide = {fp::Load(1.0f), fp::Load(0.0f), fp::Load(0.0f)};
    } else {
        for (auto& component : sideWide) component = fp::Divide(component, sideLength);
    }
    FloatVector side;
    for (std::size_t index = 0; index != 3; ++index) side[index] = fp::Store(sideWide[index]);
    FloatVector up{
        fp::Store(fp::Add(fp::Multiply(fp::Load(direction[1]), sideWide[2]),
            fp::Multiply(Negate(sideWide[1]), fp::Load(direction[2])))),
        fp::Store(fp::Add(fp::Multiply(Negate(sideWide[2]), fp::Load(direction[0])),
            fp::Multiply(fp::Load(direction[2]), sideWide[0]))),
        fp::Store(fp::Add(fp::Multiply(fp::Load(direction[0]), sideWide[1]),
            fp::Multiply(fp::Load(direction[1]), Negate(sideWide[0]))))
    };
    auto determinant = fp::Multiply(fp::Load(direction[2]),
        fp::Multiply(fp::Load(side[0]), fp::Load(up[1])));
    determinant = fp::Add(determinant, fp::Multiply(
        fp::Multiply(fp::Load(side[1]), fp::Load(up[2])), fp::Load(direction[0])));
    determinant = fp::Add(determinant, fp::Multiply(
        fp::Multiply(fp::Load(direction[1]), fp::Load(up[0])), fp::Load(side[2])));
    determinant = fp::Subtract(determinant, fp::Multiply(
        fp::Multiply(fp::Load(side[2]), fp::Load(up[1])), fp::Load(direction[0])));
    determinant = fp::Subtract(determinant, fp::Multiply(
        fp::Multiply(fp::Load(side[1]), fp::Load(up[0])), fp::Load(direction[2])));
    determinant = fp::Subtract(determinant, fp::Multiply(
        fp::Multiply(fp::Load(up[2]), fp::Load(direction[1])), fp::Load(side[0])));
    if (fp::LessOrUnordered(determinant, fp::Load(0.0f))) {
        for (auto& component : direction) component = fp::Store(Negate(fp::Load(component)));
    }

    const auto magnitude = [](Extended value) {
        if (fp::LessOrUnordered(value, fp::Load(0.0f))) return fp::Load(0.0f);
        return fp::Multiply(Root(value), fp::Load(0.5f));
    };
    const auto plusSide = fp::AddMemory(fp::Load(side[0]), 1.0f);
    const auto minusSide = fp::Subtract(fp::Load(1.0f), fp::Load(side[0]));
    std::array<Extended, 3> magnitudes{
        magnitude(fp::Subtract(fp::Subtract(plusSide, fp::Load(up[1])), fp::Load(direction[2]))),
        magnitude(fp::Subtract(fp::Add(fp::Load(up[1]), minusSide), fp::Load(direction[2]))),
        magnitude(fp::Add(fp::Subtract(minusSide, fp::Load(up[1])), fp::Load(direction[2])))
    };
    std::array<std::array<float, 2>, 3> signs;
    for (std::size_t index = 0; index != 3; ++index) {
        signs[index] = {fp::Store(magnitudes[index]), fp::Store(Negate(magnitudes[index]))};
    }
    const auto wSum = fp::Add(fp::Add(fp::Load(fp::Store(plusSide)),
        fp::Load(up[1])), fp::Load(direction[2]));
    const float positiveW = fp::LessOrUnordered(wSum, fp::Load(0.0f)) ? 0.0f
        : fp::Store(magnitude(fp::Load(fp::Store(wSum))));
    const float negativeW = fp::Store(Negate(fp::Load(positiveW)));
    std::array<float, 4> best{};
    float bestError = 3.4028234663852886e38f;
    for (float x : signs[0]) {
        for (float y : signs[1]) {
            for (float z : signs[2]) {
                for (std::size_t sign = 0; sign != 2; ++sign) {
                    const float w = sign == 0 ? positiveW : negativeW;
                    const auto error = CandidateLookAtError(x, y, z, w,
                        side, up, direction, sign != 0);
                    if (fp::LessOrUnordered(error, fp::Load(bestError))) {
                        bestError = fp::Store(error);
                        best = {x, y, z, w};
                    }
                }
            }
        }
    }
    // The look-at blend stores its dot and corrected fraction as float. It
    // shares the approximation coefficients, not the weighted branch stores.
    auto dot = fp::Multiply(Wide(pose.orientation[0]), fp::Load(best[0]));
    for (std::size_t index = 1; index != 4; ++index) {
        dot = fp::Add(dot, fp::Multiply(Wide(pose.orientation[index]), fp::Load(best[index])));
    }
    dot = fp::Load(fp::Store(dot));
    if (fp::LessOrUnordered(dot, fp::Load(0.0f))) {
        dot = fp::Load(fp::Store(Negate(dot)));
        for (auto& component : best) component = fp::Store(Negate(fp::Load(component)));
    }
    const auto correction = fp::Multiply(Square(fp::AddMemory(
        fp::Multiply(dot, fp::Load(-0.8227968811988831f)), 1.0f)),
        fp::Load(0.5854921936988831f));
    const bool upperHalf = fp::Greater(fp::Load(storedAmount), fp::Load(0.5f));
    const auto parameter = upperHalf
        ? fp::Subtract(fp::Load(1.0f), fp::Load(storedAmount)) : fp::Load(storedAmount);
    const auto cubic = fp::Multiply(fp::Multiply(parameter, correction),
        fp::Add(fp::AddMemory(parameter, -3.0f), parameter));
    auto blend = fp::Multiply(parameter,
        fp::Add(fp::AddMemory(cubic, 1.0f), correction));
    if (upperHalf) blend = fp::Subtract(fp::Load(1.0f), blend);
    blend = fp::Load(fp::Store(blend));
    std::array<Extended, 4> quaternion;
    for (std::size_t index = 0; index != 4; ++index) {
        const auto from = Wide(pose.orientation[index]);
        quaternion[index] = fp::Add(from,
            fp::Multiply(fp::Subtract(fp::Load(best[index]), from), blend));
        pose.orientation[index] = StoreWide(quaternion[index]);
    }
    const auto squaredLength = fp::Add(fp::Add(fp::Add(Square(quaternion[0]),
        Square(quaternion[1])), Square(quaternion[2])), Square(quaternion[3]));
    const auto scale = QuaternionNormalization(squaredLength);
    for (std::size_t index = 0; index != 4; ++index) {
        pose.orientation[index] = StoreWide(fp::Multiply(Wide(pose.orientation[index]), scale));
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
    output.position[0] = fp::Store(fp::Load(pose.position[0]));
    for (std::size_t index = 0; index != pose.orientation.size(); ++index) {
        output.orientation[index] = fp::Store(Wide(pose.orientation[index]));
    }
}

} // namespace lrc::core
