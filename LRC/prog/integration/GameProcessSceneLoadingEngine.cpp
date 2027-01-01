#include "GameProcessCityScenes.h"
#include "GameApplicationScene.h"
#include "GameEffectPlugins.h"
#include "GameStaticScene.h"
#include "game/GameLegacyMaterialTextures.h"
#include "GameSceneFileServices.h"
#include "GamePortalVisibility.h"
#include "GameFoundationBridge.h"
#include "recovery/foundation_file_streams.h"
#include "recovery/foundation_ini.h"
#include "GameSceneDiagnostics.h"
#include "GameProcessSceneLoadingEngine.h"
#include "GameProcessBinaryDumpResources.h"
#include "GameProcessStreamingEnvironment.h"
#include "GameProcessPhysicalObjects.h"
#include "GameSceneFlareServices.h"
#include "GameLensFlareData.h"
#include "GameActorEngine.h"
#include <stdexcept>
#include <string>

namespace lrc::game {
GameProcessSceneLoadingEngine::GameProcessSceneLoadingEngine(GameProcessBinaryDumpResources& dumps,
    GameProcessCityScenes& scenes,
    GameProcessStreamingEnvironmentData& data,GameProcessStreamingEnvironment& environment,
    GameProcessPhysicalObjects& objects,GameSceneEffectResources& effects,float& farPlane,std::int32_t& lensFlareCount,
    void*& lensFlareRenderer) noexcept
    :dumps_(dumps),scenes_(scenes),environmentData_(data),environment_(environment),objects_(objects),effects_(effects),
     farPlane_(farPlane),lensFlareCount_(lensFlareCount),lensFlareRenderer_(lensFlareRenderer) {}

void* GameProcessSceneLoadingEngine::LoadBinaryDump(const char* name, GameApplicationBinaryDumpListener& listener,
    std::int32_t resourceId, NativeProcessSceneLoadingJob* progress) {
    return dumps_.LoadSingle(name, listener, resourceId, progress);
}
void* GameProcessSceneLoadingEngine::LoadBinaryDump(const char* name,NativeGameApplicationWorldIdentity& world,
    std::int32_t resourceId,NativeProcessSceneLoadingJob* progress) { //006bcebc, call site 00430131
    //The master DBLD carries its own TEXP; the supplied context is only used
    //for a dump without one, which the original also receives as empty here.
    return dumps_.LoadMaster(name,&world,NativeSceneFlareTextureMap{nullptr,0},resourceId,progress);
}
void* GameProcessSceneLoadingEngine::BinaryDumpScene(void* dump) { //006bc0c4: registered pack at +40
    return dump?static_cast<NativeBinaryDumpMemberData*>(dump)->registeredPack:nullptr;
}
void GameProcessSceneLoadingEngine::ConstructEnvironment(void* storage,void* controller,void* resourceContext,
    const foundation::DataBlock& configuration,const char* sceneDirectory) { //006a40d8
    if(!storage||!controller||!resourceContext)
        throw std::logic_error("Environment construction needs the 0x5c storage, scene controller and registered texture pack");
    const auto* pack=static_cast<const NativeBinaryDumpRegisteredPack*>(resourceContext);
    environmentData_.PrepareConfigurationAt(*static_cast<NativeStreamingEnvironmentData*>(storage),
        configuration,sceneDirectory,NativeSceneFlareTextureMap{pack->entries,pack->count});
    environment_.ActivatePreparedConfiguration();
}
void GameProcessSceneLoadingEngine::ConstructDiagnosticEffects(void* storage, foundation::DataBlock& blocks) {
    ConstructSceneDiagnosticEffects(storage, blocks, effects_.Resources(),
        GameApplicationSceneServices::Required().state.diagnosticEnvironment);
}
void GameProcessSceneLoadingEngine::RegisterBuiltinEffects() {
    effects_.RegisterBuiltinEffects();
}
void GameProcessSceneLoadingEngine::LoadEffectPlugins(resources::EffectPrototypeRegistry& registry, const char* mask) {
    effects_.Plugins().Load(registry, mask);
}
void GameProcessSceneLoadingEngine::BindEffectPlugins(resources::EffectPrototypeRegistry& registry,
    physics::CollisionFxInterface& collision) {
    effects_.Plugins().Bind(registry, collision);
}
std::int32_t GameProcessSceneLoadingEngine::LoadSceneFile(streaming::SceneRegistry& registry,
    const char* filename, std::int32_t resourceId) {
    auto* scene = scenes_.LoadFile(filename, nullptr, true, 2);
    try {
        return registry.Add(&scenes_.SemanticIdentity(*scene), resourceId);
    } catch (...) {
        scenes_.DestroyScene(scene, 1);
        throw;
    }
}
void GameProcessSceneLoadingEngine::SetFarClip(float value) {farPlane_=value;} //0067e4f0: MOV [0092cfec],arg
void GameProcessSceneLoadingEngine::ConstructSky(void* storage) {
    scenes_.ConstructFileSky(storage);
}
void GameProcessSceneLoadingEngine::LoadSky(void* storage, const char* filename, std::uint32_t textures,
    std::int32_t targetMode) {
    if (!storage) throw std::bad_alloc();
    scenes_.LoadFile(filename, storage, textures != 0, targetMode);
}
void GameProcessSceneLoadingEngine::ConfigureSceneEnvironment(const foundation::IniSection& section) {
    ConfigureGameSceneFlares(&section); //006a1544; the original never reaches it on Moscow
}
void GameProcessSceneLoadingEngine::LoadSunFlareTextures(const char* path, std::uint32_t optional) {
    lens::Definitions definitions;
    if (path && *path) {
        foundation::DataBlock file;
        if (LoadActorDataBlock(file, path)) definitions = lens::ReadDefinitions(file);
        else if (!optional) throw std::runtime_error(std::string("Cannot open lens-flare file: ") + path);
    }
    lens::ReplaceResources(std::move(definitions), lensFlareCount_, lensFlareRenderer_);
}
void GameProcessSceneLoadingEngine::ConfigureSceneTransparency(streaming::StreamingScene* scene,
    const foundation::IniSection& section) {
    if (scene) scenes_.ConfigureTransparency(*scene, section);
}
void GameProcessSceneLoadingEngine::LoadVisibilityClipMeshes(foundation::IniReader& reader) { //006c4394
    reader.SelectSection("visclipmesh");
    const bool use = reader.GetBool("visclipmesh_use", true);
    const bool enabled = use && reader.GetBool("visclipmesh_enable", false);
    ConfigureGroundOverlay(enabled, reader.GetBool("visclipmesh_ztest", true),
        reader.GetReal("visclipmesh_radius", 50.0f), reader.GetReal("visclipmesh_ground", 0.01f),
        !_stricmp(reader.GetString("visclipmesh_mode", "trans"), "wire"));
}
void GameProcessSceneLoadingEngine::ReleaseVisibilityClipMeshes() {
    ConfigureGroundOverlay(false, true, 0, 0);
}
void GameProcessSceneLoadingEngine::SelectSunFlarePass(std::uint32_t value) {sunFlarePass_=value;} //006a7158
void GameProcessSceneLoadingEngine::ReleaseResourceCache() {ClearGameSceneFlares();} //006a088c
void GameProcessSceneLoadingEngine::ShutdownSceneResources() { //006a69a0
    ReleaseSceneDiagnosticEffects(GameApplicationSceneServices::Required().state.diagnosticEnvironment);
    lens::ReleaseResources(lensFlareCount_, lensFlareRenderer_);
}
namespace {
void __fastcall deleteStaticTree(NativeGameSectorTree* tree, void*, std::uint32_t flags) {
    ReplaceStaticScene(*tree, nullptr);
    if (flags & 1u) lrc_score_host::releaseAnyMemory(tree);
}
const NativeGameSectorTreeMethods staticTreeMethods{
    reinterpret_cast<decltype(NativeGameSectorTreeMethods::deleteOwned)>(&deleteStaticTree),
    reinterpret_cast<decltype(NativeGameSectorTreeMethods::sceneRowsForNode)>(&GameSectorNodeSceneRows)
};

void placeSceneNodes(GameProcessPhysicalObjects& objects, NativeGameSectorNode* node,
                     bool saveNames, std::int32_t resourceId) {
    if (!node) return;
    if (node->script && *node->script) {
        foundation::IniReader settings;
        const auto text = std::string("[general]\r\n") + node->script;
        if (settings.LoadTextAndSelect(text.c_str(), "general") && settings.SelectedSection() >= 0) {
            objects.PlaceObject(settings.Sections()[settings.SelectedSection()], node->world,
                saveNames ? node->name : nullptr, resourceId);
        }
    }
    for (int i = 0; i < node->children.count; ++i)
        placeSceneNodes(objects, node->children.entries[i], saveNames, resourceId);
}
}

void GameProcessSceneLoadingEngine::InitializeSectorTree(NativeGameSectorTree& tree) {
    InitializeGameSectorTree(&tree);
    tree.methods = &staticTreeMethods;
}

std::int32_t GameProcessSceneLoadingEngine::LoadSectorTree(const char* path, NativeGameSectorTree& tree,
    std::uint32_t flags, std::uint32_t fatal) {
    auto& files = GameFoundationBridge::Required().Files();
    auto* file = path ? files.Open(path, 0x11) : nullptr;
    if (!file) {
        if (fatal) throw foundation::StreamError("Cannot open static scene");
        return 0;
    }
    struct CloseFile {
        foundation::FileSystemRegistry& files;
        foundation::FileHandle* file;
        ~CloseFile() { files.Close(file); }
    } close{files, file};
    try {
        foundation::FileInput input(file);
        const StaticSceneOptions options{(flags & 2u) != 0, &LegacyMaterialTextureId};
        ReplaceStaticScene(tree, ReadStaticScene(input, files.GetSize(*file), options));
        return 1;
    } catch (const foundation::StreamError&) {
        if (fatal) throw;
        return 0;
    }
}

void GameProcessSceneLoadingEngine::UpdateSectorTree(NativeGameSectorNode* node) {
    if (node) UpdateGameSectorTree(node);
}
NativeGameSectorNode* GameProcessSceneLoadingEngine::FindSectorNode(NativeGameSectorNode* root,
    const char* name) {
    return root && name ? FindGameSectorNode(root, nullptr, name) : nullptr;
}
void GameProcessSceneLoadingEngine::DestroySectorTree(NativeGameSectorTree& tree) {
    deleteStaticTree(&tree, nullptr, 0);
}
void* GameProcessSceneLoadingEngine::BuildSectors(NativeGameSectorGeometry& geometry) {
    return CreateGamePortalVisibilityComplex(&geometry);
}
void GameProcessSceneLoadingEngine::DestroySectors(void* value) {
    auto* complex = static_cast<NativeGamePortalComplex*>(value);
    if (complex) complex->methods->destroy(complex);
}
std::uint32_t GameProcessSceneLoadingEngine::LoadObjectPlacements(foundation::ByteInput& input) {
    return objects_.LoadObjectPlacements(input);
}
void GameProcessSceneLoadingEngine::LoadFlareResources(foundation::ByteInput& input,
    const NativeSceneFlareTextureMap& textures) {
    lens::ReplaceResources(lens::ReadDefinitions(input, textures), lensFlareCount_, lensFlareRenderer_);
}
std::uint32_t GameProcessSceneLoadingEngine::LoadDefinitions(foundation::DataBlock& definitions,
    foundation::ByteInput& input, const char*) {
    try {
        definitions.LoadBinary(input);
        return 1;
    } catch (const foundation::StreamError&) {
        definitions.Reset();
        return 0;
    }
}

void GameProcessSceneLoadingEngine::RegisterSpectatorObjectFactory() {
    objects_.RegisterSpectatorFactory();
}
void GameProcessSceneLoadingEngine::AddPlacementClass(foundation::IniReader& reader) {objects_.AddClasses(reader);} //00699c58
void GameProcessSceneLoadingEngine::LoadPlacements(const char* path, bool saveNames, std::int32_t id) {
    NativeGameSectorTree tree;
    InitializeSectorTree(tree);
    struct Lifetime {
        NativeGameSectorTree& tree;
        ~Lifetime() { deleteStaticTree(&tree, nullptr, 0); }
    } guard{tree};
    if (!LoadSectorTree(path, tree, 2, 0)) return;
    UpdateSectorTree(tree.root);
    placeSceneNodes(objects_, tree.root, saveNames, id);
}
void GameProcessSceneLoadingEngine::LoadRawPlacement(const foundation::IniSection& section,
    const NativeScoreVector& position, std::uint32_t name, std::int32_t id) {
    const NativeScoreTransform transform{{1,0,0, 0,1,0, 0,0,1, position.x,position.y,position.z}};
    objects_.PlaceObject(section, transform, reinterpret_cast<const char*>(name), id);
}

}
