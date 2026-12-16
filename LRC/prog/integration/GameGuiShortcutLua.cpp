#include "GameGuiShortcutLua.h"
#include "GameInputShortcuts.h"
#include "GameGuiHotkeys.h"
#include "GameDataBlockFiles.h"
#include "GameGuiControlNodes.h"
#include "GameApplicationFrame.h"
#include "game/GamePlayerCar.h"
#include "gui/WidgetFocus.h"
#include "gui/WidgetCapture.h"
#include "integration/LrcLog.h"
extern "C" {
#include "ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}
#include <cstring>
#include <vector>
#include <string>
#include <stdexcept>

namespace lrc::game {
namespace {
int integer(lua_State* lua,int index) {
    const double value=lua_tonumber(lua,index);unsigned short old,truncated;std::int32_t result;
    __asm fnstcw old
    truncated=old|0x0c00;
    __asm fld value
    __asm fldcw truncated
    __asm fistp result
    __asm fldcw old
    return result;
}
input::GuiShortcutRuntime& runtime(){return GameInputShortcutServices::Required().runtime;}
input::GuiShortcutSet& group(lua_State* lua,int argument=1) {
    auto& registry=runtime().registry;auto at=integer(lua,argument);
    if(at<0||at>=registry.sets.count){luaL_argerror(lua,argument,"shortcut group index out of range");throw std::out_of_range("Lua error returned");}
    return *reinterpret_cast<input::GuiShortcutSet**>(registry.sets.data)[at];
}
std::int32_t classId(lua_State* lua) {
    auto& set=group(lua);const auto at=integer(lua,2);
    if(at<0||at>=set.classes.count){luaL_argerror(lua,2,"shortcut index out of range");throw std::out_of_range("Lua error returned");}
    return reinterpret_cast<std::int32_t*>(set.classes.data)[at];
}
input::GuiShortcutDefinition* definition(std::int32_t id) {
    auto& registry=runtime().registry;return id>=0&&id<registry.definitions.count
        ?reinterpret_cast<input::GuiShortcutDefinition*>(registry.definitions.data)+id:nullptr;
}
struct Name {
    std::int32_t id;Name(lua_State* lua):id(events::ReadEventClassLua(lua,1,*runtime().names)) {}
    ~Name(){if(id!=-1)runtime().names->Release(id);}
};
input::GuiShortcutChord chord(lua_State* lua,int argument) {
    luaL_checktype(lua,argument,LUA_TTABLE);input::GuiShortcutChord result{};const auto table=argument;
    lua_pushnil(lua);int count=0;
    while(lua_next(lua,table)) {
        if(count<3) {
            lua_pushliteral(lua,"devId");lua_rawget(lua,-2);result.buttons[count].device=integer(lua,-1);lua_pop(lua,1);
            lua_pushliteral(lua,"butId");lua_rawget(lua,-2);result.buttons[count].code=integer(lua,-1);lua_pop(lua,1);++count;
        }
        lua_pop(lua,1);
    }
    return result;
}
void pushChord(lua_State* lua,const input::GuiShortcutChord* value) {
    lua_newtable(lua);const auto table=lua_gettop(lua);if(!value)return;
    for(int i=0;i<3&&value->buttons[i].device;++i) {
        lua_pushnumber(lua,i+1);lua_newtable(lua);
        lua_pushliteral(lua,"devId");lua_pushnumber(lua,value->buttons[i].device);lua_rawset(lua,-3);
        lua_pushliteral(lua,"butId");lua_pushnumber(lua,value->buttons[i].code);lua_rawset(lua,-3);lua_rawset(lua,table);
    }
}
int groups(lua_State* lua){lua_pushnumber(lua,input::GuiShortcutSetCount(runtime().registry));return 1;}
int groupName(lua_State* lua){lua_pushstring(lua,group(lua).name);return 1;}
int shortcuts(lua_State* lua){lua_pushnumber(lua,group(lua).classes.count);return 1;}
int shortcutName(lua_State* lua){lua_pushstring(lua,runtime().names->Name(classId(lua)));return 1;}
int buttons(lua_State* lua){auto* value=definition(classId(lua));lua_pushnumber(lua,value?value->chords.count:0);return 1;}
//0085A298 has both (group,shortcut,chord) and (eventClass,chord) overloads.
//006DBDFC/006DA2F8 retain chord order, stop at device0 and join at most3 names
//with the literal '+' (00A0008C); names come from the live native device API.
const input::GuiShortcutChord& selectedChord(lua_State* lua,std::int32_t id,
    std::int32_t at,int argument) {
    auto* value=definition(id);
    if(!value||at<0||at>=value->chords.count) {
        luaL_argerror(lua,argument,"shortcut chord index out of range");
        throw std::out_of_range("Lua error returned");
    }
    return reinterpret_cast<input::GuiShortcutChord*>(value->chords.data)[at];
}
void appendButtonNames(std::string& text,const input::GuiShortcutChord& value) {
    for(int at=0;at<3&&value.buttons[at].device;++at) {
        if(at)text+='+';
        const auto& button=value.buttons[at];
        if(const auto* name=input::GetInputButtonName(runtime().devices,button.device,button.code))
            text+=name;
    }
}
int buttonName(lua_State* lua) {
    std::string text;
    if(lua_gettop(lua)==2) {
        Name name(lua);
        appendButtonNames(text,selectedChord(lua,name.id,integer(lua,2),2));
    } else {
        const auto id=classId(lua);
        appendButtonNames(text,selectedChord(lua,id,integer(lua,3),3));
    }
    lua_pushlstring(lua,text.data(),text.size());return 1;
}
int removeButton(lua_State* lua) { //0085A568 ->006DBFB4: erase exactly one indexed chord.
    const auto at=integer(lua,3);
    if(at==-1)return 0; //No selected button: native returns before group/class dereference.
    auto* value=definition(classId(lua));
    if(!value||at<0||at>=value->chords.count) {
        luaL_argerror(lua,3,"shortcut chord index out of range");
        throw std::out_of_range("Lua error returned");
    }
    const auto trailing=value->chords.count-at-1;
    auto* chords=reinterpret_cast<input::GuiShortcutChord*>(value->chords.data);
    if(trailing>0)std::memmove(chords+at,chords+at+1,
        static_cast<std::size_t>(trailing)*sizeof(*chords));
    --value->chords.count;return 0;
}
int buttonNameById(lua_State* lua){lua_pushstring(lua,input::GetInputButtonName(runtime().devices,integer(lua,1),integer(lua,2)));return 1;}
int getButtons(lua_State* lua) {
    Name name(lua);auto* value=definition(name.id);const auto at=integer(lua,2);
    const auto* selected=value&&at>=0&&at<value->chords.count?reinterpret_cast<input::GuiShortcutChord*>(value->chords.data)+at:nullptr;
    pushChord(lua,selected);return 1;
}
int add(lua_State* lua){Name name(lua);AddGameInputShortcut(name.id,chord(lua,2));LrcLog("[SHORTCUT_EDIT] Added class=%d\n",name.id);return 0;}
int remove(lua_State* lua){Name name(lua);RemoveGameInputShortcut(name.id,chord(lua,2));LrcLog("[SHORTCUT_EDIT] Removed class=%d\n",name.id);return 0;}
int load(lua_State* lua){foundation::DataBlock block;LoadGameDataBlockFile(block,lua_tostring(lua,1));LoadGameInputShortcuts(block);return 0;}
int save(lua_State* lua){foundation::DataBlock block;SaveGameInputShortcuts(block);SaveGameDataBlockText(block,lua_tostring(lua,1));return 0;}
int reset(lua_State*){foundation::DataBlock block;LoadGameDataBlockFile(block,GameGuiHotkeyFile());LoadGameInputShortcuts(block);LrcLog("[SHORTCUT_EDIT] Loaded default shortcut file\n");return 0;}
struct Capture {
    std::vector<input::GuiShortcutButton> buttons;
    bool finished=false;
    static std::int32_t Event(void* raw,events::EventRecord& base,events::EventHubStorage&) {
        auto& capture=*static_cast<Capture*>(raw);auto& s=GameGuiControlNodeServices::Required();
        auto& types=s.inputClasses;auto& names=*runtime().names;
        const auto same=[&](std::int32_t a,std::int32_t b){return names.Name(a)==names.Name(b);};
        bool pc=same(base.eventClass,types[input::InputEventName::Pc]);
        for(auto id:types.otherPc)if(!pc)pc=same(base.eventClass,id);
        const bool joystick=same(base.eventClass,types[input::InputEventName::Joystick])||same(base.eventClass,types.otherJoystick);
        if(!pc&&!joystick)return 0;
        auto& event=static_cast<input::InputEvent&>(base);std::int32_t device=0,button=0;
        const bool pressed=input::ClassifyInputButton(event,types,names,device,button);if(!device)return 0;
        if(pressed){capture.buttons.push_back({device,button});return 1;}
        const bool wheel=pc&&(same(event.action,types[input::InputEventName::MouseWheelUp])||same(event.action,types[input::InputEventName::MouseWheelDown]));
        if(pc&&!wheel) {
            for(const auto& held:capture.buttons)if(held.device==device&&held.code==button){capture.finished=true;break;}
        } else {capture.buttons.push_back({device,button});capture.finished=true;}
        return 1; //008A21B0: consume before root input conversion can repeat it
    }
};
input::GuiShortcutChord capture(gui::GuiNode* node) {
    input::GuiShortcutChord result{};if(!node)return result;
    //008A22CC: temporary before-handler on the actual input box. Capture only
    //finishes when a pressed button is released, and publishes at most three.
    auto& services=GameGuiControlNodeServices::Required();auto& raw=node->record();
    auto& before=reinterpret_cast<events::EventHubStorage&>(raw).before;Capture current;
    auto events=services.Runtime();events::AppendEventHandler(before,&current,Capture::Event,8,events.bindings);
    struct Cleanup {
        events::EventHandlerList& before;Capture& current;GameGuiControlNodeServices& services;
        ~Cleanup() noexcept(false) {
            gui::SetFocusedWidget(nullptr,services.host.focus);gui::SetCapturedWidget(nullptr,services.host.capture);
            events::RemoveEventHandler(before,&current,Capture::Event);
        }
    } cleanup{before,current,services};
    gui::SetFocusedWidget(reinterpret_cast<gui::ConsoleWidgetRecord*>(&raw),services.host.focus);
    gui::SetCapturedWidget(reinterpret_cast<gui::ConsoleWidgetRecord*>(&raw),services.host.capture);
    auto& frame=GameApplicationFrameServices::Required();
    LrcLog("[SHORTCUT_CAPTURE] Waiting for input\n");
    while(!current.finished&&!frame.window.state.closing)frame.WorkCycle();
    for(std::size_t i=0;i<current.buttons.size()&&i<3;++i)result.buttons[i]=current.buttons[i];
    LrcLog("[SHORTCUT_CAPTURE] Finished buttons=%u closing=%u\n",static_cast<unsigned>(current.buttons.size()),frame.window.state.closing);
    return result;
}
int inputShortcut(lua_State* lua) {
    //0085BB38 ignores its first argument: the second is the real GuiNode.
    auto result=capture(ReadGameGuiNodeLua(lua,2));pushChord(lua,&result);return 1;
}
int inputAndAdd(lua_State* lua){Name name(lua);auto result=capture(ReadGameGuiNodeLua(lua,2));AddGameInputShortcut(name.id,result);return 0;}
}
const gui::GuiStartupFunctionBinding GameGuiShortcutLuaBindings[]{
    {"getGroupsNumber",groups},{"getGroupName",groupName},{"getShortcutsNumber",shortcuts},
    {"getShortcutName",shortcutName},{"getButtonsNumber",buttons},{"getButtonName",buttonName},
    {"getButtonNameById",buttonNameById},{"removeButton",removeButton},
    {"getShortcutButtons",getButtons},{"addShortcut",add},{"removeShortcut",remove},
    {"loadShortcuts",load},{"saveShortcuts",save},{"resetShortcuts",reset},
    {"inputShortcut",inputShortcut},{"inputAndAddShortcut",inputAndAdd}};
const std::size_t GameGuiShortcutLuaBindingCount=sizeof(GameGuiShortcutLuaBindings)/sizeof(GameGuiShortcutLuaBindings[0]);
}
