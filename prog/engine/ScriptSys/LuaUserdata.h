#pragma once
struct lua_State;
namespace lrc::foundation {struct ContainerAllocator;}
namespace dagor::script {
// Generated 664-byte getCast family, including 0061A5BC, 00708020, 008028C0.
// Returns the userdata storage, not the object pointer stored inside it.
void* findUserdata(lua_State*, int index, const char* typeName);
// Exact engine String lifetime/allocation profile, including empty initial
// allocation and OOM retention. The current allocator slot is read after Lua
// table access and again for each recursive parent. The three-argument form is
// a host-allocation adapter over the same traversal.
void* findUserdata(lua_State*, int index, const char* typeName,
    lrc::foundation::ContainerAllocator*& currentStrings);
// Generated outer binding check: exact expected class, then the object's actual
// __name and that class's __parent chain. Native nil is a null object argument.
void* objectUserdata(lua_State*, int index, const char* expected);
}
