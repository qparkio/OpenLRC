#pragma once
#include "game/GameGaragePaintUpload.h"
#include "integration/GameState.h"
#include "integration/GameGarageTextureCapture.h"
#include "integration/GameNativeConsoleProcessors.h"
#include <cmath>

namespace {
void __fastcall uploadRacePaint(NativeGaragePaintableTexture* paint) {
    lrc::game::garage_paint::upload(*paint, raceVideo.get<unsigned char, 0x4c>() != 0,
        raceEditor.get<NativeScoreAllocator*, 0x4428>());
}
using lrc::game::NativeGameRenderModules;
using lrc::game::NativeGameRenderModule;
void __fastcall registerRaceModule(NativeGameRenderModules* modules, void*, NativeGameRenderModule* module) {
    lrc::game::RegisterGameRenderModule(*modules, module);
}
void instrumentDraw(unsigned command) {
    if (!raceScene.get<unsigned char, 0x15c>()) return;
    auto* driver = raceEditor.get<void***, 0x300c>();
    using Execute = void (__thiscall*)(void*, unsigned, void*, void*, void*);
    reinterpret_cast<Execute>((*driver)[9])(driver, command, nullptr, nullptr, nullptr);
}
void __fastcall prepareRaceDraw(NativeGameRenderModules* modules) {
    instrumentDraw(7);
    lrc::game::VisitGameRenderModules(*modules, true);
    instrumentDraw(8);
}
void __fastcall drawRaceModules(NativeGameRenderModules* modules) {
    instrumentDraw(7);
    lrc::game::VisitGameRenderModules(*modules, false);
    instrumentDraw(8);
}
struct ScaledEdge {
    float logical;
    int pixel;
    void update(float scale) {
        const float value = logical * scale;
        pixel = static_cast<int>(std::nearbyint(value));
    }
};
void __cdecl resetRaceClip() {
    auto& edges = raceScene.get<ScaledEdge[4], 0x35c>();
    const float x = raceScene.get<float, 0x334>();
    const float y = raceScene.get<float, 0x340>();
    edges[0].logical = edges[2].logical = 0;
    edges[1].logical = 640;
    edges[3].logical = 480;
    for (int i = 0; i < 4; ++i) edges[i].update(i < 2 ? x : y);
}
void __stdcall setRaceDrawColor(std::uint32_t color) {
    auto& current = raceScene.get<std::uint32_t, 0x37c>();
    if (color == current) return;
    auto& opaque = raceScene.get<unsigned char, 0x358>();
    if (opaque && (color >> 24) != 255) {
        auto* driver = raceEditor.get<void***, 0x300c>();
        using Enable = void (__thiscall*)(void*, int);
        reinterpret_cast<Enable>((*driver)[0x1b0 / 4])(driver, 1);
        opaque = 0;
    }
    current = color;
    if (raceEditor.get<unsigned char, 0x3010>())
        color = (color & 0xff00ff00u) | ((color >> 16) & 255) | ((color & 255) << 16);
    raceScene.get<std::uint32_t, 0x380>() = color;
}
} // namespace
