#include "StdGuiPictureVisual.h"
#include "GuiDistanceLua.h"
#include "GuiTextArithmetic.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <stdexcept>
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}
namespace lrc::gui {
namespace {
using dagor::script::PropertyAccess;
using dagor::script::PropertyType;
// 005E87AB loads the float angle and executes FSINCOS. Keep this target's
// actual trigonometric instruction; final coordinate arithmetic remains a
// readable double expression, not a claim of complete x87 stack equivalence.
void PictureSinCos(float radians,double& sine,double& cosine) {
    double sinValue,cosValue;
    __asm fld radians
    __asm fsincos
    __asm fstp cosValue
    __asm fstp sinValue
    sine=sinValue;cosine=cosValue;
}
struct RetainedPropertyStorage {PropertyAccess* pointer;foundation::DObject* retained;};
int ReleasePropertyStorage(lua_State* state) {
    auto* storage=static_cast<RetainedPropertyStorage*>(lua_touserdata(state,1));
    if(storage&&storage->retained) {
        auto* object=storage->retained;storage->pointer=nullptr;storage->retained=nullptr;object->Release();
    }return 0;
}
void PushRetainedProperty(lua_State* state,PropertyAccess& access,foundation::DObject& object) {
    // Host-only storage lifetime. Native descriptor still borrows the owner;
    // retaining this C++ descriptor allows explicit dangling-owner rejection.
    // Reuse the genuine PropertiesAccess dispatch closures and storage prefix.
    constexpr const char* storageName="LrcPicturePropertyStorage";
    if(luaL_newmetatable(state,storageName)) {
        const int meta=lua_gettop(state);luaL_getmetatable(state,"PropertiesAccess");lua_pushnil(state);
        while(lua_next(state,-2)) {
            lua_pushvalue(state,-2);lua_pushvalue(state,-2);lua_settable(state,meta);lua_pop(state,1);
        }
        lua_pop(state,1);
        lua_pushliteral(state,"__name");lua_pushstring(state,storageName);lua_settable(state,meta);
        lua_pushliteral(state,"__parent");lua_pushliteral(state,"PropertiesAccess");lua_settable(state,meta);
        lua_pushliteral(state,"__gc");lua_pushcfunction(state,ReleasePropertyStorage);lua_settable(state,meta);
    }
    auto* storage=static_cast<RetainedPropertyStorage*>(lua_newuserdata(state,sizeof(RetainedPropertyStorage)));
    storage->pointer=&access;storage->retained=&object;object.AddRef();
    lua_pushvalue(state,-2);lua_setmetatable(state,-2);lua_remove(state,-2);access.noteLuaWrapper();
}
class PivotProperties final : public foundation::DObject, public PropertyAccess {
public:
    PivotProperties(StdGuiPictureVisual& owner,WidgetGeometryExpression& value)
        :DObject(owner.context().visual.objects),handle_(owner.handle()),value_(value) {}
    const char* ClassName() const override {return "PropertiesAccess";}
    void pushLua(lua_State* state) override {PushRetainedProperty(state,*this,*this);}
    int count() const override {return 7;}
    PropertyType type(int i) const override {return i>=0&&i<7?PropertyType::Real:PropertyType::Missing;}
    const char* name(int i) const override {return i>=0&&i<7?GuiDistanceFields[i].name:nullptr;}
    float getReal(int i) const override {
        require();if(i<0||i>=7)throw std::out_of_range("pivot property");return value_.*GuiDistanceFields[i].member;
    }
    bool setReal(int i,float value) override {
        require();if(i<0||i>=7)return false;value_.*GuiDistanceFields[i].member=value;return true;
    }
private:
    void require() const {if(!handle_->visual)throw std::logic_error("deleted Picture pivot owner");}
    std::shared_ptr<GuiVisual::LuaHandle> handle_;WidgetGeometryExpression& value_;
};
class PictureProperties final : public foundation::DObject, public PropertyAccess {
public:
    PictureProperties(StdGuiPictureVisual& owner,PropertyAccess& base)
        : DObject(owner.context().visual.objects),owner_(owner),base_(base),handle_(owner.handle()) {}
    const char* ClassName() const override { return "PropertiesAccess"; }
    void pushLua(lua_State* state) override {PushRetainedProperty(state,*this,*this);}
    void pushObjectLua(lua_State* state) override {checkOwner();pushGuiVisualLua(state,&owner_);}
    bool readLua(lua_State* state,dagor::script::LuaPropertyCodec* codec) override {
        checkOwner();return PropertyAccess::readLua(state,codec);
    }
    bool writeLua(lua_State* state,dagor::script::LuaPropertyCodec* codec) override {
        checkOwner();
        const char* key=lua_tostring(state,1);
        if(key&&find(key)==6&&!luaL_checkudata(state,2,"Color"))
            luaL_typerror(state,2,"Color"); // before shared codec reads payload
        return PropertyAccess::writeLua(state,codec);
    }
    int count() const override { return 19; }
    const char* name(int i) const override {
        static const char* names[]{"picture","color","xPivot","yPivot","angle",
            "flipX","flipY","cropX","cropY","cropLeft","cropTop","cropWidth","cropHeight","autosize"};
        return i<5?base_.name(i):i<19?names[i-5]:nullptr;
    }
    PropertyType type(int i) const override {
        if(i<5)return base_.type(i);
        if(i==5)return PropertyType::String;
        if(i==6)return PropertyType::Color;
        if(i==7||i==8)return PropertyType::Object;
        if(i==10||i==11||i==18)return PropertyType::Boolean;
        return i<19?PropertyType::Real:PropertyType::Missing;
    }
    bool getBoolean(int i) const override {
        checkOwner();
        if(i==10)return owner_.flipX;if(i==11)return owner_.flipY;
        if(i==18)return owner_.autosize();return base_.getBoolean(i);
    }
    bool setBoolean(int i,bool value) override {
        checkOwner();
        if(i==10)owner_.flipX=value;else if(i==11)owner_.flipY=value;
        else if(i==18)owner_.setAutosize(value);else return base_.setBoolean(i,value);return true;
    }
    const char* getString(int i) const override {checkOwner();return i==5?owner_.picture():base_.getString(i);}
    bool setString(int i,const char* value) override {
        checkOwner();
        if(i!=5)return base_.setString(i,value);owner_.setPicture(value);return true;
    }
    std::uint32_t getColor(int i) const override {checkOwner();return i==6?owner_.color:base_.getColor(i);}
    bool setColor(int i,std::uint32_t value) override {
        checkOwner();
        if(i!=6)return base_.setColor(i,value);owner_.color=value;return true;
    }
    float getReal(int i) const override {
        checkOwner();
        if(i==9)return owner_.rotation;if(i==12)return owner_.scaleX;if(i==13)return owner_.scaleY;
        if(i==14)return owner_.cropLeft;if(i==15)return owner_.cropTop;if(i==16)return owner_.cropWidth;if(i==17)return owner_.cropHeight;
        return base_.getReal(i);
    }
    bool setReal(int i,float value) override {
        checkOwner();
        if(i==9)owner_.rotation=value;else if(i==12)owner_.scaleX=value;else if(i==13)owner_.scaleY=value;
        else if(i==14)owner_.cropLeft=value;else if(i==15)owner_.cropTop=value;
        else if(i==16)owner_.cropWidth=value;else if(i==17)owner_.cropHeight=value;
        else return base_.setReal(i,value);if(i>=12&&i<=17)owner_.dirtyCrop();return true;
    }
    PropertyAccess* getObject(int i) const override {
        checkOwner();
        if(i==7||i==8) {
            const int slot=i-7;
            if(!pivots_[slot].get()) {
                auto* descriptor=new PivotProperties(owner_,slot==0?owner_.xPivot:owner_.yPivot);
                pivots_[slot].reset(descriptor,descriptor);
            }
            return pivots_[slot].get();
        }
        return base_.getObject(i);
    }
private:
    void checkOwner() const {if(!handle_->visual)throw std::logic_error("deleted Picture property owner");}
    StdGuiPictureVisual& owner_;PropertyAccess& base_;
    std::shared_ptr<GuiVisual::LuaHandle> handle_;
    mutable dagor::script::PropertyCache pivots_[2];
};
}
StdGuiPictureVisual::StdGuiPictureVisual(GuiVisualLuaContext& visual,GuiPictureResources& resources,GuiPictureDrawing& drawing)
    : GuiVisual(visual),picture_(resources),drawing_(drawing) {layout_.properties.virtualTable=0x9e9158u;}
StdGuiPictureVisual::~StdGuiPictureVisual() noexcept(false) = default;
const char* StdGuiPictureVisual::ClassName() const {return "StdGuiPictureVisual";}
void StdGuiPictureVisual::requireAlive() const {if(!alive())throw std::logic_error("deleted StdGuiPictureVisual");}
PropertyAccess& StdGuiPictureVisual::properties() {
    requireAlive();if(!pictureProperties_.get()) {
        auto* p=new PictureProperties(*this,GuiVisual::properties());pictureProperties_.reset(p,p);
    }return *pictureProperties_.get();
}
void StdGuiPictureVisual::setPicture(const char* name) {
    requireAlive();picture_.setPicture(name);setAutosize(autosize_);refreshCrop();
}
bool StdGuiPictureVisual::getPicSize(GuiPicturePoint& result) {requireAlive();return picture_.size(result);}
void StdGuiPictureVisual::setScaleFunc(GuiPictureScale* value) {requireAlive();ownedScale_.reset();picture_.setScale(value);}
void StdGuiPictureVisual::ownScaleFunc(std::unique_ptr<GuiPictureScale> value) {
    requireAlive();ownedScale_=std::move(value);picture_.setScale(ownedScale_.get());
}
void StdGuiPictureVisual::setAutosize(bool value) {
    requireAlive();autosize_=false;GuiPicturePoint size{};
    if(value&&getPicSize(size)) {
        auto& g=layout_.properties.geometry;
        g.width.constant=size.x;g.width.metric2=g.width.metric3=g.width.metric0Percent=g.width.metric1Percent=g.width.parentWidthPercent=g.width.parentHeightPercent=0;
        g.height.constant=size.y;g.height.metric2=g.height.metric3=g.height.metric0Percent=g.height.metric1Percent=g.height.parentWidthPercent=g.height.parentHeightPercent=0;
        autosize_=true;
    }
    positionDirty_=true;
}
void StdGuiPictureVisual::update(const WidgetGeometryMetrics* metrics,const WidgetGeometryRectangle* parent) {
    requireAlive();GuiVisual::update(metrics,parent);
    const auto& rect=layout_.properties.geometry.rectangle;
    pivotX_=static_cast<float>(EvaluateWidgetHorizontal(xPivot,metrics,&rect));
    pivotY_=static_cast<float>(EvaluateWidgetVertical(yPivot,metrics,&rect));
    positionDirty_=true;
}
void StdGuiPictureVisual::refreshCrop() {
    const auto& uv=picture_.resource().uv;
    if(!cropDirty_){croppedUv_=uv;return;}
    GuiPicturePoint size{};getPicSize(size); // native ignores failure boolean
    // 005E8BB0 uses a double epsilon at 00901BD0, NOT zero. Native
    // normalizes the stored crop fields but does not clear the crop dirty byte.
    constexpr double epsilon=0.0001;
    double left=cropLeft,top=cropTop,width=cropWidth,height=cropHeight;
    if(left<epsilon||left+epsilon>size.x)cropLeft=static_cast<float>(left=0);
    if(top<epsilon||top+epsilon>size.y)cropTop=static_cast<float>(top=0);
    if(width<epsilon||width+epsilon>size.x-left)cropWidth=static_cast<float>(width=size.x-left);
    if(height<epsilon||height+epsilon>size.y-top)cropHeight=static_cast<float>(height=size.y-top);
    const double du=static_cast<double>(uv[2].x)-uv[0].x;
    const double dv=static_cast<double>(uv[2].y)-uv[0].y;
    const double u0=left/size.x*du+uv[0].x,v0=top/size.y*dv+uv[0].y;
    const double u1=u0+width/size.x*du*scaleX,v1=v0+height/size.y*dv*scaleY;
    croppedUv_={{{static_cast<float>(u0),static_cast<float>(v0)},
        {static_cast<float>(u0),static_cast<float>(v1)},
        {static_cast<float>(u1),static_cast<float>(v1)},
        {static_cast<float>(u1),static_cast<float>(v0)}}};
}
void StdGuiPictureVisual::draw(void* context) {
    requireAlive();if(layout_.properties.flags&1u)return;
    if(!(colorMultiplier>0))return; // native jbe also suppresses unordered
    const auto& rect=layout_.properties.geometry.rectangle;
    if(positionDirty_) {
        positionDirty_=false;
        const double centerX=rect.x+static_cast<double>(rect.width)*0.5+pivotX_;
        const double centerY=rect.y+static_cast<double>(rect.height)*0.5+pivotY_;
        // Native 005E99B1 stores angle*pi(float)/180 as a float. Original
        // FSINCOS takes that float; rotation is around the unscaled center+pivot.
        const float radians=static_cast<float>(static_cast<double>(rotation)*3.1415927410125732421875/180.0);
        double sine,cosine;PictureSinCos(radians,sine,cosine);
        const double x0=rect.x,x1=rect.x+static_cast<double>(rect.width)*scaleX;
        const double y0=rect.y,y1=rect.y+static_cast<double>(rect.height)*scaleY;
        const double xs[]{x0,x0,x1,x1},ys[]{y0,y1,y1,y0};
        for(int i=0;i<4;++i) {
            const double dx=xs[i]-centerX,dy=ys[i]-centerY;
            positions_[i]={static_cast<float>(dx*cosine+dy*sine+centerX),
                           static_cast<float>(-dx*sine+dy*cosine+centerY)};
        }
        if(flipX){std::swap(positions_[0],positions_[3]);std::swap(positions_[1],positions_[2]);}
        if(flipY){std::swap(positions_[0],positions_[1]);std::swap(positions_[2],positions_[3]);}
    }
    std::uint32_t submittedColor=color;
    if(colorMultiplier<1) {
        using namespace text_arithmetic;
        submittedColor=0;
        for(unsigned shift=0;shift<32;shift+=8) {
            const float value=Store(AddMemory(Multiply(Divide(FromInteger((color>>shift)&255u),Load(255.0f)),Load(colorMultiplier)),1.0f));
            std::uint32_t bits;std::memcpy(&bits,&value,4);
            const auto channel=bits>=0x40000000u?255u:bits<=0x3f800000u?0u:(bits>>15)&255u;
            submittedColor|=channel<<shift;
        }
    }
    drawing_.submit({positions_,croppedUv_,picture_.resource().texture,submittedColor});
    GuiVisual::draw(context);
}
}


