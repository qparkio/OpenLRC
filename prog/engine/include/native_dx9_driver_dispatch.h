#pragma once
#include "native_dx9_driver_lifetime.h"
#include "native_dx9_driver_commands.h"
#include "native_dx9_device_reset.h"
#include "native_dx9_texture_cube.h"
#include "native_dx9_texture_volume.h"
#include "native_dx9_texture_dispatch.h"
#include "native_dx9_buffer_dispatch.h"

namespace dagor_native::dx9 {
// Exact ordered Driver3d method slots at original00A106A0. Arguments expose
// the original x86 stack contract, including the six separate viewport args.
// The object itself remains the proven16-byte InitializingDriver prefix.
struct DriverMethods {
    void (LRC_DX9_THISCALL* DestroyDriverIfPresent)(InitializingDriver*); //+000, 007E1148
    const char* (LRC_DX9_THISCALL* GetDriverName)(InitializingDriver*); //+004, 007E0F84
    const char* (LRC_DX9_THISCALL* GetDriverVersion)(InitializingDriver*); //+008, 007E21DC
    const char* (LRC_DX9_THISCALL* GetDriverAdapterName)(InitializingDriver*); //+00C, 007E21D4
    const char* (LRC_DX9_THISCALL* GetDriverDiagnostic)(InitializingDriver*); //+010, 007E2194
    std::uint32_t (LRC_DX9_THISCALL* InitializeDriver)(InitializingDriver*,void* instance,DriverWindowCallback callback,std::uint8_t* windowed,const char* className,std::int32_t showCommand,void** window,void* deviceWindow,void* icon,const char* title,DeviceCreationPolicy* policy,const WindowRectangle* rectangle); //+014, 007E1714
    void (LRC_DX9_THISCALL* DetachDriverWindow)(InitializingDriver*,void* window); //+018, 007E1158
    Device9* (LRC_DX9_THISCALL* GetDriverDevice)(InitializingDriver*); //+01C, 007E1180
    DriverCapabilities* (LRC_DX9_THISCALL* GetDriverCapabilities)(InitializingDriver*); //+020, 007E1178
    std::uint32_t (LRC_DX9_THISCALL* ExecuteDriverCommand)(InitializingDriver*,std::uint32_t command,void* argument1,void* argument2,void* argument3); //+024, 007E7BC0
    std::uint32_t (LRC_DX9_THISCALL* IsDeviceLost)(InitializingDriver*,std::int32_t* mayReset); //+028, 007E7544
    std::uint32_t (LRC_DX9_THISCALL* ResetDevice)(InitializingDriver*); //+02C, 007E72E8
    std::uint32_t (LRC_DX9_THISCALL* SupportsTexture2D)(InitializingDriver*,std::uint32_t argument1); //+030, 007E7E48
    std::uint32_t (LRC_DX9_THISCALL* SameTexture2DFormat)(InitializingDriver*,std::uint32_t argument1,std::uint32_t argument2); //+034, 007E7EA0
    std::uint32_t (LRC_DX9_THISCALL* SupportsCubeTexture)(InitializingDriver*,std::uint32_t argument1); //+038, 007E80AC
    std::uint32_t (LRC_DX9_THISCALL* SameCubeTextureFormat)(InitializingDriver*,std::uint32_t argument1,std::uint32_t argument2); //+03C, 007E8104
    std::uint32_t (LRC_DX9_THISCALL* SupportsVolumeTexture)(InitializingDriver*,std::uint32_t argument1); //+040, 007E8310
    std::uint32_t (LRC_DX9_THISCALL* SameVolumeTextureFormat)(InitializingDriver*,std::uint32_t argument1,std::uint32_t argument2); //+044, 007E8368
    Texture2DRecord* (LRC_DX9_THISCALL* CreateTextureImage)(InitializingDriver*,Image32Header* image,std::int32_t width,std::int32_t height,std::uint32_t flags,std::int32_t levels); //+048, 007F1B10
    TextureResourceRecord* (LRC_DX9_THISCALL* CreateTextureDds)(InitializingDriver*,const void* data,std::uint32_t bytes,std::uint32_t flags,std::int32_t levels,std::int32_t skipLevels); //+04C, 007E8498
    CubeTextureRecord* (LRC_DX9_THISCALL* CreateCubeTexture)(InitializingDriver*,std::int32_t edge,std::uint32_t flags,std::int32_t levels); //+050, 007E9AF4
    VolumeTextureRecord* (LRC_DX9_THISCALL* CreateVolumeTexture)(InitializingDriver*,std::int32_t width,std::int32_t height,std::int32_t depth,std::uint32_t flags,std::int32_t levels); //+054, 007E9FA8
    std::uint32_t (LRC_DX9_THISCALL* BindTexture)(InitializingDriver*,std::uint32_t stage,TextureResourceRecord* argument2); //+058, 007EA634
    std::uint32_t (LRC_DX9_THISCALL* SetTextureCoordinateIndex)(InitializingDriver*,std::uint32_t stage,std::uint32_t argument2); //+05C, 007EAD48
    std::uint32_t (LRC_DX9_THISCALL* SetTextureTransformFlags)(InitializingDriver*,std::uint32_t stage,std::uint32_t argument2); //+060, 007EADA4
    std::uint32_t (LRC_DX9_THISCALL* SetTextureColorOperation)(InitializingDriver*,std::uint32_t stage,std::uint32_t argument2); //+064, 007EAFB8
    std::uint32_t (LRC_DX9_THISCALL* SetTextureColorArgument1)(InitializingDriver*,std::uint32_t stage,std::uint32_t argument2); //+068, 007EB020
    std::uint32_t (LRC_DX9_THISCALL* SetTextureColorArgument2)(InitializingDriver*,std::uint32_t stage,std::uint32_t argument2); //+06C, 007EB06C
    std::uint32_t (LRC_DX9_THISCALL* SetTextureColorArgument0)(InitializingDriver*,std::uint32_t stage,std::uint32_t argument2); //+070, 007EB0B8
    std::uint32_t (LRC_DX9_THISCALL* SetBumpEnvironmentRow0)(InitializingDriver*,std::uint32_t stage,float x,float y); //+074, 007EAE00
    std::uint32_t (LRC_DX9_THISCALL* SetBumpEnvironmentRow1)(InitializingDriver*,std::uint32_t stage,float x,float y); //+078, 007EAE90
    std::uint32_t (LRC_DX9_THISCALL* SetBumpLuminanceScale)(InitializingDriver*,std::uint32_t stage,float value); //+07C, 007EAF20
    std::uint32_t (LRC_DX9_THISCALL* SetBumpLuminanceOffset)(InitializingDriver*,std::uint32_t stage,float value); //+080, 007EAF6C
    std::uint32_t (LRC_DX9_THISCALL* SetTextureAlphaOperation)(InitializingDriver*,std::uint32_t stage,std::uint32_t argument2); //+084, 007EB104
    std::uint32_t (LRC_DX9_THISCALL* SetTextureAlphaArgument1)(InitializingDriver*,std::uint32_t stage,std::uint32_t argument2); //+088, 007EB150
    std::uint32_t (LRC_DX9_THISCALL* SetTextureAlphaArgument2)(InitializingDriver*,std::uint32_t stage,std::uint32_t argument2); //+08C, 007EB19C
    std::uint32_t (LRC_DX9_THISCALL* SetTextureAlphaArgument0)(InitializingDriver*,std::uint32_t stage,std::uint32_t argument2); //+090, 007EB1E8
    std::uint32_t (LRC_DX9_THISCALL* SetTextureResultArgument)(InitializingDriver*,std::uint32_t stage,std::uint32_t argument2); //+094, 007EB234
    std::uint32_t (LRC_DX9_THISCALL* SetTextureFactor)(InitializingDriver*,std::uint32_t argument1); //+098, 007EB280
    std::uint32_t (LRC_DX9_THISCALL* CopyTextureSurface)(InitializingDriver*,TextureResourceRecord* source,TextureResourceRecord* destination); //+09C, 007EA508
    std::uint32_t (LRC_DX9_THISCALL* ValidateTextureStages)(InitializingDriver*); //+0A0, 007EB2C8
    std::int32_t (LRC_DX9_THISCALL* AllocatePalette)(InitializingDriver*,const std::uint32_t* entries); //+0A4, 007EB2EC
    std::uint32_t (LRC_DX9_THISCALL* SetPalette)(InitializingDriver*,std::int32_t index,const std::uint32_t* entries); //+0A8, 007EB4C4
    void (LRC_DX9_THISCALL* ReleasePalette)(InitializingDriver*,std::int32_t index); //+0AC, 007EB56C
    std::uint32_t (LRC_DX9_THISCALL* SetCurrentTexturePalette)(InitializingDriver*,std::int32_t index); //+0B0, 007EB58C
    void (LRC_DX9_THISCALL* EvictManagedTextures)(InitializingDriver*,std::uint32_t ignored); //+0B4, 007EB5F8
    std::int32_t (LRC_DX9_THISCALL* CreatePixelProgram)(InitializingDriver*,const std::uint32_t* argument1,std::int32_t argument2); //+0B8, 007F2EFC
    void (LRC_DX9_THISCALL* ReleasePixelProgram)(InitializingDriver*,std::int32_t argument1); //+0BC, 007F7B80
    std::uint32_t (LRC_DX9_THISCALL* BindPixelProgram)(InitializingDriver*,std::int32_t argument1); //+0C0, 007F7C9C
    std::uint32_t (LRC_DX9_THISCALL* SetPixelProgramConstant)(InitializingDriver*,std::uint32_t argument1,float red,float g,float b,float a); //+0C4, 007F7D84
    std::uint32_t (LRC_DX9_THISCALL* SetPixelProgramConstants)(InitializingDriver*,std::uint32_t argument1,const float* argument2,std::uint32_t argument3); //+0C8, 007F7D28
    VertexBufferRecord* (LRC_DX9_THISCALL* CreateVertexBuffer)(InitializingDriver*,std::uint32_t fvf,std::uint32_t size,std::uint32_t flags); //+0CC, 007F8CB8
    IndexBufferRecord* (LRC_DX9_THISCALL* CreateIndexBuffer)(InitializingDriver*,std::uint32_t size,std::uint32_t flags); //+0D0, 007F9120
    std::uint32_t (LRC_DX9_THISCALL* ApplySavedRenderTarget)(InitializingDriver*,const SavedRenderTarget* argument1); //+0D4, 007E664C
    std::uint32_t (LRC_DX9_THISCALL* SetTextureRenderTarget)(InitializingDriver*,std::uint32_t slot,Texture2DRecord* argument2,std::uint32_t level,std::uint8_t depthEnabled); //+0D8, 007E6248
    std::uint32_t (LRC_DX9_THISCALL* SetCubeRenderTarget)(InitializingDriver*,CubeTextureRecord* argument1,std::uint32_t face,std::uint32_t level,std::uint32_t depthEnabled); //+0DC, 007E647C
    std::uint32_t (LRC_DX9_THISCALL* SetPrimaryTextureRenderTarget)(InitializingDriver*,Texture2DRecord* argument1,std::uint32_t level,std::uint32_t depthEnabled); //+0E0, 007E6220
    std::uint32_t (LRC_DX9_THISCALL* RestoreBackbuffer)(InitializingDriver*); //+0E4, 007E6190
    void (LRC_DX9_THISCALL* SaveRenderTarget)(InitializingDriver*,SavedRenderTarget* argument1); //+0E8, 007E6620
    std::uint32_t (LRC_DX9_THISCALL* GetRenderTargetSize)(InitializingDriver*,std::uint32_t* width,std::uint32_t* height); //+0EC, 007E6600
    void* (LRC_DX9_THISCALL* CaptureBackbuffer)(InitializingDriver*,std::int32_t* width,std::int32_t* height,std::int32_t* pitch,std::uint32_t* reservedOutput); //+0F0, 007E1188
    void (LRC_DX9_THISCALL* ReleaseBackbufferCapture)(InitializingDriver*); //+0F4, 007E1344
    void* (LRC_DX9_THISCALL* CaptureFrontbuffer)(InitializingDriver*,std::int32_t* width,std::int32_t* height,std::int32_t* pitch); //+0F8, 007E137C
    void (LRC_DX9_THISCALL* ReleaseFrontbufferCapture)(InitializingDriver*); //+0FC, 007E1574
    std::uint32_t (LRC_DX9_THISCALL* SetAffineTransform)(InitializingDriver*,std::uint32_t argument1,const AffineTransform* argument2); //+100, 007E67A8
    std::uint32_t (LRC_DX9_THISCALL* SetMatrixTransform)(InitializingDriver*,std::uint32_t argument1,const MatrixTransform* argument2); //+104, 007E66BC
    std::uint32_t (LRC_DX9_THISCALL* GetAffineTransform)(InitializingDriver*,std::uint32_t argument1,AffineTransform* argument2); //+108, 007E6868
    std::uint32_t (LRC_DX9_THISCALL* GetMatrixTransform)(InitializingDriver*,std::uint32_t argument1,MatrixTransform* argument2); //+10C, 007E6738
    void (LRC_DX9_THISCALL* GetWorldView)(InitializingDriver*,AffineTransform* argument2); //+110, 007E690C
    void (LRC_DX9_THISCALL* GetWorldViewProjection)(InitializingDriver*,MatrixTransform* argument2,float* optionalExtents); //+114, 007E6C3C
    std::uint32_t (LRC_DX9_THISCALL* SetPerspective)(InitializingDriver*,float scaleX,float scaleY,float nearPlane,float farPlane); //+118, 007E7028
    std::uint32_t (LRC_DX9_THISCALL* GetPerspective)(InitializingDriver*,float* scaleX,float* scaleY,float* nearPlane,float* farPlane); //+11C, 007E7104
    std::uint32_t (LRC_DX9_THISCALL* SetViewport)(InitializingDriver*,std::uint32_t x,std::uint32_t y,std::uint32_t width,std::uint32_t height,float minimumZ,float maximumZ); //+120, 007E7164
    std::uint32_t (LRC_DX9_THISCALL* GetViewport)(InitializingDriver*,std::uint32_t* x,std::uint32_t* y,std::uint32_t* width,std::uint32_t* height,float* minimumZ,float* maximumZ); //+124, 007E71E0
    std::uint32_t (LRC_DX9_THISCALL* ClearViewport)(InitializingDriver*,std::uint32_t flags,std::uint32_t color,float depth,std::uint32_t stencil); //+128, 007E7268
    std::uint32_t (LRC_DX9_THISCALL* BeginScene)(InitializingDriver*); //+12C, 007E7580
    std::uint32_t (LRC_DX9_THISCALL* EndScene)(InitializingDriver*); //+130, 007E75EC
    std::uint32_t (LRC_DX9_THISCALL* Present)(InitializingDriver*,bool waitForCompletion); //+134, 007E7658
    std::uint32_t (LRC_DX9_THISCALL* SetVertexSource)(InitializingDriver*,std::uint32_t stream,const VertexBufferRecord* argument2,std::uint32_t stride); //+138, 007E7728
    std::uint32_t (LRC_DX9_THISCALL* SetIndices)(InitializingDriver*,const IndexBufferRecord* argument1,std::int32_t baseVertex); //+13C, 007E77E0
    std::int32_t (LRC_DX9_THISCALL* CreateVertexDeclaration)(InitializingDriver*,const std::uint32_t* vsd); //+140, 007F9BCC
    void (LRC_DX9_THISCALL* ReleaseVertexDeclaration)(InitializingDriver*,std::int32_t argument1); //+144, 007FA304
    std::uint32_t (LRC_DX9_THISCALL* BindVertexDeclaration)(InitializingDriver*,std::int32_t argument1); //+148, 007FA33C
    std::uint32_t (LRC_DX9_THISCALL* SetFixedVertexFormat)(InitializingDriver*,std::uint32_t fvf); //+14C, 007FA3DC
    std::uint32_t (LRC_DX9_THISCALL* Draw)(InitializingDriver*,std::uint32_t type,std::uint32_t startVertex,std::uint32_t primitiveCount); //+150, 007E787C
    std::uint32_t (LRC_DX9_THISCALL* DrawIndexed)(InitializingDriver*,std::uint32_t type,std::uint32_t minVertex,std::uint32_t numVertices,std::uint32_t startIndex,std::uint32_t primitiveCount); //+154, 007E78CC
    std::uint32_t (LRC_DX9_THISCALL* DrawUP)(InitializingDriver*,std::uint32_t type,std::uint32_t primitiveCount,const void* vertices,std::uint32_t stride); //+158, 007E7928
    std::uint32_t (LRC_DX9_THISCALL* DrawIndexedUP)(InitializingDriver*,std::uint32_t type,std::uint32_t minVertex,std::uint32_t numVertices,std::uint32_t primitiveCount,const void* indices,const void* vertices,std::uint32_t stride); //+15C, 007E797C
    std::uint32_t (LRC_DX9_THISCALL* IsStateBlockMissing)(InitializingDriver*,std::int32_t argument1); //+160, 007E3740
    std::uint32_t (LRC_DX9_THISCALL* BeginStateBlock)(InitializingDriver*); //+164, 007E3788
    std::int32_t (LRC_DX9_THISCALL* EndStateBlock)(InitializingDriver*); //+168, 007E37F8
    std::uint32_t (LRC_DX9_THISCALL* ApplyStateBlock)(InitializingDriver*,std::int32_t argument1); //+16C, 007E3984
    void (LRC_DX9_THISCALL* ReleaseStateBlock)(InitializingDriver*,std::int32_t argument1); //+170, 007E3BD8
    std::uint32_t (LRC_DX9_THISCALL* SetPointSprites)(InitializingDriver*,std::uint32_t argument1); //+174, 007E3CFC
    std::uint32_t (LRC_DX9_THISCALL* EnablePointScale)(InitializingDriver*,std::uint32_t argument1); //+178, 007E3E70
    std::uint32_t (LRC_DX9_THISCALL* SetPointScale)(InitializingDriver*,float a,float b,float c); //+17C, 007E3D48
    std::uint32_t (LRC_DX9_THISCALL* SetPointSize)(InitializingDriver*,float value); //+180, 007E3EBC
    std::uint32_t (LRC_DX9_THISCALL* SetPointSizeMin)(InitializingDriver*,float value); //+184, 007E3F10
    std::uint32_t (LRC_DX9_THISCALL* SetPointSizeMax)(InitializingDriver*,float value); //+188, 007E3F64
    std::uint32_t (LRC_DX9_THISCALL* SetMultisampleAntialias)(InitializingDriver*,std::uint32_t argument1); //+18C, 007E3FB8
    std::uint32_t (LRC_DX9_THISCALL* GetMultisampleAntialias)(InitializingDriver*); //+190, 007E4014
    std::uint32_t (LRC_DX9_THISCALL* SetFogPipeline)(InitializingDriver*,std::uint32_t argument1); //+194, 007E403C
    std::uint32_t (LRC_DX9_THISCALL* SetFogColor)(InitializingDriver*,std::uint32_t argument1); //+198, 007E450C
    std::uint32_t (LRC_DX9_THISCALL* SetFogMode)(InitializingDriver*,std::uint32_t argument1); //+19C, 007E4554
    std::uint32_t (LRC_DX9_THISCALL* SetFogRange)(InitializingDriver*,float start,float end); //+1A0, 007E45F4
    std::uint32_t (LRC_DX9_THISCALL* SetFogDensity)(InitializingDriver*,float value); //+1A4, 007E4678
    std::uint32_t (LRC_DX9_THISCALL* EnableRangeFog)(InitializingDriver*,std::uint32_t argument1); //+1A8, 007E46C0
    std::uint32_t (LRC_DX9_THISCALL* SetAlphaBlend)(InitializingDriver*,std::uint32_t source,std::uint32_t destination); //+1AC, 007E4750
    std::uint32_t (LRC_DX9_THISCALL* EnableAlphaBlend)(InitializingDriver*,std::uint32_t argument1); //+1B0, 007E4708
    std::uint32_t (LRC_DX9_THISCALL* SetSeparateAlphaBlend)(InitializingDriver*,std::uint32_t source,std::uint32_t destination); //+1B4, 007E4864
    std::uint32_t (LRC_DX9_THISCALL* EnableSeparateAlphaBlend)(InitializingDriver*,std::uint8_t argument1); //+1B8, 007E4814
    std::uint32_t (LRC_DX9_THISCALL* SetAlphaTest)(InitializingDriver*,std::uint32_t function,std::uint32_t reference); //+1BC, 007E4978
    std::uint32_t (LRC_DX9_THISCALL* EnableAlphaTest)(InitializingDriver*,std::uint32_t argument1); //+1C0, 007E4930
    std::uint32_t (LRC_DX9_THISCALL* SetAlphaFunction)(InitializingDriver*,std::uint32_t argument1); //+1C4, 007E4A3C
    std::uint32_t (LRC_DX9_THISCALL* SetCullMode)(InitializingDriver*,std::uint32_t argument1); //+1C8, 007E4A84
    std::uint32_t (LRC_DX9_THISCALL* SetCullFlipped)(InitializingDriver*,std::uint32_t argument1); //+1CC, 007E4AF8
    std::uint32_t (LRC_DX9_THISCALL* ToggleCullFlipped)(InitializingDriver*); //+1D0, 007E4B38
    std::uint32_t (LRC_DX9_THISCALL* GetCullFlipped)(InitializingDriver*); //+1D4, 007E4B6C
    std::uint32_t (LRC_DX9_THISCALL* EnableDepth)(InitializingDriver*,std::uint32_t argument1); //+1D8, 007E4B74
    std::uint32_t (LRC_DX9_THISCALL* EnableDepthWrite)(InitializingDriver*,std::uint32_t argument1); //+1DC, 007E4BDC
    std::uint32_t (LRC_DX9_THISCALL* SetDepthFunction)(InitializingDriver*,std::uint32_t argument1); //+1E0, 007E4C24
    std::uint32_t (LRC_DX9_THISCALL* SetDepthBias)(InitializingDriver*,float value); //+1E4, 007E4C6C
    std::uint32_t (LRC_DX9_THISCALL* SetSlopeDepthBias)(InitializingDriver*,float value); //+1E8, 007E4CB8
    std::uint32_t (LRC_DX9_THISCALL* SetStencilTest)(InitializingDriver*,std::uint32_t function,std::uint32_t reference); //+1EC, 007E4E60
    std::uint32_t (LRC_DX9_THISCALL* SetStencilTestMask)(InitializingDriver*,std::uint32_t function,std::uint32_t reference,std::uint32_t mask); //+1F0, 007E4D5C
    std::uint32_t (LRC_DX9_THISCALL* EnableStencil)(InitializingDriver*,std::uint32_t argument1); //+1F4, 007E4D14
    std::uint32_t (LRC_DX9_THISCALL* SetStencilWriteMask)(InitializingDriver*,std::uint32_t argument1); //+1F8, 007E4F24
    std::uint32_t (LRC_DX9_THISCALL* SetStencilOperations)(InitializingDriver*,std::uint32_t fail,std::uint32_t zfail,std::uint32_t pass); //+1FC, 007E5FEC
    std::uint32_t (LRC_DX9_THISCALL* SetVertexColorMaterialSource)(InitializingDriver*,std::uint32_t argument1); //+200, 007E4F6C
    std::uint32_t (LRC_DX9_THISCALL* EnableSpecular)(InitializingDriver*,std::uint32_t argument1); //+204, 007E5688
    std::uint32_t (LRC_DX9_THISCALL* EnableLighting)(InitializingDriver*,std::uint32_t argument1); //+208, 007E56D0
    std::uint32_t (LRC_DX9_THISCALL* EnableClipping)(InitializingDriver*,std::uint32_t argument1); //+20C, 007E5730
    std::uint32_t (LRC_DX9_THISCALL* SetAmbientLight)(InitializingDriver*,std::uint32_t argument1); //+210, 007E5790
    std::uint32_t (LRC_DX9_THISCALL* SetLight)(InitializingDriver*,std::uint32_t index,const Light9* argument2); //+214, 007E57DC
    std::uint32_t (LRC_DX9_THISCALL* GetLight)(InitializingDriver*,std::uint32_t index,Light9* argument2); //+218, 007E5828
    std::uint32_t (LRC_DX9_THISCALL* EnableLight)(InitializingDriver*,std::uint32_t index,std::int32_t enabled); //+21C, 007E5898
    std::uint32_t (LRC_DX9_THISCALL* GetLightEnabled)(InitializingDriver*,std::uint32_t index,std::int32_t* argument2); //+220, 007E5A2C
    std::int32_t (LRC_DX9_THISCALL* CopyEnabledLights)(InitializingDriver*,std::uint32_t* output,std::int32_t capacity); //+224, 007E5A78
    std::uint32_t (LRC_DX9_THISCALL* SetMaterial)(InitializingDriver*,const Material9* argument1); //+228, 007E5AC8
    std::uint32_t (LRC_DX9_THISCALL* SetClipPlane)(InitializingDriver*,std::uint32_t index,const ClipPlane9* argument2); //+22C, 007E5B10
    std::uint32_t (LRC_DX9_THISCALL* GetClipPlane)(InitializingDriver*,std::uint32_t index,ClipPlane9* argument2); //+230, 007E5BA4
    std::uint32_t (LRC_DX9_THISCALL* SetClipPlaneMask)(InitializingDriver*,std::uint32_t argument1); //+234, 007E5BFC
    std::uint32_t (LRC_DX9_THISCALL* EnableNormalizeNormals)(InitializingDriver*,std::uint32_t argument1); //+238, 007E5C50
    std::uint32_t (LRC_DX9_THISCALL* SetWireframe)(InitializingDriver*,std::uint32_t argument1); //+23C, 007E5CB0
    std::uint32_t (LRC_DX9_THISCALL* SetColorWriteMask)(InitializingDriver*,std::uint32_t argument1); //+240, 007E5D08
    std::uint32_t (LRC_DX9_THISCALL* GetGammaRamp)(InitializingDriver*,std::uint16_t* red,std::uint16_t* green,std::uint16_t* blue); //+244, 007E5D54
    std::uint32_t (LRC_DX9_THISCALL* SetGammaRamp)(InitializingDriver*,const std::uint16_t* red,const std::uint16_t* green,const std::uint16_t* blue); //+248, 007E5DC4
    void (LRC_DX9_THISCALL* QuantizeBackbufferColor)(InitializingDriver*,std::uint32_t* output,std::uint32_t input); //+24C, 007EB60C
    std::int32_t (LRC_DX9_THISCALL* CreateVertexProgram)(InitializingDriver*,const std::uint32_t* argument1,std::int32_t argument2); //+250, 007FA450
    std::uint32_t (LRC_DX9_THISCALL* SetVertexProgramConstants)(InitializingDriver*,std::uint32_t argument1,const float* argument2,std::uint32_t argument3); //+254, 007FA608
    void (LRC_DX9_THISCALL* ReleaseVertexProgram)(InitializingDriver*,std::int32_t argument1); //+258, 007FA658
    std::uint32_t (LRC_DX9_THISCALL* BindVertexProgram)(InitializingDriver*,std::int32_t argument1); //+25C, 007FA690
    void (LRC_DX9_THISCALL* DeleteDriver)(InitializingDriver*,std::uint32_t flags); //+260, 007E0E5C
    CubeTextureRecord* (LRC_DX9_THISCALL* CreateCubeTextureDds)(InitializingDriver*,const void* argument2,std::uint32_t bytes,std::uint32_t flags,std::int32_t levels,std::int32_t skippedLevels); //+264, 007E8D28
};
// This is explicitly host composition of relocated original globals. The
// native factory still allocates exactly16 bytes; no context pointer is added
// to that object. Like the stock driver singleton, one active composition is
// supported at a time. All referenced runtimes must outlive its virtual calls.
struct DriverDispatchRuntime {
    DriverLifetimeRuntime* lifetime=nullptr;
    DeviceResetRuntime* reset=nullptr;
    DriverCommandRuntime* commands=nullptr;
    CubeTextureFactoryRuntime* cube=nullptr;
    VolumeTextureFactoryRuntime* volume=nullptr;
    TextureDispatchRuntime* textureDispatch=nullptr;
    DriverModuleStrings strings;
    DriverDiagnosticState diagnostic;
    DeviceLifecycleRuntime& Resources() const {return *lifetime->initialization->creation->resources;}
};
const DriverMethods& RecoveredDriverMethods();
const DriverMethods& Methods(const InitializingDriver&);
// Returns the preceding composition so a test/host can restore its context.
// Installs the complete method table, connects the shared transform/device
// context and texture factories, then the texture subsystem's Driver3d calls.
// It performs no GPU/Win32 work.
DriverDispatchRuntime* ActivateDriverDispatch(DriverDispatchRuntime*);
#if UINTPTR_MAX==0xffffffffu
static_assert(sizeof(DriverMethods)==0x268);
static_assert(offsetof(DriverMethods,DestroyDriverIfPresent)==0x000);
static_assert(offsetof(DriverMethods,GetDriverName)==0x004);
static_assert(offsetof(DriverMethods,GetDriverVersion)==0x008);
static_assert(offsetof(DriverMethods,GetDriverAdapterName)==0x00c);
static_assert(offsetof(DriverMethods,GetDriverDiagnostic)==0x010);
static_assert(offsetof(DriverMethods,InitializeDriver)==0x014);
static_assert(offsetof(DriverMethods,DetachDriverWindow)==0x018);
static_assert(offsetof(DriverMethods,GetDriverDevice)==0x01c);
static_assert(offsetof(DriverMethods,GetDriverCapabilities)==0x020);
static_assert(offsetof(DriverMethods,ExecuteDriverCommand)==0x024);
static_assert(offsetof(DriverMethods,IsDeviceLost)==0x028);
static_assert(offsetof(DriverMethods,ResetDevice)==0x02c);
static_assert(offsetof(DriverMethods,SupportsTexture2D)==0x030);
static_assert(offsetof(DriverMethods,SameTexture2DFormat)==0x034);
static_assert(offsetof(DriverMethods,SupportsCubeTexture)==0x038);
static_assert(offsetof(DriverMethods,SameCubeTextureFormat)==0x03c);
static_assert(offsetof(DriverMethods,SupportsVolumeTexture)==0x040);
static_assert(offsetof(DriverMethods,SameVolumeTextureFormat)==0x044);
static_assert(offsetof(DriverMethods,CreateTextureImage)==0x048);
static_assert(offsetof(DriverMethods,CreateTextureDds)==0x04c);
static_assert(offsetof(DriverMethods,CreateCubeTexture)==0x050);
static_assert(offsetof(DriverMethods,CreateVolumeTexture)==0x054);
static_assert(offsetof(DriverMethods,BindTexture)==0x058);
static_assert(offsetof(DriverMethods,SetTextureCoordinateIndex)==0x05c);
static_assert(offsetof(DriverMethods,SetTextureTransformFlags)==0x060);
static_assert(offsetof(DriverMethods,SetTextureColorOperation)==0x064);
static_assert(offsetof(DriverMethods,SetTextureColorArgument1)==0x068);
static_assert(offsetof(DriverMethods,SetTextureColorArgument2)==0x06c);
static_assert(offsetof(DriverMethods,SetTextureColorArgument0)==0x070);
static_assert(offsetof(DriverMethods,SetBumpEnvironmentRow0)==0x074);
static_assert(offsetof(DriverMethods,SetBumpEnvironmentRow1)==0x078);
static_assert(offsetof(DriverMethods,SetBumpLuminanceScale)==0x07c);
static_assert(offsetof(DriverMethods,SetBumpLuminanceOffset)==0x080);
static_assert(offsetof(DriverMethods,SetTextureAlphaOperation)==0x084);
static_assert(offsetof(DriverMethods,SetTextureAlphaArgument1)==0x088);
static_assert(offsetof(DriverMethods,SetTextureAlphaArgument2)==0x08c);
static_assert(offsetof(DriverMethods,SetTextureAlphaArgument0)==0x090);
static_assert(offsetof(DriverMethods,SetTextureResultArgument)==0x094);
static_assert(offsetof(DriverMethods,SetTextureFactor)==0x098);
static_assert(offsetof(DriverMethods,CopyTextureSurface)==0x09c);
static_assert(offsetof(DriverMethods,ValidateTextureStages)==0x0a0);
static_assert(offsetof(DriverMethods,AllocatePalette)==0x0a4);
static_assert(offsetof(DriverMethods,SetPalette)==0x0a8);
static_assert(offsetof(DriverMethods,ReleasePalette)==0x0ac);
static_assert(offsetof(DriverMethods,SetCurrentTexturePalette)==0x0b0);
static_assert(offsetof(DriverMethods,EvictManagedTextures)==0x0b4);
static_assert(offsetof(DriverMethods,CreatePixelProgram)==0x0b8);
static_assert(offsetof(DriverMethods,ReleasePixelProgram)==0x0bc);
static_assert(offsetof(DriverMethods,BindPixelProgram)==0x0c0);
static_assert(offsetof(DriverMethods,SetPixelProgramConstant)==0x0c4);
static_assert(offsetof(DriverMethods,SetPixelProgramConstants)==0x0c8);
static_assert(offsetof(DriverMethods,CreateVertexBuffer)==0x0cc);
static_assert(offsetof(DriverMethods,CreateIndexBuffer)==0x0d0);
static_assert(offsetof(DriverMethods,ApplySavedRenderTarget)==0x0d4);
static_assert(offsetof(DriverMethods,SetTextureRenderTarget)==0x0d8);
static_assert(offsetof(DriverMethods,SetCubeRenderTarget)==0x0dc);
static_assert(offsetof(DriverMethods,SetPrimaryTextureRenderTarget)==0x0e0);
static_assert(offsetof(DriverMethods,RestoreBackbuffer)==0x0e4);
static_assert(offsetof(DriverMethods,SaveRenderTarget)==0x0e8);
static_assert(offsetof(DriverMethods,GetRenderTargetSize)==0x0ec);
static_assert(offsetof(DriverMethods,CaptureBackbuffer)==0x0f0);
static_assert(offsetof(DriverMethods,ReleaseBackbufferCapture)==0x0f4);
static_assert(offsetof(DriverMethods,CaptureFrontbuffer)==0x0f8);
static_assert(offsetof(DriverMethods,ReleaseFrontbufferCapture)==0x0fc);
static_assert(offsetof(DriverMethods,SetAffineTransform)==0x100);
static_assert(offsetof(DriverMethods,SetMatrixTransform)==0x104);
static_assert(offsetof(DriverMethods,GetAffineTransform)==0x108);
static_assert(offsetof(DriverMethods,GetMatrixTransform)==0x10c);
static_assert(offsetof(DriverMethods,GetWorldView)==0x110);
static_assert(offsetof(DriverMethods,GetWorldViewProjection)==0x114);
static_assert(offsetof(DriverMethods,SetPerspective)==0x118);
static_assert(offsetof(DriverMethods,GetPerspective)==0x11c);
static_assert(offsetof(DriverMethods,SetViewport)==0x120);
static_assert(offsetof(DriverMethods,GetViewport)==0x124);
static_assert(offsetof(DriverMethods,ClearViewport)==0x128);
static_assert(offsetof(DriverMethods,BeginScene)==0x12c);
static_assert(offsetof(DriverMethods,EndScene)==0x130);
static_assert(offsetof(DriverMethods,Present)==0x134);
static_assert(offsetof(DriverMethods,SetVertexSource)==0x138);
static_assert(offsetof(DriverMethods,SetIndices)==0x13c);
static_assert(offsetof(DriverMethods,CreateVertexDeclaration)==0x140);
static_assert(offsetof(DriverMethods,ReleaseVertexDeclaration)==0x144);
static_assert(offsetof(DriverMethods,BindVertexDeclaration)==0x148);
static_assert(offsetof(DriverMethods,SetFixedVertexFormat)==0x14c);
static_assert(offsetof(DriverMethods,Draw)==0x150);
static_assert(offsetof(DriverMethods,DrawIndexed)==0x154);
static_assert(offsetof(DriverMethods,DrawUP)==0x158);
static_assert(offsetof(DriverMethods,DrawIndexedUP)==0x15c);
static_assert(offsetof(DriverMethods,IsStateBlockMissing)==0x160);
static_assert(offsetof(DriverMethods,BeginStateBlock)==0x164);
static_assert(offsetof(DriverMethods,EndStateBlock)==0x168);
static_assert(offsetof(DriverMethods,ApplyStateBlock)==0x16c);
static_assert(offsetof(DriverMethods,ReleaseStateBlock)==0x170);
static_assert(offsetof(DriverMethods,SetPointSprites)==0x174);
static_assert(offsetof(DriverMethods,EnablePointScale)==0x178);
static_assert(offsetof(DriverMethods,SetPointScale)==0x17c);
static_assert(offsetof(DriverMethods,SetPointSize)==0x180);
static_assert(offsetof(DriverMethods,SetPointSizeMin)==0x184);
static_assert(offsetof(DriverMethods,SetPointSizeMax)==0x188);
static_assert(offsetof(DriverMethods,SetMultisampleAntialias)==0x18c);
static_assert(offsetof(DriverMethods,GetMultisampleAntialias)==0x190);
static_assert(offsetof(DriverMethods,SetFogPipeline)==0x194);
static_assert(offsetof(DriverMethods,SetFogColor)==0x198);
static_assert(offsetof(DriverMethods,SetFogMode)==0x19c);
static_assert(offsetof(DriverMethods,SetFogRange)==0x1a0);
static_assert(offsetof(DriverMethods,SetFogDensity)==0x1a4);
static_assert(offsetof(DriverMethods,EnableRangeFog)==0x1a8);
static_assert(offsetof(DriverMethods,SetAlphaBlend)==0x1ac);
static_assert(offsetof(DriverMethods,EnableAlphaBlend)==0x1b0);
static_assert(offsetof(DriverMethods,SetSeparateAlphaBlend)==0x1b4);
static_assert(offsetof(DriverMethods,EnableSeparateAlphaBlend)==0x1b8);
static_assert(offsetof(DriverMethods,SetAlphaTest)==0x1bc);
static_assert(offsetof(DriverMethods,EnableAlphaTest)==0x1c0);
static_assert(offsetof(DriverMethods,SetAlphaFunction)==0x1c4);
static_assert(offsetof(DriverMethods,SetCullMode)==0x1c8);
static_assert(offsetof(DriverMethods,SetCullFlipped)==0x1cc);
static_assert(offsetof(DriverMethods,ToggleCullFlipped)==0x1d0);
static_assert(offsetof(DriverMethods,GetCullFlipped)==0x1d4);
static_assert(offsetof(DriverMethods,EnableDepth)==0x1d8);
static_assert(offsetof(DriverMethods,EnableDepthWrite)==0x1dc);
static_assert(offsetof(DriverMethods,SetDepthFunction)==0x1e0);
static_assert(offsetof(DriverMethods,SetDepthBias)==0x1e4);
static_assert(offsetof(DriverMethods,SetSlopeDepthBias)==0x1e8);
static_assert(offsetof(DriverMethods,SetStencilTest)==0x1ec);
static_assert(offsetof(DriverMethods,SetStencilTestMask)==0x1f0);
static_assert(offsetof(DriverMethods,EnableStencil)==0x1f4);
static_assert(offsetof(DriverMethods,SetStencilWriteMask)==0x1f8);
static_assert(offsetof(DriverMethods,SetStencilOperations)==0x1fc);
static_assert(offsetof(DriverMethods,SetVertexColorMaterialSource)==0x200);
static_assert(offsetof(DriverMethods,EnableSpecular)==0x204);
static_assert(offsetof(DriverMethods,EnableLighting)==0x208);
static_assert(offsetof(DriverMethods,EnableClipping)==0x20c);
static_assert(offsetof(DriverMethods,SetAmbientLight)==0x210);
static_assert(offsetof(DriverMethods,SetLight)==0x214);
static_assert(offsetof(DriverMethods,GetLight)==0x218);
static_assert(offsetof(DriverMethods,EnableLight)==0x21c);
static_assert(offsetof(DriverMethods,GetLightEnabled)==0x220);
static_assert(offsetof(DriverMethods,CopyEnabledLights)==0x224);
static_assert(offsetof(DriverMethods,SetMaterial)==0x228);
static_assert(offsetof(DriverMethods,SetClipPlane)==0x22c);
static_assert(offsetof(DriverMethods,GetClipPlane)==0x230);
static_assert(offsetof(DriverMethods,SetClipPlaneMask)==0x234);
static_assert(offsetof(DriverMethods,EnableNormalizeNormals)==0x238);
static_assert(offsetof(DriverMethods,SetWireframe)==0x23c);
static_assert(offsetof(DriverMethods,SetColorWriteMask)==0x240);
static_assert(offsetof(DriverMethods,GetGammaRamp)==0x244);
static_assert(offsetof(DriverMethods,SetGammaRamp)==0x248);
static_assert(offsetof(DriverMethods,QuantizeBackbufferColor)==0x24c);
static_assert(offsetof(DriverMethods,CreateVertexProgram)==0x250);
static_assert(offsetof(DriverMethods,SetVertexProgramConstants)==0x254);
static_assert(offsetof(DriverMethods,ReleaseVertexProgram)==0x258);
static_assert(offsetof(DriverMethods,BindVertexProgram)==0x25c);
static_assert(offsetof(DriverMethods,DeleteDriver)==0x260);
static_assert(offsetof(DriverMethods,CreateCubeTextureDds)==0x264);
#endif
} // namespace dagor_native::dx9
