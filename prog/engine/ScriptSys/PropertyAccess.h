#pragma once
#include <cstdint>
#include <optional>
struct lua_State;
namespace lrc::foundation { class DObject; class DataBlock; }

namespace dagor::script {
class LuaPropertyCodec;

// Semantic interface for the native PropertiesAccess vtable. This is not an
// x86 overlay: allocator/DObject fields and the native vtable remain external.
enum class PropertyType : int { Missing=0, Boolean=1, Integer=2, Real=3,
    Vector=4, Color=5, String=6, Object=7 };
struct PropertyVector { float x=0, y=0, z=0; };
class PropertyAccess {
public:
    virtual ~PropertyAccess() noexcept(false) = default;
    virtual bool isArray() const { return false; }       // native +20
    virtual int count() const = 0;                      // +24
    virtual PropertyType type(int index) const = 0;      // +28
    virtual const char* name(int index) const = 0;       // +2C
    virtual int find(const char* name) const;            // +30, 007066F0
    virtual bool getBoolean(int) const { return false; }// +34
    virtual int getInteger(int) const { return 0; }      // +38
    virtual float getReal(int) const { return 0; }       // +3C, 00706770
    virtual PropertyVector getVector(int) const { return {}; } // +40, 0070677C
    virtual std::uint32_t getColor(int) const { return 0; }      // +44, 00706790
    virtual const char* getString(int) const { return ""; }     // +48, 007067A4
    virtual PropertyAccess* getObject(int) const { return nullptr; } // +4C
    virtual bool setBoolean(int,bool) { return false; } // +50
    virtual bool setInteger(int,int) { return false; }  // +54
    virtual bool setReal(int,float) { return false; }   // +58
    virtual bool setVector(int,PropertyVector) { return false; } // +5C
    virtual bool setColor(int,std::uint32_t) { return false; }   // +60
    virtual bool setString(int,const char*) { return false; }    // +64
    virtual void load(const lrc::foundation::DataBlock&);       // +68, 007067AC
    virtual bool loadChild(const lrc::foundation::DataBlock&);  // +6C, 007068E8
    // Native descriptor constructors leave +0C indeterminate; toLua clears it.
    // Unknown records that initial state without reading indeterminate C++ data.
    // Later consumers are still being traced, so no ownership meaning is implied.
    std::optional<bool> luaWrapperFlag() const noexcept { return luaWrapperFlag_; }
    void noteLuaWrapper() noexcept { luaWrapperFlag_ = false; }
    virtual void pushLua(lua_State*); // native +70: metadata descriptor
    virtual bool readLua(lua_State*, LuaPropertyCodec*); // +74
    virtual bool writeLua(lua_State*, LuaPropertyCodec*); // +78
    virtual void pushObjectLua(lua_State*); // +7C: object-valued property
private:
    std::optional<bool> luaWrapperFlag_;
};

// Owns one reference in the already-recovered DObject implementation. The
// interface pointer may differ from its DObject base in portable C++ layout.
class PropertyCache {
public:
    PropertyCache() = default;
    ~PropertyCache() noexcept(false);
    PropertyCache(const PropertyCache&) = delete;
    PropertyCache& operator=(const PropertyCache&) = delete;
    PropertyAccess* get() const noexcept { return property_; }
    void reset(PropertyAccess*, lrc::foundation::DObject*);
private:
    PropertyAccess* property_ = nullptr;
    lrc::foundation::DObject* owner_ = nullptr;
};

} // namespace dagor::script
