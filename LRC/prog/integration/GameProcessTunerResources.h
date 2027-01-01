#pragma once

#include "game/GamePlayerCar.h"
#include "recovery/game_resources.h"
#include <memory>

struct NativeGarageVisualResource;
struct NativeVehicleDamageParameter;
namespace lrc::game {
class GameProcessFoundation;

// Native 00552ab8/00553b40 Point2 modifier: multiplier/addend plus the
// deferred model parameter index. Identity (1,0) parameters are omitted.
struct NativeTunerParameter {
    NativeScoreString name;
    std::int32_t parameterIndex;
    float multiplier, addend;
};
struct NativeTunerNodeName { NativeScoreString name; std::int32_t nodeIndex; };
struct NativeTunerProperty;
//009DBF2C/34/3C are adjacent two-slot tables. Node uses the base apply.
struct NativeTunerPropertyMethods {
    void (__thiscall* read)(NativeTunerProperty*, const foundation::DataBlock*);
    std::uint32_t (__thiscall* apply)(NativeTunerProperty*,
        ScoreNativeTable<NativeVehicleDamageParameter>*);
};
struct NativeTunerProperty {
    const NativeTunerPropertyMethods* methods;
    ScoreNativeTable<NativeTunerParameter> parameters;
};
struct NativeTunerNodeProperty {
    NativeTunerProperty property;
    ScoreNativeTable<NativeTunerNodeName> names;
    float value;
    std::uint8_t flareOn;
    std::uint8_t reserved29[3];
    NativeGarageVisualResource* modelIndex; //+2c, legacy name; borrowed pointer, never an index
};
struct NativeTunerUpgrade {
    NativeTunerProperty property;
    NativeTunerNodeProperty* selectedNode; //+14, borrowed node in the same upgrade
    ScoreNativeTable<NativeTunerNodeProperty> nodes;
    std::int32_t cost, reserved2c;
    NativeScoreString name;
    std::int32_t level;
};
struct NativeTunerPart {
    std::uint8_t isWindow, internalShow, externalShow, marketShow, field04, field05;
    std::uint8_t reserved06[2];
    NativeScoreString name, paintAs;
    ScoreNativeTable<NativeTunerUpgrade> upgrades;
    std::int32_t field38;
    float fragility;
    float field40; //+40, original selected-node damage threshold
    // Native +44 contains an embedded DataBlock32. This host uses an actual
    // semantic DataBlock owner plus reserved space, not an ABI overlay on it.
    // The typed +7c getter returns this owner; never call native DataBlock32
    // assembly against it. Physical apply uses only the separate modifiers.
    foundation::DataBlock* properties;
    std::uint8_t reserved48[0x2c];
    std::int32_t type;
};
struct NativePaintModelTuner {
    NativeGarageUpgradeResource resource;
    std::int32_t references;
    std::uint32_t flags;
    ScoreNativeTable<NativeTunerPart> parts;
};

// All three in-race resource views refer to the same live tuner allocation.
// A borrowed visual with no tuner (for instance, a traffic model) returns null.
NativePaintModelTuner* VehicleTuner(void* source) noexcept;
void ResetVehicleTuner(NativePaintModelTuner&);
void SetVehicleTunerView(NativePaintModelTuner&, bool internal);
void SelectVehicleUpgrade(NativePaintModelTuner&, int part, int upgrade, float damage);

// PaintModelTuner class 13BC4DBE, backed by the installed tuners.grp BLK 1.1
// payloads. GameResources borrows this factory. Catalog registration belongs
// to the caller; this owner neither substitutes nor filters the game's packs.
class GameProcessTunerResources final {
public:
    GameProcessTunerResources(GameProcessFoundation&, resources::GameResources&);
    GameProcessTunerResources(resources::GameResources&, NativeScoreAllocator& tables,
        NativeScoreAllocator& objects, NativeScoreAllocator& strings);
    ~GameProcessTunerResources();
    GameProcessTunerResources(const GameProcessTunerResources&) = delete;
    GameProcessTunerResources& operator=(const GameProcessTunerResources&) = delete;

    void Register();
    resources::GameResourceFactory& Factory() noexcept;
    // Bind the live original DObject identifier cell before using IsClass.
    // The cell and captured allocators outlive every retained tuner object.
    void BindObjectClass(const std::uint32_t&);
    void FreeUnused();
    void Shutdown() noexcept; //after garage/models release their resource handles
    const NativePaintModelTuner& View(resources::ResourceHandle) const;
    //00555498, native vtable+1c: mesh-name binding/default visibility only.
    //The model must be a genuine live GameProcessCarModelVisual DATA graph.
    //nullptr releases borrowed model/name links before model LOD destruction.
    void BindModel(resources::ResourceHandle, NativeGarageVisualResource*);
    //00554818, actual native virtual+3c. An unregistered copy with refs0,
    //independent strings/parts/upgrades and typed Property DataBlocks. The
    //node property modifier arrays start empty, as in the original copy.
    //Caller immediately retains, then binds to the cloned visual; the native
    //selected-node pointer is borrowed from the source until that bind clears it.
    NativePaintModelTuner* Clone(resources::ResourceHandle);
    void ValidateBorrowedTuner(const NativePaintModelTuner*) const;
    //00556FCC +7c is a properties getter, not an Apply method. Borrow the
    //real separately owned typed block, valid until this tuner is destroyed.
    const foundation::DataBlock& PartProperties(const NativePaintModelTuner&,
        std::int32_t part) const;

private:
    struct State;
    std::unique_ptr<State> state_;
};

static_assert(sizeof(NativeTunerParameter) == 0x1c);
static_assert(offsetof(NativeTunerParameter, parameterIndex) == 0x10);
static_assert(offsetof(NativeTunerParameter, multiplier) == 0x14);
static_assert(offsetof(NativeTunerParameter, addend) == 0x18);
static_assert(sizeof(NativeTunerPropertyMethods) == 8);
static_assert(sizeof(NativeTunerNodeName) == 0x14);
static_assert(sizeof(NativeTunerProperty) == 0x14);
static_assert(sizeof(NativeTunerNodeProperty) == 0x30);
static_assert(sizeof(NativeTunerUpgrade) == 0x44);
static_assert(sizeof(NativeTunerPart) == 0x78);
static_assert(sizeof(NativePaintModelTuner) == 0x1c);
static_assert(offsetof(NativeTunerUpgrade, cost) == 0x28);
static_assert(offsetof(NativeTunerUpgrade, selectedNode) == 0x14);
static_assert(offsetof(NativeTunerNodeProperty, modelIndex) == 0x2c);
static_assert(offsetof(NativeTunerUpgrade, name) == 0x30);
static_assert(offsetof(NativeTunerUpgrade, level) == 0x40);
static_assert(offsetof(NativeTunerPart, name) == 8);
static_assert(offsetof(NativeTunerPart, upgrades) == 0x28);
static_assert(offsetof(NativeTunerPart, type) == 0x74);
static_assert(offsetof(NativeTunerPart, field40) == 0x40);
static_assert(offsetof(NativePaintModelTuner, parts) == 0x0c);
}
