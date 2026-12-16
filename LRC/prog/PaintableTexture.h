// ============================================================================
// LRC Engine - Vehicle Paintable Texture & Dynamic Composite Subsystem
// Original File: LRC\prog\PaintableTexture.h
// Virtual Address Range: 0x0041E82B - 0x0042078A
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

// ----------------------------------------------------------------------------
// Car Paint Types (Gloss, Metallic, Pearl, Chameleon, Matte)
// ----------------------------------------------------------------------------
enum PaintType {
    PAINT_GLOSS     = 0,
    PAINT_METALLIC  = 1,
    PAINT_PEARL     = 2,
    PAINT_CHAMELEON = 3,
    PAINT_MATTE     = 4
};

// ----------------------------------------------------------------------------
// Applied Vinyl Decal Layer
// ----------------------------------------------------------------------------
struct VinylDecal {
    std::string texture;
    Point2      pos;
    Point2      size;
    float       angle;
    uint32_t    color;
    bool        mirrored;

    VinylDecal();
};

// ----------------------------------------------------------------------------
// PaintableTexture - Dynamic Body/Roof Color & Vinyl Compositor
// ----------------------------------------------------------------------------
class PaintableTexture {
public:
    std::string             m_baseTextureName;
    std::string             m_dynamicTexName;  // "dynpaint_tex%08d"
    int                     m_texId;
    int                     m_width;
    int                     m_height;
    PaintType               m_paintType;
    uint32_t                m_primaryColor;
    uint32_t                m_secondaryColor;
    float                   m_glossiness;
    std::vector<VinylDecal> m_decals;
    bool                    m_dirty;

    PaintableTexture();
    ~PaintableTexture();

    bool create(const char* baseName, int w = 1024, int h = 1024);
    void close();

    void setPrimaryColor(uint32_t color);
    void setSecondaryColor(uint32_t color);
    void setPaintType(PaintType type);
    void setGlossiness(float gloss);

    void addDecal(const VinylDecal& decal);
    void clearDecals();

    bool updateTexture();
    int  getTextureId() const { return m_texId; }
};
