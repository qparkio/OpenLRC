// ============================================================================
// Dagor Engine 2.0 / Lada Racing Club
// Module: Car Subsystem
// File: LRC/prog/car/CubTex.h
// Authentic reconstruction from lada.exe (VA: 0x004c5000 - 0x004cd000)
// ============================================================================

#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include "dagor_types.h"
#include "dagor_math.h"
#include "dagor_io.h"
#include <string>

// Forward declaration
class CubeTex;

// ============================================================================
// CubeTexParams - Dynamic and Static Environment Cubemap Settings
// ============================================================================
struct CubeTexParams {
    bool        use_dynamic;
    std::string static_tex_name;
    int         quality;
    float       update_period;
    bool        separate_update;
    float       visible_scale;
    float       visible_range;
    float       z_near;
    float       z_far;
    int         max_mesh_triangles;
    int         env_size;

    CubeTexParams()
        : use_dynamic(true),
          static_tex_name(""),
          quality(2),
          update_period(0.05f),
          separate_update(false),
          visible_scale(1.0f),
          visible_range(150.0f),
          z_near(0.1f),
          z_far(500.0f),
          max_mesh_triangles(5000),
          env_size(256)
    {}
};

// ============================================================================
// CubeTex - Real-time Vehicle Reflection Cubemap Generator
// ============================================================================
class CubeTex {
public:
    CubeTex();
    virtual ~CubeTex();

    // Configuration Loading
    virtual bool load(const DataBlock& blk);
    virtual void getinfo();

    // Cubemap Lifecycle & Rendering
    virtual void init();
    virtual void update(float dt, const Point3& vehicle_pos);
    virtual void renderFace(int face_idx);
    virtual void release();

    // Runtime Switching (0x004c562d)
    void switchTo(const char* map_name, float pos);

    // Accessors
    const CubeTexParams& getParams() const { return params; }
    const std::string& getCurrentMapName() const { return currentMap; }
    const Point3& getCubicCenter() const { return cubicCenter; }

protected:
    CubeTexParams params;
    std::string   currentMap;
    Point3        cubicPos;
    Point3        cubicCenter;
    float         updateTimer;
    int           currentFace;
};
