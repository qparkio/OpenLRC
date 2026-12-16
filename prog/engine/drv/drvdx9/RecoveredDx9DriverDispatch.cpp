#include "../../include/native_dx9_driver_dispatch.h"
#include <cassert>
#include <cstring>
namespace dagor_native::dx9 {
namespace {
DriverDispatchRuntime* activeDispatch=nullptr;
DriverDispatchRuntime& Active(){assert(activeDispatch);return *activeDispatch;}
std::uint32_t FloatBits(float value){std::uint32_t bits;std::memcpy(&bits,&value,4);return bits;}
// MSVC x86 free-function thiscall thunks use fastcall's otherwise-unused EDX
// argument. Static assertions and the native oracle verify every slot/cleanup.
#if defined(_MSC_VER) && defined(_M_IX86)
#define DRIVER_THUNK __fastcall
#define DRIVER_EDX ,void*
#else
#define DRIVER_THUNK LRC_DX9_THISCALL
#define DRIVER_EDX
#endif
// 0x007E1148, original Driver3d+000
void DRIVER_THUNK DispatchDestroyDriverIfPresent(InitializingDriver* self DRIVER_EDX) {
    dx9::DestroyDriverIfPresent(reinterpret_cast<DeviceStateDriver*>(self));
}
// 0x007E0F84, original Driver3d+004
const char* DRIVER_THUNK DispatchGetDriverName(InitializingDriver* DRIVER_EDX) {
    auto& r=Active();
    return dx9::GetDriverName(r.strings);
}
// 0x007E21DC, original Driver3d+008
const char* DRIVER_THUNK DispatchGetDriverVersion(InitializingDriver* DRIVER_EDX) {
    auto& r=Active();
    return dx9::GetDriverVersion(*r.lifetime->initialization->creation);
}
// 0x007E21D4, original Driver3d+00C
const char* DRIVER_THUNK DispatchGetDriverAdapterName(InitializingDriver* DRIVER_EDX) {
    auto& r=Active();
    return dx9::GetDriverAdapterName(*r.lifetime->initialization->creation);
}
// 0x007E2194, original Driver3d+010
const char* DRIVER_THUNK DispatchGetDriverDiagnostic(InitializingDriver* DRIVER_EDX) {
    auto& r=Active();
    return dx9::GetDriverDiagnostic(r.diagnostic);
}
// 0x007E1714, original Driver3d+014
std::uint32_t DRIVER_THUNK DispatchInitializeDriver(InitializingDriver* self DRIVER_EDX,void* instance,DriverWindowCallback callback,std::uint8_t* windowed,const char* className,std::int32_t showCommand,void** window,void* deviceWindow,void* icon,const char* title,DeviceCreationPolicy* policy,const WindowRectangle* rectangle) {
    auto& r=Active();
    const DriverInitializationArguments arguments{instance,callback,windowed,className,showCommand,window,deviceWindow,icon,title,policy,rectangle};
    return dx9::InitializeDriver(*r.lifetime->initialization,self,arguments);
}
// 0x007E1158, original Driver3d+018
void DRIVER_THUNK DispatchDetachDriverWindow(InitializingDriver* DRIVER_EDX,void* window) {
    auto& r=Active();
    dx9::DetachDriverWindow(*r.Resources().readback,window);
}
// 0x007E1180, original Driver3d+01C
Device9* DRIVER_THUNK DispatchGetDriverDevice(InitializingDriver* DRIVER_EDX) {
    auto& r=Active();
    return dx9::GetDriverDevice(r.Resources());
}
// 0x007E1178, original Driver3d+020
DriverCapabilities* DRIVER_THUNK DispatchGetDriverCapabilities(InitializingDriver* DRIVER_EDX) {
    auto& r=Active();
    return dx9::GetDriverCapabilities(*r.lifetime->initialization->creation);
}
// 0x007E7BC0, original Driver3d+024
std::uint32_t DRIVER_THUNK DispatchExecuteDriverCommand(InitializingDriver* self DRIVER_EDX,std::uint32_t command,void* argument1,void* argument2,void* argument3) {
    auto& r=Active();
    return dx9::ExecuteDriverCommand(*r.commands,*self,command,argument1,argument2,argument3);
}
// 0x007E7544, original Driver3d+028
std::uint32_t DRIVER_THUNK DispatchIsDeviceLost(InitializingDriver* DRIVER_EDX,std::int32_t* mayReset) {
    auto& r=Active();
    return dx9::IsDeviceLost(*r.Resources().blocks->state->render,mayReset);
}
// 0x007E72E8, original Driver3d+02C
std::uint32_t DRIVER_THUNK DispatchResetDevice(InitializingDriver* DRIVER_EDX) {
    auto& r=Active();
    return dx9::ResetDevice(*r.reset);
}
// 0x007E7E48, original Driver3d+030
std::uint32_t DRIVER_THUNK DispatchSupportsTexture2D(InitializingDriver* DRIVER_EDX,std::uint32_t argument1) {
    auto& r=Active();
    return dx9::SupportsTexture2D(*r.Resources().support,argument1);
}
// 0x007E7EA0, original Driver3d+034
std::uint32_t DRIVER_THUNK DispatchSameTexture2DFormat(InitializingDriver* DRIVER_EDX,std::uint32_t argument1,std::uint32_t argument2) {
    auto& r=Active();
    return dx9::SameTexture2DFormat(*r.Resources().support,argument1,argument2);
}
// 0x007E80AC, original Driver3d+038
std::uint32_t DRIVER_THUNK DispatchSupportsCubeTexture(InitializingDriver* DRIVER_EDX,std::uint32_t argument1) {
    auto& r=Active();
    return dx9::SupportsCubeTexture(*r.Resources().support,argument1);
}
// 0x007E8104, original Driver3d+03C
std::uint32_t DRIVER_THUNK DispatchSameCubeTextureFormat(InitializingDriver* DRIVER_EDX,std::uint32_t argument1,std::uint32_t argument2) {
    auto& r=Active();
    return dx9::SameCubeTextureFormat(*r.Resources().support,argument1,argument2);
}
// 0x007E8310, original Driver3d+040
std::uint32_t DRIVER_THUNK DispatchSupportsVolumeTexture(InitializingDriver* DRIVER_EDX,std::uint32_t argument1) {
    auto& r=Active();
    return dx9::SupportsVolumeTexture(*r.Resources().support,argument1);
}
// 0x007E8368, original Driver3d+044
std::uint32_t DRIVER_THUNK DispatchSameVolumeTextureFormat(InitializingDriver* DRIVER_EDX,std::uint32_t argument1,std::uint32_t argument2) {
    auto& r=Active();
    return dx9::SameVolumeTextureFormat(*r.Resources().support,argument1,argument2);
}
// 0x007F1B10, original Driver3d+048
Texture2DRecord* DRIVER_THUNK DispatchCreateTextureImage(InitializingDriver* self DRIVER_EDX,Image32Header* image,std::int32_t width,std::int32_t height,std::uint32_t flags,std::int32_t levels) {
    auto& r=Active();
    return dx9::CreateTextureImage(*r.Resources().textures,*r.commands->pixels,r.Resources().support->texture2D,reinterpret_cast<void*>(self->field4),image,width,height,flags,levels);
}
// 0x007E8498, original Driver3d+04C
TextureResourceRecord* DRIVER_THUNK DispatchCreateTextureDds(InitializingDriver* self DRIVER_EDX,const void* data,std::uint32_t bytes,std::uint32_t flags,std::int32_t levels,std::int32_t skipLevels) {
    auto& r=Active();
    return dx9::CreateTextureDds(*r.Resources().textures,reinterpret_cast<void*>(self->field4),data,bytes,flags,levels,skipLevels);
}
// 0x007E9AF4, original Driver3d+050
CubeTextureRecord* DRIVER_THUNK DispatchCreateCubeTexture(InitializingDriver* self DRIVER_EDX,std::int32_t edge,std::uint32_t flags,std::int32_t levels) {
    auto& r=Active();
    return dx9::CreateCubeTexture(*r.cube,r.Resources().support->cube,reinterpret_cast<void*>(self->field4),edge,flags,levels);
}
// 0x007E9FA8, original Driver3d+054
VolumeTextureRecord* DRIVER_THUNK DispatchCreateVolumeTexture(InitializingDriver* self DRIVER_EDX,std::int32_t width,std::int32_t height,std::int32_t depth,std::uint32_t flags,std::int32_t levels) {
    auto& r=Active();
    return dx9::CreateVolumeTexture(*r.volume,r.Resources().support->volume,reinterpret_cast<void*>(self->field4),width,height,depth,flags,levels);
}
// 0x007EA634, original Driver3d+058
std::uint32_t DRIVER_THUNK DispatchBindTexture(InitializingDriver* DRIVER_EDX,std::uint32_t stage,TextureResourceRecord* argument2) {
    auto& r=Active();
    return dx9::BindTexture(*r.Resources().textures->shared,stage,argument2);
}
// 0x007EAD48, original Driver3d+05C
std::uint32_t DRIVER_THUNK DispatchSetTextureCoordinateIndex(InitializingDriver* DRIVER_EDX,std::uint32_t stage,std::uint32_t argument2) {
    auto& r=Active();
    return dx9::SetTextureCoordinateIndex(*r.Resources().textures->shared,stage,argument2);
}
// 0x007EADA4, original Driver3d+060
std::uint32_t DRIVER_THUNK DispatchSetTextureTransformFlags(InitializingDriver* DRIVER_EDX,std::uint32_t stage,std::uint32_t argument2) {
    auto& r=Active();
    return dx9::SetTextureTransformFlags(*r.Resources().textures->shared,stage,argument2);
}
// 0x007EAFB8, original Driver3d+064
std::uint32_t DRIVER_THUNK DispatchSetTextureColorOperation(InitializingDriver* DRIVER_EDX,std::uint32_t stage,std::uint32_t argument2) {
    auto& r=Active();
    return dx9::SetTextureColorOperation(*r.Resources().textures->shared,stage,argument2);
}
// 0x007EB020, original Driver3d+068
std::uint32_t DRIVER_THUNK DispatchSetTextureColorArgument1(InitializingDriver* DRIVER_EDX,std::uint32_t stage,std::uint32_t argument2) {
    auto& r=Active();
    return dx9::SetTextureColorArgument1(*r.Resources().textures->shared,stage,argument2);
}
// 0x007EB06C, original Driver3d+06C
std::uint32_t DRIVER_THUNK DispatchSetTextureColorArgument2(InitializingDriver* DRIVER_EDX,std::uint32_t stage,std::uint32_t argument2) {
    auto& r=Active();
    return dx9::SetTextureColorArgument2(*r.Resources().textures->shared,stage,argument2);
}
// 0x007EB0B8, original Driver3d+070
std::uint32_t DRIVER_THUNK DispatchSetTextureColorArgument0(InitializingDriver* DRIVER_EDX,std::uint32_t stage,std::uint32_t argument2) {
    auto& r=Active();
    return dx9::SetTextureColorArgument0(*r.Resources().textures->shared,stage,argument2);
}
// 0x007EAE00, original Driver3d+074
std::uint32_t DRIVER_THUNK DispatchSetBumpEnvironmentRow0(InitializingDriver* DRIVER_EDX,std::uint32_t stage,float x,float y) {
    auto& r=Active();
    return dx9::SetBumpEnvironmentRow0(*r.Resources().textures->shared,stage,FloatBits(x),FloatBits(y));
}
// 0x007EAE90, original Driver3d+078
std::uint32_t DRIVER_THUNK DispatchSetBumpEnvironmentRow1(InitializingDriver* DRIVER_EDX,std::uint32_t stage,float x,float y) {
    auto& r=Active();
    return dx9::SetBumpEnvironmentRow1(*r.Resources().textures->shared,stage,FloatBits(x),FloatBits(y));
}
// 0x007EAF20, original Driver3d+07C
std::uint32_t DRIVER_THUNK DispatchSetBumpLuminanceScale(InitializingDriver* DRIVER_EDX,std::uint32_t stage,float value) {
    auto& r=Active();
    return dx9::SetBumpLuminanceScale(*r.Resources().textures->shared,stage,FloatBits(value));
}
// 0x007EAF6C, original Driver3d+080
std::uint32_t DRIVER_THUNK DispatchSetBumpLuminanceOffset(InitializingDriver* DRIVER_EDX,std::uint32_t stage,float value) {
    auto& r=Active();
    return dx9::SetBumpLuminanceOffset(*r.Resources().textures->shared,stage,FloatBits(value));
}
// 0x007EB104, original Driver3d+084
std::uint32_t DRIVER_THUNK DispatchSetTextureAlphaOperation(InitializingDriver* DRIVER_EDX,std::uint32_t stage,std::uint32_t argument2) {
    auto& r=Active();
    return dx9::SetTextureAlphaOperation(*r.Resources().textures->shared,stage,argument2);
}
// 0x007EB150, original Driver3d+088
std::uint32_t DRIVER_THUNK DispatchSetTextureAlphaArgument1(InitializingDriver* DRIVER_EDX,std::uint32_t stage,std::uint32_t argument2) {
    auto& r=Active();
    return dx9::SetTextureAlphaArgument1(*r.Resources().textures->shared,stage,argument2);
}
// 0x007EB19C, original Driver3d+08C
std::uint32_t DRIVER_THUNK DispatchSetTextureAlphaArgument2(InitializingDriver* DRIVER_EDX,std::uint32_t stage,std::uint32_t argument2) {
    auto& r=Active();
    return dx9::SetTextureAlphaArgument2(*r.Resources().textures->shared,stage,argument2);
}
// 0x007EB1E8, original Driver3d+090
std::uint32_t DRIVER_THUNK DispatchSetTextureAlphaArgument0(InitializingDriver* DRIVER_EDX,std::uint32_t stage,std::uint32_t argument2) {
    auto& r=Active();
    return dx9::SetTextureAlphaArgument0(*r.Resources().textures->shared,stage,argument2);
}
// 0x007EB234, original Driver3d+094
std::uint32_t DRIVER_THUNK DispatchSetTextureResultArgument(InitializingDriver* DRIVER_EDX,std::uint32_t stage,std::uint32_t argument2) {
    auto& r=Active();
    return dx9::SetTextureResultArgument(*r.Resources().textures->shared,stage,argument2);
}
// 0x007EB280, original Driver3d+098
std::uint32_t DRIVER_THUNK DispatchSetTextureFactor(InitializingDriver* DRIVER_EDX,std::uint32_t argument1) {
    auto& r=Active();
    return dx9::SetTextureFactor(*r.Resources().textures->shared,argument1);
}
// 0x007EA508, original Driver3d+09C
std::uint32_t DRIVER_THUNK DispatchCopyTextureSurface(InitializingDriver* DRIVER_EDX,TextureResourceRecord* source,TextureResourceRecord* destination) {
    auto& r=Active();
    return dx9::CopyTextureSurface(*r.Resources().textures->shared,source,destination);
}
// 0x007EB2C8, original Driver3d+0A0
std::uint32_t DRIVER_THUNK DispatchValidateTextureStages(InitializingDriver* DRIVER_EDX) {
    auto& r=Active();
    return dx9::ValidateTextureStages(*r.Resources().textures->shared);
}
// 0x007EB2EC, original Driver3d+0A4
std::int32_t DRIVER_THUNK DispatchAllocatePalette(InitializingDriver* DRIVER_EDX,const std::uint32_t* entries) {
    auto& r=Active();
    return dx9::AllocatePalette(*r.Resources().textures->shared,entries);
}
// 0x007EB4C4, original Driver3d+0A8
std::uint32_t DRIVER_THUNK DispatchSetPalette(InitializingDriver* DRIVER_EDX,std::int32_t index,const std::uint32_t* entries) {
    auto& r=Active();
    return dx9::SetPalette(*r.Resources().textures->shared,index,entries);
}
// 0x007EB56C, original Driver3d+0AC
void DRIVER_THUNK DispatchReleasePalette(InitializingDriver* DRIVER_EDX,std::int32_t index) {
    auto& r=Active();
    dx9::ReleasePalette(*r.Resources().textures->shared,index);
}
// 0x007EB58C, original Driver3d+0B0
std::uint32_t DRIVER_THUNK DispatchSetCurrentTexturePalette(InitializingDriver* DRIVER_EDX,std::int32_t index) {
    auto& r=Active();
    return dx9::SetCurrentTexturePalette(*r.Resources().textures->shared,index);
}
// 0x007EB5F8, original Driver3d+0B4
void DRIVER_THUNK DispatchEvictManagedTextures(InitializingDriver* DRIVER_EDX,std::uint32_t ignored) {
    auto& r=Active();
    dx9::EvictManagedTextures(*r.Resources().textures->shared,ignored);
}
// 0x007F2EFC, original Driver3d+0B8
std::int32_t DRIVER_THUNK DispatchCreatePixelProgram(InitializingDriver* DRIVER_EDX,const std::uint32_t* argument1,std::int32_t argument2) {
    auto& r=Active();
    return dx9::CreatePixelProgram(*r.Resources().pixel,argument1,argument2);
}
// 0x007F7B80, original Driver3d+0BC
void DRIVER_THUNK DispatchReleasePixelProgram(InitializingDriver* DRIVER_EDX,std::int32_t argument1) {
    auto& r=Active();
    dx9::ReleasePixelProgram(*r.Resources().pixel,argument1);
}
// 0x007F7C9C, original Driver3d+0C0
std::uint32_t DRIVER_THUNK DispatchBindPixelProgram(InitializingDriver* DRIVER_EDX,std::int32_t argument1) {
    auto& r=Active();
    return dx9::BindPixelProgram(*r.Resources().pixel,argument1);
}
// 0x007F7D84, original Driver3d+0C4
std::uint32_t DRIVER_THUNK DispatchSetPixelProgramConstant(InitializingDriver* self DRIVER_EDX,std::uint32_t argument1,float red,float g,float b,float a) {
    return dx9::SetPixelProgramConstant(reinterpret_cast<PixelConstantDriver*>(self),argument1,red,g,b,a);
}
// 0x007F7D28, original Driver3d+0C8
std::uint32_t DRIVER_THUNK DispatchSetPixelProgramConstants(InitializingDriver* DRIVER_EDX,std::uint32_t argument1,const float* argument2,std::uint32_t argument3) {
    auto& r=Active();
    return dx9::SetPixelProgramConstants(*r.Resources().pixel,argument1,argument2,argument3);
}
// 0x007F8CB8, original Driver3d+0CC
VertexBufferRecord* DRIVER_THUNK DispatchCreateVertexBuffer(InitializingDriver* self DRIVER_EDX,std::uint32_t fvf,std::uint32_t size,std::uint32_t flags) {
    auto& r=Active();
    return dx9::CreateVertexBuffer(*r.Resources().buffers,self,fvf,size,flags);
}
// 0x007F9120, original Driver3d+0D0
IndexBufferRecord* DRIVER_THUNK DispatchCreateIndexBuffer(InitializingDriver* self DRIVER_EDX,std::uint32_t size,std::uint32_t flags) {
    auto& r=Active();
    return dx9::CreateIndexBuffer(*r.Resources().buffers,self,size,flags);
}
// 0x007E664C, original Driver3d+0D4
std::uint32_t DRIVER_THUNK DispatchApplySavedRenderTarget(InitializingDriver* self DRIVER_EDX,const SavedRenderTarget* argument1) {
    return dx9::ApplySavedRenderTarget(reinterpret_cast<TargetDriver*>(self),*argument1);
}
// 0x007E6248, original Driver3d+0D8
std::uint32_t DRIVER_THUNK DispatchSetTextureRenderTarget(InitializingDriver* DRIVER_EDX,std::uint32_t slot,Texture2DRecord* argument2,std::uint32_t level,std::uint8_t depthEnabled) {
    auto& r=Active();
    return dx9::SetTextureRenderTarget(*r.Resources().targets,slot,argument2,level,depthEnabled);
}
// 0x007E647C, original Driver3d+0DC
std::uint32_t DRIVER_THUNK DispatchSetCubeRenderTarget(InitializingDriver* DRIVER_EDX,CubeTextureRecord* argument1,std::uint32_t face,std::uint32_t level,std::uint32_t depthEnabled) {
    auto& r=Active();
    return dx9::SetCubeRenderTarget(*r.Resources().targets,argument1,face,level,depthEnabled);
}
// 0x007E6220, original Driver3d+0E0
std::uint32_t DRIVER_THUNK DispatchSetPrimaryTextureRenderTarget(InitializingDriver* self DRIVER_EDX,Texture2DRecord* argument1,std::uint32_t level,std::uint32_t depthEnabled) {
    return dx9::SetPrimaryTextureRenderTarget(reinterpret_cast<TargetDriver*>(self),argument1,level,depthEnabled);
}
// 0x007E6190, original Driver3d+0E4
std::uint32_t DRIVER_THUNK DispatchRestoreBackbuffer(InitializingDriver* DRIVER_EDX) {
    auto& r=Active();
    return dx9::RestoreBackbuffer(*r.Resources().targets);
}
// 0x007E6620, original Driver3d+0E8
void DRIVER_THUNK DispatchSaveRenderTarget(InitializingDriver* DRIVER_EDX,SavedRenderTarget* argument1) {
    auto& r=Active();
    dx9::SaveRenderTarget(*r.Resources().targets,*argument1);
}
// 0x007E6600, original Driver3d+0EC
std::uint32_t DRIVER_THUNK DispatchGetRenderTargetSize(InitializingDriver* DRIVER_EDX,std::uint32_t* width,std::uint32_t* height) {
    auto& r=Active();
    return dx9::GetRenderTargetSize(*r.Resources().targets,*width,*height);
}
// 0x007E1188, original Driver3d+0F0
void* DRIVER_THUNK DispatchCaptureBackbuffer(InitializingDriver* DRIVER_EDX,std::int32_t* width,std::int32_t* height,std::int32_t* pitch,std::uint32_t* reservedOutput) {
    auto& r=Active();
    return dx9::CaptureBackbuffer(*r.Resources().readback,*width,*height,*pitch,*reservedOutput);
}
// 0x007E1344, original Driver3d+0F4
void DRIVER_THUNK DispatchReleaseBackbufferCapture(InitializingDriver* DRIVER_EDX) {
    auto& r=Active();
    dx9::ReleaseBackbufferCapture(*r.Resources().readback);
}
// 0x007E137C, original Driver3d+0F8
void* DRIVER_THUNK DispatchCaptureFrontbuffer(InitializingDriver* self DRIVER_EDX,std::int32_t* width,std::int32_t* height,std::int32_t* pitch) {
    auto& r=Active();
    return dx9::CaptureFrontbuffer(*r.Resources().readback,reinterpret_cast<ReadbackDriver*>(self),*width,*height,*pitch);
}
// 0x007E1574, original Driver3d+0FC
void DRIVER_THUNK DispatchReleaseFrontbufferCapture(InitializingDriver* DRIVER_EDX) {
    auto& r=Active();
    dx9::ReleaseFrontbufferCapture(*r.Resources().readback);
}
// 0x007E67A8, original Driver3d+100
std::uint32_t DRIVER_THUNK DispatchSetAffineTransform(InitializingDriver* DRIVER_EDX,std::uint32_t argument1,const AffineTransform* argument2) {
    auto& r=Active();
    return dx9::SetAffineTransform(*r.lifetime->transforms,argument1,argument2);
}
// 0x007E66BC, original Driver3d+104
std::uint32_t DRIVER_THUNK DispatchSetMatrixTransform(InitializingDriver* DRIVER_EDX,std::uint32_t argument1,const MatrixTransform* argument2) {
    auto& r=Active();
    return dx9::SetMatrixTransform(*r.lifetime->transforms,argument1,argument2);
}
// 0x007E6868, original Driver3d+108
std::uint32_t DRIVER_THUNK DispatchGetAffineTransform(InitializingDriver* DRIVER_EDX,std::uint32_t argument1,AffineTransform* argument2) {
    auto& r=Active();
    return dx9::GetAffineTransform(*r.lifetime->transforms,argument1,argument2);
}
// 0x007E6738, original Driver3d+10C
std::uint32_t DRIVER_THUNK DispatchGetMatrixTransform(InitializingDriver* DRIVER_EDX,std::uint32_t argument1,MatrixTransform* argument2) {
    auto& r=Active();
    return dx9::GetMatrixTransform(*r.lifetime->transforms,argument1,argument2);
}
// 0x007E690C, original Driver3d+110
void DRIVER_THUNK DispatchGetWorldView(InitializingDriver* self DRIVER_EDX,AffineTransform* argument2) {
    auto& r=Active();
    dx9::GetWorldView(*r.lifetime->transforms,reinterpret_cast<TransformDriver*>(self),argument2);
}
// 0x007E6C3C, original Driver3d+114
void DRIVER_THUNK DispatchGetWorldViewProjection(InitializingDriver* self DRIVER_EDX,MatrixTransform* argument2,float* optionalExtents) {
    auto& r=Active();
    dx9::GetWorldViewProjection(*r.lifetime->transforms,reinterpret_cast<TransformDriver*>(self),argument2,optionalExtents);
}
// 0x007E7028, original Driver3d+118
std::uint32_t DRIVER_THUNK DispatchSetPerspective(InitializingDriver* DRIVER_EDX,float scaleX,float scaleY,float nearPlane,float farPlane) {
    auto& r=Active();
    return dx9::SetPerspective(*r.lifetime->transforms,scaleX,scaleY,nearPlane,farPlane);
}
// 0x007E7104, original Driver3d+11C
std::uint32_t DRIVER_THUNK DispatchGetPerspective(InitializingDriver* DRIVER_EDX,float* scaleX,float* scaleY,float* nearPlane,float* farPlane) {
    auto& r=Active();
    return dx9::GetPerspective(*r.lifetime->transforms,scaleX,scaleY,nearPlane,farPlane);
}
// 0x007E7164, original Driver3d+120
std::uint32_t DRIVER_THUNK DispatchSetViewport(InitializingDriver* DRIVER_EDX,std::uint32_t x,std::uint32_t y,std::uint32_t width,std::uint32_t height,float minimumZ,float maximumZ) {
    auto& r=Active();
    const Viewport9 viewport{x,y,width,height,minimumZ,maximumZ};
    return dx9::SetViewport(*r.Resources().blocks->state->render,viewport);
}
// 0x007E71E0, original Driver3d+124
std::uint32_t DRIVER_THUNK DispatchGetViewport(InitializingDriver* DRIVER_EDX,std::uint32_t* x,std::uint32_t* y,std::uint32_t* width,std::uint32_t* height,float* minimumZ,float* maximumZ) {
    auto& r=Active();
    Viewport9 viewport;
    if(!dx9::GetViewport(*r.Resources().blocks->state->render,viewport))return 0;
    *x=viewport.x;*y=viewport.y;*width=viewport.width;*height=viewport.height;
    *minimumZ=viewport.minDepth;*maximumZ=viewport.maxDepth;
    return 1;
}
// 0x007E7268, original Driver3d+128
std::uint32_t DRIVER_THUNK DispatchClearViewport(InitializingDriver* DRIVER_EDX,std::uint32_t flags,std::uint32_t color,float depth,std::uint32_t stencil) {
    auto& r=Active();
    return dx9::ClearViewport(*r.Resources().blocks->state->render,flags,color,depth,stencil);
}
// 0x007E7580, original Driver3d+12C
std::uint32_t DRIVER_THUNK DispatchBeginScene(InitializingDriver* DRIVER_EDX) {
    auto& r=Active();
    return dx9::BeginScene(*r.Resources().blocks->state->render);
}
// 0x007E75EC, original Driver3d+130
std::uint32_t DRIVER_THUNK DispatchEndScene(InitializingDriver* DRIVER_EDX) {
    auto& r=Active();
    return dx9::EndScene(*r.Resources().blocks->state->render);
}
// 0x007E7658, original Driver3d+134
std::uint32_t DRIVER_THUNK DispatchPresent(InitializingDriver* DRIVER_EDX,bool waitForCompletion) {
    auto& r=Active();
    return dx9::Present(*r.Resources().blocks->state->render,waitForCompletion);
}
// 0x007E7728, original Driver3d+138
std::uint32_t DRIVER_THUNK DispatchSetVertexSource(InitializingDriver* DRIVER_EDX,std::uint32_t stream,const VertexBufferRecord* argument2,std::uint32_t stride) {
    auto& r=Active();
    return dx9::SetVertexSource(*r.Resources().blocks->state->render,stream,argument2,stride);
}
// 0x007E77E0, original Driver3d+13C
std::uint32_t DRIVER_THUNK DispatchSetIndices(InitializingDriver* DRIVER_EDX,const IndexBufferRecord* argument1,std::int32_t baseVertex) {
    auto& r=Active();
    return dx9::SetIndices(*r.Resources().blocks->state->render,argument1,baseVertex);
}
// 0x007F9BCC, original Driver3d+140
std::int32_t DRIVER_THUNK DispatchCreateVertexDeclaration(InitializingDriver* DRIVER_EDX,const std::uint32_t* vsd) {
    auto& r=Active();
    return dx9::CreateVertexDeclaration(*r.Resources().vertex,vsd);
}
// 0x007FA304, original Driver3d+144
void DRIVER_THUNK DispatchReleaseVertexDeclaration(InitializingDriver* DRIVER_EDX,std::int32_t argument1) {
    auto& r=Active();
    dx9::ReleaseVertexDeclaration(*r.Resources().vertex,argument1);
}
// 0x007FA33C, original Driver3d+148
std::uint32_t DRIVER_THUNK DispatchBindVertexDeclaration(InitializingDriver* DRIVER_EDX,std::int32_t argument1) {
    auto& r=Active();
    return dx9::BindVertexDeclaration(*r.Resources().vertex,argument1);
}
// 0x007FA3DC, original Driver3d+14C
std::uint32_t DRIVER_THUNK DispatchSetFixedVertexFormat(InitializingDriver* DRIVER_EDX,std::uint32_t fvf) {
    auto& r=Active();
    return dx9::SetFixedVertexFormat(*r.Resources().vertex,fvf);
}
// 0x007E787C, original Driver3d+150
std::uint32_t DRIVER_THUNK DispatchDraw(InitializingDriver* DRIVER_EDX,std::uint32_t type,std::uint32_t startVertex,std::uint32_t primitiveCount) {
    auto& r=Active();
    return dx9::Draw(*r.Resources().blocks->state->render,type,startVertex,primitiveCount);
}
// 0x007E78CC, original Driver3d+154
std::uint32_t DRIVER_THUNK DispatchDrawIndexed(InitializingDriver* DRIVER_EDX,std::uint32_t type,std::uint32_t minVertex,std::uint32_t numVertices,std::uint32_t startIndex,std::uint32_t primitiveCount) {
    auto& r=Active();
    return dx9::DrawIndexed(*r.Resources().blocks->state->render,type,minVertex,numVertices,startIndex,primitiveCount);
}
// 0x007E7928, original Driver3d+158
std::uint32_t DRIVER_THUNK DispatchDrawUP(InitializingDriver* DRIVER_EDX,std::uint32_t type,std::uint32_t primitiveCount,const void* vertices,std::uint32_t stride) {
    auto& r=Active();
    return dx9::DrawUP(*r.Resources().blocks->state->render,type,primitiveCount,vertices,stride);
}
// 0x007E797C, original Driver3d+15C
std::uint32_t DRIVER_THUNK DispatchDrawIndexedUP(InitializingDriver* DRIVER_EDX,std::uint32_t type,std::uint32_t minVertex,std::uint32_t numVertices,std::uint32_t primitiveCount,const void* indices,const void* vertices,std::uint32_t stride) {
    auto& r=Active();
    return dx9::DrawIndexedUP(*r.Resources().blocks->state->render,type,minVertex,numVertices,primitiveCount,indices,vertices,stride);
}
// 0x007E3740, original Driver3d+160
std::uint32_t DRIVER_THUNK DispatchIsStateBlockMissing(InitializingDriver* DRIVER_EDX,std::int32_t argument1) {
    auto& r=Active();
    return dx9::IsStateBlockMissing(*r.Resources().blocks,argument1);
}
// 0x007E3788, original Driver3d+164
std::uint32_t DRIVER_THUNK DispatchBeginStateBlock(InitializingDriver* DRIVER_EDX) {
    auto& r=Active();
    return dx9::BeginStateBlock(*r.Resources().blocks);
}
// 0x007E37F8, original Driver3d+168
std::int32_t DRIVER_THUNK DispatchEndStateBlock(InitializingDriver* DRIVER_EDX) {
    auto& r=Active();
    return dx9::EndStateBlock(*r.Resources().blocks);
}
// 0x007E3984, original Driver3d+16C
std::uint32_t DRIVER_THUNK DispatchApplyStateBlock(InitializingDriver* DRIVER_EDX,std::int32_t argument1) {
    auto& r=Active();
    return dx9::ApplyStateBlock(*r.Resources().blocks,argument1);
}
// 0x007E3BD8, original Driver3d+170
void DRIVER_THUNK DispatchReleaseStateBlock(InitializingDriver* DRIVER_EDX,std::int32_t argument1) {
    auto& r=Active();
    dx9::ReleaseStateBlock(*r.Resources().blocks,argument1);
}
// 0x007E3CFC, original Driver3d+174
std::uint32_t DRIVER_THUNK DispatchSetPointSprites(InitializingDriver* DRIVER_EDX,std::uint32_t argument1) {
    auto& r=Active();
    return dx9::SetPointSprites(*r.Resources().blocks->state,argument1);
}
// 0x007E3E70, original Driver3d+178
std::uint32_t DRIVER_THUNK DispatchEnablePointScale(InitializingDriver* DRIVER_EDX,std::uint32_t argument1) {
    auto& r=Active();
    return dx9::EnablePointScale(*r.Resources().blocks->state,argument1);
}
// 0x007E3D48, original Driver3d+17C
std::uint32_t DRIVER_THUNK DispatchSetPointScale(InitializingDriver* DRIVER_EDX,float a,float b,float c) {
    auto& r=Active();
    return dx9::SetPointScale(*r.Resources().blocks->state,FloatBits(a),FloatBits(b),FloatBits(c));
}
// 0x007E3EBC, original Driver3d+180
std::uint32_t DRIVER_THUNK DispatchSetPointSize(InitializingDriver* DRIVER_EDX,float value) {
    auto& r=Active();
    return dx9::SetPointSize(*r.Resources().blocks->state,FloatBits(value));
}
// 0x007E3F10, original Driver3d+184
std::uint32_t DRIVER_THUNK DispatchSetPointSizeMin(InitializingDriver* DRIVER_EDX,float value) {
    auto& r=Active();
    return dx9::SetPointSizeMin(*r.Resources().blocks->state,FloatBits(value));
}
// 0x007E3F64, original Driver3d+188
std::uint32_t DRIVER_THUNK DispatchSetPointSizeMax(InitializingDriver* DRIVER_EDX,float value) {
    auto& r=Active();
    return dx9::SetPointSizeMax(*r.Resources().blocks->state,FloatBits(value));
}
// 0x007E3FB8, original Driver3d+18C
std::uint32_t DRIVER_THUNK DispatchSetMultisampleAntialias(InitializingDriver* DRIVER_EDX,std::uint32_t argument1) {
    auto& r=Active();
    return dx9::SetMultisampleAntialias(*r.Resources().blocks->state,argument1);
}
// 0x007E4014, original Driver3d+190
std::uint32_t DRIVER_THUNK DispatchGetMultisampleAntialias(InitializingDriver* DRIVER_EDX) {
    auto& r=Active();
    return dx9::GetMultisampleAntialias(*r.Resources().blocks->state);
}
// 0x007E403C, original Driver3d+194
std::uint32_t DRIVER_THUNK DispatchSetFogPipeline(InitializingDriver* DRIVER_EDX,std::uint32_t argument1) {
    auto& r=Active();
    return dx9::SetFogPipeline(*r.Resources().blocks->state,argument1);
}
// 0x007E450C, original Driver3d+198
std::uint32_t DRIVER_THUNK DispatchSetFogColor(InitializingDriver* DRIVER_EDX,std::uint32_t argument1) {
    auto& r=Active();
    return dx9::SetFogColor(*r.Resources().blocks->state,argument1);
}
// 0x007E4554, original Driver3d+19C
std::uint32_t DRIVER_THUNK DispatchSetFogMode(InitializingDriver* DRIVER_EDX,std::uint32_t argument1) {
    auto& r=Active();
    return dx9::SetFogMode(*r.Resources().blocks->state,argument1);
}
// 0x007E45F4, original Driver3d+1A0
std::uint32_t DRIVER_THUNK DispatchSetFogRange(InitializingDriver* DRIVER_EDX,float start,float end) {
    auto& r=Active();
    return dx9::SetFogRange(*r.Resources().blocks->state,FloatBits(start),FloatBits(end));
}
// 0x007E4678, original Driver3d+1A4
std::uint32_t DRIVER_THUNK DispatchSetFogDensity(InitializingDriver* DRIVER_EDX,float value) {
    auto& r=Active();
    return dx9::SetFogDensity(*r.Resources().blocks->state,FloatBits(value));
}
// 0x007E46C0, original Driver3d+1A8
std::uint32_t DRIVER_THUNK DispatchEnableRangeFog(InitializingDriver* DRIVER_EDX,std::uint32_t argument1) {
    auto& r=Active();
    return dx9::EnableRangeFog(*r.Resources().blocks->state,argument1);
}
// 0x007E4750, original Driver3d+1AC
std::uint32_t DRIVER_THUNK DispatchSetAlphaBlend(InitializingDriver* DRIVER_EDX,std::uint32_t source,std::uint32_t destination) {
    auto& r=Active();
    return dx9::SetAlphaBlend(*r.Resources().blocks->state,source,destination);
}
// 0x007E4708, original Driver3d+1B0
std::uint32_t DRIVER_THUNK DispatchEnableAlphaBlend(InitializingDriver* DRIVER_EDX,std::uint32_t argument1) {
    auto& r=Active();
    return dx9::EnableAlphaBlend(*r.Resources().blocks->state,argument1);
}
// 0x007E4864, original Driver3d+1B4
std::uint32_t DRIVER_THUNK DispatchSetSeparateAlphaBlend(InitializingDriver* DRIVER_EDX,std::uint32_t source,std::uint32_t destination) {
    auto& r=Active();
    return dx9::SetSeparateAlphaBlend(*r.Resources().blocks->state,source,destination);
}
// 0x007E4814, original Driver3d+1B8
std::uint32_t DRIVER_THUNK DispatchEnableSeparateAlphaBlend(InitializingDriver* DRIVER_EDX,std::uint8_t argument1) {
    auto& r=Active();
    return dx9::EnableSeparateAlphaBlend(*r.Resources().blocks->state,argument1);
}
// 0x007E4978, original Driver3d+1BC
std::uint32_t DRIVER_THUNK DispatchSetAlphaTest(InitializingDriver* DRIVER_EDX,std::uint32_t function,std::uint32_t reference) {
    auto& r=Active();
    return dx9::SetAlphaTest(*r.Resources().blocks->state,function,reference);
}
// 0x007E4930, original Driver3d+1C0
std::uint32_t DRIVER_THUNK DispatchEnableAlphaTest(InitializingDriver* DRIVER_EDX,std::uint32_t argument1) {
    auto& r=Active();
    return dx9::EnableAlphaTest(*r.Resources().blocks->state,argument1);
}
// 0x007E4A3C, original Driver3d+1C4
std::uint32_t DRIVER_THUNK DispatchSetAlphaFunction(InitializingDriver* DRIVER_EDX,std::uint32_t argument1) {
    auto& r=Active();
    return dx9::SetAlphaFunction(*r.Resources().blocks->state,argument1);
}
// 0x007E4A84, original Driver3d+1C8
std::uint32_t DRIVER_THUNK DispatchSetCullMode(InitializingDriver* DRIVER_EDX,std::uint32_t argument1) {
    auto& r=Active();
    return dx9::SetCullMode(*r.Resources().blocks->state,argument1);
}
// 0x007E4AF8, original Driver3d+1CC
std::uint32_t DRIVER_THUNK DispatchSetCullFlipped(InitializingDriver* DRIVER_EDX,std::uint32_t argument1) {
    auto& r=Active();
    return dx9::SetCullFlipped(*r.Resources().blocks->state,argument1);
}
// 0x007E4B38, original Driver3d+1D0
std::uint32_t DRIVER_THUNK DispatchToggleCullFlipped(InitializingDriver* DRIVER_EDX) {
    auto& r=Active();
    return dx9::ToggleCullFlipped(*r.Resources().blocks->state);
}
// 0x007E4B6C, original Driver3d+1D4
std::uint32_t DRIVER_THUNK DispatchGetCullFlipped(InitializingDriver* DRIVER_EDX) {
    auto& r=Active();
    return dx9::GetCullFlipped(*r.Resources().blocks->state);
}
// 0x007E4B74, original Driver3d+1D8
std::uint32_t DRIVER_THUNK DispatchEnableDepth(InitializingDriver* DRIVER_EDX,std::uint32_t argument1) {
    auto& r=Active();
    return dx9::EnableDepth(*r.Resources().blocks->state,argument1);
}
// 0x007E4BDC, original Driver3d+1DC
std::uint32_t DRIVER_THUNK DispatchEnableDepthWrite(InitializingDriver* DRIVER_EDX,std::uint32_t argument1) {
    auto& r=Active();
    return dx9::EnableDepthWrite(*r.Resources().blocks->state,argument1);
}
// 0x007E4C24, original Driver3d+1E0
std::uint32_t DRIVER_THUNK DispatchSetDepthFunction(InitializingDriver* DRIVER_EDX,std::uint32_t argument1) {
    auto& r=Active();
    return dx9::SetDepthFunction(*r.Resources().blocks->state,argument1);
}
// 0x007E4C6C, original Driver3d+1E4
std::uint32_t DRIVER_THUNK DispatchSetDepthBias(InitializingDriver* DRIVER_EDX,float value) {
    auto& r=Active();
    return dx9::SetDepthBias(*r.Resources().blocks->state,FloatBits(value));
}
// 0x007E4CB8, original Driver3d+1E8
std::uint32_t DRIVER_THUNK DispatchSetSlopeDepthBias(InitializingDriver* DRIVER_EDX,float value) {
    auto& r=Active();
    return dx9::SetSlopeDepthBias(*r.Resources().blocks->state,FloatBits(value));
}
// 0x007E4E60, original Driver3d+1EC
std::uint32_t DRIVER_THUNK DispatchSetStencilTest(InitializingDriver* DRIVER_EDX,std::uint32_t function,std::uint32_t reference) {
    auto& r=Active();
    return dx9::SetStencilTest(*r.Resources().blocks->state,function,reference);
}
// 0x007E4D5C, original Driver3d+1F0
std::uint32_t DRIVER_THUNK DispatchSetStencilTestMask(InitializingDriver* DRIVER_EDX,std::uint32_t function,std::uint32_t reference,std::uint32_t mask) {
    auto& r=Active();
    return dx9::SetStencilTestMask(*r.Resources().blocks->state,function,reference,mask);
}
// 0x007E4D14, original Driver3d+1F4
std::uint32_t DRIVER_THUNK DispatchEnableStencil(InitializingDriver* DRIVER_EDX,std::uint32_t argument1) {
    auto& r=Active();
    return dx9::EnableStencil(*r.Resources().blocks->state,argument1);
}
// 0x007E4F24, original Driver3d+1F8
std::uint32_t DRIVER_THUNK DispatchSetStencilWriteMask(InitializingDriver* DRIVER_EDX,std::uint32_t argument1) {
    auto& r=Active();
    return dx9::SetStencilWriteMask(*r.Resources().blocks->state,argument1);
}
// 0x007E5FEC, original Driver3d+1FC
std::uint32_t DRIVER_THUNK DispatchSetStencilOperations(InitializingDriver* DRIVER_EDX,std::uint32_t fail,std::uint32_t zfail,std::uint32_t pass) {
    auto& r=Active();
    return dx9::SetStencilOperations(*r.Resources().blocks->state,fail,zfail,pass);
}
// 0x007E4F6C, original Driver3d+200
std::uint32_t DRIVER_THUNK DispatchSetVertexColorMaterialSource(InitializingDriver* DRIVER_EDX,std::uint32_t argument1) {
    auto& r=Active();
    return dx9::SetVertexColorMaterialSource(*r.Resources().blocks->state,argument1);
}
// 0x007E5688, original Driver3d+204
std::uint32_t DRIVER_THUNK DispatchEnableSpecular(InitializingDriver* DRIVER_EDX,std::uint32_t argument1) {
    auto& r=Active();
    return dx9::EnableSpecular(*r.Resources().blocks->state,argument1);
}
// 0x007E56D0, original Driver3d+208
std::uint32_t DRIVER_THUNK DispatchEnableLighting(InitializingDriver* DRIVER_EDX,std::uint32_t argument1) {
    auto& r=Active();
    return dx9::EnableLighting(*r.Resources().blocks->state,argument1);
}
// 0x007E5730, original Driver3d+20C
std::uint32_t DRIVER_THUNK DispatchEnableClipping(InitializingDriver* DRIVER_EDX,std::uint32_t argument1) {
    auto& r=Active();
    return dx9::EnableClipping(*r.Resources().blocks->state,argument1);
}
// 0x007E5790, original Driver3d+210
std::uint32_t DRIVER_THUNK DispatchSetAmbientLight(InitializingDriver* DRIVER_EDX,std::uint32_t argument1) {
    auto& r=Active();
    return dx9::SetAmbientLight(*r.Resources().blocks->state,argument1);
}
// 0x007E57DC, original Driver3d+214
std::uint32_t DRIVER_THUNK DispatchSetLight(InitializingDriver* DRIVER_EDX,std::uint32_t index,const Light9* argument2) {
    auto& r=Active();
    return dx9::SetLight(*r.Resources().blocks->state,index,argument2);
}
// 0x007E5828, original Driver3d+218
std::uint32_t DRIVER_THUNK DispatchGetLight(InitializingDriver* DRIVER_EDX,std::uint32_t index,Light9* argument2) {
    auto& r=Active();
    return dx9::GetLight(*r.Resources().blocks->state,index,argument2);
}
// 0x007E5898, original Driver3d+21C
std::uint32_t DRIVER_THUNK DispatchEnableLight(InitializingDriver* DRIVER_EDX,std::uint32_t index,std::int32_t enabled) {
    auto& r=Active();
    return dx9::EnableLight(*r.Resources().blocks->state,index,enabled);
}
// 0x007E5A2C, original Driver3d+220
std::uint32_t DRIVER_THUNK DispatchGetLightEnabled(InitializingDriver* DRIVER_EDX,std::uint32_t index,std::int32_t* argument2) {
    auto& r=Active();
    return dx9::GetLightEnabled(*r.Resources().blocks->state,index,argument2);
}
// 0x007E5A78, original Driver3d+224
std::int32_t DRIVER_THUNK DispatchCopyEnabledLights(InitializingDriver* DRIVER_EDX,std::uint32_t* output,std::int32_t capacity) {
    auto& r=Active();
    return dx9::CopyEnabledLights(*r.Resources().blocks->state,output,capacity);
}
// 0x007E5AC8, original Driver3d+228
std::uint32_t DRIVER_THUNK DispatchSetMaterial(InitializingDriver* DRIVER_EDX,const Material9* argument1) {
    auto& r=Active();
    return dx9::SetMaterial(*r.Resources().blocks->state,argument1);
}
// 0x007E5B10, original Driver3d+22C
std::uint32_t DRIVER_THUNK DispatchSetClipPlane(InitializingDriver* DRIVER_EDX,std::uint32_t index,const ClipPlane9* argument2) {
    auto& r=Active();
    return dx9::SetClipPlane(*r.Resources().blocks->state,index,argument2);
}
// 0x007E5BA4, original Driver3d+230
std::uint32_t DRIVER_THUNK DispatchGetClipPlane(InitializingDriver* DRIVER_EDX,std::uint32_t index,ClipPlane9* argument2) {
    auto& r=Active();
    return dx9::GetClipPlane(*r.Resources().blocks->state,index,argument2);
}
// 0x007E5BFC, original Driver3d+234
std::uint32_t DRIVER_THUNK DispatchSetClipPlaneMask(InitializingDriver* DRIVER_EDX,std::uint32_t argument1) {
    auto& r=Active();
    return dx9::SetClipPlaneMask(*r.Resources().blocks->state,argument1);
}
// 0x007E5C50, original Driver3d+238
std::uint32_t DRIVER_THUNK DispatchEnableNormalizeNormals(InitializingDriver* DRIVER_EDX,std::uint32_t argument1) {
    auto& r=Active();
    return dx9::EnableNormalizeNormals(*r.Resources().blocks->state,argument1);
}
// 0x007E5CB0, original Driver3d+23C
std::uint32_t DRIVER_THUNK DispatchSetWireframe(InitializingDriver* DRIVER_EDX,std::uint32_t argument1) {
    auto& r=Active();
    return dx9::SetWireframe(*r.Resources().blocks->state,argument1);
}
// 0x007E5D08, original Driver3d+240
std::uint32_t DRIVER_THUNK DispatchSetColorWriteMask(InitializingDriver* DRIVER_EDX,std::uint32_t argument1) {
    auto& r=Active();
    return dx9::SetColorWriteMask(*r.Resources().blocks->state,argument1);
}
// 0x007E5D54, original Driver3d+244
std::uint32_t DRIVER_THUNK DispatchGetGammaRamp(InitializingDriver* DRIVER_EDX,std::uint16_t* red,std::uint16_t* green,std::uint16_t* blue) {
    auto& r=Active();
    return dx9::GetGammaRamp(*r.Resources().blocks->state,red,green,blue);
}
// 0x007E5DC4, original Driver3d+248
std::uint32_t DRIVER_THUNK DispatchSetGammaRamp(InitializingDriver* DRIVER_EDX,const std::uint16_t* red,const std::uint16_t* green,const std::uint16_t* blue) {
    auto& r=Active();
    return dx9::SetGammaRamp(*r.Resources().blocks->state,red,green,blue);
}
// 0x007EB60C, original Driver3d+24C
void DRIVER_THUNK DispatchQuantizeBackbufferColor(InitializingDriver* DRIVER_EDX,std::uint32_t* output,std::uint32_t input) {
    auto& r=Active();
    dx9::QuantizeBackbufferColor(*r.Resources().textures->shared,*output,input);
}
// 0x007FA450, original Driver3d+250
std::int32_t DRIVER_THUNK DispatchCreateVertexProgram(InitializingDriver* DRIVER_EDX,const std::uint32_t* argument1,std::int32_t argument2) {
    auto& r=Active();
    return dx9::CreateVertexProgram(*r.Resources().vertex,argument1,argument2);
}
// 0x007FA608, original Driver3d+254
std::uint32_t DRIVER_THUNK DispatchSetVertexProgramConstants(InitializingDriver* DRIVER_EDX,std::uint32_t argument1,const float* argument2,std::uint32_t argument3) {
    auto& r=Active();
    return dx9::SetVertexProgramConstants(*r.Resources().vertex,argument1,argument2,argument3);
}
// 0x007FA658, original Driver3d+258
void DRIVER_THUNK DispatchReleaseVertexProgram(InitializingDriver* DRIVER_EDX,std::int32_t argument1) {
    auto& r=Active();
    dx9::ReleaseVertexProgram(*r.Resources().vertex,argument1);
}
// 0x007FA690, original Driver3d+25C
std::uint32_t DRIVER_THUNK DispatchBindVertexProgram(InitializingDriver* DRIVER_EDX,std::int32_t argument1) {
    auto& r=Active();
    return dx9::BindVertexProgram(*r.Resources().vertex,argument1);
}
// 0x007E0E5C, original Driver3d+260
void DRIVER_THUNK DispatchDeleteDriver(InitializingDriver* self DRIVER_EDX,std::uint32_t flags) {
    auto& r=Active();
    dx9::DeleteDriver(*r.lifetime,self,flags);
}
// 0x007E8D28, original Driver3d+264
CubeTextureRecord* DRIVER_THUNK DispatchCreateCubeTextureDds(InitializingDriver* self DRIVER_EDX,const void* argument2,std::uint32_t bytes,std::uint32_t flags,std::int32_t levels,std::int32_t skippedLevels) {
    auto& r=Active();
    return dx9::CreateCubeTextureDds(*r.cube,reinterpret_cast<void*>(self->field4),argument2,bytes,flags,levels,skippedLevels);
}
template<class Destination,class Source>void Connect(Destination& to,Source from) {
    static_assert(sizeof(to)==sizeof(from));std::memcpy(&to,&from,sizeof(to));
}
DriverMethods MakeMethods() {
    DriverMethods methods{};
    Connect(methods.DestroyDriverIfPresent,DispatchDestroyDriverIfPresent);
    Connect(methods.GetDriverName,DispatchGetDriverName);
    Connect(methods.GetDriverVersion,DispatchGetDriverVersion);
    Connect(methods.GetDriverAdapterName,DispatchGetDriverAdapterName);
    Connect(methods.GetDriverDiagnostic,DispatchGetDriverDiagnostic);
    Connect(methods.InitializeDriver,DispatchInitializeDriver);
    Connect(methods.DetachDriverWindow,DispatchDetachDriverWindow);
    Connect(methods.GetDriverDevice,DispatchGetDriverDevice);
    Connect(methods.GetDriverCapabilities,DispatchGetDriverCapabilities);
    Connect(methods.ExecuteDriverCommand,DispatchExecuteDriverCommand);
    Connect(methods.IsDeviceLost,DispatchIsDeviceLost);
    Connect(methods.ResetDevice,DispatchResetDevice);
    Connect(methods.SupportsTexture2D,DispatchSupportsTexture2D);
    Connect(methods.SameTexture2DFormat,DispatchSameTexture2DFormat);
    Connect(methods.SupportsCubeTexture,DispatchSupportsCubeTexture);
    Connect(methods.SameCubeTextureFormat,DispatchSameCubeTextureFormat);
    Connect(methods.SupportsVolumeTexture,DispatchSupportsVolumeTexture);
    Connect(methods.SameVolumeTextureFormat,DispatchSameVolumeTextureFormat);
    Connect(methods.CreateTextureImage,DispatchCreateTextureImage);
    Connect(methods.CreateTextureDds,DispatchCreateTextureDds);
    Connect(methods.CreateCubeTexture,DispatchCreateCubeTexture);
    Connect(methods.CreateVolumeTexture,DispatchCreateVolumeTexture);
    Connect(methods.BindTexture,DispatchBindTexture);
    Connect(methods.SetTextureCoordinateIndex,DispatchSetTextureCoordinateIndex);
    Connect(methods.SetTextureTransformFlags,DispatchSetTextureTransformFlags);
    Connect(methods.SetTextureColorOperation,DispatchSetTextureColorOperation);
    Connect(methods.SetTextureColorArgument1,DispatchSetTextureColorArgument1);
    Connect(methods.SetTextureColorArgument2,DispatchSetTextureColorArgument2);
    Connect(methods.SetTextureColorArgument0,DispatchSetTextureColorArgument0);
    Connect(methods.SetBumpEnvironmentRow0,DispatchSetBumpEnvironmentRow0);
    Connect(methods.SetBumpEnvironmentRow1,DispatchSetBumpEnvironmentRow1);
    Connect(methods.SetBumpLuminanceScale,DispatchSetBumpLuminanceScale);
    Connect(methods.SetBumpLuminanceOffset,DispatchSetBumpLuminanceOffset);
    Connect(methods.SetTextureAlphaOperation,DispatchSetTextureAlphaOperation);
    Connect(methods.SetTextureAlphaArgument1,DispatchSetTextureAlphaArgument1);
    Connect(methods.SetTextureAlphaArgument2,DispatchSetTextureAlphaArgument2);
    Connect(methods.SetTextureAlphaArgument0,DispatchSetTextureAlphaArgument0);
    Connect(methods.SetTextureResultArgument,DispatchSetTextureResultArgument);
    Connect(methods.SetTextureFactor,DispatchSetTextureFactor);
    Connect(methods.CopyTextureSurface,DispatchCopyTextureSurface);
    Connect(methods.ValidateTextureStages,DispatchValidateTextureStages);
    Connect(methods.AllocatePalette,DispatchAllocatePalette);
    Connect(methods.SetPalette,DispatchSetPalette);
    Connect(methods.ReleasePalette,DispatchReleasePalette);
    Connect(methods.SetCurrentTexturePalette,DispatchSetCurrentTexturePalette);
    Connect(methods.EvictManagedTextures,DispatchEvictManagedTextures);
    Connect(methods.CreatePixelProgram,DispatchCreatePixelProgram);
    Connect(methods.ReleasePixelProgram,DispatchReleasePixelProgram);
    Connect(methods.BindPixelProgram,DispatchBindPixelProgram);
    Connect(methods.SetPixelProgramConstant,DispatchSetPixelProgramConstant);
    Connect(methods.SetPixelProgramConstants,DispatchSetPixelProgramConstants);
    Connect(methods.CreateVertexBuffer,DispatchCreateVertexBuffer);
    Connect(methods.CreateIndexBuffer,DispatchCreateIndexBuffer);
    Connect(methods.ApplySavedRenderTarget,DispatchApplySavedRenderTarget);
    Connect(methods.SetTextureRenderTarget,DispatchSetTextureRenderTarget);
    Connect(methods.SetCubeRenderTarget,DispatchSetCubeRenderTarget);
    Connect(methods.SetPrimaryTextureRenderTarget,DispatchSetPrimaryTextureRenderTarget);
    Connect(methods.RestoreBackbuffer,DispatchRestoreBackbuffer);
    Connect(methods.SaveRenderTarget,DispatchSaveRenderTarget);
    Connect(methods.GetRenderTargetSize,DispatchGetRenderTargetSize);
    Connect(methods.CaptureBackbuffer,DispatchCaptureBackbuffer);
    Connect(methods.ReleaseBackbufferCapture,DispatchReleaseBackbufferCapture);
    Connect(methods.CaptureFrontbuffer,DispatchCaptureFrontbuffer);
    Connect(methods.ReleaseFrontbufferCapture,DispatchReleaseFrontbufferCapture);
    Connect(methods.SetAffineTransform,DispatchSetAffineTransform);
    Connect(methods.SetMatrixTransform,DispatchSetMatrixTransform);
    Connect(methods.GetAffineTransform,DispatchGetAffineTransform);
    Connect(methods.GetMatrixTransform,DispatchGetMatrixTransform);
    Connect(methods.GetWorldView,DispatchGetWorldView);
    Connect(methods.GetWorldViewProjection,DispatchGetWorldViewProjection);
    Connect(methods.SetPerspective,DispatchSetPerspective);
    Connect(methods.GetPerspective,DispatchGetPerspective);
    Connect(methods.SetViewport,DispatchSetViewport);
    Connect(methods.GetViewport,DispatchGetViewport);
    Connect(methods.ClearViewport,DispatchClearViewport);
    Connect(methods.BeginScene,DispatchBeginScene);
    Connect(methods.EndScene,DispatchEndScene);
    Connect(methods.Present,DispatchPresent);
    Connect(methods.SetVertexSource,DispatchSetVertexSource);
    Connect(methods.SetIndices,DispatchSetIndices);
    Connect(methods.CreateVertexDeclaration,DispatchCreateVertexDeclaration);
    Connect(methods.ReleaseVertexDeclaration,DispatchReleaseVertexDeclaration);
    Connect(methods.BindVertexDeclaration,DispatchBindVertexDeclaration);
    Connect(methods.SetFixedVertexFormat,DispatchSetFixedVertexFormat);
    Connect(methods.Draw,DispatchDraw);
    Connect(methods.DrawIndexed,DispatchDrawIndexed);
    Connect(methods.DrawUP,DispatchDrawUP);
    Connect(methods.DrawIndexedUP,DispatchDrawIndexedUP);
    Connect(methods.IsStateBlockMissing,DispatchIsStateBlockMissing);
    Connect(methods.BeginStateBlock,DispatchBeginStateBlock);
    Connect(methods.EndStateBlock,DispatchEndStateBlock);
    Connect(methods.ApplyStateBlock,DispatchApplyStateBlock);
    Connect(methods.ReleaseStateBlock,DispatchReleaseStateBlock);
    Connect(methods.SetPointSprites,DispatchSetPointSprites);
    Connect(methods.EnablePointScale,DispatchEnablePointScale);
    Connect(methods.SetPointScale,DispatchSetPointScale);
    Connect(methods.SetPointSize,DispatchSetPointSize);
    Connect(methods.SetPointSizeMin,DispatchSetPointSizeMin);
    Connect(methods.SetPointSizeMax,DispatchSetPointSizeMax);
    Connect(methods.SetMultisampleAntialias,DispatchSetMultisampleAntialias);
    Connect(methods.GetMultisampleAntialias,DispatchGetMultisampleAntialias);
    Connect(methods.SetFogPipeline,DispatchSetFogPipeline);
    Connect(methods.SetFogColor,DispatchSetFogColor);
    Connect(methods.SetFogMode,DispatchSetFogMode);
    Connect(methods.SetFogRange,DispatchSetFogRange);
    Connect(methods.SetFogDensity,DispatchSetFogDensity);
    Connect(methods.EnableRangeFog,DispatchEnableRangeFog);
    Connect(methods.SetAlphaBlend,DispatchSetAlphaBlend);
    Connect(methods.EnableAlphaBlend,DispatchEnableAlphaBlend);
    Connect(methods.SetSeparateAlphaBlend,DispatchSetSeparateAlphaBlend);
    Connect(methods.EnableSeparateAlphaBlend,DispatchEnableSeparateAlphaBlend);
    Connect(methods.SetAlphaTest,DispatchSetAlphaTest);
    Connect(methods.EnableAlphaTest,DispatchEnableAlphaTest);
    Connect(methods.SetAlphaFunction,DispatchSetAlphaFunction);
    Connect(methods.SetCullMode,DispatchSetCullMode);
    Connect(methods.SetCullFlipped,DispatchSetCullFlipped);
    Connect(methods.ToggleCullFlipped,DispatchToggleCullFlipped);
    Connect(methods.GetCullFlipped,DispatchGetCullFlipped);
    Connect(methods.EnableDepth,DispatchEnableDepth);
    Connect(methods.EnableDepthWrite,DispatchEnableDepthWrite);
    Connect(methods.SetDepthFunction,DispatchSetDepthFunction);
    Connect(methods.SetDepthBias,DispatchSetDepthBias);
    Connect(methods.SetSlopeDepthBias,DispatchSetSlopeDepthBias);
    Connect(methods.SetStencilTest,DispatchSetStencilTest);
    Connect(methods.SetStencilTestMask,DispatchSetStencilTestMask);
    Connect(methods.EnableStencil,DispatchEnableStencil);
    Connect(methods.SetStencilWriteMask,DispatchSetStencilWriteMask);
    Connect(methods.SetStencilOperations,DispatchSetStencilOperations);
    Connect(methods.SetVertexColorMaterialSource,DispatchSetVertexColorMaterialSource);
    Connect(methods.EnableSpecular,DispatchEnableSpecular);
    Connect(methods.EnableLighting,DispatchEnableLighting);
    Connect(methods.EnableClipping,DispatchEnableClipping);
    Connect(methods.SetAmbientLight,DispatchSetAmbientLight);
    Connect(methods.SetLight,DispatchSetLight);
    Connect(methods.GetLight,DispatchGetLight);
    Connect(methods.EnableLight,DispatchEnableLight);
    Connect(methods.GetLightEnabled,DispatchGetLightEnabled);
    Connect(methods.CopyEnabledLights,DispatchCopyEnabledLights);
    Connect(methods.SetMaterial,DispatchSetMaterial);
    Connect(methods.SetClipPlane,DispatchSetClipPlane);
    Connect(methods.GetClipPlane,DispatchGetClipPlane);
    Connect(methods.SetClipPlaneMask,DispatchSetClipPlaneMask);
    Connect(methods.EnableNormalizeNormals,DispatchEnableNormalizeNormals);
    Connect(methods.SetWireframe,DispatchSetWireframe);
    Connect(methods.SetColorWriteMask,DispatchSetColorWriteMask);
    Connect(methods.GetGammaRamp,DispatchGetGammaRamp);
    Connect(methods.SetGammaRamp,DispatchSetGammaRamp);
    Connect(methods.QuantizeBackbufferColor,DispatchQuantizeBackbufferColor);
    Connect(methods.CreateVertexProgram,DispatchCreateVertexProgram);
    Connect(methods.SetVertexProgramConstants,DispatchSetVertexProgramConstants);
    Connect(methods.ReleaseVertexProgram,DispatchReleaseVertexProgram);
    Connect(methods.BindVertexProgram,DispatchBindVertexProgram);
    Connect(methods.DeleteDriver,DispatchDeleteDriver);
    Connect(methods.CreateCubeTextureDds,DispatchCreateCubeTextureDds);
    return methods;
}
InitializingDriver* ActiveDriver(DriverDispatchRuntime& r){return reinterpret_cast<InitializingDriver*>(r.Resources().activeDriver);}
void ResetTarget(void* context){auto& r=*static_cast<DriverDispatchRuntime*>(context);auto* p=ActiveDriver(r);Methods(*p).RestoreBackbuffer(p);}
void ReleaseBlock(void* context,std::int32_t handle){auto& r=*static_cast<DriverDispatchRuntime*>(context);auto* p=ActiveDriver(r);Methods(*p).ReleaseStateBlock(p,handle);}
TextureResourceRecord* CubeDds(void* context,const void* data,std::uint32_t bytes,std::uint32_t flags,std::int32_t levels,std::int32_t skip){auto& r=*static_cast<DriverDispatchRuntime*>(context);auto* p=ActiveDriver(r);return reinterpret_cast<TextureResourceRecord*>(Methods(*p).CreateCubeTextureDds(p,data,bytes,flags,levels,skip));}
} // namespace
const DriverMethods& RecoveredDriverMethods(){static const auto methods=MakeMethods();return methods;}
const DriverMethods& Methods(const InitializingDriver& driver){return *reinterpret_cast<const DriverMethods*>(driver.methods);}
DriverDispatchRuntime* ActivateDriverDispatch(DriverDispatchRuntime* runtime) {
    auto* previous=activeDispatch;activeDispatch=runtime;
    if(runtime) {
        auto& r=*runtime;
        r.lifetime->methods=reinterpret_cast<const InitializingDriverMethods*>(&RecoveredDriverMethods());
        r.lifetime->transforms->render=r.Resources().blocks->state->render;
        ActivateBufferDispatch(r.Resources().buffers);
        auto& textures=*r.Resources().textures;
        if(r.cube)r.cube->objects=&textures;
        if(r.volume)r.volume->objects=&textures;
        textures.driverContext=&r;textures.resetRenderTarget=ResetTarget;
        textures.releaseStateBlock=ReleaseBlock;textures.createCubeDds=CubeDds;
        if(r.textureDispatch) {
            auto& td=*r.textureDispatch;td.objects=&textures;
            td.pixels=r.commands->pixels;td.cube=r.cube;td.volume=r.volume;
            td.maximumAnisotropy=&r.lifetime->initialization->creation->capabilities.maxAnisotropy;
            ActivateTextureDispatch(&td);
        } else ActivateTextureDispatch(nullptr);
    } else {ActivateTextureDispatch(nullptr);ActivateBufferDispatch(nullptr);}
    return previous;
}
} // namespace dagor_native::dx9
