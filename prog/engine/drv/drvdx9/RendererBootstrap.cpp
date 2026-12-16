#define _CRT_SECURE_NO_WARNINGS
#include "../../include/renderer_bootstrap.h"
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <mmsystem.h>
#include <intrin.h>
#include <cstring>

namespace dagor_native::dx9 {
namespace {
const DriverMethods& Methods(InitializingDriver* driver) {
    return *reinterpret_cast<const DriverMethods*>(driver->methods);
}

bool Extension(const char* text, const char* wanted) {
    for (unsigned i = 0; i < 4; ++i) {
        auto c = static_cast<unsigned char>(text[i]);
        if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
        if (c != static_cast<unsigned char>(wanted[i])) return false;
    }
    return true;
}
void SetContext(void* p,const char* file,std::int32_t line){static_cast<lrc::foundation::EngineDiagnostics*>(p)->SetContext(file,line);}
void FatalText(void* p,const char* format,const char* a){static_cast<lrc::foundation::EngineDiagnostics*>(p)->FatalWithShutdown(format,a);}
void FatalPair(void* p,const char* format,const char* a,const char* b){static_cast<lrc::foundation::EngineDiagnostics*>(p)->FatalWithShutdown(format,a,b);}
void ImageContext(ImageTextureRuntime& r,std::int32_t line){if(r.diagnostics.setContext)r.diagnostics.setContext(r.diagnostics.context,"../..\\prog/engine/core\\core_loadtex.cpp",line);}
void ImageFailure(ImageTextureRuntime& r,std::int32_t line,const char* format,const char* name){ImageContext(r,line);if(r.diagnostics.fatalText)r.diagnostics.fatalText(r.diagnostics.context,format,name);}
void DeclarationFailure(DebugRendererResources& r,std::int32_t line){
    auto& diagnostics=r.images.diagnostics;if(diagnostics.setContext)diagnostics.setContext(diagnostics.context,"../..\\prog/engine/core\\debug.cpp",line);
    auto* driver=r.images.driver;const char* error=Methods(driver).GetDriverDiagnostic(driver);
    if(diagnostics.fatalText)diagnostics.fatalText(diagnostics.context,"Driver3d error:\n%s",error);
}
std::int64_t SignedDifference(std::uint64_t a, std::uint64_t b) {
    const auto bits = a - b;
    std::int64_t result;
    std::memcpy(&result, &bits, sizeof(result));
    return result;
}
std::int32_t EstimateRate(std::int64_t cycles,std::int64_t ticks,std::int64_t frequency,std::int32_t previous){
    //Three signed FILD64 operands; elapsed stays extended across the compare
    //and second division. Neither MSVC long double nor two double quotients
    //preserve this contract. This narrow kernel uses no original code bytes.
#if defined(_MSC_VER) && defined(_M_IX86)
    const double million=1000000.0,zero=0.0;
    unsigned short oldControl,truncatingControl;
    __asm {
        fild ticks
        fild frequency
        fdivp st(1),st(0)
        fmul million
        fcom zero
        fnstsw ax
        sahf
        jbe keep_previous
        fild cycles
        fdiv st(0),st(1)
        fnstcw oldControl
        mov ax,oldControl
        or ax,0c00h
        mov truncatingControl,ax
        fldcw truncatingControl
        fistp previous
        fldcw oldControl
    keep_previous:
        fstp st(0)
    }
    return previous<1?1:previous;
#else
#error Renderer calibration currently requires the proven MSVC x86 x87 kernel.
#endif
}
}
void ConnectRendererDiagnostics(RendererDiagnostics& out,lrc::foundation::EngineDiagnostics& diagnostics){out={&diagnostics,SetContext,FatalText,FatalPair};}
Image32Header* LoadRendererImage(RendererImageReaders& readers, const char* name, BufferAllocator& allocator) {
    const auto length = std::strlen(name);
    if (length > 4) {
        if (Extension(name + length - 4, ".tga")) return readers.tga(readers.context, name, allocator);
        if (Extension(name + length - 4, ".jpg")) return readers.jpeg(readers.context, name, allocator);
    }
    //The original two local256-byte copies are unchecked. This explicit
    //malformed-input boundary leaves the valid native filename behavior intact.
    if (length > 251) throw RendererImageNameOverflow{};
    char filename[256];
    std::strcpy(filename, name);
    std::strcat(filename, ".tga");
    if (auto* image = readers.tga(readers.context, filename, allocator)) return image;
    std::strcpy(filename, name);
    std::strcat(filename, ".jpg");
    return readers.jpeg(readers.context, filename, allocator);
}
Texture2DRecord* LoadRendererTexture(ImageTextureRuntime& r, const char* name, std::uint32_t flags,
                                   std::int32_t levels, std::uint8_t required) {
    if (!r.driver) {
        if (required) ImageFailure(r, 91, "create_tex(\"%s\"): Driver3d not initialized", name);
        return nullptr;
    }
    auto* image = LoadRendererImage(r.readers, name, *r.temporary);
    if (!image) {
        if (required) ImageFailure(r, 96, "Error loading texture \"%s\"", name);
        return nullptr;
    }
    auto* driver = r.driver;
    auto* texture = Methods(driver).CreateTextureImage(driver, image, 0, 0, flags, levels);
    auto* allocator = r.temporary;
    allocator->release(allocator->context, image);
    if (texture) return texture;
    if (required) {
        ImageContext(r, 103);
        driver = r.driver;
        const char* error = Methods(driver).GetDriverDiagnostic(driver);
        if (r.diagnostics.fatalPair)
            r.diagnostics.fatalPair(r.diagnostics.context, "Error creating texture \"%s\":\n%s", name, error);
    }
    return nullptr;
}
void ReleaseRendererTexture(Texture2DRecord* texture){if(texture)texture->methods->Release(texture);}
void CalibrateRendererClock(RendererCalibration& r) {
    if (r.initialized) return;
    r.initialized = 1;
    std::int64_t frequency, startCounter, endCounter;
    r.platform.Frequency(frequency);
    const auto startCycles = r.platform.Cycles();
    r.platform.Counter(startCounter);
    const auto startMilliseconds = r.platform.Milliseconds();
    while (std::uint32_t(r.platform.Milliseconds() - startMilliseconds) < 300)
        r.randomSeed = r.randomSeed * 0x41c64e6du + 0x3039u;
    const auto elapsedCycles = SignedDifference(r.platform.Cycles(), startCycles);
    r.platform.Counter(endCounter);
    const auto elapsedTicks = SignedDifference(static_cast<std::uint64_t>(endCounter),
                                               static_cast<std::uint64_t>(startCounter));
    r.cyclesPerMicrosecond = EstimateRate(elapsedCycles, elapsedTicks, frequency, r.cyclesPerMicrosecond);
}
void ShutdownDebugRenderer(DebugRendererResources& r) {
    for (auto& face : r.faces) {
        if (face) {
            ReleaseRendererTexture(face);
            face = nullptr;
        }
    }
    auto* driver = r.images.driver;
    Methods(driver).ReleaseVertexDeclaration(driver, r.texturedDeclaration);
    r.texturedDeclaration = 0;
    driver = r.images.driver;
    Methods(driver).ReleaseVertexDeclaration(driver, r.coloredDeclaration);
    r.coloredDeclaration = 0;
}
void InitializeDebugRenderer(DebugRendererResources& r) {
    ShutdownDebugRenderer(r);
    for (unsigned i = 0; i < 4; ++i) {
        char name[9] = "ui/face0";
        name[7] = static_cast<char>('0' + i);
        r.faces[i] = LoadRendererTexture(r.images, name, 0xa0, 0, 0);
    }
    auto* driver = r.images.driver;
    r.texturedDeclaration = Methods(driver).CreateVertexDeclaration(driver, r.texturedVsd.data());
    if (r.texturedDeclaration == -1) DeclarationFailure(r, 130);
    driver = r.images.driver;
    r.coloredDeclaration = Methods(driver).CreateVertexDeclaration(driver, r.coloredVsd.data());
    if (r.coloredDeclaration == -1) DeclarationFailure(r, 132);
}
const char* RendererModuleName(){return "debug3d";}
void InitializeRendererModule(RendererModuleRuntime& r) {
    InitializeDebugRenderer(r.resources);
    CalibrateRendererClock(r.calibration);
    r.cycleScale = r.calibration.cyclesPerMicrosecond;
    r.timingMarker0 = -1;
    r.timingMarker1 = -1;
    r.timingMarker2 = -1;
}
void ShutdownRendererModule(RendererModuleRuntime& r){ShutdownDebugRenderer(r.resources);}
void Win32RendererCalibrationPlatform::Frequency(std::int64_t& value){::QueryPerformanceFrequency(reinterpret_cast<LARGE_INTEGER*>(&value));}
std::uint64_t Win32RendererCalibrationPlatform::Cycles(){return __rdtsc();}
void Win32RendererCalibrationPlatform::Counter(std::int64_t& value){::QueryPerformanceCounter(reinterpret_cast<LARGE_INTEGER*>(&value));}
std::uint32_t Win32RendererCalibrationPlatform::Milliseconds(){return ::timeGetTime();}
} //namespace dagor_native::dx9
