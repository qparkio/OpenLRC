#include "GameGuiConsoleHost.h"
#include <stdexcept>

namespace lrc::game {
GameGuiConsoleHost::~GameGuiConsoleHost(){ReleaseHistoryResult();}
void GameGuiConsoleHost::Bind(console::ConsoleDisplayState& display,console::ConsoleHistoryContext& history,
    console::ConsoleControlsContext& controls,console::CommandDispatcher& commands) {
    if(&controls.display!=&display||&controls.history!=&history)
        throw std::invalid_argument("Lua console requires the canonical display/history controls");
    if(display_&&(&display!=display_||&history!=history_||&controls!=controls_||&commands!=commands_))
        throw std::logic_error("Lua console is already bound to different owners");
    display_=&display;history_=&history;controls_=&controls;commands_=&commands;
}
void GameGuiConsoleHost::Require() const {
    if(!display_||!history_||!controls_||!commands_)
        throw std::logic_error("Lua console dependencies are not composed");
}
void GameGuiConsoleHost::ReleaseHistoryResult() noexcept {
    if(result_.bytes.data)result_.allocator->release(result_.allocator->context,result_.bytes.data);
    result_={};
}
void GameGuiConsoleHost::show(){Require();console::ShowConsole(*controls_);}
void GameGuiConsoleHost::hide(){Require();console::SaveHistoryAndHideConsole(*controls_);}
bool GameGuiConsoleHost::isVisible(){Require();return static_cast<std::uint8_t>(console::IsConsoleVisible(*controls_))!=0;}
void GameGuiConsoleHost::puts(const char* text){Require();console::WriteConsoleText(*display_,text);}
void GameGuiConsoleHost::command(const char* text){Require();commands_->Execute(text);}
void GameGuiConsoleHost::addHistoryCommand(const char* text){Require();console::RememberConsoleCommand(*history_,text);}
const char* GameGuiConsoleHost::History(bool next) {
    Require();ReleaseHistoryResult();
    if(next)console::NextConsoleHistory(*history_,result_);else console::PreviousConsoleHistory(*history_,result_);
    return result_.bytes.data&&result_.bytes.count>0?reinterpret_cast<const char*>(result_.bytes.data):"";
}
const char* GameGuiConsoleHost::previousCommand(){return History(false);}
const char* GameGuiConsoleHost::nextCommand(){return History(true);}
}
