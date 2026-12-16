#include "GameShopLua.h"
#include "GameGarageTextureCapture.h"
#include "GameGuiPictureCatalog.h"
#include "game/GamePlayerCar.h"
#include "game/GameRendererRoutines.h"
#include "ScriptSys/LuaMathValues.h"
#include <cmath>
extern "C" {
#include "ScriptSys/vendor/lua-5.0.2/include/lua.h"
}

namespace lrc::game {
namespace {
namespace dx = dagor_native::dx9;

struct Preview {
    dx::Texture2DRecord* texture = nullptr;
    int picture = -1;
};
Preview preview;

// Restore the caller's target and transforms on all exits, including failures
// in the material or vehicle render passes.
struct CaptureState {
    dx::InitializingDriver* driver;
    const dx::DriverMethods& api;
    dx::SavedRenderTarget target{};
    dx::MatrixTransform view{}, world{};
    float scaleX{}, scaleY{}, nearPlane{}, farPlane{};
    explicit CaptureState(dx::InitializingDriver* d) : driver(d), api(dx::Methods(*d)) {
        api.SaveRenderTarget(d, &target);
        api.GetMatrixTransform(d, 2, &view);
        api.GetMatrixTransform(d, 0x100, &world);
        api.GetPerspective(d, &scaleX, &scaleY, &nearPlane, &farPlane);
    }
    ~CaptureState() {
        api.SetMatrixTransform(driver, 2, &view);
        api.SetMatrixTransform(driver, 0x100, &world);
        api.ApplySavedRenderTarget(driver, &target);
        api.SetPerspective(driver, scaleX, scaleY, nearPlane, farPlane);
    }
};

NativeScoreVector toWorld(const NativeScoreTransform& car, dagor::script::PropertyVector v) {
    const auto& m = car.columns;
    return {m[0]*v.x + m[3]*v.y + m[6]*v.z + m[9],
            m[1]*v.x + m[4]*v.y + m[7]*v.z + m[10],
            m[2]*v.x + m[5]*v.y + m[8]*v.z + m[11]};
}

bool cameraView(const NativeScoreVector& eye, const NativeScoreVector& target, dx::AffineTransform& view) {
    NativeScoreVector forward{target.x-eye.x, target.y-eye.y, target.z-eye.z};
    const float length = std::hypot(forward.x, forward.y, forward.z);
    if (!(length > 1e-6f) || !std::isfinite(length)) return false;
    forward = {forward.x/length, forward.y/length, forward.z/length};
    const float horizontal = std::hypot(forward.x, forward.z);
    const NativeScoreVector right = horizontal > 1e-6f
        ? NativeScoreVector{forward.z/horizontal, 0, -forward.x/horizontal}
        : NativeScoreVector{1, 0, 0};
    const NativeScoreVector up{forward.y*right.z, forward.z*right.x-forward.x*right.z, -forward.y*right.x};
    const auto translation = [&](const NativeScoreVector& axis) {
        return -(eye.x*axis.x + eye.y*axis.y + eye.z*axis.z);
    };
    view = {{right.x, up.x, forward.x, right.y, up.y, forward.y, right.z, up.z, forward.z,
             translation(right), translation(up), translation(forward)}};
    return true;
}

bool drawCar(dx::InitializingDriver* driver, NativeScoreVehicle* car, dx::Texture2DRecord* texture,
             const dx::AffineTransform& view, float scale) {
    CaptureState saved(driver);
    auto& api = saved.api;
    if (!api.SetPrimaryTextureRenderTarget(driver, texture, 0, 1)) return false;
    if (!api.ClearViewport(driver, 3, 0, 1.0f, 0)) return false;
    const dx::AffineTransform identity{{1,0,0, 0,1,0, 0,0,1, 0,0,0}};
    api.SetAffineTransform(driver, 0x100, &identity);
    api.SetAffineTransform(driver, 2, &view);
    api.SetPerspective(driver, scale, scale, saved.nearPlane, saved.farPlane);
    using DrawPass = void (__thiscall*)(NativeScoreVehicle*, float);
    EngineBeginRenderCall0064d138();
    struct EndPass { ~EndPass() { EngineEndRenderCall0064d7ec(); } } pass;
    car->methods->updateScene(car);
    for (int slot : {1, 2}) { // +5c opaque, +60 transparent
        const auto draw = reinterpret_cast<DrawPass>(car->methods->unknown58[slot]);
        draw(car, 1.0f);
    }
    return true;
}
}

void ReleaseGaragePreview() {
    if (preview.picture >= 0) ReleaseGameGuiPicture(preview.picture);
    if (preview.texture) dx::RecoveredTexture2DMethods().Release(preview.texture);
    preview = {};
}

int GameShopLua::shop_freeCarAdvPicture(lua_State*) { // 00533730
    ReleaseGaragePreview();
    return 0;
}

int GameShopLua::shop_renderCarAdvPicture(lua_State* lua) { // 00532ddc
    auto* player = lrc_score_players::getLocalPlayer();
    auto* car = player ? player->getSelectedCar() : nullptr;
    if (!car) return 0;
    auto* vehicle = car->resource.vehicle;
    if (!vehicle && car->equipment) vehicle = car->equipment->resource.vehicle;
    if (!vehicle) return 0;
    const auto eye = dagor::script::readVector3(lua, 2);
    const auto aim = dagor::script::readVector3(lua, 3);
    const auto fov = lua_tonumber(lua, 4);
    if (!(fov > 0 && fov < 180)) return 0;
    const float scale = static_cast<float>(1.0 / std::tan(fov * 0.008726646259971648));
    NativeScoreTransform transform;
    vehicle->methods->writeTransform(vehicle, &transform);
    dx::AffineTransform view;
    if (!cameraView(toWorld(transform, eye), toWorld(transform, aim), view)) return 0;

    auto* driver = GameGarageTextureCaptureServices::Required().driver;
    if (!driver) return 0;
    const auto& api = dx::Methods(*driver);
    const auto flags = (api.GetDriverCapabilities(driver)->flags2 & 0x40u) ? 0x30f6u : 0x10f6u;
    auto* texture = api.CreateTextureImage(driver, nullptr, 512, 512, flags, 1);
    if (!texture) return 0;
    struct TextureGuard {
        dx::Texture2DRecord* value;
        ~TextureGuard() { if (value) dx::RecoveredTexture2DMethods().Release(value); }
    } guard{texture};
    dx::RecoveredTexture2DMethods().SetAddress(texture, 3);
    if (!drawCar(driver, vehicle, texture, view, scale)) return 0;
    ReleaseGaragePreview();
    const int id = RegisterGameGuiPicture(reinterpret_cast<dx::TextureResourceRecord*>(texture), "car_adv_preview");
    if (id < 0) return 0;
    preview = {texture, id};
    guard.value = nullptr;
    return 0;
}
}
