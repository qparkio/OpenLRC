#include "ScriptBindings.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <exception>
#include <limits>
#include <stdexcept>

namespace dagor::script {
namespace {
std::int32_t signedBits(std::uint32_t value) {std::int32_t result;std::memcpy(&result,&value,4);return result;}
std::int32_t roundedArgument(double value) {
    // Native narrows Lua_Number to float before FISTP using the current x87
    // rounding mode (normally nearest/even), not a truncating C integer cast.
    const double rounded=std::nearbyint(static_cast<double>(static_cast<float>(value)));
    if(!std::isfinite(rounded) || rounded>2147483647.0 || rounded<-2147483648.0)
        return std::numeric_limits<std::int32_t>::min();
    return static_cast<std::int32_t>(rounded);
}
enum class ConsoleMethod {Show,Hide,Visible,Puts,Command,AddHistory,Previous,Next};
struct ConsoleClosure {ConsoleHost* host;ConsoleMethod method;};
int consoleCallback(lua_State* state) {
    auto& binding=*static_cast<ConsoleClosure*>(lua_touserdata(state,lua_upvalueindex(1)));
    char failure[512]{};
    try {
        switch(binding.method) {
        case ConsoleMethod::Show:binding.host->show();return 0;
        case ConsoleMethod::Hide:binding.host->hide();return 0;
        case ConsoleMethod::Visible:lua_pushboolean(state,binding.host->isVisible());return 1;
        // Original bindings use the last stack value, accept Lua's numeric
        // string conversion and pass null through for other value types.
        case ConsoleMethod::Puts:binding.host->puts(lua_tostring(state,-1));return 0;
        case ConsoleMethod::Command:binding.host->command(lua_tostring(state,-1));return 0;
        case ConsoleMethod::AddHistory:binding.host->addHistoryCommand(lua_tostring(state,-1));return 0;
        case ConsoleMethod::Previous: {const char* text=binding.host->previousCommand();lua_pushstring(state,text ? text : "");return 1;}
        case ConsoleMethod::Next: {const char* text=binding.host->nextCommand();lua_pushstring(state,text ? text : "");return 1;}
        }
    } catch(const std::exception& exception) {std::snprintf(failure,sizeof(failure),"console binding: %s",exception.what());}
    catch(...) {std::snprintf(failure,sizeof(failure),"console binding failed");}
    lua_pushstring(state,failure);return lua_error(state);
}
int localizedText(lua_State* state) {
    auto& host=*static_cast<LocalizationHost*>(lua_touserdata(state,lua_upvalueindex(1)));
    char failure[512]{};
    try {lua_pushstring(state,host.getLocalizedText(lua_tostring(state,-1)));return 1;}
    catch(const std::exception& exception) {std::snprintf(failure,sizeof(failure),"localization binding: %s",exception.what());}
    catch(...) {std::snprintf(failure,sizeof(failure),"localization binding failed");}
    lua_pushstring(state,failure);return lua_error(state);
}
int randomCallback(lua_State* state) {
    auto& random=*static_cast<GameRandom*>(lua_touserdata(state,lua_upvalueindex(1)));
    const double arguments[]={lua_tonumber(state,1),lua_tonumber(state,2)};
    char failure[512]{};
    try {lua_pushnumber(state,random.generate(arguments,static_cast<std::size_t>(lua_gettop(state))));return 1;}
    catch(const std::exception& exception) {std::snprintf(failure,sizeof(failure),"game.random: %s",exception.what());}
    catch(...) {std::snprintf(failure,sizeof(failure),"game.random failed");}
    lua_pushstring(state,failure);return lua_error(state);
}
void setHostClosure(lua_State* state,const char* table,const char* name,lua_CFunction function,void* host) {
    ensureGlobalTable(state,table,false);lua_getglobal(state,table);
    lua_pushstring(state,name);lua_pushlightuserdata(state,host);lua_pushcclosure(state,function,1);
    lua_settable(state,-3);lua_pop(state,1);
}
}

std::uint32_t GameRandom::next() {state=state*0x41c64e6du+0x3039u;return (state>>16)&0x7fffu;}
double GameRandom::generate(const double* arguments,std::size_t count) {
    if(!count) return static_cast<double>(next())/32768.0;
    const auto first=roundedArgument(arguments[0]);
    if(count==1) return first>1 ? static_cast<double>(next()%static_cast<std::uint32_t>(first)+1) : 1.0;
    const auto second=roundedArgument(arguments[1]);
    if(first==second) return first;
    const auto lower=first<second ? first : second,upper=first<second ? second : first;
    const auto width=signedBits(std::uint32_t(upper)-std::uint32_t(lower)+1u);
    const auto number=static_cast<std::int32_t>(next());
    if(!width) throw std::domain_error("native integer range divides by zero");
    return signedBits(std::uint32_t(lower)+std::uint32_t(number%width));
}
void registerConsoleBindings(lua_State* state,ConsoleHost& host) {
    ensureGlobalTable(state,"console",false);
    const struct {const char* name;ConsoleMethod method;} methods[]={
        {"isVisible",ConsoleMethod::Visible},{"show",ConsoleMethod::Show},{"hide",ConsoleMethod::Hide},
        {"puts",ConsoleMethod::Puts},{"command",ConsoleMethod::Command},{"add_history_command",ConsoleMethod::AddHistory},
        {"get_prev_command",ConsoleMethod::Previous},{"get_next_command",ConsoleMethod::Next}};
    for(const auto& method:methods) {
        lua_getglobal(state,"console");lua_pushstring(state,method.name);
        auto* binding=static_cast<ConsoleClosure*>(lua_newuserdata(state,sizeof(ConsoleClosure)));
        binding->host=&host;binding->method=method.method;lua_pushcclosure(state,consoleCallback,1);
        lua_settable(state,-3);lua_pop(state,1);
    }
}
void registerLocalizationBinding(lua_State* state,LocalizationHost& host) {
    setHostClosure(state,"dagor","getLocText",localizedText,&host);
}
void registerGameRandomBinding(lua_State* state,GameRandom& random) {
    setHostClosure(state,"game","random",randomCallback,&random);
}
} // namespace dagor::script
