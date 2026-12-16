#include "GameProcessVehicleLighting.h"
#include "GameProcessFoundation.h"
#include "GameProcessShaderLibrary.h"
#include "game/GameVehicleFactoryVisual.h"
#include "projector.h"
#include <stdexcept>

namespace lrc::game {
struct GameProcessVehicleLighting::State {
    //0067AE9C's one mutable native affine identity009787C8. The explicit
    //48-byte POD view borrows the actual MathTables storage, not a semantic
    //C++ object/vtable and not the distinct64-byte identity009786E0.
    NativeScoreTransform& identity;
    NativeVehicleProjectorState projector{}; //00930600..67, PE BSS
    std::int32_t shaderIds[6]{-1,-1,-1,-1,-1,-1}; //0092A608..1C, PE .data
    NativeVehicleSceneLightmap* lightmap=nullptr; //009306A0, PE BSS
    std::uint8_t interpolate=0; //009306A4, PE BSS; console l2d toggles this
    NativeVehicleProjectorRenderer renderer{}; //00930678..83, CRT00420B64
    std::int32_t textureIds[4]{}; //00930668..77, CRT writes four-1
    std::int32_t flagShaderId=-1; //0092A604, PE .data
    std::uint32_t& parameterClass; //borrow actual visual CRT0041E721
    GameVehicleSceneServices scene;
    GameProjectorServices lighting;
    bool active=false,rendererInitialized=false;

    State(GameProcessFoundation& foundation,ScoreReplayServices& replay,
        NativeGameCamera& camera,GameProcessShaderLibrary& shaders,
        resources::ManagedTextureManager& textures,std::uint32_t& visualClass)
        :identity(*reinterpret_cast<NativeScoreTransform*>(const_cast<float*>(
            foundation.MathTables().IdentityAffine().data()))),
         parameterClass(visualClass),
         scene({identity,projector,shaderIds,lightmap,interpolate,renderer,
                textureIds,flagShaderId,parameterClass},shaders.Globals(),replay),
         lighting(scene,camera,foundation.Bridge(),foundation.IniFiles(),textures,
             shaders.Names(),shaders.Globals()) {}
};

GameProcessVehicleLighting::GameProcessVehicleLighting(GameProcessFoundation& foundation,
    ScoreReplayServices& replay,NativeGameCamera& camera,GameProcessShaderLibrary& shaders,
    resources::ManagedTextureManager& textures,std::uint32_t& visualClass)
    :state_(std::make_unique<State>(foundation,replay,camera,shaders,textures,visualClass)) {}
GameProcessVehicleLighting::~GameProcessVehicleLighting(){Shutdown();}
void GameProcessVehicleLighting::Activate(){
    if(state_->active)return;
    if(state_->parameterClass!=0x44594e50u)
        throw std::logic_error("Vehicle Lighting2D requires canonical visual class00930570 initialized by0041E721");
    state_->scene.Activate();
    try {
        state_->lighting.Activate();
        if(!state_->rendererInitialized){
            InitializeVehicleProjectorRenderer();
            state_->rendererInitialized=true;
        }
    } catch(...){state_->lighting.Deactivate();state_->scene.Deactivate();throw;}
    state_->active=true;
}
bool GameProcessVehicleLighting::Active()const noexcept{return state_->active;}
GameVehicleSceneServices& GameProcessVehicleLighting::Scene()noexcept{return state_->scene;}
GameProjectorServices& GameProcessVehicleLighting::Projector()noexcept{return state_->lighting;}
NativeVehicleSceneLightmap* GameProcessVehicleLighting::Grid()const noexcept{return state_->lightmap;}
std::uint8_t& GameProcessVehicleLighting::InterpolateLighting()noexcept{return state_->interpolate;}
void GameProcessVehicleLighting::LoadBlock(foundation::ByteInput& input){
    if(!state_->active)throw std::logic_error("Native vehicle Lighting2D owner is not active");
    LoadGameLighting2DBlock(input);
}
std::uint32_t GameProcessVehicleLighting::Query(const NativeScoreVector& position,
    NativeVehicleSceneLightOutput& output){
    if(!state_->active)throw std::logic_error("Native vehicle Lighting2D owner is not active");
    return QueryVehicleSceneLighting(&position,&output);
}
void GameProcessVehicleLighting::Clear(){
    if(!state_->active){
        if(state_->lightmap)throw std::logic_error("Cannot clear Lighting2D after its native adapters were unbound");
        return;
    }
    ClearGameLighting2D();
}
void GameProcessVehicleLighting::Shutdown(){
    if(!state_->active)return;
    ClearGameLighting2D();
    state_->lighting.Deactivate();
    state_->scene.Deactivate();
    state_->active=false;
}
}
