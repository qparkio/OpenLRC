#pragma once
#include "game/GameCubemap.h"
#include "game/ScoreReplayServices.h"
#include "GameRenderBatch.h"
#include "recovery/streaming_resources.h"

namespace lrc::game {
struct NativeGameWorldRenderState {
    streaming::StreamingScene*& sky; //009309bc; opaque existing Engine scene
    NativeScoreVector& skyPosition; //009309c0..c8
};
class GameWorldRenderingServices {
public:
    GameWorldRenderingServices(NativeGameWorldRenderState, GameCubemapServices&,
        GameRenderBatchServices&, ScoreReplayServices&, streaming::StreamingSceneHost&) noexcept;
    ~GameWorldRenderingServices();
    void Activate();
    void Deactivate() noexcept;
    static GameWorldRenderingServices& Required();
    NativeGameWorldRenderState state;
    GameCubemapServices& cubemap;
    GameRenderBatchServices& batch;
    ScoreReplayServices& replay;
    streaming::StreamingSceneHost& scenes;
};
}

