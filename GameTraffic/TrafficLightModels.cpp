#include "TrafficLightModels.h"
#include "TrafficLog.h"
#include "TrafficSff.h"
#include "TrafficViolationZones.h"
#include <exception>
#include <iterator>

namespace {
constexpr const char* LightScenes[] = {
    "resources/characters/ped_light.anim.blk",
    "resources/characters/fwd_small_light.anim.blk",
    "resources/characters/left_small_light.anim.blk",
    "resources/characters/right_small_light.anim.blk",
    "resources/characters/fwd_big_light.anim.blk",
    "resources/characters/left_big_light.anim.blk",
    "resources/characters/right_big_light.anim.blk",
};

TrafficMatrix LightTransform(const TrafficSffRecord& record) {
    const auto pose = TrafficViolationZones::FromSff(record.center, record.size, record.euler);
    TrafficMatrix transform;
    // The animated-model convention negates local X and Z axes (1000F160).
    const auto& x = pose.axes[0];
    const auto& y = pose.axes[1];
    const auto& z = pose.axes[2];
    transform.m[0][0] = -x.x;
    transform.m[0][1] = -x.y;
    transform.m[0][2] = -x.z;
    transform.m[1][0] = y.x;
    transform.m[1][1] = y.y;
    transform.m[1][2] = y.z;
    transform.m[2][0] = -z.x;
    transform.m[2][1] = -z.y;
    transform.m[2][2] = -z.z;
    transform.m[3][0] = pose.center.x;
    transform.m[3][1] = pose.center.y;
    transform.m[3][2] = pose.center.z;
    return transform;
}
}

void TrafficLightModels::Hide() {
    for (auto& [name, light] : m_lights) {
        if (!light.activeType) continue;
        light.models[light.activeType - 1].instance->SetVisible(false);
        light.activeType = 0;
    }
}

void TrafficLightModels::Clear() {
    Hide();
    m_lights.clear();
}

bool TrafficLightModels::Load(ITrafficEngineHost& host, const std::vector<std::string>& paths) {
    std::map<std::string, TrafficSffRecord> records;
    try {
        // Preserve the original static-file ordering and exact-name replacement.
        for (auto path = paths.rbegin(); path != paths.rend(); ++path)
            for (const auto& record : ReadTrafficSff(*path))
                if (record.type >= 1 && record.type <= std::size(LightScenes)) records[record.name] = record;
    } catch (const std::exception& error) {
        TrafficLog("traffic light statics unavailable: %s", error.what());
        return false;
    }

    Hide();
    std::size_t created = 0;
    for (const auto& [name, record] : records) {
        auto& light = m_lights[name];
        auto& model = light.models[record.type - 1];
        if (!model.instance) {
            const Point3 position{record.center.x, record.center.y, record.center.z};
            model.instance = host.CreateAnimatedModel(LightScenes[record.type - 1], &position);
        }
        if (!model.instance) continue;

        const auto transform = LightTransform(record);
        model.instance->SetTransform(&transform);
        model.instance->SetVisible(true);
        model.state.clear();
        model.animation = -1;
        light.activeType = record.type;
        ++created;
    }
    TrafficLog("traffic lights models=%zu authored=%zu", created, records.size());
    return created != 0;
}

void TrafficLightModels::SetState(const std::string& name, const std::string& state) {
    const auto found = m_lights.find(name);
    if (found == m_lights.end() || !found->second.activeType) return;
    auto& light = found->second;
    auto& model = light.models[light.activeType - 1];
    if (state == model.state) return;
    model.state = state;
    const int animation = model.instance->FindAnimationState(state.c_str());
    if (animation < 0 || animation == model.animation) return;
    model.instance->SetAnimationState(animation);
    model.animation = animation;
}
