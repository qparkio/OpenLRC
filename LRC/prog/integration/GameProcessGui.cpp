#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include "GameProcessGui.h"
#include "GameGuiConsoleComposition.h"
#include "GameState.h"
#include "../lifted/Lifted_race.h"
#include "GameGuiDrawPrimitives.h"
#include "GameGuiStandardStyles.h"
#include "GameProcessMovies.h"
#include "GameProcessGuiDrawing.h"
#include "GameProcessGuiExtensions.h"
#include "GameGuiControlNodes.h"
#include "GameGuiShortcutLua.h"
#include "GameGuiInputHub.h"
#include "GameGuiWindows.h"
#include "GameGuiManager.h"
#include "GameRaceGuiDialog.h"
#include "GameMenuVisualLifetime.h"
#include "GameGuiHotkeys.h"
#include "GameGuiShortcutDialog.h"
#include "GameFlyScene.h"
#include "GameSplashPainter.h"
#include "GameGuiSounds.h"
#include "GameApplicationStartup.h"
#include "GameApplicationFrame.h"
#include "GameCurrentScene.h"
#include "LrcLog.h"
#include "gui/GameMenuGuiServices.h"
#include "gui/GameMenuScene.h"
#include "gui/GameGuiVideoPlayer.h"
#include "gui/GuiDistanceLua.h"
#include "gui/GuiEventHandlerLua.h"
#include "gui/GuiEventLua.h"
#include "gui/GuiStartupBindings.h"
#include "gui/GuiButtonLua.h"
#include "gui/GuiButtonRendererLua.h"
#include "gui/GuiVisualListLua.h"
#include "gui/GuiVisualListControl.h"
#include "gui/GuiVisualListLayout.h"
#include "gui/GuiVisualListEventLua.h"
#include "gui/GuiVisualListRendererLua.h"
#include "gui/GuiTextEditLua.h"
#include "gui/StdGuiTextEditRenderer.h"
#include "gui/StdGuiPictureVisualLua.h"
#include "gui/StdGuiBoxVisualLua.h"
#include "gui/GuiHLSwitchVisualLua.h"
#include "gui/GuiMorphingVisualLua.h"
#include "gui/GuiBitmapFontLua.h"
#include "gui/GuiTextureTextVisualLua.h"
#include "gui/GuiSolidBoxHittester.h"
#include "gui/GuiRootInputLua.h"
#include "gui/WidgetMetricsComposition.h"
#include "ScriptSys/LuaMathValues.h"
#include "ScriptSys/DebugLuaBindings.h"
#include "ScriptSys/SystemLuaBindings.h"
#include "ScriptSys/ScriptRuntime.h"
#include "game/GameTrackStorage.h"
#include "native_dx9_driver_dispatch.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>
#include <windows.h>
extern "C" {
#include "ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}

namespace lrc::game {
namespace {
//The original Lua build passes lua_State in ECX to C functions, while the vendored VM pushes it on the stack.
//Each lifted Lua entry gets a thunk moving the stack argument into ECX before running the original body.
#define LRC_LIFTED_LUA_ENTRY(address) \
    __declspec(naked) int __cdecl LiftedLuaEntry##address(lua_State*) { __asm { mov ecx, dword ptr [esp + 4] } __asm { jmp lrcFn_##address } }
LRC_LIFTED_LUA_ENTRY(008747f4)
LRC_LIFTED_LUA_ENTRY(0087524c)
LRC_LIFTED_LUA_ENTRY(00876774)
#undef LRC_LIFTED_LUA_ENTRY
GameProcessGui* activeGui;
struct GuiLocale final:dagor::script::LocalizationHost {
    const char* getLocalizedText(const char* key) override {
        return GameApplicationStartupServices::Required().localization.Lookup(key);
    }
};
struct GuiScreen final:dagor::script::DebugScreenLog {
    void append(const char* text,std::uint32_t,std::uint32_t,std::uint32_t) override {
        LrcLog("[LUA SCREEN] %s\n",text?text:"");
    }
};
struct EventReference {
    events::EventRecord& event;foundation::GlobalNameMap& names;
    ~EventReference(){if(event.eventClass!=-1)names.Release(event.eventClass);}
};
// The existing Engine ChildrenAccess/VisualArrayAccess facades use the same
// native array contract (005E03C4, 00806A7C/84). Visual children contain layout
// pointers, so their +24 property endpoint must resolve the actual visual owner.
// This facade borrows that live header and uses the existing DObject reference
// registry and PropertyCache; its invalidation handle does not own the visual.
class VisualChildrenAccess final:public foundation::DObject,public dagor::script::PropertyAccess {
public:
    VisualChildrenAccess(foundation::DObjectRegistry& objects,gui::GuiVisual& visual,
        void* context,gui::GuiVisual* (*resolve)(void*,gui::WidgetLayoutNode*))
        :DObject(objects),owner_(visual.handle()),context_(context),resolve_(resolve) {}
    const char* ClassName() const override {return "PropertiesAccess";}
    bool isArray() const override {return true;}
    int count() const override {return Children().count;}
    dagor::script::PropertyType type(int) const override {return dagor::script::PropertyType::Object;}
    const char* name(int) const override {return nullptr;}
    int find(const char* value) const override {
        if(!value||!*value)return -1;
        char* end=nullptr;const auto index=std::strtol(value,&end,10);
        return *end?-1:static_cast<int>(index);
    }
    dagor::script::PropertyAccess* getObject(int index) const override {
        const auto& children=Children();
        if(index<0||index>=children.count)return nullptr;
        if(!children.data)throw std::logic_error("Visual children have no native array storage");
        gui::WidgetLayoutNode* layout=nullptr;
        std::memcpy(&layout,children.data+static_cast<std::size_t>(index)*sizeof(layout),sizeof(layout));
        if(!layout)return nullptr;
        auto* visual=resolve_(context_,layout);
        if(!visual||!visual->alive()||&visual->layout()!=layout)
            throw std::logic_error("Visual child has no live matching property owner");
        return &visual->properties();
    }
    bool readLua(lua_State* vm,dagor::script::LuaPropertyCodec* codec) override {
        return dagor::script::readArrayProperty(vm,*this,codec);
    }
    bool writeLua(lua_State* vm,dagor::script::LuaPropertyCodec* codec) override {
        return dagor::script::writeArrayProperty(vm,*this,codec);
    }
private:
    const foundation::RawStorage& Children() const {
        auto* visual=owner_?owner_->visual:nullptr;
        if(!visual||!visual->alive())throw std::logic_error("Visual child descriptor owner was deleted");
        return visual->layout().children;
    }
    std::shared_ptr<gui::GuiVisual::LuaHandle> owner_;
    void* context_;
    gui::GuiVisual* (*resolve_)(void*,gui::WidgetLayoutNode*);
};
}

struct GameProcessGui::State {
    static State* current;
    GameProcessFoundation& process;GameProcessInput& input;GameProcessVideo& video;GameProcessMovies& movies;
    foundation::ContainerAllocator* records;foundation::ContainerAllocator* strings;
    foundation::ContainerAllocator* objectsCell;
    foundation::ContainerAllocator* arrays;
    foundation::ObjectRegistryAllocator objectAllocation;
    foundation::DObjectRegistry objects;
    dagor::script::MathPropertyCodec codec;
    dagor::script::GameLuaRuntime lua;
    GameGuiConsoleHost console;GuiLocale locale;GuiScreen screen;
    dagor::script::GameRandom random;
    dagor::script::DebugLuaContext debug;
    dagor::script::SystemLuaContext system;
    dagor::script::GameLuaRegistrars registrars;
    GameProcessGuiDrawing drawing;
    foundation::GlobalNameMap* names;
    foundation::GlobalNameMap*& eventNames;
    events::HandlerClassState handlerClasses;
    foundation::GlobalNameMap* handlerNames=nullptr;
    foundation::GlobalNameMap* soundNames=nullptr;
    std::unique_ptr<foundation::GlobalNameMap> ownedSoundNames;
    std::map<std::uint32_t,std::int32_t> constants;
    std::map<std::string,std::int32_t> eventIds;
    std::int32_t nodeClass=-1,buttonClass=-1,listClass=-1,textEditClass=-1,sliderClass=-1,nodeListClass=-1,visualListExtClass=-1;
    std::int32_t coordinate=-1,draw=-1,hidden=-1,shown=-1,rootPc=-1,inputClass=-1,wheelUp=-1,wheelDown=-1;
    std::int32_t pre=-1,other=-1;
    std::int32_t& timeStep=raceFrame.get<std::int32_t, 0x8>();
    std::int32_t focusLost=-1,focusGained=-1,captureLost=-1,captureGained=-1;
    std::int32_t mouse=-1,keyboard=-1,processKeyboard=-1,hilite=-1,unhilite=-1;
    std::int32_t pressed=-1,released=-1,defaultPress=-1,defaultDouble=-1;
    std::int32_t itemsChanged=-1,itemSelected=-1,itemUnselected=-1,mouseOn=-1,mouseOff=-1,itemChosen=-1,itemClicked=-1,itemDoubleClicked=-1,scrolled=-1;
    std::int32_t textChanged=-1,textEnter=-1,sliderChanged=-1,sliderChanging=-1;
    std::int32_t cursorNormal=-1,cursorHidden=-1;
    gui::WidgetFocusContainer* selectedFocus=nullptr;
    gui::WidgetCaptureContainer* selectedCapture=nullptr;
    foundation::RawStorage& windows;
    NativeScoreAllocator* windowsAllocator=nullptr;
    std::uint32_t windowHandle=0;
    std::int32_t windowClass=-1;
    std::unique_ptr<events::EventHubLuaRuntime> hubLua;
    events::EventLuaContext eventLua;
    std::unique_ptr<gui::GuiEventHandlerLuaContext> handlers;
    std::unique_ptr<gui::GuiEventLuaContext> eventsLua;
    std::unique_ptr<gui::WidgetFocusContext> focus;
    std::unique_ptr<gui::WidgetCaptureContext> capture;
    std::unique_ptr<gui::WidgetEventFallbackContext> fallback;
    std::unique_ptr<gui::BaseWidgetEventComposition> dispatch;
    std::unique_ptr<gui::WidgetHierarchyContext> hierarchy;
    std::unique_ptr<gui::BaseWidgetMetricsComposition> metricOwner;
    std::unique_ptr<gui::WidgetMetricsUpdateContext> metrics;
    std::unique_ptr<gui::WidgetDestructionContext> destruction;
    std::unique_ptr<gui::WidgetTreeLookupContext> lookup;
    std::unique_ptr<gui::WidgetInputBridgeContext> inputBridge;
    std::unique_ptr<gui::GuiNodeLuaContext> nodes;
    std::unique_ptr<gui::WidgetVisualRuntime> visualRuntime;
    std::unique_ptr<gui::GuiVisualLuaContext> visuals;
    std::map<gui::GuiVisual::LuaHandle*,dagor::script::PropertyCache> visualChildProperties;
    std::unique_ptr<gui::GuiDistanceLuaContext> distance;
    std::unique_ptr<gui::GuiRendererLuaRegistry> renderers;
    gui::WidgetHookFactoryRecord solidToken{0x009e55d0};
    gui::WidgetHookFactoryRecord sliderHitToken{0x009e5520};
    std::array<gui::WidgetHookFactoryEntry,2> hitEntries{};
    foundation::RawStorage hitFactories{};
    std::unique_ptr<gui::GuiSolidBoxHittester> solid;
    std::unique_ptr<GameGuiSliderHittester> sliderHit;
    std::unique_ptr<gui::WidgetLuaHookConfigurationContext> hooks;
    std::unique_ptr<gui::GuiSliderRendererLuaContext> sliderRenderer;
    std::unique_ptr<gui::GuiButtonLifecycleContext> buttonLife;
    std::unique_ptr<gui::GuiButtonControlContext> buttonControl;
    std::unique_ptr<gui::GuiButtonLuaContext> buttons;
    std::unique_ptr<gui::GuiButtonRendererLuaContext> buttonRenderer;
    std::unique_ptr<gui::GuiVisualListLifecycleContext> listLife;
    std::unique_ptr<gui::GuiVisualListCoreContext> listCore;
    std::unique_ptr<gui::GuiVisualListScrollContext> listScroll;
    std::unique_ptr<gui::GuiVisualListControlContext> listControl;
    std::unique_ptr<gui::GuiVisualListLuaContext> lists;
    std::unique_ptr<gui::GuiVisualListRendererBridge> listViewBridge;
    std::unique_ptr<gui::GuiVisualListRendererLuaContext> listRenderer;
    std::unique_ptr<gui::GuiClipStackState> clips;
    struct ListViewBinding {
        gui::GuiVisualListCore* core=nullptr;
        gui::WidgetEventFallbackRecord* node=nullptr;
        std::unique_ptr<gui::GuiVisualListCoreRendererView> view;
    };
    std::map<gui::GuiVisualList*,ListViewBinding> listViews;
    std::unique_ptr<gui::GuiVisualListEventLuaContext> listEvents;
    std::unique_ptr<gui::GuiTextEditPropertiesContext> textProperties;
    std::unique_ptr<gui::GuiTextEditControlContext> textControls;
    std::unique_ptr<gui::GuiTextEditContext> textEditor;
    std::unique_ptr<gui::GuiTextEditLuaContext> textEdits;
    std::unique_ptr<gui::GuiTextEditRendererServices> textRenderer;
    std::unique_ptr<GameProcessGuiExtensionServices> extensions;
    input::KeyboardTranslationState translation{};
    input::Win32KeyboardTranslationApi translationApi;
    input::Win32TextInput textDriver;
    std::unique_ptr<gui::GuiPictureLuaContext> pictures;
    std::unique_ptr<gui::GuiRootInputLuaContext> rootInput;
    std::unique_ptr<GameGuiControlNodeServices> controls;
    std::unique_ptr<gui::GuiWindowContainerContext> windowContext;
    std::unique_ptr<GameGuiWindowServices> windowService;
    gui::GuiWindowContainer* container=nullptr;
    NativeGameGuiInputHub* inputHub=nullptr;
    std::unique_ptr<GameGuiInputHubServices> inputHubService;
    NativeGameGuiCursorManager* cursor=nullptr;
    std::unique_ptr<GameGuiManagerServices> cursorService;
    NativeMenuController& controller=raceHud.get<NativeMenuController, 0x50>();
    NativeMenuScene& scene=raceHud.get<NativeMenuScene, 0xb0>();
    ScoreNativeTable<NativeMenuRequest>& requests=raceShop.get<ScoreNativeTable<NativeMenuRequest>, 0x140>();
    NativeMenuDialog*& dialog=raceDialogs.get<NativeMenuDialog*, 0x2f4>();
    std::int32_t& dialogValue=raceDialogs.get<std::int32_t, 0x308>();
    std::uint8_t& previewChanged=raceShop.get<std::uint8_t, 0x80>();
    std::int32_t (&previewColors)[5]=raceShop.get<std::int32_t[5], 0x58>();
    std::int32_t (&previewGroups)[5]=raceShop.get<std::int32_t[5], 0x6c>();
    std::unique_ptr<GameMenuServices> menu;
    std::unique_ptr<GameMenuGuiServices> menuGui;
    std::unique_ptr<GameMenuVisualLifetimeServices> visualMenus;
    float fadeTime=0.15f,flashMinimum=0,flashMaximum=1,flashDuration=0.3f;
    std::uint8_t sceneInput=1,scenePending=0;
    NativeScoreVector trackPlacement{},trackAngles{},advertisementPlacement{},advertisementAngles{};
    gui::GuiTextPoint firstUV{0,0},lastUV{1,1};
    gui::GuiTextureSelectionBindings textureSelection;
    MenuSceneQuadBindings sceneQuad;
    std::unique_ptr<GameMenuSceneServices> menuScene;
    std::int32_t videoClassWord0=0,videoClassWord1=1,videoClass=-1,videoInstances=0;
    std::unique_ptr<GameGuiVideoServices> guiVideo;
    std::vector<gui::GuiStartupClassBinding> classBindings;
    std::vector<gui::GuiStartupFunctionBinding> functionBindings;
    std::unique_ptr<gui::GuiStartupContext> startup;
    NativeGameGuiSimpleFontInput receiver{};
    NativeGameGuiSimpleFontInput** receiverCell=nullptr;
    NativeScoreString hotkeyFilename{};
    GameGuiHotkeyServices hotkeys;
    std::unique_ptr<GameGuiShortcutDialogServices> shortcutDialog;
    std::unique_ptr<GameGuiConsoleComposition> consoleComposition;
    std::int32_t& consoleListClass=raceDialogs.get<std::int32_t, 0x1368>();
    bool consoleClassAcquired=false;
    std::unique_ptr<GameMinimapServices> minimap;
    std::unique_ptr<GameLifeBarServices> lifeBar;
    std::unique_ptr<GameGuiStandardStyleServices> styles;
    gui::GuiTextPoint primitiveTranslation{0,0},primitiveUnit{1,1}; //00933ab0 / 00933af8
    std::unique_ptr<GameGuiDrawPrimitivesServices> primitives;
    bool activated=false,initialized=false,closing=false;
    bool cancellingMouseCapture=false;
    unsigned buttonProbeCount=0,listProbeCount=0,hitProbeCount=0;
    bool buttonProbeActive=false,cursorProbePending=false;
    bool controllerInitialized=false,sceneInitialized=false;
    std::ptrdiff_t visualLayoutOffset=0;

    State(GameProcessFoundation& p,GameProcessInput& i,GameProcessVideo& v,GameProcessMovies& m)
        :process(p),input(i),video(v),movies(m),records(&p.DefaultBackend()),strings(&p.StringBackend()),objectsCell(&p.TemporaryBackend()),arrays(&p.ScoreBackend()),
         objectAllocation{this,AllocateObject,ObjectSize,ReallocateObject,FreeObject},objects(objectAllocation),
         lua(strings,p.Bridge().FormatWorkspace()),random(p.AnimationRandom()),
         debug{lua,p.Diagnostics(),screen},system{lua,p.Files(),console,locale,random},
         registrars{dagor::script::debugLuaPanic,dagor::script::registerDebugLuaBindings,dagor::script::registerSystemLuaBindings,RegisterGui},
         drawing(p,v,m),names(&i.GuiNames()),eventNames(i.NameCell()),windows(i.Windows().records),eventLua{strings},textDriver(translation,translationApi),
         textureSelection{this,AcquireTexture,ReleaseTexture},sceneQuad{this,FillSceneQuad},hotkeys(hotkeyFilename) {
        timeStep=-1;
        dialogValue=-1;
        hotkeyFilename.allocator=p.Bridge().RequiredStringAllocator();
    }
    static void* AllocateObject(void* p,std::size_t n) {auto& a=static_cast<State*>(p)->process.TemporaryBackend();return a.allocate(a.context,static_cast<std::uint32_t>(n));}
    static std::size_t ObjectSize(void* p,void* block) {auto& a=static_cast<State*>(p)->process.TemporaryBackend();return a.getSize(a.context,block);}
    static void* ReallocateObject(void* p,void* block,std::size_t n) {auto& a=static_cast<State*>(p)->process.TemporaryBackend();return a.reallocate(a.context,block,static_cast<std::uint32_t>(n));}
    static void FreeObject(void* p,void* block) {static_cast<State*>(p)->process.Bridge().ReleaseAnyMemory(block);}
    static foundation::ContainerAllocator& ClassObjects(void* p) {return static_cast<State*>(p)->process.Manager2Backend();}
    static foundation::ContainerAllocator& ClassStrings(void* p) {return static_cast<State*>(p)->process.StringBackend();}
    static bool Capacity(void* p,void* block,std::uint32_t bytes) {auto* a=static_cast<State*>(p)->process.Bridge().DefaultAllocator();return a->methods->hasCapacity(a,block,bytes);}
    static void Diagnostic(void* p,const char* source,std::int32_t line) {static_cast<State*>(p)->process.Diagnostics().SetContext(source,line);}
    static void InvalidName(void* p,std::int32_t references,const char* name,std::int32_t id,const char* label) {static_cast<State*>(p)->process.Diagnostics().FatalWithShutdown("GUI name refcount %d name=%s id=%d map=%s",references,name,id,label);}
    static void RegisterExit(void* p,void(*f)(void*),void* context) {auto e=static_cast<State*>(p)->process.Exits();e.add(e.context,f,context);}
    std::int32_t NamedEvent(const char* name) {auto at=eventIds.find(name);if(at!=eventIds.end())return at->second;auto id=eventNames->Acquire(name);eventIds.emplace(name,id);return id;}
    std::int32_t H(events::HierarchyEventName name) {return input.EventHierarchy().ids[static_cast<unsigned>(name)];}
    bool IsButtonProbeEvent(const events::EventRecord& base) {
        if(base.virtualTable!=0x009e5500)return false;
        const auto& event=static_cast<const input::InputEvent&>(base);
        const input::InputEventName actions[]{input::InputEventName::MouseLeftDown,input::InputEventName::MouseLeftUp,
            input::InputEventName::MouseRightDown,input::InputEventName::MouseRightUp,
            input::InputEventName::MouseMiddleDown,input::InputEventName::MouseMiddleUp,
            input::InputEventName::MouseLeftDoubleDown,input::InputEventName::MouseLeftDoubleUp,
            input::InputEventName::MouseRightDoubleDown,input::InputEventName::MouseRightDoubleUp,
            input::InputEventName::MouseMiddleDoubleDown,input::InputEventName::MouseMiddleDoubleUp};
        for(const auto action:actions)if(event.action==input.EventTypes()[action])return true;
        return false;
    }
    gui::GuiNode& Node(gui::WidgetEventFallbackRecord& raw) {auto at=nodes->nodes.find(&raw);if(at==nodes->nodes.end())throw std::logic_error("GUI record lacks semantic owner");return *at->second;}
    gui::GuiVisual* Visual(gui::WidgetLayoutNode* raw) {
        if(!raw)return nullptr;
        // Every semantic visual has a unique layout. The production bridge is
        // registered by the construction callback below, including nested slots.
        return static_cast<gui::GuiVisual*>(visuals->visualForLayout?visuals->visualForLayout(visuals->services,raw):nullptr);
    }
    static void UpdateVisual(void*,void* value,gui::WidgetGeometryMetrics* m,gui::WidgetGeometryRecord& geometry) {static_cast<gui::GuiVisual*>(value)->update(m,&geometry.rectangle);}
    static void DrawVisual(void*,void* value,events::EventRecord&) {static_cast<gui::GuiVisual*>(value)->draw(nullptr);}
    static void DrawDelegate(void* p,void* value,gui::WidgetEventFallbackRecord& widget,events::EventRecord& e) {gui::DrawGuiRendererDelegate(*static_cast<State*>(p)->fallback,value,widget,e);}
    static bool Hit(void*,void* tester,gui::WidgetEventFallbackRecord& widget,const std::array<float,2>& point,std::int32_t recursive) {
        auto* owner=dynamic_cast<gui::GuiSolidBoxHittester*>(static_cast<foundation::DObject*>(tester));
        if(!owner)throw std::runtime_error("Unsupported GUI hit tester owner");return owner->Test(widget,point,recursive);
    }
    static void FocusDispatch(void* p,gui::WidgetFocusContainer&,events::EventRecord& e,void*) {auto& s=*static_cast<State*>(p);if(s.container)s.container->Dispatch(e);}
    static void CaptureDispatch(void* p,gui::WidgetCaptureContainer&,events::EventRecord& e,void*) {auto& s=*static_cast<State*>(p);if(s.container)s.container->Dispatch(e);}
    static void HierarchyDispatch(void*,gui::WidgetHierarchyRecord& w,events::EventRecord& e,gui::ConsoleWidgetRecord*) {DispatchGameGuiWidgetEvent(reinterpret_cast<gui::WidgetEventFallbackRecord&>(w),e);}
    static std::int32_t WidgetDispatch(void*,gui::ConsoleWidgetRecord& w,events::EventRecord& e,void*) {return DispatchGameGuiWidgetEvent(reinterpret_cast<gui::WidgetEventFallbackRecord&>(w),e);}
    static void PropagateMetrics(void* p,gui::WidgetEventFallbackRecord& r,gui::WidgetGeometryMetrics* m) {
        auto& s=*static_cast<State*>(p);
        // Every composed node family inherits the original +30 hierarchy slot.
        gui::PropagateWidgetValue(reinterpret_cast<gui::WidgetHierarchyRecord&>(r),
            static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(m)),*s.hierarchy);
    }
    static std::int32_t MetricDispatch(void*,gui::WidgetEventFallbackRecord& r,events::EventRecord& e,gui::WidgetEventFallbackRecord* sender) {
        if(sender!=&r)throw std::logic_error("GUI coordinate event sender must be its widget");
        return DispatchGameGuiWidgetEvent(r,e);
    }
    static void DeleteObject(void* p,void* object,std::uint32_t flags) {
        if(!(flags&1))return;auto& s=*static_cast<State*>(p);auto at=s.nodes->nodes.find(static_cast<gui::WidgetEventFallbackRecord*>(object));
        if(at!=s.nodes->nodes.end()) {
            if(auto* list=dynamic_cast<gui::GuiVisualList*>(at->second))s.listViews.erase(list);
            delete at->second;
        } else delete static_cast<gui::GuiVisual*>(object);
    }
    static void* FindVisual(void*,void* visual,std::int32_t& id) {
        auto* v=static_cast<gui::GuiVisual*>(visual);auto* found=v->find(id);
        if(!found)return nullptr;return current->FindVisualOwner(found);
    }
    static void* FindWidgetVisual(void* p,gui::WidgetEventFallbackRecord& r,std::int32_t& id) {return static_cast<State*>(p)->Node(r).findVisual(id);}
    static gui::WidgetEventFallbackRecord* FindWidget(void* p,gui::WidgetEventFallbackRecord& r,std::int32_t& id) {auto* n=static_cast<State*>(p)->Node(r).findNode(id);return n?&n->record():nullptr;}
    static void Missing(void*,const char* name,const char* type,const char* parent) {throw std::runtime_error(std::string("Missing GUI ")+(type?type:"")+" '"+(name?name:"")+"' in "+(parent?parent:""));}
    static std::int32_t FallbackHub(void*,gui::WidgetRouteHub& hub,events::EventRecord& e) {return DispatchGameGuiRouteEvent(hub,e);}
    static std::int32_t FallbackWidget(void*,gui::WidgetEventFallbackRecord& w,events::EventRecord& e,void*) {return DispatchGameGuiWidgetEvent(w,e);}
    static std::int32_t Embedded(void*,gui::WidgetVisibilityRecord& r,events::EventRecord& e,void*) {return DispatchGameGuiRouteEvent(reinterpret_cast<gui::WidgetEventFallbackRecord&>(r).downward,e);}
    static gui::GuiNode* MainRoot(void* p) {auto& s=*static_cast<State*>(p);return s.container?s.nodes->nodes.at(reinterpret_cast<gui::WidgetEventFallbackRecord*>(s.container->record().root)):nullptr;}
    static foundation::DObject* CreateHook(void* p,gui::WidgetHookFactoryRecord& token,gui::WidgetEventFallbackRecord& r) {
        auto& s=*static_cast<State*>(p);
        if(&token==&s.solidToken)return s.solid->Create(r);
        if(&token==&s.sliderHitToken)return s.sliderHit->Create(r);
        return gui::GuiRendererLuaRegistry::CreateHook(s.renderers.get(),token,r);
    }
    static bool IsButton(void* p,gui::WidgetEventFallbackRecord& r,std::int32_t id) {return static_cast<State*>(p)->Node(r).isHandlerClass(id);}
    static gui::GuiButtonControlRecord* ButtonRecord(void* p,gui::WidgetEventFallbackRecord& r) {auto* n=dynamic_cast<gui::GuiButton*>(&static_cast<State*>(p)->Node(r));if(!n)throw std::runtime_error("Expected actual GuiButton owner");return &n->buttonRecord();}
    static std::uint32_t MouseButtons(void*,input::ButtonState& state) {
        if(auto* live=dynamic_cast<input::GuiInputDeviceAdapter*>(&state))return input::GuiMouseButtons(live->Record());
        return input::GetGuiMouseSnapshotButtons(state);
    }
    static std::uint32_t KeyboardButtons(void*,input::ButtonState& state) {
        if(auto* live=dynamic_cast<input::GuiInputDeviceAdapter*>(&state))return input::GuiKeyboardFlags(live->Record());
        return input::GetGuiKeyboardSnapshotFlags(state);
    }
    static bool ButtonHit(void* p,void* tester,gui::GuiButtonControlRecord& r,const std::array<float,2>& point,std::int32_t recursive) {return Hit(p,tester,r.node,point,recursive);}
    static std::int32_t ButtonDispatch(void*,gui::GuiButtonControlRecord& r,events::EventRecord& e,events::EventHandlerNodeRecord*) {return DispatchGameGuiWidgetEvent(r.node,e);}
    static void PlaySound(void*,std::int32_t id) {PlayGameGuiSound(id);}
    static std::int32_t ListDispatch(void* p,gui::GuiVisualListRecord& r,events::EventRecord& e) {
        auto& s=*static_cast<State*>(p);
        const bool probe=e.virtualTable==0x009eb590&&s.listProbeCount<64&&
            (s.buttonProbeActive||e.eventClass==s.itemClicked||e.eventClass==s.itemDoubleClicked);
        if(probe) {
            ++s.listProbeCount;auto& item=static_cast<gui::GuiVisualListEventRecord&>(e);
            LrcLog("[GUI_LIST_EVENT] buttonSeq=%u list=%p class=%s index=%d item=%p name=%s selected=%d mouseIndex=%d\n",
                s.buttonProbeCount,&r,s.eventNames->Name(e.eventClass),item.index,item.item,
                item.item?s.names->Name(item.item->layout().properties.nameId):"(null)",
                List(s,r).core().SelectedIndex(),r.mouseIndex);
        }
        const auto result=DispatchGameGuiWidgetEvent(r.node,e);
        if(probe)LrcLog("[GUI_LIST_RESULT] buttonSeq=%u list=%p result=%d\n",s.buttonProbeCount,&r,result);
        return result;
    }
    static gui::GuiVisualList& List(State& s,gui::GuiVisualListRecord& r) {auto* n=dynamic_cast<gui::GuiVisualList*>(&s.Node(r.node));if(!n)throw std::runtime_error("Expected actual GuiVisualList owner");return *n;}
    static void ScrollItem(void* p,gui::GuiVisualListRecord& r,std::int32_t index) {List(*static_cast<State*>(p),r).scroll().Item(index);}
    static void ScrollUp(void* p,gui::GuiVisualListRecord& r,float amount) {List(*static_cast<State*>(p),r).scroll().Backward(amount);}
    static void ScrollDown(void* p,gui::GuiVisualListRecord& r,float amount) {List(*static_cast<State*>(p),r).scroll().Forward(amount);}
    static bool ListHit(void* p,void* tester,gui::GuiVisualListRecord& r,const std::array<float,2>& point,std::int32_t recursive) {
        const auto hit=Hit(p,tester,r.node,point,recursive);auto& s=*static_cast<State*>(p);
        if(s.buttonProbeActive&&s.hitProbeCount<64) {
            ++s.hitProbeCount;const auto& rect=r.node.geometry.rectangle;
            LrcLog("[GUI_LIST_HIT] buttonSeq=%u list=%p point=(%.1f,%.1f) rect=(%.1f,%.1f,%.1f,%.1f) flags=%08x hit=%u items=%d vertical=%u currentScroll=%.1f fixed=%.1f spacing=%.1f\n",
                s.buttonProbeCount,&r,point[0],point[1],rect.x,rect.y,rect.width,rect.height,
                r.node.flagsF8,hit?1u:0u,r.items.storage.count,r.vertical?1u:0u,
                r.currentScroll,r.fixedItemHeight.constant,r.itemSpacing.constant);
        }
        return hit;
    }
    static void ListActivation(void*,gui::GuiVisual& v,float amount) {auto& flags=v.layout().properties.flags;if(amount>0)flags|=4u;else flags&=~4u;}
    static void ListLayout(void* p,gui::GuiVisualListRecord& r) {gui::UpdateGuiVisualListLayout(List(*static_cast<State*>(p),r).core());}
    static gui::GuiVisualListRendererView* ListView(void* p,gui::WidgetEventFallbackRecord& r) {
        auto& s=*static_cast<State*>(p);
        auto* n=dynamic_cast<gui::GuiVisualList*>(&s.Node(r));
        if(!n)throw std::runtime_error("VisualList renderer requires real list");
        auto& core=n->core();
        auto& binding=s.listViews[n];
        // Lua-owned deletion bypasses DeleteObject. A reused semantic address
        // must not reuse a view borrowing the previous list's core/record.
        // Compare stored identities without dereferencing an expired core.
        if(!binding.view||binding.core!=&core||binding.node!=&r) {
            auto next=std::make_unique<gui::GuiVisualListCoreRendererView>(core,&s,ListLayout);
            if(binding.view)LrcLog("[GUI_LIST_VIEW] Rebind reused owner=%p oldCore=%p core=%p oldNode=%p node=%p\n",
                n,binding.core,&core,binding.node,&r);
            binding.view=std::move(next);
            binding.core=&core;
            binding.node=&r;
        }
        return binding.view.get();
    }
    static const gui::GuiTextEditRecord& ReadEditor(void* p,const gui::WidgetEventFallbackRecord& r) {auto& s=*static_cast<State*>(p);auto* n=dynamic_cast<gui::GuiTextEditNode*>(&s.Node(const_cast<gui::WidgetEventFallbackRecord&>(r)));if(!n)throw std::runtime_error("Text edit renderer requires real editor");return n->editor().record();}
    static void SetFirstVisible(void*,const gui::GuiTextEditRecord& r,std::int32_t index) {const_cast<gui::GuiTextEditRecord&>(r).firstVisible1AC=index;}
    static void EditorCoordinate(void* p,const gui::GuiTextEditRecord& r) {static_cast<State*>(p)->Coordinate(const_cast<gui::WidgetEventFallbackRecord&>(r.node));}
    static const gui::WidgetEventFallbackRecord* Focused(void* p) {return reinterpret_cast<const gui::WidgetEventFallbackRecord*>(gui::FocusedWidget(*static_cast<State*>(p)->focus));}
    static bool EditorHit(void* p,void* tester,gui::GuiTextEditRecord& r,const std::array<float,2>& point,std::int32_t recursive) {return Hit(p,tester,r.node,point,recursive);}
    static input::TextInputDriver* CurrentText(void* p) {return &static_cast<State*>(p)->textDriver;}
    static std::int32_t Constant(void* p,std::uint32_t address) {return static_cast<State*>(p)->constants.at(address);}
    static double Width(void* p) {auto& s=*static_cast<State*>(p);auto& r=s.drawing.Parameters().viewport;return r.right-r.left;}
    static double Height(void* p) {auto& s=*static_cast<State*>(p);auto& r=s.drawing.Parameters().viewport;return r.bottom-r.top;}
    static int Properties(lua_State* vm) {dagor::script::registerPropertyBindings(vm,&current->codec);return 0;}
    static int ListRegistrar(lua_State* vm) {return gui::registerGuiVisualListLuaBindings(vm,*current->lists);}
    static int ListEventRegistrar(lua_State* vm) {return gui::registerGuiVisualListEventLuaBindings(vm,*current->listEvents);}
    static int GetPictureSize(lua_State* vm) {gui::GuiPicturePoint pixels{},extent{};auto resource=current->drawing.Pictures().acquire(luaL_checkstring(vm,1));bool ok=current->drawing.Pictures().dimensions(resource.id,pixels,extent);current->drawing.Pictures().release(resource.id);if(!ok)return luaL_error(vm,"Picture dimensions unavailable");lua_pushnumber(vm,pixels.x*extent.x);lua_pushnumber(vm,pixels.y*extent.y);return 2;}
    static int ClickSound(lua_State* vm) {const auto* name=lua_gettop(vm)>0?lua_tostring(vm,1):"ButtonClick";auto id=current->soundNames->Acquire(name?name:"ButtonClick");PlayGameGuiSound(id);return 0;}
    static int ModalCycle(lua_State* vm) {
        // The original scripts own the result loop and call modalCycle with no
        // arguments. One call pumps one actual application/render/input cycle.
        if(!current->closing)GameApplicationFrameServices::Required().WorkCycle();
        MsgWaitForMultipleObjectsEx(0,nullptr,1,QS_ALLINPUT,MWMO_ALERTABLE);
        return 0;
    }
    static int CursorMode(lua_State* vm) {auto id=static_cast<std::int32_t>(luaL_checknumber(vm,2));SelectGameGuiCursor(current->cursor,&id);return 0;}
    static int RegisterGui(lua_State* vm) {
        gui::registerGuiStartupBindings(vm);
        luaL_newmetatable(vm,"StdGuiCursor");lua_pushliteral(vm,"__index");lua_newtable(vm);lua_pushliteral(vm,"setMode");lua_pushcfunction(vm,CursorMode);lua_rawset(vm,-3);lua_rawset(vm,-3);lua_pop(vm,1);
        lua_getglobal(vm,"gui");lua_pushliteral(vm,"cursor");PushGameGuiCursorManager(vm,current->cursor);lua_rawset(vm,-3);lua_pop(vm,1);
        return 0;
    }
    static void Attach(lua_State* vm,void* p) {auto& s=*static_cast<State*>(p);s.AttachLua(vm);}
    static void Detach(lua_State* vm,void* p) {
        auto& s=*static_cast<State*>(p);s.controls->DetachLuaEventEndpoints(vm);
        // PropertiesAccess wrappers borrow descriptor pointers and install no
        // __gc. Retain invalidated descriptors until their VM has been closed.
        s.visualChildProperties.clear();
    }
    static gui::WidgetEventFallbackRecord* CreateRoot(void* p,std::uint32_t bytes,float,float,std::uint32_t) {if(bytes!=0x1ac)throw std::runtime_error("GUI root allocation ABI mismatch");return static_cast<State*>(p)->menuGui->CreateRoot();}
    static void DeleteRoot(void* p,gui::WidgetEventFallbackRecord& r,std::uint32_t) {static_cast<State*>(p)->menuGui->DeleteRoot(r);}
    static std::uint8_t IsWidget(void* p,events::EventHandlerNodeRecord& r,std::int32_t id) {return static_cast<State*>(p)->Node(reinterpret_cast<gui::WidgetEventFallbackRecord&>(r)).isHandlerClass(id);}
    static void CaptureMouse(void* p,std::uint32_t window) {
        auto& s=*static_cast<State*>(p);auto hwnd=reinterpret_cast<HWND>(window);
        // The native GUI also captures hovered nodes. Only a physical button
        // press in the active game window may capture the Windows mouse.
        if(s.closing||s.cancellingMouseCapture||window!=s.windowHandle||!hwnd||
           !s.input.WindowInputAllowed()||!(s.input.Mouse().state.buttons&7)||
           GetForegroundWindow()!=hwnd||IsIconic(hwnd))return;
        if(GetCapture()!=hwnd)SetCapture(hwnd);
    }
    static void ReleaseMouse(void* p) {
        auto& s=*static_cast<State*>(p);auto hwnd=reinterpret_cast<HWND>(s.windowHandle);
        // Changing the logical hovered widget sends capture-loss before the
        // next capture-gain. Keep a physical drag until its real button-up or
        // explicit cancellation; releasing here would cancel the pending click.
        if(!s.closing&&!s.cancellingMouseCapture&&(s.input.Mouse().state.buttons&7))return;
        if(hwnd&&GetCapture()==hwnd)ReleaseCapture();
    }
    static gui::GuiCaptureMouseDriver MouseDriver(void* p) {return {p,CaptureMouse,ReleaseMouse};}
    static void SetWindowFocus(void* p,std::uint32_t window) {
        auto& s=*static_cast<State*>(p);auto hwnd=reinterpret_cast<HWND>(window);
        if(s.closing||window!=s.windowHandle||!hwnd||!s.input.WindowInputAllowed()||
           GetForegroundWindow()!=hwnd||IsIconic(hwnd))return;
        SetFocus(hwnd);
    }
    static dagor_native::dx9::TextureResourceRecord* AcquireTexture(void* p,std::int32_t id,const char*,std::int32_t,std::int32_t variant) {auto& s=*static_cast<State*>(p);return reinterpret_cast<dagor_native::dx9::TextureResourceRecord*>(resources::AcquireManagedTexture(s.movies.Textures(),id,variant));}
    static void ReleaseTexture(void* p,std::int32_t id,const char*,std::int32_t,std::int32_t variant) {resources::ReleaseManagedTexture(static_cast<State*>(p)->movies.Textures(),id,variant);}
    static void FillSceneQuad(void* p,const gui::GuiTextPoint&,const gui::GuiTextPoint&,float left,float top,float right,float bottom) {auto& s=*static_cast<State*>(p);s.drawing.DrawBox({left,top,right-left,bottom-top},s.drawing.DrawGlobals().color,0,0);}
    static void LayoutDetach(void*,gui::WidgetLayoutNode& r) {gui::DetachWidgetLayoutNode(r);}
    static void LayoutAttach(void* p,gui::WidgetLayoutNode& r,gui::WidgetLayoutNode* child) {gui::AttachWidgetLayoutChild(r,child,static_cast<State*>(p)->drawing.Layout());}
    static void LayoutUpdate(void* p,gui::WidgetLayoutNode& r,const gui::WidgetGeometryMetrics* metrics,const gui::WidgetGeometryRectangle* parent) {static_cast<State*>(p)->FindVisualOwner(&r)->update(metrics,parent);}
    static void LayoutDraw(void* p,gui::WidgetLayoutNode& r,void* target) {static_cast<State*>(p)->FindVisualOwner(&r)->draw(target);}
    static gui::WidgetLayoutNode* LayoutFind(void* p,gui::WidgetLayoutNode& r,std::int32_t& id) {return static_cast<State*>(p)->FindVisualOwner(&r)->find(id);}
    static void LayoutEnd(void* p) {static_cast<State*>(p)->drawing.End();}
    static void LayoutBegin(void* p,std::int32_t w,std::int32_t h) {static_cast<State*>(p)->drawing.Begin(w,h);}
    static void DeleteVisualChild(void* p,gui::WidgetLayoutNode& child,std::uint32_t flags) {if(flags&1)delete static_cast<State*>(p)->FindVisualOwner(&child);}
    static gui::GuiVisual* VisualOwner(void* p,gui::WidgetLayoutNode* child) {return static_cast<State*>(p)->FindVisualOwner(child);}
    static dagor::script::PropertyAccess* VisualChildren(void* p,gui::GuiVisual& visual) {
        auto& s=*static_cast<State*>(p);
        if(&visual.context()!=s.visuals.get()||!visual.alive())
            throw std::logic_error("Visual children require the bound live GUI owner");
        auto& cache=s.visualChildProperties[visual.handle().get()];
        if(!cache.get()) {
            auto* access=new VisualChildrenAccess(s.objects,visual,p,VisualOwner);
            cache.reset(access,access);
        }
        return cache.get();
    }
    static void OverrideResolution(void*,gui::GuiVisual& v,int w,int h) {v.layout().scopedScale=1;v.layout().drawingScale={static_cast<float>(w),static_cast<float>(h)};}
    static void BoxDraw(void* p,const gui::WidgetGeometryRectangle& r,std::uint32_t c,std::uint32_t border,float thickness) {static_cast<State*>(p)->drawing.DrawBox(r,c,border,thickness);}
    static std::int32_t SceneInput(void* p,events::EventRecord& e,events::EventHubStorage&) {
        auto& s=*static_cast<State*>(p);
        if(e.eventClass!=s.mouse&&e.eventClass!=s.keyboard&&
            e.eventClass!=s.input.EventTypes().otherJoystick)return 0;
        auto& event=static_cast<input::InputEvent&>(e);
        auto shortcut=input::FindGuiShortcut(event,GameInputShortcutServices::Required().runtime);
        struct ClassScope {
            foundation::GlobalNameMap*& names;std::int32_t id;
            ~ClassScope(){if(id!=-1)names->Release(id);}
        } classScope{s.eventNames,shortcut};
        if(shortcut!=-1)LrcLog("[GUI_SCENE_SHORTCUT] %s\n",s.eventNames->Name(shortcut));
        if(HandleGameGuiShortcutDialogInput(s.receiver,shortcut,*s.eventNames,
            raceProjection.get<std::uint8_t, 0x328>()))return 0;
        if(shortcut>=0&&shortcut==s.receiver.classes[6]) { // game/screenshot
            GameApplicationFrameServices::Required().state.screenshot=1;
            return 0;
        }
        if(HandleGameGuiSceneInput(&s.receiver,event,shortcut,s.eventNames,s.input.EventTypes()))return 1;
        if(shortcut!=-1) {
            events::PassUpEventRecord pass;
            events::InitializeEvent(pass,shortcut,*s.eventNames);
            EventReference cleanup{pass,*s.eventNames};
            return DispatchGameGuiInputHub(s.inputHub,pass);
        }
        return 0;
    }
    static std::int32_t WindowDispatch(void* p,gui::GuiWindowContainerRecord* r,events::EventRecord& e) {
        auto& s=*static_cast<State*>(p);if(!s.container||r!=&s.container->record())throw std::logic_error("Unowned GUI window record");
        const bool probe=s.buttonProbeActive&&e.virtualTable==0x009e5500;
        if(probe) {
            const auto& event=static_cast<const input::InputEvent&>(e);
            LrcLog("[GUI_WINDOW_DISPATCH] buttonSeq=%u source=%08x window=%p root=%p class=%s action=%s captured=%p\n",
                s.buttonProbeCount,event.data.pc.value,r,r->root,s.eventNames->Name(e.eventClass),
                s.eventNames->Name(event.action),gui::CapturedWidget(*s.capture));
        }
        const auto result=s.container->Dispatch(e);
        if(probe)LrcLog("[GUI_WINDOW_RESULT] buttonSeq=%u result=%d\n",s.buttonProbeCount,result);
        return result;
    }
    static void MovieDraw(void* p,dagor_native::dx9::Texture2DRecord* frame,const gui::WidgetGeometryRectangle& r) {static_cast<State*>(p)->drawing.DrawMovie(frame,r);}
    static void __fastcall ReceiverUpdate(NativeGameGuiSimpleFontInput*,void*,std::int32_t milliseconds) {if(activeGui)activeGui->Update(milliseconds/1000.0f);}
    static void __fastcall ReceiverBegin(NativeGameGuiSimpleFontInput*,void*) {
        if(!current)throw std::logic_error("GUI BeginFrame lost its canonical receiver owner");
        auto& counts=current->input.Mouse().state.additional; //same009b884c/50/54
        BeginGameGuiSimpleFontFrame(reinterpret_cast<NativeGameGuiBeginFrame*>(current->video.Painter()),
            counts[0],counts[1],counts[2]);
    }
    static void __fastcall ReceiverDraw(NativeGameGuiSimpleFontInput*,void*,std::uint32_t) {if(activeGui)activeGui->Draw();}
    static void __fastcall ReceiverUnused0c(NativeGameGuiSimpleFontInput*,void*,std::uint32_t painterAddress,std::uint32_t clearAddress) {
        // Frame's actual ABI supplies two byte pointers in these DWORD slots.
        // Preserve an active splash/movie painter; clear each standalone GUI
        // frame so cursor motion and partially transparent panels leave no trail.
        auto* painter=reinterpret_cast<std::uint8_t*>(painterAddress);
        auto* clear=reinterpret_cast<std::uint8_t*>(clearAddress);
        if(current&&current->initialized&&painter&&clear&&!*painter)*clear=1;
    }
    static void __fastcall ReceiverUnused10(NativeGameGuiSimpleFontInput*,void*,std::uint32_t) {}
    static void __fastcall ReceiverStats(NativeGameGuiSimpleFontInput*,void*,float minimum,float maximum,float average) {
        if(!current||!current->initialized||current->closing)return;
        auto& drawing=current->drawing;
        drawing.Begin(0,0);
        try {
            auto& draw=drawing.Drawing();
            const auto labelWidth=[&](const char* text) {
                const auto bounds=gui::MeasureGuiText(drawing.Measurement(),text,-1);
                return bounds.right-bounds.left;
            };
            const float column=labelWidth("9999.99");
            const float width=drawing.Parameters().scale.x;
            const auto columnText=[&](float value,const char* format,float right) {
                char label[32];
                std::snprintf(label,sizeof(label),format,static_cast<double>(value));
                const float x=right-labelWidth(label);
                draw.setCursor(draw.context,{x+2,22});
                draw.setColor(draw.context,0xff000000);
                draw.drawText(draw.context,label,-1);
                draw.setCursor(draw.context,{x,20});
                draw.setColor(draw.context,0xffffffff);
                draw.drawText(draw.context,label,-1);
            };
            columnText(minimum,"%.1f",width-25-2*column);
            columnText(maximum,"%.1f",width-25-column);
            columnText(average,"%.1ffps",width-5);
        } catch(...) {drawing.End();throw;}
        drawing.End();
    }
    static std::uint32_t __fastcall ReceiverAvailable(NativeGameGuiSimpleFontInput*,void*) {return current&&current->initialized?1u:0u;}
    void Coordinate(gui::WidgetEventFallbackRecord& r) {events::EventRecord e;events::InitializeEvent(e,coordinate,*eventNames);EventReference cleanup{e,*eventNames};e.handler=&r;DispatchGameGuiWidgetEvent(r,e);}
    void Compose();
    void AttachLua(lua_State*);
    gui::GuiVisual* FindVisualOwner(gui::WidgetLayoutNode*);
    void InitializeWindow();
};
GameProcessGui::State* GameProcessGui::State::current=nullptr;

gui::GuiVisual* GameProcessGui::State::FindVisualOwner(gui::WidgetLayoutNode* layout) {
    if(!layout)return nullptr;
    // The live semantic GuiVisual base owns this member, at the offset measured
    // from a constructed base below. This is not a PE vtable or native record.
    return reinterpret_cast<gui::GuiVisual*>(reinterpret_cast<unsigned char*>(layout)-visualLayoutOffset);
}

void GameProcessGui::State::Compose() {
    handlerClasses.allocators={this,ClassObjects,ClassStrings};
    handlerClasses.diagnostics={this,Capacity,Diagnostic,InvalidName};
    handlerClasses.exitRegistration={this,RegisterExit};
    events::InitializeHandlerClasses(handlerClasses);
    handlerNames=&events::RequireHandlerClasses(handlerClasses);
    const auto cls=[&](const char* value){return handlerNames->Acquire(value);};
    nodeClass=cls("CLSID_GuiNode");buttonClass=cls("CLSID_GuiButton");
    listClass=cls("CLSID_GuiVisualList");textEditClass=cls("CLSID_GuiTextEdit");
    sliderClass=cls("CLSID_GuiSlider");nodeListClass=cls("CLSID_GuiNodeList");
    visualListExtClass=cls("CLSID_GuiVisualListExt");
    windowClass=cls("CLSID_GuiWindowContainer");
    coordinate=H(events::HierarchyEventName::RecalculateGuiRectangle);
    draw=H(events::HierarchyEventName::RenderGuiNode);
    hidden=H(events::HierarchyEventName::GuiHide);shown=H(events::HierarchyEventName::GuiUnhide);
    mouse=H(events::HierarchyEventName::GuiMouse);inputClass=mouse;
    rootPc=H(events::HierarchyEventName::GuiProcessMouse);
    keyboard=H(events::HierarchyEventName::GuiKeyboard);
    processKeyboard=H(events::HierarchyEventName::GuiProcessKeyboard);
    captureGained=H(events::HierarchyEventName::SetMouseCapture);
    captureLost=H(events::HierarchyEventName::ReleaseMouseCapture);
    focusGained=H(events::HierarchyEventName::SetKeyboardFocus);
    focusLost=H(events::HierarchyEventName::ReleaseKeyboardFocus);
    hilite=H(events::HierarchyEventName::GuiHiliteOn);unhilite=H(events::HierarchyEventName::GuiHiliteOff);
    timeStep=H(events::HierarchyEventName::TimeStep);
    pre=H(events::HierarchyEventName::HubPreList);other=H(events::HierarchyEventName::HubOtherList);
    wheelUp=input.EventTypes()[input::InputEventName::MouseWheelUp];
    wheelDown=input.EventTypes()[input::InputEventName::MouseWheelDown];
    pressed=NamedEvent("GUI_BUTTON_DOWN_EVENT");released=NamedEvent("GUI_BUTTON_UP_EVENT");
    defaultPress=NamedEvent("GUI_BUTTON_PRESSED_EVENT");defaultDouble=NamedEvent("GUI_BUTTON_DBLCLICK_EVENT");
    itemsChanged=NamedEvent("GUI_LIST_ITEMS_CHANGED");scrolled=NamedEvent("GUI_LIST_SCROLLED");
    itemSelected=NamedEvent("GUI_LIST_ITEM_SELECTED");itemUnselected=NamedEvent("GUI_LIST_ITEM_UNSELECTED");
    itemChosen=NamedEvent("GUI_LIST_ITEM_CHOOSEN");itemClicked=NamedEvent("GUI_LIST_ITEM_CLICK");
    itemDoubleClicked=NamedEvent("GUI_LIST_ITEM_DBLCLICK");
    mouseOn=NamedEvent("GUI_LIST_ITEM_HILITE_ON_EVENT");mouseOff=NamedEvent("GUI_LIST_ITEM_HILITE_OFF_EVENT");
    textChanged=NamedEvent("GUI_TEXT_EDIT_CHANGED");textEnter=NamedEvent("GUI_TEXT_EDIT_ENTER_KEY");
    sliderChanged=NamedEvent("GUI_SLIDER_POS_CHANGED");sliderChanging=NamedEvent("GUI_SLIDER_POS_CHANGING");
    cursorNormal=names->Acquire("ui_arrow");cursorHidden=names->Acquire("none");dialogValue=cursorHidden;
    for(std::uint32_t i=0;i<input.EventHierarchy().ids.size();++i)constants[0x009a1ddc+i*4]=input.EventHierarchy().ids[i];
    for(std::uint32_t i=0;i<input.EventTypes().ids.size();++i)constants[0x009a1970+i*4]=input.EventTypes().ids[i];
    constants.insert({{0x00933bf8,pressed},{0x00933bfc,released},{0x00933c00,defaultPress},{0x00933c04,defaultDouble},
        {0x00933bc4,itemSelected},{0x00933bc8,itemUnselected},{0x00933bcc,itemChosen},{0x00933bd0,itemClicked},
        {0x00933bd4,itemDoubleClicked},{0x00933bd8,mouseOn},{0x00933bdc,mouseOff},
        {0x00933c10,textChanged},{0x00933c14,textEnter},{0x00933c20,sliderChanged},{0x00933c24,sliderChanging},
        {0x00933404,cursorNormal},{0x00933408,cursorHidden}});

    drawing.Activate();
    auto& layout=drawing.Layout();layout.names=names;layout.context=this;
    layout.detach=LayoutDetach;layout.attach=LayoutAttach;layout.update=LayoutUpdate;
    layout.draw=LayoutDraw;layout.find=LayoutFind;layout.endDrawing=LayoutEnd;layout.beginDrawing=LayoutBegin;
    layout.diagnosticContext=Diagnostic;layout.missingObject=Missing;
    hubLua=std::make_unique<events::EventHubLuaRuntime>(events::EventHubLuaRuntime{
        input.EventHub(),*handlerNames,pre,other,handlerClasses.ids[static_cast<unsigned>(events::HandlerClass::Script)],objectsCell,nullptr,{}});
    handlers=std::make_unique<gui::GuiEventHandlerLuaContext>(gui::GuiEventHandlerLuaContext{
        *hubLua,eventLua,handlerClasses.ids[static_cast<unsigned>(events::HandlerClass::Node)],
        handlerClasses.ids[static_cast<unsigned>(events::HandlerClass::Hub)]});
    eventsLua=std::make_unique<gui::GuiEventLuaContext>(gui::GuiEventLuaContext{
        records,*records,*eventNames,eventLua,gui::guiEventHandlerFromBinding(),
        {this,ClassStrings},timeStep,&input.Events()});
    focus=std::make_unique<gui::WidgetFocusContext>(gui::WidgetFocusContext{
        selectedFocus,windows,eventNames,focusLost,focusGained,this,FocusDispatch});
    capture=std::make_unique<gui::WidgetCaptureContext>(gui::WidgetCaptureContext{
        selectedCapture,windows,eventNames,captureLost,captureGained,this,CaptureDispatch});
    fallback=std::make_unique<gui::WidgetEventFallbackContext>(gui::WidgetEventFallbackContext{
        eventNames,{coordinate,draw,hidden,inputClass,rootPc,wheelUp,wheelDown},*focus,*capture,this,
        FallbackHub,FallbackWidget,UpdateVisual,DrawVisual,DrawDelegate,Hit});
    dispatch=std::make_unique<gui::BaseWidgetEventComposition>(*fallback,records,*records,
        events::EventHubBindings{this,Capacity,nullptr});
    hierarchy=std::make_unique<gui::WidgetHierarchyContext>(gui::WidgetHierarchyContext{
        eventNames,coordinate,this,nullptr,nullptr,nullptr,nullptr,HierarchyDispatch});
    gui::BindBaseWidgetHierarchy(*hierarchy);
    metrics=std::make_unique<gui::WidgetMetricsUpdateContext>(gui::WidgetMetricsUpdateContext{
        arrays,*records,eventNames,coordinate,drawing.Fonts(),this,PropagateMetrics,MetricDispatch});
    destruction=std::make_unique<gui::WidgetDestructionContext>(gui::WidgetDestructionContext{
        names,*hierarchy,*focus,*capture,input.EventHub(),*records,this,DeleteObject,gui::ReleaseSemanticWidgetResource});
    lookup=std::make_unique<gui::WidgetTreeLookupContext>(gui::WidgetTreeLookupContext{
        names,this,FindVisual,FindWidgetVisual,FindWidget,Diagnostic,Missing});
    inputBridge=std::make_unique<gui::WidgetInputBridgeContext>(gui::WidgetInputBridgeContext{
        eventNames,mouse,keyboard,this,Embedded});
    nodes=std::make_unique<gui::GuiNodeLuaContext>(gui::GuiNodeLuaContext{
        input.EventHub(),strings,objects,codec,*hierarchy,*destruction,*dispatch,*lookup});
    nodes->handlers=hubLua.get();nodes->metrics=metrics.get();nodes->input=inputBridge.get();nodes->shownClass=&shown;
    nodes->handlerNames=handlerNames;nodes->guiNodeClass=&nodeClass;
    nodes->eventHubClass=&handlerClasses.ids[static_cast<unsigned>(events::HandlerClass::Hub)];
    nodes->eventNodeClass=&handlerClasses.ids[static_cast<unsigned>(events::HandlerClass::Node)];
    nodes->services=this;nodes->mainWindowRoot=MainRoot;nodes->handlerContext=handlers.get();
    visualRuntime=std::make_unique<gui::WidgetVisualRuntime>(gui::WidgetVisualRuntime{
        names,records,strings,objectsCell,objects,process.Bridge().FormatWorkspace(),layout,this,DeleteVisualChild,this,FreeObject});
    visuals=std::make_unique<gui::GuiVisualLuaContext>(gui::GuiVisualLuaContext{
        *visualRuntime,codec,this,OverrideResolution,BoxDraw,VisualOwner,VisualChildren});
    {
        gui::GuiVisual probe(*visuals);
        visualLayoutOffset=reinterpret_cast<unsigned char*>(&probe.layout())-reinterpret_cast<unsigned char*>(&probe);
    }
    distance=std::make_unique<gui::GuiDistanceLuaContext>(gui::GuiDistanceLuaContext{objectsCell,strings,objects,this,FreeObject});
    renderers=std::make_unique<gui::GuiRendererLuaRegistry>(*names);
    solid=std::make_unique<gui::GuiSolidBoxHittester>(objects);
    solid->AddRef(); // factory registry owner, independent of widget hook refs
    hitEntries[0]={&solidToken,names->Acquire("SolidBox")};
    hitEntries[1]={&sliderHitToken,names->Acquire("GuiSliderHittester")};
    hitFactories={2,2,reinterpret_cast<unsigned char*>(hitEntries.data())};
    hooks=std::make_unique<gui::WidgetLuaHookConfigurationContext>(gui::WidgetLuaHookConfigurationContext{
        names,renderers->HookFactories(),hitFactories,this,CreateHook});nodes->hooks=hooks.get();
    sliderRenderer=std::make_unique<gui::GuiSliderRendererLuaContext>(gui::GuiSliderRendererLuaContext{
        objects,*renderers,{gui::readGuiVisualLua,gui::pushGuiVisualLua}});
    buttonLife=std::make_unique<gui::GuiButtonLifecycleContext>(gui::GuiButtonLifecycleContext{
        input.EventHub(),eventNames,soundNames,defaultPress,defaultDouble,*destruction});
    buttonControl=std::make_unique<gui::GuiButtonControlContext>(gui::GuiButtonControlContext{
        eventNames,soundNames,input.EventHub(),input.EventTypes(),*capture,
        {rootPc,hidden,captureLost,pressed,released,hilite,unhilite},this,MouseButtons,ButtonHit,ButtonDispatch,PlaySound});
    buttons=std::make_unique<gui::GuiButtonLuaContext>(gui::GuiButtonLuaContext{*nodes,*buttonLife,*buttonControl,buttonClass});
    buttonRenderer=std::make_unique<gui::GuiButtonRendererLuaContext>(gui::GuiButtonRendererLuaContext{
        objects,{gui::readGuiVisualLua,gui::pushGuiVisualLua},{handlerNames,buttonClass,this,IsButton,ButtonRecord}});
    listLife=std::make_unique<gui::GuiVisualListLifecycleContext>(gui::GuiVisualListLifecycleContext{
        input.EventHub(),arrays,*destruction});
    listCore=std::make_unique<gui::GuiVisualListCoreContext>(gui::GuiVisualListCoreContext{
        *listLife,eventNames,itemsChanged,itemSelected,itemUnselected,mouseOn,mouseOff,this,ListDispatch,ScrollItem});
    listScroll=std::make_unique<gui::GuiVisualListScrollContext>(gui::GuiVisualListScrollContext{
        eventNames,scrolled,this,ListDispatch});
    listControl=std::make_unique<gui::GuiVisualListControlContext>(gui::GuiVisualListControlContext{
        *listCore,input.EventTypes(),*capture,*focus,
        {timeStep,processKeyboard,rootPc,hidden,itemChosen,itemClicked,itemDoubleClicked},this,
        KeyboardButtons,ListHit,ListActivation,ScrollUp,ScrollDown});
    lists=std::make_unique<gui::GuiVisualListLuaContext>(gui::GuiVisualListLuaContext{
        *nodes,*listCore,listClass,this,nullptr,listScroll.get(),listControl.get()});
    listViewBridge=std::make_unique<gui::GuiVisualListRendererBridge>(gui::GuiVisualListRendererBridge{
        handlerNames,listClass,this,IsButton,ListView});
    clips=std::make_unique<gui::GuiClipStackState>(drawing.Clips());
    listRenderer=std::make_unique<gui::GuiVisualListRendererLuaContext>(gui::GuiVisualListRendererLuaContext{
        objects,{gui::readGuiVisualLua,gui::pushGuiVisualLua},listViewBridge.get(),clips.get(),&drawing.ClipBindings()});
    listEvents=std::make_unique<gui::GuiVisualListEventLuaContext>(gui::GuiVisualListEventLuaContext{*eventsLua,eventNames});
    textProperties=std::make_unique<gui::GuiTextEditPropertiesContext>(gui::GuiTextEditPropertiesContext{
        drawing.Measurement(),drawing.Text().fontNames,strings,drawing.Text().lookup});
    textControls=std::make_unique<gui::GuiTextEditControlContext>(gui::GuiTextEditControlContext{
        eventNames,input.EventTypes().ids[static_cast<unsigned>(input::InputEventName::MouseMove)],*focus,*capture,this,EditorHit});
    textEditor=std::make_unique<gui::GuiTextEditContext>(gui::GuiTextEditContext{
        input.EventHub(),eventNames,strings,*textProperties,*textControls,*fallback,*destruction,
        {timeStep,processKeyboard,rootPc,hidden,shown,
            input.EventTypes().ids[static_cast<unsigned>(input::InputEventName::KeyboardDown)],
            input.EventTypes().ids[static_cast<unsigned>(input::InputEventName::KeyboardUp)],textChanged,textEnter},this,CurrentText});
    textEdits=std::make_unique<gui::GuiTextEditLuaContext>(gui::GuiTextEditLuaContext{*nodes,*textEditor,textEditClass});
    textRenderer=std::make_unique<gui::GuiTextEditRendererServices>(gui::GuiTextEditRendererServices{
        this,ReadEditor,SetFirstVisible,EditorCoordinate,Focused,drawing.TextDrawing(),drawing.TextBindings(),
        drawing.Measurement(),drawing.Clips(),drawing.ClipBindings()});
    extensions=std::make_unique<GameProcessGuiExtensionServices>(*visuals,drawing.Text(),objects,*textRenderer);extensions->Activate();
    styles=std::make_unique<GameGuiStandardStyleServices>(GameGuiStandardStyleState{sliderClass,nodeListClass},GameGuiControlWidgetViews(),
        process.Bridge(),*nodes,objects,*visuals,*buttonRenderer,*listRenderer,*textRenderer,drawing.Clips(),drawing.ClipBindings());
    styles->Activate(); //StdGuiSliderRenderer / StdGuiNodeListRenderer draw bodies (00609fd4, 0060c928)
    //005ca520 registers both hit-test factories. The live Lua hook registry
    //must expose the Slider factory before gui.Slider configures its hook.
    sliderHit=std::make_unique<GameGuiSliderHittester>(*styles);
    sliderHit->AddRef(); //registry ownership; widget hooks retain their own refs
    pictures=std::make_unique<gui::GuiPictureLuaContext>(gui::GuiPictureLuaContext{drawing.Pictures(),drawing.PicturesDrawing(),lua});
    rootInput=std::make_unique<gui::GuiRootInputLuaContext>(gui::GuiRootInputLuaContext{*nodes,*capture,*focus});
    controls=std::make_unique<GameGuiControlNodeServices>(GameGuiControlNodeState{
        sliderClass,nodeListClass,sliderChanged,sliderChanging,timeStep,visualListExtClass},*nodes,*fallback,input.EventTypes());controls->Activate();
    visualMenus=std::make_unique<GameMenuVisualLifetimeServices>(NativeMenuVisualLifetimeState{
        raceInput.get<lua_State*, 0x54>(),
        raceInput.get<NativeReplaySceneActivation*, 0x58>(),
        raceInput.get<NativeMenuVisualObject*, 0x5c>(),
        raceInput.get<std::uint32_t, 0x60>()});
    visualMenus->Activate();InitializeGameMenuVisualFiles();
    windowContext=std::make_unique<gui::GuiWindowContainerContext>(gui::GuiWindowContainerContext{
        input.EventHub(),eventNames,handlerNames,nodeClass,
        {mouse,rootPc,captureGained,captureLost,keyboard,processKeyboard,focusGained,focusLost},
        selectedCapture,selectedFocus,windows,this,CreateRoot,PropagateMetrics,DeleteRoot,IsWidget,MouseDriver,SetWindowFocus,WidgetDispatch});
    windowService=std::make_unique<GameGuiWindowServices>(NativeGameGuiWindowState{
        windows,windowsAllocator,windowHandle,windowClass},process.Bridge(),*windowContext);windowService->Activate();
    inputHubService=std::make_unique<GameGuiInputHubServices>(NativeGameGuiInputHubState{
        inputHub,windows,handlerClasses.ids[static_cast<unsigned>(events::HandlerClass::Hub)],
        handlerClasses.ids[static_cast<unsigned>(events::HandlerClass::Node)]},process.Bridge(),eventNames,handlerNames,
        input.EventTypes(),input.EventHub(),GameGuiWindowDispatch{this,WindowDispatch});inputHubService->Activate();
    cursorService=std::make_unique<GameGuiManagerServices>(NativeGameGuiManagerState{
        cursor,cursorNormal,cursorHidden,draw},process.Bridge(),names,eventNames,*visuals,drawing.Pictures(),drawing.PicturesDrawing());cursorService->Activate();
    menu=std::make_unique<GameMenuServices>(NativeMenuState{
        controller,scene,requests,dialog,dialogValue,previewChanged,previewColors,previewGroups,container,timeStep},
        process.Bridge(),lua,registrars,input.EventHub(),handlerClasses);menu->Activate();
    menu->BindLuaAttachment(Attach,Detach,this);menu->InitializeController();controllerInitialized=true;menu->InitializeRequests();
    menuGui=std::make_unique<GameMenuGuiServices>(process.Bridge(),*nodes,*visuals,drawing.Text(),*hooks,container);menuGui->Activate();
    menuScene=std::make_unique<GameMenuSceneServices>(NativeMenuSceneState{
        scene,fadeTime,flashMinimum,flashMaximum,flashDuration,sceneInput,scenePending,keyboard,mouse,
        trackPlacement,trackAngles,advertisementPlacement,advertisementAngles},*menu,drawing.Drawing(),
        drawing.Parameters(),drawing.DrawGlobals(),textureSelection,sceneQuad,firstUV,lastUV);
    menuScene->Activate();menuScene->InitializeScene();sceneInitialized=true;
    guiVideo=std::make_unique<GameGuiVideoServices>(GameGuiVideoClassState{
        videoClassWord0,videoClassWord1,videoClass,videoInstances,handlerNames},process.Bridge(),movies.Ogg(),
        *nodes,*fallback,layout,drawing.Parameters(),process.Exits(),this,MovieDraw);
    guiVideo->Activate();guiVideo->InitializeClass();
    hotkeys.Activate();
    shortcutDialog=std::make_unique<GameGuiShortcutDialogServices>(GameGuiShortcutDialogState{
        raceDialogs.get<lua_State*, 0x33c>(),
        raceDialogs.get<ScoreNativeTable<NativeGameGuiShortcutFile>, 0x340>(),
        raceDialogs.get<gui::WidgetEventFallbackRecord*, 0x350>(),
        raceDialogs.get<std::uint8_t, 0x354>(),
        raceDialogs.get<std::uint32_t[27], 0x358>(),
        raceDialogs.get<NativeScoreString, 0x3c4>(),
        raceDialogs.get<NativeReplaySceneActivation*, 0x3d4>()},hotkeys,process.Bridge(),process.Exits());
    shortcutDialog->Activate();shortcutDialog->InitializeGlobals();
    auto* box=new gui::GuiRendererFactory(objects);renderers->Add("StdBox",box);
    gui::registerDefaultGuiButtonRenderer(*buttonRenderer,*renderers,*visuals);
    gui::registerDefaultGuiVisualListRenderer(*listRenderer,*renderers,*visuals);
    renderers->Add("StdTextEdit",new gui::StdGuiTextEditRenderer(objects,*textRenderer,'|'));
    classBindings={
        {0x0085ff74,Properties},{0x008608ec,gui::registerEventLuaBindings},
        {0x008612c4,gui::registerPassUpEventLuaBindings},{0x00861ccc,gui::registerEventWithTextLuaBindings},
        {0x008626ec,gui::registerStdPcInputEventLuaBindings},{0x00863150,gui::registerTimeStepEventLuaBindings},
        {0x00863b70,static_cast<lua_CFunction>(gui::registerGuiDistanceLuaBindings)},
        {0x008645bc,RegisterGameGuiEventHandlerNodeLua},{0x00864f7c,RegisterGameGuiEventHandlerHubLua},
        {0x00865990,gui::registerGuiRendererLuaBindings},{0x008663bc,static_cast<lua_CFunction>(gui::registerGuiButtonRendererLuaBindings)},
        {0x00866e58,static_cast<lua_CFunction>(gui::registerGuiVisualListRendererLuaBindings)},
        {0x00867904,GameProcessGuiExtensionServices::RegisterTextEditRenderer},
        {0x00880f1c,RegisterGameGuiSliderRendererLua},{0x008683b8,RegisterGameGuiNodeListRendererLua},
        {0x00868e6c,static_cast<lua_CFunction>(gui::registerGuiNodeLuaBindings)},
        {0x008698d4,static_cast<lua_CFunction>(gui::registerGuiButtonLuaBindings)},
        {0x0086a324,static_cast<lua_CFunction>(gui::registerGuiTextEditLuaBindings)},
        {0x0086ad24,RegisterGameGuiVisualListExtLua},
        {0x0086b794,ListRegistrar},{0x0086c1f4,ListEventRegistrar},{0x0086cc3c,RegisterGameGuiSliderLua},
        {0x0086d644,RegisterGameGuiNodeListLua},{0x0087096c,static_cast<lua_CFunction>(gui::registerGuiVisualLuaBindings)},
        {0x008713a0,gui::registerStdGuiBoxVisualLuaBindings},{0x00871e1c,gui::registerStdGuiSimpleTextVisualLuaBindings},
        {0x0087288c,GameProcessGuiExtensionServices::RegisterTextVisual},{0x008732d4,gui::registerGuiHLSwitchVisualLuaBindings},
        {0x00873d68,gui::registerStdGuiPictureVisualLuaBindings},
        //GuiTilerVisual has no restored class yet (only hud\lada_criminal.gui): its original registrar runs as lifted code.
        {0x0088d2c0,gui::registerGuiBitmapFontLuaBindings},{0x008747f4,gui::registerGuiTextureTextVisualLuaBindings},{0x0087524c,gui::registerGuiMorphingVisualLuaBindings},{0x00876774,LiftedLuaEntry00876774}};
    functionBindings={{"addRenderer",gui::guiAddRendererLua},{"removeRenderer",gui::guiRemoveRendererLua},
        {"getMainWindowRoot",gui::guiGetMainWindowRootLua},{"getMouseCapture",gui::guiGetMouseCaptureLua},
        {"setMouseCapture",gui::guiSetMouseCaptureLua},{"getKeyboardFocus",gui::guiGetKeyboardFocusLua},
        {"setKeyboardFocus",gui::guiSetKeyboardFocusLua},{"getTextSize",gui::guiGetTextSizeLua},
        {"getPicSize",GetPictureSize},{"playClickSound",ClickSound},{"modalCycle",ModalCycle}};
    functionBindings.insert(functionBindings.end(),GameGuiShortcutLuaBindings,
        GameGuiShortcutLuaBindings+GameGuiShortcutLuaBindingCount);
    startup=std::make_unique<gui::GuiStartupContext>(gui::GuiStartupContext{
        {this,Constant},classBindings.data(),classBindings.size(),functionBindings.data(),functionBindings.size(),this,Width,Height});
    static const NativeGameGuiSimpleFontMethods receiverMethods{
        reinterpret_cast<decltype(NativeGameGuiSimpleFontMethods::update)>(ReceiverUpdate),
        reinterpret_cast<decltype(NativeGameGuiSimpleFontMethods::beginFrame)>(ReceiverBegin),
        reinterpret_cast<decltype(NativeGameGuiSimpleFontMethods::render)>(ReceiverDraw),
        reinterpret_cast<decltype(NativeGameGuiSimpleFontMethods::unused0c)>(ReceiverUnused0c),
        reinterpret_cast<decltype(NativeGameGuiSimpleFontMethods::unused10)>(ReceiverUnused10),
        reinterpret_cast<decltype(NativeGameGuiSimpleFontMethods::statistics)>(ReceiverStats),
        reinterpret_cast<decltype(NativeGameGuiSimpleFontMethods::available)>(ReceiverAvailable)};
    receiver.methods=&receiverMethods;std::fill(std::begin(receiver.classes),std::end(receiver.classes),-1);
}

void GameProcessGui::State::AttachLua(lua_State* vm) {
    dagor::script::bindDebugLuaContext(vm,debug);dagor::script::bindSystemLuaContext(vm,system);
    gui::bindGuiDistanceLuaContext(vm,*distance);gui::bindGuiVisualLuaContext(vm,*visuals);
    gui::bindGuiSliderRendererLuaContext(vm,*sliderRenderer);gui::bindGuiEventLuaContext(vm,*eventsLua);
    gui::bindGuiEventHandlerLuaContext(vm,*handlers);gui::bindGuiNodeLuaContext(vm,*nodes);gui::bindGuiNodeHandlerBridge(vm);
    gui::bindGuiButtonLuaContext(vm,*buttons);gui::bindGuiButtonRendererLuaContext(vm,*buttonRenderer);
    gui::bindGuiVisualListLuaContext(vm,*lists);gui::bindGuiVisualListRendererLuaContext(vm,*listRenderer);
    gui::bindGuiVisualListEventLuaContext(vm,*listEvents);gui::bindGuiTextEditLuaContext(vm,*textEdits);
    gui::bindGuiSimpleTextLuaContext(vm,drawing.Text());gui::bindGuiPictureLuaContext(vm,*pictures);
    gui::bindGuiTextSizeLuaContext(vm,drawing.TextSize());gui::bindGuiRootInputLuaContext(vm,*rootInput);
    controls->BindLuaEventEndpoints(vm,*eventsLua);extensions->Bind(vm);gui::bindGuiStartupContext(vm,*startup);
}

void GameProcessGui::State::InitializeWindow() {
    // RegisterGameGuiSimpleFontInput007055EC initializes this queue before
    // installing either GUI device. Centering the mouse emits its first event.
    input::InitializeMessageBuffer(input.Messages());
    if(container)return;
    if(!soundNames)throw std::logic_error("Compose the original GUI sound name map before GUI initialization");
    if(!input.GuiKeyboardGlobals().driver)input.GuiKeyboardModule().Install();
    if(!input.GuiMouseGlobals().driver)input.GuiMouseModule().Install();
    input.GuiKeyboardModule().Initialize();input.GuiMouseModule().Initialize();
    // 009A11E0 is the actual application HWND. 009A11E4 (DeviceWindow) is
    // only an optional externally supplied device window and remains null
    // when the original driver creates its own window. GUI producers locate
    // the canonical container by its +58 HWND before converting PC events.
    windowHandle=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
        input::CurrentGuiInputWindow(input.Windows())));
    if(!windowHandle)throw std::logic_error("Original GUI requires the live application window");
    drawing.Begin(0,0);drawing.End();
    receiver.width=static_cast<std::int32_t>(Width(this));receiver.height=static_cast<std::int32_t>(Height(this));
    input.SetMouseViewport(receiver.width,receiver.height);
    container=new gui::GuiWindowContainer(windowHandle,*windowContext);
    //006fa724 and the native dialog code borrow this same canonical record.
    raceProjection.get<gui::GuiWindowContainerRecord*, 0x248>()=&container->record();
    raceProjection.get<gui::ConsoleWidgetRecord*, 0x24c>()=container->record().root;
    //00705184 attaches the scene input receiver before widget routing. The
    //process receiver owns these same native callbacks and shortcut registry.
    events::AppendEventHandler(container->record().hub.before,this,SceneInput,8,input.EventHub().bindings);
    InitializeGameGuiGlobalShortcuts(receiver,*eventNames,GameFlySceneServices::Required().shortcuts);
    windowsAllocator=process.Bridge().RequiredDefaultAllocator();
    auto* alias=&container->record();foundation::InsertRecords(windows,*records,0,1,sizeof(alias),&alias,8);
    if(input::FindGuiInputSource(input.Windows(),reinterpret_cast<void*>(windowHandle))!=
       reinterpret_cast<input::GuiInputSourceRecord*>(alias))
        throw std::logic_error("Original GUI input source is absent from the canonical window registry");
    LrcLog("[GUI_WINDOW] Registered canonical input source=%p HWND=%p\n",alias,
        reinterpret_cast<void*>(windowHandle));
    auto& root=*reinterpret_cast<gui::WidgetEventFallbackRecord*>(container->record().root);
    container->record().metrics.values[0]=static_cast<float>(receiver.width);
    container->record().metrics.values[1]=static_cast<float>(receiver.height);
    gui::GuiTextPoint fontMetrics{};gui::GetGuiTextFontMetrics(drawing.Fonts(),fontMetrics,0);
    container->record().metrics.values[2]=fontMetrics.x;container->record().metrics.values[3]=fontMetrics.y;
    PropagateMetrics(this,root,&container->record().metrics);Coordinate(root);
    inputHub=CreateGameGuiInputHub();cursor=CreateGameGuiCursorManager();dialog=reinterpret_cast<NativeMenuDialog*>(cursor);
    SelectGameGuiCursor(cursor,&cursorHidden);
    AddGameGuiCursorPicture(cursor,&cursorNormal,32,32,8,8,"ui/arrowcur");
    gui::SetFocusedWidget(reinterpret_cast<gui::ConsoleWidgetRecord*>(&root),*focus);
    auto* mouseDriver=input.GuiMouseGlobals().driver;
    if(mouseDriver) {
        input::GuiMouseCoordinates position{receiver.width*.5f,receiver.height*.5f};input::SetGuiMousePosition(*mouseDriver,position);
        receiver.previousMouseButtons=input::GuiMouseButtons(*mouseDriver);
    }
}

