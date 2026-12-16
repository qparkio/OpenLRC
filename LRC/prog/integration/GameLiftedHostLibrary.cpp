// Host stand-ins for the original static-CRT entry points reached by lifted original code
// (tools/lift). Each keeps the original cdecl ABI of the function it replaces.
#include "GameState.h"
#include "GameDeferredActions.h"
#include "ScriptSys/LuaMathValues.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <sys/stat.h>

extern "C" {
//The lifted pause callbacks enqueue native actions into the same frame queue.
//Their deleting slot keeps thiscall's ECX plus one stack argument (RET4).
void __fastcall lrcHost_00521c6c(lrc::game::NativeDeferredAction* action,void*,std::uint32_t flags) {
    lrc::game::GameDeferredActionBaseMethods().destroy(action,flags);
}
//00616934 receives Lua in ECX and a packed Color word's address in EDX.
//The vendor math owner keeps its object beside the userdata, so a native
//Color-wrapper vtable must never be installed in that semantic allocation.
void __fastcall lrcHost_00616934(lua_State* state,const std::uint32_t* color) {
    dagor::script::pushColor(state,*color);
}
int __cdecl lrcHost_007bf0c5(const char* filename, struct _stat32* result) {
    //MSVC6 _stat writes the same36-byte x86 record, with32-bit file times.
    static_assert(sizeof(*result)==0x24);
    using StatRecord=struct _stat32;
    static_assert(offsetof(StatRecord,st_mtime)==0x1c);
    return ::_stat32(filename,result);
}
// MSVC6 EH vector-constructor iterator. Native callbacks receive each element
// in ECX; failure destroys only the already completed elements, in reverse.
void __stdcall lrcHost_007bebc9(void* storage, std::int32_t stride, std::int32_t count,
    void (__thiscall* construct)(void*), void (__thiscall* destroy)(void*)) {
    auto* first = static_cast<unsigned char*>(storage);
    std::int32_t completed = 0;
    try {
        for (; completed < count; ++completed) construct(first + completed * stride);
    } catch (...) {
        while (completed > 0) destroy(first + --completed * stride);
        throw;
    }
}
double __cdecl lrcHost_007abd40(double value) { return std::tan(value); } // TanDouble dispatch
double __cdecl lrcHost_007abd90(double value) { return std::cos(value); } // CosDouble dispatch
double __cdecl lrcHost_007abde0(double base, double exponent) { return std::pow(base, exponent); } // PowDouble dispatch
double __cdecl lrcHost_007abca0(double value) { return std::asin(value); } //MathCpuDispatch AsinDouble, not AcosDouble
const char* __cdecl lrcHost_007bec30(const char* text,const char* pattern) {
    return std::strstr(text,pattern);
}
char* __cdecl lrcHost_008a24be(char* text) { return ::_strlwr(text); }
float __cdecl lrcHost_007abcc8(float x) { return std::atan(x); }              // fdlibm atanf, result in ST0
int __cdecl lrcHost_007be1aa() { return std::rand(); }                          // CRT rand
void* __cdecl lrcHost_007bed9d(const char* name, const char* mode) { return std::fopen(name, mode); }
int __cdecl lrcHost_007beecc(const char* text, void* file) { return std::fputs(text, static_cast<std::FILE*>(file)); }
int __cdecl lrcHost_007bedfc(void* file) { return std::fclose(static_cast<std::FILE*>(file)); }
// Allocator accessors 007a7e2c/38/44/50/5c: the original lazily initializes its memory managers; here the
// foundation bridge owns them and mirrors the pointers into the original data cells.
void* __cdecl lrcHost_007a7e2c() { return raceEditor.get<void*, 0x4428>(); }
void* __cdecl lrcHost_007a7e38() { return raceEditor.get<void*, 0x442c>(); }
void* __cdecl lrcHost_007a7e44() { return raceEditor.get<void*, 0x4430>(); }
void* __cdecl lrcHost_007a7e50() { return raceEditor.get<void*, 0x4434>(); }
void* __cdecl lrcHost_007a7e5c() { return raceEditor.get<void*, 0x443c>(); }
// 007a7e68 returns the allocator in 009b6a40 (used by the lifted Lua core for its allocation callbacks). Any
// consistent allocator serves: every allocation and free goes through this same accessor.
void* __cdecl lrcHost_007a7e68() { return raceEditor.get<void*, 0x4428>(); }
int __cdecl lrcHost_007cffe8(const void* a, const void* b, std::size_t count) { return std::memcmp(a, b, count); } // CRT memcmp
int __cdecl lrcHost_007be280(void*) { return 0; } // atexit: destructor registration of lifted static initializers is ignored (host owns shutdown)
}

