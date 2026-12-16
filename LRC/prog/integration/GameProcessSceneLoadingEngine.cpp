#include "GameProcessSceneLoadingEngine.h"
#include "GameProcessBinaryDumpResources.h"
#include "GameProcessStreamingEnvironment.h"
#include "GameProcessPhysicalObjects.h"
#include "GameSceneFlareServices.h"
#include <stdexcept>
#include <string>

namespace lrc::game {
namespace {
[[noreturn]] void NotOnMoscowPath(const char* name,const char* address) {
    throw std::logic_error(std::string("Scene loading endpoint ")+name+" ("+address+
        ") is not restored: the original never calls it while loading the Moscow streaming scene");
}
}

GameProcessSceneLoadingEngine::GameProcessSceneLoadingEngine(GameProcessBinaryDumpResources& dumps,
    GameProcessStreamingEnvironmentData& data,GameProcessStreamingEnvironment& environment,
    GameProcessPhysicalObjects& objects,float& farPlane,std::int32_t& lensFlareCount,
    void*& lensFlareRenderer) noexcept
    :dumps_(dumps),environmentData_(data),environment_(environment),objects_(objects),
     farPlane_(farPlane),lensFlareCount_(lensFlareCount),lensFlareRenderer_(lensFlareRenderer) {}

void* GameProcessSceneLoadingEngine::LoadBinaryDump(const char*,GameApplicationBinaryDumpListener&,
    std::int32_t,NativeProcessSceneLoadingJob*) {
    NotOnMoscowPath("LoadBinaryDump(single dump listener)","006bcebc via 0042f569");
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
void GameProcessSceneLoadingEngine::ConstructDiagnosticEffects(void*,foundation::DataBlock&) {
    NotOnMoscowPath("ConstructDiagnosticEffects","006a8094");
}
void GameProcessSceneLoadingEngine::RegisterBuiltinEffects() {NotOnMoscowPath("RegisterBuiltinEffects","0068b948 at scene load");}
void GameProcessSceneLoadingEngine::LoadEffectPlugins(resources::EffectPrototypeRegistry&,const char*) {
    NotOnMoscowPath("LoadEffectPlugins","00584094");
}
void GameProcessSceneLoadingEngine::BindEffectPlugins(resources::EffectPrototypeRegistry&,physics::CollisionFxInterface&) {
    NotOnMoscowPath("BindEffectPlugins","00584904");
}
std::int32_t GameProcessSceneLoadingEngine::LoadSceneFile(streaming::SceneRegistry&,const char*,std::int32_t) {
    NotOnMoscowPath("LoadSceneFile","006a64a4");
}
void GameProcessSceneLoadingEngine::SetFarClip(float value) {farPlane_=value;} //0067e4f0: MOV [0092cfec],arg
void GameProcessSceneLoadingEngine::ConstructSky(void*) {NotOnMoscowPath("ConstructSky","0065c884 outside the dump loader");}
void GameProcessSceneLoadingEngine::LoadSky(void*,const char*,std::uint32_t,std::int32_t) {NotOnMoscowPath("LoadSky","0065d060");}
void GameProcessSceneLoadingEngine::ConfigureSceneEnvironment(const foundation::IniSection& section) {
    ConfigureGameSceneFlares(&section); //006a1544; the original never reaches it on Moscow
}
void GameProcessSceneLoadingEngine::LoadSunFlareTextures(const char*,std::uint32_t) {NotOnMoscowPath("LoadSunFlareTextures","006a76d8");}
void GameProcessSceneLoadingEngine::ConfigureSceneTransparency(streaming::StreamingScene*,const foundation::IniSection&) {
    NotOnMoscowPath("ConfigureSceneTransparency","00664210");
}
void GameProcessSceneLoadingEngine::LoadVisibilityClipMeshes(foundation::IniReader& reader) { //006c4394
    reader.SelectSection("visclipmesh");
    visibilityClipUse_=reader.GetBool("visclipmesh_use",true)?1:0; //0092d2b4
    if(!visibilityClipUse_) return; //original returns 0 right here
    visibilityClipEnable_=reader.GetBool("visclipmesh_enable",false)?1:0; //009a1864
    visibilityClipZTest_=reader.GetBool("visclipmesh_ztest",true)?1:0; //0092d2a8
    throw std::logic_error("visclipmesh_use=true is not restored: 006c44c4..006c453c creates the 0x60-byte "
        "dynamic driver buffer and the 8-byte clip object (vtable 009fd458)");
}
void GameProcessSceneLoadingEngine::ReleaseVisibilityClipMeshes() { //006c456c
    if(!visibilityClipUse_) return; //the object cell 009a1870 is only set on the use path
}
void GameProcessSceneLoadingEngine::SelectSunFlarePass(std::uint32_t value) {sunFlarePass_=value;} //006a7158
void GameProcessSceneLoadingEngine::ReleaseResourceCache() {ClearGameSceneFlares();} //006a088c
void GameProcessSceneLoadingEngine::ShutdownSceneResources() { //006a69a0
    if(lensFlareCount_!=0||lensFlareRenderer_)
        throw std::logic_error("Populated lens flare resources need the unrestored per-flare destructors of 006a69a0");
    //Empty table, null storage and null renderer: the native body only writes
    //zeros into cells that are already zero.
}
void GameProcessSceneLoadingEngine::InitializeSectorTree(NativeGameSectorTree&) {NotOnMoscowPath("InitializeSectorTree","006d72d4");}
std::int32_t GameProcessSceneLoadingEngine::LoadSectorTree(const char*,NativeGameSectorTree&,std::uint32_t,std::uint32_t) {
    NotOnMoscowPath("LoadSectorTree","006d6634");
}
void GameProcessSceneLoadingEngine::UpdateSectorTree(NativeGameSectorNode*) {NotOnMoscowPath("UpdateSectorTree","006d6f88");}
NativeGameSectorNode* GameProcessSceneLoadingEngine::FindSectorNode(NativeGameSectorNode*,const char*) {
    NotOnMoscowPath("FindSectorNode","006d71e8");
}
void GameProcessSceneLoadingEngine::DestroySectorTree(NativeGameSectorTree&) {NotOnMoscowPath("DestroySectorTree","006d7308");}
void* GameProcessSceneLoadingEngine::BuildSectors(NativeGameSectorGeometry&) {NotOnMoscowPath("BuildSectors","006ac0ac");}
void GameProcessSceneLoadingEngine::DestroySectors(void*) {NotOnMoscowPath("DestroySectors","sector object virtual +00");}
std::uint32_t GameProcessSceneLoadingEngine::LoadObjectPlacements(foundation::ByteInput&) {
    NotOnMoscowPath("LoadObjectPlacements","0069a360");
}
void GameProcessSceneLoadingEngine::LoadFlareResources(foundation::ByteInput&,const NativeSceneFlareTextureMap&) {
    NotOnMoscowPath("LoadFlareResources","006a7160");
}
std::uint32_t GameProcessSceneLoadingEngine::LoadDefinitions(foundation::DataBlock&,foundation::ByteInput&,const char*) {
    NotOnMoscowPath("LoadDefinitions","00682960 listener route");
}
//Spectator placement factory 00930720, table 009bf9b4: release 00453994 (RET), query 004267dc,
//applyNamed 0049627c, queueRegistered 004010c4 (RET 4). 004267dc compares the type with
//"animChar" and returns 0 for every other type (004269ee: XOR EAX,EAX; RET 0C); building the
//0x28-byte spectator class for "animChar" is not restored. The installed game has no
//resources/Spectators directory, so no class ever reaches that branch.
namespace {
void __fastcall SpectatorFactoryRelease(NativePlacementObjectFactory*,void*) {}
NativePlacementObjectClass* __fastcall SpectatorFactoryQuery(NativePlacementObjectFactory*,void*,
    const char* type,const char*,const foundation::IniSection*) {
    if(std::strcmp(type,"animChar")!=0) return nullptr;
    throw std::logic_error("Spectator animChar class construction (004267dc) is not restored");
}
std::uint32_t __fastcall SpectatorFactoryApplyNamed(NativePlacementObjectFactory*,void*,const char*,std::uintptr_t) {
    throw std::logic_error("Spectator factory applyNamed (0049627c) is not restored");
}
void __fastcall SpectatorFactoryQueue(NativePlacementObjectFactory*,void*,std::uint32_t) {}
const NativePlacementObjectFactoryMethods spectatorFactoryMethods{
    reinterpret_cast<decltype(NativePlacementObjectFactoryMethods::release)>(&SpectatorFactoryRelease),
    reinterpret_cast<decltype(NativePlacementObjectFactoryMethods::query)>(&SpectatorFactoryQuery),
    reinterpret_cast<decltype(NativePlacementObjectFactoryMethods::applyNamed)>(&SpectatorFactoryApplyNamed),
    reinterpret_cast<decltype(NativePlacementObjectFactoryMethods::queueRegistered)>(&SpectatorFactoryQueue)};
NativePlacementObjectFactory spectatorFactory{&spectatorFactoryMethods}; //00930720
}
void GameProcessSceneLoadingEngine::RegisterSpectatorObjectFactory() { //00699ba0 via 004273f0
    objects_.RegisterFactory(&spectatorFactory);
}
void GameProcessSceneLoadingEngine::AddPlacementClass(foundation::IniReader& reader) {objects_.AddClasses(reader);} //00699c58
void GameProcessSceneLoadingEngine::LoadPlacements(const char*,bool,std::int32_t) {NotOnMoscowPath("LoadPlacements","00699e58");}
void GameProcessSceneLoadingEngine::LoadRawPlacement(const foundation::IniSection&,const NativeScoreVector&,
    std::uint32_t,std::int32_t) {NotOnMoscowPath("LoadRawPlacement","0069a28c");}

struct GameUnavailableEffectOwners::Impl {
    class TextureHost final:public resources::ResourceTextureHost {
        [[noreturn]] static void Fail() {
            throw std::logic_error("Effect resource factories need the texture codec, which is not composed");
        }
    public:
        resources::RawTexture DecodeTexture(resources::ResourcePackInput&,std::int32_t,std::int32_t,
            std::uint32_t,std::int32_t,std::int32_t,std::int32_t) override {Fail();}
        void DestroyTexture(resources::RawTexture) override {Fail();}
        resources::ManagedTextureId RegisterTexture(const char*,resources::RawTexture) override {Fail();}
        std::int32_t ReferenceCount(resources::ManagedTextureId) override {Fail();}
        resources::RawTexture GetTexture(resources::ManagedTextureId,std::int32_t) override {Fail();}
        void UnregisterTexture(resources::ManagedTextureId) override {Fail();}
    };
    class FxHost final:public physics::CollisionFxRenderHost {
        [[noreturn]] static void Fail() {
            throw std::logic_error("Collision FX interface needs the dynamic buffer host, which is not composed");
        }
    public:
        physics::CollisionFxBuffer CreateBuffer(const physics::CollisionFxChannel*,int,int,int) override {Fail();}
        void DestroyBuffer(physics::CollisionFxBuffer) override {Fail();}
        int FindShaderVariable(const char*) override {Fail();}
        void PrepareShader(int,const char*,const physics::CollisionFxChannel*,int,const char*) override {Fail();}
        void ReleaseShader(int) override {Fail();}
    };
    explicit Impl(resources::GameResources& resources):factories(resources,textures),effects(fx) {}
    TextureHost textures;
    FxHost fx;
    resources::DefaultResourceFactories factories;
    physics::CollisionFxInterface effects;
};
GameUnavailableEffectOwners::GameUnavailableEffectOwners(resources::GameResources& resources)
    :impl_(std::make_unique<Impl>(resources)) {}
GameUnavailableEffectOwners::~GameUnavailableEffectOwners()=default;
resources::DefaultResourceFactories& GameUnavailableEffectOwners::Factories() noexcept {return impl_->factories;}
physics::CollisionFxInterface& GameUnavailableEffectOwners::CollisionEffects() noexcept {return impl_->effects;}
}
