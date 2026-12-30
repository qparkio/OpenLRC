#pragma once
#include "GamePortalVisibility.h"
#include "GameShaderStorage.h"
#include "game/GamePhysicalVector.h"
#include <new>
#include <stdexcept>

namespace lrc::game::portal {
using Registry = NativeGamePortalVisibilityStorage;
using Portal = NativeGamePortal;
using Complex = NativeGamePortalComplex;
using Sector = NativeGamePortalSector;
using Geometry = NativeGamePortalSectorGeometry;
using Edge = NativeGamePortalEdge;
using Face = NativeGamePortalFace;
using Triangle = NativeGamePortalTriangle;
using Tag = NativeGamePortalVisibilityTag;
using Query = NativeGamePortalQuery;
using Point = NativeScoreVector;
using Point2 = NativeGamePortalPoint2;
using Box = NativeScoreBoundingBox;
using vehicle_math::Vector;
template<class T> using Table = ScoreNativeTable<T>;

inline auto& services() { return GamePortalVisibilityServices::Required(); }
inline Registry& registry() { return services().state.registry; }

template<class T> T* allocate(NativeScoreAllocator* heap) {
    auto* storage = heap->methods->allocate(heap, sizeof(T));
    if (!storage) throw std::bad_alloc();
    return new (storage) T{};
}

template<class T> int append(Table<T>& table, T value) {
    if (table.count < 0 || table.count > INT32_MAX / sizeof(T) - 8) throw std::bad_alloc();
    const int index = table.append(value);
    if (index < 0) throw std::bad_alloc();
    return index;
}

template<class T> void addUnique(Table<T>& table, T value) {
    for (int i = 0; i < table.count; ++i)
        if (table.entries[i] == value) return;
    append(table, value);
}

template<class T> void remove(Table<T>& table, T value, bool fromEnd = false) {
    for (int i = 0; i < table.count; ++i) {
        const int index = fromEnd ? table.count - i - 1 : i;
        if (table.entries[index] == value) {
            table.erase(index);
            return;
        }
    }
}

inline double evaluate(const float* coefficients, Vector p) {
    return double(coefficients[0]) * p.x + double(coefficients[1]) * p.y + coefficients[2];
}

template<class T> struct Scratch : Table<T> {
    Scratch() { this->initialize(lrc_score_host::scoreAllocator); }
    Scratch(const Scratch&) = delete;
    Scratch& operator=(const Scratch&) = delete;
    ~Scratch() { this->release(); }
};

enum class Hit { none, intersects, inside };

struct Sphere {
    Point center;
    float radius;
    const Box& bounds;

    bool touches(const Portal& aperture) const;
    Hit classify(const Sector& sector) const;
};

inline const Complex& owner(const Query* query) {
    return *reinterpret_cast<const Complex*>(reinterpret_cast<const std::uint8_t*>(query) - offsetof(Complex, query));
}

using Polygon = Table<Point2>;
bool project(Portal& aperture);
void traverse(Sector* start, const Polygon& window);
bool insideGeometry(const Geometry& geometry, Vector p);
bool contains(const Sector& sector, Point p);
void destroy(Sector* sector);
void destroy(Portal* aperture);
void initialize(Complex& complex);
const NativeGamePortalQueryMethods& debugMethods();
const NativeGamePortalRegistrationMethods* registrationMethods();
} // namespace lrc::game::portal
