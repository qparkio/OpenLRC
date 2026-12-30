#include "projector.h"
#include "Shaders/DynamicShaderOwner.h"
#include <stdexcept>

namespace lrc::game {
namespace {
GameProjectorServices* activeProjector;
auto& projector() {
    return GameProjectorServices::Required().scene.state.projector;
}
} // namespace
GameProjectorServices::GameProjectorServices(GameVehicleSceneServices& scene, NativeGameCamera& camera,
                                             GameFoundationBridge& foundation, GameIniFiles& files,
                                             resources::ManagedTextureManager& textures,
                                             dagor_native::shaders::ShaderNameRegistry& names,
                                             dagor_native::shaders::ShaderGlobalRuntime& shaders) noexcept
    : scene(scene), camera(camera), foundation(foundation), files(files), textures(textures), names(names),
      shaders(shaders) {}
GameProjectorServices::~GameProjectorServices() {
    Deactivate();
}
void GameProjectorServices::Activate() {
    if (activeProjector && activeProjector != this)
        throw std::logic_error("Another native projector/Lighting2D adapter is active");
    activeProjector = this;
}
void GameProjectorServices::Deactivate() noexcept {
    if (activeProjector == this) activeProjector = nullptr;
}
GameProjectorServices& GameProjectorServices::Required() {
    if (!activeProjector) throw std::logic_error("Canonical vehicle scene/projector adapter required");
    return *activeProjector;
}
void InitializeGameVehicleProjector() {
    auto& host = GameProjectorServices::Required();
    auto& s = host.scene.state;
    foundation::IniReader ini;
    ini.LoadFileAndSelect("resources/game/fx.cfg", "projector", host.files);
    const auto name = [&](const char* key) {
        return dagor_native::shaders::FindMaterialShaderName(host.names, key);
    };
    auto& ids = s.projectorTextureIds;
    ids[0] = name("projector_texture");
    ids[1] = resources::RegisterManagedTextureName(host.textures, ini.GetString("tex", nullptr));
    ids[2] = name("projector_power");
    ids[3] = resources::RegisterManagedTextureName(host.textures, ini.GetString("power_tex", nullptr));
    auto& vars = s.projectorShaderIds;
    vars[0] = name("projector_x");
    vars[1] = name("projector_y");
    vars[2] = name("projector_z");
    s.projectorFlagShaderId = name("projector_type");
    vars[3] = name("projector_k");
    vars[5] = name("projector_fade");
    vars[4] = name("projector_pos");
    dagor_native::shaders::SetShaderGlobalTexture(host.shaders, ids[0], ids[1]);
    dagor_native::shaders::SetShaderGlobalTexture(host.shaders, ids[2], ids[3]);
    const NativeScoreTransform pose{{1, 0, 0, 0, 1, 0, 0, 0, 1, 515, -6.5f, 500}};
    SetupGameVehicleProjector(&pose, nullptr, 0.7f, 0.7f, 7, 10, 200);
}
void ReleaseGameVehicleProjector() {
    auto& host = GameProjectorServices::Required();
    auto& ids = host.scene.state.projectorTextureIds;
    for (int i : {0, 2}) {
        ids[i + 1] = -1;
        dagor_native::shaders::SetShaderGlobalTexture(host.shaders, ids[i], -1);
        ids[i] = -1;
    }
    host.scene.SetShaderInteger(host.scene.state.projectorFlagShaderId, 0);
}
void __fastcall SetGameVehicleProjectorEnabled(std::uint8_t enabled) {
    projector().enabled = enabled;
}
std::uint8_t GameVehicleProjectorEnabled() {
    return projector().enabled;
}
void __fastcall SelectGameVehicleProjector(NativeScoreVehicle* car) {
    projector().selectedVehicle = car;
}
std::uint32_t __fastcall IsSelectedGameVehicleProjector(NativeScoreVehicle* car) {
    return car == projector().selectedVehicle;
}
} // namespace lrc::game
