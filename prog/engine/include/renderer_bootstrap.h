#pragma once
#include "native_dx9_driver_dispatch.h"
#include "../recovery/foundation_diagnostics.h"
#include <array>

namespace dagor_native::dx9 {
struct RendererDiagnostics {
    void* context=nullptr;
    void (*setContext)(void*,const char*,std::int32_t)=nullptr;
    void (*fatalText)(void*,const char*,const char*)=nullptr;
    void (*fatalPair)(void*,const char*,const char*,const char*)=nullptr;
};
void ConnectRendererDiagnostics(RendererDiagnostics&,lrc::foundation::EngineDiagnostics&);

// Exact file-decoder boundary:714F7C TGA and77F3F8 JPEG. Both receive the
// allocator captured by699988; this wrapper does not substitute modern codecs.
struct RendererImageReaders {
    void* context=nullptr;
    Image32Header* (*tga)(void*,const char*,BufferAllocator&)=nullptr;
    Image32Header* (*jpeg)(void*,const char*,BufferAllocator&)=nullptr;
};
struct ImageTextureRuntime {
    InitializingDriver*& driver; //009B560C
    BufferAllocator*& temporary; //009B6A28, reloaded after decoder/driver calls
    RendererImageReaders readers;
    RendererDiagnostics diagnostics;
};
struct RendererImageNameOverflow {};
Image32Header* LoadRendererImage(RendererImageReaders&,const char*,BufferAllocator&); //00699988
Texture2DRecord* LoadRendererTexture(ImageTextureRuntime&,const char*,std::uint32_t flags,std::int32_t levels,std::uint8_t required); //00699A98
void ReleaseRendererTexture(Texture2DRecord*); //00699B94

class RendererCalibrationPlatform {
public:
    virtual ~RendererCalibrationPlatform()=default;
    virtual void Frequency(std::int64_t&)=0; //QueryPerformanceFrequency, BOOL ignored
    virtual std::uint64_t Cycles()=0; //RDTSC, twice, no inserted serialization
    virtual void Counter(std::int64_t&)=0; //QueryPerformanceCounter, BOOL ignored
    virtual std::uint32_t Milliseconds()=0; //timeGetTime, not GetTickCount
};
class Win32RendererCalibrationPlatform final:public RendererCalibrationPlatform {
public:
    void Frequency(std::int64_t&)override;
    std::uint64_t Cycles()override;
    void Counter(std::int64_t&)override;
    std::uint32_t Milliseconds()override;
};
struct RendererCalibration {
    std::uint8_t& initialized; //009A225C
    std::int32_t& cyclesPerMicrosecond; //0092D3A4, default1
    std::uint32_t& randomSeed; //0092D8F4, original shared LCG
    RendererCalibrationPlatform& platform;
};
void CalibrateRendererClock(RendererCalibration&); //00702B98

struct DebugRendererResources {
    ImageTextureRuntime& images;
    Texture2DRecord* (&faces)[4]; //009A10B4..C0
    std::int32_t& texturedDeclaration; //0092D008
    std::int32_t& coloredDeclaration; //0092D00C
    //Original VSD arrays0092D070 and0092D084. Kept writable like the image.
    std::array<std::uint32_t,5> texturedVsd{{0x20000000,0x40020000,0x40040005,0x40010007,0xffffffff}};
    std::array<std::uint32_t,4> coloredVsd{{0x20000000,0x40020000,0x40040005,0xffffffff}};
};
void InitializeDebugRenderer(DebugRendererResources&); //00680334
void ShutdownDebugRenderer(DebugRendererResources&); //0067EB0C
struct RendererModuleRuntime {
    DebugRendererResources& resources;
    RendererCalibration& calibration;
    std::int32_t& cycleScale; //0092D198, copy of0092D3A4 after calibration
    std::int32_t& timingMarker0; //0092D18C
    std::int32_t& timingMarker1; //0092D190
    std::int32_t& timingMarker2; //0092D194; these names do not infer consumers
};
const char* RendererModuleName(); //006CC4E8
void InitializeRendererModule(RendererModuleRuntime&); //006CC4F0
void ShutdownRendererModule(RendererModuleRuntime&); //006CC51C
} //namespace dagor_native::dx9
