#include "GuiTextEditLuaProperties.h"
#include "GuiTextEditLua.h"
#include "GuiDistanceLua.h"
#include "GuiTextArithmetic.h"
#include <stdexcept>
#include <cstring>
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lua.h"
}
namespace lrc::gui {
namespace {
using dagor::script::PropertyAccess;
using dagor::script::PropertyCache;
using dagor::script::PropertyType;
class BorderAccess final : public foundation::DObject, public PropertyAccess {
public:
    BorderAccess(foundation::DObjectRegistry& registry,WidgetGeometryExpression& value):DObject(registry),value_(value) {}
    const char* ClassName() const override {return "PropertiesAccess";}
    int count() const override {return 7;}
    PropertyType type(int i) const override {return i>=0&&i<7?PropertyType::Real:PropertyType::Missing;}
    const char* name(int i) const override {return i>=0&&i<7?GuiDistanceFields[i].name:nullptr;}
    float getReal(int i) const override {
        if(i<0||i>=7)throw std::out_of_range("TextEdit border property");
        return value_.*GuiDistanceFields[i].member;
    }
    bool setReal(int i,float value) override {
        if(i<0||i>=7)return false;value_.*GuiDistanceFields[i].member=value;return true;
    }
private:
    WidgetGeometryExpression& value_;
};
std::int32_t Truncate(float value) {
    unsigned short saved,truncated;std::int32_t result;
    __asm fnstcw saved
    truncated=static_cast<unsigned short>(saved|0x0c00);
    __asm fld value
    __asm fldcw truncated
    __asm fistp result
    __asm fldcw saved
    return result;
}
class TextEditAccess final : public foundation::DObject, public PropertyAccess {
public:
    explicit TextEditAccess(GuiTextEditNode& node):DObject(node.context().descriptors),node_(node) {
        const auto inherited=createGuiNodePropertyDescriptor(node);
        base_.reset(inherited.access,inherited.owner);
    }
    const char* ClassName() const override {return "PropertiesAccess";}
    int count() const override {return 18;}
    PropertyType type(int i) const override {
        if(i<8)return base_.get()->type(i);
        switch(i) {
        case 8:return PropertyType::Color;
        case 9:case 10:return PropertyType::String;
        case 11:case 12:return PropertyType::Object;
        case 13:case 14:case 16:return PropertyType::Real;
        case 15:case 17:return PropertyType::Boolean;
        default:return PropertyType::Missing;
        }
    }
    const char* name(int i) const override {
        static constexpr const char* tail[]{"textColor","text","font","borderX","borderY",
            "delayTime","stepScroll","centerAligned","maxCharCount","handleEnterKey"};
        return i>=8&&i<18?tail[i-8]:base_.get()->name(i);
    }
    float getReal(int i) const override {
        auto& p=core();
        if(i==13)return p.delayTime();if(i==14)return p.stepScroll();
        if(i==16)return text_arithmetic::Store(text_arithmetic::FromInteger(p.maxCharCount()));
        return base_.get()->getReal(i);
    }
    bool readLua(lua_State* state,dagor::script::LuaPropertyCodec* codec) override {
        const char* key=lua_tostring(state,1);
        if(key&&std::strcmp(key,"maxCharCount")==0) {
            // Native 006064D6 FILD -> 007079F5 FSTP qword, with no float
            // spill. Bypass the shared float-valued host getReal interface.
            lua_pushnumber(state,static_cast<double>(core().maxCharCount()));return true;
        }
        return PropertyAccess::readLua(state,codec);
    }
    bool setReal(int i,float v) override {
        if(i==13){core().setDelayTime(v);return true;}
        if(i==14){core().setStepScroll(v);return true;}
        if(i==16){node_.editor().SetMaxCharCount(Truncate(v));return true;}
        return base_.get()->setReal(i,v);
    }
    bool getBoolean(int i) const override {
        if(i==15)return core().centerAligned()!=0;
        if(i==17)return core().handleEnterKey()!=0;
        return base_.get()->getBoolean(i);
    }
    bool setBoolean(int i,bool v) override {
        if(i==15){core().setCenterAligned(v);return true;}
        if(i==17){core().setHandleEnterKey(v);return true;}
        return base_.get()->setBoolean(i,v);
    }
    std::uint32_t getColor(int i) const override {return i==8?core().textColor():base_.get()->getColor(i);}
    bool setColor(int i,std::uint32_t v) override {
        if(i==8){core().setTextColor(v);return true;}return base_.get()->setColor(i,v);
    }
    const char* getString(int i) const override {
        if(i==9)return core().text();if(i==10)return core().font();return base_.get()->getString(i);
    }
    bool setString(int i,const char* v) override {
        if(i==9){node_.editor().SetText(v);return true;}
        if(i==10){core().setFont(v);return true;}return base_.get()->setString(i,v);
    }
    PropertyAccess* getObject(int i) const override {
        if(i!=11&&i!=12)return base_.get()->getObject(i);
        auto& cache=borders_[i-11];
        if(!cache.get()) {
            auto& r=node_.editor().record();
            auto* access=new BorderAccess(node_.context().descriptors,i==11?r.borderX:r.borderY);
            cache.reset(access,access);
        }
        return cache.get();
    }
    void pushObjectLua(lua_State* state) override {pushGuiTextEditLua(state,&node_);}
private:
    GuiTextEditProperties& core() const noexcept {return node_.editor().properties();}
    GuiTextEditNode& node_;
    PropertyCache base_;
    mutable PropertyCache borders_[2];
};
}
GuiNodePropertyDescriptor createGuiTextEditLuaPropertyDescriptor(GuiTextEditNode& node) {
    auto* access=new TextEditAccess(node);return {access,access};
}
}
