#include "GameMenuController.h"
#include "GameMenuGuiServices.h"
#include "integration/GameGuiStartup.h"
#include "GameMenuScene.h"
#include "game/GameModeRoutines.h"
#include "game/GamePlayerCar.h"
#include "game/GameTrackStorage.h"
#include "ScriptSys/ScriptRuntime.h"
#include <sys/stat.h>
#include <stdexcept>

extern "C" int __cdecl _purecall();

namespace dagor::script {
void raiseGameLuaError(GameLuaRuntime&, lua_State*, const char*, const char*);
}

namespace lrc::game {
namespace {
GameMenuServices* activeMenu = nullptr;
struct MenuGuiAttachment {
    GameGuiStartupServices& startup;
    bool completed = false;
};
void attachMenuGui(lua_State* state, void* context) {
    auto& attachment = *static_cast<MenuGuiAttachment*>(context);
    AttachGameGuiStartupLua(state, &attachment.startup);
    attachment.completed = true;
}
NativeMenuController& controllerFromHandler(NativeMenuScriptHandler* node) {
    return *reinterpret_cast<NativeMenuController*>(reinterpret_cast<std::uint8_t*>(node) - 4);
}
void __fastcall destroyHandler(NativeMenuScriptHandler* node, void*, std::uint32_t flags) {
    auto& controller = controllerFromHandler(node);
    DestroyGameMenuController(controller);
    if (flags & 1) GameMenuServices::Required().foundation.ReleaseAnyMemory(&controller);
}
void __fastcall destroyBaseHandler(NativeMenuScriptHandler* node, void*, std::uint32_t flags) {
    auto& controller = controllerFromHandler(node);
    GameMenuServices::Required().DestroyControllerBase(controller);
    if (flags & 1) GameMenuServices::Required().foundation.ReleaseAnyMemory(&controller);
}
std::int32_t __fastcall tickHandler(NativeMenuScriptHandler* node, void*, events::EventRecord* event, void*) {
    return GameMenuServices::Required().Tick(controllerFromHandler(node), *event);
}
std::int32_t __fastcall unusedHandler(NativeMenuScriptHandler*, void*, std::uint32_t) { return 0; } //0048fda8,RET4
std::uint8_t __fastcall isHandlerClass(NativeMenuScriptHandler*, void*, std::int32_t consumed) {
    auto& classes = GameMenuServices::Required().handlerClasses;
    auto& names = events::RequireHandlerClasses(classes);
    return events::IsHandlerNodeClass(consumed, classes.ids[0], names);
}
std::int32_t __fastcall handlerClass(NativeMenuScriptHandler*, void*) {
    auto& classes = GameMenuServices::Required().handlerClasses;
    auto& names = events::RequireHandlerClasses(classes);
    return events::AcquireHandlerNodeClass(classes.ids[0], names);
}
const char* __fastcall handlerClassName(NativeMenuScriptHandler*, void*) { return events::HandlerNodeClassName(); }
void __fastcall pushHandler(NativeMenuScriptHandler* node, void*, lua_State* state) {
    events::EventLuaContext context{&GameMenuServices::Required().foundation.StringBackend()};
    events::PushHandlerNodeLua(state, reinterpret_cast<events::EventHandlerNodeRecord*>(node), context);
}
const NativeMenuScriptHandlerMethods handlerMethods{
    reinterpret_cast<decltype(NativeMenuScriptHandlerMethods::destroy)>(&destroyHandler),
    reinterpret_cast<decltype(NativeMenuScriptHandlerMethods::tick)>(&tickHandler),
    reinterpret_cast<decltype(NativeMenuScriptHandlerMethods::unused)>(&unusedHandler),
    reinterpret_cast<decltype(NativeMenuScriptHandlerMethods::isClass)>(&isHandlerClass),
    reinterpret_cast<decltype(NativeMenuScriptHandlerMethods::classId)>(&handlerClass),
    reinterpret_cast<decltype(NativeMenuScriptHandlerMethods::className)>(&handlerClassName),
    reinterpret_cast<decltype(NativeMenuScriptHandlerMethods::pushLua)>(&pushHandler)};
const NativeMenuScriptHandlerMethods baseHandlerMethods{
    reinterpret_cast<decltype(NativeMenuScriptHandlerMethods::destroy)>(&destroyBaseHandler),
    handlerMethods.tick, handlerMethods.unused, handlerMethods.isClass,
    handlerMethods.classId, handlerMethods.className, handlerMethods.pushLua};
// MSVC _stat32 keeps the original signed32 time domain. Native007bf0c5
// reads st_mtime at+1c and returns zero on a failed OS stat.
std::int32_t modifiedTime(const char* filename) {
    struct _stat32 info;
    return _stat32(filename, &info) == 0 ? static_cast<std::int32_t>(info.st_mtime) : 0;
}
void __fastcall loaded(NativeMenuController* owner, void*, lua_State* state, const char* file) {
    GameMenuServices::Required().RecordFile(*owner, state, file);
}
void __fastcall failed(NativeMenuController* owner, void*, lua_State* state, const char* file) {
    GameMenuServices::Required().RecordFile(*owner, state, file);
}
void __fastcall registerGame(NativeMenuController* owner, void*) { RegisterMenu(*owner); }
void __fastcall clear(NativeMenuController* owner, void*) { GameMenuServices::Required().ClearController(*owner); }
void __fastcall reload(NativeMenuController* owner, void*) { GameMenuServices::Required().Reload(*owner); }
void __fastcall load(NativeMenuController* owner, void*, const char* file) { GameMenuServices::Required().LoadScript(*owner, file); }
void __fastcall reportError(NativeMenuController*, void*, const LuaException* exception) { ReportGameMenuScriptError(exception); }
void __fastcall watch(NativeMenuController* owner, void*) { GameMenuServices::Required().Watch(*owner); }
void __fastcall unwatch(NativeMenuController* owner, void*) { GameMenuServices::Required().Unwatch(*owner); }
gui::GuiWindowContainerRecord* __fastcall container(NativeMenuController*, void*) {
    auto* value = GameMenuServices::Required().state.container;
    return value ? &value->record() : nullptr;
}
const NativeMenuControllerMethods methods{
    reinterpret_cast<decltype(NativeMenuControllerMethods::loaded)>(&loaded),
    reinterpret_cast<decltype(NativeMenuControllerMethods::failed)>(&failed),
    reinterpret_cast<decltype(NativeMenuControllerMethods::registerGame)>(&registerGame),
    reinterpret_cast<decltype(NativeMenuControllerMethods::clear)>(&clear),
    reinterpret_cast<decltype(NativeMenuControllerMethods::reload)>(&reload),
    reinterpret_cast<decltype(NativeMenuControllerMethods::load)>(&load),
    reinterpret_cast<decltype(NativeMenuControllerMethods::reportError)>(&reportError),
    reinterpret_cast<decltype(NativeMenuControllerMethods::watch)>(&watch),
    reinterpret_cast<decltype(NativeMenuControllerMethods::unwatch)>(&unwatch),
    reinterpret_cast<decltype(NativeMenuControllerMethods::container)>(&container)};
void __fastcall baseUnused(NativeMenuController*, void*) { _purecall(); } //007be2be, CRT purecall
// The original purecall body has no callee cleanup if its fatal CRT path returns.
__declspec(naked) void __fastcall baseReportUnused(NativeMenuController*, void*, const LuaException*) {
    __asm jmp _purecall
}
void __fastcall baseClear(NativeMenuController* controller, void*) {
    if (controller->lua) {
        dagor::script::closeGameLuaState(controller->lua);
        controller->lua = nullptr;
    }
}
const NativeMenuControllerMethods baseMethods{methods.loaded, methods.failed,
    reinterpret_cast<decltype(NativeMenuControllerMethods::registerGame)>(&baseUnused),
    reinterpret_cast<decltype(NativeMenuControllerMethods::clear)>(&baseClear),
    methods.reload, methods.load,
    reinterpret_cast<decltype(NativeMenuControllerMethods::reportError)>(&baseReportUnused),
    methods.watch, methods.unwatch, methods.container};
std::int32_t tickCallback(void* handler, events::EventRecord& event, events::EventHubStorage& sender) {
    auto* node = static_cast<NativeMenuScriptHandler*>(handler);
    return node->methods->tick(node, &event, &sender);
}
std::int32_t appendFile(ScoreNativeTable<NativeMenuFile>& table) {
    auto at = table.count;
    const auto required = at + 1;
    if (table.capacity >= required) table.count = required;
    else {
        const auto requested = required > table.capacity + 8 ? required : table.capacity + 8;
        auto* previous = table.entries;
        const auto fits = table.allocator->methods->hasCapacity(table.allocator, previous, requested * 0x14);
        const auto bytes = table.allocator->methods->blockSize(table.allocator, previous);
        if (fits) {
            at = table.count;
            table.capacity = bytes / 0x14;
            // hasCapacity is a bool. The allocation remains at its original
            // address when the existing block has room for the next group.
            table.entries = previous;
            ++table.count;
        } else at = lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
            &table.capacity, &table.count, table.allocator, table.count, 1, 0x14, nullptr, 8);
    }
    if (at >= 0) {
        auto* file = table.entries + at;
        if (file) {
            track_storage::Initialize(file->filename, true);
            try {
                lrc_score_host::assignString(&file->filename, nullptr);
                file->modified = modifiedTime(track_storage::Text(file->filename));
            } catch (...) { track_storage::Release(file->filename); throw; }
        }
    }
    return at;
}
}

