#include "GameLuaRuntimeCore.h"
#include <cstring>
#include <stdexcept>

extern "C" {
#include "vendor/lua-5.0.2/include/lauxlib.h"
}

namespace dagor::script {
namespace {
using lrc::foundation::ContainerAllocator;
using lrc::foundation::RawStorage;
using lrc::foundation::AssignStringStorage;
using lrc::foundation::InsertRecords;

const char* text(const RawStorage& value) noexcept {
    return value.data && value.count > 0 ? reinterpret_cast<const char*>(value.data) : "";
}
// Local owning representation of the native inline String copies. Unlike
// assigning a C string, copying its Tab preserves count=0 and captures the
// source allocator. Failed allocation leaves an empty copy.
struct StringCopy {
    RawStorage storage;
    ContainerAllocator& allocator;
    explicit StringCopy(ContainerAllocator& value) : allocator(value) {}
    StringCopy(ContainerAllocator& value,const RawStorage& source) : allocator(value) {
        copyBytes(source.data,source.count);
    }
    ~StringCopy() { if(storage.data) allocator.release(allocator.context,storage.data); }
    StringCopy(const StringCopy&) = delete;
    StringCopy& operator=(const StringCopy&) = delete;
    const char* c_str() const noexcept { return text(storage); }
    void assign(const char* value) { AssignStringStorage(storage,allocator,value); }
    void copyBytes(const unsigned char* source,std::int32_t count) {
        if(!count) return;
        auto* next=static_cast<unsigned char*>(allocator.allocate(allocator.context,static_cast<std::uint32_t>(count)));
        const auto capacity=allocator.getSize(allocator.context,next);
        if(!next) return;
        if(storage.data) allocator.release(allocator.context,storage.data);
        storage.data=next;storage.count=count;storage.capacity=static_cast<std::int32_t>(capacity);
        std::memmove(next,source,static_cast<std::size_t>(count));
    }
    void appendString(const RawStorage& source) {
        if(!storage.count) { assign(nullptr);if(!storage.count) return; }
        const auto count=source.count > 0 ? source.count-1 : 0;
        InsertRecords(storage,allocator,storage.count-1,count,1,source.data,8);
    }
    void appendTerminator() {
        const unsigned char zero=0;
        if(storage.count+1 > storage.capacity) {
            const auto requested=static_cast<std::uint32_t>(((storage.count+8)/8)*8);
            auto* next=static_cast<unsigned char*>(allocator.reallocate(allocator.context,storage.data,requested));
            const auto capacity=allocator.getSize(allocator.context,next);
            if(!next) { InsertRecords(storage,allocator,storage.count,1,1,&zero,8);return; }
            storage.data=next;storage.capacity=static_cast<std::int32_t>(capacity);
        }
        storage.data[storage.count++]=zero;
    }
};
int loadChunk(GameLuaRuntime& runtime,lua_State* state,const char* filename,bool forceCrt) {
    return !forceCrt && runtime.reader.load
        ? runtime.reader.load(runtime.reader.context,state,filename) : luaL_loadfile(state,filename);
}
}

const char* GameLuaError::what() const noexcept {
    // 0061BBF0 reads/coerces the top Lua slot only for runtime/syntax errors.
    // Memory, error-handler and unknown statuses return literals directly.
    const bool readsStack=status_==LUA_ERRRUN || status_==LUA_ERRSYNTAX;
    return errorDescription(status_,readsStack && state_ ? lua_tostring(state_,-1) : nullptr);
}
GameLuaRuntime::GameLuaRuntime(ContainerAllocator*& strings,lrc::foundation::FormatWorkspace& formatting)
    :currentStrings_(strings),formatting_(formatting),prefixAllocator_(strings),directoryAllocator_(nullptr) {
    if(!strings) throw std::invalid_argument("GameLuaRuntime requires the current String allocator");
    AssignStringStorage(prefix_,*prefixAllocator_,"scripts/LuaSys/");
    // Native startup captures the current allocator again after prefix creation.
    directoryAllocator_=currentStrings_;
    AssignStringStorage(directory_,*directoryAllocator_,"");
}
GameLuaRuntime::~GameLuaRuntime() {
    if(directory_.data) directoryAllocator_->release(directoryAllocator_->context,directory_.data);
    if(prefix_.data) prefixAllocator_->release(prefixAllocator_->context,prefix_.data);
}
void GameLuaRuntime::setFallbackPrefix(const char* value) { AssignStringStorage(prefix_,*prefixAllocator_,value); }
void GameLuaRuntime::setCurrentDirectory(const char* value) { AssignStringStorage(directory_,*directoryAllocator_,value); }
const char* GameLuaRuntime::fallbackPrefix() const noexcept { return text(prefix_); }
const char* GameLuaRuntime::currentDirectory() const noexcept { return text(directory_); }

void inspectGameLuaStack(GameLuaRuntime& runtime,lua_State* state) {
    using namespace lrc::foundation;
    StringBuffer description(*runtime.currentStrings_);
    description.Assign("Error in C++ program occuried while executing script.\nSee C++ error report in 'debug' or 'except' file.\nLUA Stack:\n");
    lua_Debug frame;
    for(int depth=0;lua_getstack(state,depth,&frame);++depth) {
        lua_getinfo(state,"Sln",&frame);
        if(!std::strcmp(frame.what,"C")) description.Append("  C++ function\n");
        else if(!std::strcmp(frame.what,"main"))
            StringAppendPrintf(description,runtime.formatting_,1024,"  main function (%s line: %d)\n",frame.source,frame.currentline);
        else StringAppendPrintf(description,runtime.formatting_,1024,
            "  %s %s function '%s' (%s line: %d, defined at:%d)\n",
            frame.namewhat,frame.what,frame.name,frame.source,frame.currentline,frame.linedefined);
    }
    // 00619DC3..00619DFD destroys this temporary without writing it to a log.
}

void detail::raiseGameLuaErrorCore(GameLuaRuntime& runtime,lua_State* state,const char* format,const char* message) {
    {
        // 0061499C's helper 0061A4A8 formats a separate discarded String first.
        lrc::foundation::StringBuffer diagnostic(*runtime.currentStrings_);
        lrc::foundation::StringPrintf(diagnostic,runtime.formatting_,200,format,message);
    }
    luaL_where(state,1);
    lua_pushfstring(state,format,message);
    lua_concat(state,2);
    // Calling upstream lua_error here without a protected Lua frame would call
    // panic and exit. The installed 0061AAEC instead throws {state,LUA_ERRRUN}.
    throw GameLuaError(state,LUA_ERRRUN);
}

bool detail::loadGameLuaFileCore(GameLuaRuntime& runtime,lua_State* state,const char* filename,GameLuaFileMode mode) {
    if(!state) return false;
    StringCopy resolved(*runtime.currentStrings_);
    if(filename) resolved.assign(filename); // a null argument starts as count=0
    try {
        const bool forceCrt=mode==GameLuaFileMode::ResolvedCrt;
        int status=loadChunk(runtime,state,resolved.c_str(),forceCrt);
        if(status==LUA_ERRFILE && !forceCrt) {
            lua_pop(state,1);
            {
                StringCopy originalName(*runtime.currentStrings_);
                if(filename) originalName.assign(filename); // original pointer is read again
                StringCopy combined(*runtime.prefixAllocator_,runtime.prefix_);
                combined.appendString(originalName.storage);
                resolved.assign(combined.c_str());
            }
            status=loadChunk(runtime,state,resolved.c_str(),false);
            if(status && status!=LUA_ERRFILE && runtime.observer_) runtime.observer_->failed(state,resolved.c_str());
        } else if(status && runtime.observer_) runtime.observer_->failed(state,resolved.c_str());
        if(status) raiseGameLuaErrorCore(runtime,state,"LUA load file: %s\n",lua_tostring(state,-1));
        if(runtime.observer_) runtime.observer_->loaded(state,resolved.c_str());

        StringCopy previous(*runtime.directoryAllocator_,runtime.directory_);
        std::int32_t slash=resolved.storage.count-1;
        for(;slash>=0;--slash) if(resolved.storage.data[slash]=='/') break;
        if(slash>=0) {
            StringCopy directory(*runtime.currentStrings_);
            {
                StringCopy prefix(*runtime.currentStrings_);
                prefix.copyBytes(resolved.storage.data,slash+1);
                prefix.appendTerminator();
                directory.copyBytes(prefix.storage.data,prefix.storage.count);
            }
            runtime.setCurrentDirectory(directory.c_str());
        } else {
            StringCopy directory(*runtime.currentStrings_);
            directory.assign("/");
            runtime.setCurrentDirectory(directory.c_str());
        }
        status=lua_pcall(state,0,LUA_MULTRET,0);
        if(status) raiseGameLuaErrorCore(runtime,state,"LUA execute: %s\n",lua_tostring(state,-1));
        runtime.setCurrentDirectory(previous.c_str());
        lua_settop(state,0);
        return true;
    } catch(...) {
        inspectGameLuaStack(runtime,state);
        throw;
    }
}

lua_State* detail::createGameLuaStateCore(GameLuaRuntime& runtime,const GameLuaRegistrars& registrars,
    void (*attach)(lua_State*,void*),void* context) {
    if(!registrars.panic || !registrars.debug || !registrars.system || !registrars.gui)
        throw std::invalid_argument("Game Lua requires explicit panic/debug/system/GUI registrars");
    lua_State* state=lua_open();
    if(!state) return nullptr;
    if(attach) {
        try { attach(state,context); }
        catch(...) { closeGameLuaState(state);throw; }
    }
    lua_atpanic(state,registrars.panic);
    openStandardLibraries(state);
    registerGlobal(state,"__registerDebugFunctions",registrars.debug);
    registerGlobal(state,"__registerSystemFunctions",registrars.system);
    registerGlobal(state,"__registerGUIFunctions",registrars.gui);
    if(!loadGameLuaFileCore(runtime,state,"common.lua",GameLuaFileMode::SearchWithFallback)) {
        closeGameLuaState(state);return nullptr;
    }
    return state;
}
void closeGameLuaState(lua_State* state) { lua_close(state); }

} // namespace dagor::script
