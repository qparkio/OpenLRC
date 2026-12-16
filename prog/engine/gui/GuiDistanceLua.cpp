#include "GuiDistanceLua.h"
#include "GuiTextArithmetic.h"
#include "../ScriptSys/LuaUserdata.h"
#include "../ScriptSys/LuaObjectBinding.h"
#include <cstring>
#include <new>
#include <stdexcept>
#include <string>
#include <vector>

extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
#include "../ScriptSys/vendor/lua-5.0.2/src/lobject.h"
}

namespace lrc::gui {
namespace {
using foundation::StringBuffer;
using dagor::script::PropertyAccess;
using dagor::script::PropertyType;
char contextKey;
constexpr const char* ClassName = "GuiDistance";
constexpr dagor::script::LuaObjectBinding Binding(ClassName, true);

GuiDistanceLuaContext& Context(lua_State* state) {
    lua_pushlightuserdata(state, &contextKey);
    lua_rawget(state, LUA_REGISTRYINDEX);
    auto* host = static_cast<GuiDistanceLuaContext*>(lua_touserdata(state, -1));
    lua_pop(state, 1);
    if (!host) throw std::logic_error("GuiDistanceLuaContext must be bound before callbacks");
    return *host;
}
void PushClassText(lua_State* state) {
    StringBuffer name(*Context(state).strings);
    name.Assign(ClassName);
    lua_pushstring(state, name.CStr());
}
void GetClassMetatable(lua_State* state) {
    PushClassText(state);
    lua_rawget(state, LUA_REGISTRYINDEX);
}
bool IsDistanceFamily(lua_State* state,const char* actual,foundation::ContainerAllocator*& strings){
    std::vector<std::string> visited;
    StringBuffer current(*strings);current.Assign(actual);
    while(current.Length()){
        if(std::strcmp(current.CStr(),ClassName)==0)return true;
        for(const auto& name:visited)if(name==current.CStr())return false;
        visited.emplace_back(current.CStr());
        luaL_getmetatable(state,current.CStr());
        if(!lua_istable(state,-1)){lua_pop(state,1);return false;}
        lua_pushliteral(state,"__parent");lua_gettable(state,-2);
        // Capture the live String allocator AFTER Lua table access.
        StringBuffer parent(*strings);
        parent.Assign(lua_type(state,-1)==LUA_TSTRING?lua_tostring(state,-1):"");
        lua_pop(state,2);current.Assign(parent.CStr());
    }
    return false;
}
bool HasDistancePayload(lua_State* state,int index){
    if(lua_type(state,index)!=LUA_TUSERDATA)return false;
    const auto* payload=lua_touserdata(state,index);
    if(!payload)return false;
    // Lua5.0.2 has no public userdata-length API. This is the bundled VM's
    // genuine Udata allocation header, not a native GUI object layout claim.
    const auto* header=static_cast<const Udata*>(payload)-1;
    return header->uv.len>=sizeof(WidgetGeometryExpression*);
}
WidgetGeometryExpression** Storage(lua_State* state, int index, bool required) {
    // Native generated outer check accepts nil and checks actual-name ancestry
    // after an exact miss. Reuse the allocator-aware shared parent traversal.
    if (lua_isnil(state, index)) return nullptr;
    auto& host = Context(state);
    void* storage;
    {
        StringBuffer expected(*host.strings);
        expected.Assign(ClassName);
        storage = luaL_checkudata(state, index, expected.CStr());
    }
    if (!storage && lua_getmetatable(state, index)) {
        lua_pushliteral(state, "__name"); lua_gettable(state, -2);
        StringBuffer name(*host.strings);
        name.Assign("");
        if (!lua_isnil(state, -1)) name.Assign(lua_tostring(state, -1));
        lua_pop(state, 2);
        if (name.Length() && IsDistanceFamily(state,name.CStr(),host.strings))
            storage = dagor::script::findUserdata(state, index, name.CStr(), host.strings);
    }
    if(storage && !HasDistancePayload(state,index)) storage=nullptr;
    if (!storage && required) {
        // Release allocator-backed temporaries before Lua's longjmp boundary.
        // The stable class literal gives the same expected-family diagnostic.
        luaL_typerror(state, index, ClassName);
    }
    return static_cast<WidgetGeometryExpression**>(storage);
}

class DistanceProperties final : public foundation::DObject, public PropertyAccess {
public:
    DistanceProperties(GuiDistanceLuaContext& host, WidgetGeometryExpression& expression)
        : DObject(host.descriptors), host_(host), expression_(expression) {}
    const char* ClassName() const override { return "PropertiesAccess"; }
    int count() const override { return 7; } // 005DF0AC
    PropertyType type(int index) const override { // 005DF0B4
        return index >= 0 && index < 7 ? PropertyType::Real : PropertyType::Missing;
    }
    const char* name(int index) const override { // 005DF0D0
        return index >= 0 && index < 7 ? GuiDistanceFields[index].name : nullptr;
    }
    float getReal(int index) const override { // 005DF134
        return index >= 0 && index < 7 ? expression_.*GuiDistanceFields[index].member : 0.0f;
    }
    bool setReal(int index, float value) override { // 005DF1A4
        if (index < 0 || index >= 7) return false;
        expression_.*GuiDistanceFields[index].member = value;
        return true;
    }
protected:
    void DeleteThis() override {
        auto* host = &host_;
        this->~DistanceProperties();
        host->globalDelete(host->deleteContext, this);
    }
private:
    GuiDistanceLuaContext& host_;
    WidgetGeometryExpression& expression_; // borrowed native descriptor owner
};
DistanceProperties* CachedProperties(WidgetGeometryExpression& value) {
    DistanceProperties* result;
    static_assert(sizeof(result) == 4, "GuiDistance requires the Win32 host");
    std::memcpy(&result, value.opaque20.data(), sizeof(result));
    return result;
}
void StoreProperties(WidgetGeometryExpression& value, DistanceProperties* pointer) {
    std::memcpy(value.opaque20.data(), &pointer, sizeof(pointer));
}
DistanceProperties* Properties(lua_State* state, WidgetGeometryExpression& value) { // 005D4A38
    if (auto* previous = CachedProperties(value)) return previous;
    auto& host = Context(state);
    void* memory = host.objects->allocate(host.objects->context, static_cast<std::uint32_t>(sizeof(DistanceProperties)));
    if (!memory) return nullptr;
    DistanceProperties* result;
    try { result = new(memory) DistanceProperties(host, value); }
    catch (...) { host.globalDelete(host.deleteContext, memory); throw; }
    // Original temporary AddRef -> destination store/AddRef -> temporary Release.
    result->AddRef(); StoreProperties(value, result); result->AddRef(); result->Release();
    return result;
}
void DestroyExpression(GuiDistanceLuaContext& host, WidgetGeometryExpression* value) { // 00859C10
    auto* previous = CachedProperties(*value);
    StoreProperties(*value, nullptr);
    try { if (previous) previous->Release(); }
    catch (...) { host.globalDelete(host.deleteContext, value); throw; }
    value->~WidgetGeometryExpression();
    host.globalDelete(host.deleteContext, value);
}
struct ExpressionGuard {
    GuiDistanceLuaContext& host;
    WidgetGeometryExpression* pointer;
    ~ExpressionGuard() noexcept(false) { if (pointer) DestroyExpression(host, pointer); }
};
WidgetGeometryExpression* AllocateExpression(lua_State* state) {
    auto& host = Context(state);
    void* memory = host.objects->allocate(host.objects->context, 40);
    if (!memory) return nullptr;
    auto* value = new(memory) WidgetGeometryExpression;
    value->opaque00 = 0x009e7ac0; // evidence marker, never invoked as a host vtable
    StoreProperties(*value, nullptr);
    // Native trailing padding +25..27 is not initialized or copied.
    return value;
}
void Wrap(lua_State* state, WidgetGeometryExpression* value, std::uint8_t flag) {
    if (!value) { lua_pushnil(state); return; }
    auto** storage = static_cast<WidgetGeometryExpression**>(lua_newuserdata(state, sizeof(value)));
    *storage = value;
    GetClassMetatable(state); lua_setmetatable(state, -2);
    value->opaque20[4] = flag;
}
int New(lua_State* state) { // 00816D04 -> 005D4B38
    lua_remove(state, 1); // implicit class, no pre-removal arity guard
    auto& host = Context(state);
    ExpressionGuard guard{host, AllocateExpression(state)};
    if (!guard.pointer) {
        // Native pushes nil then dereferences null+24. Safe host OOM boundary.
        lua_pushnil(state); return 1;
    }
    for (const auto& field : GuiDistanceFields) guard.pointer->*field.member = 0.0f;
    const int count = lua_gettop(state);
    if (count == 1) {
        if (lua_type(state, 1) != LUA_TTABLE)
            return luaL_error(state, "expected table in GuiDistance constructor");
        constexpr int order[] = {0, 5, 6, 1, 2, 3, 4};
        for (int index : order) {
            lua_pushstring(state, GuiDistanceFields[index].name); lua_gettable(state, 1);
            if (lua_isnumber(state, -1))
                guard.pointer->*GuiDistanceFields[index].member = static_cast<float>(lua_tonumber(state, -1));
            lua_pop(state, 1);
        }
    } else if (count != 0) {
        return luaL_error(state, "expected single table or no arguments in GuiDistance constructor");
    }
    Wrap(state, guard.pointer, 1);
    guard.pointer = nullptr;
    return 1;
}
int Delete(lua_State* state, bool gc) { // 00816EBC / 00816EF4
    auto** storage = static_cast<WidgetGeometryExpression**>(lua_touserdata(state, 1));
    if (!storage) return luaL_typerror(state, 1, ClassName); // native invalid storage dereference
    auto* pointer = *storage; *storage = nullptr;
    if (!gc) lua_remove(state, 1);
    if (pointer) DestroyExpression(Context(state), pointer);
    return 0;
}
int DeleteMethod(lua_State* state) { return Delete(state, false); }
int GarbageCollect(lua_State* state) { return Delete(state, true); }
int Equal(lua_State* state) { // shared 00615ABC
    auto** left = static_cast<WidgetGeometryExpression**>(lua_touserdata(state, 1));
    auto** right = static_cast<WidgetGeometryExpression**>(lua_touserdata(state, 2));
    lua_pushboolean(state, left == right || (left && right && *left == *right));
    return 1;
}
int ToString(lua_State* state) { // 00816F14: live values really stringify as empty
    auto** storage = static_cast<WidgetGeometryExpression**>(lua_touserdata(state, 1));
    StringBuffer text(*Context(state).strings);
    text.Assign(storage && *storage ? "" : "<GuiDistance (NULL)>");
    lua_pushstring(state, text.CStr());
    return 1;
}
int Index(lua_State* state) { // 00817208
    auto* value = readGuiDistanceLua(state, 1);
    lua_remove(state, 1);
    if (!value) return luaL_error(state, "null GuiDistance"); // native invalid dereference
    auto* properties = Properties(state, *value);
    if (!properties) return luaL_error(state, "GuiDistance descriptor allocation failed");
    return Binding.dispatch(state, *properties, nullptr, false);
}
int NewIndex(lua_State* state) { // 00817DB8
    auto* value = readGuiDistanceLua(state, 1);
    lua_remove(state, 1);
    if (!value) return luaL_error(state, "null GuiDistance");
    if (auto* properties = Properties(state, *value))
        return Binding.dispatch(state, *properties, nullptr, true);
    const char* key = lua_tostring(state, 1);
    return luaL_error(state, "can't set '%s' in class '%s'!", key ? key : "", ClassName);
}
enum class Operation { Add, Subtract, Multiply, Negate };
// GuiTextArithmetic::Load accepts float only. Scalar #2 is a Lua double:
// preserve the original FLD64 before using the shared Extended arithmetic.
__declspec(noinline) text_arithmetic::Extended LoadScalar(double value) {
    text_arithmetic::Extended result;
    __asm fld value
    __asm fstp tbyte ptr result
    return result;
}
__declspec(noinline) float NegateCoefficient(float value) {
    float result;
    __asm fld value
    __asm fchs
    __asm fstp result
    return result;
}
template<Operation operation> int Arithmetic(lua_State* state) {
    auto* left = readGuiDistanceLua(state, 1);
    WidgetGeometryExpression* right = nullptr;
    double scalar = 0;
    bool scalarRight = false;
    if constexpr (operation == Operation::Add || operation == Operation::Subtract) {
        right = readGuiDistanceLua(state, 2); // both arguments checked even if left is nil
        if (!left || !right) return 0;
    } else {
        if (!left) return 0;
        if constexpr (operation == Operation::Multiply) {
            auto** storage = Storage(state, 2, false);
            right = storage ? *storage : nullptr;
            if (!right) {
                if (!lua_isnumber(state, 2)) return luaL_error(state, "arg #2 must be GuiDistance or number!");
                scalar = lua_tonumber(state, 2); scalarRight = true;
            }
        }
    }
    auto& host = Context(state);
    ExpressionGuard guard{host, AllocateExpression(state)};
    if (!guard.pointer) { lua_pushnil(state); return 1; } // native result-allocation null dereference
    for (const auto& field : GuiDistanceFields) {
        const float a = left->*field.member;
        float result;
        if constexpr (operation == Operation::Add)
            result = text_arithmetic::Store(text_arithmetic::Add(text_arithmetic::Load(a), text_arithmetic::Load(right->*field.member)));
        else if constexpr (operation == Operation::Subtract)
            result = text_arithmetic::Store(text_arithmetic::Subtract(text_arithmetic::Load(a), text_arithmetic::Load(right->*field.member)));
        else if constexpr (operation == Operation::Multiply)
            result = text_arithmetic::Store(text_arithmetic::Multiply(text_arithmetic::Load(a),
                scalarRight ? LoadScalar(scalar) : text_arithmetic::Load(right->*field.member)));
        else result = NegateCoefficient(a);
        guard.pointer->*field.member = result;
    }
    Wrap(state, guard.pointer, 0); guard.pointer = nullptr;
    return 1;
}
void Field(lua_State* state, int table, const char* key, lua_CFunction callback) {
    lua_pushstring(state, key); lua_pushcfunction(state, callback); lua_settable(state, table);
}
}

void bindGuiDistanceLuaContext(lua_State* state, GuiDistanceLuaContext& host) {
    if (!host.objects || !host.objects->allocate || !host.strings || !host.globalDelete)
        throw std::invalid_argument("GuiDistance requires explicit object/String allocators and globalDelete");
    lua_pushlightuserdata(state, &contextKey); lua_pushlightuserdata(state, &host);
    lua_rawset(state, LUA_REGISTRYINDEX);
}
WidgetGeometryExpression* readGuiDistanceLua(lua_State* state, int index) {
    auto** storage = Storage(state, index, true);
    return storage ? *storage : nullptr;
}
void pushGuiDistanceLua(lua_State* state, WidgetGeometryExpression* value) {
    (void)Context(state);
    Wrap(state, value, 0);
}
int registerGuiDistanceLuaBindings(lua_State* state, GuiDistanceLuaContext& host) {
    bindGuiDistanceLuaContext(state, host);
    return registerGuiDistanceLuaBindings(state);
}
int registerGuiDistanceLuaBindings(lua_State* state) {
    (void)Context(state);
    lua_newtable(state); const int methods = lua_gettop(state);
    PushClassText(state); lua_pushvalue(state, methods); lua_settable(state, LUA_GLOBALSINDEX);
    { StringBuffer name(*Context(state).strings); name.Assign(ClassName); luaL_newmetatable(state, name.CStr()); }
    const int meta = lua_gettop(state);
    lua_pushliteral(state, "__metatable"); lua_pushvalue(state, methods); lua_settable(state, meta);
    Field(state, meta, "__eq", Equal);
    Field(state, meta, "__index", Index);
    Field(state, meta, "__newindex", NewIndex);
    Field(state, meta, "__tostring", ToString);
    lua_pushliteral(state, "__name"); PushClassText(state); lua_settable(state, meta);
    lua_pushliteral(state, "__parent");
    { StringBuffer parent(*Context(state).strings); parent.Assign(""); lua_pushstring(state, parent.CStr()); }
    lua_settable(state, meta);
    Field(state, meta, "__gc", GarbageCollect);
    lua_newtable(state); const int classMeta = lua_gettop(state);
    lua_pushliteral(state, "__call"); lua_pushcfunction(state, New);
    lua_pushliteral(state, "new"); lua_pushvalue(state, -2); lua_settable(state, methods);
    lua_settable(state, classMeta); lua_setmetatable(state, methods);
    Field(state, methods, "delete", DeleteMethod);
    Field(state, meta, "__add", Arithmetic<Operation::Add>);
    Field(state, meta, "__sub", Arithmetic<Operation::Subtract>);
    Field(state, meta, "__mul", Arithmetic<Operation::Multiply>);
    Field(state, meta, "__unm", Arithmetic<Operation::Negate>);
    lua_pop(state, 2);
    return 0;
}
} // namespace lrc::gui


