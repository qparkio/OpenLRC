#pragma once

#include "RoadNetwork.h"

struct TrafficSffRecord {
    std::string name;
    std::uint32_t type = 0;
    Vector3D center{}, size{}, euler{};
};

// Throws for unreadable or malformed SFF files. A caller can stage a complete
// set before touching live zone geometry or animated model instances.
std::vector<TrafficSffRecord> ReadTrafficSff(const std::string& path);
