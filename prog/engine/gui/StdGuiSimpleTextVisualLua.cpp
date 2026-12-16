#include "StdGuiSimpleTextVisualLua.h"
#include "GuiTextArithmetic.h"
#include <cstring>
#include <limits>
#include <stdexcept>
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}
namespace lrc::gui {
namespace {
char contextKey;
GuiSimpleTextLuaContext& Context(lua_State* L) {
    lua_pushlightuserdata(L,&contextKey);lua_rawget(L,LUA_REGISTRYINDEX);
    auto* value=static_cast<GuiSimpleTextLuaContext*>(lua_touserdata(L,-1));lua_pop(L,1);
    if(!value) throw std::logic_error("GuiSimpleTextLuaContext is not bound");
    return *value;
}
class TextProperties final : public foundation::DObject, public dagor::script::PropertyAccess {
public:
    TextProperties(StdGuiSimpleTextVisual& owner,PropertyAccess& base)
        : DObject(owner.context().visual.objects),owner_(owner),base_(base) {}
    const char* ClassName() const override {return "PropertiesAccess";}
    int count() const override {return 11;}
    dagor::script::PropertyType type(int i) const override {
        using dagor::script::PropertyType;
        if(i<5) return base_.type(i);
        switch(i) {case 5:return PropertyType::Color;case 6:case 7:return PropertyType::String;
        case 8:case 9:return PropertyType::Real;case 10:return PropertyType::Integer;default:return PropertyType::Missing;}
    }
    const char* name(int i) const override {
        static constexpr const char* names[]{"textColor","text","font","alignX","alignY","fontKern"};
        return i<5?base_.name(i):i<11?names[i-5]:nullptr;
    }
    bool getBoolean(int i) const override {return base_.getBoolean(i);}
    bool setBoolean(int i,bool v) override {return base_.setBoolean(i,v);}
    PropertyAccess* getObject(int i) const override {return base_.getObject(i);}
    const char* getString(int i) const override;
    bool setString(int i,const char* v) override;
    float getReal(int i) const override {
        if(i==8)return owner_.alignX;if(i==9)return owner_.alignY;return base_.getReal(i);
    }
    bool setReal(int i,float v) override {
        if(i==8)owner_.alignX=v;else if(i==9)owner_.alignY=v;else return base_.setReal(i,v);return true;
    }
    int getInteger(int i) const override {return i==10?owner_.fontKern:base_.getInteger(i);}
    bool setInteger(int i,int v) override {
        if(i!=10)return base_.setInteger(i,v);
        owner_.fontKern=v;return true; // 005E6924: intentionally no remeasurement
    }
    std::uint32_t getColor(int i) const override {return i==5?owner_.textColor:base_.getColor(i);}
    bool setColor(int i,std::uint32_t v) override {
        if(i!=5)return base_.setColor(i,v);owner_.textColor=v;return true;
    }
private:
    StdGuiSimpleTextVisual& owner_;
    PropertyAccess& base_;
};
int New(lua_State* L) {
    lua_remove(L,1);
    auto* value=new StdGuiSimpleTextVisual(guiVisualLuaContext(L),Context(L));
    try {pushOwnedGuiVisualLua(L,value);}catch(...){delete value;throw;}
    return 1;
}
// Native FRNDINT changes RC bits only, restores CW before the float store.
float FloorStore(text_arithmetic::Extended value) {
    std::uint16_t saved,down;float result;
    __asm fnstcw saved
    down=static_cast<std::uint16_t>((saved&0xf3ffu)|0x0400u);
    __asm fld tbyte ptr value
    __asm fldcw down
    __asm frndint
    __asm fldcw saved
    __asm fstp result
    return result;
}
float Aligned(float origin,float size,float measured,float align,bool baseline) {
    using namespace text_arithmetic;
    auto result=Multiply(Subtract(Load(size),Load(measured)),Multiply(AddMemory(Load(align),1.0f),Load(0.5f)));
    result=AddMemory(result,origin);
    if(baseline)result=AddMemory(result,measured);
    return FloorStore(AddMemory(result,0.5f));
}
std::uint32_t MultipliedColor(std::uint32_t color,float multiplier) {
    using namespace text_arithmetic;
    if(!Greater(Load(1.0f),Load(multiplier)))return color;
    std::uint32_t result=0;
    for(unsigned shift=0;shift<32;shift+=8) {
        const float stored=Store(AddMemory(Multiply(Divide(FromInteger((color>>shift)&255u),Load(255.0f)),Load(multiplier)),1.0f));
        std::uint32_t bits;std::memcpy(&bits,&stored,4);
        const auto byte=bits>=0x40000000u?255u:bits<=0x3f800000u?0u:(bits>>15)&255u;
        result|=byte<<shift;
    }
    return result;
}
}
const char* StdGuiSimpleTextVisual::ClassName() const {return "StdGuiSimpleTextVisual";}
dagor::script::PropertyAccess& StdGuiSimpleTextVisual::properties() {
    if(!alive())throw std::logic_error("deleted StdGuiSimpleTextVisual properties");
    if(!textProperties_.get()) {
        auto* descriptor=new TextProperties(*this,GuiVisual::properties());textProperties_.reset(descriptor,descriptor);
    }
    return *textProperties_.get();
}
StdGuiSimpleTextVisual* readStdGuiSimpleTextVisualLua(lua_State* L,int i) {
    auto* value=readGuiVisualLua(L,i);if(!value)return nullptr;
    auto* text=dynamic_cast<StdGuiSimpleTextVisual*>(value);
    if(!text)luaL_typerror(L,i,"StdGuiSimpleTextVisual");return text;
}
int registerStdGuiSimpleTextVisualLuaBindings(lua_State* L) {
    (void)Context(L);registerGuiVisualLuaClass(L,"StdGuiSimpleTextVisual","GuiVisual",New);return 0;
}
}
namespace lrc::gui {
namespace {
void RequireFonts(GuiSimpleTextLuaContext& context) {
    const auto& catalog=context.measurement.fonts.catalog;
    if(catalog.count<=0||!catalog.data)throw std::logic_error("SimpleText requires a live GUI font catalog");
    const auto* fonts=reinterpret_cast<const GuiTextFont*>(catalog.data);
    for(int i=0;i<catalog.count;++i)
        if(fonts[i].font.glyphs.count<256||!fonts[i].font.glyphs.data)
            throw std::logic_error("SimpleText requires 256 real GUI glyph records per font");
}
const char* TextProperties::getString(int i) const {
    if(i==6)return owner_.text();
    if(i==7) {
        auto& state=owner_.textContext();
        auto* allocator=owner_.context().visual.currentStrings;
        if(!allocator)throw std::logic_error("SimpleText font-name string allocator is not bound");
        return GuiTextFontNameCStr(GetGuiTextFontName(state.measurement.fonts,state.fontNames,*allocator,owner_.fontIndex));
    }
    return base_.getString(i);
}
bool TextProperties::setString(int i,const char* value) {
    if(i==6){owner_.setText(value);return true;}
    if(i==7) {
        auto& state=owner_.textContext();
        if(!state.lookup.compare)throw std::logic_error("SimpleText font lookup service is not bound");
        RequireFonts(state);
        auto index=FindGuiTextFont(state.measurement.fonts,state.lookup,value);
        owner_.setFont(index<0?0:index);return true;
    }
    return base_.setString(i,value);
}
}
StdGuiSimpleTextVisual::StdGuiSimpleTextVisual(GuiVisualLuaContext& visual,GuiSimpleTextLuaContext& text)
    :GuiVisual(visual),textContext_(text) {layout_.properties.virtualTable=0x9e90a0u;}
StdGuiSimpleTextVisual::~StdGuiSimpleTextVisual() noexcept(false) {
    if(text_) {
        auto* allocator=context_.visual.currentStrings;
        if(!allocator)throw std::logic_error("SimpleText destruction string allocator is not bound");
        allocator->release(allocator->context,text_);text_=nullptr;
    }
}
void StdGuiSimpleTextVisual::setText(const char* text) {
    if(!alive())throw std::logic_error("deleted SimpleText");
    auto* allocator=context_.visual.currentStrings;
    if(!allocator)throw std::logic_error("SimpleText string allocator is not bound");
    if(text_){allocator->release(allocator->context,text_);text_=nullptr;}
    if(text) {
        const auto bytes=std::strlen(text)+1;
        if(bytes>UINT32_MAX)throw std::length_error("SimpleText string exceeds native size");
        text_=static_cast<char*>(allocator->allocate(allocator->context,static_cast<std::uint32_t>(bytes)));
        if(!text_)throw std::bad_alloc(); // explicit host failure, not native OOM parity
        std::memcpy(text_,text,bytes);
    }
    measure();
}
void StdGuiSimpleTextVisual::setFont(std::int32_t font) {
    if(!alive())throw std::logic_error("deleted SimpleText");fontIndex=font;measure();
}
void StdGuiSimpleTextVisual::measure() {
    if(!alive())throw std::logic_error("deleted SimpleText");
    RequireFonts(textContext_);
    auto state=textContext_.measurement;
    SelectGuiTextFont(state.fonts,fontIndex,fontKern);
    const auto bounds=MeasureGuiText(state,text_,-1); // copy borrowed global result immediately
    using namespace text_arithmetic;
    measuredWidth=LessOrUnordered(Load(bounds.right),Load(bounds.left))||Greater(Load(bounds.top),Load(bounds.bottom))
        ?0.0f:Store(Subtract(Load(bounds.right),Load(bounds.left)));
    GuiTextPoint metrics{};GetGuiTextFontMetrics(state.fonts,metrics,fontIndex);
    measuredHeight=metrics.y;
}
void StdGuiSimpleTextVisual::draw(void* drawingContext) {
    if(!alive())throw std::logic_error("cannot draw deleted SimpleText");
    if(layout_.properties.flags&1u)return;
    using namespace text_arithmetic;
    if(text_&&*text_&&Greater(Load(colorMultiplier),Load(0.0f))) {
        RequireFonts(textContext_);
        auto& drawing=textContext_.drawing;
        auto& bindings=textContext_.drawingBindings;
        if(!bindings.drawGlyph||!bindings.submit)throw std::logic_error("SimpleText real glyph/submit services are not bound");
        SelectGuiTextFont(textContext_.measurement.fonts,fontIndex,fontKern);
        const auto& rect=layout_.properties.geometry.rectangle;
        GuiTextPoint cursor{Aligned(rect.x,rect.width,measuredWidth,alignX,false),Aligned(rect.y,rect.height,measuredHeight,alignY,true)};
        SetGuiTextCursor(drawing.cursor,cursor);
        const auto color=MultipliedColor(textColor,colorMultiplier);SetGuiDrawColor(drawing.draw,color);
        DrawGuiText(drawing,bindings,text_,-1);
    }
    GuiVisual::draw(drawingContext); // text first, then ordinary children
}
void bindGuiSimpleTextLuaContext(lua_State* L,GuiSimpleTextLuaContext& context) {
    // Distinct catalogs or selected globals would measure one font and draw another.
    auto& m=context.measurement.fonts;auto& d=context.drawing.fonts;
    if(&m.catalog!=&d.catalog||&m.selectedIndex!=&d.selectedIndex||&m.selected!=&d.selected||&m.characterSpacing!=&d.characterSpacing)
        throw std::invalid_argument("SimpleText measurement/drawing require shared GUI font state");
    lua_pushlightuserdata(L,&contextKey);lua_pushlightuserdata(L,&context);lua_rawset(L,LUA_REGISTRYINDEX);
}
}
