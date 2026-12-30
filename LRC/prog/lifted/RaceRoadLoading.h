#pragma once
#include "game/GameVehiclePhysicalRuntime.h"
#include "game/GameCubemap.h"
#include "integration/GameFoundationBridge.h"
#include "game/GameRoadSpline.h"
#include "game/GameCarPlayerPaths.h"
#include "game/GamePhysicalIniBindings.h"
#include "integration/GameSceneFileServices.h"
#include <string>
#include <vector>

namespace {
namespace track {
using namespace lrc::game;
using Road = NativeScoreRoad;
using Registry = NativeScoreRoadRegistry;
using Point = NativeScoreVector;
using Connection = NativeScoreRoadConnection;
using Block = lrc::foundation::DataBlock;

double squaredDistance(const Point& a, const Point& b) {
    const double x = double(a.x) - b.x, y = double(a.y) - b.y, z = double(a.z) - b.z;
    return (x*x + y*y) + z*z;
}

// Road import stores the local parameter as a float before evaluating the cubic.
RoadSplinePoint locate(const NativeScoreSpline& spline, float distance) {
    auto point = LocateRoadSplinePoint(spline, distance);
    point.t = float(point.t);
    return point;
}

Point sample(const NativeScoreSpline& spline, float distance) {
    const auto point = locate(spline, distance);
    return point.segment ? point.position() : Point{};
}

void measureWidths(Road& road, const road_splines::Splines& borders) {
    auto& rows = road.widths;
    rows.release();
    if (!road.splines.count || borders.count < 2) return;
    const auto& center = *road.splines.entries[0];
    if (!center.segmentCount) return;
    const Point start = sample(center, 0);
    const auto tangent = LocateRoadSplinePoint(center, 0).tangent();
    Point nearest;
    ClosestPointOnRoad(&start, borders.entries[0], &nearest);
    const double side = (double(start.z) - nearest.z) * tangent.x
                      - (double(start.x) - nearest.x) * tangent.z;
    auto* left = borders.entries[side > 0 ? 0 : 1];
    auto* right = borders.entries[side > 0 ? 1 : 0];
    const int count = int(1.0 + center.length);
    rows.appendUninitialized(count);
    for (int i = 0; i < count; ++i) {
        const Point point = sample(center, float(i));
        ClosestPointOnRoad(&point, left, &nearest);
        rows.entries[i].left = -float(std::sqrt(squaredDistance(nearest, point)));
        ClosestPointOnRoad(&point, right, &nearest);
        rows.entries[i].right = float(std::sqrt(squaredDistance(nearest, point)));
    }
}

struct Borders {
    road_splines::Splines list;
    explicit Borders(NativeScoreAllocator* heap) { list.initialize(heap); }
    ~Borders() { road_splines::clear(list); }
};

struct Selection { int start, end; };

bool importRoad(Road& road, const Block& config, NativeGameSectorNode* root,
                NativeGameSectorNode* borderRoot, Road* main, Selection defaults) {
    const char* name = config.GetStr("road", "");
    if (!*name || !road_splines::findAndImport(root, name, road.splines, roadRootTable()) ||
        !road.splines.count || !road.splines.entries[0]->segmentCount) return false;
    const char* border = config.GetStr("border", "");
    if (*border) {
        Borders borders(road.splines.allocator);
        if (!road_splines::findAndImport(borderRoot, border, borders.list, roadRootTable())) return false;
        measureWidths(road, borders.list);
    }

    road.mainStart = road.mainEnd = 0;
    road.mainRoadParameterScale = 1;
    if (main && main->splines.count) {
        auto* course = main->splines.entries[0];
        const auto& branch = *road.splines.entries[0];
        const auto start = sample(branch, 0), end = sample(branch, branch.length);
        road.mainStart = ClosestPointOnRoad(&start, course, nullptr);
        road.mainEnd = ClosestPointOnRoad(&end, course, nullptr);
        const float span = road.mainEnd - road.mainStart;
        const double arc = span < 0 ? double(course->length) + span : double(span);
        if (branch.length > 0) road.mainRoadParameterScale = float(arc / branch.length);
    }
    road.selectAreaStart = int(double(config.GetInt("select_area_start", defaults.start)) + road.mainStart);
    road.selectAreaEnd = int(double(config.GetInt("select_area_end", defaults.end)) + road.mainStart);
    return true;
}

void sortMarkers(Road& road) {
    auto& list = road.textureMarkers;
    sortRaceRecords(list.entries, list.count, sizeof(*list.entries), compareRoadPosition);
}

void inheritMarkers(Registry& roads) {
    const auto& markers = roads.defaultRoad->textureMarkers;
    for (int i = 1; i < roads.roads.count; ++i) {
        auto& branch = *roads.roads.entries[i];
        const auto inherit = [&](float parameter, float local) {
            for (int j = markers.count - 1; j >= 0; --j) {
                const auto& marker = markers.entries[j];
                if (parameter >= marker.parameter) {
                    branch.textureMarkers.append({local, marker.textureId});
                    break;
                }
            }
        };
        inherit(branch.mainStart, 0);
        inherit(branch.mainEnd, roads.TrackLength(i));
        sortMarkers(branch);
    }
}

void fail(const char* message, int line) {
    auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
    diagnostics.SetContext(raceText_LRC_prog_ai_Road_cpp, line);
    diagnostics.FatalWithShutdown("%s", message);
}

int switchTexture(const char* file) {
    auto& textures = GameVehiclePhysicalRuntime::Required().cubemap.textures;
    const auto* source = raceText_LRC_prog_ai_Road_cpp;
    int id = lrc::resources::RegisterManagedTextureName(textures, file);
    if (!lrc::resources::AcquireManagedTexture(textures, id, 0)) {
        id = lrc::resources::RegisterManagedTextureName(textures, raceText_resources_tex_default_cub_dds);
        if (!lrc::resources::AcquireManagedTexture(textures, id, 0)) {
            releaseRaceTexture(source, 407, id, 0);
            fail(raceText_Defauld_texture_resources_tex_default_cub_dds_Failed, 408);
        }
        releaseRaceTexture(source, 410, id, 0);
    }
    releaseRaceTexture(source, 412, id, 0);
    return id;
}

void placeMarkers(Registry& roads, NativeGameSectorNode* node, const char* name, const char* file) {
    if (!node) return;
    if (node->name && !_stricmp(node->name, name)) {
        Point point;
        std::memcpy(&point, node->world.columns + 9, sizeof point);
        const int id = switchTexture(file);
        for (int i = 0; i < roads.roads.count; ++i) {
            const auto* spline = roads.findSpline(i);
            if (!spline) continue;
            const float guess = ClosestPointOnRoad(&point, spline, nullptr);
            if (!guess) continue;
            Point closest;
            const float parameter = RoadClosestParameter(&point, spline, guess-5, guess+5, .05f, &closest);
            // Cubemap switch markers are tested in the horizontal plane.
            const double x = double(closest.x)-point.x, z = double(closest.z)-point.z;
            if (x*x + z*z < 1) {
                auto& road = *roads.getRoad(i);
                road.textureMarkers.append({parameter, id});
                sortMarkers(road);
            }
        }
    }
    for (int i = 0; i < node->children.count; ++i)
        placeMarkers(roads, node->children.entries[i], name, file);
}

void buildConnections(Registry& roads) {
    auto& table = roads.field24;
    table.release();
    const float length = roads.TrackLength();
    std::vector<float> cuts{roads.defaultRoad->mainStart, length};
    const auto near = [](float a, float b) { return std::abs(double(a)-b) < .1f; };
    int total = 0;
    for (int i = 1; i < roads.roads.count; ++i) {
        const auto& branch = *roads.roads.entries[i];
        for (float end : {branch.mainStart, branch.mainEnd}) {
            if (std::none_of(cuts.begin(), cuts.end(), [&](float t) { return near(t, end); }))
                cuts.push_back(end);
        }
        total += branch.mainStart < branch.mainEnd ? 1 : 2;
    }
    sortRaceRecords(cuts.data(), int(cuts.size()), sizeof(float), compareDistanceBuckets);
    // Links point inside this allocation. Reserve the entire graph before wiring it.
    table.appendUninitialized(total + int(cuts.size()) - 1);
    auto* edges = table.entries;
    int count = 0;
    for (int i = 1; i < int(cuts.size()); ++i)
        edges[count++] = {0, cuts[i-1], cuts[i], cuts[i-1], cuts[i]};
    edges[0].previous[0] = &edges[count-1];
    edges[count-1].next[0] = &edges[0];
    for (int i = 1; i < roads.roads.count; ++i) {
        const auto& branch = *roads.roads.entries[i];
        const float start = branch.mainStart, end = branch.mainEnd;
        if (start < end) {
            edges[count++] = {i, start, end, 0, roads.TrackLength(i)};
        } else {
            // A shortcut crossing the finish line has two main-road intervals.
            Point origin{};
            WriteGameRoadPosition(&roads, nullptr, &origin, 0, -1);
            const float split = roads.PositionParameter(origin, i);
            auto& first = edges[count++];
            auto& second = edges[count++];
            first = {i, start, length, 0, split};
            second = {i, 0, end, split, roads.TrackLength(i)};
            first.next[0] = &second;
            second.previous[0] = &first;
        }
    }
    const auto connect = [](Connection* (&links)[2], Connection* edge) {
        for (auto& slot : links) if (!slot) { slot = edge; return; }
    };
    for (int i = 0; i < count; ++i) {
        auto& edge = edges[i];
        if (edge.mainStart >= edge.mainEnd)
            fail("Invalid road spline encountered: segment endpoints order error", 880);
        for (int j = 0; j < count; ++j) {
            auto& other = edges[j];
            if (near(edge.mainStart, other.mainEnd)) connect(edge.previous, &other);
            if (near(edge.mainEnd, other.mainStart)) connect(edge.next, &other);
        }
    }
}

void readResetAreas(Registry& roads, const char* file) {
    std::string path(file);
    const auto slash = path.find_last_of("/\\:");
    path.resize(slash == std::string::npos ? 0 : slash);
    path += "/reset.blk";
    Block areas;
    LoadGameDataBlockFile(areas, path.c_str());
    roads.resetAreas.appendUninitialized(areas.BlockCount());
    for (int i = 0; i < areas.BlockCount(); ++i) {
        const auto* area = areas.GetBlock(i);
        const auto first = area->GetPoint3("start"), last = area->GetPoint3("end");
        const Point start{first.x, first.y, first.z}, end{last.x, last.y, last.z};
        auto& row = roads.resetAreas.entries[i];
        float best = (std::numeric_limits<float>::max)();
        int index = 0;
        for (int j = 0; j < roads.roads.count; ++j) {
            Point closest{};
            WriteGameRoadPosition(&roads, nullptr, &closest, roads.PositionParameter(end, j), j);
            const double distance = squaredDistance(closest, end);
            if (distance < best) {
                best = float(distance);
                index = j;
            }
        }
        row.flag0c = area->GetBool("fwd");
        row.roadIndex = index;
        row.startParameter = roads.PositionParameter(start, index);
        row.endParameter = roads.PositionParameter(end, index);
    }
}

struct Scene {
    NativeGameSectorTree tree{};
    explicit Scene(const char* path) {
        InitializeGameSectorTree(&tree);
        try {
            LoadGameSectorTree(path, &tree, 2, 1);
            if (tree.root) UpdateGameSectorTree(tree.root);
        } catch (...) {
            DestroyGameSectorTree(&tree);
            throw;
        }
    }
    ~Scene() { DestroyGameSectorTree(&tree); }
    Scene(const Scene&) = delete;
    Scene& operator=(const Scene&) = delete;
};

Road* appendRoad(Registry& roads) {
    auto* heap = roads.roads.allocator;
    auto* road = static_cast<Road*>(heap->methods->allocate(heap, sizeof(Road)));
    if (!road) throw std::bad_alloc();
    ConstructGameRoad00458340(road, nullptr, &roads);
    roads.roads.append(road);
    return road;
}
} // namespace track
} // namespace

