#include "GameGuiConsoleList.h"
#include "GameLuaStrings.h"
#include "gui/WidgetConstruction.h"
#include "gui/WidgetDestruction.h"
#include "gui/StdGuiBoxVisualLua.h"
#include "gui/GuiSliderRendererLua.h"
#include "gui/GuiTextArithmetic.h"
#include "ScriptSys/LuaObjectBinding.h"
extern "C" {
#include "ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
GameGuiConsoleListServices* activeList=nullptr;
using Access=dagor::script::PropertyAccess;
using Type=dagor::script::PropertyType;
class ListAccess final:public foundation::DObject,public Access {
public:
    explicit ListAccess(GameGuiConsoleList& owner):DObject(owner.context().descriptors),owner_(owner) {
        auto base=gui::createGuiNodePropertyDescriptor(owner);base_.reset(base.access,base.owner);
    }
    const char* ClassName() const override {return "PropertiesAccess";}
    int count() const override {return 13;}
    Type type(int i) const override {
        if(i==8)return Type::Color;if(i==9)return Type::String;
        if(i>=10&&i<=12)return Type::Real;return base_.get()->type(i);
    }
    const char* name(int i) const override {
        static const char* names[]{"textColor","font","borderX","borderY","textSpacing"};
        return i>=8&&i<=12?names[i-8]:base_.get()->name(i);
    }
    float getReal(int i) const override {
        auto& r=owner_.listRecord();if(i==10)return r.borderX;if(i==11)return r.borderY;
        if(i==12)return r.textSpacing;return base_.get()->getReal(i);
    }
    bool setReal(int i,float value) override {
        auto& r=owner_.listRecord();
        //00611c4c leaves dirty unchanged for border writes.
        if(i==10){r.borderX=value;return true;}if(i==11){r.borderY=value;return true;}
        if(i==12){if(r.textSpacing!=value){r.textSpacing=value;r.dirty=1;}return true;}
        return base_.get()->setReal(i,value);
    }
    std::uint32_t getColor(int i) const override {return i==8?owner_.listRecord().color:base_.get()->getColor(i);}
    bool setColor(int i,std::uint32_t value) override {
        if(i==8){owner_.listRecord().color=value;return true;}return base_.get()->setColor(i,value);
    }
    const char* getString(int i) const override {return i==9?owner_.Font():base_.get()->getString(i);}
    bool setString(int i,const char* value) override {
        if(i==9){owner_.SetFont(value);return true;}return base_.get()->setString(i,value);
    }
    bool getBoolean(int i) const override {return base_.get()->getBoolean(i);}
    bool setBoolean(int i,bool value) override {return base_.get()->setBoolean(i,value);}
    Access* getObject(int i) const override {return base_.get()->getObject(i);}
    void pushObjectLua(lua_State* lua) override {PushGameGuiNodeLua(lua,&owner_);}
private:
    GameGuiConsoleList& owner_;dagor::script::PropertyCache base_;
};
void field(lua_State* lua,int table,const char* name,lua_CFunction fn) {
    lua_pushstring(lua,name);lua_pushcfunction(lua,fn);lua_rawset(lua,table);
}
void copyTable(lua_State* lua,int from,int to) {
    lua_pushnil(lua);while(lua_next(lua,from)) {
        lua_pushvalue(lua,-2);lua_pushvalue(lua,-2);lua_rawset(lua,to);lua_pop(lua,1);
    }
}
GameGuiConsoleList& listSelf(lua_State* lua) {
    auto* node=dynamic_cast<GameGuiConsoleList*>(ReadGameGuiNodeLua(lua,1));
    if(!node){luaL_error(lua,"GuiConsoleList receiver required");throw std::logic_error("Lua error returned");}
    return *node;
}
int newList(lua_State* lua) {
    lua_remove(lua,1);PushGameGuiNodeLua(lua,new GameGuiConsoleList(GameGuiConsoleListServices::Required()),true);return 1;
}
int pushItem(lua_State* lua){listSelf(lua).Append(lua_tostring(lua,2));return 0;}
int removeItem(lua_State* lua){listSelf(lua).RemoveFirst();return 0;}
int clearAll(lua_State* lua){listSelf(lua).Clear();return 0;}
int scrollUp(lua_State* lua){listSelf(lua).Scroll(static_cast<float>(lua_tonumber(lua,2)));return 0;}
int scrollDown(lua_State* lua){listSelf(lua).Scroll(-static_cast<float>(lua_tonumber(lua,2)));return 0;}
int tostringList(lua_State* lua) {
    auto* node=ReadGameGuiNodeLua(lua,1);GameLuaString text;
    if(node) {
        const char* name=node->context().destruction.objectNames->Name(static_cast<std::int32_t>(node->record().opaque190));
        const std::int32_t args[]{static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(&node->record())),
            static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(name))};
        lrc_score_host::formatString(&text.value,0x200,"<GuiConsoleList (%X) '%s'>",args);
    }else text.Assign("<GuiConsoleList (NULL)>");
    lua_pushstring(lua,text.CStr());return 1;
}
void updateDrawVisual(gui::GuiVisual* visual,gui::WidgetEventFallbackRecord& widget,
    events::EventRecord& event,gui::WidgetEventFallbackContext& host) {
    if(!visual)return;
    host.updateVisual(host.context,visual,widget.metrics,widget.geometry);
    host.drawVisual(host.context,visual,event);
}
}
void GameGuiConsoleListServices::Activate() {
    if(activeList&&activeList!=this)throw std::logic_error("Console list services already active");activeList=this;
}
void GameGuiConsoleListServices::Deactivate() noexcept {if(activeList==this)activeList=nullptr;}
GameGuiConsoleListServices& GameGuiConsoleListServices::Required() {
    if(!activeList)throw std::logic_error("Console list services are not composed");return *activeList;
}
struct GameGuiConsoleList::Storage {
    GameGuiConsoleListServices& self;
    NativeGameGuiConsoleListRecord* native=nullptr;
    bool constructed=false,releaseReservation=true;
    explicit Storage(GameGuiConsoleListServices& services):self(services) {
        auto& f=GameFoundationBridge::Required();auto* allocator=f.RequiredDefaultAllocator();
        native=static_cast<NativeGameGuiConsoleListRecord*>(allocator->methods->allocate(allocator,0x1e0));
        if(!native)throw std::bad_alloc();
        try {
            auto& r=*native;gui::ConstructDefaultBaseWidget(r.node,self.controls.nodes.events);
            r.node.virtualTable=GameGuiConsoleListTable;
            r.lines.strings={};r.lines.allocator=&f.CapturedAllocator(f.RequiredScoreAllocator());
            r.scroll=0;r.font=0;r.borderX=4;r.borderY=4;r.color=0xffffffffu;r.textSpacing=4;r.dirty=1;
            //0060e448 leaves Lua marker, totalHeight and padding untouched.
            constructed=true;
        }catch(...){f.ReleaseAnyMemory(native);native=nullptr;throw;}
    }
    void Destroy() {
        constructed=false;native->node.virtualTable=GameGuiConsoleListTable;
        struct BaseCleanup {Storage& s;~BaseCleanup() noexcept(false) {
            gui::DestroyBaseWidget(s.native->node,s.self.controls.nodes.destruction);
        }} base{*this};
        ClearGameGuiConsoleLines(*native);
    }
    ~Storage() noexcept(false) {
        if(constructed)Destroy();
        if(native&&releaseReservation)GameFoundationBridge::Required().ReleaseAnyMemory(native);
    }
};
GameGuiConsoleList::GameGuiConsoleList(GameGuiConsoleListServices& self)
    :GameGuiConsoleList(self,std::make_shared<Storage>(self)) {}
