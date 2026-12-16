#pragma once
#include "GameStartupProgress.h"
#include <memory>

namespace lrc::game {
class GameApplicationFrameServices;

// Initial process startup only. Each Point follows a real completed boot
// phase; elapsed time records are produced by the recovered progress owner.
// A first run uses completedPhases / phaseCount, never a wall-clock timer.
class GameProcessStartupProgress final {
public:
    explicit GameProcessStartupProgress(GameApplicationFrameServices&);
    ~GameProcessStartupProgress();
    GameProcessStartupProgress(const GameProcessStartupProgress&) = delete;
    GameProcessStartupProgress& operator=(const GameProcessStartupProgress&) = delete;
    void Initialize();
    void Begin(const char* statisticsBase, std::int32_t phaseCount);
    void Point(const char* phaseName = nullptr);
    void Finish();
    bool Active() const noexcept;
    float Fraction() const noexcept;
    NativeGameStartupProgressCallback& NativeCallbackCell() noexcept;
    GameStartupProgressServices& Services() noexcept;
private:
    struct State;
    std::unique_ptr<State> state_;
};
}
