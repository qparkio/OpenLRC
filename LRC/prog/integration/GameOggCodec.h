#pragma once
#include <cstdint>
extern "C" {
#include "ogg/ogg.h"
#include "theora/theora.h"
}

namespace lrc::game {
// Original Theora info00587b2c is0x64. The available vendor API adds a
// pixelformat word at+64: this record is never passed as a vendor theora_info.
struct NativeTheoraInfo {
    std::uint32_t width, height, frameWidth, frameHeight, offsetX, offsetY;
    std::uint32_t fpsNumerator, fpsDenominator, aspectNumerator, aspectDenominator;
    std::int32_t colorspace, targetBitrate, quality, quick;
    std::uint8_t versionMajor, versionMinor, versionSubminor, padding3b;
    void* codecSetup;
    std::int32_t dropFrames, keyframeAuto;
    std::uint32_t keyframeFrequency, keyframeFrequencyForce, keyframeDataTargetBitrate;
    std::int32_t keyframeAutoThreshold, keyframeMinimumDistance, noiseSensitivity, sharpness;
};
void InitializeNativeTheoraInfo(NativeTheoraInfo&); //00587b2c
void ClearNativeTheoraInfo(NativeTheoraInfo&); //005871b4, explicit vendor ABI adapter
std::int32_t DecodeNativeTheoraHeader(NativeTheoraInfo&, theora_comment&, ogg_packet&); //00587234
std::int32_t InitializeNativeTheoraDecoder(theora_state&, NativeTheoraInfo&); //00587928
}
static_assert(sizeof(lrc::game::NativeTheoraInfo) == 0x64);
static_assert(offsetof(lrc::game::NativeTheoraInfo, codecSetup) == 0x3c);
static_assert(sizeof(ogg_sync_state) == 0x1c && sizeof(ogg_page) == 0x10);
static_assert(sizeof(ogg_stream_state) == 0x168 && sizeof(ogg_packet) == 0x20);
static_assert(sizeof(theora_comment) == 0x10 && sizeof(theora_state) == 0x18);
static_assert(offsetof(theora_state, granulepos) == 8);
static_assert(offsetof(theora_info, codec_setup) == 0x3c);
static_assert(offsetof(theora_info, pixelformat) == 0x64);
