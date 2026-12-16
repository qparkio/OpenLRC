#include "GameCubemap.h"
#include "GameCarPlayer.h"
#include "GameCarPlayerPaths.h"
#include "GamePlayerActors.h"
#include "LadaGameMode.h"
#include "GameRendererRoutines.h"
#include "ScoreReplayServices.h"
#include "integration/GameLuaStrings.h"
#include "include/native_dx9_texture_dispatch.h"
#include "Shaders/MaterialElement.h"
#include "UserPrefs.h"
#include <cstring>
#include <stdexcept>

namespace lrc::game {
using lrc_score_players::getLocalPlayer;
namespace {
namespace dx9 = dagor_native::dx9;
namespace shaders = dagor_native::shaders;
GameCubemapServices* active;
constexpr const char* cubeSource = "../..\\LRC/prog/car\\CubTex.cpp";
const float cubeZero = 0.0f;
const float cubeOne = 1.0f;

// RET08: keep the original live x87 subtraction until its comparison/store.
__declspec(naked) std::uint32_t __fastcall deferCubeUpdate(float*, void*, float, std::uint8_t) {
    __asm {
        fld dword ptr [ecx]
        fsub dword ptr [esp + 4]
        fcom dword ptr [cubeZero]
        fnstsw ax
        sahf
        jbe cube_timer_elapsed
        cmp byte ptr [esp + 8], 0
        jne cube_timer_elapsed
        fstp dword ptr [ecx]
        mov eax, 1
        ret 8
    cube_timer_elapsed:
        fstp st(0)
        xor eax, eax
        ret 8
    }
}
double __fastcall cubeIniReal(const foundation::IniReader* reader, const char* key, float fallback) {
    return ScoreIniReal(*reader, key, fallback);
}
__declspec(naked) std::int32_t __fastcall cubeIniInteger(const foundation::IniReader*, const char*, float) {
    __asm {
        push dword ptr [esp + 4]
        call cubeIniReal
        sub esp, 8
        fnstcw word ptr [esp]
        movzx eax, word ptr [esp]
        or eax, 0c00h
        mov word ptr [esp + 2], ax
        fldcw word ptr [esp + 2]
        fistp dword ptr [esp + 4]
        fldcw word ptr [esp]
        mov eax, dword ptr [esp + 4]
        add esp, 8
        ret 4
    }
}
__declspec(naked) float __fastcall cubeIniEnvironment(const foundation::IniReader*, const char*, float) {
    __asm {
        push dword ptr [esp + 4]
        call cubeIniReal
        fcom dword ptr [cubeZero]
        fnstsw ax
        sahf
        jz cube_environment_done
        fld dword ptr [cubeOne]
        fdivrp st(1), st(0)
    cube_environment_done:
        ret 4
    }
}
#include "GameCubemapMath.inc"

void initializeString(NativeScoreString& value, bool requireAllocator) {
    value = {0, 0, nullptr, lrc_score_host::stringAllocator};
    if (requireAllocator && !value.allocator) value.allocator = lrc_score_host::requiredStringAllocator();
}
void releaseString(NativeScoreString& value) {
    if (value.characters) value.allocator->methods->release(value.allocator, value.characters);
}
void __fastcall destroyBaseCube(NativeGameCubemap* value, void*, std::uint32_t flags);
void __fastcall destroyCube(NativeGameCubemap* value, void*, std::uint32_t flags);
const NativeGameCubemapMethods baseMethods = {
    reinterpret_cast<void (__thiscall*)(NativeGameCubemap*, std::uint32_t)>(destroyBaseCube)};
const NativeGameCubemapMethods cubeMethods = {
    reinterpret_cast<void (__thiscall*)(NativeGameCubemap*, std::uint32_t)>(destroyCube)};
void __fastcall destroyBaseCube(NativeGameCubemap* value, void*, std::uint32_t flags) { //004c56e0
    value->methods = &baseMethods;
    auto& services = GameCubemapServices::Required();
    if (services.state.instances) --services.state.instances;
    if (flags & 1u) services.foundation.ReleaseAnyMemory(value);
}
void __fastcall destroyCube(NativeGameCubemap* value, void*, std::uint32_t flags) { //004c5518/5538
    value->methods = &cubeMethods;
    ReleaseGameCubemapTextures(value);
    releaseString(value->staticName);
    releaseString(value->staticNameDefault);
    destroyBaseCube(value, nullptr, flags);
}
void textureAddress(dx9::CubeTextureRecord* texture) {
    auto* resource = reinterpret_cast<dx9::TextureResourceRecord*>(texture);
    const auto& methods = *reinterpret_cast<const dx9::TextureCommonMethods*>(resource->methods);
    methods.SetAddress(resource, 3);
}
void driverError(GameCubemapServices& owner, std::int32_t line) {
    owner.foundation.Diagnostics().SetContext(cubeSource, line);
    owner.foundation.Diagnostics().FatalWithShutdown("Driver3d error:\n%s",
        dx9::Methods(*owner.state.driver).GetDriverDiagnostic(owner.state.driver));
}
void drawCubeBackground() { //004c6b60
    auto& camera = GameCubemapServices::Required().state.camera;
    std::uint32_t saved[3];
    std::memcpy(saved, camera.inverse.columns + 9, sizeof(saved));
    std::memset(&camera.position, 0, sizeof(camera.position));
    std::memset(camera.inverse.columns + 9, 0, sizeof(saved));
    DrawGameBackground();
    std::memcpy(&camera.position, saved, sizeof(saved));
    std::memcpy(camera.inverse.columns + 9, saved, sizeof(saved));
}
void drawCubeWorld(NativeGameCubemap* value) { //004c6b10
    auto& owner = GameCubemapServices::Required();
    dx9::Methods(*owner.state.driver).BeginScene(owner.state.driver);
    if (value->quality == 2) DrawGameWorld(1000);
    else if (value->quality > 2)
        DrawGameWorld(static_cast<std::int32_t>(static_cast<std::uint32_t>(value->triangleLimit) * 3u));
    dx9::Methods(*owner.state.driver).EndScene(owner.state.driver);
}
void drawCubeAdditional() { //004c6b54
    EngineRenderCall0069fcd0();
    DrawGameRoadGeometry();
}
}

GameCubemapServices::GameCubemapServices(NativeGameCubemapState state,
    GameFoundationBridge& foundation, GameIniFiles& files,
    resources::ManagedTextureManager& textures, shaders::ShaderGlobalRuntime& globals,
    shaders::ShaderNameRegistry& names, NativeScoreRoadRegistry& roads, gui::ScreenLog& screenLog) noexcept
    : state(state), foundation(foundation), files(files), textures(textures), shaders(globals),
      names(names), roads(roads), screenLog(screenLog) {}
GameCubemapServices::~GameCubemapServices() { Deactivate(); }
void GameCubemapServices::Activate() {
    if (active && active != this) throw std::logic_error("CubTex owner is already active");
    active = this;
}
void GameCubemapServices::Deactivate() noexcept { if (active == this) active = nullptr; }
GameCubemapServices& GameCubemapServices::Required() {
    if (!active) throw std::logic_error("Native CubTex owner is required");
    return *active;
}
NativeGameCubemap* NativeGameCubemapOwner() {
    auto& owner = GameCubemapServices::Required();
    if (!owner.state.owner) {
        auto* allocator = owner.foundation.RequiredScoreAllocator();
        auto* value = static_cast<NativeGameCubemap*>(allocator->methods->allocate(allocator, 0xb0));
        if (value) value = ConstructGameCubemap(value);
        owner.state.owner = value;
    }
    return owner.state.owner;
}
NativeGameCubemap* ConstructGameCubemap(NativeGameCubemap* value) {
    auto& owner = GameCubemapServices::Required();
    value->methods = &baseMethods;
    if (owner.state.instances) {
        owner.foundation.Diagnostics().SetContext("../../prog/engine/Singleton.h", 0x2e);
        owner.foundation.Diagnostics().FatalWithShutdown("must be only one instance of this class!");
    }
    ++owner.state.instances;
    value->methods = &cubeMethods;
    value->currentTexture = nullptr;
    value->currentId = -1;
    value->quality = 3;
    value->updatePeriod = 0.1f;
    value->timer = 0.0f;
    value->dynamicDefault = 0;
    initializeString(value->staticNameDefault, false);
    lrc_score_host::assignString(&value->staticNameDefault, "");
    value->sizeDefault = 256;
    value->qualityDefault = 3;
    value->periodDefault = 0.1f;
    value->separateDefault = 1;
    value->visibleScaleDefault = 0.01f;
    const std::uint32_t maximum = 0x7f7fffffu;
    std::memcpy(&value->visibleRangeDefault, &maximum, 4);
    value->nearDefault = 0.1f;
    value->farDefault = 200.0f;
    value->triangleLimitDefault = 3000;
    initializeString(value->staticName, true);
    value->face = 0;
    std::memset(&value->center, 0, sizeof(value->center));
    value->inverseEnvironmentSize = 0.0f;
    const auto ini = [&owner]() -> foundation::IniReader& {
        LoadGameLazyIniConfiguration(owner.state.configuration, owner.files);
        return owner.state.configuration.reader;
    };
    if (ini().SelectSection("cubic_map")) {
        value->dynamicDefault = ini().GetBool("use_dynamic", value->dynamicDefault != 0);
        lrc_score_host::assignString(&value->staticNameDefault,
            ini().GetString("static_tex_name", value->staticNameDefault.characters && value->staticNameDefault.count > 0
                ? value->staticNameDefault.characters : ""));
        value->sizeDefault = ini().GetInt("size", value->sizeDefault);
        value->qualityDefault = ini().GetInt("quality", value->qualityDefault);
        value->periodDefault = static_cast<float>(ScoreIniReal(ini(), "update_period", value->periodDefault));
        value->separateDefault = ini().GetBool("separate_update", value->separateDefault != 0);
        value->visibleScaleDefault = static_cast<float>(ScoreIniReal(ini(), "visible_scale", value->visibleScaleDefault));
        value->visibleRangeDefault = static_cast<float>(ScoreIniReal(ini(), "visible_range", value->visibleRangeDefault));
        value->nearDefault = static_cast<float>(ScoreIniReal(ini(), "z_near", value->nearDefault));
        value->farDefault = static_cast<float>(ScoreIniReal(ini(), "z_far", value->farDefault));
        value->triangleLimitDefault = ini().GetInt("max_mesh_triangles", value->triangleLimitDefault);
    }
    return value;
}
void InitializeGameCubemap(NativeGameCubemap* value, foundation::IniReader& ini) {
    auto& owner = GameCubemapServices::Required();
    const auto* defaultName = value->staticNameDefault.characters && value->staticNameDefault.count > 0
        ? value->staticNameDefault.characters : "";
    if (ini.SelectSection("cubic_map")) {
        value->enabled = ini.GetBool("use_dynamic", value->dynamicDefault != 0);
        lrc_score_host::assignString(&value->staticName, ini.GetString("static_tex_name", defaultName));
        value->size = ini.GetInt("size", value->sizeDefault);
        value->quality = ini.GetInt("quality", value->qualityDefault);
        value->updatePeriod = static_cast<float>(ScoreIniReal(ini, "update_period", value->periodDefault));
        value->separate = ini.GetBool("separate_update", value->separateDefault != 0);
        value->visibleScale = static_cast<float>(ScoreIniReal(ini, "visible_scale", value->visibleScaleDefault));
        value->visibleRange = static_cast<float>(ScoreIniReal(ini, "visible_range", value->visibleRangeDefault));
        value->nearPlane = static_cast<float>(ScoreIniReal(ini, "z_near", value->nearDefault));
        value->farPlane = static_cast<float>(ScoreIniReal(ini, "z_far", value->farDefault));
        value->triangleLimit = cubeIniInteger(&ini, "max_mesh_triangles", static_cast<float>(value->triangleLimitDefault));
        value->inverseEnvironmentSize = cubeIniEnvironment(&ini, "env_size", 0.0f);
        const auto center = ini.GetPoint3("cubic_pos", {0, 0, 0});
        std::memcpy(&value->center, &center, sizeof(value->center));
    } else {
        value->enabled = value->dynamicDefault;
        lrc_score_host::assignString(&value->staticName, defaultName);
        value->size = value->sizeDefault;
        value->quality = value->qualityDefault;
        std::memcpy(&value->updatePeriod, &value->periodDefault, 4);
        value->separate = value->separateDefault;
        std::memcpy(&value->visibleScale, &value->visibleScaleDefault, 4);
        std::memcpy(&value->visibleRange, &value->visibleRangeDefault, 4);
        std::memcpy(&value->nearPlane, &value->nearDefault, 4);
        std::memcpy(&value->farPlane, &value->farDefault, 4);
        value->triangleLimit = value->triangleLimitDefault;
        value->inverseEnvironmentSize = 0.0f;
    }
    value->textureShaderName = shaders::FindMaterialShaderName(owner.names, "cubic_tex");
    value->positionShaderName = shaders::FindMaterialShaderName(owner.names, "cubic_center");
    if (value->staticName.count <= 1) {
        value->staticId = -1;
        value->staticTexture = nullptr;
    } else {
        const auto* name = value->staticName.characters && value->staticName.count > 0 ? value->staticName.characters : "";
        value->staticId = resources::RegisterManagedTextureName(owner.textures, name);
        value->staticTexture = reinterpret_cast<dx9::CubeTextureRecord*>(
            resources::AcquireManagedTexture(owner.textures, value->staticId, 0));
        if (value->staticTexture) textureAddress(value->staticTexture);
    }
    auto flags = owner.state.hdr ? EngineHdrTextureFlags00657188(owner.state.hdr) : 0u;
    if (!dx9::Methods(*owner.state.driver).SupportsCubeTexture(owner.state.driver, flags | 6u)) flags = 0;
    value->dynamicTexture = dx9::Methods(*owner.state.driver).CreateCubeTexture(owner.state.driver,
        value->size, flags | 0x1006u, 1);
    if (!value->dynamicTexture) driverError(owner, 0x99);
    value->dynamicId = resources::RegisterManagedTexture(owner.textures, "cubic_tex",
        reinterpret_cast<resources::RawTexture>(value->dynamicTexture));
    if (value->dynamicTexture) textureAddress(value->dynamicTexture);
    value->face = 0;
    value->currentTexture = nullptr;
    value->currentId = -1;
    SetGameCubemapEnabled(value, 0);
    owner.sceneTexturesInitialized = true;
}
void ClearGameCubemapShader(NativeGameCubemap* value) {
    if (value->textureShaderName != -1)
        shaders::SetShaderGlobalTexture(GameCubemapServices::Required().shaders, value->textureShaderName, -1);
}
void ReleaseGameCubemapTextures(NativeGameCubemap* value) {
    auto& owner = GameCubemapServices::Required();
    ClearGameCubemapShader(value);
    if (value->currentId != -1) resources::ReleaseManagedTexture(owner.textures, value->currentId, 0);
    value->currentTexture = nullptr;
    value->currentId = -1;
    if (value->dynamicTexture) {
        resources::UnregisterManagedTexture(owner.textures, value->dynamicId);
        if (auto* texture = value->dynamicTexture) {
            auto* resource = reinterpret_cast<dx9::TextureResourceRecord*>(texture);
            resource->methods->Release(resource);
        }
        value->dynamicTexture = nullptr;
        value->dynamicId = -1;
    }
    if (value->staticTexture) {
        resources::ReleaseManagedTexture(owner.textures, value->staticId, 0);
        resources::UnregisterManagedTexture(owner.textures, value->staticId);
        value->staticTexture = nullptr;
        value->staticId = -1;
    }
    value->textureShaderName = -1;
    value->face = 0;
}
void BindGameCubemapShaders(NativeGameCubemap* value) {
    auto& owner = GameCubemapServices::Required();
    if (value->textureShaderName != -1)
        shaders::SetShaderGlobalTexture(owner.shaders, value->textureShaderName, value->currentId);
    std::uint32_t center[4];
    std::memcpy(center, &value->center, sizeof(center));
    shaders::SetShaderGlobalVector(owner.shaders, value->positionShaderName, center);
}
void AssignGameCubemapTexture(NativeGameCubemap* value, std::int32_t textureId) {
    if (value->currentId == -1) return;
    auto& owner = GameCubemapServices::Required();
    resources::ReleaseManagedTexture(owner.textures, value->currentId, 0);
    value->currentId = textureId;
    value->currentTexture = reinterpret_cast<dx9::CubeTextureRecord*>(
        resources::AcquireManagedTexture(owner.textures, textureId, 0));
}
void SetGameCubemapEnabled(NativeGameCubemap* value, std::uint8_t enabled) {
    value->enabled = enabled;
    auto& owner = GameCubemapServices::Required();
    auto& mode = GameModeServices::Required().state.mode;
    if (mode->methods->startup(mode) != 1 && mode->methods->current(mode) == 1) {
        auto* preferences = NativeUserOptions();
        value->quality = preferences->dynCubeQuality;
        std::memcpy(&value->updatePeriod, &preferences->dynCubeUpdateRate, 4);
        value->separate = preferences->dynCubeSepUpd;
        std::memcpy(&value->visibilityCoefficient, &preferences->dynVisRangeCoefficient, 4);
        value->enabled = value->quality > 0;
    }
    const bool useDynamic = value->enabled != 0;
    if (value->currentId != -1) resources::ReleaseManagedTexture(owner.textures, value->currentId, 0);
    value->currentId = useDynamic ? value->dynamicId : value->staticId;
    value->currentTexture = reinterpret_cast<dx9::CubeTextureRecord*>(
        resources::AcquireManagedTexture(owner.textures, value->currentId, 0));
    if (useDynamic && value->quality == 0) UpdateGameCubemap(value, 100000.0f, 1);
}
void WriteGameCubemapFaceBasis(NativeScoreTransform& output, std::int32_t face) {
    std::memset(&output, 0, sizeof(output));
    auto* m = output.columns;
    m[0] = 1.0f;
    switch (face) {
    case 0: m[4] = 1.0f; m[6] = 1.0f; break;
    case 1: m[4] = 1.0f; m[6] = -1.0f; break;
    case 2: m[7] = 1.0f; m[5] = -1.0f; break;
    case 3: m[7] = -1.0f; m[5] = 1.0f; break;
    case 4: m[4] = 1.0f; m[8] = 1.0f; break;
    case 5: m[4] = 1.0f; m[8] = -1.0f; break;
    default: m[4] = 1.0f; m[8] = 1.0f; break;
    }
    m[0] = m[4] * m[8] - m[5] * m[7];
    m[1] = m[5] * m[6] - m[8] * m[3];
    m[2] = m[7] * m[3] - m[6] * m[4];
}
void RenderGameCubemapFace(NativeGameCubemap* value, std::int32_t face) {
    auto& owner = GameCubemapServices::Required();
    auto* player = getLocalPlayer();
    auto* actor = player ? player->actorBC : nullptr;
    NativeScoreTransform inverse;
    WriteGameCubemapFaceBasis(inverse, face);
    std::memcpy(inverse.columns + 9, actor ? &value->center : &owner.state.camera.position, sizeof(NativeScoreVector));
    std::memcpy(&owner.state.camera.inverse, &inverse, sizeof(inverse));
    invertCubeFace(&inverse, &owner.state.camera.view);
    dx9::Methods(*owner.state.driver).SetAffineTransform(owner.state.driver, 2,
        reinterpret_cast<const dx9::AffineTransform*>(&owner.state.camera.view));
    dx9::Methods(*owner.state.driver).SetPerspective(owner.state.driver, 1.0f, 1.0f, value->nearPlane, value->farPlane);
    if (!dx9::Methods(*owner.state.driver).SetCubeRenderTarget(owner.state.driver, value->currentTexture, face, 0, 1))
        driverError(owner, 0x131);
    if (!dx9::Methods(*owner.state.driver).ClearViewport(owner.state.driver, 7, 0, 1.0f, 0))
        driverError(owner, 0x132);
    std::uint32_t savedCoefficient;
    std::memcpy(&savedCoefficient, &owner.state.visibilityCoefficient, 4);
    std::memcpy(&owner.state.visibilityCoefficient, &value->visibilityCoefficient, 4);
    if (!actor) {
        dx9::Methods(*owner.state.driver).BeginScene(owner.state.driver);
        drawCubeBackground();
        dx9::Methods(*owner.state.driver).EndScene(owner.state.driver);
        drawCubeWorld(value);
        dx9::Methods(*owner.state.driver).SetMatrixTransform(owner.state.driver, 0x100, &owner.state.worldMatrix);
        if (value->quality > 0) drawCubeAdditional();
    } else {
        drawCubeBackground();
        EngineBeginRenderCall0064d138();
        actor->methods->submit(actor, 0x3f800000u);
        actor->methods->secondaryRender(actor, 0x3f800000u);
        EngineEndRenderCall0064d7ec();
    }
    std::memcpy(&owner.state.visibilityCoefficient, &savedCoefficient, 4);
}
void UpdateGameCubemap(NativeGameCubemap* value, float dt, std::uint8_t force) {
    auto& owner = GameCubemapServices::Required();
    if (!value->currentTexture || !value->enabled) return;
    if (deferCubeUpdate(&value->timer, nullptr, dt, force)) return;
    std::memcpy(&value->timer, &value->updatePeriod, 4);
    dx9::Methods(*owner.state.driver).GetDriverCapabilities(owner.state.driver);
    dx9::SavedRenderTarget renderTarget;
    dx9::Methods(*owner.state.driver).SaveRenderTarget(owner.state.driver, &renderTarget);
    NativeGameCamera savedCamera;
    std::memcpy(&savedCamera, &owner.state.camera, sizeof(savedCamera));
    float perspective[4];
    dx9::Methods(*owner.state.driver).GetPerspective(owner.state.driver,
        &perspective[0], &perspective[1], &perspective[2], &perspective[3]);
    auto* player = getLocalPlayer();
    auto* vehicle = player ? PhysicalPlayerVehicle(getLocalPlayer()) : nullptr;
    if (!vehicle) std::memset(&owner.state.camera.position, 0, sizeof(NativeScoreVector));
    else {
        NativeScoreTransform transform;
        vehicle->methods->writeTransform(vehicle, &transform);
        std::memcpy(&owner.state.camera.position, transform.columns + 9, sizeof(NativeScoreVector));
    }
    std::uint32_t visible[2];
    std::memcpy(&visible[0], &owner.state.visibleScale, 4);
    std::memcpy(&visible[1], &owner.state.visibleRange, 4);
    std::memcpy(&owner.state.visibleScale, &value->visibleScale, 4);
    std::memcpy(&owner.state.visibleRange, &value->visibleRange, 4);
    if (!value->separate || force) {
        for (std::int32_t face = 0; face < 6; ++face) RenderGameCubemapFace(value, face);
    } else {
        RenderGameCubemapFace(value, value->face);
        const auto next = static_cast<std::int32_t>(static_cast<std::uint32_t>(value->face) + 1u);
        value->face = next <= 5 ? next : 0;
    }
    dx9::Methods(*owner.state.driver).ApplySavedRenderTarget(owner.state.driver, &renderTarget);
    std::memcpy(&owner.state.camera, &savedCamera, sizeof(savedCamera));
    dx9::Methods(*owner.state.driver).SetAffineTransform(owner.state.driver, 2,
        reinterpret_cast<const dx9::AffineTransform*>(&owner.state.camera.view));
    dx9::Methods(*owner.state.driver).SetPerspective(owner.state.driver,
        perspective[0], perspective[1], perspective[2], perspective[3]);
    std::memcpy(&owner.state.visibleScale, &visible[0], 4);
    std::memcpy(&owner.state.visibleRange, &visible[1], 4);
}
void SelectGameRoadCubemap(NativeGameCubemap* value) {
    if (value->enabled) return;
    auto& owner = GameCubemapServices::Required();
    auto* player = getLocalPlayer();
    auto* vehicle = player ? PhysicalPlayerVehicle(getLocalPlayer()) : nullptr;
    if (!vehicle) return;
    float parameter = vehicle->gameOwner->methods->roadParameter(vehicle->gameOwner);
    auto roadId = vehicle->gameOwner->methods->roadId(vehicle->gameOwner);
    if (ScoreReplayServices::Required().PlaybackEnabled()) {
        NativeScoreVector position;
        ReplayVehicleRoadPosition(&position, vehicle, static_cast<std::int32_t>(vehicle->replayParameter));
        roadId = FindGameCarPlayerNearestRoad(&owner.roads, nullptr, &position);
        parameter = owner.roads.PositionParameter(position, roadId);
    }
    auto* road = reinterpret_cast<NativeRoadCubemapView*>(owner.roads.getRoad(roadId));
    if (!road || !road->count) return;
    auto index = road->count - 1;
    while (index >= 0 && !(parameter >= road->entries[index].parameter)) --index;
    if (index < 0) index = 0;
    auto textureId = road->entries[index].textureId;
    if (value->currentId == textureId) return;
    if (value->currentId != -1) {
        resources::ReleaseManagedTexture(owner.textures, value->currentId, 0);
        textureId = road->entries[index].textureId;
    }
    value->currentId = textureId;
    value->currentTexture = reinterpret_cast<dx9::CubeTextureRecord*>(
        resources::AcquireManagedTexture(owner.textures, textureId, 0));
    if (owner.state.debug) {
        const auto* name = resources::ManagedTextureName(owner.textures, road->entries[index].textureId);
        const double displayedParameter = parameter;
        std::int32_t arguments[3] = {static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(name)), 0, 0};
        std::memcpy(arguments + 1, &displayedParameter, 8);
        GameLuaString text("");
        lrc_score_host::formatString(&text.value, 128, "Cubic map switched to '%s' (pos=%.3f)", arguments);
        owner.screenLog.Append(text.CStr(), 0, 0, 0xffffffffu);
    }
}
void DrawGameRoadCubemapMarkers() {
    auto& owner = GameCubemapServices::Required();
    if (!owner.state.debug) return;
    dx9::Methods(*owner.state.driver).SetMatrixTransform(owner.state.driver, 0x100, &owner.state.worldMatrix);
    for (std::int32_t index = 0; index < owner.roads.roads.count; ++index) {
        auto* road = reinterpret_cast<NativeRoadCubemapView*>(owner.roads.getRoad(index));
        for (auto entry = road->count - 1; entry >= 0; --entry) {
            NativeScoreVector position;
            WriteGameRoadPosition(&owner.roads, nullptr, &position, road->entries[entry].parameter, index);
            EngineDrawDebugSphere0067eb70(position.x, position.y, position.z, 1.0f, 0xffffff40u);
        }
    }
}
}
