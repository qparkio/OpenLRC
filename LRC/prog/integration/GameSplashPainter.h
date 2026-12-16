#pragma once
#include "GameProcessVideo.h"
#include "include/video_frame_services.h"
#include <memory>

namespace lrc::game {
inline constexpr std::uint32_t GameEmptyFrameColor = 0xff182433u;

// Early startup composition, before the shader and GUI owners are available.
// Implements the recovered painter slots; it is not a recovered game scene.
class GameSplashPainter final : public dagor_native::dx9::VideoFramePainter {
public:
    explicit GameSplashPainter(GameProcessVideo&);
    ~GameSplashPainter();
    GameSplashPainter(const GameSplashPainter&) = delete;
    GameSplashPainter& operator=(const GameSplashPainter&) = delete;
    void Begin(const char* name);
    void Prepare(std::uint32_t milliseconds);
    void Draw();
    void Bind();
    void Replaced(dagor_native::dx9::VideoFramePainter* next);
    void Destroy(std::uint32_t flags);
    void BeforeReset();
    void AfterReset();
    dagor_native::dx9::DeviceResetClient& ResetClient() noexcept;
private:
    struct State;
    std::unique_ptr<State> state_;
};
GameSplashPainter& StartupSplashPainter();
}
