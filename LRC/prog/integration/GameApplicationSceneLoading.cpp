#include "GameApplicationSceneLoading.h"
#include "LrcLog.h"
#include "GameSceneFlareServices.h"
#include "GameApplicationSceneLoadingCalls.h"
#include "GameSceneSelection.h"
#include "GameAmbientVideoMaterials.h"
#include "GameShaderSceneGeometry.h"
#include "GameActorEngine.h"
#include "GameStartupProgress.h"
#include "GameGuiSounds.h"
#include "game/GameTrackStorage.h"
#include "game/TrackInfo.h"
#include "game/PlayerTab.h"
#include "game/GamePlayerCar.h"
#include "game/GameCarPlayer.h"
#include "game/GameSavedProfiles.h"
#include "game/ScoreReplayServices.h"
#include "game/LadaGameMode.h"
#include "game/GamePlayerInput.h"
#include "game/GamePlayerActors.h"
#include "game/GameVehicleFactoryVisual.h"
#include "game/GameVehicleSceneServices.h"
#include "game/GameAIRoadMarkup.h"
#include "game/GamePhysicalIniBindings.h"
#include "game/GameAISourceBindings.h"
#include "gui/GameMinimapVisual.h"
#include "gui/GameNewGamePreview.h"
#include "recovery/foundation_file_streams.h"
#include "recovery/resource_paths.h"
#include "SparkTrails.h"
#include "projector.h"
#include "radiostation.h"
#include "UserPrefs.h"
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
GameApplicationSceneLoadingServices* activeSceneLoading;
constexpr const char* sceneSource = "../..\\LRC/prog\\main.cpp"; //009c1284
const float nativeZero = 0.0f; //008f9b40
const std::uint32_t nativeSpectatorRadians = 0x3c8efa35u; //008f98cc,FLD operand

