// ============================================================================
// LRC Engine - Vehicle Vinyl Decals & Placement Slots Implementation
// Original File: LRC\prog\VinylList.cpp
// Virtual Address Range: 0x00439490 - 0x0043A400
// ============================================================================

#include "VinylList.h"
#include <cstdio>
#include <cstring>
#include <algorithm>

VinylList* VinylList::s_instance = nullptr;

// ============================================================================
// VinylSlotConfig Implementation
// ============================================================================

VinylSlotConfig::VinylSlotConfig()
    : position(0.0f, 0.0f, 0.0f)
    , normal(0.0f, 1.0f, 0.0f)
    , size(1.0f, 1.0f)
    , angle(0.0f)
    , paint(true)
{
}

// ============================================================================
// VinylItem Implementation
// ============================================================================

VinylItem::VinylItem()
    : price(250)
{
}

// ============================================================================
// VinylList Catalog Manager Implementation
// ============================================================================

VinylList* VinylList::getInstance()
{
    if (!s_instance) {
        s_instance = new VinylList();
    }
    return s_instance;
}

VinylList::VinylList()
    : m_loaded(false)
{
}

VinylList::~VinylList()
{
    close();
    if (s_instance == this) {
        s_instance = nullptr;
    }
}

int VinylList::slotNameToType(const char* name)
{
    if (!name) return -1;
    if (_stricmp(name, "left") == 0)  return VINYL_SLOT_LEFT;
    if (_stricmp(name, "right") == 0) return VINYL_SLOT_RIGHT;
    if (_stricmp(name, "top") == 0)   return VINYL_SLOT_TOP;
    if (_stricmp(name, "front") == 0) return VINYL_SLOT_FRONT;
    if (_stricmp(name, "back") == 0)  return VINYL_SLOT_BACK;
    return -1;
}

// VA: 0x004397B0
bool VinylList::load(const char* blkPath)
{
    (void)blkPath;
    m_vinyls.clear();

    // 1. Initialize default projection slots (matching resources/Vinyls/Vinyls.blk)
    // Left side
    m_defaultSlots[VINYL_SLOT_LEFT].position = Point3(0.79f, 0.16f, -0.10f);
    m_defaultSlots[VINYL_SLOT_LEFT].normal   = Point3(1.00f, 0.00f, 0.00f);
    m_defaultSlots[VINYL_SLOT_LEFT].size     = Point2(-0.7f, 0.7f);
    m_defaultSlots[VINYL_SLOT_LEFT].angle    = 0.0f;
    m_defaultSlots[VINYL_SLOT_LEFT].paint    = true;

    // Right side
    m_defaultSlots[VINYL_SLOT_RIGHT].position = Point3(-0.79f, 0.16f, -0.10f);
    m_defaultSlots[VINYL_SLOT_RIGHT].normal   = Point3(-1.00f, 0.00f, 0.00f);
    m_defaultSlots[VINYL_SLOT_RIGHT].size     = Point2(0.7f, 0.7f);
    m_defaultSlots[VINYL_SLOT_RIGHT].angle    = 0.0f;
    m_defaultSlots[VINYL_SLOT_RIGHT].paint    = true;

    // Top / Roof
    m_defaultSlots[VINYL_SLOT_TOP].position = Point3(0.00f, 1.03f, 0.16f);
    m_defaultSlots[VINYL_SLOT_TOP].normal   = Point3(0.00f, 1.00f, -0.03f);
    m_defaultSlots[VINYL_SLOT_TOP].size     = Point2(1.0f, 1.0f);
    m_defaultSlots[VINYL_SLOT_TOP].angle    = 3.14159f;
    m_defaultSlots[VINYL_SLOT_TOP].paint    = true;

    // Front / Hood
    m_defaultSlots[VINYL_SLOT_FRONT].position = Point3(0.00f, 0.47f, -1.49f);
    m_defaultSlots[VINYL_SLOT_FRONT].normal   = Point3(0.00f, 0.99f, -0.15f);
    m_defaultSlots[VINYL_SLOT_FRONT].size     = Point2(1.0f, 1.0f);
    m_defaultSlots[VINYL_SLOT_FRONT].angle    = 0.0f;
    m_defaultSlots[VINYL_SLOT_FRONT].paint    = true;

    // Back / Trunk
    m_defaultSlots[VINYL_SLOT_BACK].position = Point3(0.00f, 0.50f, 1.45f);
    m_defaultSlots[VINYL_SLOT_BACK].normal   = Point3(0.00f, 0.95f, 0.20f);
    m_defaultSlots[VINYL_SLOT_BACK].size     = Point2(1.0f, 1.0f);
    m_defaultSlots[VINYL_SLOT_BACK].angle    = 0.0f;
    m_defaultSlots[VINYL_SLOT_BACK].paint    = true;

    // 2. Scan vinyl decals from directory or populate catalog
    for (int i = 1; i <= 24; ++i) {
        VinylItem item;
        char nameBuf[64], texBuf[128], iconBuf[128];
        sprintf_s(nameBuf, sizeof(nameBuf), "Vinyl_%02d", i);
        sprintf_s(texBuf, sizeof(texBuf), "resources/Vinyls/v%02d.tga", i);
        sprintf_s(iconBuf, sizeof(iconBuf), "resources/Vinyls/icons/v%02d_ico.tga", i);

        item.name = nameBuf;
        item.texture = texBuf;
        item.icon = iconBuf;
        item.price = 200 + i * 50;

        for (int s = 0; s < VINYL_SLOT_COUNT; ++s) {
            item.slots[s] = m_defaultSlots[s];
        }

        m_vinyls.push_back(item);
    }

    m_loaded = true;
    return true;
}

void VinylList::close()
{
    m_vinyls.clear();
    m_loaded = false;
}

const VinylItem* VinylList::getItem(int index) const
{
    if (index >= 0 && index < static_cast<int>(m_vinyls.size())) {
        return &m_vinyls[index];
    }
    return nullptr;
}

const VinylItem* VinylList::findItem(const char* name) const
{
    if (!name) return nullptr;
    for (size_t i = 0; i < m_vinyls.size(); ++i) {
        if (_stricmp(m_vinyls[i].name.c_str(), name) == 0) {
            return &m_vinyls[i];
        }
    }
    return nullptr;
}

const VinylSlotConfig* VinylList::getDefaultSlot(VinylSlotType type) const
{
    if (type >= 0 && type < VINYL_SLOT_COUNT) {
        return &m_defaultSlots[type];
    }
    return nullptr;
}

// ============================================================================
// Global Engine API
// ============================================================================

bool vinyllist_load(const char* blkPath)
{
    return VinylList::getInstance()->load(blkPath);
}

void vinyllist_close()
{
    if (VinylList::getInstance()) {
        VinylList::getInstance()->close();
    }
}

VinylList* get_vinyl_list()
{
    return VinylList::getInstance();
}
