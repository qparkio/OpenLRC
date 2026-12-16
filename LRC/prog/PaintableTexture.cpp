// ============================================================================
// LRC Engine - Vehicle Paintable Texture & Dynamic Composite Implementation
// Original File: LRC\prog\PaintableTexture.cpp
// Virtual Address Range: 0x0041E82B - 0x0042078A
// ============================================================================

#include "PaintableTexture.h"
#include <cstdio>
#include <cstring>
#include <algorithm>

static uint32_t s_dynPaintTexCounter = 1;

// ============================================================================
// VinylDecal Implementation
// ============================================================================

VinylDecal::VinylDecal()
    : pos(0.5f, 0.5f)
    , size(1.0f, 1.0f)
    , angle(0.0f)
    , color(0xFFFFFFFF)
    , mirrored(false)
{
}

// ============================================================================
// PaintableTexture Implementation
// ============================================================================

PaintableTexture::PaintableTexture()
    : m_texId(-1)
    , m_width(1024)
    , m_height(1024)
    , m_paintType(PAINT_GLOSS)
    , m_primaryColor(0xFFFFFFFF)
    , m_secondaryColor(0xFFFFFFFF)
    , m_glossiness(0.85f)
    , m_dirty(true)
{
}

PaintableTexture::~PaintableTexture()
{
    close();
}

bool PaintableTexture::create(const char* baseName, int w, int h)
{
    m_baseTextureName = baseName ? baseName : "";
    m_width = w;
    m_height = h;

    char texNameBuf[64];
    sprintf_s(texNameBuf, sizeof(texNameBuf), "dynpaint_tex%08d", s_dynPaintTexCounter++);
    m_dynamicTexName = texNameBuf;

    m_texId = static_cast<int>(s_dynPaintTexCounter);
    m_dirty = true;
    return true;
}

void PaintableTexture::close()
{
    m_decals.clear();
    m_texId = -1;
    m_dirty = false;
}

void PaintableTexture::setPrimaryColor(uint32_t color)
{
    if (m_primaryColor != color) {
        m_primaryColor = color;
        m_dirty = true;
    }
}

void PaintableTexture::setSecondaryColor(uint32_t color)
{
    if (m_secondaryColor != color) {
        m_secondaryColor = color;
        m_dirty = true;
    }
}

void PaintableTexture::setPaintType(PaintType type)
{
    if (m_paintType != type) {
        m_paintType = type;
        m_dirty = true;
    }
}

void PaintableTexture::setGlossiness(float gloss)
{
    m_glossiness = std::clamp(gloss, 0.0f, 1.0f);
    m_dirty = true;
}

void PaintableTexture::addDecal(const VinylDecal& decal)
{
    m_decals.push_back(decal);
    m_dirty = true;
}

void PaintableTexture::clearDecals()
{
    m_decals.clear();
    m_dirty = true;
}

bool PaintableTexture::updateTexture()
{
    if (!m_dirty) return true;

    // In Dagor Engine:
    // 1. If base texture exists, blits it into dynamic D3D texture render target
    // 2. Multiplies color mask with primaryColor / secondaryColor (metallic / pearl specular curves)
    // 3. For each vinyl decal in m_decals, draws textured quad with alpha blending and angle rotation
    // 4. Updates mipmaps or compresses to DXT1/DXT5 if "car_dxt" is active in settings.ini

    m_dirty = false;
    return true;
}
