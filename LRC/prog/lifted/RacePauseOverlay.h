#pragma once
#include "integration/GamePauseFrame.h"
extern "C" void __cdecl lrcHost_006935c8();
extern "C" void __fastcall lrcHost_00694ca0(dagor_native::dx9::Texture2DRecord*, void*,
    float, float, float, float, float, float, float, float, float, float);

namespace {
void __fastcall drawPauseOverlay(lrc::game::NativePauseOverlay* overlay) {
    namespace dx9 = dagor_native::dx9;
    lrc::game::pause_frame::draw(overlay, raceEditor.get<dx9::InitializingDriver*, 0x300c>(),
        lrcHost_006935c8, [](dx9::Texture2DRecord* texture, float u, float v) {
            setRaceDrawColor(0xffffffffu);
            lrcHost_00694ca0(texture, nullptr, 0, 0, 640, 480, u, v, 1, 0, 0, 1);
        });
}
} // namespace
