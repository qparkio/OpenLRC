#pragma once
#include "GameSceneFileServices.h"

namespace lrc::game {

// Required implementations outside the approved SceneFile owner transfer.
// These are composition contracts, not replacement bodies or success stubs.
// In particular, animation data at Node+74 is separate from its controller+78.
struct GameSceneFileNativeDependencies {
    virtual ~GameSceneFileNativeDependencies() = default;
    virtual const std::uintptr_t* BuilderMethods() = 0; // 41 slots at 009ffc40
    virtual std::int32_t ParseSceneFile(const char*, NativeGameSceneBuilder&) = 0; // 00756f80
    virtual void DestroyAnimationLinks(NativeGameSceneAnimationLinks&) = 0; // 007549d4
    virtual void ReleaseKeyLabel(std::int32_t) = 0; // 007543a8
    virtual std::int32_t RegisterKeyLabel(const char*) = 0; // 00754024
    virtual void InitializeStorage(GameSceneFileState&, GameFoundationBridge&,
        foundation::LifecycleExitRegistration) = 0; // 00754bb0, 0075a808
};

namespace scene_file_owner_bindings {
extern const std::uintptr_t* builderMethodsCell;
extern const NativeGameSectorTreeMethods* treeMethodsCell;
std::int32_t __fastcall ParseSceneFile(const char*,NativeGameSceneBuilder*); //00756f80
void __fastcall DestroyAnimationLinks(NativeGameSceneAnimationLinks*); //007549d4
void __fastcall ReleaseKeyLabel(std::int32_t); //007543a8
std::int32_t __fastcall RegisterKeyLabel(const char*); //00754024
}

NativeGameSceneBuilder* __fastcall ConstructGameSceneBuilder(NativeGameSceneBuilder*,void*,
    const char*,NativeGameSectorTree*,std::uint32_t flags,std::uint32_t fatal); //006d6cac,RET10
void __fastcall DestroyGameSceneBuilder(NativeGameSceneBuilder*); //006d6d18
void __fastcall DeleteGameSectorNode(NativeGameSectorNode*,void*,std::uint32_t); //004adf9c,RET04
void __fastcall DeleteGameSceneAnimationLinks(NativeGameSceneAnimationLinks*,void*,std::uint32_t); //006d6280,RET04
void __fastcall DeleteGameSceneRows(NativeGameSceneRows*,void*,std::uint32_t); //006d62a0,RET04

std::int32_t __fastcall BeginGameSceneBuilderNode(NativeGameSceneBuilder*); //006d7600,+24
std::int32_t __fastcall CreateGameSceneBuilderChildren(NativeGameSceneBuilder*); //006d7764,+28
std::int32_t __fastcall SetGameSceneBuilderNodeInfo(NativeGameSceneBuilder*,void*,
    const char*,std::uint16_t,std::int32_t childCount,std::uint32_t fileFlags); //006d8458,+2c
std::int32_t __fastcall SetGameSceneBuilderLocalMatrix(NativeGameSceneBuilder*,void*,
    const NativeScoreTransform*); //006d85b8,+34
std::int32_t __fastcall SetGameSceneBuilderKeyLabel(NativeGameSceneBuilder*,void*,
    std::int32_t,const char*); //006d8150,+80
std::int32_t __fastcall SetGameSceneBuilderRawRow(NativeGameSceneBuilder*,void*,
    std::int32_t,std::uint16_t,std::uint32_t); //006d81d8,+84
std::int32_t __fastcall SetGameSceneBuilderRowsIndex(NativeGameSceneBuilder*,void*,
    std::uint16_t); //006d8610,+88

} // namespace lrc::game
