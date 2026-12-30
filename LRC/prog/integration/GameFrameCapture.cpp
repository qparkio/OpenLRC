#include "GameApplicationFrame.h"
#include "include/native_dx9_texture_dispatch.h"
#include "jpeg_image.h"
#include "tga_image.h"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <limits>
#include <memory>
#include <string>
#include <vector>

namespace lrc::game {
namespace {
namespace dx = dagor_native::dx9;

constexpr const char* faceNames[] = {"posx", "negx", "posy", "negy", "posz", "negz", "all"};

std::string nextCaptureName(GameApplicationFrameServices& owner, bool cube) {
    auto& counter = cube ? owner.state.cubeScreenshotCounter : owner.state.screenshotCounter;
    auto& files = owner.foundation.Files();
    for (;;) {
        char name[32];
        std::snprintf(name, sizeof(name), cube ? "cub%04d" : "shot%04d", static_cast<int>(counter++));
        const std::string base = name;
        if (cube) {
            const auto used = [&](const char* face) {
                return files.Exists((base + "_" + face + ".tga").c_str(), 0x10) != 0;
            };
            if (std::none_of(std::begin(faceNames), std::end(faceNames), used)) return base;
        } else if (!files.Exists((base + ".tga").c_str(), 0x10) &&
                   !files.Exists((base + ".jpg").c_str(), 0x10)) {
            return base;
        }
    }
}

struct ReleaseCapture {
    dx::InitializingDriver* driver;
    bool back;
    void operator()(void*) const {
        const auto& api = dx::Methods(*driver);
        if (back) api.ReleaseBackbufferCapture(driver);
        else api.ReleaseFrontbufferCapture(driver);
    }
};

void reportFailure(GameApplicationFrameServices& owner, const char* operation) {
    auto* driver = owner.video.Driver().current;
    const auto* error = driver ? dx::Methods(*driver).GetDriverDiagnostic(driver) : nullptr;
    console::PrintConsole(owner.console, console::CrtConsoleFormatting(),
        "\n%s failed:\n%s", operation, error ? error : "No video device");
}

int cubeSide(GameApplicationFrameServices& owner, dx::InitializingDriver& driver) {
    std::uint32_t width = 0, height = 0;
    if (!dx::Methods(driver).GetRenderTargetSize(&driver, &width, &height)) return 0;
    const auto extent = (std::min)(width, height);
    if (!extent || extent > INT32_MAX) return 0;
    unsigned side = 1;
    while (side <= extent / 2) side *= 2;
    foundation::IniReader settings;
    settings.LoadFileAndSelect("settings.ini", "video", owner.foundation.IniFiles());
    const int requested = settings.GetInt("cubeshot_size", int(side));
    return requested > 0 ? (std::min)(requested, int(side)) : int(side);
}

// Capture may be requested after the GUI has installed an orthographic
// projection. Save that matrix when there are no active perspective parameters.
class CubeView {
public:
    CubeView(NativeGameCamera& camera, dx::InitializingDriver* driver, bool perspective)
        : camera(camera), saved(camera), driver(driver), api(dx::Methods(*driver)), perspective(perspective) {
        valid = api.GetViewport(driver, &x, &y, &width, &height, &minZ, &maxZ)
            && api.GetMatrixTransform(driver, 2, &view)
            && (perspective
                ? api.GetPerspective(driver, &scaleX, &scaleY, &nearZ, &farZ)
                : api.GetMatrixTransform(driver, 3, &projection));
    }
    ~CubeView() {
        camera = saved;
        if (!valid) return;
        api.SetMatrixTransform(driver, 2, &view);
        if (perspective) api.SetPerspective(driver, scaleX, scaleY, nearZ, farZ);
        else api.SetMatrixTransform(driver, 3, &projection);
        api.SetViewport(driver, x, y, width, height, minZ, maxZ);
    }
    bool ready() const { return valid; }
    bool apply(int face) {
        SetGameCubemapView(camera, face, saved.position);
        dx::AffineTransform affine;
        static_assert(sizeof(affine) == sizeof(camera.view));
        std::memcpy(&affine, &camera.view, sizeof(affine));
        return api.SetAffineTransform(driver, 2, &affine) != 0;
    }
private:
    NativeGameCamera& camera;
    NativeGameCamera saved;
    dx::InitializingDriver* driver;
    const dx::DriverMethods& api;
    bool perspective, valid;
    dx::MatrixTransform view{}, projection{};
    std::uint32_t x{}, y{}, width{}, height{};
    float minZ{}, maxZ{}, scaleX{}, scaleY{}, nearZ{}, farZ{};
};

bool renderFace(GameApplicationFrameServices& owner, CubeView& view, int face,
                dx::Texture2DRecord* texture, int side) {
    if (!view.apply(face)) return false;
    auto& modules = owner.state.renderModules;
    PrepareGameRenderModules(modules, 0);
    auto* driver = owner.video.Driver().current;
    const auto& api = dx::Methods(*driver);
    struct RenderPass {
        dx::InitializingDriver* driver;
        const dx::DriverMethods& api;
        bool started = false;
        ~RenderPass() {
            if (started) api.EndScene(driver);
            api.RestoreBackbuffer(driver);
        }
    } pass{driver, api};
    if (!api.SetPrimaryTextureRenderTarget(driver, texture, 0, 1) || !api.BeginScene(driver))
        return false;
    pass.started = true;
    if (!api.SetViewport(driver, 0, 0, side, side, 0.f, 1.f) ||
        !api.SetPerspective(driver, 1.f, 1.f, 0.1f, 2000.f) || !view.apply(face))
        return false;
    BeforeDrawGameRenderModules(modules);
    DrawGameRenderModulePass(modules);
    return true;
}

bool captureCube(GameApplicationFrameServices& owner, const std::string& base) {
    auto* driver = owner.video.Driver().current;
    auto* painter = owner.video.Painter();
    if (!driver || !painter) return false;
    const auto& api = dx::Methods(*driver);
    const auto* lifetime = owner.video.Dispatch().lifetime;
    const bool perspective = lifetime && lifetime->transforms && lifetime->transforms->perspectiveValid;
    CubeView view(owner.state.camera, driver, perspective);
    if (!view.ready() || !api.RestoreBackbuffer(driver)) return false;
    const int side = cubeSide(owner, *driver);
    // The full strip must fit both the 16-bit TGA dimensions and an x86 buffer.
    if (!side || side > UINT16_MAX/6 || std::uint64_t(side)*side*24 > PTRDIFF_MAX) return false;
    const auto release = [](dx::Texture2DRecord* texture) { texture->methods->Release(texture); };
    std::unique_ptr<dx::Texture2DRecord, decltype(release)> texture(
        api.CreateTextureImage(driver, nullptr, side, side, 0x1206, 1), release);
    if (!texture) return false;
    painter->methods->Prepare(painter, 0);

    // Read each face directly into its columns in the combined image.
    const int pitch = side*6*4;
    std::vector<std::uint8_t> pixels(std::size_t(pitch)*side);
    const auto& methods = *reinterpret_cast<const dx::CompleteTexture2DMethods*>(texture->methods);
    const auto files = dx::StdioTgaOutputFiles();
    for (int face = 0; face < 6; ++face) {
        auto* first = pixels.data() + face*side*4;
        if (!renderFace(owner, view, face, texture.get(), side) ||
            !methods.ReadPixels(texture.get(), first, pitch, 0, 0, side, side, 0)) return false;
        const auto filename = base + "_" + faceNames[face] + ".tga";
        if (!dx::WriteTgaFile(files, filename.c_str(), first, side, side, pitch)) return false;
    }
    return dx::WriteTgaFile(files, (base + "_all.tga").c_str(), pixels.data(), side*6, side, pitch);
}
} // namespace

void CaptureGameScreenshot() {
    auto& owner = GameApplicationFrameServices::Required();
    auto* driver = owner.video.Driver().current;
    if (!driver) return;
    const auto& api = dx::Methods(*driver);
    api.RestoreBackbuffer(driver);
    std::int32_t width = 0, height = 0, pitch = 0;
    std::uint32_t format = UINT32_MAX;
    void* data = api.CaptureBackbuffer(driver, &width, &height, &pitch, &format);
    const bool back = data && format == 0;
    if (!back) {
        if (data) api.ReleaseBackbufferCapture(driver);
        CheckGameVideoDevice();
        driver = owner.video.Driver().current;
        if (!driver) return;
        const auto& current = dx::Methods(*driver);
        if (!owner.state.presented) {
            if (!current.Present(driver, true)) return reportFailure(owner, "Present");
            owner.state.presented = 1;
        }
        data = current.CaptureFrontbuffer(driver, &width, &height, &pitch);
    }
    if (!data) return reportFailure(owner, "capture_screen()");
    std::unique_ptr<void, ReleaseCapture> pixels(data, ReleaseCapture{driver, back});
    const auto stride = pitch < 0 ? -std::int64_t(pitch) : std::int64_t(pitch);
    if (width <= 0 || height <= 0 || width > UINT16_MAX || height > UINT16_MAX ||
        stride < width*4 || (height - 1)*stride + width*4 > PTRDIFF_MAX)
        return reportFailure(owner, "capture_screen()");

    const auto quality = owner.state.screenshotJpegQuality;
    const auto name = nextCaptureName(owner, false) + (quality > 100 ? ".tga" : ".jpg");
    const bool saved = quality > 100
        ? dx::WriteTgaFile(dx::StdioTgaOutputFiles(), name.c_str(), data, width, height, pitch)
        : dx::WriteJpegFile(owner.video.ImageCodecs().jpeg, data, width, height, pitch, quality, name.c_str());
    pixels.reset();
    owner.state.lastTick = foundation::ReadEngineMilliseconds(owner.foundation.Clock());
    if (saved) {
        console::PrintConsole(owner.console, console::CrtConsoleFormatting(),
            "\nScreen shot \"%s\" %ssaved", name.c_str(), back ? "fast " : "");
    } else {
        console::PrintConsole(owner.console, console::CrtConsoleFormatting(), "\nCannot save %s", name.c_str());
    }
}

void CaptureGameCubeScreenshot() {
    auto& owner = GameApplicationFrameServices::Required();
    const auto base = nextCaptureName(owner, true);
    try {
        if (captureCube(owner, base)) {
            console::PrintConsole(owner.console, console::CrtConsoleFormatting(), "\ncubeshot %s!", base.c_str());
            return;
        }
    } catch (const std::bad_alloc&) {
        console::PrintConsole(owner.console, console::CrtConsoleFormatting(), "\nOut of memory for cubeshot");
        return;
    }
    reportFailure(owner, "cubeshot");
}
} // namespace lrc::game