namespace lrc::game {
void LoadRaceRoads(NativeScoreRoadRegistry& roads, const foundation::IniSection& section) {
    road_splines::clearTrack(roads);
    foundation::DataBlock document;
    const char* file = PhysicalIniSectionString(&section, nullptr, "roadblkfile", nullptr);
    if (file) {
        if (!LoadActorDataBlock(document, file)) return;
    } else {
        ConfigureGameRoadDataBlock00457844(&section, ProfileHandle(document));
    }
    const auto* common = document.GetBlockByName("CommonParams");
    if (!common) return;
    roads.defaultWidths.left = -std::abs(common->GetReal("def_road_width_l", 3.5f));
    roads.defaultWidths.right = std::abs(common->GetReal("def_road_width_r", 3.5f));
    const track::Selection defaults{common->GetInt("select_area_start", -4), common->GetInt("select_area_end", 1)};
    const char* path = common->GetStr("roadfile", "");
    if (!*path) return;
    track::Scene center(path);
    auto* root = center.tree.root;
    std::unique_ptr<track::Scene> borders;
    const char* border = common->GetStr("borderfile", "");
    if (*border) borders = std::make_unique<track::Scene>(border);
    auto* boundary = borders ? borders->tree.root : nullptr;
    const auto* main = document.GetBlockByName("MainRoad");
    if (!main) return;

    roads.defaultRoad = track::appendRoad(roads);
    if (!track::importRoad(*roads.defaultRoad, *main, root, boundary, nullptr, defaults)) return;
    FindGameRoadStart004570d0(&roads, nullptr, root, common->GetStr("start", "start"));
    for (int i = 0; i < document.BlockCount(); ++i) {
        const auto* block = document.GetBlock(i);
        if (_stricmp(block->BlockName(), "Optional")) continue;
        auto* branch = track::appendRoad(roads);
        if (!track::importRoad(*branch, *block, root, boundary, roads.defaultRoad, defaults)) {
            road_splines::clear(branch->splines);
            branch->textureMarkers.release();
            branch->widths.release();
            --roads.roads.count;
            lrc_score_host::releaseAnyMemory(branch);
        }
    }
    for (int i = 0; i < document.BlockCount(); ++i) {
        const auto* block = document.GetBlock(i);
        if (!_stricmp(block->BlockName(), "CubicMapSwitch"))
            track::placeMarkers(roads, root, block->GetStr("name", ""), block->GetStr("switch_to", ""));
    }
    track::inheritMarkers(roads);
    track::buildConnections(roads);
    if (file) track::readResetAreas(roads, file);
}
} // namespace lrc::game
