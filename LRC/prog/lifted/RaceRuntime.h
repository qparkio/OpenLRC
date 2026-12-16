#pragma once
#include "memory/Dlmalloc.h"
#include "ScriptSys/LuaExceptionTransport.h"
#include "recovery/foundation.h"
#include "recovery/foundation_datablock.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <direct.h>
#include <float.h>
#include <new>
#include <stdexcept>
#include <string>
#include <type_traits>

namespace lrc::game { struct NativeLoadedGroundMesh; }
extern "C" void raceGroundMeshElement();
extern "C" void raceGroundNormalizedTrace();
extern "C" lrc::game::NativeLoadedGroundMesh* __fastcall raceConstructMesh(lrc::game::NativeLoadedGroundMesh*);
extern "C" bool __fastcall raceReadMesh(lrc::game::NativeLoadedGroundMesh*, void*, void*);

namespace {
// Prefix of the 0x1c-byte script-facing block wrapper. Only the wrapper
// has the old layout. The parser owns a foundation::DataBlock. For methods
// with a stack argument the unused second fastcall register is EDX.
struct RaceBlockView {
    void** methods;
    const lrc::foundation::DataBlock* block;
};
int __fastcall raceChildCount(const RaceBlockView* view) {
    return view->block->BlockCount();
}
const char* __fastcall raceBlockName(const RaceBlockView* view) {
    return view->block->BlockName();
}
int __fastcall raceBlockNameId(const RaceBlockView* view) {
    const char* name = view->block->BlockName();
    return name ? view->block->FindName(name) : -1;
}
int __fastcall raceParamCount(const RaceBlockView* view) {
    return view->block->ParamCount();
}
const char* __fastcall raceParamName(const RaceBlockView* view, void*, int index) {
    return view->block->ParamName(index);
}
int __fastcall raceParamNameId(const RaceBlockView* view, void*, int index) {
    const char* name = view->block->ParamName(index);
    return name ? view->block->FindName(name) : -1;
}

using RaceDestructor = void (__thiscall*)(void*);

// The compiler's array destruction helper consumes four stack words.
void __stdcall raceDestroyArray(void* base, std::size_t stride, std::size_t count, RaceDestructor destroy) {
    auto* first = static_cast<unsigned char*>(base);
    while (count) destroy(first + --count * stride);
}

int __cdecl raceFloatSign(float x) { return std::signbit(x) ? 1 : 0; }
float __cdecl raceArcSine(float x) { return std::asin(x); }
float __cdecl raceArcCosine(float x) { return std::acos(x); }
float __cdecl raceSine(float x) { return std::sin(x); }
int __cdecl raceIsSpace(int c) { return std::isspace(c); }
int __cdecl raceIsAlnum(int c) { return std::isalnum(c); }
int __cdecl raceMakeDirectory(const char* path) { return _mkdir(path); }
char* __cdecl raceUppercase(char* text) { return _strupr(text); }

std::size_t __fastcall raceAllocationSize(const void* p) { return LegacyAllocationSize(p); }
unsigned __fastcall raceAllocationFlag(const void* p) { return LegacyAllocationFlag(p); }
void __fastcall raceSetAllocationFlag(void* p, int value) { SetLegacyAllocationFlag(p, value); }
void* __fastcall raceCreateSpace(std::size_t bytes) { return CreateLegacyMemorySpace(bytes); }
std::size_t __fastcall raceDestroySpace(void* space) { return DestroyLegacyMemorySpace(space); }
void* __fastcall raceSpaceAllocate(void* space, std::size_t bytes) {
    return AllocateLegacySpaceMemory(space, bytes);
}
void* __fastcall raceSpaceResize(void* space, void* p, std::size_t bytes) {
    return ReallocateLegacySpaceMemory(space, p, bytes);
}
void* __fastcall raceSpaceAlign(void* space, std::size_t alignment, std::size_t bytes) {
    return AllocateAlignedLegacySpaceMemory(space, alignment, bytes);
}

// Preserve the source exception categories without borrowing CRT metadata.
// The assembler supplies the object first and a category as its second argument.
enum RaceError : unsigned { Syntax = 1, Read, Lua, Write, Length, Range };
struct RaceLibraryError {
    const void* methods;
    char* message;
    int ownsMessage;
    unsigned reserved;
    union { char small[16]; const char* heap; } text;
    unsigned length, capacity;
};
static_assert(offsetof(RaceLibraryError, capacity) == 0x24);
const char* __fastcall raceLibraryMessage(RaceLibraryError* e) {
    return e->capacity < 16 ? e->text.small : e->text.heap;
}
void __fastcall raceLibraryDestroy(RaceLibraryError* e, void*, unsigned flags) {
    if (e->ownsMessage) std::free(e->message);
    if (e->capacity >= 16) ReleaseLegacyMemory(const_cast<char*>(e->text.heap));
    if (flags & 1) ReleaseLegacyMemory(e);
}
struct RaceErrorMethods {
    decltype(&raceLibraryDestroy) destroy;
    decltype(&raceLibraryMessage) what;
};
const RaceErrorMethods raceErrorMethods{raceLibraryDestroy, raceLibraryMessage};
RaceLibraryError* __fastcall raceBeginError(RaceLibraryError* e) {
    e->methods = &raceErrorMethods;
    e->message = nullptr;
    e->ownsMessage = 0;
    return e;
}
[[noreturn]] void __stdcall raceRaise(void* object, RaceError kind) {
    switch (kind) {
    case Syntax: throw lrc::foundation::StreamError("DataBlock syntax error");
    case Read: throw lrc::foundation::StreamError("Failed to read the input stream");
    case Write: throw lrc::foundation::StreamError("Failed to write the output stream");
    case Lua: throw *static_cast<LuaException*>(object);
    case Length: throw std::length_error(raceLibraryMessage(static_cast<RaceLibraryError*>(object)));
    case Range: throw std::out_of_range(raceLibraryMessage(static_cast<RaceLibraryError*>(object)));
    }
    std::terminate();
}
[[noreturn]] void __cdecl raceInvalidPosition() { throw std::out_of_range("invalid string position"); }
[[noreturn]] void __cdecl raceStringTooLong() { throw std::length_error("string too long"); }
void __cdecl raceStripWarning(const char* text) { std::fputs(text, stderr); }
[[noreturn]] void __cdecl raceStripAssertion(const char* test, const char* file, int line) {
    throw std::logic_error(std::string(file) + "(" + std::to_string(line) + ") " + test);
}
auto const raceCRT_atoi = &::atoi;
auto const raceCRT_statusfp = &::_statusfp;
auto const raceCRT_clearfp = &::_clearfp;
auto const raceCRT_controlfp = &::_controlfp;
auto const raceCRT_fprintf = &::fprintf;
auto const raceCRT_vsnprintf = &::_vsnprintf;
auto const raceCRT_strcoll = &::strcoll;
auto const raceCRT_strcspn = &::strcspn;
auto const raceCRT_strncat = &::strncat;
auto const raceCRT_strtok = &::strtok;
auto const raceCRT_itoa = &::_itoa;
auto const raceCRT_i64toa = &::_i64toa;
auto const raceCRT_ui64toa = &::_ui64toa;
auto const raceCRT_ecvt = &::_ecvt;
} // namespace
