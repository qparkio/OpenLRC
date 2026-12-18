#pragma once
#include "GameApplicationSceneLoading.h"
#include "game/ScoreRoadGeometry.h"
#include <cstring>
#include <new>

namespace lrc::game::road_splines {
// Class 4 sector geometry stores cubic Bezier knots in local coordinates.
struct Knot {
    NativeScoreVector incoming, position, outgoing;
    NativeScoreVector linear, quadratic, cubic;
};
struct Curve {
    ScoreNativeTable<Knot> knots;
    std::uint8_t closed;
    std::uint8_t padding[3];
};
using Curves = ScoreNativeTable<Curve*>;
using Splines = ScoreNativeTable<NativeScoreSpline*>;
struct Owner {
    const void* methods;
    Splines splines;
};
static_assert(sizeof(Knot) == 0x48 && sizeof(Curve) == 0x14);
static_assert(sizeof(Owner) == 0x14 && offsetof(NativeScoreRoad, splines) == 0x38);

inline void transform(Curves& curves, const NativeScoreTransform& matrix) {
    const auto* m = matrix.columns;
    auto apply = [m](NativeScoreVector& point) {
        auto component = [&](int row) {
            return float(double(m[row]) * point.x + m[row + 9]
                + double(m[row + 3]) * point.y + double(m[row + 6]) * point.z);
        };
        point = {component(0), component(1), component(2)};
    };
    for (int i = 0; i < curves.count; ++i) {
        auto* curve = curves.entries[i];
        if (!curve) continue;
        for (int j = 0; j < curve->knots.count; ++j) {
            auto& knot = curve->knots.entries[j];
            apply(knot.incoming);
            apply(knot.position);
            apply(knot.outgoing);
        }
    }
}

inline void coefficients(Knot& a, const Knot& b) {
    auto axis = [&](float NativeScoreVector::* member) {
        const double start = a.position.*member, end = b.position.*member;
        const double out = a.outgoing.*member, in = b.incoming.*member;
        a.linear.*member = float(3 * (out - start));
        a.quadratic.*member = float(3 * (start + in - 2 * out));
        a.cubic.*member = float(3 * (out - in) + end - start);
    };
    axis(&NativeScoreVector::x);
    axis(&NativeScoreVector::y);
    axis(&NativeScoreVector::z);
}

// The engine indexes its square-root table by exponent parity and 15 fraction bits.
inline float tableRoot(float input, const std::uint32_t* mantissas) {
    std::uint32_t bits;
    std::memcpy(&bits, &input, sizeof(bits));
    if (!bits) return 0.0f;
    const auto exponent = (((bits + 0xc0800000u) >> 1) + 0x3f800000u) & 0x7f800000u;
    bits = exponent | mantissas[(bits >> 8) & 0xffff];
    std::memcpy(&input, &bits, sizeof(bits));
    return input;
}

inline float arcLength(const Knot& knot, const std::uint32_t* mantissas) {
    const auto dot = [](const NativeScoreVector& a, const NativeScoreVector& b) {
        return double(a.x) * b.x + double(a.y) * b.y + double(a.z) * b.z;
    };
    const auto& a = knot.linear;
    const auto& b = knot.quadratic;
    const auto& c = knot.cubic;
    // Integrate |a + 2bt + 3ct^2| with the original three Gauss-Legendre samples.
    const float fourth = float(9 * dot(c, c));
    const float third = float(12 * dot(c, b));
    const double second = 4 * dot(b, b) + 6 * dot(c, a);
    const double first = 4 * dot(b, a);
    const double constant = dot(a, a);
    auto speed = [&](double t) {
        return double(tableRoot(float((((fourth * t + third) * t + second) * t + first) * t + constant),
            mantissas));
    };
    return float((5 * speed(0.88729835f) + 8 * speed(0.5f) + 5 * speed(0.11270166f)) * 0.055555556f);
}

inline void build(NativeScoreSpline& spline, Curve& curve, const std::uint32_t* mantissas) {
    spline.closed = curve.closed != 0;
    const int count = curve.knots.count - (spline.closed ? 0 : 1);
    if (count > spline.segmentCapacity) {
        auto* heap = spline.segmentAllocator;
        auto* data = heap->methods->reallocate(heap, spline.segments, count * sizeof(NativeScoreSplineSegment));
        if (!data) throw std::bad_alloc();
        spline.segments = static_cast<NativeScoreSplineSegment*>(data);
        spline.segmentCapacity = heap->methods->blockSize(heap, data) / sizeof(NativeScoreSplineSegment);
    }
    spline.segmentCount = count;
    spline.length = 0;
    for (int i = 0; i < count; ++i) {
        auto& knot = curve.knots.entries[i];
        coefficients(knot, curve.knots.entries[i + 1 == curve.knots.count ? 0 : i + 1]);
        auto& segment = spline.segments[i];
        segment.coefficients[0] = knot.position;
        segment.coefficients[1] = knot.linear;
        segment.coefficients[2] = knot.quadratic;
        segment.coefficients[3] = knot.cubic;
        segment.length = arcLength(knot, mantissas);
        spline.length += segment.length;
        segment.endDistance = spline.length;
    }
}

inline void __fastcall destroySpline(NativeScoreSpline* spline, void*, unsigned flags) {
    if (spline->segments) {
        auto* heap = spline->segmentAllocator;
        heap->methods->release(heap, spline->segments);
    }
    if (flags & 1) lrc_score_host::releaseAnyMemory(spline);
}
inline void clear(Splines& list) {
    for (int i = 0; i < list.count; ++i) {
        if (auto* spline = list.entries[i]) {
            destroySpline(spline, nullptr, 1);
            list.entries[i] = nullptr;
        }
    }
    list.release();
}
inline void clearTrack(NativeScoreRoadRegistry& registry) {
    for (int i = 0; i < registry.roads.count; ++i) {
        auto* road = registry.roads.entries[i];
        if (!road) continue;
        clear(road->splines);
        road->textureMarkers.release();
        road->widths.release();
        lrc_score_host::releaseAnyMemory(road);
    }
    registry.roads.release();
    registry.resetAreas.release();
    registry.startParameter = 0;
}

inline void importCurves(Splines& list, const Curves* curves, const std::uint32_t* mantissas) {
    clear(list);
    if (!curves || curves->count <= 0) return;
    auto* heap = list.allocator;
    auto* data = heap->methods->reallocate(heap, nullptr, curves->count * sizeof(NativeScoreSpline*));
    if (!data) throw std::bad_alloc();
    list.entries = static_cast<NativeScoreSpline**>(data);
    list.capacity = heap->methods->blockSize(heap, data) / sizeof(NativeScoreSpline*);
    for (int i = 0; i < curves->count; ++i) {
        auto* curve = curves->entries[i];
        if (!curve || curve->knots.count < 2) continue;
        auto* spline = static_cast<NativeScoreSpline*>(heap->methods->allocate(heap, sizeof(NativeScoreSpline)));
        if (!spline) throw std::bad_alloc();
        spline->segmentAllocator = heap;
        spline->segments = nullptr;
        spline->segmentCount = spline->segmentCapacity = 0;
        list.entries[list.count++] = spline;
        build(*spline, *curve, mantissas);
    }
}

inline bool findAndImport(NativeGameSectorNode* node, const char* name, Splines& list,
        const std::uint32_t* mantissas) {
    if (!node) return false;
    auto* object = node->object;
    if (node->name && object && object->methods->isClass(object, 4)
            && !_stricmp(node->name, name) && object->geometry) {
        auto& curves = *reinterpret_cast<Curves*>(object->geometry);
        transform(curves, node->world);
        importCurves(list, &curves, mantissas);
        return true;
    }
    for (int i = 0; i < node->children.count; ++i)
        if (findAndImport(node->children.entries[i], name, list, mantissas)) return true;
    return false;
}
} // namespace lrc::game::road_splines
