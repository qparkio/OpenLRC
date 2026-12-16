#pragma once

#include "gui/ScreenLog.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;

// Sole queue009333C4 and CRT005C0F0C/005C0F54 lifetime. Drawing and Lua
// adapters borrow this queue; this object does not create a second font host.
class GameProcessScreenLog final {
public:
    explicit GameProcessScreenLog(GameProcessFoundation&);
    ~GameProcessScreenLog();
    GameProcessScreenLog(const GameProcessScreenLog&) = delete;
    GameProcessScreenLog& operator=(const GameProcessScreenLog&) = delete;

    void Activate();
    void Shutdown(); //borrowers must finish while the captured allocator lives
    bool Active() const noexcept;
    static void ClearActive();
    gui::ScreenLog& Log();
    gui::ScreenLogState State(); //references the same queue and current String slot

private:
    struct Storage;
    std::unique_ptr<Storage> storage_;
};
}
