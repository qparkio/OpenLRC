#pragma once
#include "GameOggCodec.h"
#include "GameVideoClock.h"
#include "GameVideoPlayer.h"
#include "game/ScoreNativeStorage.h"
#include "include/native_dx9_driver_dispatch.h"
#include "recovery/managed_textures.h"
#include <array>
#include <cstdio>

namespace lrc::game {
class GameFoundationBridge;
struct NativeOggVideo;
using NativeOggVideoMethods = NativeGameVideoMethods;
struct NativeOggFrame {
    std::int32_t timeMicroseconds;
    dagor_native::dx9::Texture2DRecord* texture;
    std::int32_t textureId;
};
struct NativeOggVideo : NativeGameVideo { //00582d98 allocation0x2c8
    NativeOggFrame frames[4]; //+04, four0xc records
    std::int32_t readFrame, writeFrame, frameCount; //+34,+38,+3c
    ogg_sync_state sync; //+40
    ogg_page page; //+5c
    std::uint32_t untouched6c;
    ogg_stream_state stream; //+70
    NativeTheoraInfo info; //+1d8
    theora_comment comment; //+23c
    std::uint32_t untouched24c;
    theora_state decoder; //+250
    ogg_packet packet; //+268
    std::int32_t headers, streamState, videoBufferReady; //+288,+28c,+290
    std::uint32_t untouched294;
    std::int64_t videoBufferGranule; //+298
    double videoBufferTime; //+2a0
    std::uint64_t referenceTicks; //+2a8
    std::int32_t frameInterval, lastFrameTime, width, height; //+2b0..2bc
    std::uint8_t playing, skipping, autoRewind, untouched2c3;
    std::FILE* file; //+2c4, originalCRT FILE differs from hostCRT FILE
};
struct GameOggVideoState {
    ScoreNativeTable<NativeOggVideo*>& players; //00932bd4
    ScoreNativeTable<float>& weights; //00932be4
    std::int32_t& textureSerial; //00932bf4
    std::uint32_t& conversionTablesInitialized; //00932bf8
    std::array<std::int32_t,256>& blue; //009b8ba0
    std::array<std::int32_t,256>& greenU; //009b8fa0
    std::array<std::int32_t,256>& greenV; //009b93a0
    std::array<std::int32_t,256>& red; //009b97a0
    std::array<std::int32_t,256>& luminance; //009b9ba0
};
class GameOggVideoServices {
public:
    GameOggVideoServices(GameOggVideoState, GameFoundationBridge&, GameVideoClockServices&,
        dagor_native::dx9::InitializingDriver*&, resources::ManagedTextureManager&);
    ~GameOggVideoServices();
    void Activate();
    void Deactivate() noexcept;
    static GameOggVideoServices& Required();
    GameOggVideoState state;
    GameFoundationBridge& foundation;
    GameVideoClockServices& clock;
    dagor_native::dx9::InitializingDriver*& driver;
    resources::ManagedTextureManager& textures;
    // The recovered factory uses D3DPOOL_MANAGED. A live DX9Ex host supplies
    // the same native texture record with a lockable DEFAULT-pool resource.
    void* frameTextureContext = nullptr;
    dagor_native::dx9::Texture2DRecord* (*createFrameTexture)(void*, std::int32_t,
        std::int32_t, std::uint32_t, std::int32_t) = nullptr;
    bool failClosedOnLoadError = false;
};
NativeOggVideo* __fastcall CreateGameOggVideo(const char* filename); //00582d98
void DestroyGameOggVideo(NativeOggVideo*, std::uint32_t flags); //005826c8
void __fastcall WaitVideoMicroseconds(std::int32_t budget); //00583784
const NativeOggVideoMethods& OggVideoMethods(); //009df738 source table
}
static_assert(sizeof(lrc::game::NativeOggVideoMethods) == 0x28);
static_assert(sizeof(lrc::game::NativeOggFrame) == 0xc);
static_assert(sizeof(lrc::game::NativeOggVideo) == 0x2c8);
static_assert(offsetof(lrc::game::NativeOggVideo, sync) == 0x40);
static_assert(offsetof(lrc::game::NativeOggVideo, stream) == 0x70);
static_assert(offsetof(lrc::game::NativeOggVideo, info) == 0x1d8);
static_assert(offsetof(lrc::game::NativeOggVideo, decoder) == 0x250);
static_assert(offsetof(lrc::game::NativeOggVideo, packet) == 0x268);
static_assert(offsetof(lrc::game::NativeOggVideo, headers) == 0x288);
static_assert(offsetof(lrc::game::NativeOggVideo, videoBufferGranule) == 0x298);
static_assert(offsetof(lrc::game::NativeOggVideo, referenceTicks) == 0x2a8);
static_assert(offsetof(lrc::game::NativeOggVideo, file) == 0x2c4);