GameGuiConsoleList::GameGuiConsoleList(GameGuiConsoleListServices& self,std::shared_ptr<Storage> storage)
    :GuiNode(self.controls.nodes,std::shared_ptr<gui::WidgetEventFallbackRecord>(storage,&storage->native->node),
        [](gui::WidgetEventFallbackRecord&,void* p){static_cast<Storage*>(p)->Destroy();},storage.get()),storage_(storage.get()) {}
GameGuiConsoleList::~GameGuiConsoleList() noexcept(false){propertyCache().reset(nullptr,nullptr);}
NativeGameGuiConsoleListRecord& GameGuiConsoleList::listRecord() noexcept {return *storage_->native;}
void GameGuiConsoleList::RetainNativeReservation() noexcept {storage_->releaseReservation=false;}
void GameGuiConsoleList::setLuaWrapperOwned(bool value){listRecord().luaOwned=value?1:0;}
std::int32_t GameGuiConsoleList::acquireHandlerClass() {
    auto id=storage_->self.listClass;context().handlerNames->AddRef(id);return id;
}
bool GameGuiConsoleList::isHandlerClass(std::int32_t id) {
    if(id==storage_->self.listClass){if(id!=-1)context().handlerNames->Release(id);return true;}
    return GuiNode::isHandlerClass(id);
}
std::int32_t GameGuiConsoleList::dispatch(events::EventRecord& event) {return storage_->self.controls.Dispatch(record(),event);}
dagor::script::PropertyAccess& GameGuiConsoleList::properties() {
    auto& cache=propertyCache();if(!cache.get()){auto* access=new ListAccess(*this);cache.reset(access,access);}return *cache.get();
}
void GameGuiConsoleList::Append(const char* text){AppendGameGuiConsoleText(listRecord(),context().strings,text);}
void GameGuiConsoleList::RemoveFirst(){RemoveFirstGameGuiConsoleLine(listRecord());}
void GameGuiConsoleList::Clear(){ClearGameGuiConsoleLines(listRecord());}
void GameGuiConsoleList::Replace(const console::ConsoleStringArray& source){ReplaceGameGuiConsoleLines(listRecord(),source);}
void GameGuiConsoleList::Scroll(float value){ScrollGameGuiConsoleLines(listRecord(),value);}
void GameGuiConsoleList::SetFont(const char* name) {
    auto& drawing=storage_->self.drawing;auto& text=drawing.Text();
    const auto found=gui::FindGuiTextFont(drawing.Fonts(),text.lookup,name?name:"");
    const auto font=found<0?0:found;auto& r=listRecord();if(r.font!=font){r.font=font;r.dirty=1;}
}
const char* GameGuiConsoleList::Font() const {
    auto& drawing=storage_->self.drawing;
    return gui::GuiTextFontNameCStr(gui::GetGuiTextFontName(drawing.Fonts(),drawing.Text().fontNames,
        *storage_->self.controls.nodes.strings,storage_->native->font));
}
GameGuiConsoleList& ResolveGameGuiConsoleList(gui::ConsoleListRecord* raw) {
    if(!raw)throw std::logic_error("Console list has not been initialized");
    auto& self=GameGuiConsoleListServices::Required();
    auto* owner=dynamic_cast<GameGuiConsoleList*>(&self.controls.Node(reinterpret_cast<gui::WidgetEventFallbackRecord&>(*raw)));
    if(!owner)throw std::logic_error("Console list record lacks its complete owner");return *owner;
}
GameGuiConsoleListRenderer::GameGuiConsoleListRenderer(GameGuiConsoleListServices& self)
    :GuiRendererFactory(self.controls.nodes.descriptors,0x009ee3e0),services_(self) {}
