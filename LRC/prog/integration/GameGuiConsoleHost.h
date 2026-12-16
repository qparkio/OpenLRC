#pragma once
#include "ScriptSys/ScriptBindings.h"
#include "core/ConsoleControls.h"
#include "core/CommandDispatcher.h"

namespace lrc::game {
// The Lua console table borrows the sole native command/history/display owners.
// No private command registry, text history or visibility flag is maintained.
class GameGuiConsoleHost final:public dagor::script::ConsoleHost {
public:
    ~GameGuiConsoleHost() override;
    void Bind(console::ConsoleDisplayState&,console::ConsoleHistoryContext&,
        console::ConsoleControlsContext&,console::CommandDispatcher&);
    void ReleaseHistoryResult() noexcept;
    void show() override;
    void hide() override;
    bool isVisible() override;
    void puts(const char*) override;
    void command(const char*) override;
    void addHistoryCommand(const char*) override;
    const char* previousCommand() override;
    const char* nextCommand() override;
private:
    void Require() const;
    const char* History(bool next);
    console::ConsoleDisplayState* display_=nullptr;
    console::ConsoleHistoryContext* history_=nullptr;
    console::ConsoleControlsContext* controls_=nullptr;
    console::CommandDispatcher* commands_=nullptr;
    console::ConsoleStoredString result_{};
};
}
