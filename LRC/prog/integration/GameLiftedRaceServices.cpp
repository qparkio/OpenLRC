#include "GameFoundationBridge.h"
#include "GameProcessPhysicalControls.h"
#include "GameProcessPhysicalSceneActivation.h"
#include "GameFlyScene.h"
#include "GameGuiRenderer.h"
#include "GameProcessGui.h"
#include "GameProcessGuiDrawing.h"
#include "GameGuiSimpleFontInput.h"
#include "GameGuiConsole.h"
#include "game/ScoreGameplayContext.h"
#include "game/GameVehicleDamageOwners.h"
#include "game/GameVehicleFactoryLoaders.h"
#include "game/GameVehicleFlareRenderer.h"
#include "game/GameLegacyMaterialTextures.h"
#include "game/GameVehicleParameterBindings.h"
#include "game/GamePlayerCar.h"
#include "game/GameGarageVisualServices.h"
#include "gui/GameMenuController.h"

//0048FE68 receives the native scene in ECX. The restored owner keeps native
//storage and composes the canonical INI, input, camera and score services.
extern "C" void __fastcall lrcPhysicalSceneActivate(lrc::game::NativePhysicalSceneStorage* scene, void*) {
    if (scene != &lrc::game::GameProcessPhysicalControls::Required().SceneStorage())
        throw std::logic_error("PhysicalScene activation received a different native scene");
    lrc::game::GameProcessPhysicalSceneActivation::Required().ActivateSceneBody();
}

//004D23D0 ignores ECX and reloads every section of the score configuration.
//Member section loaders require a real ScoreParameters instance, not the
//native caller's stack INI identity in the this register.
extern "C" void __cdecl lrcRaceLoadScoreParameters() {
    lrc::game::GameFoundationBridge::Required().LoadScoreParameters(
        lrc::game::ScoreGameplayContext::Required().parameters);
}

extern "C" void __fastcall lrcRandomizeGarageUpgrades(NativeGarageUpgrades* upgrades,
    void*, NativeScoreEquipment* model, float probability) {
    lrc::game::RandomizeGarageUpgrades(*upgrades, *model, probability);
}

//0045f510: both native race rebuilds and typed garage callers must use the
//same recovered projector and process texture leases.
extern "C" bool __fastcall lrcApplyGarageVinyls(NativeGarageVinylHolder* holder) {
    return lrc::game::GameGarageVisualServices::Required().ApplyVinyls(*holder);
}

//00439cac must release the same managed records loaded by VinylTexture.
//The native manager at009b2618 is not the semantic GameProcessMovies owner.
extern "C" void __fastcall lrcUnloadGarageVinylTextures(NativeGarageVinylRegistry* registry) {
    lrc::game::GameGarageVisualServices::Required().UnloadVinylTextures(*registry);
}

// The damage profile at native +28 contains the semantic Engine DataBlock.
// Construction and virtual destruction must use the same owner and layout.
extern "C" VehicleScoreDamage* __fastcall lrcDamageConstruct(
    VehicleScoreDamage* storage, void*, std::uint32_t deformEnabled,
    NativeScoreModifierOwner* vehicle) {
    return lrc::game::ConstructVehicleScoreDamage(storage, deformEnabled, vehicle);
}
extern "C" void __fastcall lrcDamageDestroy(VehicleScoreDamage* storage,
    void*, std::uint32_t flags) {
    lrc::game::DestroyVehicleScoreDamage(storage, flags);
}
extern "C" std::uint32_t __fastcall lrcDamageEnable(VehicleScoreDamage* storage,
    void*, std::uint32_t value) {
    storage->deformEnabled = value;
    return value;
}

