#pragma once

struct lua_State;
namespace lrc::game {
void OpenGameRaceGuiDialog(const char* filename);
void ClearGameRaceGuiDialog();
int RestartRaceFromLua(lua_State*);
bool CanShowSmartReplay();
void AddRecordedRaceActions(lua_State*);
//The race dialog has its own Lua state and native widget record. These are
//released before the canonical GUI container and its semantic owners die.
void InitializeGameRaceDialogFiles();
void ShutdownGameRaceGuiDialog();
}