// ---- Original Lua API (0061xxxx) -> vendored Lua VM ---------------------------------------------------------
// The original Lua build passes lua_State in ECX (second argument in EDX, further ones on the stack, callee pops).
// Lifted code must drive the single Lua VM of this process, so these thunks convert those register calls to the
// cdecl vendor API instead of executing a second copy of the original VM.
extern "C" {
#include "ScriptSys/vendor/lua-5.0.2/include/lua.h"
#include "ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}
//00613844 is lua_call: ECX=state, EDX=nargs, nresults on the stack, RET4.
//Calling the lifted VM core on a vendor-owned state mixes its allocator/GC
//ownership with the original VM and hangs during race-results publication.
extern "C" void __fastcall lrcHost_00613844(lua_State* state,int nargs,int nresults) {
    lua_call(state,nargs,nresults);
}
#include <windows.h>
#include <map>
namespace {
// Original Lua C functions receive lua_State in ECX; the vendored VM pushes it on the stack. Every function
// registered through the thunked lua_pushcclosure gets a stub that also loads ECX (the stack stays untouched, so
// cdecl restored functions keep working through the same stub).
void* luaStubFor(void* function) {
    static std::map<void*, void*> stubs;
    static unsigned char* page = nullptr;
    static std::size_t used = 0;
    if (const auto found = stubs.find(function); found != stubs.end()) return found->second;
    if (!page || used + 16 > 4096) {
        page = static_cast<unsigned char*>(::VirtualAlloc(nullptr, 4096, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
        used = 0;
    }
    unsigned char* stub = page + used; used += 16;
    stub[0] = 0x8B; stub[1] = 0x4C; stub[2] = 0x24; stub[3] = 0x04;                 // mov ecx, [esp+4]
    stub[4] = 0xE9;                                                                  // jmp function
    *reinterpret_cast<std::int32_t*>(stub + 5) = static_cast<std::int32_t>(
        reinterpret_cast<std::intptr_t>(function) - reinterpret_cast<std::intptr_t>(stub + 9));
    stubs[function] = stub;
    return stub;
}
}
extern "C" void* __cdecl lrcLuaStub(void* function) { return luaStubFor(function); }
extern "C" {
#define LRC_LUA_THUNK1(addr, api) \
    __declspec(naked) void lrcHost_##addr() { __asm { push ecx } __asm { call api } __asm { add esp, 4 } __asm { ret } }
#define LRC_LUA_THUNK2(addr, api) \
    __declspec(naked) void lrcHost_##addr() { __asm { push edx } __asm { push ecx } __asm { call api } __asm { add esp, 8 } __asm { ret } }
LRC_LUA_THUNK1(00612f00, lua_gettop)
LRC_LUA_THUNK2(00612f0c, lua_settop)
LRC_LUA_THUNK2(006130c8, lua_pushvalue)
LRC_LUA_THUNK2(006133e4, lua_pushstring)
LRC_LUA_THUNK1(0061345c, lua_pushnil)
LRC_LUA_THUNK2(00613578, lua_pushlightuserdata)
LRC_LUA_THUNK2(00613590, lua_gettable)
LRC_LUA_THUNK2(006135c4, lua_rawget)
LRC_LUA_THUNK1(0061362c, lua_newtable)
LRC_LUA_THUNK2(006136fc, lua_settable)
LRC_LUA_THUNK2(00613728, lua_rawset)
LRC_LUA_THUNK2(006137a0, lua_setmetatable)
LRC_LUA_THUNK2(00613948, lua_next) // luaH_next on the key at the stack top; returns 0/1
LRC_LUA_THUNK2(00613c1c, luaL_newmetatable)
LRC_LUA_THUNK2(00613cac, luaL_getmetatable)
// 00613418 lua_pushlstring(L=ECX, s=EDX, length on the stack, RET 4)
__declspec(naked) void lrcHost_00613418() {
    __asm { push dword ptr [esp + 4] }
    __asm { push edx }
    __asm { push ecx }
    __asm { call lua_pushlstring }
    __asm { add esp, 12 }
    __asm { ret 4 }
}
// 006134c4 lua_pushcclosure(L=ECX, function=EDX, count on the stack, RET 4); the function is wrapped for the ECX ABI
__declspec(naked) void lrcHost_006134c4() {
    __asm { push ecx }
    __asm { push edx }
    __asm { call lrcLuaStub }
    __asm { add esp, 4 }
    __asm { pop ecx }
    __asm { push dword ptr [esp + 4] }
    __asm { push eax }
    __asm { push ecx }
    __asm { call lua_pushcclosure }
    __asm { add esp, 12 }
    __asm { ret 4 }
}
#undef LRC_LUA_THUNK1
#undef LRC_LUA_THUNK2
// 0085ff74 registers the Lua class "PropertiesAccess" (L=ECX, no stack arguments). The restored
// dagor::script::registerPropertyBindings already owns that metatable (restored __index/__newindex/__eq); the
// original copy would replace it with the lifted original functions and their uninitialised descriptor tables.
__declspec(naked) void lrcHost_0085ff74() { __asm { ret } }
}
#include "GameLiftedHostLibrary.lifted_thunks.inc"