// These recovered loaders replace direct native DataBlock field reads with
// ParamCount/BlockCount calls. The unadapted original body reads std::vector
// addresses as counts when it receives the semantic Engine document.
extern "C" void __fastcall lrcFactoryLoadSegments(NativePhysicalFactoryCar* car,
    void*, const lrc::foundation::DataBlock* document) {
    lrc::game::LoadPhysicalFactorySegments(car, *document);
}
extern "C" void __fastcall lrcFactoryLoadWheels(NativePhysicalFactoryCar* car,
    void*, const lrc::foundation::DataBlock* document) {
    lrc::game::LoadPhysicalFactoryWheels(car, *document);
}
extern "C" void __fastcall lrcFactoryLoadBodyLinks(NativePhysicalFactoryCar* car,
    void*, const lrc::foundation::DataBlock* segments, const lrc::foundation::DataBlock* wheels) {
    lrc::game::LoadPhysicalFactoryHelperBodyLinks(car, *segments, *wheels);
}
extern "C" void __fastcall lrcFactoryPrepare(NativePhysicalFactoryCar* car) {
    lrc::game::PreparePhysicalFactoryCar(car);
}
extern "C" lrc::game::NativePhysicalFactoryFlare* __fastcall lrcFactoryFlareConstruct(
    lrc::game::NativePhysicalFactoryFlare* storage, void*, NativeDriverTransformOwner* helper,
    const lrc::foundation::DataBlock* document) {
    return lrc::game::ConstructPhysicalFactoryFlare(storage, helper, *document);
}
extern "C" std::int32_t __fastcall lrcLegacyMaterialName(const char* name) {
    return lrc::game::LegacyMaterialTextureId(name);
}
extern "C" void __fastcall lrcFactoryBindParameters(NativeScoreVehicle* car) {
    lrc::game::BindPhysicalVehicleParameters(car);
}
extern "C" void __fastcall lrcLoadGameMenu(const char* filename) {
    lrc::game::LoadGameMenu(filename);
}

//0067D06C is a zero-argument getter. The semantic GetConsoleDisplay takes
//a state reference and cannot be directly called by the native frame body.
extern "C" void* __cdecl lrcGetNativeConsoleDisplay() {
    auto& state=lrc::game::GameFlySceneServices::Required().console.display;
    if(!lrc::console::GetConsoleDisplay(state))return nullptr;
    //The observed singleton prefix keeps PE identity tokens. Native race
    //callers need real thiscall slots; use the same owner's explicit ABI view.
    return lrc::game::GameGuiConsoleServices::Required().RuntimeDisplay(lrc::console::GetConsoleDisplay(state));
}

//Small native GUI leaves must use the renderer/font state that draws the HUD.
extern "C" std::uint8_t __cdecl lrcGuiDrawingActive(){
    return lrc::gui::GetGuiRendererActive(lrc::game::GameProcessGui::Required().Drawing().Parameters());
}
extern "C" lrc::gui::GuiTextRectangle* __cdecl lrcGuiClipRectangle(){
    return &lrc::gui::GetGuiClipRectangle(lrc::game::GameProcessGui::Required().Drawing().Parameters());
}
extern "C" void __cdecl lrcGuiUpdateBlend(){
    lrc::gui::UpdateGuiBlendMode(lrc::game::GameProcessGui::Required().Drawing().DrawGlobals());
}
extern "C" void __fastcall lrcGuiSetBlend(std::uint32_t value){
    lrc::gui::SetGuiBlendMode(lrc::game::GameProcessGui::Required().Drawing().DrawGlobals(),value);
}
extern "C" void __fastcall lrcGuiBegin(std::int32_t width,std::int32_t height){
    lrc::game::GameProcessGui::Required().Drawing().Begin(width,height);
}
extern "C" void __cdecl lrcGuiEnd(){lrc::game::GameProcessGui::Required().Drawing().End();}
extern "C" void __fastcall lrcGuiColor(const std::uint32_t* color){
    lrc::gui::SetGuiDrawColor(lrc::game::GameProcessGui::Required().Drawing().DrawGlobals(),*color);
}
extern "C" void __fastcall lrcGuiCursor(const lrc::gui::GuiTextPoint* point){
    lrc::gui::SetGuiTextCursor(lrc::game::GameProcessGui::Required().Drawing().TextDrawing().cursor,*point);
}
extern "C" lrc::gui::GuiTextRectangle* __fastcall lrcGuiMeasure(const char* text,std::int32_t length){
    return &lrc::gui::MeasureGuiText(lrc::game::GameGuiSimpleFontInputServices::Required().drawing.measurement,text,length);
}
