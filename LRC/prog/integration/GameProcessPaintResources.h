#pragma once

#include "game/GameGarageVisualServices.h"
#include "recovery/game_resources.h"
#include <memory>

namespace dagor_native::textures { struct DxtEncoderRuntime; }
namespace lrc::resources { class ManagedTextureManager; }
namespace lrc::game {
class GameProcessFoundation;
class GameProcessActorEngine;
class GameProcessVideo;

// Actual PaintDiffuse CAACAD1B and PaintMask0E2EC768 owners. Resource handles
// are the native DObject at definition+10, not a semantic PaintableTexture or
// the factory's0x14 instance. Allocator, actor, texture and driver owners are
// borrowed and must survive every visual/model paint reference and this owner.
class GameProcessPaintResources final {
public:
    GameProcessPaintResources(GameProcessFoundation&, resources::GameResources&,
        GameProcessActorEngine&, GameProcessVideo&,
        resources::ManagedTextureManager&, dagor_native::textures::DxtEncoderRuntime&,
        NativeGarageVisualState);
    ~GameProcessPaintResources();
    GameProcessPaintResources(const GameProcessPaintResources&) = delete;
    GameProcessPaintResources& operator=(const GameProcessPaintResources&) = delete;

    void Register(); // both factories; requires real DX9 device before mutation
    void RegisterMask(); // genuine CPU mask factory, no graphics requirement
    void RegisterDiffuse(); // requires genuine Driver+48/+4c and codec runtime
    resources::GameResourceFactory& DiffuseFactory() noexcept;
    resources::GameResourceFactory& MaskFactory() noexcept;
    NativeGaragePaintableTexture* ViewDiffuse(resources::ResourceHandle) const;
    NativeGaragePaintPart* ViewMask(resources::ResourceHandle) const;
    void ValidateBorrowedDiffuse(const NativeGaragePaintableTexture*) const;
    void ValidateBorrowedMask(const NativeGaragePaintPart*) const;

    // Explicit CPU prefix of0041ef1c, stopped before0041f1d0. No resource
    // instance/managed ID/GPU success is published. Returns a native object
    // with reference count0, like its original constructor. Caller must either
    // AddActorReference immediately or DestroyPrepared before leaving its scope.
    NativeGaragePaintableTexture* PrepareDiffuseData(foundation::ByteInput&, bool eligible);
    NativeGaragePaintPart* PrepareMaskData(foundation::ByteInput&); //0041ed90
    void CompleteDiffuseTexture(NativeGaragePaintableTexture&); //0041f1d0
    //0041F5E4 native0x40 copy. Returns refs0, with fresh registered texture/
    //managedID and original part Ptr/pixelMask/image copy ownership. A failed
    //GPU/codec step destroys the allocated partial; no source fields change.
    NativeGaragePaintableTexture* CloneDiffuse(const NativeGaragePaintableTexture&);
    //Separately named CPU prefix of the same copy, stopped before0041F1D0.
    //PixelMask is still empty here: the original copies it after GPU Create.
    //No ResourceHandle, texture or managed ID is published. Caller retains
    //with AddActorReference or destroys through DestroyPrepared immediately.
    NativeGaragePaintableTexture* PrepareCloneDiffuseData(const NativeGaragePaintableTexture&);
    void DestroyPrepared(NativeGaragePaintableTexture*);
    void DestroyPrepared(NativeGaragePaintPart*);

    // Original0055ba28 stages, with native String/Ptr semantics and real mask
    // bytes. Finalize reproduces the original compressed-mask iterator stride.
    void AddPart(NativeGaragePaintableTexture&, const NativeScoreString& name,
        NativeGaragePaintPart*); //0041fdc0, case-sensitive duplicate names
    void Finalize(NativeGaragePaintableTexture&); //00420054, body/roof bitmap

    void FreeUnused();
    // Drops factory-held refs, while native methods remain active for any
    // surviving visual Ptr. All such refs must die before this owner is deleted
    // and before Foundation.RunProcessExits releases the DObject registry.
    void Shutdown();
    std::int32_t LiveDiffuse() const noexcept; //canonical009305e0
    std::uint32_t TextureSequence() const noexcept; //canonical009305b8
    std::int32_t LiveMasks() const noexcept;

private:
    struct State;
    std::unique_ptr<State> state_;
};
}
