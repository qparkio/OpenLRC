#include "ConsoleControls.h"

namespace lrc::console {
std::uint32_t ShowConsole(ConsoleControlsContext& context){
    return context.renderer.show(context.renderer.context,context.display.active);
}
std::uint32_t SaveHistoryAndHideConsole(ConsoleControlsContext& context){
    auto& history=context.history;
    if(history.commands.strings.count){
        foundation::IniWriter file(context.files);
        if(file.Open("console_UI.cfg") && file.SelectSection("last_commands")){
            for(std::int32_t index=0;index<history.commands.strings.count;){
                const auto next=std::int32_t(std::uint32_t(index)+1);
                {
                    foundation::StringBuffer key(*history.currentStrings);
                    key.Assign(nullptr);
                    if(key.Storage().count)
                        foundation::VStringPrintf(key,context.formatting,16,"%d",{reinterpret_cast<const unsigned char*>(&next)});
                    const auto& value=reinterpret_cast<const ConsoleStoredString*>(history.commands.strings.data)[index];
                    file.SetString(key.CStr(),value.bytes.data && value.bytes.count>0?reinterpret_cast<const char*>(value.bytes.data):"",-1);
                }
                index=next; // count is reread after String destruction
            }
        }
    } // IniWriter destruction saves before the cursor and active target are read
    history.cursor=-1;
    return context.renderer.hide(context.renderer.context,context.display.active);
}
std::uint32_t IsConsoleVisible(ConsoleControlsContext& context){
    return context.renderer.visible(context.renderer.context,context.display.active);
}
float ConsoleSlideSpeed(const ConsoleControlsContext& context){return context.slideSpeed;}
}
