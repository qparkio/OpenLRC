#include "GameStartupProgress.h"
#include "GameGarageTextureCapture.h"
#include "gui/GameGuiTextureQuad.h"
#include "game/GameTrackStorage.h"
#include "recovery/resource_paths.h"
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
GameStartupProgressServices* activeStartupProgress;
constexpr const char* progressSource = "../..\\LRC/prog\\progress.cpp"; //009c38b0
const float nativeOne = 1.0f; //008f9b84
const float nativeDrawThreshold = 0.001f; //008f9b88
const float nativeThousand = 1000.0f; //008f9b8c
const float nativeHalf = 0.5f; //008f9b98
const float nativeProgressLeft = 8.25f; //008f9ba0
const float nativeProgressWidth = 623.5f; //008f9ba4

void reportProgress(std::int32_t line, const char* function, const char* expression) {
    auto& diagnostics = GameStartupProgressServices::Required().foundation.Diagnostics();
    diagnostics.SetContext(progressSource, line);
    diagnostics.FatalWithShutdown("verify failed in %s:%i,%s() :\n\"%s\"\n",
        progressSource, line, function, expression); //009bdd44
}
std::int32_t appendFilenameBytes(NativeScoreString& value, const char* bytes, std::int32_t count) {
    if (value.count == 0) {
        lrc_score_host::assignString(&value, nullptr);
        if (value.count == 0) return -1;
    }
    const auto at = value.count - 1;
    if (count <= 0) return at;
    return lrc_score_host::insertArray(reinterpret_cast<void**>(&value.characters),
        &value.capacity, &value.count, value.allocator, at, count, 1, bytes, 8); //00795968/00796d70
}
bool resizeDurations(ScoreNativeTable<std::int32_t>& durations, std::int32_t count) {
    if (count <= durations.capacity) { durations.count = count; return true; }
    auto* allocator = durations.allocator;
    auto* memory = static_cast<std::int32_t*>(allocator->methods->reallocate(
        allocator, durations.entries, static_cast<std::uint32_t>(count) * 4u));
    const auto size = allocator->methods->blockSize(allocator, memory);
    if (!memory) return false;
    durations.count = count;
    durations.capacity = static_cast<std::int32_t>(size >> 2);
    durations.entries = memory;
    return true;
}
std::int32_t appendDuration(ScoreNativeTable<std::int32_t>& durations) {
    const auto next = static_cast<std::int32_t>(static_cast<std::uint32_t>(durations.count) + 1u);
    if (next <= durations.capacity) {
        const auto at = durations.count;
        durations.count = next;
        return at;
    }
    //004388cd grows in quanta of50, with an InsertRecords fallback after the
    //native realloc returns null. New timing records stay uninitialized.
    const auto requested = ((durations.count + 50) / 50) * 50;
    auto* allocator = durations.allocator;
    auto* memory = static_cast<std::int32_t*>(allocator->methods->reallocate(
        allocator, durations.entries, static_cast<std::uint32_t>(requested) * 4u));
    const auto size = allocator->methods->blockSize(allocator, memory);
    if (!memory)
        return lrc_score_host::insertArray(reinterpret_cast<void**>(&durations.entries),
            &durations.capacity, &durations.count, allocator, durations.count, 1, 4, nullptr, 50);
    durations.capacity = static_cast<std::int32_t>(size >> 2);
    durations.entries = memory;
    const auto at = durations.count;
    ++durations.count;
    return at;
}
float expectedFraction(std::int32_t complete, std::int32_t total) {
    float value;
    __asm {
        fild dword ptr [complete]
        fild dword ptr [total]
        fdivp st(1), st(0)
        fstp dword ptr [value]
    }
    return value;
}
float pointFraction(std::int32_t count, std::int32_t expectedPoints) {
    const auto quotient = count / expectedPoints; //004389ae IDIV precedes FILD
    float value;
    __asm {
        fild dword ptr [quotient]
        fld dword ptr [nativeOne]
        fcom st(1)
        fnstsw ax
        sahf
        jnc preservePointFraction
        fst st(1)
    preservePointFraction:
        fstp st(0)
        fstp dword ptr [value]
    }
    return value;
}
bool fractionNeedsDraw(float fraction, float previous) {
    std::uint8_t draw;
    __asm {
        fld dword ptr [fraction]
        fsub dword ptr [previous]
        fcomp dword ptr [nativeDrawThreshold]
        fnstsw ax
        sahf
        seta draw
    }
    return draw != 0;
}
float elapsedSeconds(std::int32_t elapsed) {
    float seconds;
    __asm {
        fild dword ptr [elapsed]
        fdiv dword ptr [nativeThousand]
        fstp dword ptr [seconds]
    }
    return seconds;
}
void progressRectangle(float fraction, std::int32_t width, std::int32_t height,
    float& right, float& halfPixelX, float& halfPixelY) {
    auto* storedRight = &right;
    auto* storedHalfX = &halfPixelX;
    auto* storedHalfY = &halfPixelY;
    __asm {
        fld dword ptr [nativeHalf]
        fld dword ptr [nativeProgressWidth]
        fmul dword ptr [fraction]
        fadd dword ptr [nativeProgressLeft]
        mov edx, storedRight
        fstp dword ptr [edx]
        fild dword ptr [width]
        fdivr st(0), st(1)
        mov edx, storedHalfX
        fstp dword ptr [edx]
        fild dword ptr [height]
        fdivp st(1), st(0)
        mov edx, storedHalfY
        fstp dword ptr [edx]
    }
}
void releaseProgressFilename(void* context) { //00438cc8
    track_storage::Release(static_cast<GameStartupProgressServices*>(context)->state.filename);
}
void releaseProgressDurations(void* context) { //00438d28, exit leaves native words unchanged
    const auto& values = static_cast<GameStartupProgressServices*>(context)->state.durations;
    if (values.entries) values.allocator->methods->release(values.allocator, values.entries);
}
}
GameStartupProgressServices::~GameStartupProgressServices() { Deactivate(); }
void GameStartupProgressServices::Activate() {
    if (activeStartupProgress && activeStartupProgress != this)
        throw std::logic_error("GameStartupProgressServices already active");
    activeStartupProgress = this;
}
void GameStartupProgressServices::Deactivate() noexcept {
    if (activeStartupProgress == this) activeStartupProgress = nullptr;
}
GameStartupProgressServices& GameStartupProgressServices::Required() {
    if (!activeStartupProgress) throw std::logic_error("GameStartupProgressServices not active");
    return *activeStartupProgress;
}
void GameStartupProgressServices::InitializeStorage() { //00438b90, raw pinned full body
    track_storage::Initialize(state.filename, true); //009b6a34, fallback007a7e50
    exits.add(exits.context, &releaseProgressFilename, this);
    state.durations.initialize(foundation.RequiredDefaultAllocator()); //007a7e2c
    exits.add(exits.context, &releaseProgressDurations, this);
}
void __fastcall StartGameStartupProgress(const char* sceneName, std::int32_t expectedPoints) { //0043837c
    auto& services = GameStartupProgressServices::Required();
    auto& state = services.state;
    state.expectedPoints = expectedPoints;
    const auto extension = foundation::paths::ExtensionOffset(sceneName);
    if (extension) {
        lrc_score_host::assignString(&state.filename, "");
        if (appendFilenameBytes(state.filename, sceneName, static_cast<std::int32_t>(*extension)) < 0)
            reportProgress(0x68, "progressbar::start_progress_bar", "scenename.append(scname,e-scname)>=0");
    } else lrc_score_host::assignString(&state.filename, sceneName);
    lrc_score_host::appendString(&state.filename, ".stat.bin");
    auto* file = services.foundation.Files().Open(track_storage::Text(state.filename), 1);
    if (file) {
        std::int32_t count = 0;
        foundation::ReadFile(*file, &count, 4);
        if (!resizeDurations(state.durations, count))
            reportProgress(0x71, "progressbar::start_progress_bar", "progpt.resize(n)");
        const auto byteCount = static_cast<std::int32_t>(static_cast<std::uint32_t>(state.durations.count) * 4u);
        if (foundation::ReadFile(*file, state.durations.entries, byteCount) != byteCount)
            state.durations.count = 0;
        services.foundation.Files().Close(file);
    }
    if (state.durations.count != 0) state.expectedPoints = -1;
    std::uint32_t sum = 0;
    for (std::int32_t i = 0; i < state.durations.count; ++i)
        sum += static_cast<std::uint32_t>(state.durations.entries[i]);
    state.expectedMilliseconds = sum ? static_cast<std::int32_t>(sum) : 1;
    state.currentPoint = 0;
    state.actualMilliseconds = 0;
    state.completedMilliseconds = 0;
    state.previousMilliseconds = foundation::ReadEngineMilliseconds(services.clock);
    state.progressCallback = &GameStartupProgressPoint;
    state.lastFraction = -1.0f;
}
void GameStartupProgressPoint() { //0043888c
    auto& services = GameStartupProgressServices::Required();
    auto& state = services.state;
    if (state.filename.count <= 0 || state.filename.count == 1) return;
    if (state.currentPoint < state.durations.count)
        state.completedMilliseconds = static_cast<std::int32_t>(
            static_cast<std::uint32_t>(state.completedMilliseconds) +
            static_cast<std::uint32_t>(state.durations.entries[state.currentPoint]));
    else {
        state.currentPoint = appendDuration(state.durations);
        if (state.currentPoint < 0)
            reportProgress(0xb0, "progressbar::progress_point", "curpt>=0");
    }
    const auto now = foundation::ReadEngineMilliseconds(services.clock);
    const auto duration = static_cast<std::int32_t>(now - state.previousMilliseconds);
    state.previousMilliseconds = now;
    state.durations.entries[state.currentPoint] = duration;
    ++state.currentPoint;
    state.actualMilliseconds = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(state.actualMilliseconds) + static_cast<std::uint32_t>(duration));
    const float recoveredFraction = state.expectedPoints > 0 && state.completedMilliseconds == 0
        ? pointFraction(state.durations.count, state.expectedPoints)
        : expectedFraction(state.completedMilliseconds, state.expectedMilliseconds);
    const float fraction = services.host.phaseFraction
        ? services.host.phaseFraction(services.host.context, recoveredFraction)
        : recoveredFraction;
    if (fractionNeedsDraw(fraction, state.lastFraction)) {
        DrawGameStartupProgress(fraction, elapsedSeconds(state.completedMilliseconds));
        std::memcpy(&state.lastFraction, &fraction, sizeof(float));
    }
}
void FinishGameStartupProgress() { //00438730
    auto& services = GameStartupProgressServices::Required();
    auto& state = services.state;
    if (state.filename.count <= 0 || state.filename.count == 1) return;
    for (auto& texture : state.textures) {
        if (texture) { texture->methods->Release(texture); texture = nullptr; }
    }
    if (state.currentPoint < state.durations.count)
        resizeDurations(state.durations, state.currentPoint);
    auto* file = services.foundation.Files().Open(track_storage::Text(state.filename), 6);
    if (file) {
        const auto count = state.durations.count;
        foundation::WriteFile(*file, &count, 4);
        foundation::WriteFile(*file, state.durations.entries,
            static_cast<std::int32_t>(static_cast<std::uint32_t>(state.durations.count) * 4u));
        services.foundation.Files().Close(file);
    }
    state.durations.release();
    track_storage::Release(state.filename);
    state.filename.characters = nullptr;
    state.filename.capacity = state.filename.count = 0;
    state.progressCallback = nullptr;
    GameStartupProgressPoint(); //native call after clearing the filename
}
void __stdcall DrawGameStartupProgress(float fraction, float) { //00438a84, second stack argument unused
    auto& services = GameStartupProgressServices::Required();
    const auto& state = services.state;
    if (state.filename.count <= 0 || state.filename.count == 1) return;
    namespace dx9 = dagor_native::dx9;
    dx9::CheckVideoDevice(services.device);
    services.engine.RenderFrame(0);
    std::uint32_t width, height;
    dx9::Methods(*services.device.driver).GetRenderTargetSize(services.device.driver, &width, &height);
    if (dx9::Methods(*services.device.driver).BeginScene(services.device.driver)) {
        float right, halfX, halfY;
        progressRectangle(fraction, static_cast<std::int32_t>(width),
            static_cast<std::int32_t>(height), right, halfX, halfY);
        if (services.host.drawRectangle) {
            services.host.drawRectangle(services.host.context, 8.25f, 472.5f,
                right, 474.5f, width, height, 0x50b4c8dc);
        } else {
            auto& font = GameGarageTextureCaptureServices::Required();
            fonts::PrepareGuiFontDrawing(font.font, font.fontDrawing, font.fontContext);
            fonts::SetGuiFontColor(font.fontDrawing, font.fontContext, 0x50b4c8dc);
            DrawGameFontTextureQuad(nullptr, nullptr, 8.25f, 472.5f, right, 474.5f,
                halfX, halfY, 1.0f, 0.0f, 0.0f, 1.0f);
        }
        dx9::Methods(*services.device.driver).EnableDepth(services.device.driver, 1);
    }
    dx9::Methods(*services.device.driver).EndScene(services.device.driver);
    dx9::Methods(*services.device.driver).Present(services.device.driver, true);
}
}
