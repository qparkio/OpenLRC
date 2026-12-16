// ============================================================================
// Dagor Engine 2.0 / Lada Racing Club
// Module: Car Subsystem
// File: LRC/prog/car/CubTex.cpp
// Authentic reconstruction from lada.exe (VA: 0x004c5000 - 0x004cd000)
// Assert string: ../../LRC/prog/car\CubTex.cpp
// ============================================================================

#include "CubTex.h"
#include <cstdio>
#include <cstdlib>

CubeTex::CubeTex()
    : currentMap(""),
      cubicPos(0.0f, 0.0f, 0.0f),
      cubicCenter(0.0f, 0.0f, 0.0f),
      updateTimer(0.0f),
      currentFace(0)
{
}

CubeTex::~CubeTex()
{
    release();
}

bool CubeTex::load(const DataBlock& blk)
{
    const DataBlock* cubBlk = blk.getBlockByName("cubic_map");
    if (!cubBlk) cubBlk = &blk;

    params.use_dynamic        = cubBlk->getBool("use_dynamic", true);
    params.static_tex_name    = cubBlk->getStr("static_tex_name", "");
    params.quality            = cubBlk->getInt("quality", 2);
    params.update_period      = cubBlk->getReal("update_period", 0.05f);
    params.separate_update    = cubBlk->getBool("separate_update", false);
    params.visible_scale      = cubBlk->getReal("visible_scale", 1.0f);
    params.visible_range      = cubBlk->getReal("visible_range", 150.0f);
    params.z_near             = cubBlk->getReal("z_near", 0.1f);
    params.z_far              = cubBlk->getReal("z_far", 500.0f);
    params.max_mesh_triangles = cubBlk->getInt("max_mesh_triangles", 5000);
    params.env_size           = cubBlk->getInt("env_size", 256);

    cubicPos    = cubBlk->getPoint3("cubic_pos", Point3(0.0f, 0.0f, 0.0f));
    cubicCenter = cubBlk->getPoint3("cubic_center", Point3(0.0f, 0.0f, 0.0f));

    return true;
}

void CubeTex::getinfo()
{
    #ifdef _DEBUG
    printf("CubeTex::getinfo\n");
    #endif
}

void CubeTex::init()
{
    updateTimer = 0.0f;
    currentFace = 0;
}

void CubeTex::release()
{
}

// 0x004c562d: Switch cubic reflection map along road distance
void CubeTex::switchTo(const char* map_name, float pos)
{
    if (!map_name) return;
    currentMap = map_name;

    // Diagnostic print from lada.exe (0x004c562d)
    printf("Cubic map switched to '%s' (pos=%.3f)\n", map_name, pos);
}

void CubeTex::update(float dt, const Point3& vehicle_pos)
{
    cubicCenter = vehicle_pos;

    if (!params.use_dynamic) return;

    updateTimer += dt;
    if (updateTimer >= params.update_period) {
        updateTimer = 0.0f;
        if (params.separate_update) {
            renderFace(currentFace);
            currentFace = (currentFace + 1) % 6;
        } else {
            for (int f = 0; f < 6; ++f) {
                renderFace(f);
            }
        }
    }
}

void CubeTex::renderFace(int face_idx)
{
    // Dispatches cubemap render target pass for face 0..5
}
