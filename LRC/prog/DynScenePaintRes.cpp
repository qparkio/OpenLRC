// ============================================================================
// LRC Engine - Dynamic Renderable Scene & Paintable LOD Resource Implementation
// Original File: LRC\prog\DynScenePaintRes.cpp
// Virtual Address Range: 0x0041C505 - 0x0041E82B
// ============================================================================

#include "DynScenePaintRes.h"
#include <cstdio>
#include <cstring>
#include <algorithm>

// ============================================================================
// DynPaintNode Implementation
// ============================================================================

DynPaintNode::DynPaintNode()
    : tm(TMatrix::IDENT)
    , rotateAxis(0.0f, 1.0f, 0.0f)
    , minAngle(-3.14159265f)
    , maxAngle(3.14159265f)
    , curAngle(0.0f)
    , nodeId(-1)
{
}

// ============================================================================
// DynScenePaintRes Implementation
// ============================================================================

DynScenePaintRes::DynScenePaintRes()
    : m_rootTm(TMatrix::IDENT)
    , m_paintTexId(-1)
    , m_loaded(false)
{
}

DynScenePaintRes::~DynScenePaintRes()
{
    close();
}

bool DynScenePaintRes::load(const char* resName, const DataBlock* blk)
{
    (void)blk;
    m_resName = resName ? resName : "";
    m_nodes.clear();

    // Default vehicle steerable / rotatable parts setup
    DynPaintNode steerNode;
    steerNode.name = "steer_wheel";
    steerNode.rotateAxis = Point3(0.0f, 0.0f, 1.0f);
    steerNode.minAngle = -1.57f;
    steerNode.maxAngle = 1.57f;
    steerNode.nodeId = 0;
    m_nodes.push_back(steerNode);

    DynPaintNode frontWheelL;
    frontWheelL.name = "wheel_front_l";
    frontWheelL.rotateAxis = Point3(0.0f, 1.0f, 0.0f);
    frontWheelL.minAngle = -0.65f;
    frontWheelL.maxAngle = 0.65f;
    frontWheelL.nodeId = 1;
    m_nodes.push_back(frontWheelL);

    DynPaintNode frontWheelR;
    frontWheelR.name = "wheel_front_r";
    frontWheelR.rotateAxis = Point3(0.0f, 1.0f, 0.0f);
    frontWheelR.minAngle = -0.65f;
    frontWheelR.maxAngle = 0.65f;
    frontWheelR.nodeId = 2;
    m_nodes.push_back(frontWheelR);

    m_loaded = true;
    return true;
}

void DynScenePaintRes::close()
{
    m_nodes.clear();
    m_paintTexId = -1;
    m_loaded = false;
}

void DynScenePaintRes::setNodeAngle(int nodeIdx, float angle)
{
    if (nodeIdx >= 0 && nodeIdx < static_cast<int>(m_nodes.size())) {
        DynPaintNode& node = m_nodes[nodeIdx];
        node.curAngle = std::clamp(angle, node.minAngle, node.maxAngle);

        // Compute local rotated transform
        TMatrix rotTm;
        if (std::fabs(node.rotateAxis.x) > 0.9f) {
            rotTm = TMatrix::rotationX(node.curAngle);
        } else if (std::fabs(node.rotateAxis.y) > 0.9f) {
            rotTm = TMatrix::rotationY(node.curAngle);
        } else {
            rotTm = TMatrix::rotationZ(node.curAngle);
        }
        node.tm = rotTm;
    }
}

void DynScenePaintRes::setNodeAngleByName(const char* name, float angle)
{
    if (!name) return;
    for (size_t i = 0; i < m_nodes.size(); ++i) {
        if (_stricmp(m_nodes[i].name.c_str(), name) == 0) {
            setNodeAngle(static_cast<int>(i), angle);
            break;
        }
    }
}

void DynScenePaintRes::setPaintTexture(int texId)
{
    m_paintTexId = texId;
}

void DynScenePaintRes::render(const TMatrix& worldTm)
{
    if (!m_loaded) return;
    (void)worldTm;

    // In Dagor Engine:
    // 1. Sets shader texture for dynamic car paint
    // 2. Traverses LOD levels of DynamicRenderableSceneLodsResource
    // 3. Multiplies node transform by worldTm and draws primitives
}