GameMenuServices::GameMenuServices(NativeMenuState state, GameFoundationBridge& foundation,
    dagor::script::GameLuaRuntime& lua, const dagor::script::GameLuaRegistrars& registrars,
    events::EventHubRuntime& events, events::HandlerClassState& handlerClasses) noexcept
    : state(state), foundation(foundation), lua(lua), registrars(registrars), events(events),
      handlerClasses(handlerClasses), observer_(*this) {}
GameMenuServices::GameMenuServices(NativeMenuState state, GameFoundationBridge& foundation,
    dagor::script::GameLuaRuntime& lua, const dagor::script::GameLuaRegistrars& registrars,
    events::EventHubRuntime& events, events::HandlerClassState& handlerClasses,
    GameGuiStartupServices& startup) noexcept
    : GameMenuServices(state, foundation, lua, registrars, events, handlerClasses) {
    BindGuiStartup(startup);
}
void GameMenuServices::BindGuiStartup(GameGuiStartupServices& startup) noexcept {
    guiStartup_ = &startup;
}
void GameMenuServices::BindLuaAttachment(void (*attach)(lua_State*,void*),
    void (*detach)(lua_State*,void*),void* context) noexcept {
    luaAttachment_=attach;luaDetachment_=detach;luaAttachmentContext_=context;
}
GameMenuServices::~GameMenuServices() { Deactivate(); }
void GameMenuServices::Activate() {
    if (activeMenu && activeMenu != this) throw std::logic_error("Menu services already composed");
    activeMenu = this;
}
void GameMenuServices::Deactivate() noexcept { if (activeMenu == this) activeMenu = nullptr; }
GameMenuServices& GameMenuServices::Required() {
    if (!activeMenu) throw std::logic_error("Menu services are not composed");
    return *activeMenu;
}
void GameMenuServices::Observer::loaded(lua_State* state, const char* file) {
    controller->methods->loaded(controller, state, file);
}
void GameMenuServices::Observer::failed(lua_State* state, const char* file) {
    controller->methods->failed(controller, state, file);
}
void GameMenuServices::InitializeController() {
    auto& controller = state.controller;
    controller.methods = &methods;
    controller.handler.methods = &handlerMethods;
    controller.files.initialize(foundation.RequiredDefaultAllocator());
    controller.lua = nullptr;
    controller.pollInterval = 0.5f;
    controller.pollEnabled = 1;
    controller.elapsed = 0.0f;
    controller.watching = 0;
    controller.root = nullptr;
    track_storage::Initialize(controller.filename, true);
}
void GameMenuServices::InitializeRequests() {
    state.requests.initialize(foundation.RequiredScoreAllocator());
}
void GameMenuServices::ClearRequests() {
    for (std::int32_t i = 0; i < state.requests.count; ++i) {
        auto& entry = state.requests.entries[i];
        entry.enabled = 0;
        track_storage::Release(entry.script);
    }
    state.requests.count = 0;
}
void GameMenuServices::ClearController(NativeMenuController& controller) {
    ClearRequests();
    if (controller.lua) {
        auto* closing = controller.lua;
        dagor::script::closeGameLuaState(closing);
        // The VM has released its Lua wrappers. Detach only host endpoints;
        // no Lua API is called on the already closed state.
        if (guiStartup_) guiStartup_->DetachLuaState(closing);
        else if(luaDetachment_)luaDetachment_(closing,luaAttachmentContext_);
        controller.lua = nullptr;
    }
    if (controller.root) {
        GameMenuGuiServices::Required().DeleteRoot(*controller.root);
        controller.root = nullptr;
    }
}
void GameMenuServices::DestroyControllerBase(NativeMenuController& controller) {
    controller.methods = &baseMethods;
    controller.handler.methods = &baseHandlerMethods;
    baseClear(&controller, nullptr);
    Unwatch(controller);
    for (std::int32_t i = 0; i < controller.files.count; ++i)
        track_storage::Release(controller.files.entries[i].filename);
    if (controller.files.entries)
        controller.files.allocator->methods->release(controller.files.allocator, controller.files.entries);
    // Native destruction retains all four Tab words and changes only the
    // secondary interface's first word to the destroyed node identity.
    events::ResetHandlerNodeVtable(reinterpret_cast<events::EventHandlerNodeRecord&>(controller.handler));
}
void GameMenuServices::Reload(NativeMenuController& controller) {
    controller.methods->clear(&controller);
    for (std::int32_t i = 0; i < controller.files.count; ++i)
        track_storage::Release(controller.files.entries[i].filename);
    controller.files.count = 0;
    auto* previousObserver = lua.observer();
    observer_.controller = &controller;
    lua.setObserver(&observer_);
    if (guiStartup_) {
        const auto guiRegistrars = guiStartup_->WithGuiRegistrar(registrars);
        MenuGuiAttachment attachment{*guiStartup_};
        try {
            controller.lua = dagor::script::createGameLuaState(lua, guiRegistrars,
                &attachMenuGui, &attachment);
        } catch (...) {
            // Engine closes a VM when its attachment throws. A later script
            // exception has its own transport/lifetime boundary; do not assume
            // that its VM has also been closed or detach its live providers.
            if (!attachment.completed)
                guiStartup_->DetachLuaState(guiStartup_->AttachedLuaState());
            throw;
        }
        if (!controller.lua)
            guiStartup_->DetachLuaState(guiStartup_->AttachedLuaState());
    } else {
        // A containing application can still supply the complete registrar
        // and attachment by its existing explicit composition boundary.
        controller.lua = dagor::script::createGameLuaState(lua, registrars,
            luaAttachment_,luaAttachmentContext_);
    }
    lua.setObserver(previousObserver);
    controller.methods->registerGame(&controller);
    controller.elapsed = 0.0f;
}
void GameMenuServices::LoadScript(NativeMenuController& controller, const char* file) {
    auto* previousObserver = lua.observer();
    observer_.controller = &controller;
    lua.setObserver(&observer_);
    if (!dagor::script::loadGameLuaFile(lua, controller.lua, file))
        dagor::script::raiseGameLuaError(lua, controller.lua, "can't load %s", file);
    // Native restores the observer only on the normal return path.
    lua.setObserver(previousObserver);
}
void GameMenuServices::RecordFile(NativeMenuController& controller, lua_State* vm, const char* file) {
    if (vm != controller.lua) return;
    const auto at = appendFile(controller.files);
    auto& entry = controller.files.entries[at];
    lrc_score_host::assignString(&entry.filename, file);
    entry.modified = modifiedTime(track_storage::Text(entry.filename));
}
void GameMenuServices::Watch(NativeMenuController& controller) {
    if (controller.watching) return;
    auto* value = controller.methods->container(&controller);
    if (!value) return;
    events.names.AddRef(state.tickClass);
    auto& list = events::EnsureEventHandlers(value->hub, state.tickClass, events);
    events::AppendEventHandler(list, &controller.handler, &tickCallback, 8, events.bindings);
    controller.watching = 1;
}
void GameMenuServices::Unwatch(NativeMenuController& controller) {
    if (!controller.watching) return;
    controller.watching = 0;
    auto* value = controller.methods->container(&controller);
    if (!value) return;
    events.names.AddRef(state.tickClass);
    if (auto* list = events::FindEventHandlers(value->hub, state.tickClass, events))
        events::RemoveEventHandler(*list, &controller.handler, &tickCallback);
}
std::int32_t GameMenuServices::Tick(NativeMenuController& controller, const events::EventRecord& event) {
    const auto delta = *reinterpret_cast<const float*>(reinterpret_cast<const std::uint8_t*>(&event) + 0x14);
    float stored;
    std::uint32_t thresholdReached = 0;
    const auto elapsed = controller.elapsed, interval = controller.pollInterval;
    const auto enabled = controller.pollEnabled;
    __asm {
        fld delta
        fadd elapsed
        cmp enabled, 0
        je storeElapsed
        fcom interval
        fnstsw ax
        sahf
        jc storeElapsed
        fstp st(0)
        mov thresholdReached, 1
        jmp tickArithmeticDone
    storeElapsed:
        fstp stored
    tickArithmeticDone:
    }
    if (!thresholdReached) { controller.elapsed = stored; return 0; }
    controller.elapsed = 0.0f;
    for (std::int32_t i = 0; i < controller.files.count; ++i) {
        auto& file = controller.files.entries[i];
        if (modifiedTime(track_storage::Text(file.filename)) != file.modified) {
            controller.methods->reload(&controller);
            break;
        }
    }
    return 0;
}

void OpenGameMenu() { SetGameSceneActivation(&GameMenuServices::Required().state.scene.activation); }
lua_State* GameMenuScript() { return GameMenuServices::Required().state.controller.lua; }
void LoadGameMenu(const char* file) {
    auto& state = GameMenuServices::Required().state;
    if (state.dialog) state.dialog->methods->setValue(state.dialog, &state.dialogValue);
    lrc_score_host::assignString(&state.controller.filename, file);
    state.controller.methods->reload(&state.controller);
}
void ClearGameMenu() {
    auto& service = GameMenuServices::Required();
    if (service.state.previewColorsChanged) {
        auto* car = lrc_score_players::getLocalPlayer()->getSelectedCar();
        for (std::int32_t i = 0; i < 5; ++i)
            SetGarageCarColor(car, i, service.state.previewGroups[i], service.state.previewColors[i], true);
        service.state.previewColorsChanged = 0;
    }
    service.ClearController(service.state.controller);
}
void DestroyGameMenuController(NativeMenuController& controller) {
    auto& service = GameMenuServices::Required();
    try { track_storage::Release(controller.filename); }
    catch (...) { service.DestroyControllerBase(controller); throw; }
    service.DestroyControllerBase(controller);
}
}