GameProcessGui::GameProcessGui(GameProcessFoundation& p,GameProcessInput& i,GameProcessVideo& v,GameProcessMovies& m)
    :state_(std::make_unique<State>(p,i,v,m)) {}
GameProcessGui::~GameProcessGui() {
    try {Shutdown();} catch(const std::exception& e) {LrcLog("[GUI SHUTDOWN] %s\n",e.what());}
    if(activeGui==this)activeGui=nullptr;if(State::current==state_.get())State::current=nullptr;
}
void GameProcessGui::Activate() {
    auto& s=*state_;if(s.activated)return;activeGui=this;State::current=&s;s.Compose();s.activated=true;
}
void GameProcessGui::Initialize(const char* fonts,const char* hotkeys) {InitializeFonts(fonts);InitializeHotkeys(hotkeys);}
void GameProcessGui::InitializeFonts(const char* path) {
    auto& s=*state_;if(s.initialized)return;if(!s.activated)Activate();
    s.drawing.LoadFonts(path);s.InitializeWindow();s.initialized=true;
    if(s.receiverCell)*s.receiverCell=&s.receiver;
    LrcLog("[GUI] Original fonts, window, input and Lua contexts initialized (%dx%d)\n",s.receiver.width,s.receiver.height);
}
void GameProcessGui::InitializeHotkeys(const char* path) {SetGameGuiHotkeyFile(path);}
void GameProcessGui::BindFrameReceiver(NativeGameGuiSimpleFontInput*& cell) {auto& s=*state_;s.receiverCell=&cell;if(s.initialized)cell=&s.receiver;}
void GameProcessGui::CancelMouseCaptureIfActive() {
    if(!activeGui)return;
    auto& s=*activeGui->state_;if(s.cancellingMouseCapture)return;
    struct CancellationGuard {
        bool& flag;
        explicit CancellationGuard(bool& value):flag(value){flag=true;}
        ~CancellationGuard(){flag=false;}
    } guard(s.cancellingMouseCapture);
    try {
        if(s.container&&s.container->record().root&&s.capture)
            gui::SetCapturedWidget(nullptr,*s.capture);
    } catch(...) {State::ReleaseMouse(&s);throw;}
    // ReleaseCapture synchronously delivers WM_CAPTURECHANGED. Keep the guard
    // active across that message and cover initialization without a GUI root.
    State::ReleaseMouse(&s);
}
void GameProcessGui::Update(float seconds) {
    auto& s=*state_;if(!s.initialized||s.closing)return;
    if(seconds>0) {
        events::TimeStepEventRecord step;events::InitializeEvent(step,s.timeStep,*s.eventNames);step.virtualTable=0x00a02db8;step.dt=seconds;
        EventReference cleanup{step,*s.eventNames};DispatchGameGuiInputHub(s.inputHub,step);
        if(!s.controller.watching)s.menu->Tick(s.controller,step);
    }
    bool bufferedAllowed=true;
    while(auto* event=s.input.ReadNextBufferedEvent(bufferedAllowed)) {
        const bool probe=s.IsButtonProbeEvent(*event)&&s.buttonProbeCount<64;
        struct ProbeScope {
            bool& active;bool previous;
            ProbeScope(bool& cell,bool value):active(cell),previous(cell){active=value;}
            ~ProbeScope(){active=previous;}
        } probeScope(s.buttonProbeActive,probe);
        if(probe){++s.buttonProbeCount;s.cursorProbePending=true;}
        try {
            const auto allowed=bufferedAllowed&&s.input.WindowInputAllowed();
            if(probe) {
                float x=0,y=0;std::uint32_t buttons=0;
                if(event->data.pc.mouse) {
                    event->data.pc.mouse->Position(x,y);
                    buttons=input::GetGuiMouseSnapshotButtons(*event->data.pc.mouse);
                }
                LrcLog("[GUI_DEQUEUE] seq=%u class=%s action=%s button=%d source=%08x snapshot=(%.1f,%.1f) buttons=%08x live=(%.1f,%.1f,%08x) allowed=%u valid=%u windows=%d\n",
                    s.buttonProbeCount,s.eventNames->Name(event->eventClass),s.eventNames->Name(event->action),
                    event->data.pc.button,event->data.pc.value,x,y,buttons,s.input.Mouse().state.x,
                    s.input.Mouse().state.y,s.input.Mouse().state.buttons,allowed?1u:0u,bufferedAllowed?1u:0u,s.windows.count);
            }
            if(allowed) {
                const auto result=DispatchGameGuiInputHub(s.inputHub,*event);
                if(probe)LrcLog("[GUI_DISPATCH_RESULT] seq=%u result=%d\n",s.buttonProbeCount,result);
            }
        } catch(...) {
            if(event->virtualTable==0x009e5510)input::DeleteJoystickInputEvent(event,1,s.input.Events());
            else input::DeletePcInputEvent(event,1,s.input.Events());throw;
        }
        if(event->virtualTable==0x009e5510)input::DeleteJoystickInputEvent(event,1,s.input.Events());
        else input::DeletePcInputEvent(event,1,s.input.Events());
    }
    if(auto* scene=GameCurrentScene()) GameExtendedSceneDispatch(*scene).update(scene);
    WaitVideoMicroseconds(2500);
}
void GameProcessGui::Draw() {
    auto& s=*state_;if(!s.initialized||s.closing||!s.container)return;
    //A transition painter owns the loading frame; the outgoing menu/HUD must not cover it.
    if(s.video.Painter()==&StartupSplashPainter())return;
    //0070428c renders the active scene before dispatching the GUI draw event.
    //PhysicalScene's render callback selects the HUD vehicle and reveals the
    //script's initially hidden interface; MenuScene owns its fade pass here.
    if(auto* scene=GameCurrentScene()) GameExtendedSceneDispatch(*scene).render(scene);
    s.drawing.Begin(s.receiver.width,s.receiver.height);
    try {
        events::EventRecord event;events::InitializeEvent(event,s.draw,*s.eventNames);EventReference cleanup{event,*s.eventNames};
        event.handler=s.container->record().root;
        DispatchGameGuiWidgetEvent(*reinterpret_cast<gui::WidgetEventFallbackRecord*>(s.container->record().root),event);
        if(s.cursor) {
            gui::GuiTextPoint cursor{};input::GuiMouseCoordinates p{};
            if(auto* live=s.input.GuiMouseGlobals().driver)input::GuiMousePosition(*live,p);
            cursor={p.x,p.y};UpdateGameGuiCursor(s.cursor,&cursor,&s.container->record().metrics);
            if(s.cursorProbePending) {
                s.cursorProbePending=false;const auto params=s.drawing.Parameters();
                const auto at=s.cursor->currentIndex;gui::GuiVisual* visual=nullptr;
                if(at>=0&&at<s.cursor->cursors.count)visual=s.cursor->cursors.entries[at].visual;
                const auto rect=visual?visual->layout().properties.geometry.rectangle:gui::WidgetGeometryRectangle{};
                LrcLog("[GUI_CURSOR_PROBE] seq=%u native=(%.1f,%.1f) cursorRect=(%.1f,%.1f,%.1f,%.1f) valid=%u receiver=(%d,%d) scale=(%.1f,%.1f) projection=(%.3f,%.3f,%.3f,%.3f) viewport=(%.1f,%.1f,%.1f,%.1f)\n",
                    s.buttonProbeCount,p.x,p.y,rect.x,rect.y,rect.width,rect.height,visual?1u:0u,
                    s.receiver.width,s.receiver.height,params.scale.x,params.scale.y,params.projection.left,
                    params.projection.top,params.projection.right,params.projection.bottom,
                    params.viewport.left,params.viewport.top,params.viewport.right,params.viewport.bottom);
            }
        }
        s.drawing.End();
    } catch(...) {s.drawing.End();throw;}
}
void GameProcessGui::BeforeReset() {state_->drawing.BeforeReset();}
void GameProcessGui::AfterReset() {state_->drawing.AfterReset();}
void GameProcessGui::Shutdown() {
    auto& s=*state_;if(!s.activated||s.closing)return;s.closing=true;
    if(s.consoleComposition)s.consoleComposition->Shutdown();
    s.console.ReleaseHistoryResult();
    //Close the independent modal VM/root while their actual GUI owners still exist.
    if(s.shortcutDialog&&s.shortcutDialog->state.lua)ClearGameGuiShortcutDialog();
    ReleaseGameMenuVisualResources();
    ReleaseGameRaceGuiDialog();
    s.primitives.reset();s.lifeBar.reset();s.minimap.reset(); //borrows the visual/picture contexts below
    // Native input workers read the same window registry. Pause and detach
    // their GUI clients before the original graph and its window records die.
    if(s.input.GuiKeyboardGlobals().driver||s.input.GuiMouseGlobals().driver)s.input.DetachGuiClients();
    ReleaseGameGuiGlobalShortcuts(s.receiver,*s.eventNames);
    if(s.receiverCell&&*s.receiverCell==&s.receiver)*s.receiverCell=nullptr;
    if(s.controllerInitialized) {s.menu->ClearController(s.controller);s.menu->DestroyControllerBase(s.controller);
        track_storage::Release(s.controller.filename);s.controllerInitialized=false;}
    s.menu->ClearRequests();if(s.requests.entries)s.requests.allocator->methods->release(s.requests.allocator,s.requests.entries);s.requests={};
    if(s.container) {
        auto*& publishedWindow=raceProjection.get<gui::GuiWindowContainerRecord*, 0x248>();
        if(publishedWindow==&s.container->record()) {
            publishedWindow=nullptr;
            raceProjection.get<gui::ConsoleWidgetRecord*, 0x24c>()=nullptr;
        }
        delete s.container;s.container=nullptr;
    }
    if(s.windows.data)s.records->release(s.records->context,s.windows.data);s.windows={};
    // Original explicit Lua deletion owns widget lifetime. Clean any remaining
    // detached top-level nodes while the same native event services are live.
    while(!s.nodes->nodes.empty()) {
        gui::GuiNode* root=nullptr;for(auto& item:s.nodes->nodes)if(!item.first->parent){root=item.second;break;}
        if(!root)throw std::logic_error("Detached GUI graph has no root");delete root;
    }
    s.listViews.clear();
    s.visualChildProperties.clear(); // the menu VM is closed; cached descriptors release their genuine DObject references
    if(s.cursor) {DestroyGameGuiCursorManager(s.cursor,1);s.cursor=nullptr;s.dialog=nullptr;}
    if(s.inputHub) {DestroyGameGuiInputHub(s.inputHub,1);s.inputHub=nullptr;}
    s.renderers->Clear();if(auto* owner=s.solid.release())owner->Release();
    if(auto* owner=s.sliderHit.release())owner->Release();
    s.styles.reset(); //keep style services alive until all control hooks are released
    if(s.consoleClassAcquired){s.handlerNames->Release(s.consoleListClass);s.consoleListClass=-1;s.consoleClassAcquired=false;}
    if(s.sceneInitialized) {DestroyGameMenuScene(s.scene,0);s.sceneInitialized=false;}
    //InitializeGlobals registered the original CRT exits for hotkey/script/file storage.
    //Those process owners outlive this graph; avoid freeing the same headers twice here.
    if(!s.shortcutDialog)track_storage::Release(s.hotkeyFilename);
    s.drawing.Shutdown();s.initialized=false;
    for(auto& entry:s.eventIds)if(entry.second!=-1)s.eventNames->Release(entry.second);
    s.eventIds.clear();
    for(auto* id:{&s.nodeClass,&s.buttonClass,&s.listClass,&s.textEditClass,&s.sliderClass,&s.nodeListClass,&s.visualListExtClass,&s.windowClass}) {
        if(*id!=-1)s.handlerNames->Release(*id);*id=-1;
    }
    for(auto* id:{&s.cursorNormal,&s.cursorHidden,&s.hitEntries[0].name,&s.hitEntries[1].name}) {
        if(*id!=-1)s.names->Release(*id);*id=-1;
    }
    LrcLog("[GUI] Lua state, original GUI graph, movies and drawing resources released\n");
}
void GameProcessGui::ComposeConsole(console::ConsoleDisplayState& display,console::ConsoleHistoryContext& history,
    console::ConsoleControlsContext& controls,console::CommandDispatcher& commands) {
    auto& s=*state_;if(!s.activated||!s.controls)throw std::logic_error("GUI must be composed before console dependencies");
    s.console.Bind(display,history,controls,commands);
    if(s.consoleComposition)return;
    s.consoleListClass=s.handlerNames->Acquire("CLSID_GuiConsoleList");s.consoleClassAcquired=true;
    try {
        s.consoleComposition=std::make_unique<GameGuiConsoleComposition>(*this,s.process,*s.controls,s.drawing,
            *s.renderers,*s.visuals,s.consoleListClass,s.timeStep,s.constants.at(0x009a1dfcu),
            s.constants.at(0x009a1e00u),s.rootPc,display,controls);
    }catch(...){s.handlerNames->Release(s.consoleListClass);s.consoleListClass=-1;s.consoleClassAcquired=false;throw;}
}
dagor::script::GameLuaRuntime& GameProcessGui::Lua() noexcept {return state_->lua;}
lua_State* GameProcessGui::CreateScriptState() {
    auto& s=*state_;
    return dagor::script::createGameLuaState(s.lua,s.registrars,State::Attach,&s);
}
void GameProcessGui::CloseScriptState(lua_State* vm) {
    dagor::script::closeGameLuaState(vm);
    state_->controls->DetachLuaEventEndpoints(vm);
    //Other live VMs may still borrow visual property descriptors. The cache
    //is released by GUI shutdown after all script states have been closed.
}
gui::ScreenLogDrawBindings& GameProcessGui::ScreenDrawing() noexcept {return state_->drawing.Drawing();}
GameProcessGuiDrawing& GameProcessGui::Drawing() noexcept {return state_->drawing;}
//006935C8 always begins the native 640x480 coordinate frame. Its original
//vertex-buffer guard cannot serve as a host Begin: our GUI submits real UP
//geometry and owns its own buffer lifetime. Keep the original scale/clip
//cells coherent for lifted GUI callers, while Lua drawing begins separately
//with the receiver's dimensions in Draw().
extern "C" void __cdecl lrcHost_006935c8() {
    auto& drawing=GameProcessGui::Required().Drawing();
    drawing.Begin(640,480);
    const auto parameters=drawing.Parameters();
    const auto width=parameters.viewport.right-parameters.viewport.left;
    const auto height=parameters.viewport.bottom-parameters.viewport.top;
    if(!(width>0)||!(height>0))return;
    raceScene.get<float, 0x334>()=width/640.0f;
    raceScene.get<float, 0x340>()=height/480.0f;
    raceScene.get<float, 0x348>()=640.0f/width;
    raceScene.get<float, 0x34c>()=480.0f/height;
    raceScene.get<float, 0x35c>()=0;
    raceScene.get<float, 0x364>()=640.0f;
    raceScene.get<float, 0x36c>()=0;
    raceScene.get<float, 0x374>()=480.0f;
    raceScene.get<std::int32_t, 0x360>()=0;
    raceScene.get<std::int32_t, 0x368>()=static_cast<std::int32_t>(width);
    raceScene.get<std::int32_t, 0x370>()=0;
    raceScene.get<std::int32_t, 0x378>()=static_cast<std::int32_t>(height);
}
void GameProcessGui::DrawTextureQuad(dagor_native::dx9::Texture2DRecord* texture,float left,float top,
    float right,float bottom,float baseU,float baseV,float axisXU,float axisXV,float axisYU,float axisYV) {
    state_->drawing.DrawTextureQuad(texture,left,top,right,bottom,baseU,baseV,axisXU,axisXV,axisYU,axisYV);
}
//006942B8: four float stack arguments, RET10. PhysicalScene uses this solid
//rectangle for the original return-to-road fade. The lifted vertex-buffer
//path has no live GUI buffer; submit through the owner used by Lua geometry.
extern "C" void __stdcall lrcHost_006942b8(float left,float top,float right,float bottom) {
    if(left>right)std::swap(left,right);
    if(top>bottom)std::swap(top,bottom);
    left=std::max(left,raceScene.get<float, 0x35c>());
    right=std::min(right,raceScene.get<float, 0x364>());
    top=std::max(top,raceScene.get<float, 0x36c>());
    bottom=std::min(bottom,raceScene.get<float, 0x374>());
    if(!(right>left)||!(bottom>top))return;
    const auto color=raceScene.get<std::uint32_t, 0x380>();
    GameProcessGui::Required().Drawing().DrawBox({left,top,right-left,bottom-top},color,0,0);
    raceScene.get<std::uint32_t, 0x354>()=0; //native rectangle selects no texture
}
//00694CA0: ECX=texture, ten float stack arguments, RET28. Route the pause
//snapshot through the same live GUI texture owner as movies and pictures.
extern "C" void __fastcall lrcHost_00694ca0(dagor_native::dx9::Texture2DRecord* texture,void*,
    float left,float top,float right,float bottom,float baseU,float baseV,
    float axisXU,float axisXV,float axisYU,float axisYV) {
    GameProcessGui::Required().DrawTextureQuad(texture,left,top,right,bottom,
        baseU,baseV,axisXU,axisXV,axisYU,axisYV);
}
std::int32_t& GameProcessGui::DrawEventClass() noexcept {return state_->draw;} //009a1de0
const dagor::script::GameLuaRegistrars& GameProcessGui::Registrars() noexcept {return state_->registrars;}
GameMenuServices& GameProcessGui::Menu() noexcept {return *state_->menu;}
void GameProcessGui::ComposeMinimap(NativeMinimapState cells,GameMinimapTraffic& traffic,std::uint32_t& mathCpu) {
    auto& s=*state_;
    if(!s.activated||!s.visuals)throw std::logic_error("Minimap composition needs the activated GUI visual context");
    if(s.minimap)throw std::logic_error("Minimap services are already composed");
    s.minimap=std::make_unique<GameMinimapServices>(cells,GameFoundationBridge::Required(),*s.visuals,
        s.drawing.Pictures(),s.textureSelection,traffic,mathCpu);
    s.minimap->Activate();
}
void GameProcessGui::ComposeLifeBar() {
    auto& s=*state_;
    if(!s.activated||!s.visuals)throw std::logic_error("LifeBar composition needs the activated GUI visual context");
    if(s.lifeBar)return;
    s.primitives=std::make_unique<GameGuiDrawPrimitivesServices>(s.drawing.QuadPrimitives(),s.drawing.TextBindings(),
        s.primitiveTranslation,s.primitiveUnit);
    s.primitives->Activate();
    s.lifeBar=std::make_unique<GameLifeBarServices>(GameFoundationBridge::Required(),*s.visuals,
        s.drawing.Pictures(),s.drawing.QuadPrimitives(),s.drawing.TextBindings(),s.textureSelection);
    s.lifeBar->Activate();
}
foundation::GlobalNameMap*& GameProcessGui::SoundNames() noexcept {return state_->soundNames;}
GameProcessGui& GameProcessGui::Required() {if(!activeGui)throw std::logic_error("Process GUI owner is not active");return *activeGui;}

}
