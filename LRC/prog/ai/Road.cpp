// ============================================================================
// Dagor Engine 2.0 / Lada Racing Club
// Module: AI Subsystem
// File: LRC/prog/ai/Road.cpp
// Authentic reconstruction from lada.exe (VA: 0x004571bc - 0x0045c310)
// Assert string: ../../LRC/prog/ai/Road.cpp
// ============================================================================

#include "Road.h"
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <algorithm>

// Assertion helper matching Dagor engine error reporting in lada.exe
#define ROAD_ASSERT(cond, msg) \
    do { \
        if (!(cond)) { \
            fprintf(stderr, "[FATAL] ../../LRC/prog/ai/Road.cpp: %s\n", msg); \
        } \
    } while (0)

Road::Road()
    : def_road_width_l(3.5f),
      def_road_width_r(3.5f),
      select_area_start(0.0f),
      select_area_end(0.0f),
      totalLength(0.0f)
{
}

Road::~Road()
{
    reset();
}

void Road::reset()
{
    segments.clear();
    borders.clear();
    centerlinePoints.clear();
    centerlineDists.clear();
    totalLength = 0.0f;
}

// 0x00457844: Load CommonParams section from track BLK
bool Road::loadCommonParams(const DataBlock& blk)
{
    const DataBlock* common = blk.getBlockByName("CommonParams");
    if (!common) {
        return false;
    }

    roadfile = common->getStr("roadfile", "");
    borderfile = common->getStr("borderfile", "");
    start_locator = common->getStr("start", "");

    float def_width = common->getReal("def_road_width", 7.0f);
    def_road_width_l = common->getReal("def_road_width_l", def_width * 0.5f);
    def_road_width_r = common->getReal("def_road_width_r", def_width * 0.5f);

    select_area_start = common->getReal("select_area_start", 0.0f);
    select_area_end = common->getReal("select_area_end", 0.0f);

    return true;
}

// 0x00459f0c: Main Road BLK loader
bool Road::load(const char* road_blk_path)
{
    if (!road_blk_path || !*road_blk_path) {
        return false;
    }

    reset();

    DataBlock blk;
    if (!blk.load(road_blk_path)) {
        fprintf(stderr, "[Road] Failed to load road BLK: %s\n", road_blk_path);
        return false;
    }

    // 1. Common parameters
    loadCommonParams(blk);

    // 2. Load border definitions if specified
    if (!borderfile.empty()) {
        loadBorders(borderfile.c_str());
    }

    // 3. Process MainRoad segments
    const DataBlock* mainRoad = blk.getBlockByName("MainRoad");
    if (mainRoad) {
        int segCount = mainRoad->blockCount();
        for (int i = 0; i < segCount; ++i) {
            const DataBlock* segBlk = mainRoad->getBlock(i);
            if (!segBlk) continue;

            RoadSegment seg;
            seg.id = (int)segments.size();
            seg.start_dist = segBlk->getReal("start", (float)seg.id * 10.0f);
            seg.end_dist = segBlk->getReal("end", seg.start_dist + 10.0f);
            seg.width_l = segBlk->getReal("def_road_width_l", def_road_width_l);
            seg.width_r = segBlk->getReal("def_road_width_r", def_road_width_r);

            segments.push_back(seg);
        }
    }

    // 4. Process Optional routes / bypass segments
    const DataBlock* optRoad = blk.getBlockByName("Optional");
    if (optRoad) {
        int optCount = optRoad->blockCount();
        for (int i = 0; i < optCount; ++i) {
            const DataBlock* segBlk = optRoad->getBlock(i);
            if (!segBlk) continue;

            RoadSegment seg;
            seg.id = (int)segments.size();
            seg.start_dist = segBlk->getReal("start", 0.0f);
            seg.end_dist = segBlk->getReal("end", 10.0f);
            seg.width_l = segBlk->getReal("def_road_width_l", def_road_width_l);
            seg.width_r = segBlk->getReal("def_road_width_r", def_road_width_r);
            seg.flags |= ROAD_FLAG_OPTIONAL;

            segments.push_back(seg);
        }
    }

    // Fallback: If no segments explicitly listed, generate default segment partition
    if (segments.empty()) {
        const int defaultCount = 100;
        const float segLen = 10.0f;
        for (int i = 0; i < defaultCount; ++i) {
            RoadSegment seg;
            seg.id = i;
            seg.start_dist = (float)i * segLen;
            seg.end_dist = (float)(i + 1) * segLen;
            seg.width_l = def_road_width_l;
            seg.width_r = def_road_width_r;
            segments.push_back(seg);
        }
    }

    // 5. Build connectivity topology & validate endpoints
    buildTopology();

    // 6. Run auto markup from ai.blk
    autoMarkup("resources/game/ai.blk");

    return true;
}

