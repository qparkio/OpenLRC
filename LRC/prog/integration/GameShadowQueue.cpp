#include "GameShadowPass.h"
#include "GameActorStorage.h"
#include "GameApplicationScene.h"
#include "game/GameCubemap.h"
#include "game/GamePhysicalVector.h"
#include "game/GameRendererRoutines.h"
#include "game/GameVehiclePhysicalRuntime.h"
#include <new>

namespace lrc::game {
namespace shadows {
namespace {
using vehicle_math::Vector;
bool nearTree(const Bounds& sphere, const Box& box) {
    auto gap = [](double x, double lo, double hi) { return x < lo ? x - lo : x > hi ? x - hi : 0; };
    const auto& p = sphere.position;
    const auto& lo = box.minimum;
    const auto& hi = box.maximum;
    const Vector distance(gap(p.x, lo.x, hi.x), gap(p.y, lo.y, hi.y), gap(p.z, lo.z, hi.z));
    const auto radius = double(sphere.radius) + 5;
    return distance.squared() <= float(radius * radius);
}

// Enclose the two extreme points along the line of centers. Keep the
// engine's approximate square roots and the 1% padding for grouping.
bool merge(Bounds& group, const Bounds& sphere, float limit) {
    if (sphere.radius < 0) return group.radius < limit;
    if (group.radius < 0) {
        if (sphere.radius >= limit) return false;
        group = sphere;
        return true;
    }
    const Vector delta = Vector(sphere.position) - group.position;
    const double squared = delta.squared();
    if (squared + sphere.radiusSquared < group.radiusSquared) return group.radius < limit;
    if (sphere.radiusSquared > group.radiusSquared + double(float(squared))) {
        if (sphere.radius >= limit) return false;
        group = sphere;
        return true;
    }
    const auto& roots = host().process.MathTables().SqrtMantissas();
    const float distance = foundation::ApproximateSqrt(float(squared), roots);
    if (!distance) return false;
    auto direction = Vector(delta.store()) / distance;
    auto low = Vector(group.position) - direction * group.radius;
    direction.x = float(direction.x);
    const auto high = Vector(sphere.position) + direction * sphere.radius;
    const float radiusSquared = float((low - high).squared() * 0.25);
    const double radius = double(foundation::ApproximateSqrt(radiusSquared, roots)) * 1.01f;
    if (!(radius < limit)) return false;
    low.z = float(low.z);
    group = {((low + high) * 0.5).store(), float(radius), radiusSquared};
    return true;
}

void releaseGroup(Group* group) {
    group->casters.release();
    lrc_score_host::releaseAnyMemory(group);
}

void enqueue(Scene& scene, Caster* caster, const Bounds& bounds) {
    auto& groups = scene.shadowGroups;
    for (int i = groups.count - 1; i >= 0; --i) {
        auto& group = *groups.entries[i];
        if (group.casters.count) {
            auto* first = group.casters.entries[0];
            const auto state = first->methods->field04IsSet(first);
            if (state != caster->methods->field04IsSet(caster)) continue;
        }
        auto merged = group.bounds;
        if (!merge(merged, bounds, scene.shadowRenderer->jointCasterRadius)) continue;
        AppendActorRecord(group.casters, caster, 8);
        group.bounds = merged;
        return;
    }
    auto* heap = lrc_score_host::defaultAllocator;
    auto* memory = heap->methods->allocate(heap, sizeof(Group));
    if (!memory) throw std::bad_alloc();
    auto* group = new (memory) Group{};
    group->bounds = bounds;
    group->casters.initialize(heap);
    try {
        AppendActorRecord(group->casters, caster, 8);
        AppendActorRecord(groups, group, 8);
    } catch (...) {
        releaseGroup(group);
        throw;
    }
}
} // namespace

void clearGroups(ScoreNativeTable<Group*>& groups) {
    for (int i = 0; i < groups.count; ++i)
        if (auto* group = groups.entries[i]) releaseGroup(group);
    groups.release();
}
} // namespace shadows

void __fastcall QueueNativeGameSceneShadow(NativeGameShaderScene* scene, void*,
                                           NativePhysicalSecondaryController* caster) {
    if (!caster || !scene->shadowRenderer || !scene->shadowTree) return;
    auto& physical = shadows::host().physical;
    const auto* hdr = physical.cubemap.state.hdr;
    const auto* gate = physical.applicationScene.state.renderGate;
    if (!physical.state.sceneShadowsEnabled || (hdr && hdr->fieldc5) || (gate && gate->suppressed)) return;
    if (!caster->methods->queryState(caster)) return;
    shadows::Bounds bounds;
    caster->methods->writeBounds(caster, &bounds);
    if (!shadows::nearTree(bounds, scene->shadowTree->bounds)) return;
    shadows::enqueue(*scene, caster, bounds);
    if (!scene->shadowRenderer->jointEnabled) DrawNativeGameSceneShadows(scene);
}
} // namespace lrc::game