void GameGuiConsoleListRenderer::Draw(gui::WidgetEventFallbackRecord& widget,events::EventRecord& event,
    gui::WidgetEventFallbackContext& host) {
    namespace math=gui::text_arithmetic;
    auto& owner=ResolveGameGuiConsoleList(reinterpret_cast<gui::ConsoleListRecord*>(&widget));auto& r=owner.listRecord();
    updateDrawVisual(BackVisual(),widget,event,host);
    if(widget.firstVisual)host.drawVisual(host.context,widget.firstVisual,event);
    //00611790 dispatches a fresh coordinate event before measuring/scissoring.
    services_.controls.Emit(widget,host.classes.coordinate,0,false);
    auto& drawing=services_.drawing;gui::GuiTextPoint metrics{};
    gui::GetGuiTextFontMetrics(drawing.Fonts(),metrics,r.font);
    RecalculateGameGuiConsoleScroll(r,metrics.y);
    gui::SetGuiDrawColor(drawing.DrawGlobals(),r.color);gui::SelectGuiTextFont(drawing.Fonts(),r.font,0);
    const auto& box=widget.geometry.rectangle;
    const auto x=math::AddMemory(math::Load(box.x),r.borderX);
    const auto y=math::AddMemory(math::Load(box.y),r.borderY);
    const auto width=math::SubtractFromMemory(box.width,math::Multiply(math::Load(2.f),math::Load(r.borderX)));
    const auto height=math::Store(math::SubtractFromMemory(box.height,math::Multiply(math::Load(2.f),math::Load(r.borderY))));
    gui::GuiTextRectangle clip{math::Store(x),math::Store(y),math::Store(math::Add(x,width)),math::Store(math::AddMemory(y,height))};
    auto clips=drawing.Clips();gui::NormalizeGuiRectangle(clip,clips.swapScratch);
    gui::PushGuiClipRectangle(clips,drawing.ClipBindings(),&clip);
    try {
        gui::GetGuiTextFontMetrics(drawing.Fonts(),metrics,r.font);
        const auto step=math::Store(math::AddMemory(math::Load(metrics.y),r.textSpacing));
        auto position=math::Store(math::Subtract(math::AddMemory(math::Load(height),r.scroll),math::Load(r.borderY)));
        for(auto index=r.lines.strings.count;--index>=0;) {
            gui::SetGuiTextCursor(drawing.TextDrawing().cursor,{math::Store(x),math::Store(math::AddMemory(y,position))});
            const auto& line=reinterpret_cast<const console::ConsoleStoredString*>(r.lines.strings.data)[index];
            gui::DrawGuiText(drawing.TextDrawing(),drawing.TextBindings(),
                line.bytes.data&&line.bytes.count>0?reinterpret_cast<const char*>(line.bytes.data):"",-1);
            position=math::Store(math::Subtract(math::Load(position),math::Load(step)));
        }
    }catch(...){gui::PopGuiClipRectangle(clips,drawing.ClipBindings());throw;}
    gui::PopGuiClipRectangle(clips,drawing.ClipBindings());
    updateDrawVisual(FrontVisual(),widget,event,host);
    if(widget.secondVisual)host.drawVisual(host.context,widget.secondVisual,event);
}
int RegisterGameGuiConsoleListLua(lua_State* lua) {
    //The patched base table supplies the same native-record wrapper, property,
    //hierarchy, handler and deletion protocols used by all other game controls.
    lua_getglobal(lua,"GuiNode");if(!lua_istable(lua,-1))throw std::logic_error("GuiNode must precede GuiConsoleList");
    const auto base=lua_gettop(lua);lua_newtable(lua);const auto methods=lua_gettop(lua);copyTable(lua,base,methods);
    field(lua,methods,"new",newList);field(lua,methods,"pushItem",pushItem);field(lua,methods,"removeItem",removeItem);
    field(lua,methods,"clearAll",clearAll);field(lua,methods,"scrollUp",scrollUp);field(lua,methods,"scrollDown",scrollDown);
    lua_pushvalue(lua,methods);lua_setglobal(lua,"GuiConsoleList");
    luaL_getmetatable(lua,"GuiNode");const auto baseMeta=lua_gettop(lua);
    luaL_newmetatable(lua,"GuiConsoleList");const auto meta=lua_gettop(lua);copyTable(lua,baseMeta,meta);
    lua_pushliteral(lua,"__name");lua_pushliteral(lua,"GuiConsoleList");lua_rawset(lua,meta);
    lua_pushliteral(lua,"__parent");lua_pushliteral(lua,"GuiNode");lua_rawset(lua,meta);
    lua_pushliteral(lua,"__metatable");lua_pushvalue(lua,methods);lua_rawset(lua,meta);
    field(lua,meta,"__tostring",tostringList);
    lua_newtable(lua);field(lua,lua_gettop(lua),"__call",newList);lua_setmetatable(lua,methods);lua_pop(lua,4);
    auto& self=GameGuiConsoleListServices::Required();
    if(self.renderers.FindFactory("StdConsoleList"))return 0; //0060ff50 preserves an existing renderer
    auto* renderer=new GameGuiConsoleListRenderer(self);
    auto* back=new gui::StdGuiBoxVisual(self.visuals);
    back->backColor=0x800a1e40u;back->borderColor=0xc8808080u;back->borderThickness=1;
    auto& geometry=back->layout().properties.geometry;
    geometry.width.parentWidthPercent=100;geometry.height.parentHeightPercent=100;
    renderer->SetBackVisual(back);self.renderers.Add("StdConsoleList",renderer);
    return 0;
}
}
