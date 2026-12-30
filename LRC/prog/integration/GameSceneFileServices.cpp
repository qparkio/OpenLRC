#include "GameSceneFileDependencies.h"
#include "game/GameVehiclePhysicalLifecycle.h"
#include <algorithm>
#include <stdexcept>

namespace lrc::game {
namespace {
GameSceneFileServices* activeSceneFiles;
std::uintptr_t activeBuilderMethods[41];
}

const std::uintptr_t* GameSceneBuilderMethods() noexcept {
    return activeBuilderMethods;
}

GameSceneFileServices::~GameSceneFileServices() { Deactivate(); }

void GameSceneFileServices::Activate() {
    if(activeSceneFiles && activeSceneFiles!=this)
        throw std::logic_error("Another SceneFile owner is active");
    const auto* borrowed=native.BuilderMethods();
    if(!borrowed)
        throw std::logic_error("The complete SceneFile builder interface is required");
    // Install the node and key-label callbacks in the parser interface.
    std::copy_n(borrowed,41,activeBuilderMethods);
    activeBuilderMethods[0x24/4]=reinterpret_cast<std::uintptr_t>(&BeginGameSceneBuilderNode);
    activeBuilderMethods[0x28/4]=reinterpret_cast<std::uintptr_t>(&CreateGameSceneBuilderChildren);
    activeBuilderMethods[0x2c/4]=reinterpret_cast<std::uintptr_t>(&SetGameSceneBuilderNodeInfo);
    activeBuilderMethods[0x34/4]=reinterpret_cast<std::uintptr_t>(&SetGameSceneBuilderLocalMatrix);
    activeBuilderMethods[0x80/4]=reinterpret_cast<std::uintptr_t>(&SetGameSceneBuilderKeyLabel);
    activeBuilderMethods[0x84/4]=reinterpret_cast<std::uintptr_t>(&SetGameSceneBuilderRawRow);
    activeBuilderMethods[0x88/4]=reinterpret_cast<std::uintptr_t>(&SetGameSceneBuilderRowsIndex);
    activeSceneFiles=this;
}

void GameSceneFileServices::Deactivate() noexcept {
    if (activeSceneFiles == this) activeSceneFiles = nullptr;
}

GameSceneFileServices& GameSceneFileServices::Required() {
    if(!activeSceneFiles)throw std::logic_error("The canonical SceneFile owner is required");
    return *activeSceneFiles;
}

void GameSceneFileServices::InitializeStorage() {
    // The two global initialization owners remain required dependencies.
    native.InitializeStorage(state,foundation,exits);
}

void __fastcall GameSectorTreeDeletingDestructor(NativeGameSectorTree* tree,void*,
    std::uint32_t flags) { //00456644: scalar or cookie-prefixed array deletion.
    void* allocation=tree;
    if(flags&2u) {
        auto* cookie=reinterpret_cast<std::int32_t*>(tree)-1;
        DestroyPhysicalArray(tree,0x28,*cookie,
            reinterpret_cast<void (__thiscall*)(void*)>(&DestroyGameSectorTree)); //007be388
        allocation=cookie;
    } else {
        DestroyGameSectorTree(tree);
    }
    if(flags&1u)GameSceneFileServices::Required().foundation.ReleaseAnyMemory(allocation);
}

} // namespace lrc::game
