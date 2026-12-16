#include "LuaMathValues.h"
#include "LuaUserdata.h"
#include "../recovery/foundation_legacy_numeric.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <new>
#include <string>
#include <type_traits>
extern "C" {
#include "vendor/lua-5.0.2/include/lauxlib.h"
}

namespace dagor::script {
namespace {
constexpr const char* allocatorKey = "lrc.recovered.MathValueAllocator";
void* allocateDefault(void*, std::size_t bytes) { return std::malloc(bytes); }
void releaseDefault(void*, void* pointer) { std::free(pointer); }
MathValueAllocator allocator(lua_State* state) {
    lua_pushstring(state, allocatorKey); lua_rawget(state, LUA_REGISTRYINDEX);
    auto* stored = static_cast<MathValueAllocator*>(lua_touserdata(state, -1));
    const MathValueAllocator result = stored ? *stored : MathValueAllocator{nullptr, allocateDefault, releaseDefault};
    lua_pop(state, 1); return result;
}
template<class T> struct MathValue {
    T value;
    MathValueAllocator allocator;
    bool wrapperFlag; // Native +08 for Color, +10 for Vector3; toLua clears it.
};
template<class T> const char* typeName();
template<> const char* typeName<PropertyVector>() { return "Vector3"; }
template<> const char* typeName<std::uint32_t>() { return "Color"; }
template<class T> MathValue<T>* object(lua_State* state, int index, bool requireLive) {
    auto** storage = static_cast<MathValue<T>**>(objectUserdata(state, index, typeName<T>()));
    if (!storage && !lua_isnil(state, index)) luaL_typerror(state, index, typeName<T>());
    auto* result = storage ? *storage : nullptr;
    if (!result && requireLive) luaL_typerror(state, index, typeName<T>());
    return result;
}
template<class T> void pushValue(lua_State* state, T value) {
    const auto provider = allocator(state);
    void* memory = provider.allocate(provider.context, sizeof(MathValue<T>));
    // Lua new/operators explicitly return nil on allocation failure. Native
    // external copy helpers dereference null; nil is a safe host-only boundary
    // for that invalid allocation path, not a claim of native crash parity.
    if (!memory) { lua_pushnil(state); return; }
    auto* instance = new(memory) MathValue<T>{value, provider, false};
    auto** storage = static_cast<MathValue<T>**>(lua_newuserdata(state, sizeof(instance)));
    *storage = instance; luaL_getmetatable(state, typeName<T>()); lua_setmetatable(state, -2);
}
template<class T> int releaseValue(lua_State* state, bool removeArgument) {
    // Original delete/__gc use lua_touserdata directly, clear the handle before
    // deletion, and accept an already-cleared wrapper. Dispatch below selects
    // the actual math object type, matching its native deleting vtable slot.
    auto** storage = static_cast<MathValue<T>**>(luaL_checkudata(state, 1, typeName<T>()));
    if (!storage) return luaL_typerror(state, 1, typeName<T>());
    auto* value = *storage; *storage = nullptr;
    if (removeArgument) lua_remove(state, 1);
    if (value) { const auto provider = value->allocator; value->~MathValue<T>(); provider.release(provider.context, value); }
    return 0;
}
int releaseMathValue(lua_State* state, bool removeArgument, const char* expected) {
    // Color.delete(Vector3) and Vector3.delete(Color) are accepted by native
    // code. Foreign userdata with an unknown object ABI remain a host boundary.
    if (luaL_checkudata(state, 1, "Color")) return releaseValue<std::uint32_t>(state, removeArgument);
    if (luaL_checkudata(state, 1, "Vector3")) return releaseValue<PropertyVector>(state, removeArgument);
    return luaL_typerror(state, 1, expected);
}
int colorDelete(lua_State* s) { return releaseMathValue(s, false, "Color"); } // 0062E9D8
int colorGc(lua_State* s) { return releaseMathValue(s, true, "Color"); } // 0062DE00
int vectorDelete(lua_State* s) { return releaseMathValue(s, false, "Vector3"); } // 00638134
int vectorGc(lua_State* s) { return releaseMathValue(s, true, "Vector3"); } // 006377F0

std::int32_t truncateInteger(double value) {
    const double integer = std::trunc(value);
    if (!std::isfinite(integer) || integer < -2147483648.0 || integer > 2147483647.0)
        return std::numeric_limits<std::int32_t>::min(); // masked x87 FISTP indefinite
    return static_cast<std::int32_t>(integer);
}
unsigned byteValue(double value) { return static_cast<unsigned>(std::clamp(truncateInteger(value), 0, 255)); }
struct BinaryScalar { std::uint64_t significand; int exponent; };
BinaryScalar binaryScalar(double value) {
    std::uint64_t bits; std::memcpy(&bits, &value, sizeof(bits));
    const int encodedExponent = static_cast<int>((bits >> 52) & 2047U);
    const std::uint64_t fraction = bits & 0x000FFFFFFFFFFFFFULL;
    return {fraction | (encodedExponent ? 0x0010000000000000ULL : 0), encodedExponent ? encodedExponent - 1075 : -1074};
}
int compareProduct(unsigned multiplier, BinaryScalar scalar, unsigned integer) {
    const std::uint64_t product = multiplier * scalar.significand;
    if (!product) return integer ? -1 : 0;
    if (scalar.exponent >= 0) {
        if (scalar.exponent >= 64 || product > (std::uint64_t(integer) >> scalar.exponent)) return 1;
        const auto whole = product << scalar.exponent;
        return whole < integer ? -1 : whole > integer ? 1 : 0;
    }
    if (!integer) return 1;
    const int shift = -scalar.exponent;
    if (shift >= 64 || integer > (std::numeric_limits<std::uint64_t>::max() >> shift)) return -1;
    const auto scaledInteger = std::uint64_t(integer) << shift;
    return product < scaledInteger ? -1 : product > scaledInteger ? 1 : 0;
}
unsigned scalarChannel(unsigned value, double scalar, bool divide) {
    // Original FMUL/FDIV retains x87 precision until truncating FISTP. A
    // double temporary changes e.g. 3*(1/3) from 0 to 1, and 3/.2 from 14
    // to 15. An eight-bit value times a double significand fits 61 bits:
    // integer arithmetic therefore retains the complete original product.
    if (!value || !(scalar > 0) || !std::isfinite(scalar)) return 0;
    const auto binary = binaryScalar(scalar);
    if (!divide) {
        const std::uint64_t product = value * binary.significand;
        std::uint64_t integer;
        if (binary.exponent >= 0) {
            if (binary.exponent >= 31 || product > (0x7FFFFFFFULL >> binary.exponent)) return 0;
            integer = product << binary.exponent;
        } else {
            const int shift = -binary.exponent;
            integer = shift >= 64 ? 0 : product >> shift;
        }
        if (integer > 0x7FFFFFFFULL) return 0; // FISTP indefinite, then clamp.
        return static_cast<unsigned>(std::min(integer, std::uint64_t(255)));
    }
    // Overflow starts at 2^31. value*2^-31 is exactly representable. Only
    // quotients below 255 need their integer part; at those magnitudes the
    // rational distance to an integer exceeds an x87 rounding half-ulp.
    if (scalar <= std::ldexp(double(value), -31)) return 0;
    unsigned low = 0, high = 255;
    while (low < high) {
        const unsigned middle = (low + high + 1) / 2;
        if (compareProduct(middle, binary, value) <= 0) low = middle;
        else high = middle - 1;
    }
    return low;
}
unsigned channel(std::uint32_t color, int index) {
    constexpr unsigned shifts[] = {16, 8, 0, 24};
    return (color >> shifts[index]) & 255;
}
void setChannel(std::uint32_t& color, int index, unsigned value) {
    constexpr unsigned shifts[] = {16, 8, 0, 24};
    const unsigned shift = shifts[index]; color = (color & ~(255U << shift)) | ((value & 255U) << shift);
}
std::uint32_t colorComponents(double r, double g, double b, double a) { // 0062A1D0
    return (byteValue(a) << 24) | (byteValue(r) << 16) | (byteValue(g) << 8) | byteValue(b);
}
double component(PropertyVector vector, int index) {
    return index == 0 ? vector.x : index == 1 ? vector.y : vector.z;
}
void setComponent(PropertyVector& vector, int index, double value) {
    if (index == 0) vector.x = static_cast<float>(value);
    else if (index == 1) vector.y = static_cast<float>(value);
    else vector.z = static_cast<float>(value);
}
std::string keyText(lua_State* state, int index) {
    const char* text = lua_tostring(state, index); return text ? text : "";
}
int fieldIndex(const std::string& key, const char* fields) {
    if (key.size() != 1) return -1;
    const char letter = key[0] >= 'A' && key[0] <= 'Z' ? char(key[0] + ('a' - 'A')) : key[0];
    const char* found = std::strchr(fields, letter); return found ? int(found - fields) : -1;
}
template<class T> int indexValue(lua_State* state) {
    auto* value = object<T>(state, 1, false); lua_remove(state, 1);
    const int count = std::is_same_v<T, PropertyVector> ? 3 : 4;
    int index;
    if (lua_isnumber(state, 1)) {
        const int key = truncateInteger(lua_tonumber(state, 1));
        if (key < 1 || key > count) return luaL_error(state, "%s - invalid index: %d", typeName<T>(), key);
        index = key - 1;
    } else {
        const auto key = keyText(state, 1);
        index = fieldIndex(key, std::is_same_v<T, PropertyVector> ? "xyz" : "rgba");
        if (index < 0) {
            lua_getglobal(state, typeName<T>()); lua_pushstring(state, key.c_str()); lua_gettable(state, -2);
            if (lua_isnil(state, -1)) return luaL_error(state, "field or method '%s' in class '%s' does not exist!", key.c_str(), typeName<T>());
            return 1;
        }
    }
    if (!value) return luaL_error(state, "cannot read a component of a deleted %s", typeName<T>());
    if constexpr (std::is_same_v<T, PropertyVector>) lua_pushnumber(state, component(value->value, index));
    else lua_pushnumber(state, channel(value->value, index));
    return 1;
}
template<class T> int assignValue(lua_State* state) {
    auto* value = object<T>(state, 1, false); lua_remove(state, 1);
    const int count = std::is_same_v<T, PropertyVector> ? 3 : 4;
    int index;
    if (lua_isnumber(state, 1)) {
        const int key = truncateInteger(lua_tonumber(state, 1));
        if (key < 1 || key > count) return luaL_error(state, "%s - invalid index: %d", typeName<T>(), key);
        index = key - 1;
    } else {
        const auto key = keyText(state, 1);
        index = fieldIndex(key, std::is_same_v<T, PropertyVector> ? "xyz" : "rgba");
        if (index < 0) return luaL_error(state, "can't set '%s' to class '%s'!", key.c_str(), typeName<T>());
    }
    if (!value) return luaL_error(state, "cannot write a component of a deleted %s", typeName<T>());
    if constexpr (std::is_same_v<T, PropertyVector>) setComponent(value->value, index, lua_tonumber(state, 2));
    else setChannel(value->value, index, byteValue(lua_tonumber(state, 2)));
    return 0;
}

int colorNew(lua_State* s) { // 0062DE38; the advertised one-value copy is rejected here.
    const int count = lua_gettop(s) - 1;
    if (count != 0 && count != 3 && count != 4) return luaL_error(s, "expected Color(), Color(Color from) or Color(r, g, b [,a])!");
    pushColor(s, colorConstructorValue(s)); return 1;
}
int vectorNew(lua_State* s) { // 00637828
    const int count = lua_gettop(s) - 1;
    if (count != 0 && count != 3) return luaL_error(s, "expected Vector3(), Vector3(Vector3 from) or Vector3(x, y, z)!");
    pushVector3(s, vectorConstructorValue(s)); return 1;
}
int colorZero(lua_State* s) { object<std::uint32_t>(s, 1, true)->value = 0; return 0; }
int vectorZero(lua_State* s) { object<PropertyVector>(s, 1, true)->value = {}; return 0; }
int vectorIdentity(lua_State* s) { object<PropertyVector>(s, 1, true)->value = {1, 1, 1}; return 0; }
double vectorLength(PropertyVector value) {
    const double x = value.x, y = value.y, z = value.z;
    return std::sqrt((x * x + y * y) + z * z);
}
int vectorLengthMethod(lua_State* s) { lua_pushnumber(s, vectorLength(object<PropertyVector>(s, 1, true)->value)); return 1; }
int vectorNormalize(lua_State* s) {
    auto& value = object<PropertyVector>(s, 1, true)->value;
    const double length = vectorLength(value);
    // Native FCOM/JE takes its zero branch for unordered as well.
    if (length == 0 || std::isnan(length)) value = {};
    else value = {float(double(value.x) / length), float(double(value.y) / length), float(double(value.z) / length)};
    return 0;
}
int colorSum(lua_State* s) {
    const auto c = object<std::uint32_t>(s, 1, true)->value;
    lua_pushnumber(s, channel(c, 0) + channel(c, 1) + channel(c, 2)); return 1;
}
int colorAverage(lua_State* s) {
    const auto c = object<std::uint32_t>(s, 1, true)->value;
    lua_pushnumber(s, double(channel(c, 0) + channel(c, 1) + channel(c, 2)) / 3.0); return 1;
}
int colorBrightness(lua_State* s) {
    const auto c = object<std::uint32_t>(s, 1, true)->value;
    lua_pushnumber(s, (channel(c, 0) * 0.299 + channel(c, 1) * 0.587) + channel(c, 2) * 0.114); return 1;
}
template<class T> int stringify(lua_State* s) {
    const auto* value = object<T>(s, 1, false);
    if (!value) { lua_pushliteral(s, "NULL value"); return 1; }
    std::string result;
    if constexpr (std::is_same_v<T, PropertyVector>) {
        using lrc::foundation::detail::LegacyFixedFour;
        const auto v = value->value;
        result = "Vector3(" + LegacyFixedFour(v.x) + " " + LegacyFixedFour(v.y) + " " + LegacyFixedFour(v.z) + ")";
    } else {
        result = "Color(";
        for (int i = 0; i < 4; ++i) { if (i) result += ' '; result += std::to_string(channel(value->value, i)); }
        result += ')';
    }
    lua_pushlstring(s, result.data(), result.size()); return 1;
}
enum class Operation { Add, Subtract, Multiply, Divide, Negate };
template<class T, Operation operation> int arithmetic(lua_State* state) {
    constexpr bool nullableOperands = operation == Operation::Add || operation == Operation::Subtract;
    const auto* leftObject = object<T>(state, 1, !(nullableOperands || operation == Operation::Divide));
    if constexpr (operation == Operation::Divide) { if (!leftObject) return 0; }
    const T left = leftObject ? leftObject->value : T{};
    T right{}; double scalar = 0; bool scalarRight = false;
    if constexpr (nullableOperands) {
        const auto* rightObject = object<T>(state, 2, false);
        if (!leftObject || !rightObject) return 0;
        right = rightObject->value;
    }
    if constexpr (operation == Operation::Multiply || operation == Operation::Divide) {
        if (lua_isuserdata(state, 2)) {
            const auto* rightObject = object<T>(state, 2, false);
            if (!rightObject) return 0;
            right = rightObject->value;
        }
        else if (lua_isnumber(state, 2)) { scalarRight = true; scalar = lua_tonumber(state, 2); }
        else return luaL_error(state, "arg #2 must be %s or number!", typeName<T>());
    }
    constexpr int count = std::is_same_v<T, PropertyVector> ? 3 : 4;
    if constexpr (operation == Operation::Divide) {
        if (scalarRight) {
            if (scalar == 0 || std::isnan(scalar)) return luaL_error(state, "%s - divide by zero number!", typeName<T>());
        } else {
            for (int i = 0; i < count; ++i) {
                double divisor;
                if constexpr (std::is_same_v<T, PropertyVector>) divisor = component(right, i);
                else divisor = channel(right, i);
                if (divisor == 0 || std::isnan(divisor)) {
                    const char* names[] = {"X", "Y", "Z", ""};
                    const char* colorNames[] = {"R", "G", "B", "A"};
                    return luaL_error(state, "%s - divide by zero %s!", typeName<T>(), std::is_same_v<T, PropertyVector> ? names[i] : colorNames[i]);
                }
            }
        }
    }
    T output{};
    for (int i = 0; i < count; ++i) {
        if constexpr (!std::is_same_v<T, PropertyVector> && (operation == Operation::Multiply || operation == Operation::Divide)) {
            if (scalarRight) {
                setChannel(output, i, scalarChannel(channel(left, i), scalar, operation == Operation::Divide));
                continue;
            }
        }
        double a, b;
        if constexpr (std::is_same_v<T, PropertyVector>) { a = component(left, i); b = component(right, i); }
        else { a = channel(left, i); b = channel(right, i); }
        if (scalarRight) b = scalar;
        double result;
        if constexpr (operation == Operation::Add) result = a + b;
        else if constexpr (operation == Operation::Subtract) result = a - b;
        else if constexpr (operation == Operation::Multiply) result = a * b;
        else if constexpr (operation == Operation::Divide) result = a / b;
        else result = -a;
        if constexpr (std::is_same_v<T, PropertyVector>) setComponent(output, i, result);
        else setChannel(output, i, byteValue(result));
    }
    pushValue(state, output); return 1;
}
void setFunction(lua_State* s, int index, const char* name, lua_CFunction function) {
    lua_pushstring(s, name); lua_pushcfunction(s, function); lua_settable(s, index < 0 ? index - 2 : index);
}
template<class T> void registerClass(lua_State* s, const luaL_reg* methods) {
    const char* name = typeName<T>();
    lua_newtable(s); const int table = lua_gettop(s);
    for (auto* entry = methods; entry->name; ++entry) setFunction(s, table, entry->name, entry->func);
    lua_pushvalue(s, table); lua_setglobal(s, name);
    lua_newtable(s); setFunction(s, -1, "__call", methods[0].func); lua_setmetatable(s, table);
    luaL_newmetatable(s, name); const int meta = lua_gettop(s);
    lua_pushliteral(s, "__metatable"); lua_pushvalue(s, table); lua_settable(s, meta);
    setFunction(s, meta, "__index", indexValue<T>); setFunction(s, meta, "__newindex", assignValue<T>);
    setFunction(s, meta, "__tostring", stringify<T>);
    setFunction(s, meta, "__gc", std::is_same_v<T, PropertyVector> ? vectorGc : colorGc);
    setFunction(s, meta, "__add", arithmetic<T, Operation::Add>); setFunction(s, meta, "__sub", arithmetic<T, Operation::Subtract>);
    setFunction(s, meta, "__mul", arithmetic<T, Operation::Multiply>); setFunction(s, meta, "__div", arithmetic<T, Operation::Divide>);
    setFunction(s, meta, "__unm", arithmetic<T, Operation::Negate>);
    lua_pop(s, 2);
}
}

void pushVector3(lua_State* state, PropertyVector value) { pushValue(state, value); }
void pushColor(lua_State* state, std::uint32_t value) { pushValue(state, value); }
PropertyVector readVector3(lua_State* state, int index) { return object<PropertyVector>(state, index, true)->value; }
std::uint32_t readColor(lua_State* state, int index) { return object<std::uint32_t>(state, index, true)->value; }
PropertyVector vectorConstructorValue(lua_State* state) {
    const int count = lua_gettop(state) - 1;
    if (count == 1) { const auto* value = object<PropertyVector>(state, -1, false); return value ? value->value : PropertyVector{}; }
    if (count == 3) return {float(lua_tonumber(state, -1)), float(lua_tonumber(state, -2)), float(lua_tonumber(state, -3))};
    return {};
}
std::uint32_t colorConstructorValue(lua_State* state) {
    const int count = lua_gettop(state) - 1;
    if (count == 1) { const auto* value = object<std::uint32_t>(state, -1, false); return value ? value->value : 0xFF000000U; }
    if (count >= 3) return colorComponents(lua_tonumber(state, 2), lua_tonumber(state, 3), lua_tonumber(state, 4), count >= 4 ? lua_tonumber(state, 5) : 255);
    return 0xFF000000U;
}
void registerMathBindings(lua_State* state, MathValueAllocator provider) {
    if (!provider.allocate && !provider.release) provider = {nullptr, allocateDefault, releaseDefault};
    if (!provider.allocate || !provider.release) { luaL_error(state, "incomplete MathValueAllocator"); return; }
    lua_pushstring(state, allocatorKey);
    *static_cast<MathValueAllocator*>(lua_newuserdata(state, sizeof(provider))) = provider;
    lua_rawset(state, LUA_REGISTRYINDEX);
    registerColorBindings(state); registerVector3Bindings(state);
}
void registerVector3Bindings(lua_State* state) {
    static const luaL_reg methods[] = {{"new", vectorNew}, {"delete", vectorDelete}, {"identity", vectorIdentity}, {"normalize", vectorNormalize}, {"length", vectorLengthMethod}, {"zero", vectorZero}, {nullptr, nullptr}};
    registerClass<PropertyVector>(state, methods);
}
void registerColorBindings(lua_State* state) {
    static const luaL_reg methods[] = {{"new", colorNew}, {"delete", colorDelete}, {"zero", colorZero}, {"rgbsum", colorSum}, {"average", colorAverage}, {"brightness", colorBrightness}, {nullptr, nullptr}};
    registerClass<std::uint32_t>(state, methods);
}
}
