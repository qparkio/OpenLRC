#pragma once

#include "ITrafficEngineHost.h"
#include <array>
#include <map>
#include <string>
#include <vector>

class TrafficLightModels {
public:
    // Reuse wrappers if the same scene host is initialized again. The host
    // owns actual destruction. Clear borrowed references before host teardown.
    void Hide();
    void Clear();
    bool Load(ITrafficEngineHost& host, const std::vector<std::string>& paths);
    void SetState(const std::string& name, const std::string& state);

private:
    struct Model {
        IModelInstance* instance = nullptr;
        std::string state;
        int animation = -1;
    };
    struct Light {
        std::array<Model, 7> models;
        std::size_t activeType = 0;
    };
    std::map<std::string, Light> m_lights;
};
