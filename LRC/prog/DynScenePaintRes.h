// ============================================================================
// LRC Engine - Dynamic Renderable Scene & Paintable LOD Resource
// Original File: LRC\prog\DynScenePaintRes.h
// Virtual Address Range: 0x0041C505 - 0x0041E82B
// ============================================================================

#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <cstdint>
#include <string>
#include <vector>
#include "dagor_types.h"
#include "dagor_math.h"

class DataBlock;

// ----------------------------------------------------------------------------
// DynPaintNode - Rotatable / Steerable Visual Node
// ----------------------------------------------------------------------------
struct DynPaintNode {
    std::string name;
    TMatrix     tm;
    Point3      rotateAxis;
    float       minAngle;
    float       maxAngle;
    float       curAngle;
    int         nodeId;

    DynPaintNode();
};

// ----------------------------------------------------------------------------
// DynScenePaintRes - Dynamic LOD Resource with Paintable Textures
// ----------------------------------------------------------------------------
class DynScenePaintRes {
public:
    std::string                m_resName;
    std::vector<DynPaintNode>  m_nodes;
    TMatrix                    m_rootTm;
    int                        m_paintTexId;
    bool                       m_loaded;

    DynScenePaintRes();
    ~DynScenePaintRes();

    bool load(const char* resName, const DataBlock* blk = nullptr);
    void close();

    void setNodeAngle(int nodeIdx, float angle);
    void setNodeAngleByName(const char* name, float angle);

    void setPaintTexture(int texId);
    void render(const TMatrix& worldTm);
};
