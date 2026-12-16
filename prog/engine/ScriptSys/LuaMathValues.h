#pragma once
#include "LuaProperties.h"
#include <cstddef>

namespace dagor::script {
// Semantic allocation boundary, not the native IMemAlloc vtable. Returned
// blocks hold host C++ objects; request sizes intentionally follow that layout.
// The context must outlive every value allocated through it, including Lua GC.
struct MathValueAllocator {
    void* context = nullptr;
    void* (*allocate)(void*, std::size_t) = nullptr;
    void (*release)(void*, void*) = nullptr;
};

void registerMathBindings(lua_State*, MathValueAllocator = {}); // 0062413C / 0062E9F8
// Individual original entry adapters. Existing allocator binding is retained;
// absent allocator context uses the same default allocation provider as before.
void registerVector3Bindings(lua_State*); // 0062413C
void registerColorBindings(lua_State*); // 0062E9F8
void pushVector3(lua_State*, PropertyVector); // 00619784 -> 00615B14 -> 00615978
void pushColor(lua_State*, std::uint32_t); // 00616934 -> 00616898 -> 00615830
PropertyVector readVector3(lua_State*, int index); // 00616150 / 00616180
std::uint32_t readColor(lua_State*, int index); // 00616F24 / 00616F48

// Native constructor bodies, distinct from their stricter Lua `new` guards.
// Stack entry 1 is the implicit class argument. Vector components are read
// from -1,-2,-3, an original order that is also retained by the public binding.
PropertyVector vectorConstructorValue(lua_State*); // 006379F4
std::uint32_t colorConstructorValue(lua_State*); // 0062E008

class MathPropertyCodec final : public LuaPropertyCodec {
public:
    void pushVector(lua_State* state, PropertyVector value) override { pushVector3(state, value); }
    PropertyVector readVector(lua_State* state, int index) override { return readVector3(state, index); }
    void pushColor(lua_State* state, std::uint32_t value) override { dagor::script::pushColor(state, value); }
    std::uint32_t readColor(lua_State* state, int index) override { return dagor::script::readColor(state, index); }
};
}
