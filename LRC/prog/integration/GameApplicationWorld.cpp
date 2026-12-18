#include "GameApplicationWorld.h"
#include "GameShaderSceneGeometry.h"
#include "game/GamePlayerCar.h"
#include "game/GameTrackStorage.h"
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
GameApplicationWorldServices* activeWorld;
std::uint32_t __fastcall zeroWord(NativeGameApplicationWorldIdentity*, void*) { return 0; } //table7ef7e8
std::uint32_t __fastcall threeWord(NativeGameApplicationWorldIdentity*, void*) { return 3; } //table806bbc
std::uint32_t __fastcall zeroArgument(NativeGameApplicationWorldIdentity*, void*, std::uint32_t) { return 0; } //48fda8
void __fastcall unusedTwoWords(NativeGameApplicationWorldIdentity*, void*, std::uint32_t, std::uint32_t) {} //70310c
std::uint32_t __fastcall acceptsScene(NativeGameApplicationWorldIdentity*, void*, std::int32_t, std::uint32_t) { return 1; } //42e3b0
std::uint32_t __fastcall floatingPointTarget(NativeGameApplicationWorldIdentity*, void*) { //004354e0
    auto* hdr = GameCubemapServices::Required().state.hdr;
    return hdr && hdr->floatingPoint ? 1 : 0;
}
std::uint32_t __fastcall targetMode(NativeGameApplicationWorldIdentity*, void*) { //00435500
    auto* hdr = GameCubemapServices::Required().state.hdr;
    return hdr && hdr->floatingPoint ? 1 : 3;
}
std::uint32_t __fastcall environmentValue(NativeGameApplicationWorldIdentity*, void*, std::uint32_t argument) { //0042e398
    auto& world = GameApplicationWorldServices::Required();
    return world.state.environment ? world.engine.EnvironmentValue(world.state.environment, argument) : 0;
}
float __fastcall environmentScalar(NativeGameApplicationWorldIdentity*, void*, std::uint32_t argument) { //00437700
    auto& world = GameApplicationWorldServices::Required();
    return world.state.environment ? world.engine.EnvironmentScalar(world.state.environment, argument) : 0.0f; //008f9b68
}
void __fastcall publishSky(NativeGameApplicationWorldIdentity*, void*, std::int32_t resourceId, void* sky) { //0042e3b8
    if (resourceId == -1) GameApplicationWorldServices::Required().state.sky = sky;
}
std::int32_t __fastcall addScene(NativeGameApplicationWorldIdentity*, void*, std::int32_t resourceId,
    streaming::StreamingScene* scene) { //0042e3cc
    return GameApplicationWorldServices::Required().state.scenes.Add(scene, resourceId);
}
void __fastcall baseRemoveScene(NativeGameApplicationWorldIdentity*, void*, std::int32_t resourceId) {
    GameApplicationWorldServices::Required().RemoveScene(resourceId, false);
}
void __fastcall derivedRemoveScene(NativeGameApplicationWorldIdentity*, void*, std::int32_t resourceId) {
    GameApplicationWorldServices::Required().RemoveScene(resourceId, true);
}
void __fastcall baseClearScenes(NativeGameApplicationWorldIdentity*, void*) {
    GameApplicationWorldServices::Required().ClearScenes(false);
}
void __fastcall derivedClearScenes(NativeGameApplicationWorldIdentity*, void*) {
    GameApplicationWorldServices::Required().ClearScenes(true);
}
const NativeGameApplicationWorldMethods baseWorldMethods{ //009c1098
    reinterpret_cast<decltype(NativeGameApplicationWorldMethods::floatingPointTarget)>(&zeroWord),
    reinterpret_cast<decltype(NativeGameApplicationWorldMethods::targetMode)>(&threeWord),
    reinterpret_cast<decltype(NativeGameApplicationWorldMethods::unusedWord)>(&zeroArgument),
    reinterpret_cast<decltype(NativeGameApplicationWorldMethods::environmentValue)>(&environmentValue),
    reinterpret_cast<decltype(NativeGameApplicationWorldMethods::acceptsScene)>(&acceptsScene),
    reinterpret_cast<decltype(NativeGameApplicationWorldMethods::unused14)>(&unusedTwoWords),
    reinterpret_cast<decltype(NativeGameApplicationWorldMethods::publishSky)>(&publishSky),
    reinterpret_cast<decltype(NativeGameApplicationWorldMethods::addScene)>(&addScene),
    reinterpret_cast<decltype(NativeGameApplicationWorldMethods::unused20)>(&unusedTwoWords),
    reinterpret_cast<decltype(NativeGameApplicationWorldMethods::extraBlock)>(&baseExtraBlock),
    reinterpret_cast<decltype(NativeGameApplicationWorldMethods::unused28)>(&zeroWord),
    reinterpret_cast<decltype(NativeGameApplicationWorldMethods::removeScene)>(&baseRemoveScene),
    reinterpret_cast<decltype(NativeGameApplicationWorldMethods::environmentScalar)>(&environmentScalar),
    reinterpret_cast<decltype(NativeGameApplicationWorldMethods::clearScenes)>(&baseClearScenes)};
