#include "GameMenuScene.h"
#include "GameMenuController.h"
#include "GameNewGamePreview.h"
#include "game/GamePlayerActors.h"
#include "game/GamePlayerCar.h"
#include "game/GameTrackStorage.h"
#include "game/LadaGameMode.h"
#include "game/PlayerTab.h"
#include "integration/GameGuiDrawPrimitives.h"
#include <stdexcept>

extern "C" int __cdecl _purecall();

namespace lrc::game {
namespace {
GameMenuSceneServices* activeScene = nullptr;
void fillMenuSceneQuad(void*, const gui::GuiTextPoint& first,
    const gui::GuiTextPoint& last, float left, float top, float right, float bottom) {
    DrawGameGuiTexturedRectangle(&first, &last, left, top, right, bottom);
}
NativeMenuScene& fullScene(NativeReplaySceneActivation* scene) {
    return *reinterpret_cast<NativeMenuScene*>(scene);
}
void __fastcall destroy(NativeMenuScene* scene, void*, std::uint32_t flags) {
    DestroyGameMenuScene(*scene, flags);
}
void __fastcall destroyBase(NativeMenuScene* scene, void*, std::uint32_t flags);
const char* __fastcall className(NativeMenuScene*, void*) { return "adrenalin2_shop_mode"; }
void __fastcall activate(NativeReplaySceneActivation* scene, void*) {
    GameMenuSceneServices::Required().ActivateScene(fullScene(scene));
}
void __fastcall deactivate(NativeReplaySceneActivation* scene, void*) {
    GameMenuSceneServices::Required().DeactivateScene(fullScene(scene));
}
std::int32_t __fastcall input5(NativeMenuScene*, void*, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    SetGamePlayerInputSuspended(0);
    return 0;
}
std::int32_t __fastcall input3(NativeMenuScene*, void*, std::uint32_t,
    std::uint32_t, std::uint32_t) {
    SetGamePlayerInputSuspended(0);
    return 0;
}
std::int32_t __fastcall unused(NativeMenuScene*, void*, std::uint32_t) { return 0; }
void __fastcall tick(NativeMenuScene* scene, void*, std::uint32_t, std::uint32_t) {
    GameMenuSceneServices::Required().Tick(*scene);
}
void __fastcall update(NativeMenuScene*,void*) {} //00453994,actual RET body
void __fastcall render(NativeMenuScene* scene,void*) {
    GameMenuSceneServices::Required().DrawOverlay(*scene); //00524c80,full existing body
}
std::uint32_t __fastcall getCamera(NativeMenuScene*,void*,NativeScoreTransform* output) { //0052487c
    //The original consumes AL, then returns a normalized DWORD. The helper
    //borrows the sole preview/viewer camera; it must not create another one.
    return (GetNewGamePreviewTransform(output)&0xffu)?1u:0u;
}
void __fastcall setCamera(NativeMenuScene*,void*,const NativeScoreTransform*) {} //004010c4,actual RET4 body
std::uint32_t __fastcall showCursor(NativeMenuScene*,void*) {return 1;} //00525288
std::uint32_t __fastcall reserved34(NativeMenuScene*,void*) {return 0;} //007ef7e8
__declspec(naked) void __fastcall purecall(NativeMenuScene*, void*) { __asm jmp _purecall }
const NativeMenuSceneMethods sceneMethods{
    reinterpret_cast<decltype(NativeMenuSceneMethods::destroy)>(&destroy),
    reinterpret_cast<decltype(NativeMenuSceneMethods::className)>(&className),
    reinterpret_cast<decltype(NativeMenuSceneMethods::activate)>(&activate),
    reinterpret_cast<decltype(NativeMenuSceneMethods::deactivate)>(&deactivate),
    reinterpret_cast<decltype(NativeMenuSceneMethods::input5)>(&input5),
    reinterpret_cast<decltype(NativeMenuSceneMethods::input3)>(&input3),
    reinterpret_cast<decltype(NativeMenuSceneMethods::unused)>(&unused),
    reinterpret_cast<decltype(NativeMenuSceneMethods::tick)>(&tick),
    reinterpret_cast<decltype(NativeMenuSceneMethods::update)>(&update),
    reinterpret_cast<decltype(NativeMenuSceneMethods::render)>(&render),
    reinterpret_cast<decltype(NativeMenuSceneMethods::getCamera)>(&getCamera),
    reinterpret_cast<decltype(NativeMenuSceneMethods::setCamera)>(&setCamera),
    reinterpret_cast<decltype(NativeMenuSceneMethods::showCursor)>(&showCursor),
    reinterpret_cast<decltype(NativeMenuSceneMethods::reserved34)>(&reserved34)}; //009d6314,all14 native slots
const NativeMenuSceneMethods baseMethods{
    reinterpret_cast<decltype(NativeMenuSceneMethods::destroy)>(&destroyBase),
    reinterpret_cast<decltype(NativeMenuSceneMethods::className)>(&purecall),
    reinterpret_cast<decltype(NativeMenuSceneMethods::activate)>(&purecall),
    reinterpret_cast<decltype(NativeMenuSceneMethods::deactivate)>(&purecall),
    reinterpret_cast<decltype(NativeMenuSceneMethods::input5)>(&purecall),
    reinterpret_cast<decltype(NativeMenuSceneMethods::input3)>(&purecall),
    reinterpret_cast<decltype(NativeMenuSceneMethods::unused)>(&purecall),
    reinterpret_cast<decltype(NativeMenuSceneMethods::tick)>(&purecall),
    reinterpret_cast<decltype(NativeMenuSceneMethods::update)>(&purecall),
    reinterpret_cast<decltype(NativeMenuSceneMethods::render)>(&purecall),
    reinterpret_cast<decltype(NativeMenuSceneMethods::getCamera)>(&purecall),
    reinterpret_cast<decltype(NativeMenuSceneMethods::setCamera)>(&purecall),
    reinterpret_cast<decltype(NativeMenuSceneMethods::showCursor)>(&purecall),
    reinterpret_cast<decltype(NativeMenuSceneMethods::reserved34)>(&purecall)}; //009c93d8,all13 non-destroy slots are original purecall
void setMethods(NativeMenuScene& scene, const NativeMenuSceneMethods& methods) {
    scene.activation.methods = reinterpret_cast<const NativeReplaySceneActivationMethods*>(&methods);
}
void __fastcall destroyBase(NativeMenuScene* scene, void*, std::uint32_t flags) {
    setMethods(*scene, baseMethods); //0048e0ac
    if (flags & 1) GameMenuSceneServices::Required().menu.foundation.ReleaseAnyMemory(scene);
}
std::int32_t inputCallback(void*, events::EventRecord&, events::EventHubStorage&) { //00524868
    SetGamePlayerInputSuspended(0);
    return 0;
}
// Preserve the x87 comparison direction, unordered branches and store before
// deciding to switch menus. The scene consumes no supplied delta-time word.
std::uint32_t advanceFade(NativeMenuScene& scene) {
    auto* storage = &scene;
    const float zero = 0.0f, decrement = -0.00999999977648258209228515625f;
    std::uint32_t transition = 0;
    __asm {
        mov ecx, storage
        fld dword ptr [ecx+24h]
        fld zero
        fcom st(1)
        fnstsw ax
        sahf
        jnc checkFadeIn
        fld decrement
        faddp st(2), st(0)
        fcomp st(1)
        fnstsw ax
        fstp dword ptr [ecx+24h]
        sahf
        jc finishedFade
        mov transition, 1
        jmp finishedFade
    checkFadeIn:
        fstp st(1)
        fld dword ptr [ecx+28h]
        fcom st(1)
        fxch st(1)
        fstp st(0)
        fnstsw ax
        sahf
        jbe discardFadeIn
        fld decrement
        faddp st(1), st(0)
        fstp dword ptr [ecx+28h]
        jmp finishedFade
    discardFadeIn:
        fstp st(0)
    finishedFade:
    }
    return transition;
}
std::uint32_t overlayFlags(NativeMenuScene& scene, const float& duration) {
    auto* storage = &scene;
    const auto* durationWord = &duration;
    const float zero = 0.0f;
    std::uint32_t flags = 0;
    __asm {
        mov ecx, storage
        fld zero
        fcom dword ptr [ecx+24h]
        fnstsw ax
        sahf
        jc hasFade
        fcom dword ptr [ecx+28h]
        fnstsw ax
        sahf
        jnc checkFlash
    hasFade:
        mov flags, 1
    checkFlash:
        cmp byte ptr [ecx+30h], 0
        je discardZero
        fld dword ptr [ecx+2ch]
        fcom st(1)
        fnstsw ax
        sahf
        ja discardFlashAndZero
        fstp st(1)
        mov edx, durationWord
        fld dword ptr [edx]
        fchs
        fxch st(1)
        fcomp st(1)
        fnstsw ax
        sahf
        jbe discardZero
        or flags, 2
    discardZero:
        fstp st(0)
        jmp flagsDone
    discardFlashAndZero:
        fstp st(0)
        jmp discardZero
    flagsDone:
    }
    return flags;
}
std::uint32_t fadeColor(NativeMenuScene& scene, const float& duration) {
    auto* storage = &scene;
    const auto* durationWord = &duration;
    const float zero = 0.0f, one = 1.0f, scale = 255.0f;
    std::uint16_t oldControl, truncateControl;
    std::int64_t alpha;
    __asm {
        mov ecx, storage
        mov edx, durationWord
        fld dword ptr [ecx+24h]
        fld dword ptr [edx]
        fxch st(1)
        fcom zero
        fnstsw ax
        sahf
        jbe useFadeIn
        fxch st(1)
        fchs
        fdivp st(1), st(0)
        fadd one
        jmp scaleFade
    useFadeIn:
        fstp st(0)
        fld dword ptr [ecx+28h]
        fdivrp st(1), st(0)
    scaleFade:
        fmul scale
        fnstcw oldControl
        mov ax, oldControl
        or ax, 0c00h
        mov truncateControl, ax
        fldcw truncateControl
        fistp alpha
        fldcw oldControl
    }
    return static_cast<std::uint32_t>(static_cast<std::uint8_t>(alpha)) << 24;
}
std::uint32_t flashColor(NativeMenuScene& scene, const float& duration) {
    auto* storage = &scene;
    const auto* durationWord = &duration;
    const float one = 1.0f, colorScale = 255.0f, alphaScale = 100.0f;
    std::uint16_t oldControl, truncateControl;
    std::int64_t rgb, alpha;
    __asm {
        mov ecx, storage
        mov edx, durationWord
        fld dword ptr [ecx+2ch]
        fdiv dword ptr [edx]
        fadd one
        fld colorScale
        fmul st(0), st(1)
        fnstcw oldControl
        mov ax, oldControl
        or ax, 0c00h
        mov truncateControl, ax
        fldcw truncateControl
        fistp rgb
        fldcw oldControl
        fld alphaScale
        fmulp st(1), st(0)
        fnstcw oldControl
        mov ax, oldControl
        or ax, 0c00h
        mov truncateControl, ax
        fldcw truncateControl
        fistp alpha
        fldcw oldControl
    }
    const auto byte = static_cast<std::uint32_t>(static_cast<std::uint8_t>(rgb));
    return byte | (byte << 8) | (byte << 16)
        | (static_cast<std::uint32_t>(static_cast<std::uint8_t>(alpha)) << 24);
}
const foundation::DataBlock& childOrEmpty(const foundation::DataBlock& block,
    const char* name, const foundation::DataBlock& empty) {
    auto* child = block.FindNextBlock(block.FindName(name));
    return child ? *child : empty;
}
}
const MenuSceneQuadBindings& GameMenuSceneQuadBindings() noexcept {
    static const MenuSceneQuadBindings bindings{nullptr, fillMenuSceneQuad};
    return bindings;
}
GameMenuSceneServices::GameMenuSceneServices(NativeMenuSceneState state,
    GameMenuServices& menu, const gui::ScreenLogDrawBindings& renderer,
    gui::GuiRendererParameters rendererParameters, gui::GuiDrawState draw,
    const gui::GuiTextureSelectionBindings& textures, const MenuSceneQuadBindings& quads,
    gui::GuiTextPoint& first, gui::GuiTextPoint& last)
    : state(state), menu(menu), renderer(renderer), rendererParameters(rendererParameters),
      draw(draw), textures(textures), quads(quads), firstTextureCoordinate(first),
      lastTextureCoordinate(last) {
    if (!renderer.isDrawing || !renderer.beginDrawing || !renderer.endDrawing || !quads.fillQuad)
        throw std::invalid_argument("Game menu scene requires the actual GUI renderer");
}
GameMenuSceneServices::~GameMenuSceneServices() { Deactivate(); }
void GameMenuSceneServices::Activate() { activeScene = this; }
void GameMenuSceneServices::Deactivate() noexcept { if (activeScene == this) activeScene = nullptr; }
GameMenuSceneServices& GameMenuSceneServices::Required() {
    if (!activeScene) throw std::logic_error("Game menu scene services are not active");
    return *activeScene;
}
void GameMenuSceneServices::InitializeScene() {
    auto& scene = state.scene;
    setMethods(scene, sceneMethods);
    track_storage::Initialize(scene.requestedMenu, true);
    try { track_storage::Initialize(scene.displayedMenu, true); }
    catch (...) { track_storage::Release(scene.requestedMenu); throw; }
}
void DestroyGameMenuScene(NativeMenuScene& scene, std::uint32_t flags) {
    try { track_storage::Release(scene.displayedMenu); }
    catch (...) { track_storage::Release(scene.requestedMenu); throw; }
    track_storage::Release(scene.requestedMenu);
    setMethods(scene, baseMethods);
    if (flags & 1) GameMenuSceneServices::Required().menu.foundation.ReleaseAnyMemory(&scene);
}
void GameMenuSceneServices::ActivateScene(NativeMenuScene& scene) {
    scene.fadeOut = scene.fadeIn = 0.0f;
    lrc_score_host::assignString(&scene.displayedMenu, nullptr);
    lrc_score_host::assignString(&scene.requestedMenu, nullptr);
    scene.flashEnabled = 0;
    auto& garage = GamePlayerCarServices::Required();
    foundation::DataBlock config;
    garage.LoadBlock(config, "resources/game/shop.blk");
    const auto& effects = childOrEmpty(config, "fx", garage.EmptyBlock());
    state.fadeTime = effects.GetReal("fadeTime", state.fadeTime);
    const auto& cameras = childOrEmpty(config, "cameras", garage.EmptyBlock());
    const auto offset = cameras.GetPoint3("offs_statistics", {});
    scene.statisticsOffset = {offset.x, offset.y, offset.z};
    if (!state.inputEnabled) return;
    auto* container = menu.state.controller.methods->container(&menu.state.controller);
    if (!container) return;
    const auto first = state.firstInputClass;
    menu.events.names.AddRef(first);
    if (auto* list = events::FindEventHandlers(container->hub, first, menu.events))
        events::AppendEventHandler(*list, container, &inputCallback, 8, menu.events.bindings);
    const auto second = state.secondInputClass;
    menu.events.names.AddRef(second);
    if (auto* list = events::FindEventHandlers(container->hub, second, menu.events))
        events::AppendEventHandler(*list, container, &inputCallback, 8, menu.events.bindings);
}
void GameMenuSceneServices::DeactivateScene(NativeMenuScene&) {
    if (!state.inputEnabled) return;
    auto* container = menu.state.controller.methods->container(&menu.state.controller);
    if (!container) return;
    const auto first = state.firstInputClass;
    menu.events.names.AddRef(first);
    if (auto* list = events::FindEventHandlers(container->hub, first, menu.events))
        events::RemoveEventHandler(*list, container, &inputCallback);
    const auto second = state.secondInputClass;
    menu.events.names.AddRef(second);
    if (auto* list = events::FindEventHandlers(container->hub, second, menu.events))
        events::RemoveEventHandler(*list, container, &inputCallback);
}
void GameMenuSceneServices::Tick(NativeMenuScene& scene) {
    if (advanceFade(scene)) {
        scene.fadeIn = state.fadeTime;
        LoadGameMenuAction(track_storage::Text(scene.requestedMenu));
        lrc_score_host::assignString(&scene.displayedMenu, track_storage::Text(scene.requestedMenu));
    }
    CheckMenuScenePending();
}
void GameMenuSceneServices::DrawOverlay(NativeMenuScene& scene) {
    const auto flags = overlayFlags(scene, state.flashDuration);
    if (!flags) return;
    const auto wasDrawing = static_cast<std::uint8_t>(renderer.isDrawing(renderer.context));
    auto* clip = &gui::GetGuiClipRectangle(rendererParameters);
    if (!wasDrawing) renderer.beginDrawing(renderer.context, 0, 0);
    gui::SelectGuiRendererTexture(draw, textures, -1);
    const auto color = (flags & 1) ? fadeColor(scene, state.fadeTime)
                                 : flashColor(scene, state.flashDuration);
    gui::SetGuiDrawColor(draw, color);
    quads.fillQuad(quads.context, firstTextureCoordinate, lastTextureCoordinate,
        clip->left, clip->top, clip->right, clip->bottom);
    if (!wasDrawing) renderer.endDrawing(renderer.context);
}
void CheckMenuScenePending() {
    auto& services = GameMenuSceneServices::Required();
    if (!services.state.pending) return;
    auto& diagnostics = services.menu.foundation.Diagnostics();
    diagnostics.SetContext("../..\\LRC/prog/gui\\shop.cpp", 0xd9b);
    diagnostics.FatalWithShutdown("to do"); //native fatal, may return through the engine decision callback
}
void SelectPilotMenuPlacement(const char* name) {
    auto& state = GameMenuSceneServices::Required().state;
    if (_stricmp(name, "TrackSelect") == 0) {
        if (auto* player = lrc_score_players::getLocalPlayer()) {
            player->setShopActorPlacement(&state.trackPlacement, &state.trackAngles);
            player->setActorAnimation(0);
        }
    } else if (_stricmp(name, "Advertisment") == 0) {
        if (auto* player = lrc_score_players::getLocalPlayer()) {
            player->setShopActorPlacement(&state.advertisementPlacement, &state.advertisementAngles);
            player->setActorAnimation(1);
        }
    } else if (_stricmp(name, "CarSelect") == 0) {
        if (auto* player = lrc_score_players::getLocalPlayer()) {
            player->setShopActorPlacement(&playerPlacement, &playerPlacementAngles);
            player->setActorAnimation(0);
        }
    } else { (void)_stricmp(name, "Statistics"); }
}
void LoadGameMenuAction(const char* name) {
    SetNewGamePreviewMenu(name);
    SelectPilotMenuPlacement(name);
    if (_stricmp(name, "Statistics") == 0) {
        auto* player = lrc_score_players::getLocalPlayer();
        SetSpectatorMovementFilter(track_storage::Text(pilotDefinitions.entries[player->characterIndex].suffix));
    } else { SetSpectatorMovementFilter(nullptr); }
    auto& garage = GamePlayerCarServices::Required();
    foundation::DataBlock config;
    garage.LoadBlock(config, "resources/game/shop.blk");
    const auto& groups = childOrEmpty(config, "groupVis", garage.EmptyBlock());
    if (const auto* selected = groups.FindNextBlock(groups.FindName(name))) {
        for (std::int32_t i = 0; i < selected->ParamCount(); ++i) {
            const auto* group = selected->ParamName(i);
            const auto visible = selected->GetBool(i);
            SetSpectatorGroupVisibility(group, visible);
        }
    }
    auto* mode = GameModeServices::Required().state.mode;
    if (mode->methods->current(mode) != 2) return;
    const auto& cars = childOrEmpty(config, "carVis", garage.EmptyBlock());
    if (const auto* selected = cars.FindNextBlock(cars.FindName(name))) {
        const auto visible = selected->GetBool("new_game_car", 0);
        auto* registry = garage.ModelRegistry();
        for (std::int32_t i = 0; i < registry->newGameOrder.count; ++i) {
            const auto index = registry->newGameOrder.entries[i];
            auto* currentRegistry = garage.ModelRegistry(); //004f7e54 rereads the singleton
            auto* model = index >= 0 && index < currentRegistry->modelOrder.count
                ? currentRegistry->modelOrder.entries[index] : nullptr;
            SetGarageModelEnabled(model, visible, 0);
        }
    }
}
}