// 0x00458398: Load road borders
bool Road::loadBorders(const char* border_file)
{
    if (!border_file || !*border_file) {
        return false;
    }

    DataBlock blk;
    if (!blk.load(border_file)) {
        return false;
    }

    const DataBlock* bordersBlk = blk.getBlockByName("road_borders");
    if (!bordersBlk) {
        bordersBlk = &blk;
    }

    int count = bordersBlk->blockCount();
    for (int i = 0; i < count; ++i) {
        const DataBlock* bBlk = bordersBlk->getBlock(i);
        if (!bBlk) continue;

        RoadBorder border;
        border.name = bBlk->getStr("road_border_name", bBlk->getName());
        border.width_l = bBlk->getReal("def_road_width_l", def_road_width_l);
        border.width_r = bBlk->getReal("def_road_width_r", def_road_width_r);

        borders.push_back(border);
    }

    return true;
}

// 0x00457950 & 0x00458199: Build topology and verify endpoints order
void Road::buildTopology()
{
    int numSegs = (int)segments.size();
    if (numSegs == 0) return;

    totalLength = 0.0f;

    for (int i = 0; i < numSegs; ++i) {
        RoadSegment& seg = segments[i];

        // Endpoint validation check (0x00458199, 0x004581c8)
        if (seg.end_dist <= seg.start_dist) {
            ROAD_ASSERT(false, "segment endpoints order error");
            seg.end_dist = seg.start_dist + 1.0f;
        }

        if (seg.end_dist > totalLength) {
            totalLength = seg.end_dist;
        }

        // Reset connectivity
        seg.prev_count = 0;
        seg.next_count = 0;
        seg.prev[0] = seg.prev[1] = nullptr;
        seg.next[0] = seg.next[1] = nullptr;

        // Connect with other segments within 0.1 tolerance (0x00457950)
        for (int j = 0; j < numSegs; ++j) {
            if (i == j) continue;
            RoadSegment& other = segments[j];

            if (other.end_dist <= other.start_dist) {
                ROAD_ASSERT(false, "segment endpoints order error");
                continue;
            }

            // If other's end matches our start -> other is predecessor
            if (std::fabs(seg.start_dist - other.end_dist) < 0.1f) {
                if (seg.prev_count < 2) {
                    seg.prev[seg.prev_count++] = &other;
                }
            }

            // If other's start matches our end -> other is successor
            if (std::fabs(seg.end_dist - other.start_dist) < 0.1f) {
                if (seg.next_count < 2) {
                    seg.next[seg.next_count++] = &other;
                }
            }
        }
    }
}

// 0x0045b26c: Auto-markup curvature and tactical features from resources/game/ai.blk
void Road::autoMarkup(const char* ai_blk_filename)
{
    DataBlock blk;
    if (blk.load(ai_blk_filename)) {
        const DataBlock* markupBlk = blk.getBlockByName("autoMarkup");
        if (markupBlk) {
            markup.straightCurvThreshold = markupBlk->getReal("straightCurvThreshold", 0.004f);
            markup.minStraightLen        = markupBlk->getReal("minStraightLen", 20.0f);
            markup.hbrCurvThreshold      = markupBlk->getReal("hbrCurvThreshold", 0.015f);
            markup.hbrExtent             = markupBlk->getReal("hbrExtent", 20.0f);
            markup.hbrMinLen             = markupBlk->getReal("hbrMinLen", 5.0f);
            markup.jumpFilterOrder       = markupBlk->getInt("jumpFilterOrder", 5);
            markup.jumpHeightVal         = markupBlk->getReal("jumpHeightVal", 3.0f);
            markup.jumpReserve           = markupBlk->getReal("jumpReserve", 5.0f);
        }

        const DataBlock* helpersBlk = blk.getBlockByName("aihelpers");
        if (helpersBlk) {
            markup.minJumpSpeed = helpersBlk->getReal("minJumpSpeed", 20.0f);
        }
    }

    // Classify segments based on curvature thresholds
    for (size_t i = 0; i < segments.size(); ++i) {
        RoadSegment& seg = segments[i];
        float midDist = (seg.start_dist + seg.end_dist) * 0.5f;
        seg.curvature = getCurvature(midDist);

        if (seg.curvature < markup.straightCurvThreshold) {
            seg.flags |= ROAD_FLAG_STRAIGHT;
        } else {
            seg.flags |= ROAD_FLAG_TURN;
            if (seg.curvature >= markup.hbrCurvThreshold && seg.getLength() >= markup.hbrMinLen) {
                seg.flags |= ROAD_FLAG_HANDBRAKE;
            }
        }
    }
}