const NativeGameApplicationWorldMethods derivedWorldMethods{ //009c10d0
    reinterpret_cast<decltype(NativeGameApplicationWorldMethods::floatingPointTarget)>(&floatingPointTarget),
    reinterpret_cast<decltype(NativeGameApplicationWorldMethods::targetMode)>(&targetMode),
    reinterpret_cast<decltype(NativeGameApplicationWorldMethods::unusedWord)>(&zeroArgument),
    reinterpret_cast<decltype(NativeGameApplicationWorldMethods::environmentValue)>(&environmentValue),
    reinterpret_cast<decltype(NativeGameApplicationWorldMethods::acceptsScene)>(&acceptsScene),
    reinterpret_cast<decltype(NativeGameApplicationWorldMethods::unused14)>(&unusedTwoWords),
    reinterpret_cast<decltype(NativeGameApplicationWorldMethods::publishSky)>(&publishSky),
    reinterpret_cast<decltype(NativeGameApplicationWorldMethods::addScene)>(&addScene),
    reinterpret_cast<decltype(NativeGameApplicationWorldMethods::unused20)>(&unusedTwoWords),
    reinterpret_cast<decltype(NativeGameApplicationWorldMethods::extraBlock)>(&derivedExtraBlock),
    reinterpret_cast<decltype(NativeGameApplicationWorldMethods::unused28)>(&zeroWord),
    reinterpret_cast<decltype(NativeGameApplicationWorldMethods::removeScene)>(&derivedRemoveScene),
    reinterpret_cast<decltype(NativeGameApplicationWorldMethods::environmentScalar)>(&environmentScalar),
    reinterpret_cast<decltype(NativeGameApplicationWorldMethods::clearScenes)>(&derivedClearScenes)};
void destroyStaticWorld(void*) { GameApplicationWorldServices::Required().Destroy(); } //00436940
struct CapturedString {
    NativeScoreString value;
    CapturedString() { track_storage::Initialize(value, true); }
    ~CapturedString() { track_storage::Release(value); }
};
}
std::uint32_t __fastcall baseExtraBlock(NativeGameApplicationWorldIdentity*, void*, std::int32_t resourceId,
    std::uint32_t tag, foundation::ByteInput* source, const NativeSceneFlareTextureMap*) { //0042e3e0,RET10
    return GameApplicationWorldServices::Required().LoadExtraBlock(resourceId, tag, *source, false);
}
std::uint32_t __fastcall derivedExtraBlock(NativeGameApplicationWorldIdentity*, void*, std::int32_t resourceId,
    std::uint32_t tag, foundation::ByteInput* source, const NativeSceneFlareTextureMap*) { //00439254,RET10
    return GameApplicationWorldServices::Required().LoadExtraBlock(resourceId, tag, *source, true);
}

