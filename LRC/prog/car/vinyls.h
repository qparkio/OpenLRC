// ============================================================================
// Dagor Engine 2.0 / Lada Racing Club
// Module: Car Subsystem
// File: LRC/prog/car/vinyls.h
// Authentic reconstruction from lada.exe (VA: 0x0045f800 - 0x00460e00)
// ============================================================================

#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include "dagor_types.h"
#include "dagor_math.h"
#include "dagor_io.h"
#include <vector>
#include <string>

// ============================================================================
// VinylSlot - Single Vinyl Decal Layer Placed on Vehicle Body
// ============================================================================
struct VinylSlot {
    int         slotId;
    std::string textureName;
    Point2      offset;
    Point2      scale;
    float       rotation;
    E3DCOLOR    color;
    bool        mirror;
    int         targetPart; // Associated car body part index ("part%d")

    VinylSlot()
        : slotId(-1),
          offset(0.0f, 0.0f),
          scale(1.0f, 1.0f),
          rotation(0.0f),
          color(0xFFFFFFFF),
          mirror(false),
          targetPart(0)
    {}
};

// ============================================================================
// CarVinyls - Decal and Vinyl Composite Texture Manager
// ============================================================================
class CarVinyls {
public:
    CarVinyls();
    virtual ~CarVinyls();

    // Configuration & Slot Setup (0x0045fdf0)
    virtual bool load(const DataBlock& blk);
    virtual void reset();

    // Slot Management
    int  getSlotCount() const { return (int)slots.size(); }
    const VinylSlot* getSlot(int idx) const;
    bool setSlot(int idx, const VinylSlot& slot);
    int  addSlot(const VinylSlot& slot);
    void clearSlots();

    // Compositing & Baking
    virtual bool bakeCompositeTexture(const char* base_diffuse_name, const char* out_tex_name);
    virtual void applyToPart(int part_idx);

protected:
    std::vector<VinylSlot> slots;
    std::string            baseTexture;
    std::string            compositeTexture;
    bool                   isDirty;
};
