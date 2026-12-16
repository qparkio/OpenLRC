#pragma once
#include "native_dx9.h"

namespace dagor_native::textures {
// The encoder works in quantized RGB565 coordinates. Alpha retains eight bits.
struct DxtColor {std::int32_t red,green,blue,alpha;};
using DxtEndpointSelector=void (*)(const DxtColor* sixteen,DxtColor& first,DxtColor& second);
enum class DxtCompression:std::int32_t {Dxt1=0,Dxt3=1};
enum class DxtQuality:std::int32_t {FarthestPair=0,Magnitude=1,MeanAndFarthestBrighter=2};
void SelectDxtEndpointsByMagnitude(const DxtColor*,DxtColor&,DxtColor&); //00585DE0
void SelectDxtEndpointsByFarthestPair(const DxtColor*,DxtColor&,DxtColor&); //00585F10
void SelectDxtEndpointsFromMean(const DxtColor*,DxtColor&,DxtColor&); //005860A0

// Explicit relocation of the original process globals. This is host state,
// not a replacement native object/vtable. The original selector starts null;
// CompressDxtDds installs it before entering the block encoder.
struct DxtEncoderState {
    std::uint8_t initialized=0; //00932C20, lazy bits1/2/4
    DxtColor palette[4]{}; //00932C40..7F
    DxtColor first{},second{}; //00932C80..9F
    DxtEndpointSelector selectEndpoints=nullptr; //00932CA0
};
void EncodeDxtColorBlock(DxtEncoderState&,void* eightBytes,const DxtColor* sixteen); //00586D68
// Tight BGRA source rows. Sub-four blocks contain zero in unused positions;
// larger nonmultiples of four use the native truncated block count.
void EncodeDxtImage(DxtEncoderState&,DxtCompression,const void* pixels,
    std::int32_t width,std::int32_t height,void* destination); //00586A60

enum class DxtEncoderFailure {NonPowerOfTwoDimensions,UnsupportedQuality,UnsupportedCompression};
struct DxtEncoderRuntime {
    DxtEncoderState state;
    dx9::BufferAllocator temporaryAllocator; //009B6A28, allocate+10/release+24
    void* callbackContext=nullptr;
    //79429C diagnostic boundary; the native body continues if the report returns.
    void (*report)(void*,DxtEncoderFailure,std::int32_t width,std::int32_t height)=nullptr;
    //Original GetTickCount IAT8F9140; every return value is discarded.
    void (*sampleClock)(void*)=nullptr;
};
//0058630C. Native pitch is accepted but unused. Caller owns the returned DDS.
// Small dimensions may write beyond the nominal allocation size; temporary
// allocation failure after the DDS allocation is unchecked in the original.
// Required backing storage and outputSize must remain readable/writable.
std::uint32_t* CompressDxtDds(DxtEncoderRuntime&,DxtCompression,const void* pixels,
    std::int32_t pitch,std::int32_t width,std::int32_t height,std::int32_t levels,
    std::uint32_t* outputSize,DxtQuality);
//Adapter for HdrTextureRuntime::compressDxt; context points to DxtEncoderRuntime.
const std::uint32_t* DxtImageCompressor(void*,std::int32_t,const void*,std::int32_t,
    std::int32_t,std::int32_t,std::int32_t,std::uint32_t*,std::int32_t);
static_assert(sizeof(DxtColor)==16,"native quantized color");
} //namespace dagor_native::textures
