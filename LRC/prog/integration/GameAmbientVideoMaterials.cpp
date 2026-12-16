#include "GameAmbientVideoMaterials.h"
#include "GameShopLua.h"
extern "C" {
#include "ScriptSys/vendor/lua-5.0.2/include/lua.h"
}
#include "GameActorEngine.h"
#include "GameOggVideo.h"
#include "GameApplicationWorld.h"
#include "GameShaderSceneGeometry.h"
#include "game/GameTrackStorage.h"
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
GameAmbientVideoMaterialServices* activeAmbientMaterials;
const float nativeZero = 0.0f; //008f95a0
bool subtractTimer(float& timer, float deltaTime) {
    auto* storedTimer = &timer;
    std::uint8_t expired;
    //0040fc36 compares the extended subtraction after FST. Its JNC branch
    //also follows the original CF result for unordered input.
    __asm {
        mov edx, storedTimer
        fld dword ptr [edx]
        fsub dword ptr [deltaTime]
        fst dword ptr [edx]
        fcomp dword ptr [nativeZero]
        fnstsw ax
        sahf
        setb expired
    }
    return expired != 0;
}
void setMaterialTexture(GameAmbientVideoMaterialState& state, std::int32_t textureId) {
    for (std::int32_t i = 0; i < state.materials.count; ++i) {
        auto* material = state.materials.entries[i];
        material->methods->setTexture(material, state.playback.shaderTextureSlot, textureId);
    }
}
std::int32_t findTextureSlot(dagor_native::shaders::ShaderNameRegistry& names,const char* name) { //00646b18
    auto* entries=reinterpret_cast<dagor_native::shaders::ShaderGlobalText*>(names.storage.data);
    const auto count=names.storage.count;
    for (std::int32_t index=0;index<count;++index) {
        const auto& text=entries[index].storage;
        const char* current=text.data && text.count>0 ? reinterpret_cast<const char*>(text.data) : "";
        if (!std::strcmp(current,name)) return index;
    }
    return -1;
}
}
GameAmbientVideoMaterialServices::~GameAmbientVideoMaterialServices() { Deactivate(); }
void GameAmbientVideoMaterialServices::Activate() {
    if (activeAmbientMaterials && activeAmbientMaterials != this)
        throw std::logic_error("GameAmbientVideoMaterialServices already active");
    activeAmbientMaterials = this;
}
void GameAmbientVideoMaterialServices::Deactivate() noexcept {
    if (activeAmbientMaterials == this) activeAmbientMaterials = nullptr;
}
GameAmbientVideoMaterialServices& GameAmbientVideoMaterialServices::Required() {
    if (!activeAmbientMaterials) throw std::logic_error("GameAmbientVideoMaterialServices not active");
    return *activeAmbientMaterials;
}
void CollectGameAmbientVideoMaterials() { //004102c8
    auto& state=GameAmbientVideoMaterialServices::Required().state;
    auto& world=GameApplicationWorldServices::Required();
    //0043572c snapshots only the existing scene array and its count.
    auto* scenes=world.state.scenes.Scenes().data();
    const auto sceneCount=static_cast<std::int32_t>(world.state.scenes.Scenes().size());
    for (std::int32_t sceneIndex=0;sceneIndex<sceneCount;++sceneIndex) {
        auto& scene=world.engine.ShaderScene(*scenes[sceneIndex]);
        auto objectCount=scene.objects.count;
        for (std::int32_t objectIndex=0;objectIndex<objectCount;++objectIndex) {
            auto* mesh=world.engine.ShaderScene(*scenes[sceneIndex]).objects.entries[objectIndex].mesh;
            if (mesh->opaque.count>0) {
                for (std::int32_t part=0;part<mesh->opaque.count;++part) {
                    bool selected=false;
                    {
                        struct ShaderNameLifetime {
                            NativeScoreString name;
                            bool constructed=false;
                            ~ShaderNameLifetime() { if (constructed) track_storage::Release(name); }
                        } temporary;
                        auto* material=mesh->opaque.entries[part].material; //native mesh part+04
                        if (material) {
                            material->methods->shaderClassName(material,&temporary.name);
                            temporary.constructed=true;
                            selected=std::strcmp(track_storage::Text(temporary.name),"trivial")==0; //009bd5e0
                        }
                    } //the returned owning String is destroyed before reloading the material
                    if (!selected) continue;
                    auto* material=mesh->opaque.entries[part].material;
                    if (material) AddActorReference(reinterpret_cast<NativeActorReferenceObject*>(material));
                    struct MaterialReference {
                        NativeGarageShaderMaterial* value;
                        ~MaterialReference() {
                            if (value) ReleaseActorReference(reinterpret_cast<NativeActorReferenceObject*>(value));
                        }
                    } held{material};
                    auto duplicate=false;
                    const auto materialCount=state.materials.count;
                    for (std::int32_t index=0;index<materialCount;++index)
                        if (state.materials.entries[index]==material) { duplicate=true; break; }
                    if (!duplicate) {
                        const auto appended=state.materials.append(material);
                        if (appended>=0) {
                            auto* inserted=state.materials.entries[appended];
                            if (inserted) AddActorReference(reinterpret_cast<NativeActorReferenceObject*>(inserted));
                        }
                    }
                }
                //The native only reloads the scene's object count after its material loop.
                objectCount=world.engine.ShaderScene(*scenes[sceneIndex]).objects.count;
            }
        }
    }
}
void InitializeGameAmbientVideoMaterials() { //00410104
    auto& services=GameAmbientVideoMaterialServices::Required();
    auto& state=services.state;
    foundation::DataBlock configuration;
    LoadGameDataBlockFile(configuration,"resources/game/screenvideo.blk"); //009bd5e8,actual owning block
    const auto* image=configuration.GetStr("image",nullptr);
    const auto* movie=configuration.GetStr("movie",nullptr);
    if (!image || !movie) return;
    CollectGameAmbientVideoMaterials();
    if (state.materials.count==0) return;
    auto& playback=state.playback;
    std::memset(&playback,0,sizeof(playback)); //native clears all eight words before codec creation
    playback.video=CreateGameOggVideo(movie);
    if (auto* video=playback.video) video->methods->setAutoRewind(video,0);
    playback.interval=configuration.GetReal("stillImageMaxTime",3.0f); //009bd618
    playback.shaderTextureSlot=findTextureSlot(services.names,"tex"); //009bd62c,lookup rather than interning
    playback.heldTextureId=resources::RegisterManagedTextureName(services.textures,image); //0068df9c
    resources::AcquireManagedTexture(services.textures,playback.heldTextureId,0); //0068e138,result deliberately ignored
    const auto heldTexture=playback.heldTextureId;
    for (std::int32_t index=0;index<state.materials.count;++index) {
        auto* material=state.materials.entries[index];
        material->methods->setTexture(material,playback.shaderTextureSlot,heldTexture);
    }
    playback.waiting=1;
    playback.playing=0;
    std::memcpy(&playback.elapsed,&playback.interval,4);
    playback.enabled=1;
}
void __stdcall AdvanceGameAmbientVideoMaterials(float deltaTime) { //0040fbf8
    auto& state = GameAmbientVideoMaterialServices::Required().state;
    auto& playback = state.playback;
    if (!playback.enabled || !playback.video || playback.suppressed) return;
    if (playback.waiting) {
        if (!subtractTimer(playback.elapsed, deltaTime)) return;
        auto* video = playback.video;
        video->methods->start(video, 100);
        video = playback.video;
        std::int32_t unusedTextureId;
        playback.currentTexture = video->methods->frame(video, &unusedTextureId);
        if (!playback.currentTexture) return;
        setMaterialTexture(state, playback.heldTextureId);
        std::memcpy(&playback.elapsed, &playback.interval, sizeof(float));
        playback.waiting = 0;
        playback.playing = 1;
    } else if (playback.playing) {
        auto* video = playback.video;
        if (!video->methods->isFinished(video)) {
            video = playback.video;
            std::int32_t textureId;
            auto* texture = video->methods->frame(video, &textureId);
            if (!texture || texture == playback.currentTexture) return;
            setMaterialTexture(state, textureId);
            playback.currentTexture = texture;
        } else {
            video = playback.video;
            video->methods->rewind(video);
            video = playback.video;
            video->methods->stop(video, 1);
            setMaterialTexture(state, playback.heldTextureId);
            playback.waiting = 1;
            playback.playing = 0;
            std::memcpy(&playback.elapsed, &playback.interval, sizeof(float));
        }
    }
}
int GameShopLua::shop_forceScreenPicture(lua_State* lua) { // 00529778, 0040fde4
    auto& state = GameAmbientVideoMaterialServices::Required().state;
    auto& video = state.playback;
    if (!video.enabled) return 0;
    const bool hold = lua_toboolean(lua, 1) != 0;
    if (hold) {
        setMaterialTexture(state, video.heldTextureId);
        video.elapsed = video.interval;
        video.waiting = 1;
        video.playing = 0;
        if (video.video) video.video->methods->stop(video.video, 1);
    }
    video.suppressed = hold;
    return 0;
}

void ShutdownGameAmbientVideoMaterials() { //0040fe78
    auto& services = GameAmbientVideoMaterialServices::Required();
    auto& state = services.state;
    auto& playback = state.playback;
    if (!playback.enabled) return;
    setMaterialTexture(state, -1);
    if (playback.heldTextureId != -1)
        services.textures.Release(playback.heldTextureId, 0); //0068e150, ECX/EDX unused
    for (std::int32_t i = 0; i < state.materials.count; ++i) {
        auto* previous = state.materials.entries[i];
        state.materials.entries[i] = nullptr;
        if (previous)
            ReleaseActorReference(reinterpret_cast<NativeActorReferenceObject*>(previous)); //same DObject00688104
    }
    state.materials.release(); //captured0093022c allocator survives clear
    auto* video = playback.video;
    video->methods->release(video); //the native enabled branch requires this pointer
    std::memset(&playback, 0, sizeof(playback));
    playback.heldTextureId = -1;
    playback.shaderTextureSlot = -1;
    playback.enabled = 0;
}
}
