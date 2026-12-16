#pragma once
#include "gui/GameMinimapVisual.h"
#include "game/GameAIPlayer.h"

namespace lrc::game {
void BindGameTrafficHornThread() noexcept;
class GameNativeMinimapTraffic final : public GameMinimapTraffic {
public:
    void WriteVehicleTransforms(ScoreNativeTable<NativeMinimapTrafficRecord>&) override;
};
class GameNativeAITraffic final : public AIPlayerTrafficBoundary {
public:
    void QueryBoxes(const NativeScoreVector&, float,
        ScoreNativeTable<NativeAITrafficBox>&) override;
};
}
