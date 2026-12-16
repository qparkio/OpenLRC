#pragma once
#include "ScoreNativeStorage.h"
#include "recovery/foundation_datablock.h"
#include <memory>

namespace lrc::physics { class PhysicalMaterials; }

namespace lrc::game {

// Read-only native ABI projections of the existing semantic material owner.
// None of these records is a replacement owning registry or a semantic overlay.
// Strings/arrays belong to the adapter; native delete/mutation routines must
// never receive them. Native physics consumers only read the observed fields.
struct NativePhysicalSimpleParam {
    std::uint32_t key;
    std::int32_t type;
    std::uint8_t value[12];
};
using NativePhysicalSimpleParams = ScoreNativeTable<NativePhysicalSimpleParam>;
struct NativePhysicalCollisionEffect {
    NativeScoreString name; //+00
    std::int32_t type; //+10
    NativePhysicalSimpleParams parameters; //+14
};
struct NativePhysicalMaterial {
    std::int32_t id;
    std::int32_t classId;
    NativeScoreString name; //+08
    float iak,iwk,rbk,shakeFactor; //+18/+1c/+20/+24
    std::uint8_t makesDamage,dontTrace,clippable,unknown2b;
    float autoReset; //+2c
    std::uint8_t disableControl,invisibleClipping,physicalObjectsOnly,unknown33;
    foundation::Color32 color; //+34
    float damageScale; //+38
    std::uint8_t flyThroughClipping,unknown3d[3];
    float stickFactor,lifeTime; //+40/+44
    std::uint8_t cameraCollision,physicsCollision,bulletsCollision,charactersCollision;
};
struct NativePhysicalMaterialInteraction {
    std::int32_t id;
    float bounce,friction;
    ScoreNativeTable<const NativePhysicalCollisionEffect*> effects; //+0c
};

// Stable individual read records are keyed by the same material/effect indices
// as PhysicalMaterials. Each query refreshes the requested projection from the
// canonical owner; initialization does not create another material catalog.
class GamePhysicalMaterialViews {
public:
    explicit GamePhysicalMaterialViews(physics::PhysicalMaterials&);
    ~GamePhysicalMaterialViews();
    GamePhysicalMaterialViews(const GamePhysicalMaterialViews&)=delete;
    GamePhysicalMaterialViews& operator=(const GamePhysicalMaterialViews&)=delete;
    void Invalidate() noexcept; //call when the canonical owner is reconstructed
    std::int32_t MaterialCount() const noexcept; //006b78e4
    std::int32_t ClassCount() const noexcept; //006b7c10
    std::int32_t FindMaterial(const char*) const noexcept; //006b7c18
    std::int32_t PairId(std::int32_t first,std::int32_t second) const; //006b7ce8
    const NativePhysicalMaterial* Material(std::int32_t); //006b7c8c, nonnegative ID
    const NativePhysicalMaterialInteraction* Interaction(std::int32_t); //006b7d24
    const NativePhysicalMaterialInteraction* Interaction(std::int32_t,std::int32_t); //006b7cd8
    physics::PhysicalMaterials& Owner() const noexcept;
private:
    struct State;
    std::unique_ptr<State> state_;
};

// Exact native readers, including no tag check and live ST0. They can consume
// any real SimplePBlock native prefix, not just the read projections above.
float __fastcall ReadPhysicalSimpleParamReal(const NativePhysicalSimpleParams*,void*,
    std::uint32_t key,float fallback); //006e5b78 RET8
std::int32_t __fastcall ReadPhysicalSimpleParamInt(const NativePhysicalSimpleParams*,void*,
    std::uint32_t key,std::int32_t fallback); //006e5bc8 RET8
foundation::Color32* __fastcall ReadPhysicalSimpleParamColor(const NativePhysicalSimpleParams*,void*,
    foundation::Color32* out,std::uint32_t key,foundation::Color32 fallback); //006e5c18 RET0c
}

static_assert(sizeof(lrc::game::NativePhysicalSimpleParam)==0x14);
static_assert(sizeof(lrc::game::NativePhysicalSimpleParams)==0x10);
static_assert(sizeof(lrc::game::NativePhysicalCollisionEffect)==0x24);
static_assert(offsetof(lrc::game::NativePhysicalCollisionEffect,type)==0x10);
static_assert(offsetof(lrc::game::NativePhysicalCollisionEffect,parameters)==0x14);
static_assert(sizeof(lrc::game::NativePhysicalMaterial)==0x4c);
static_assert(offsetof(lrc::game::NativePhysicalMaterial,name)==0x08);
static_assert(offsetof(lrc::game::NativePhysicalMaterial,autoReset)==0x2c);
static_assert(offsetof(lrc::game::NativePhysicalMaterial,color)==0x34);
static_assert(offsetof(lrc::game::NativePhysicalMaterial,cameraCollision)==0x48);
static_assert(sizeof(lrc::game::NativePhysicalMaterialInteraction)==0x1c);
static_assert(offsetof(lrc::game::NativePhysicalMaterialInteraction,effects)==0x0c);
