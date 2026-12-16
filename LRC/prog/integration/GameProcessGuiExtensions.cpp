#include "GameProcessGuiExtensions.h"
#include "gui/GuiSliderRendererLua.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>
extern "C" {
#include "ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}

namespace lrc::game {
namespace {
using dagor::script::PropertyAccess;
using dagor::script::PropertyType;
GameProcessGuiExtensionServices* active = nullptr;
char contextKey;
GameProcessGuiExtensionServices& Context(lua_State* L) {
    lua_pushlightuserdata(L,&contextKey);lua_rawget(L,LUA_REGISTRYINDEX);
    auto* value=static_cast<GameProcessGuiExtensionServices*>(lua_touserdata(L,-1));lua_pop(L,1);
    if(!value)throw std::logic_error("GameProcessGuiExtensionServices is not bound");
    return *value;
}

// Host semantic implementation. The source scripts pass Windows-1251 bytes,
// as do the actual 256-byte font catalogs; wrapping never transcodes text.
class StdGuiTextVisual final : public gui::GuiVisual {
public:
    StdGuiTextVisual(gui::GuiVisualLuaContext& visual,gui::GuiSimpleTextLuaContext& text)
        :GuiVisual(visual),text_(text) {}
    const char* ClassName() const override {return "StdGuiTextVisual";}
    PropertyAccess& properties() override;
    void draw(void* drawingContext) override;
    void SetText(const char* value){bytes_=value?value:"";dirty_=true;}
    const char* Text() const noexcept{return bytes_.c_str();}
    void SetFont(const char* value) {
        RequireFonts();
        if(!text_.lookup.compare)throw std::logic_error("StdTextVisual font lookup is not bound");
        const auto index=gui::FindGuiTextFont(text_.measurement.fonts,text_.lookup,value?value:"");
        font_=index<0?0:index;dirty_=true;
    }
    const char* Font() {
        auto* allocator=context_.visual.currentStrings;
        if(!allocator)throw std::logic_error("StdTextVisual font-name allocator is not bound");
        return gui::GuiTextFontNameCStr(gui::GetGuiTextFontName(
            text_.measurement.fonts,text_.fontNames,*allocator,font_));
    }
    std::uint32_t color=0xff000000u;
    float alignX=0,alignY=0;
    bool clip=false; //005E7184: native +110, exposed by 005E738C/005E7530
private:
    struct Line {
        std::size_t start,length;
        float width;
        std::size_t firstFragment=0, fragmentCount=0;
    };
    struct Fragment {std::size_t start,length;float offset;bool hasPipe;};
    void RequireFonts() const {
        const auto& catalog=text_.measurement.fonts.catalog;
        if(!catalog.data||catalog.count<1)
            throw std::logic_error("StdTextVisual requires the original GUI fonts");
        const auto* fonts=reinterpret_cast<const gui::GuiTextFont*>(catalog.data);
        for(int n=0;n<catalog.count;++n)
            if(!fonts[n].font.glyphs.data||fonts[n].font.glyphs.count<256)
                throw std::logic_error("StdTextVisual requires actual 256-glyph font data");
    }
    float Width(std::size_t start,std::size_t length) {
        if(!length)return 0;
        if(length>static_cast<std::size_t>(INT32_MAX))throw std::length_error("StdTextVisual line too long");
        const auto bounds=gui::MeasureGuiText(text_.measurement,bytes_.data()+start,
            static_cast<std::int32_t>(length));
        return bounds.right>=bounds.left?bounds.right-bounds.left:0;
    }
    void Reflow(float width);
    gui::GuiSimpleTextLuaContext& text_;
    std::string bytes_;
    std::vector<Line> lines_;
    std::vector<Fragment> markedFragments_;
    dagor::script::PropertyCache properties_;
    int font_=0;
    float wrappedWidth_=std::numeric_limits<float>::quiet_NaN();
    float ascent_=0, lineAdvance_=0;
    bool dirty_=true;
};

float ReadAlignment(const char* value,bool vertical) {
    if(!value)return 0;
    if(std::strcmp(value,"center")==0)return 0;
    if(std::strcmp(value,vertical?"top":"left")==0)return -1;
    if(std::strcmp(value,vertical?"bottom":"right")==0)return 1;
    char* end=nullptr;const float numeric=std::strtof(value,&end);
    if(end!=value&&!*end&&std::isfinite(numeric))return numeric;
    throw std::invalid_argument("StdTextVisual alignment must be left/center/right, top/center/bottom, or a number");
}
class TextProperties final : public foundation::DObject,public PropertyAccess {
public:
    TextProperties(StdGuiTextVisual& owner,PropertyAccess& base)
        :DObject(owner.context().visual.objects),owner_(owner),base_(base) {}
    const char* ClassName() const override{return "PropertiesAccess";}
    void pushObjectLua(lua_State* L) override{gui::pushGuiVisualLua(L,&owner_);}
    int count() const override{return 11;}
    PropertyType type(int i) const override{
        if(i<5)return base_.type(i);
        if(i==6)return PropertyType::Color;
        if(i==10)return PropertyType::Boolean;
        return i>=5&&i<10?PropertyType::String:PropertyType::Missing;
    }
    const char* name(int i) const override{
        const char* names[]{"text","baseTextColor","baseFont","baseAlignX","baseAlignY"};
        return i<5?base_.name(i):i<10?names[i-5]:i==10?"clip":nullptr;
    }
    bool getBoolean(int i) const override{return i==10?owner_.clip:base_.getBoolean(i);}
    bool setBoolean(int i,bool v) override{
        if(i!=10)return base_.setBoolean(i,v);owner_.clip=v;return true;
    }
    PropertyAccess* getObject(int i) const override{return base_.getObject(i);}
    std::uint32_t getColor(int i) const override{return i==6?owner_.color:base_.getColor(i);}
    bool setColor(int i,std::uint32_t v) override{
        if(i!=6)return base_.setColor(i,v);owner_.color=v;return true;
    }
    const char* getString(int i) const override{
        if(i==5)return owner_.Text();
        if(i==7)return owner_.Font();
        if(i==8)return owner_.alignX<0?"left":owner_.alignX>0?"right":"center";
        if(i==9)return owner_.alignY<0?"top":owner_.alignY>0?"bottom":"center";
        return base_.getString(i);
    }
    bool setString(int i,const char* v) override{
        if(i==5)owner_.SetText(v);
        else if(i==7)owner_.SetFont(v);
        else if(i==8)owner_.alignX=ReadAlignment(v,false);
        else if(i==9)owner_.alignY=ReadAlignment(v,true);
        else return base_.setString(i,v);
        return true;
    }
private:
    StdGuiTextVisual& owner_;
    PropertyAccess& base_;
};
PropertyAccess& StdGuiTextVisual::properties() {
    if(!alive())throw std::logic_error("deleted StdGuiTextVisual properties");
    if(!properties_.get()){
        auto* descriptor=new TextProperties(*this,GuiVisual::properties());
        properties_.reset(descriptor,descriptor);
    }
    return *properties_.get();
}
void StdGuiTextVisual::Reflow(float width) {
    RequireFonts();
    if(!dirty_&&wrappedWidth_==width)return;
    gui::SelectGuiTextFont(text_.measurement.fonts,font_,0);
    gui::GuiTextPoint metrics{};
    gui::GetGuiTextFontMetrics(text_.measurement.fonts,metrics,font_);
    ascent_=metrics.y;
    // 005E47EB advances rows using the separate metric at 005CFC40.
    lineAdvance_=static_cast<float>(gui::GetGuiTextFontMetric30(text_.measurement.fonts,font_));
    if(!(lineAdvance_>0)||!std::isfinite(lineAdvance_))throw std::logic_error("StdTextVisual font has no line advance");
    lines_.clear();
    markedFragments_.clear();
    const float limit=std::isfinite(width)&&width>0?width:std::numeric_limits<float>::infinity();
    std::size_t paragraph=0;
    while(paragraph<=bytes_.size()) {
        const auto newline=bytes_.find_first_of("\r\n",paragraph);
        const auto end=newline==std::string::npos?bytes_.size():newline;
        auto position=paragraph;
        if(position==end)lines_.push_back({position,0,0});
        while(position<end) {
            std::size_t fit=position,lastSpace=std::string::npos;
            for(auto n=position;n<end;++n){
                if(bytes_[n]==' '||bytes_[n]=='\t')lastSpace=n;
                if(Width(position,n-position+1)>limit&&n>position)break;
                fit=n+1;
            }
            auto cut=fit;
            if(fit<end&&lastSpace!=std::string::npos&&lastSpace>position&&lastSpace<=fit)cut=lastSpace;
            if(cut<=position)cut=position+1; // long words always make progress
            auto visibleEnd=cut;
            while(visibleEnd>position&&(bytes_[visibleEnd-1]==' '||bytes_[visibleEnd-1]=='\t'))--visibleEnd;
            lines_.push_back({position,visibleEnd-position,Width(position,visibleEnd-position)});
            position=cut;
            while(position<end&&(bytes_[position]==' '||bytes_[position]=='\t'))++position;
        }
        if(newline==std::string::npos)break;
        paragraph=newline+1;
        if(bytes_[newline]=='\r'&&paragraph<bytes_.size()&&bytes_[paragraph]=='\n')++paragraph;
    }
    // For source-marked rows, retain the native raw word widths and one
    // space between fragments. The visible space inside a word may be wider.
    for(auto& line:lines_){
        const auto text=std::string_view(bytes_).substr(line.start,line.length);
        if(text.find('|')==std::string_view::npos)continue;
        line.firstFragment=markedFragments_.size();
        line.width=0;
        for(auto start=text.find_first_not_of(" \t");start!=std::string_view::npos;){
            const auto space=text.find_first_of(" \t",start);
            const auto word=text.substr(start,space-start);
            if(line.width>0)line.width+=metrics.x;
            markedFragments_.push_back({line.start+start,word.size(),line.width,
                word.find('|')!=std::string_view::npos});
            line.width+=Width(line.start+start,word.size());
            if(space==std::string_view::npos)break;
            start=text.find_first_not_of(" \t",space);
        }
        line.fragmentCount=markedFragments_.size()-line.firstFragment;
    }
    wrappedWidth_=width;dirty_=false;
}
void StdGuiTextVisual::draw(void* drawingContext) {
    if(!alive())throw std::logic_error("cannot draw deleted StdGuiTextVisual");
    if(layout_.properties.flags&1u)return;
    if(!bytes_.empty()) {
        if(!text_.drawingBindings.drawGlyph||!text_.drawingBindings.submit)
            throw std::logic_error("StdTextVisual glyph drawing is not bound");
        const auto& rect=layout_.properties.geometry.rectangle;
        Reflow(rect.width);
        gui::SelectGuiTextFont(text_.measurement.fonts,font_,0);
        // 005E57D6 aligns the first baseline against the first row's ascent
        // and the last row's baseline offset. Empty first rows add no ascent.
        const double firstAscent=lines_.front().length?ascent_:0.0;
        const double lastOffset=(lines_.size()-1)*static_cast<double>(lineAdvance_);
        const double top=rect.y-1.0+firstAscent;
        const double bottom=rect.y+static_cast<double>(rect.height)-1.0-lastOffset;
        const double center=(top+bottom+1.0)*.5;
        const double aligned=alignY<0?center+alignY*(center-top):center+alignY*(bottom-center);
        const float firstBaseline=static_cast<float>(std::floor(aligned+.5));
        gui::SetGuiDrawColor(text_.drawing.draw,color);
        std::string visible;
        for(std::size_t row=0;row<lines_.size();++row){
            const auto& line=lines_[row];
            const float y=firstBaseline+lineAdvance_*static_cast<float>(row);
            // 005E6E23 skips baselines above the visual and stops at its bottom.
            if(clip&&y<rect.y)continue;
            if(clip&&y>=rect.y+rect.height)break;
            if(!line.fragmentCount){
                const float x=std::floor(rect.x+(rect.width-line.width)*(alignX+1)*.5f+.5f);
                gui::SetGuiTextCursor(text_.drawing.cursor,{x,y});
                gui::DrawGuiText(text_.drawing,text_.drawingBindings,bytes_.data()+line.start,
                    static_cast<std::int32_t>(line.length));
                continue;
            }
            const float x=rect.x+std::floor((rect.width-line.width)*(alignX+1)*.5f+.5f);
            for(std::size_t n=0;n<line.fragmentCount;++n){
                const auto& fragment=markedFragments_[line.firstFragment+n];
                auto text=std::string_view(bytes_).substr(fragment.start,fragment.length);
                // 005E5928 substitutes pipes after establishing each word's
                // position. Its rendered width does not move the next word.
                if(fragment.hasPipe){
                    visible.assign(text);
                    std::replace(visible.begin(),visible.end(),'|',' ');
                    text=visible;
                }
                gui::SetGuiTextCursor(text_.drawing.cursor,{x+fragment.offset,y});
                gui::DrawGuiText(text_.drawing,text_.drawingBindings,text.data(),
                    static_cast<std::int32_t>(text.size()));
            }
        }
    }
    GuiVisual::draw(drawingContext);
}
void Field(lua_State* L,int table,const char* name,lua_CFunction callback){
    lua_pushstring(L,name);lua_pushcfunction(L,callback);lua_rawset(L,table);
}
void CopyField(lua_State* L,int destination,int source,const char* name){
    lua_pushstring(L,name);lua_pushstring(L,name);lua_rawget(L,source);lua_rawset(L,destination);
}
gui::StdGuiTextEditRenderer* Renderer(lua_State* L){
    auto* value=dynamic_cast<gui::StdGuiTextEditRenderer*>(gui::readGuiRendererFactoryLua(L,1));
    if(!value)luaL_typerror(L,1,"StdGuiTextEditRenderer");return value;
}
int RendererToString(lua_State* L){
    char text[96];std::snprintf(text,sizeof(text),"<StdGuiTextEditRenderer (%p)>",Renderer(L));
    lua_pushstring(L,text);return 1;
}
int GetCursor(lua_State* L){
    const char value[]={static_cast<char>(Renderer(L)->CursorCharacter()),0};
    lua_pushstring(L,value);return 1;
}
int SetCursor(lua_State* L){
    const char* value=luaL_checkstring(L,2);
    if(!value[0]||value[1])return luaL_error(L,"cursor must be one font byte");
    Renderer(L)->SetCursorCharacter(static_cast<std::uint8_t>(value[0]));return 0;
}
}
GameProcessGuiExtensionServices::GameProcessGuiExtensionServices(gui::GuiVisualLuaContext& visual,
    gui::GuiSimpleTextLuaContext& text,foundation::DObjectRegistry& objects,
    gui::GuiTextEditRendererServices& textEdit)
    :visuals_(visual),text_(text),objects_(objects),textEdit_(textEdit) {}
GameProcessGuiExtensionServices::~GameProcessGuiExtensionServices(){if(active==this)active=nullptr;}
void GameProcessGuiExtensionServices::Activate(){
    if(active&&active!=this)throw std::logic_error("GUI extension services already active");active=this;
}
void GameProcessGuiExtensionServices::Bind(lua_State* L){
    if(!L)throw std::invalid_argument("Cannot bind GUI extensions to a null Lua state");
    lua_pushlightuserdata(L,&contextKey);lua_pushlightuserdata(L,this);lua_rawset(L,LUA_REGISTRYINDEX);
}
int GameProcessGuiExtensionServices::NewTextVisual(lua_State* L){
    lua_remove(L,1);auto& context=Context(L);
    auto* visual=new StdGuiTextVisual(context.visuals_,context.text_);
    try{gui::pushOwnedGuiVisualLua(L,visual);}catch(...){delete visual;throw;}return 1;
}
int GameProcessGuiExtensionServices::NewTextEditRenderer(lua_State* L){
    lua_remove(L,1);auto& context=Context(L);
    // The native ctor leaves this byte indeterminate. A defined host caret is
    // required by the true renderer; callers may replace it with setCursorChar.
    auto* renderer=new gui::StdGuiTextEditRenderer(context.objects_,context.textEdit_,'|');
    try{gui::pushGuiRendererFactoryLua(L,renderer);}catch(...){delete renderer;throw;}return 1;
}
int GameProcessGuiExtensionServices::RegisterTextVisual(lua_State* L){
    (void)Context(L);gui::registerGuiVisualLuaClass(L,"StdGuiTextVisual","GuiVisual",NewTextVisual);return 0;
}
int GameProcessGuiExtensionServices::RegisterTextEditRenderer(lua_State* L){
    (void)Context(L);
    lua_getglobal(L,"StdGuiTextEditRenderer");const bool exists=!lua_isnil(L,-1);lua_pop(L,1);
    if(exists)return luaL_error(L,"StdGuiTextEditRenderer is already registered");
    lua_getglobal(L,"GuiRenderer");
    if(!lua_istable(L,-1))return luaL_error(L,"GuiRenderer must precede StdGuiTextEditRenderer");
    const int base=lua_gettop(L);
    lua_newtable(L);const int methods=lua_gettop(L);
    lua_pushnil(L);while(lua_next(L,base)){
        lua_pushvalue(L,-2);lua_pushvalue(L,-2);lua_rawset(L,methods);lua_pop(L,1);
    }
    Field(L,methods,"new",NewTextEditRenderer);
    Field(L,methods,"getCursorChar",GetCursor);Field(L,methods,"setCursorChar",SetCursor);
    luaL_newmetatable(L,"StdGuiTextEditRenderer");const int meta=lua_gettop(L);
    luaL_getmetatable(L,"GuiRenderer");const int baseMeta=lua_gettop(L);
    for(const char* name:{"__eq","__index","__newindex","__gc"})CopyField(L,meta,baseMeta,name);
    lua_pop(L,1);Field(L,meta,"__tostring",RendererToString);
    lua_pushliteral(L,"__name");lua_pushliteral(L,"StdGuiTextEditRenderer");lua_rawset(L,meta);
    lua_pushliteral(L,"__parent");lua_pushliteral(L,"GuiRenderer");lua_rawset(L,meta);
    lua_pushliteral(L,"__metatable");lua_pushvalue(L,methods);lua_rawset(L,meta);
    lua_newtable(L);Field(L,lua_gettop(L),"__call",NewTextEditRenderer);lua_setmetatable(L,methods);
    lua_pushvalue(L,methods);lua_setglobal(L,"StdGuiTextEditRenderer");
    lua_pop(L,3);return 0;
}
}