GameApplicationWorldServices::~GameApplicationWorldServices() { Deactivate(); }
void GameApplicationWorldServices::Activate() {
    if (activeWorld && activeWorld != this) throw std::logic_error("Application world owner is already active");
    if (!exits.add) throw std::logic_error("Application world exit registry is required");
    activeWorld = this;
}
void GameApplicationWorldServices::Deactivate() noexcept { if (activeWorld == this) activeWorld = nullptr; }
GameApplicationWorldServices& GameApplicationWorldServices::Required() {
    if (!activeWorld) throw std::logic_error("Application world owner is required");
    return *activeWorld;
}
void GameApplicationWorldServices::Initialize() { //004360bc world slice; SceneRegistry constructed by the common Engine graph
    state.identity.methods = &baseWorldMethods;
    state.sky = nullptr;
    state.skyPosition = {0.0f, 0.0f, 0.0f};
    state.environment = nullptr;
    state.binaryDump = nullptr;
    try {
        state.sceneController = engine.CreateSceneController();
        engine.BindSceneController(state.sceneController, state.identity);
    } catch (...) { state.scenes.Clear(); throw; } //constructor EH state2: SceneRegistry cleanup
    state.streamConfiguration = nullptr;
    state.streamName = nullptr;
    state.identity.methods = &derivedWorldMethods;
    try { engine.InitializeGroundRegistry(state.groundMeshes, state.groundResourceIds, state.groundRevision); }
    catch (...) { DestroyBase(); throw; }
    state.visibility = nullptr;
    exits.add(exits.context, &destroyStaticWorld, &state.identity);
}
void GameApplicationWorldServices::DestroyEnvironment(void* environment, std::uint32_t flags) { //0042df78
    engine.DestroyEnvironment(environment);
    if (flags & 1) foundation.ReleaseAnyMemory(environment);
}
void GameApplicationWorldServices::DestroySky(void* sky, std::uint32_t flags) { //0042df98
    engine.DestroySky(sky);
    if (flags & 1) foundation.ReleaseAnyMemory(sky);
}
void GameApplicationWorldServices::ReleaseCurrentLevel() { //world release sequence in0042f328/0043137c/004367b4
    engine.ShutdownSceneController(state.sceneController);
    if (state.environment) DestroyEnvironment(state.environment, 1);
    state.environment = nullptr;
    state.identity.methods->clearScenes(&state.identity);
    if (state.sky) {
        DestroySky(state.sky, 1);
        state.sky = nullptr;
    }
    if (state.binaryDump) engine.ReleaseBinaryDump(state.binaryDump, 0);
    state.binaryDump = nullptr;
}
void GameApplicationWorldServices::DestroyBase() { //004367b4
    state.identity.methods = &baseWorldMethods;
    try {
        ReleaseCurrentLevel();
        engine.DestroySceneController(state.sceneController);
        state.sceneController = nullptr;
    } catch (...) { state.scenes.Clear(); throw; }
    state.scenes.Clear(); //existing SceneRegistry destructor cleanup006a62e0
}
void GameApplicationWorldServices::Destroy() { //00436940, derived member before base cleanup
    try { engine.DestroyGroundRegistry(state.groundMeshes, state.groundResourceIds, state.groundRevision); }
    catch (...) { DestroyBase(); throw; }
    DestroyBase();
}
void GameApplicationWorldServices::ReadStreamConfiguration(foundation::ByteInput& source) { //0042e3e0 common STRM branch
    state.streamConfiguration = CreateProfileBlock(lrc_score_host::defaultAllocator); //direct009b6a28
    CapturedString filename;
    std::uint32_t byteLength;
    source.Read(&byteLength, 4);
    const auto required = static_cast<std::int32_t>(byteLength + 1u);
    auto& text = filename.value;
    if (text.capacity >= required) text.count = required;
    else {
        auto* memory = static_cast<char*>(text.allocator->methods->reallocate(text.allocator, text.characters, required));
        const auto capacity = text.allocator->methods->blockSize(text.allocator, memory);
        if (memory) { text.characters = memory; text.capacity = capacity; text.count = required; }
    }
    source.Read(text.characters, static_cast<std::int32_t>(byteLength));
    if (byteLength & 3u) engine.SeekInputRelative(source, 4 - static_cast<std::int32_t>(byteLength & 3u));
    text.characters[byteLength] = '\0';
    //00682160 loads a filename through the existing file/DataBlock owner. The
    //STRM bytes are not treated as a fabricated in-memory DataBlock overlay.
    LoadGameDataBlockFile(ProfileObject(*state.streamConfiguration), track_storage::Text(text));
}
std::uint32_t GameApplicationWorldServices::LoadExtraBlock(std::int32_t resourceId,
    std::uint32_t tag, foundation::ByteInput& source, bool derived) { //0042e3e0/00439254
    if (resourceId == -1 && tag == 0x4d525453u) {
        ReadStreamConfiguration(source);
        return 1;
    }
    if (!derived) return 1; //actual base callback accepts unrecognized blocks
    if (tag == 0x54524600u)
        return engine.LoadGroundResource(state.groundMeshes, state.groundResourceIds,
            state.groundRevision, source, resourceId) != -1;
    if (resourceId == -1 && tag == 0x53495650u) {
        if (state.visibility) {
            engine.DestroyVisibility(state.visibility);
            state.visibility = nullptr;
        }
        state.visibility = engine.LoadVisibility(source);
        return state.visibility != nullptr;
    }
    if (resourceId == -1 && tag == 0x44324c00u) LoadGameLighting2DBlock(source);
    return 1;
}
void GameApplicationWorldServices::RemoveScene(std::int32_t resourceId, bool derived) { //0043771c/00439608
    state.scenes.Remove(resourceId);
    if (derived) engine.RemoveGroundResource(state.groundMeshes, state.groundResourceIds, state.groundRevision, resourceId);
}
void GameApplicationWorldServices::ClearScenes(bool derived) { //004376f4/004395d4
    engine.ClearSceneRegistry(state.scenes);
    if (!derived) return;
    engine.ClearGroundRegistry(state.groundMeshes, state.groundResourceIds, state.groundRevision);
    if (state.visibility) {
        engine.DestroyVisibility(state.visibility);
        state.visibility = nullptr;
    }
    ClearGameLighting2D();
}
NativeGameWorldSceneView* __fastcall SnapshotGameWorldScenes(NativeGameWorldSceneView* output,void*) {
    const auto& scenes=GameApplicationWorldServices::Required().state.scenes.Scenes();
    output->entries=scenes.data();
    output->count=static_cast<std::int32_t>(scenes.size());
    return output;
}
void GameWorldSceneStatistics(std::int32_t* sceneCount,std::int32_t* lightmaps,
    std::int32_t* objects) { //0043954c,original outputs are three stack arguments
    auto& world=GameApplicationWorldServices::Required();
    auto* entries=world.state.scenes.Scenes().data();
    const auto count=static_cast<std::int32_t>(world.state.scenes.Scenes().size());
    *sceneCount=*lightmaps=*objects=0;
    for (std::int32_t index=0;index<count;++index) {
        auto* scene=entries[index];
        if (!scene) continue;
        *sceneCount=static_cast<std::int32_t>(static_cast<std::uint32_t>(*sceneCount)+1u);
        auto& native=world.engine.ShaderScene(*scene);
        *objects=static_cast<std::int32_t>(static_cast<std::uint32_t>(*objects)
            +static_cast<std::uint32_t>(native.objects.count)); //native ADD wraps
        *lightmaps=static_cast<std::int32_t>(static_cast<std::uint32_t>(*lightmaps)
            +static_cast<std::uint32_t>(native.lightmaps.count));
    }
}
}
