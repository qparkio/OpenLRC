#pragma once
#include "LadaGameMode.h"
#include "recovery/foundation_datablock.h"
struct lua_State;

namespace lrc::game {
// Typed calls into the corresponding actual owners. These are declarations
// of required implementations, not callbacks with success/default fallbacks.
void BeginTransitionProgress(const char*); //00410610
void EndTransitionProgress();             //00410674
void PlayGameMovie(const char*);           //00438da4
void OpenGameMenu();                      //005307e4
void LoadGameMenu(const char*);            //005307f8
lua_State* GameMenuScript();               //005307f0
void ClearGameMenu();                     //00530a34
void StopGameMenuVisual(std::uint8_t immediate); //005180fc
void ClearCareerCurrentRace();            //00931ee4+1c store in004e0114
void SetupGameShopCamera();                //004e025c
struct NativeGameCubemap;
NativeGameCubemap* NativeGameCubemapOwner(); //004c57c8, CubTex owner0xb0
void SetGameCubemapEnabled(NativeGameCubemap*, std::uint8_t); //004c6028
void BindGameCubemapShaders(NativeGameCubemap*); //004c5d10
void UpdateGameCubemap(NativeGameCubemap*, float deltaTime, std::uint8_t force); //004c6118,RET8
void StopGameRadio();                      //00412070
void GameNetworkLeaveRace();               //005440e0
void SaveCareerRaceResult(foundation::DataBlock&, std::uint8_t, std::uint8_t); //004eb040
void ModeOwnerCall00407158();
void ModeOwnerCall0050dde4();
void ModeOwnerCall00510d50();
void ModeOwnerCall00510b34(void*);
void ModeOwnerCall0050af98();
void ModeOwnerCall005c05c4();
void ModeOwnerCall0051fbb8(void*);
void ModeOwnerCall00405af4();
void ModeOwnerCall0043cff8();
void ModeOwnerCall0049d574();
}
