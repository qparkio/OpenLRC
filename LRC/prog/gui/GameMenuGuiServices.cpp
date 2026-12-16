#include "GameMenuGuiServices.h"
#include "integration/GameGuiControlNodes.h"
#include "integration/GameGuiShortcutDialog.h"
#include "game/GameTrackStorage.h"
#include "gui/WidgetConstruction.h"
#include "gui/WidgetHierarchy.h"
#include "ScriptSys/ScriptRuntime.h"
#include <memory>
#include <new>
#include <string>
#include <stdexcept>

namespace lrc::game {
namespace {
GameMenuGuiServices* activeGui = nullptr;
class MenuRoot final : public gui::GuiNode {
public:
    MenuRoot(gui::GuiNodeLuaContext& context,
        std::shared_ptr<gui::WidgetEventFallbackRecord> storage)
        : GuiNode(context, std::move(storage), &DestroyRecord, &context) {}
private:
    static void DestroyRecord(gui::WidgetEventFallbackRecord& record, void* context) {
        gui::DestroyBaseWidget(record, static_cast<gui::GuiNodeLuaContext*>(context)->destruction);
    }
};
foundation::DObject* createDrawHook(GameMenuGuiServices& service,
    gui::WidgetEventFallbackRecord& root, std::int32_t name) {
    auto& registry = service.hooks.drawFactories;
    const auto count = registry.count;
    for (std::int32_t i = 0; i < count; ++i) {
        auto* entries = reinterpret_cast<gui::WidgetHookFactoryEntry*>(registry.data);
        if (entries[i].name == name && entries[i].factory)
            return service.hooks.create(service.hooks.context, *entries[i].factory, root);
    }
    return nullptr;
}
}
GameMenuGuiServices::GameMenuGuiServices(GameFoundationBridge& foundation,
    gui::GuiNodeLuaContext& nodes, gui::GuiVisualLuaContext& visuals,
    gui::GuiSimpleTextLuaContext& text, gui::WidgetLuaHookConfigurationContext& hooks,
    gui::GuiWindowContainer*& container) noexcept
    : foundation(foundation), nodes(nodes), visuals(visuals), text(text), hooks(hooks), container(container) {}
GameMenuGuiServices::~GameMenuGuiServices() { Deactivate(); }
void GameMenuGuiServices::Activate() {
    if (activeGui && activeGui != this) throw std::logic_error("Menu GUI already composed");
    activeGui = this;
}
void GameMenuGuiServices::Deactivate() noexcept { if (activeGui == this) activeGui = nullptr; }
GameMenuGuiServices& GameMenuGuiServices::Required() {
    if (!activeGui) throw std::logic_error("Menu GUI is not composed");
    return *activeGui;
}
gui::WidgetEventFallbackRecord* GameMenuGuiServices::CreateRoot() {
    auto* memory = foundation.DefaultAllocator(); //native009b6a28, no lazy getter
    auto* root = static_cast<gui::WidgetEventFallbackRecord*>(memory->methods->allocate(memory, 0x1ac));
    if (!root) return nullptr;
    try { gui::ConstructBaseWidget(*root, 0.0f, 0.0f, 5, nodes.events); }
    catch (...) { foundation.ReleaseAnyMemory(root); throw; }
    auto* foundationOwner = &foundation;
    std::shared_ptr<gui::WidgetEventFallbackRecord> storage(root,
        [foundationOwner](gui::WidgetEventFallbackRecord* record) { foundationOwner->ReleaseAnyMemory(record); });
    // The facade is host ownership only; the original allocation is the full
    // untouched native record, not a zero-filled make_shared record.
    auto* owner = new MenuRoot(nodes, std::move(storage));
    return &owner->record();
}
void GameMenuGuiServices::DeleteRoot(gui::WidgetEventFallbackRecord& root) {
    const auto found = nodes.nodes.find(&root);
    if (found == nodes.nodes.end()) throw std::logic_error("Menu root has no actual Engine GUI owner");
    delete found->second;
}
void GameMenuGuiServices::AttachRoot(gui::WidgetEventFallbackRecord& root) {
    auto* mainRoot = container->record().root;
    gui::AppendWidgetChild(*reinterpret_cast<gui::WidgetHierarchyRecord*>(mainRoot),
        reinterpret_cast<gui::WidgetHierarchyRecord*>(&root), nodes.hierarchy);
}
void GameMenuGuiServices::PushRoot(lua_State* state, gui::WidgetEventFallbackRecord* root) {
    //0052d4d4..0052d620: four-byte native pointer word, borrowed marker.
    //The semantic owner is resolved beside the record, not stored in userdata.
    PushGameGuiNodeLua(state, root ? &ResolveGameGuiNode(nodes, *root) : nullptr);
    lua_pushliteral(state, "root_node");
    lua_insert(state, -2);
    lua_settable(state, LUA_GLOBALSINDEX);
}
gui::WidgetEventFallbackRecord* GameMenuGuiServices::CreateScriptErrorRoot(const char* message,
    gui::WidgetEventFallbackRecord* parent) {
    auto* root = CreateRoot();
    if(!root)throw std::bad_alloc();
    try {
    root->geometry.width.parentWidthPercent = 100.0f; //+c0
    root->geometry.height.metric3 = 4.0f; //+dc
    const auto name = hooks.names->Acquire("StdBox");
    foundation::DObject* replacement = nullptr;
    bool temporaryReference = false;
    try {
        replacement = createDrawHook(*this, *root, name);
        if (replacement) { replacement->AddRef(); temporaryReference = true; }
        auto* previous = static_cast<foundation::DObject*>(root->drawDelegate);
        root->drawDelegate = replacement;
        if (replacement) replacement->AddRef();
        if (previous) previous->Release();
        if (replacement) { temporaryReference = false; replacement->Release(); }
    } catch (...) {
        if (temporaryReference) replacement->Release();
        if (name != -1) hooks.names->Release(name);
        throw;
    }
    if (name != -1) hooks.names->Release(name);
    // The existing Engine owns text/font/measurement and the semantic visual.
    // Its layout is kept distinct from the native 10C deleting-owner ABI.
    auto visual = std::make_unique<gui::StdGuiSimpleTextVisual>(visuals, text);
    visual->textColor = 0xff000000u;
    visual->setText(message);
    visual->layout().properties.geometry.width.parentWidthPercent = 100.0f; //native+80
    visual->layout().properties.geometry.height.parentHeightPercent = 100.0f; //native+ac
    root->firstVisual = visual.release(); //native+194, ownership transfers to root
    if(parent)gui::AppendWidgetChild(*reinterpret_cast<gui::WidgetHierarchyRecord*>(parent),
        reinterpret_cast<gui::WidgetHierarchyRecord*>(root),nodes.hierarchy);
    else AttachRoot(*root);
    return root;
    } catch(...) {DeleteRoot(*root);throw;}
}
void GameMenuGuiServices::ShowScriptError(const char* message) {
    //The native path clears its menu VM before consuming this borrowed string.
    //Keep the exact diagnostic alive across that destructive owner operation.
    const std::string ownedMessage=message?message:"";
    auto& menu=GameMenuServices::Required();
    menu.ClearController(menu.state.controller);
    menu.state.controller.root=CreateScriptErrorRoot(ownedMessage.c_str());
}
void ReportGameMenuScriptError(const LuaException* exception) {
    //005347e0 passes the two-word exception pointer to0061bbf0. Only RUN and
    // SYNTAX inspect its state and the top stack string. The native sequence
    // passes that borrowed string onward before ShowScriptError closes Lua.
    const char* message = exception->status == LUA_ERRRUN || exception->status == LUA_ERRSYNTAX
        ? lua_tostring(exception->state, -1) : nullptr;
    const std::string description=dagor::script::errorDescription(exception->status,message);
    //Compatibility ownership repair: donor004382B2 always cleared the main
    //controller, even for an independent shortcut VM. Keep its visible native
    //error presentation, but attach it to that VM's real modal root.
    if(ReportGameGuiShortcutDialogError(exception->state,description.c_str()))return;
    GameMenuGuiServices::Required().ShowScriptError(description.c_str());
}
}
