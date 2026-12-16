// ============================================================================
// LRC Engine - Vehicle Vinyl Decals & Placement Slots Subsystem
// Original File: LRC\prog\VinylList.h
// Virtual Address Range: 0x00439490 - 0x0043A400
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
// Vinyl Projection Slots on Vehicle Body
// ----------------------------------------------------------------------------
enum VinylSlotType {
    VINYL_SLOT_LEFT   = 0,
    VINYL_SLOT_RIGHT  = 1,
    VINYL_SLOT_TOP    = 2,
    VINYL_SLOT_FRONT  = 3,
    VINYL_SLOT_BACK   = 4,
    VINYL_SLOT_COUNT  = 5
};

// ----------------------------------------------------------------------------
// Vinyl Slot Geometry & Projection Parameters
// ----------------------------------------------------------------------------
struct VinylSlotConfig {
    Point3 position;
    Point3 normal;
    Point2 size;
    float  angle;
    bool   paint;

    VinylSlotConfig();
};

// ----------------------------------------------------------------------------
// Vinyl Item Data
// ----------------------------------------------------------------------------
struct VinylItem {
    std::string     name;
    std::string     texture;
    std::string     icon;
    uint32_t        price;
    VinylSlotConfig slots[VINYL_SLOT_COUNT];

    VinylItem();
};

// ----------------------------------------------------------------------------
// VinylList Catalog Manager (from resources/Vinyls/Vinyls.blk)
// ----------------------------------------------------------------------------
class VinylList {
public:
    static VinylList* getInstance();

    VinylSlotConfig         m_defaultSlots[VINYL_SLOT_COUNT];
    std::vector<VinylItem>  m_vinyls;
    bool                    m_loaded;

    VinylList();
    ~VinylList();

    bool load(const char* blkPath = "resources/Vinyls/Vinyls.blk");
    void close();

    int getCount() const { return static_cast<int>(m_vinyls.size()); }
    const VinylItem* getItem(int index) const;
    const VinylItem* findItem(const char* name) const;

    const VinylSlotConfig* getDefaultSlot(VinylSlotType type) const;
    static int slotNameToType(const char* name);

private:
    static VinylList* s_instance;
};

// ----------------------------------------------------------------------------
// Global Engine API Declarations
// ----------------------------------------------------------------------------
bool vinyllist_load(const char* blkPath = "resources/Vinyls/Vinyls.blk");
void vinyllist_close();
VinylList* get_vinyl_list();