struct CapturedText {
    NativeScoreString value{0,0,nullptr,lrc_score_host::stringAllocator};
    ~CapturedText() { track_storage::Release(value); }
    void Format(std::int32_t size, const char* pattern, const std::int32_t* arguments) {
        lrc_score_host::formatString(&value,size,pattern,arguments); //00795b54,same captured allocator
    }
    void FormatConstructed(std::int32_t size, const char* pattern, const std::int32_t* arguments) {
        //004273f0 constructs an empty String before entering the formatter.
        //Both realloc and blockSize are observable, including blockSize(NULL).
        if (value.capacity>0) value.count=1;
        else {
            auto* allocator=value.allocator;
            auto* memory=static_cast<char*>(allocator->methods->reallocate(allocator,value.characters,1));
            const auto bytes=allocator->methods->blockSize(allocator,memory);
            if (!memory) return;
            value.count=1;
            value.capacity=bytes;
            value.characters=memory;
        }
        value.characters[0]=0;
        Format(size,pattern,arguments);
    }
};
void setSpectatorAngles(NativeGamePlayerActor* actor,const foundation::Vector3& angles) {
    //The original keeps the radian multiplier in ST0 across all three
    //multiplications, rounds each stack argument, then calls virtual+28.
    __asm {
        fld dword ptr nativeSpectatorRadians
        mov ecx,actor
        mov eax,dword ptr [ecx]
        mov edx,angles
        sub esp,0ch
        fld dword ptr [edx]
        fmul st(0), st(1)
        fstp dword ptr [esp]
        fld dword ptr [edx+4]
        fmul st(0), st(1)
        fstp dword ptr [esp+4]
        fld dword ptr [edx+8]
        fmulp st(1),st(0)
        fstp dword ptr [esp+8]
        call dword ptr [eax+28h]
    }
}
const foundation::IniSection& selectedSection(const foundation::IniReader& reader) {
    const auto index = reader.SelectedSection();
    if (index >= 0 && index < static_cast<std::int32_t>(reader.Sections().size()))
        return reader.Sections()[index];
    return GameApplicationSceneLoadingServices::Required().state.emptyIniSection; //007991cc shared fallback
}
void clockAndProgress() {
    auto& startup = GameApplicationSceneLoadingServices::Required().startup;
    foundation::ReadEngineMilliseconds(startup.clock); //discarded native clock call remains observable
    GameStartupProgressPoint();
}
void optionalReal(const foundation::IniReader& reader, const char* key, float& output) {
    // Keep GetReal's ST0 through FCOM/FST. JZ skips both zero and unordered;
    // converting to a float before this test changes the original domain.
    __asm {
        push 0
        push key
        push reader
        call ScoreIniReal
        add esp, 12
        mov edx, output
        fcom nativeZero
        fnstsw ax
        sahf
        jz skipStore
        fst dword ptr [edx]
    skipStore:
        fstp st(0)
    }
}
std::int32_t truncateSoundVolume(const float& value) {
    std::uint16_t previous, truncating;
    std::int32_t result;
    __asm {
        mov eax, value
        fld dword ptr [eax]
        fnstcw previous
        movzx eax, previous
        or eax, 0c00h
        mov truncating, ax
        fldcw truncating
        fistp result
        fldcw previous
    }
    return result;
}
void transformSectorPosition(const NativeScoreTransform& matrix, NativeScoreVector& position) {
    float x,y,z;
    __asm {
        mov ecx, matrix
        mov edx, position
        fld dword ptr [ecx]
        fmul dword ptr [edx]
        fld dword ptr [ecx+0ch]
        fmul dword ptr [edx+4]
        faddp st(1),st(0)
        fld dword ptr [ecx+18h]
        fmul dword ptr [edx+8]
        faddp st(1),st(0)
        fadd dword ptr [ecx+24h]
        fstp x
        fld dword ptr [ecx+4]
        fmul dword ptr [edx]
        fld dword ptr [ecx+10h]
        fmul dword ptr [edx+4]
        faddp st(1),st(0)
        fld dword ptr [ecx+1ch]
        fmul dword ptr [edx+8]
        faddp st(1),st(0)
        fadd dword ptr [ecx+28h]
        fstp y
        fld dword ptr [ecx+8]
        fmul dword ptr [edx]
        fld dword ptr [ecx+14h]
        fmul dword ptr [edx+4]
        faddp st(1),st(0)
        fld dword ptr [ecx+20h]
        fmul dword ptr [edx+8]
        faddp st(1),st(0)
        fadd dword ptr [ecx+2ch]
        fstp z
    }
    std::memcpy(&position.x,&x,4);
    std::memcpy(&position.y,&y,4);
    std::memcpy(&position.z,&z,4);
}
void releaseStaticSunFlareName(void*) { //00436a48, native leaves storage words untouched
    track_storage::Release(GameApplicationSceneLoadingServices::Required().state.sunFlareFilename);
}
void bindLoadedScene(GameApplicationSceneLoadingServices& services, const char* filename,
    std::int32_t resourceId) {
    auto& scenes = services.world.state.scenes;
    const auto index = services.engine.LoadSceneFile(scenes,filename,resourceId);
    auto* entries = scenes.Scenes().data(); //native captures the array before the physical getter
    auto* renderer = VehicleProjectorRenderer(); //00420b5c,same00930678
    AttachGameSceneProjectorRenderer(entries[index],nullptr,renderer);
}
void loadStandardScene(GameApplicationSceneLoadingServices& services, foundation::IniReader& reader) {
    auto& state = services.state;
    auto& scene = services.scene.state;
    auto& world = services.world;
    reader.SelectSection("fog");
    state.configuredFog = reader.GetBool("use",false);
    scene.exponentialFog = reader.GetBool("exp2",false);
    const auto fog = reader.GetColor("color",{100,100,100,255});
    std::memcpy(&scene.fogColor,&fog,4);
    scene.fogDensity = static_cast<float>(ScoreIniReal(reader,"density",0.01f));
    reader.SelectSection("scene");
    state.nearClip = static_cast<float>(ScoreIniReal(reader,"znear",0.1f));
    services.engine.SetFarClip(static_cast<float>(ScoreIniReal(reader,"zfar",1000.0f)));
    optionalReal(reader,"bigSphereRadiusShort",state.bigSphereRadiusShort);
    optionalReal(reader,"bigSphereVisRangeShort",state.bigSphereVisibilityShort);
    optionalReal(reader,"smallSphereRadiusShort",state.smallSphereRadiusShort);
    optionalReal(reader,"smallSphereVisRangeShort",state.smallSphereVisibilityShort);
    optionalReal(reader,"bigSphereRadiusLong",state.bigSphereRadiusLong);
    optionalReal(reader,"bigSphereVisRangeLong",state.bigSphereVisibilityLong);
    optionalReal(reader,"smallSphereRadiusLong",state.smallSphereRadiusLong);
    optionalReal(reader,"smallSphereVisRangeLong",state.smallSphereVisibilityLong);
    optionalReal(reader,"smallSphereVisRangeLong",state.smallSphereVisibilityLong); //native repeats the lookup
    const auto farRange = reader.GetPoint2("zFarClipRange",state.farClipRange);
    std::memcpy(&state.farClipRange,&farRange,sizeof farRange);
    reader.SelectSection("scene");
    LoadTrackCamera004c4f40(reader.GetString("path_track_cam",nullptr));
    LoadGameSectors(reader.GetString("sectors",nullptr));
    clockAndProgress();
    if (reader.GetString("streaming_scene",nullptr)) {
        const char* directory = reader.GetString("streaming_scene",nullptr);
        world.ReleaseCurrentLevel();
        world.state.streamConfiguration = nullptr;
        world.state.streamName = directory;
        {
            CapturedText filename;
            const std::int32_t argument = reinterpret_cast<std::int32_t>(directory);
            filename.Format(0x104,"%s/master.bin",&argument);
            world.state.binaryDump = services.engine.LoadBinaryDump(track_storage::Text(filename.value),
                world.state.identity,-1,nullptr);
        }
        if (world.state.streamConfiguration) {
            if (services.engine.BinaryDumpScene(world.state.binaryDump)) {
                auto* allocator = services.startup.foundation.Manager2Allocator(); //direct009b6a2c capture
                void* memory = allocator->methods->allocate(allocator,0x5c);
                if (memory) {
                    //006a40d8 owns its constructor unwind. The original caller
                    //does not add a manager2 cleanup around that call.
                    services.engine.ConstructEnvironment(memory,world.state.sceneController,
                        services.engine.BinaryDumpScene(world.state.binaryDump),
                        ProfileObject(*world.state.streamConfiguration),directory);
                }
                world.state.environment = memory;
            }
            if (world.state.streamConfiguration) DestroyProfileBlock(world.state.streamConfiguration);
        }
        world.state.streamConfiguration = nullptr;
        world.state.streamName = nullptr;
        return;
    }
    if (const auto* filename = reader.GetString("scene",nullptr)) bindLoadedScene(services,filename,-1);
    GameStartupProgressPoint();
    for (std::int32_t id=1; id<=100; ++id) {
        const char* filename;
        {
            CapturedText key;
            key.Format(0x20,"%d",&id);
            filename = reader.GetString(track_storage::Text(key.value),nullptr);
        } //native key destructor precedes scene loading
        if (filename) {
            bindLoadedScene(services,filename,id);
            GameStartupProgressPoint();
        }
    }
    clockAndProgress();
    reader.SelectSection("scene");
    if (const auto* filename = reader.GetString("envi",nullptr)) {
        auto* allocator = services.startup.foundation.ScoreAllocator(); //direct009b6a30 capture
        void* sky = allocator->methods->allocate(allocator,0xdc);
        if (sky) {
            try { services.engine.ConstructSky(sky); }
            catch (...) { allocator->methods->release(allocator,sky); throw; }
        }
        services.engine.LoadSky(sky,filename,0,2); //native invokes this even after allocation returnsNULL
        world.state.identity.methods->publishSky(&world.state.identity,-1,sky);
    }
    const auto skyPosition = reader.GetPoint3("envi_pos",{0,0,0});
    std::memcpy(&world.state.skyPosition,&skyPosition,12);
    clockAndProgress();
    const auto* section = &selectedSection(reader);
    const auto* rtdump = reader.GetString("rtdump",nullptr);
    const auto leafSize = reader.GetPoint3("clip_leafsize",{8,16,8});
    const auto levels = reader.GetInt("clip_levels",8);
    NativeScoreVector nativeLeafSize;
    std::memcpy(&nativeLeafSize,&leafSize,12);
    LoadGameGroundDump(section,rtdump,&nativeLeafSize,levels);
    clockAndProgress();
    const auto* numbered = reader.GetString("1",nullptr);
    const auto* sceneFile = reader.GetString("scene",numbered);
    LoadSceneLighting00423fd0(reader.GetString("lighting",sceneFile));
    clockAndProgress();
    services.engine.ConfigureSceneEnvironment(selectedSection(reader));
    clockAndProgress();
    lrc_score_host::assignString(&state.sunFlareFilename,reader.GetString("sunflares",nullptr));
    services.engine.LoadSunFlareTextures(track_storage::Text(state.sunFlareFilename),0);
    clockAndProgress();
}
void loadSingleDump(GameApplicationSceneLoadingServices& services,const char* filename) {
    GameApplicationBinaryDumpListener listener;
    void* dump = services.engine.LoadBinaryDump(filename,listener,-1,nullptr);
    services.startup.state.sceneRestartWord = reinterpret_cast<std::uint32_t>(dump);
    if (!dump) {
        auto& diagnostic = services.startup.foundation.Diagnostics();
        diagnostic.SetContext(sceneSource,0x5c1);
        diagnostic.FatalWithShutdown("can't load binary level dump: %s",filename);
    }
    if (services.state.effectPluginsPending) {
        services.engine.RegisterBuiltinEffects();
        services.factories.RegisterTexture();
        services.factories.RegisterEffects();
        services.collisionEffects.Shutdown();
        try {
            services.collisionEffects.Initialize();
            auto* prototypes = services.factories.EffectPrototypes();
            services.engine.LoadEffectPlugins(*prototypes,"scripts/fx/*.pdl");
            services.engine.BindEffectPlugins(*prototypes,services.collisionEffects);
        } catch (...) {
            services.collisionEffects.Shutdown();
            throw;
        }
        services.state.effectPluginsPending = 0;
    }
    auto* allocator = services.startup.foundation.TemporaryAllocator(); //direct009b6a38
    void* effects = allocator->methods->allocate(allocator,0x14);
    if (effects) {
        try { services.engine.ConstructDiagnosticEffects(effects,listener.definitions); }
        catch (...) { allocator->methods->release(allocator,effects); throw; }
    }
    //006a8094 publishes the diagnostic-effects owner00930b80. The allocation
    //is retained by that owner; this local does not delete it at scope exit.
    for (std::int32_t index=0;;++index) {
        const auto* block = listener.definitions.GetBlock(index);
        if (!block) break;
        CapturedText name;
        lrc_score_host::assignString(&name.value,block->GetStr("name",""));
        if (services.startup.resources.ClassId(track_storage::Text(name.value)) == 0x83a18609u) {
            if (auto* vehicle = SceneVehicleResource005489ec(track_storage::Text(name.value))) {
                foundation::AffineMatrix fallback;
                std::memcpy(&fallback,&services.state.identityTransform,48);
                const auto transform = block->GetMatrix("matrix",fallback);
                NativeScoreTransform matrix;
                std::memcpy(&matrix,&transform,48);
                SetSceneVehicleTransform00486438(vehicle,nullptr,&matrix);
                GamePlayerCarServices::Required().RegisterActiveVehicle(vehicle);
            }
        }
    }
}
}
GameApplicationSceneLoadingServices::~GameApplicationSceneLoadingServices() { Deactivate(); }
void GameApplicationSceneLoadingServices::Activate() {
    if (activeSceneLoading && activeSceneLoading!=this)
        throw std::logic_error("Application scene loading owner is already active");
    if (!startup.exits.add) throw std::logic_error("Application scene loading exit registry is required");
    activeSceneLoading=this;
}
void GameApplicationSceneLoadingServices::Deactivate() noexcept {
    if (activeSceneLoading==this) activeSceneLoading=nullptr;
}
GameApplicationSceneLoadingServices& GameApplicationSceneLoadingServices::Required() {
    if (!activeSceneLoading) throw std::logic_error("Application scene loading owner is required");
    return *activeSceneLoading;
}
void GameApplicationSceneLoadingServices::InitializeStorage() { //004362a7..00436344
    state.sunFlareFilename={0,0,nullptr,lrc_score_host::stringAllocator};
    try { lrc_score_host::assignString(&state.sunFlareFilename,""); }
    catch (...) { track_storage::Release(state.sunFlareFilename); throw; }
    startup.exits.add(startup.exits.context,&releaseStaticSunFlareName,nullptr);
}
void GameApplicationSceneLoadingServices::InitializeScene() { //0042f328,1254 original instructions
    state.sceneShadowPolicy=1; //0042f355;progress completion does not clear this shared physical/render policy
    scene.state.scene.previousListenerValid=0;
    foundation::ReadEngineMilliseconds(startup.clock);
    dagor_native::shaders::SetShaderTime(shaderFunctions,0);
    scene.RegisterRenderRecords();
    clockAndProgress();
    GameInitializationServices::Required().Get().RunPending();
    if (PlaybackSceneActive()) ResolveNativeSceneConfiguration("",&startup.state.sceneConfiguration,1);
    else {
        foundation::IniReader settings;
        settings.LoadFileAndSelect("settings.ini","general",startup.files);
        lrc_score_host::assignString(&startup.state.sceneName,settings.GetString("scene",nullptr));
        auto* mode=GameModeServices::Required().state.mode;
        ResolveNativeSceneConfiguration(track_storage::Text(startup.state.sceneName),
            &startup.state.sceneConfiguration,mode->methods->current(mode)==3);
    }
    SelectNativeTrackByConfig(NativeTrackCatalog(),startup.state.sceneConfiguration);
    foundation::IniReader configuration;
    const char* dump=BinarySceneFilename(configuration);
    StartGameStartupProgress(track_storage::Text(startup.state.sceneConfiguration),200);
    InitializeGamePostFX(configuration);
    clockAndProgress();
    state.rendererFlags &= ~std::uint32_t{1};
    if (dump) loadSingleDump(*this,dump);
    else loadStandardScene(*this,configuration);
    clockAndProgress();
    InitializeNewGamePreview();
    ConfigureSceneTextures0042a490(configuration);
    clockAndProgress();
    InitializeGameSparkTrails();
    InitializeGameParticles();
    clockAndProgress();
    clockAndProgress();
    LoadPilotDefinitions();
    foundation::IniReader shop;
    shop.LoadFileAndSelect("resources/game/shop_camera.cfg",nullptr,startup.files);
    ConfigurePlayerShopPlacements(shop);
    clockAndProgress();
    InitializeGameCubemap(NativeGameCubemapOwner(),configuration);
    clockAndProgress();
    configuration.SelectSection("scene");
    optionalReal(configuration,"maxVisibleRange",scene.state.worldVisibleRange);
    optionalReal(configuration,"visibleScale",scene.state.worldVisibleScale);
    configuration.SelectSection("scene");
    if (!configuration.SelectSection("trans")) state.sortTransparent=0;
    else {
        auto* scenes=world.state.scenes.Scenes().data();
        const auto count=static_cast<std::int32_t>(world.state.scenes.Scenes().size());
        state.sortTransparent=configuration.GetBool("sort",false);
        for (std::int32_t index=0;index<count;++index)
            if (scenes[index]) engine.ConfigureSceneTransparency(scenes[index],selectedSection(configuration));
    }
    configuration.SelectSection("scene");
    ConfigureCarDynamicsTrack004cec48(configuration);
    ApplyGameReflectionParameters();
    clockAndProgress();
    InitializeGameVehicleProjector();
    clockAndProgress();
    InitializeGameSceneSpectators(configuration);
    clockAndProgress();
    clockAndProgress();
    LoadGameMinimapSettings(configuration);
    clockAndProgress();
    auto& placements=GameVehicleFactory::Required().PlacementRegistry();
    ConfigureVehiclePlacements005048a4(&placements,nullptr,&configuration);
    configuration.SelectSection("jeep");
    LoadScenePhysicalPoints0046edd8(selectedSection(configuration));
    configuration.SelectSection("scene");
    LoadAIJumpMarkup(configuration);
    clockAndProgress();
    configuration.SelectSection("jeep");
    state.physicsEnabled=configuration.GetBool("use",false);
    GameVehicleFactory::Required().state.toggleSoundOnCreate=configuration.GetBool("headlights",false);
    state.sideLights=configuration.GetBool("sidelights",true);
    InitializeScenePhysics004aa5ac(selectedSection(configuration));
    clockAndProgress();
    configuration.SelectSection("jeep");
    ConfigureSceneDamage0046a43c(selectedSection(configuration));
    clockAndProgress();
    //004d24e8 is only CALL004d23d0; the caller's INI inECX is unused.
    startup.foundation.LoadScoreParameters(ScoreGameplayContext::Required().parameters);
    GameCarPlayerServices::Required().state.maximumPlayerScore=0.0f;
    ResetGameRaceTimes();
    clockAndProgress();
    InitializeSceneWheelEffects004cce54("resources/game/tires.blk");
    clockAndProgress();
    foundation::IniReader effects;
    effects.LoadFileAndSelect("resources/game/fx.cfg",nullptr,startup.files);
    {
        PhysicalIniBorrow borrow(effects); //native 0042c734 addresses its reader by identity
        ConfigureSceneEffects0042c734(effects);
    }
    clockAndProgress();
    foundation::IniReader visibility;
    visibility.LoadFileAndSelect("resources/visclipmesh.cfg",nullptr,startup.files);
    engine.LoadVisibilityClipMeshes(visibility);
    clockAndProgress();
    foundation::IniReader physicalEffects;
    physicalEffects.LoadFileAndSelect("resources/game/fx.cfg",nullptr,startup.files);
    {
        PhysicalIniBorrow borrow(physicalEffects);
        ConfigurePhysicalEffects00465910(physicalEffects);
    }
    clockAndProgress();
    LoadGameScenePlacements(configuration);
    GameStartupProgressPoint();
    GameStartupProgressPoint();
    screenLog.Clear();
    screenLog.Append("",reinterpret_cast<std::uint32_t>(&SceneProgressScreenLog00435e50),0,0xffffffffu);
    if (SavedProfileNetworkActive() || PlaybackSceneActive()) SetGameInputEnabled(0);
    SetGamePlayerInputSuspended(0);
    auto* mode=GameModeServices::Required().state.mode;
    if (mode->methods->current(mode)==3 ||
        ((mode=GameModeServices::Required().state.mode),mode->methods->current(mode)==2))
        InitializeGameAmbientVideoMaterials();
    LoadGameGuiSounds("resources/gui_sounds.blk");
    UserPreferenceServices::Required().SetMasterSoundVolume(truncateSoundVolume(NativeUserOptions()->soundDecibels));
    //The five INI owners leave in native reverse order: physicalFX,visibility,
    //effects,shop,configuration, both on the return and on exception unwinds.
}
void GameApplicationSceneLoadingServices::ShutdownScene() { //0043137c,132 original instructions
    auto* mode=GameModeServices::Required().state.mode;
    if (mode) mode->methods->shutdown(mode);
    engine.SelectSunFlarePass(0);
    ReleaseGameGuiSounds();
    SetGamePlayerInputSuspended(0);
    mode=GameModeServices::Required().state.mode;
    if (mode->methods->current(mode)!=1) ShutdownGameAmbientVideoMaterials();
    const bool clearProfiles=startup.modules.Requested(0x80000000u)==0;
    if (NativeSavedProfileOwner().enabled) {
        NativeSavedProfileOwner().Save(0);
        NativeSavedProfileOwner().SetEnabled(0);
    }
    aiChoiceExit(); //00453994,verified literalRET
    ReleaseLiveGamePlayerVehicles();
    ClearGaragePlacedVehicles();
    ClearGamePhysicalRoad00469f70();
    ClearGamePhysicalPoints0046ed40();
    ReleaseGameVehicleProjector();
    ClearGameSceneExplosions();
    engine.ReleaseResourceCache();
    engine.ShutdownSceneResources();
    ClearGameLighting2D();
    world.ReleaseCurrentLevel();
    //The module's+10 word is released unconditionally and left unchanged.
    world.engine.ReleaseBinaryDump(reinterpret_cast<void*>(startup.state.sceneRestartWord),0);
    ReleaseGameParticles();
    ReleaseGameSparkTrails();
    ReleaseGameCubemapTextures(NativeGameCubemapOwner());
    ReleaseSceneTextures0042a6fc();
    ShutdownNewGamePreview();
    ClearGamePhysicalCameras004b5858();
    scene.RemoveRenderRecords();
    ClearGameSectors();
    ReleaseGamePostFX();
    aiChoiceExit(); //second originalRET callback remains in the sequence
    ReleaseSceneWheelEffects004cc518();
    ReleaseConfiguredSceneEffects0042c8c4();
    engine.ReleaseVisibilityClipMeshes();
    ReleasePhysicalEffects0046530c();
    if (clearProfiles) NativeSavedProfileOwner().Clear();
    StopGameRadio();
}
std::uint32_t __fastcall SceneProgressScreenLog00435e50(std::uint32_t event,
    gui::ScreenLogEntry* entry) { //00435e50,ECXevent/EDXentry
    if (event==0) return 1;
    if (event!=1) return 0;
    auto& services=GameApplicationSceneLoadingServices::Required();
    if (!services.scene.state.drawStreamingRegions) {
        foundation::AssignStringStorage(entry->text,*entry->textAllocator,""); //native String assignment path
    } else {
        std::int32_t arguments[3];
        GameWorldSceneStatistics(arguments,arguments+1,arguments+2);
        services.startup.foundation.FormatScreenLogText(*entry,
            "Streaming: %d scenes (%d lm, %d objs)", //009c347c
            {reinterpret_cast<const unsigned char*>(arguments)});
    }
    return 1;
}
void ReleaseLiveGamePlayerVehicles() { //004db390,does not erase or destroy players
    auto limit=lrc_score_players::allPlayers.count;
    for (std::int32_t index=0;index<limit;++index) {
        auto* player=lrc_score_players::allPlayers.entries[index];
        if (player) {
            player->releaseCarResources(); //004f6e28,existing player owner
            limit=lrc_score_players::allPlayers.count; //reload only after the actual call
        }
    }
}
void ResetGameRaceTimes() { //004dab08,two zero words; no rating records are rewritten
    auto& state=GameCarPlayerServices::Required().state;
    const std::uint32_t zero=0;
    std::memcpy(&state.raceElapsed,&zero,4); //00931cc8
    std::memcpy(&state.bestLap,&zero,4); //00931ccc
}
std::int32_t __fastcall ConfigureVehiclePlacements005048a4(NativeVehiclePlacementRegistry* registry,
    void*,foundation::IniReader* reader) { //005048a4,RET04
    reader->SelectSection("jeep");
    const auto direction=reader->GetPoint3("axis",{0,1,0}); //009d22d8
    std::memcpy(&registry->direction,&direction,12);
    const auto position=reader->GetPoint3("pos",{0,3,0}); //009cdc48
    std::memcpy(&registry->position,&position,12);
    const char* key="angle"; //009c3d90
    const std::uint32_t nativeRadians=0x3c8efa35u; //008fc028,0.01745329238474369f
    auto* angle=&registry->angle;
    __asm {
        push 0
        push key
        push reader
        call ScoreIniReal
        add esp,12
        fld dword ptr [nativeRadians]
        fmulp st(1),st(0)
        mov edx,angle
        fstp dword ptr [edx]
    }
    const auto step=reader->GetPoint2("step",{8,3}); //009d22e0
    std::memcpy(&registry->rowSpacing,&step,8);
    return 1;
}
const char* BinarySceneFilename(foundation::IniReader& reader) { //00430adc
    auto& services=GameApplicationSceneLoadingServices::Required();
    const auto* filename=track_storage::Text(services.startup.state.sceneConfiguration);
    if (foundation::paths::HasSuffix(filename,".bin")) {
        reader.Clear();
        return track_storage::Text(services.startup.state.sceneConfiguration);
    }
    reader.LoadFile(filename,services.startup.files,true);
    reader.SelectSection("scene");
    return reader.GetString("bindump",nullptr);
}
void __fastcall LoadGameGroundDump(const foundation::IniSection*,const char* filename,
    const NativeScoreVector*,std::int32_t) { //00436f74,only filename is consumed
    auto& services=GameApplicationSceneLoadingServices::Required();
    auto& files=services.startup.foundation.Files();
    auto* handle=files.Open(filename,0x11);
    foundation::FileInput input(handle);
    struct OwnedFile {
        foundation::FileSystemRegistry& files;
        foundation::FileHandle* handle;
        ~OwnedFile() { if (handle) files.Close(handle); }
    } owner{files,handle}; //close before the borrowed input's block-stack destructor
    auto& world=services.world;
    world.engine.LoadGroundResource(world.state.groundMeshes,world.state.groundResourceIds,
        world.state.groundRevision,input,-1);
}
void ClearGameSectors() { //0043151c
    auto& services=GameApplicationSceneLoadingServices::Required();
    if (services.state.sectors) {
        services.engine.DestroySectors(services.state.sectors);
        services.state.sectors=nullptr;
    }
}
std::uint32_t LoadGameSectorsBlock(foundation::ByteInput& input) { //00435708
    auto& services=GameApplicationSceneLoadingServices::Required();
    ClearGameSectors();
    services.state.sectors=services.world.engine.LoadVisibility(input);
    return services.state.sectors!=nullptr;
}
void __fastcall LoadGameSectors(const char* filename) { //0043702c
    auto& services=GameApplicationSceneLoadingServices::Required();
    ClearGameSectors();
    if (!filename) return;
    NativeGameSectorTree tree;
    services.engine.InitializeSectorTree(tree);
    // 0043706e writes a separate stack lifetime guard, outside the 0x28-byte Tree.
    struct TreeLifetime {
        GameApplicationSceneLoadingEngine& engine;
        NativeGameSectorTree& tree;
        ~TreeLifetime() { engine.DestroySectorTree(tree); }
    } lifetime{services.engine,tree};
    services.engine.LoadSectorTree(filename,tree,2,1);
    services.engine.UpdateSectorTree(tree.root);
    auto* node=services.engine.FindSectorNode(tree.root,"sectors");
    if (!node) {
        auto& diagnostic=services.startup.foundation.Diagnostics();
        diagnostic.SetContext(sceneSource,0x143);
        diagnostic.FatalWithShutdown("No 'sectors' mesh in '%s'",filename);
        return;
    }
    if (!node->object || !node->object->methods->isClass(node->object,2) || !node->object->geometry) {
        return;
    }
    auto* geometry=node->object->geometry;
    for (std::int32_t index=0;index<geometry->positions.count;++index)
        transformSectorPosition(node->world,geometry->positions.entries[index]);
    services.state.sectors=services.engine.BuildSectors(*geometry);
}
void __fastcall LoadGameScenePlacements(foundation::IniReader& reader) { //00430bc4
    auto& services=GameApplicationSceneLoadingServices::Required();
    reader.SelectSection("placement");
    for (std::int32_t index=1;index<100;++index) {
        const char* filename;
        {
            CapturedText key;
            key.Format(100,"add_class_%d",&index);
            filename=reader.GetString(track_storage::Text(key.value),nullptr);
        }
        if (filename) {
            foundation::IniReader added;
            added.LoadFileAndSelect(filename,nullptr,services.startup.files);
            services.engine.AddPlacementClass(added);
        }
    }
    const auto saveNames=reader.GetBool("savenames",true);
    for (std::int32_t index=1;index<100;++index) {
        const char* filename;
        {
            CapturedText key;
            key.Format(100,"%d",&index);
            filename=reader.GetString(track_storage::Text(key.value),nullptr);
        }
        if (filename) services.engine.LoadPlacements(filename,saveNames,-1);
    }
    for (std::int32_t index=1;index<100;++index) {
        const char* className;
        {
            CapturedText key;
            key.Format(100,"raw_class_%d",&index);
            className=reader.GetString(track_storage::Text(key.value),nullptr);
        }
        if (className) {
            foundation::Vector3 placement;
            {
                CapturedText key;
                key.Format(100,"raw_pos_%d",&index);
                placement=reader.GetPoint3(track_storage::Text(key.value),{0,0,0});
            }
            CapturedText text;
            const std::int32_t argument=reinterpret_cast<std::int32_t>(className);
            text.Format(0x200,"[general]\r\nobj=\"%s\"\r\n",&argument); //009c35a0
            foundation::IniReader raw;
            raw.LoadTextAndSelect(track_storage::Text(text.value),"general");
            NativeScoreVector position;
            std::memcpy(&position,&placement,12);
            services.engine.LoadRawPlacement(selectedSection(raw),position,0,-1);
        }
    }
}
void __fastcall InitializeGameSceneSpectators(foundation::IniReader& reader) { //004273f0
    auto& services=GameApplicationSceneLoadingServices::Required();
    services.engine.RegisterSpectatorObjectFactory(); //00699ba0, registers00930720; does not clear classes
    {
        foundation::IniReader classes;
        classes.LoadFileAndSelect("resources/Spectators/classes.cfg",nullptr,services.startup.files);
        services.engine.AddPlacementClass(classes); //00699c58
    }
    reader.SelectSection("characters");
    for (std::int32_t id=1;id<=100;++id) {
        const char* className;
        {
            CapturedText key;
            key.FormatConstructed(0x20,"%d",&id);
            className=reader.GetString(track_storage::Text(key.value),nullptr);
        } //The class-name key leaves before00427034 creates/registers the actor.
        if (!className) continue;
        auto* actor=GamePlayerActorServices::Required().Create(className);
        {
            CapturedText key;
            key.FormatConstructed(0x20,"%d_pos",&id);
            const auto configured=reader.GetPoint3(track_storage::Text(key.value),{0,0,0});
            NativeScoreVector position;
            std::memcpy(&position,&configured,sizeof position);
            actor->methods->setPosition(actor,&position);
        } //The position key is alive through virtual+24.
        foundation::Vector3 angles;
        {
            CapturedText key;
            key.FormatConstructed(0x20,"%d_dir",&id);
            const auto configured=reader.GetPoint3(track_storage::Text(key.value),{0,0,0});
            std::memcpy(&angles,&configured,sizeof angles);
        } //The direction key leaves before the x87 conversion and virtual+28.
        setSpectatorAngles(actor,angles);
        NativeScoreVector position;
        actor->methods->getPosition(actor,&position);
        NativeVehicleSceneLightOutput lighting;
        QueryVehicleSceneLighting(&position,&lighting); //00422220,same Lighting2D owner
        NativeActorPresentationData presentation;
        std::memcpy(&presentation,&lighting,sizeof presentation);
        actor->methods->setPresentation(actor,&presentation);
        //00427034 returns the actual0x4c AnimChar allocation represented by
        //NativeGameActorStorage; this is not an overlay of an Engine facade.
        auto* storage=reinterpret_cast<NativeGameActorStorage*>(actor);
        storage->dynamic=reader.GetBool("canHilite",false)!=0;
    }
}
void __fastcall AttachGameSceneProjectorRenderer(streaming::StreamingScene* scene,void*,
    NativeActorSceneRenderOwner* renderer) { //00660b3c
    auto& payload=GameApplicationWorldServices::Required().engine.ShaderScene(*scene);
    for (std::int32_t index=0;index<payload.objects.count;++index)
        payload.objects.entries[index].renderer=renderer;
}
std::uint32_t GameApplicationBinaryDumpListener::FloatingPointTarget() const {
    auto* hdr=GameCubemapServices::Required().state.hdr;
    return hdr && hdr->floatingPoint ? 1 : 0;
}
std::uint32_t GameApplicationBinaryDumpListener::TargetMode() const {
    auto* hdr=GameCubemapServices::Required().state.hdr;
    return hdr && hdr->floatingPoint ? 1 : 3;
}
std::uint32_t GameApplicationBinaryDumpListener::UnusedWord(std::uint32_t) const noexcept { return 0; }
std::uint32_t GameApplicationBinaryDumpListener::AcceptsScene(std::int32_t,std::uint32_t tag) const noexcept {
    return tag!=0x54524600u; //00435520 excludesFRT
}
void GameApplicationBinaryDumpListener::UnusedTwoWords(std::uint32_t,std::uint32_t) const noexcept {} //actual70310cRET08
void GameApplicationBinaryDumpListener::PublishSky(std::int32_t resourceId,void* sky) {
    auto& world=GameApplicationWorldServices::Required();
    world.state.identity.methods->publishSky(&world.state.identity,resourceId,sky);
}
void GameApplicationBinaryDumpListener::AddScene(std::int32_t resourceId,
    streaming::StreamingScene* scene) {
    auto& services=GameApplicationSceneLoadingServices::Required();
    const auto index=services.world.state.scenes.Add(scene,resourceId);
    auto* entries=services.world.state.scenes.Scenes().data();
    auto* renderer=VehicleProjectorRenderer(); //00420b5c,canonical00930678
    AttachGameSceneProjectorRenderer(entries[index],nullptr,renderer);
}
std::uint32_t GameApplicationBinaryDumpListener::UnusedLastWord() const noexcept { return 0; }
std::uint32_t GameApplicationBinaryDumpListener::ExtraBlock(std::int32_t,std::uint32_t tag,
    foundation::ByteInput& input,const NativeSceneFlareTextureMap* textures) { //00435580, all native branches
    auto& services=GameApplicationSceneLoadingServices::Required();
    if (tag==0x50564e45u) { //ENVP
        std::int32_t flag;
        input.Read(&flag,4);
        services.state.configuredFog=flag!=0;
        input.Read(&flag,4);
        services.scene.state.exponentialFog=flag!=0;
        input.Read(&services.scene.state.fogDensity,4);
        input.Read(&services.scene.state.fogColor,4);
        input.Read(&services.state.nearClip,4);
        float farClip;
        input.Read(&farClip,4);
        services.engine.SetFarClip(farClip);
        return 1;
    }
    if (tag==0x44324c00u) {
        std::int32_t skipped;
        input.Read(&skipped,4);
        services.world.engine.SeekInputRelative(input,skipped);
        const auto alignment=static_cast<std::uint32_t>(skipped)&3u;
        if (alignment) services.world.engine.SeekInputRelative(input,4-static_cast<std::int32_t>(alignment));
        LoadGameLighting2DBlock(input);
        return 1;
    }
    if (tag==0x4d414361u) return LoadTrackCameraBlock004c4eb8(input); //aCAM
    if (tag==0x53495650u) return LoadGameSectorsBlock(input); //PVIS
    if (tag==0x52414c46u) { //FLAR
        LoadGameSceneFlares(input,*textures);
        services.engine.LoadFlareResources(input,*textures);
        return 1;
    }
    if (tag==0x534c504fu) return services.engine.LoadObjectPlacements(input); //OPLS
    if (tag==0x72704552u) return services.engine.LoadDefinitions(definitions,input,nullptr); //REpr
    return 0;
}
}