RoadSegment* Road::getSegment(int idx)
{
    if (idx >= 0 && idx < (int)segments.size()) {
        return &segments[idx];
    }
    return nullptr;
}

const RoadSegment* Road::getSegment(int idx) const
{
    if (idx >= 0 && idx < (int)segments.size()) {
        return &segments[idx];
    }
    return nullptr;
}

// 0x00456c8c: Find segment containing distance
RoadSegment* Road::findSegment(float dist)
{
    for (size_t i = 0; i < segments.size(); ++i) {
        if (segments[i].isInside(dist)) {
            return &segments[i];
        }
    }
    if (!segments.empty()) {
        if (dist < segments.front().start_dist) return &segments.front();
        return &segments.back();
    }
    return nullptr;
}

const RoadSegment* Road::findSegment(float dist) const
{
    for (size_t i = 0; i < segments.size(); ++i) {
        if (segments[i].isInside(dist)) {
            return &segments[i];
        }
    }
    if (!segments.empty()) {
        if (dist < segments.front().start_dist) return &segments.front();
        return &segments.back();
    }
    return nullptr;
}

const RoadBorder* Road::getBorder(int idx) const
{
    if (idx >= 0 && idx < (int)borders.size()) {
        return &borders[idx];
    }
    return nullptr;
}

// Spatial queries
Point3 Road::getPoint(float dist, float side_offset) const
{
    Point3 center(dist, 0.0f, 0.0f);
    if (!centerlinePoints.empty()) {
        float t = totalLength > 0.0f ? (dist / totalLength) : 0.0f;
        t = std::clamp(t, 0.0f, 1.0f);
        size_t idx = (size_t)(t * (float)(centerlinePoints.size() - 1));
        center = centerlinePoints[idx];
    }

    if (std::fabs(side_offset) > 1e-4f) {
        Point3 normal = getNormal(dist);
        return center + normal * side_offset;
    }

    return center;
}

Point3 Road::getTangent(float dist) const
{
    float delta = 1.0f;
    Point3 p0 = getPoint(dist - delta);
    Point3 p1 = getPoint(dist + delta);
    Point3 tangent = p1 - p0;
    tangent.normalize();
    if (tangent.lengthSq() < 1e-4f) {
        return Point3(1.0f, 0.0f, 0.0f);
    }
    return tangent;
}

Point3 Road::getNormal(float dist) const
{
    Point3 tangent = getTangent(dist);
    Point3 up(0.0f, 1.0f, 0.0f);
    Point3 normal = Point3::cross(tangent, up);
    normal.normalize();
    return normal;
}

float Road::getCurvature(float dist) const
{
    float ds = 2.0f;
    Point3 t0 = getTangent(dist - ds);
    Point3 t1 = getTangent(dist + ds);
    Point3 dt = t1 - t0;
    return dt.length() / (2.0f * ds);
}

float Road::getWidthLeft(float dist) const
{
    const RoadSegment* seg = findSegment(dist);
    return seg ? seg->width_l : def_road_width_l;
}

float Road::getWidthRight(float dist) const
{
    const RoadSegment* seg = findSegment(dist);
    return seg ? seg->width_r : def_road_width_r;
}
