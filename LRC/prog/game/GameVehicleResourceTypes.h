#pragma once

#include "GameVehicleCarStorage.h"
#include "integration/GameActorEngine.h"

struct NativeGaragePaintableTexture;

// These are borrowed native resource prefixes. DataBlock pointers are opaque
// handles to the LRC bridge; a semantic DataBlock is never read as a 0x30-byte
// native object. The resource loader must produce these actual component owners.
struct NativeVehicleFactoryBlockOwner {
    std::uint8_t unknown00[0x0c];
    NativeScoreProfileBlock* block; // +0c
};
struct NativeVehicleFactoryComponent {
    std::uint8_t unknown00[0x0c];
    NativeVehicleFactoryBlockOwner* definition; // +0c
    std::uint32_t unknown10;
    NativeActorReferenceObject* primary; // +14
    NativeActorReferenceObject* secondary; // +18
};
struct NativeVehicleFactoryResource {
    std::uint8_t unknown00[0x0c];
    NativeVehicleFactoryBlockOwner* definition; // +0c
    std::int32_t cloneMode; // +10, primary visual cloned when >1
    NativeGarageVisualResource* visual; // +14
    std::uint32_t unknown18;
    NativeVehicleFactoryComponent* component1c;
    NativeVehicleFactoryComponent* component20;
    NativeVehicleFactoryComponent* component24;
    std::uint32_t unknown28;
    NativeVehicleFactoryComponent* component2c;
    NativeVehicleFactoryComponent* component30;
    NativeVehicleFactoryComponent* component34;
};

struct NativePhysicalFactoryCar {
    NativePhysicalCarStorage base; // +000..a1f
    NativeVehicleFactoryResource* resource; // +a20, borrowed
    NativeScoreProfileBlock* definition; // +a24
    NativeScoreProfileBlock* definition28;
    NativeScoreProfileBlock* definition2c;
    NativeScoreProfileBlock* definition30;
    NativeScoreProfileBlock* definition34;
    NativeScoreProfileBlock* segmentDefinition; // +a38
    NativeScoreProfileBlock* wheelDefinition; // +a3c
    NativeScoreVector modelOrigin; // +a40, initialized by0055fb58
    NativeGarageVisualResource* visual; // +a4c
    NativeActorReferenceObject* secondaryVisual; // +a50
    NativeActorReferenceObject* mesh; // +a54, referenced
    std::uint8_t enabled; // +a58
    std::uint8_t unknowna59[3];
};

// Extended DObject methods used by this exact constructor. +2c clones the
// visual resource; +3c clones the mesh/parameter source. They are distinct.
struct NativeVehicleFactoryCloneMethods {
    NativeActorReferenceMethods reference;
    std::uintptr_t unknown18;
    void (__thiscall* setFlags)(NativeActorReferenceObject*, std::uint32_t); // +1c
    std::uintptr_t unknown20[3];
    NativeActorReferenceObject* (__thiscall* cloneVisual)(NativeActorReferenceObject*); // +2c
    std::uintptr_t unknown30[3];
    NativeActorReferenceObject* (__thiscall* cloneMesh)(NativeActorReferenceObject*); // +3c
};
struct NativeVehicleFactoryVisualView {
    NativeActorReferenceObject reference;
    std::uint8_t unknown0c[0x1c];
    NativeActorReferenceObject* mesh; // +28
    NativeGaragePaintableTexture* paint; // +2c, partCount at+10
};

static_assert(sizeof(NativeVehicleFactoryBlockOwner) == 0x10);
static_assert(sizeof(NativeVehicleFactoryComponent) == 0x1c);
static_assert(sizeof(NativeVehicleFactoryResource) == 0x38);
static_assert(offsetof(NativeVehicleFactoryResource, component24) == 0x24);
static_assert(offsetof(NativeVehicleFactoryResource, component34) == 0x34);
static_assert(sizeof(NativePhysicalFactoryCar) == 0xa5c);
static_assert(offsetof(NativePhysicalFactoryCar, resource) == 0xa20);
static_assert(offsetof(NativePhysicalFactoryCar, modelOrigin) == 0xa40);
static_assert(offsetof(NativePhysicalFactoryCar, mesh) == 0xa54);
static_assert(offsetof(NativePhysicalFactoryCar, enabled) == 0xa58);
static_assert(offsetof(NativeVehicleFactoryCloneMethods, cloneVisual) == 0x2c);
static_assert(offsetof(NativeVehicleFactoryCloneMethods, cloneMesh) == 0x3c);
static_assert(offsetof(NativeVehicleFactoryVisualView, paint) == 0x2c);
