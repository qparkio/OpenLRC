#pragma once

#include "core/GuiShortcuts.h"
#include "recovery/foundation_datablock.h"

namespace lrc::game {

// Borrows the same Engine registry used by shortcut creation, lookup and input
// dispatch. In particular no second 009a1b28 definition array is constructed.
class GameInputShortcutServices {
public:
    explicit GameInputShortcutServices(input::GuiShortcutRuntime&);
    ~GameInputShortcutServices();
    void Activate();
    void Deactivate() noexcept;
    static GameInputShortcutServices& Required();
    input::GuiShortcutRuntime& runtime;
};

std::uint32_t SaveGameInputShortcuts(foundation::DataBlock&); //006da5c0, ECX block; RET
void LoadGameInputShortcuts(const foundation::DataBlock&); //006da78c, ECX block; RET
void LoadGameInputShortcutDefinition(const std::int32_t& classId,
    const foundation::DataBlock& event, std::int32_t shortcutNameId,
    std::int32_t buttonNameId); //006da954, ECX ClassId*, EDX event; RET8
void AddGameInputShortcut(std::int32_t classId,const input::GuiShortcutChord&); //006d9a70
void RemoveGameInputShortcut(std::int32_t classId,const input::GuiShortcutChord&); //006d9fe8

}
