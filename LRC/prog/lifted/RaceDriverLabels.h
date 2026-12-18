#pragma once
#include "gui/GuiTextDrawing.h"
#include "integration/GameGuiSimpleFontInput.h"
#include "integration/GameHudState.h"
#include "integration/GameCameraSelection.h"
#include "game/GameAISourceBindings.h"

extern "C" unsigned char __cdecl lrcGuiDrawingActive();
extern "C" lrc::gui::GuiTextRectangle* __cdecl lrcGuiClipRectangle();
extern "C" void __fastcall lrcGuiBegin(int, int);
extern "C" void __cdecl lrcGuiEnd();
extern "C" void __fastcall lrcGuiColor(const std::uint32_t*);
extern "C" void __fastcall lrcGuiCursor(const lrc::gui::GuiTextPoint*);
extern "C" lrc::gui::GuiTextRectangle* __fastcall lrcGuiMeasure(const char*, int);
extern "C" void __stdcall lrcHost_006942b8(float, float, float, float);

namespace {
namespace driver_labels {
struct Drawing {
    bool begin = !lrcGuiDrawingActive();
    Drawing() { if (begin) lrcGuiBegin(0, 0); }
    ~Drawing() { if (begin) lrcGuiEnd(); }
};
void label(const char* text, int length, float x, float y) {
    const auto draw = [&](lrc::gui::GuiTextPoint cursor, std::uint32_t color) {
        lrcGuiCursor(&cursor);
        lrcGuiColor(&color);
        lrc::game::DrawGameGuiText(text, length);
    };
    draw({x+1, y+1}, 0xff000000u);
    draw({x, y}, 0xffffffffu);
}
bool project(const NativeScoreVector& p, const NativeScoreVector& eye,
             const NativeScoreTransform& view, float scale, float aspect,
             float& screenX, float& screenY) {
    const double x = double(p.x)-eye.x, y = double(p.y)-eye.y, z = double(p.z)-eye.z;
    if (x*x + y*y + z*z > 10000) return false;
    const auto* m = view.columns;
    const auto row = [&](int i) {
        // Only the first row uses the unrounded head height.
        const double head = i ? float(p.y+1.5f) : double(p.y)+1.5;
        return double(m[i])*p.x + m[i+9] + double(m[i+3])*head + double(m[i+6])*p.z;
    };
    const double depth = row(2);
    if (!(depth > 5)) return false;
    const double inv = 1.0 / depth;
    const double horizontal = double(float(row(0)))*scale*inv;
    screenX = float(horizontal);
    screenY = float(-double(float(row(1)))*scale*inv*aspect);
    return horizontal > -1.2f && screenX < 1.2f && screenY > -1.2f && screenY < 1.2f;
}
} // namespace driver_labels
}

void DrawRaceDriverLabels(bool includeCurrent) {
    using namespace lrc::game;
    driver_labels::Drawing drawing;
    const auto& clip = *lrcGuiClipRectangle();
    const double dx = double(clip.right)-clip.left, dy = double(clip.bottom)-clip.top;
    if (dx <= 0 || dy <= 0) return;
    const auto& eye = raceCamera.get<NativeScoreVector, 0>();
    const auto& view = raceCamera.get<NativeScoreTransform, 0x0c>();
    for (int i = 0; i < aiActivePlayerCount(); ++i) {
        auto* player = aiActivePlayer(i);
        auto* car = player ? aiPlayerVehicle(player, nullptr) : nullptr;
        if (!car || (!includeCurrent && car == raceEffects.get<NativeScoreVehicle*, 0xf8>())) continue;
        float x, y;
        if (!driver_labels::project(car->position, eye, view, racePerspectiveScale, float(dy/dx), x, y)) continue;
        const auto& name = player->name;
        driver_labels::label(name.characters && name.count > 0 ? name.characters : "", -1,
            float((1.0+x)*float(dx)*.5 + clip.left), float((1.0+y)*float(dy)*.5 + clip.top));
    }
}

namespace {
void __fastcall drawPhysicalOverlay(const unsigned char* scene) {
    using namespace lrc::game;
    if (scene[0xa4]) DrawRaceDriverLabels(false);
    auto* controller = CurrentCameraController(&raceVehiclePhysics.get<NativeReplaySceneGate, 0x120>());
    auto* vehicle = controller ? reinterpret_cast<NativeScoreVehicle*>(
        reinterpret_cast<unsigned char*>(controller) - offsetof(NativeScoreVehicle, controller)) : nullptr;
    SelectGameHudVehicle(vehicle);
    float duration;
    std::memcpy(&duration, &raceDarkResetBits, sizeof(duration));
    const auto alpha = duration ? double(raceEffects.get<float, 0xd0>()) / duration * 255 : 0;
    if (readInputMode()) {
        constexpr char message[] = "DEMO MODE";
        const auto bounds = *lrcGuiMeasure(message, 9);
        const auto& clip = *lrcGuiClipRectangle();
        const auto x = float((double(clip.left)+clip.right)*.5 - (double(bounds.right)-bounds.left)*.5);
        const auto y = float((double(clip.bottom)-clip.top)*.67f + clip.top);
        driver_labels::Drawing drawing;
        driver_labels::label(message, 9, x, y);
    }
    if (alpha != 0) {
        lrcHost_006935c8();
        resetRaceClip();
        setRaceDrawColor(std::uint32_t(static_cast<std::int64_t>(alpha)) << 24);
        lrcHost_006942b8(0, 0, 640, 480);
    }
}
}
