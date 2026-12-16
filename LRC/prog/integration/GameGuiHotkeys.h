#pragma once
#include "game/scoreholder_native.h"

namespace lrc::game {
class GameGuiHotkeyServices {
public:
    explicit GameGuiHotkeyServices(NativeScoreString& filename0093342c) noexcept;
    ~GameGuiHotkeyServices();
    void Activate();
    void Deactivate() noexcept;
    static GameGuiHotkeyServices& Required();
    NativeScoreString& filename;
};
void __fastcall SetGameGuiHotkeyFile(const char*); //005c8e10, ECX filename
const char* GameGuiHotkeyFile(); //005c8eec, captured pointer/count
void __fastcall InstallGameGuiShortcutDialog(const char* filename); //005c7da0
void StopGameGuiShortcutDialog(); //005c8e04
}
