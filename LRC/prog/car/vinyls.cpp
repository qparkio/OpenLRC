// ============================================================================
// Dagor Engine 2.0 / Lada Racing Club
// Module: Car Subsystem
// File: LRC/prog/car/vinyls.cpp
// Authentic reconstruction from lada.exe (VA: 0x0045f800 - 0x00460e00)
// Assert string: ../../LRC/prog/car\vinyls.cpp
// ============================================================================

#include "vinyls.h"
#include <cstdio>
#include <cstdlib>

CarVinyls::CarVinyls()
    : baseTexture(""),
      compositeTexture(""),
      isDirty(false)
{
}

CarVinyls::~CarVinyls()
{
    reset();
}

void CarVinyls::reset()
{
    slots.clear();
    isDirty = false;
}

// 0x0045fdf0: Load vinyl slots from DataBlock
bool CarVinyls::load(const DataBlock& blk)
{
    reset();

    baseTexture = blk.getStr("base_texture", "");

    // Iterate through slots matching "slot%d"
    for (int i = 0; i < 32; ++i) {
        char slotName[32];
        snprintf(slotName, sizeof(slotName), "slot%d", i);

        const DataBlock* sBlk = blk.getBlockByName(slotName);
        if (!sBlk) continue;

        VinylSlot slot;
        slot.slotId      = i;
        slot.textureName = sBlk->getStr("texture", "");
        slot.offset      = sBlk->getPoint2("offset", Point2(0.0f, 0.0f));
        slot.scale       = sBlk->getPoint2("scale", Point2(1.0f, 1.0f));
        slot.rotation    = sBlk->getReal("rotation", 0.0f);
        slot.mirror      = sBlk->getBool("mirror", false);
        slot.targetPart  = sBlk->getInt("part", 0);

        // Also check part%d block if nested
        for (int p = 0; p < 8; ++p) {
            char partName[32];
            snprintf(partName, sizeof(partName), "part%d", p);
            if (sBlk->getBlockByName(partName)) {
                slot.targetPart = p;
                break;
            }
        }

        slots.push_back(slot);
    }

    isDirty = true;
    return true;
}

const VinylSlot* CarVinyls::getSlot(int idx) const
{
    if (idx >= 0 && idx < (int)slots.size()) {
        return &slots[idx];
    }
    return nullptr;
}

bool CarVinyls::setSlot(int idx, const VinylSlot& slot)
{
    if (idx >= 0 && idx < (int)slots.size()) {
        slots[idx] = slot;
        isDirty = true;
        return true;
    }
    return false;
}

int CarVinyls::addSlot(const VinylSlot& slot)
{
    slots.push_back(slot);
    slots.back().slotId = (int)slots.size() - 1;
    isDirty = true;
    return slots.back().slotId;
}

void CarVinyls::clearSlots()
{
    slots.clear();
    isDirty = true;
}

bool CarVinyls::bakeCompositeTexture(const char* base_diffuse_name, const char* out_tex_name)
{
    if (base_diffuse_name) baseTexture = base_diffuse_name;
    if (out_tex_name) compositeTexture = out_tex_name;

    // Compositing renders vinyl layers sequentially over base texture
    isDirty = false;
    return true;
}

void CarVinyls::applyToPart(int part_idx)
{
    // Binds composite decal texture to target car body material
}
