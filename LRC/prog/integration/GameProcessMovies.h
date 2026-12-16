#pragma once
#include "GameProcessVideo.h"
#include "GameOggVideo.h"
#include "GameAudioRuntime.h"
#include "video_frame_services.h"
#include <memory>

namespace lrc::game {
// One codec/player owner is shared by the three startup movies and the
// original GuiVideoPlayer nodes. All decoder work uses GameOggVideoServices.
class GameProcessMovies final {
public:
    GameProcessMovies(GameProcessFoundation&, GameProcessInput&, GameProcessVideo&);
    ~GameProcessMovies();
    GameProcessMovies(const GameProcessMovies&) = delete;
    GameProcessMovies& operator=(const GameProcessMovies&) = delete;
    void Activate();
    void Shutdown(); // GUI must release its nodes before this call.
    static GameProcessMovies& Required();
    GameOggVideoServices& Ogg() noexcept;
    resources::ManagedTextureManager& Textures() noexcept;
    // Genuine lockable native records shared by font/image host adapters.
    dagor_native::dx9::Texture2DRecord* CreateTexture(std::int32_t width,
        std::int32_t height, std::uint32_t flags);
    bool RestoreTexture(dagor_native::dx9::Texture2DRecord&);
    void SetTextureFactories(resources::ManagedTextureFactory* normal,
        resources::ManagedTextureFactory* embm = nullptr) noexcept;
    void SetEmbmTextureFactory(resources::ManagedTextureFactory*) noexcept;
    void SetTextureNameResolver(void*, const char* (*)(void*, std::uint32_t)) noexcept;
    void SetAudio(GameAudioState, const GameAudioImports&);
    // Returns false when the window is closing. Load failures are reported.
    // The caller retains the native movies.blk ordering.
    bool PlayMovie(const char* filename);
    // Draws only; the owner of the GUI scene performs BeginScene/EndScene.
    bool DrawFrame(dagor_native::dx9::Texture2DRecord*, float x, float y,
        float width, float height, float uMax = 1.0f, float vMax = 1.0f);
    void BeforeReset();
    void AfterReset();
    dagor_native::dx9::DeviceResetClient& ResetClient() noexcept;
private:
    struct State;
    std::unique_ptr<State> state_;
};
}
