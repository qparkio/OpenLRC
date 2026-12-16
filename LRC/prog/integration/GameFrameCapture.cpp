#include "GameApplicationFrame.h"
#include "game/GamePhysicalIniBindings.h"
#include "game/GameTrackStorage.h"
#include "game/GameVehicleNativeException.h"
#include "jpeg_image.h"
#include "tga_image.h"
#include <cstdarg>
#include <cstring>

namespace lrc::game {
namespace {
namespace dx=dagor_native::dx9;
using lrc_score_host::stringAllocator;
using lrc_score_host::temporaryAllocator;
GameApplicationFrameServices* captureOwner;
dx::InitializingDriver** captureDriverCell;
dx::VideoFramePainter** capturePainterCell;
std::uint32_t* captureShotCounterCell;
std::uint32_t* captureCubeCounterCell;
std::int32_t* captureJpegQualityCell;
std::uint32_t* capturePresentedCell;
std::uint32_t* captureLastTickCell;
NativeGameCamera* captureCameraBase;
NativeGameRenderModules* captureRenderModulesBase;

void __cdecl captureConsole(const char* format,...) {
    va_list arguments;va_start(arguments,format);
    try {
        console::VPrintConsole(captureOwner->console,console::CrtConsoleFormatting(),format,
            {reinterpret_cast<const unsigned char*>(arguments)});
    } catch (...) {va_end(arguments);throw;}
    va_end(arguments);
}
void __cdecl captureFatal(const char* format,...) {
    va_list arguments;va_start(arguments,format);
    try {captureOwner->foundation.Diagnostics().VFatal(1,format,
        reinterpret_cast<const unsigned char*>(arguments));}
    catch (...) {va_end(arguments);throw;}
    va_end(arguments);
}
void __fastcall captureDiagnostic(const char* source,std::int32_t line) {
    captureOwner->foundation.Diagnostics().SetContext(source,line);
}
const char* __cdecl captureDriverError() {
    auto& driver=captureOwner->video.Driver();
    return dx::Methods(*driver.current).GetDriverDiagnostic(driver.current);
}
std::uint32_t __cdecl captureMilliseconds() {
    return foundation::ReadEngineMilliseconds(captureOwner->foundation.Clock());
}
std::uint32_t __fastcall captureTga(const char* filename,const void* pixels,
    std::int32_t width,std::int32_t height,std::int32_t stride) {
    return dx::WriteTgaFile(dx::StdioTgaOutputFiles(),filename,pixels,width,height,stride);
}
std::uint8_t __fastcall captureJpeg(const void* pixels,std::int32_t width,
    std::int32_t height,std::int32_t stride,std::int32_t quality,const char* filename) {
    return dx::WriteJpegFile(captureOwner->video.ImageCodecs().jpeg,pixels,width,height,stride,quality,filename);
}
void __fastcall captureFormat(NativeScoreString* result,void*,std::int32_t initialSize,
    const char* format,const std::int32_t* arguments) {
    lrc_score_host::formatString(result,initialSize,format,arguments);
}
std::uint32_t __fastcall captureExists(const char* filename,std::uint32_t flags) {
    return captureOwner->foundation.Files().Exists(filename,flags);
}
void __fastcall capturePrepareModules(NativeGameRenderModules* modules,void*,std::int32_t elapsed) {
    PrepareGameRenderModules(*modules,elapsed);
}
void __fastcall captureBeforeModules(NativeGameRenderModules* modules) {BeforeDrawGameRenderModules(*modules);}
void __fastcall captureDrawModules(NativeGameRenderModules* modules) {DrawGameRenderModulePass(*modules);}
void __fastcall captureDestroyString(NativeScoreString* value) {track_storage::Release(*value);}
void __fastcall captureDestroyTab(const ScoreNativeTable<std::uint8_t>* value) {
    if(value->entries) value->allocator->methods->release(value->allocator,value->entries);
}
void __fastcall captureFreeAny(void* block) {captureOwner->foundation.Bridge().ReleaseAnyMemory(block);}
void* __cdecl captureMoveMemory(void* target,const void* source,std::uint32_t bytes) {
    return std::memmove(target,source,bytes);
}
#include "GameFrameCaptureUnwindActions.inc"
#include "GameFrameCaptureUnwindInfo.inc"
#include "GameFrameCaptureKernels.inc"
}
void BindGameFrameCapture(GameApplicationFrameServices& owner) noexcept {
    captureOwner=&owner;
    captureDriverCell=&owner.video.Driver().current;
    capturePainterCell=&owner.video.Painter();
    captureShotCounterCell=&owner.state.screenshotCounter;
    captureCubeCounterCell=&owner.state.cubeScreenshotCounter;
    captureJpegQualityCell=&owner.state.screenshotJpegQuality;
    capturePresentedCell=&owner.state.presented;
    captureLastTickCell=&owner.state.lastTick;
    captureCameraBase=&owner.state.camera;
    captureRenderModulesBase=&owner.state.renderModules;
}
void UnbindGameFrameCapture(GameApplicationFrameServices& owner) noexcept {
    if(captureOwner!=&owner) return;
    captureOwner=nullptr;captureDriverCell=nullptr;capturePainterCell=nullptr;
    captureShotCounterCell=nullptr;captureCubeCounterCell=nullptr;captureJpegQualityCell=nullptr;
    capturePresentedCell=nullptr;captureLastTickCell=nullptr;captureCameraBase=nullptr;
    captureRenderModulesBase=nullptr;
}
void CaptureGameScreenshot() {
    (void)GameApplicationFrameServices::Required();
    stringAllocator=captureOwner->foundation.Bridge().StringAllocator();
    captureNative0068f204();
}
void CaptureGameCubeScreenshot() {
    (void)GameApplicationFrameServices::Required();
    stringAllocator=captureOwner->foundation.Bridge().StringAllocator();
    temporaryAllocator=captureOwner->foundation.Bridge().TemporaryAllocator();
    captureNative0068f950();
}
}
#include "GameFrameCapture.lifted_thunks.inc"
