#pragma once

#include "foundation_datablock.h"
#include "foundation_simple_pblock.h"
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace lrc::physics {

// Documented executable layouts; the owning types below are not binary overlays.
struct PhysicalMaterial32 {
    std::int32_t id, classId;
    std::uint32_t nameCapacity, nameCount, nameData, nameAllocator;
    float iak, iwk, rbk, shakeFactor;
    std::uint8_t makesDamage, dontTrace, clippable, padding2b;
    float autoReset;
    std::uint8_t disableControl, invisibleClipping, physicalObjectsOnly, padding33;
    foundation::Color32 color;
    float damageScale;
    std::uint8_t flyThroughClipping, padding3d[3];
    float stickFactor, lifeTime;
    std::uint8_t cameraCollision, physicsCollision, bulletsCollision, charactersCollision;
};
struct MaterialInteraction32 {
    std::int32_t id;
    float bounce, friction;
    std::uint32_t effectCapacity, effectCount, effectData, effectAllocator;
};
static_assert(sizeof(PhysicalMaterial32) == 0x4c);
static_assert(offsetof(PhysicalMaterial32, color) == 0x34);
static_assert(offsetof(PhysicalMaterial32, cameraCollision) == 0x48);
static_assert(sizeof(MaterialInteraction32) == 0x1c);

struct PhysicalMaterial {
    std::int32_t id = -1;
    std::int32_t classId = 0;
    std::string name = "::default";
    // These three configuration names have no proven longer native spelling.
    float iak = 0.05f, iwk = 0, rbk = 1, shakeFactor = 1;
    std::uint8_t makesDamage = 1, dontTrace = 0, clippable = 1;
    float autoReset = -1;
    std::uint8_t disableControl = 0, invisibleClipping = 0, physicalObjectsOnly = 0;
    foundation::Color32 color{255, 0, 255, 127};
    float damageScale = 1;
    std::uint8_t flyThroughClipping = 0;
    float stickFactor = 1, lifeTime = 5;
    std::uint8_t cameraCollision = 1, physicsCollision = 1;
    std::uint8_t bulletsCollision = 1, charactersCollision = 1;
};

enum class CollisionEffectType : std::int32_t { Tires, Dust, Sparks, Splash, Trash };
struct CollisionEffect {
    std::string name;
    CollisionEffectType type;
    foundation::SimpleParamBlock parameters;
};
struct MaterialInteraction {
    std::int32_t id = -1;
    float bounce = 0, friction = 0;
    // Stable indices replace original pointers into the final effect table.
    std::vector<std::size_t> effects;
};

class PhysicalMaterialServices {
public:
    virtual ~PhysicalMaterialServices() = default;
    virtual void ResetCollisionSounds() = 0; // original call to 006924B8
};

class PhysicalMaterials {
public:
    explicit PhysicalMaterials(PhysicalMaterialServices& services) : services_(services) {}
    // 006B8C68: a null document represents an unsuccessful file load. The
    // original leaves one default material and NO interaction matrix then.
    void Initialize(const foundation::DataBlock* document);
    std::int32_t ClassCount() const noexcept; // 006B7C10, not material count
    std::int32_t FindMaterial(const char* name) const noexcept; // 006B7C18
    const PhysicalMaterial& Material(std::int32_t id) const; // 006B7C8C
    const char* ClassName(std::int32_t id) const noexcept; // 006B7D38
    std::int32_t PairId(std::int32_t firstMaterial, std::int32_t secondMaterial) const; // 006B7CE8
    const MaterialInteraction& Interaction(std::int32_t pairId) const; // 006B7D24
    const MaterialInteraction& Interaction(std::int32_t firstMaterial, std::int32_t secondMaterial) const; // 006B7CD8
    std::string FormatInteraction(std::int32_t firstClass, std::int32_t secondClass, const MaterialInteraction&) const; // 006BB098
    // 006BAEEC builds and discards these strings in the retail executable.
    // Returning them makes that recovered diagnostic path inspectable.
    std::vector<std::string> BuildDebugDump() const;

    const std::vector<PhysicalMaterial>& Materials() const noexcept { return materials_; }
    const std::vector<std::string>& Classes() const noexcept { return classes_; }
    const std::vector<CollisionEffect>& Effects() const noexcept { return effects_; }
    const std::vector<MaterialInteraction>& Interactions() const noexcept { return interactions_; }

private:
    std::int32_t FindClass(const char* name) const noexcept;
    std::int32_t ClassPairId(std::int32_t first, std::int32_t second) const noexcept;
    void LoadMaterial(PhysicalMaterial&, const foundation::DataBlock&, const PhysicalMaterial& defaults); // 006B862C
    void LoadInteraction(MaterialInteraction&, const foundation::DataBlock&); // 006B840C
    PhysicalMaterialServices& services_;
    std::vector<PhysicalMaterial> materials_;
    std::vector<std::string> classes_;
    std::vector<CollisionEffect> effects_;
    std::vector<MaterialInteraction> interactions_;
};

} // namespace lrc::physics
