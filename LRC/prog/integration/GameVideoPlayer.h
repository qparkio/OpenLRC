#pragma once
#include <cstdint>
namespace dagor_native::dx9 { struct Texture2DRecord; }
namespace lrc::game {
struct NativeGameVideo;
// Shared prefix observed in GuiVideoPlayer, ambient material and screen video.
// The suffix belongs to the selected codec; callers never inspect another
// codec's decoder state. Ogg table009df738 implements these ten slots.
struct NativeGameVideoMethods {
    void (__thiscall* start)(NativeGameVideo*, std::int32_t); //+00
    void (__thiscall* stop)(NativeGameVideo*, std::uint8_t); //+04
    void (__thiscall* release)(NativeGameVideo*); //+08
    void (__thiscall* setAutoRewind)(NativeGameVideo*, std::uint8_t); //+0c
    void (__thiscall* rewind)(NativeGameVideo*); //+10
    std::uint8_t (__thiscall* isFinished)(NativeGameVideo*); //+14
    void (__thiscall* advance)(NativeGameVideo*, std::int32_t); //+18
    dagor_native::dx9::Texture2DRecord* (__thiscall* frame)(NativeGameVideo*, std::int32_t*); //+1c
    void (__thiscall* frameSize)(NativeGameVideo*, std::int32_t*); //+20
    std::int32_t (__thiscall* positionMilliseconds)(NativeGameVideo*); //+24
};
struct NativeGameVideo { const NativeGameVideoMethods* methods; };
}
static_assert(sizeof(lrc::game::NativeGameVideoMethods)==0x28);
static_assert(sizeof(lrc::game::NativeGameVideo)==4);
