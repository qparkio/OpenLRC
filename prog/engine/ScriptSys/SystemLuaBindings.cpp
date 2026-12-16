#include "SystemLuaBindings.h"
#include "GameLuaRuntimeCore.h"
#include "LuaMathValues.h"
#include "../recovery/foundation_string_concat.h"
#include "../recovery/resource_paths.h"
#include <cstring>
#include <stdexcept>

namespace dagor::script {
namespace {
using lrc::foundation::ContainerAllocator;
using lrc::foundation::RawStorage;
const char* text(const RawStorage& s) {
    return s.data && s.count>0?reinterpret_cast<const char*>(s.data):"";
}
struct InlineString {
    RawStorage storage;
    ContainerAllocator& allocator;
    explicit InlineString(ContainerAllocator& a):allocator(a){}
    InlineString(ContainerAllocator& a,RawStorage owned):storage(owned),allocator(a){}
    ~InlineString(){if(storage.data)allocator.release(allocator.context,storage.data);}
    InlineString(const InlineString&)=delete;
    InlineString& operator=(const InlineString&)=delete;
    const char* c_str() const{return text(storage);}
    void assign(const char* s){lrc::foundation::AssignStringStorage(storage,allocator,s);}
    void copy(const RawStorage& s){
        if(!s.count)return;
        auto* next=static_cast<unsigned char*>(allocator.allocate(allocator.context,s.count));
        const auto size=allocator.getSize(allocator.context,next);
        if(next){storage={static_cast<std::int32_t>(size),s.count,next};std::memmove(next,s.data,s.count);}
    }
};
char contextKey;
SystemLuaContext& context(lua_State* state){
    lua_pushlightuserdata(state,&contextKey);lua_rawget(state,LUA_REGISTRYINDEX);
    auto* result=static_cast<SystemLuaContext*>(lua_touserdata(state,-1));lua_pop(state,1);
    if(!result)throw std::logic_error("SystemLuaContext must be bound before system callbacks");
    return *result;
}
int include(lua_State* state){
    // Translate the loader's host error into the VM's state-tagged exception
    // after the loader's temporary strings have been destroyed.
    try {auto& host=context(state);return includeGameLuaFile(host.runtime,host.files,state);}
    catch(const GameLuaError& error){if(error.state()!=state)throw;}
    return lua_error(state);
}
int localized(lua_State* state){
    auto& host=context(state);const char* key=lua_tostring(state,-1);
    lua_pushstring(state,host.localization.getLocalizedText(key));return 1;
}
int show(lua_State* state){context(state).console.show();return 0;}
int hide(lua_State* state){context(state).console.hide();return 0;}
int visible(lua_State* state){lua_pushboolean(state,context(state).console.isVisible());return 1;}
int puts(lua_State* state){const char* s=lua_tostring(state,-1);context(state).console.puts(s);return 0;}
int command(lua_State* state){const char* s=lua_tostring(state,-1);context(state).console.command(s);return 0;}
int addHistory(lua_State* state){const char* s=lua_tostring(state,-1);context(state).console.addHistoryCommand(s);return 0;}
int previous(lua_State* state){const char* s=context(state).console.previousCommand();lua_pushstring(state,s?s:"");return 1;}
int next(lua_State* state){const char* s=context(state).console.nextCommand();lua_pushstring(state,s?s:"");return 1;}
int random(lua_State* state){
    const auto count=static_cast<std::size_t>(lua_gettop(state));
    double arguments[2]{};
    if(count)arguments[0]=lua_tonumber(state,1);
    if(count>=2)arguments[1]=lua_tonumber(state,2);
    lua_pushnumber(state,context(state).random.generate(arguments,count));return 1;
}
}
void bindSystemLuaContext(lua_State* state,SystemLuaContext& host){
    lua_pushlightuserdata(state,&contextKey);lua_pushlightuserdata(state,&host);lua_rawset(state,LUA_REGISTRYINDEX);
}
int registerSystemLuaBindings(lua_State* state){
    ensureGlobalTable(state,"dagor",false);
    registerTableFunction(state,"dagor","include",include);
    registerTableFunction(state,"dagor","getLocText",localized);
    ensureGlobalTable(state,"console",false);
    const char* names[]={"isVisible","show","hide","puts","command","add_history_command","get_prev_command","get_next_command"};
    const lua_CFunction functions[]={visible,show,hide,puts,command,addHistory,previous,next};
    for(int i=0;i!=8;++i)registerTableFunction(state,"console",names[i],functions[i]);
    ensureGlobalTable(state,"game",false);
    registerTableFunction(state,"game","random",random);
    registerVector3Bindings(state);
    registerColorBindings(state);
    return 0;
}
int includeGameLuaFile(GameLuaRuntime& runtime,lrc::foundation::FileSystemRegistry& files,lua_State* state){
    if(lua_gettop(state)!=1)return 0;
    const char* argument=lua_tostring(state,1);
    InlineString name(*runtime.currentStrings_);
    if(argument)name.assign(argument);
    // Native copies to a 512-byte stack buffer before Normalize. Its overflow
    // domain is not reconstructed as a new host memory corruption behavior.
    const auto normalized=lrc::foundation::paths::Normalize(name.c_str());
    name.assign(normalized.c_str());
    InlineString selected(*runtime.currentStrings_);selected.copy(name.storage);
    // Four lazy candidates, in native order: name; directory+name;
    // prefix+name; prefix+directory+name. Stop at the first VFS-visible path.
    bool found=false;
    for(int candidate=0;candidate!=4;++candidate){
        if(candidate==1){
            InlineString joined(*runtime.directoryAllocator_,lrc::foundation::ConcatenateStrings(runtime.directory_,name.storage,*runtime.directoryAllocator_));
            selected.assign(joined.c_str());
        } else if(candidate==2){
            InlineString joined(*runtime.prefixAllocator_,lrc::foundation::ConcatenateStrings(runtime.prefix_,name.storage,*runtime.prefixAllocator_));
            selected.assign(joined.c_str());
        } else if(candidate==3){
            InlineString first(*runtime.prefixAllocator_,lrc::foundation::ConcatenateStrings(runtime.prefix_,runtime.directory_,*runtime.prefixAllocator_));
            InlineString second(first.allocator,lrc::foundation::ConcatenateStrings(first.storage,name.storage,first.allocator));
            selected.assign(second.c_str());
        }
        auto* handle=files.Open(selected.c_str(),0x11);
        if(!handle)continue;
        files.Close(handle);
        found=true;
        break;
    }
    if(!found){
        lrc::foundation::StringBuffer error(*runtime.currentStrings_);
        lrc::foundation::StringPrintf(error,runtime.formatting_,512,"cannot load file '%s'",name.c_str());
        lua_pushstring(state,error.CStr());
        throw GameLuaError(state,LUA_ERRRUN);
    }
    // VFS only selects the path. Read it through standard Lua CRT loading;
    // no prefix retry or host reader may select a different file afterwards.
    detail::loadGameLuaFileCore(runtime,state,selected.c_str(),detail::GameLuaFileMode::ResolvedCrt);
    return 0;
}
}
