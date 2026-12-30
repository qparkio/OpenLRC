#include "GamePortalRuntime.h"
#include "game/ScoreAffineTransform.h"
#include <algorithm>
#include <cstring>

namespace lrc::game::portal {
namespace {
template<class T> void copy(Table<T>& out, const Table<T>& source) {
    ResizeGameShaderTable(out, source.count);
    if (source.count) std::memcpy(out.entries, source.entries, source.count * sizeof(T));
}

void transform(Portal& aperture) {
    const auto& camera = registry();
    auto& points = aperture.viewPoints;
    copy(points, aperture.points);
    const Vector normal = aperture.normal;
    if (normal.dot(camera.position) < normal.dot(points.entries[0]))
        std::reverse(points.entries, points.entries + points.count);
    for (int i = 0; i < points.count; ++i)
        points.entries[i] = TransformLocalPoint(camera.transform, points.entries[i]);

    auto& bounds = aperture.bounds;
    bounds.minimum = bounds.maximum = points.entries[0];
    for (int i = 1; i < points.count; ++i) {
        const auto& p = points.entries[i];
        auto& lo = bounds.minimum;
        auto& hi = bounds.maximum;
        lo.x = std::min(lo.x, p.x);
        lo.y = std::min(lo.y, p.y);
        lo.z = std::min(lo.z, p.z);
        hi.x = std::max(hi.x, p.x);
        hi.y = std::max(hi.y, p.y);
        hi.z = std::max(hi.z, p.z);
    }
}

void clipNear(Portal& aperture, float nearPlane) {
    const auto& points = aperture.viewPoints;
    auto& output = aperture.clippedPoints;
    output.count = 0;
    bool clipped = false;
    auto a = points.entries[0];
    bool inside = a.z > nearPlane;
    for (int i = 1; i <= points.count; ++i) {
        const auto b = points.entries[i == points.count ? 0 : i];
        if (inside) append(output, a);
        const bool nextInside = b.z >= nearPlane;
        if (inside != nextInside) {
            const double dz = double(nearPlane) - a.z;
            const double length = double(b.z) - a.z;
            Point intersection{float(a.x + (double(b.x)-a.x) * dz / length),
                               float(a.y + (double(b.y)-a.y) * dz / length), nearPlane};
            append(output, intersection);
            clipped = true;
        }
        a = b;
        inside = nextInside;
    }
    if (!clipped) copy(output, points);
}

void convexBoundary(Polygon& points) {
    // Start at the leftmost vertex. Preserve the native forward scan and
    // skip interior points without closing the loop with a duplicate.
    auto* first = points.entries;
    auto* end = first + points.count;
    auto* left = std::min_element(first, end, [](Point2 a, Point2 b) { return a.x < b.x; });
    std::rotate(first, left, end);
    Scratch<Point2> boundary;
    int current = 0;
    for (int scanned = 0; scanned < points.count; ++scanned) {
        const auto p = first[current];
        append(boundary, p);
        int next = current + 1 == points.count ? 0 : current + 1;
        for (int i = current + 2; i < points.count; ++i) {
            const double cross = (double(first[i].x) - p.x) * (double(first[next].y) - p.y) -
                                 (double(first[i].y) - p.y) * (double(first[next].x) - p.x);
            if (cross > 0) continue;
            next = i;
            ++scanned;
        }
        current = next;
    }
    copy(points, static_cast<const Polygon&>(boundary));
}

void clipEdge(Polygon& out, const Polygon& in, Point2 a, Point2 b) {
    out.count = 0;
    if (!in.count) return;
    const auto dx = double(b.x) - a.x;
    const auto dy = double(b.y) - a.y;
    const auto inside = [&](Point2 p, double x, double y) {
        return (double(p.x) - a.x) * y - (double(p.y) - a.y) * x > 0;
    };
    auto p = in.entries[0];
    bool keep = inside(p, dx, dy);
    const float nx = -float(dy), ny = float(dx);
    for (int i = 1; i <= in.count; ++i) {
        const auto q = in.entries[i == in.count ? 0 : i];
        if (keep) append(out, p);
        const bool next = inside(q, ny, -nx);
        if (keep != next) {
            const double x = double(q.x) - p.x;
            const double y = double(q.y) - p.y;
            const double divisor = nx * x + ny * y;
            if (divisor != 0) {
                const double t = ((double(a.x)-p.x)*nx + (double(a.y)-p.y)*ny) / divisor;
                append(out, t <= 0 ? p : t >= 1 ? q : Point2{float(p.x + x*t), float(p.y + y*t)});
            }
        }
        p = q;
        keep = next;
    }
}

bool intersect(Polygon& out, const Polygon& aperture, const Polygon& window) {
    Scratch<Point2> work;
    copy(out, aperture);
    for (int i = 0; i < window.count && out.count; ++i) {
        clipEdge(work, out, window.entries[i], window.entries[i+1 == window.count ? 0 : i+1]);
        std::swap(out, static_cast<Polygon&>(work));
    }
    return out.count != 0;
}

struct PathEntry {
    Table<Sector*>& path;
    explicit PathEntry(Sector* sector) : path(registry().clipScratch) { append(path, sector); }
    ~PathEntry() { --path.count; }
    bool contains(Sector* sector) const {
        for (int i = path.count; i-- > 0;)
            if (path.entries[i] == sector) return true;
        return false;
    }
};
} // namespace

bool project(Portal& aperture) {
    if (!aperture.points.count) return false;
    transform(aperture);
    const auto& camera = registry();
    if (aperture.bounds.maximum.z < camera.nearPlane) return false;
    clipNear(aperture, camera.nearPlane);
    const auto& points = aperture.clippedPoints;
    auto& projected = aperture.projectedPoints;
    projected.count = 0;
    for (int i = 0; i < points.count; ++i) {
        const auto& p = points.entries[i];
        append(projected, Point2{float(double(p.x) * camera.scaleX / p.z),
                                 float(double(p.y) * camera.scaleY / p.z)});
    }
    if (!projected.count) return false;
    convexBoundary(projected);
    auto& bounds = aperture.projectedBounds;
    bounds[0] = bounds[2] = projected.entries[0].x;
    bounds[1] = bounds[3] = projected.entries[0].y;
    for (int i = 1; i < projected.count; ++i) {
        auto p = projected.entries[i];
        bounds[0] = std::min(bounds[0], p.x);
        bounds[1] = std::min(bounds[1], p.y);
        // A projection through z = 0 can give an unordered upper bound.
        // The next finite point must replace it.
        if (!(bounds[2] >= p.x)) bounds[2] = p.x;
        if (!(bounds[3] >= p.y)) bounds[3] = p.y;
    }
    return bounds[2] >= -1 && bounds[0] <= 1 && bounds[3] >= -1 && bounds[1] <= 1;
}

void traverse(Sector* start, const Polygon& window) {
    // A null endpoint represents the exterior, which has its own portal list.
    auto& r = registry();
    PathEntry path(start);
    const auto& indices = start ? start->portalIndices : r.portalIndices;
    Scratch<Point2> clipped;
    for (int i = 0; i < indices.count; ++i) {
        const int index = indices.entries[i];
        if (index < 0 || index >= r.portals.count) continue;
        auto* p = r.portals.entries[index];
        if (!p || !project(*p) || !intersect(clipped, p->projectedPoints, window)) continue;
        for (auto* sector : p->sectors) {
            auto& visible = sector ? sector->visible : r.outsideVisibility;
            if (visible == 2 || path.contains(sector)) continue;
            if (sector && !visible) append(r.sectors, sector);
            visible = 1;
            traverse(sector, clipped);
        }
        copy(p->clippedProjectedPoints, static_cast<const Polygon&>(clipped));
    }
}
} // namespace lrc::game::portal
