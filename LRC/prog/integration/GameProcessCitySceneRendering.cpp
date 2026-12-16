#include "GameProcessCitySceneRendering.h"
#include "GameProcessFoundation.h"
#include "GameProcessShaderLibrary.h"
#include "GameProcessShaderMaterials.h"
#include "GameProcessCityLightmapBinding.h"
#include "GameProcessCitySceneResolverLease.h"
#include "game/GameCubemap.h"
#include "game/GameHdrWaterServices.h"
#include "include/native_shader_globals.h"
#include "include/native_dx9_driver_dispatch.h"
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace sh=dagor_native::shaders;
namespace dx=dagor_native::dx9;
namespace {
GameProcessCitySceneRendering* activeRendering=nullptr;
std::uint8_t* cityGameActiveCell;
float *cityVisibleScaleCell,*cityVisibleRangeCell,*cityTransparentBigRadiusCell,
    *cityOpaqueBigRadiusCell,*cityTransparentBigVisibilityCell,*cityOpaqueBigVisibilityCell,
    *cityTransparentSmallVisibilityCell,*cityOpaqueSmallVisibilityCell,*cityVisibilityCoefficientCell,
    *cityTransparentSmallRadiusCell,*cityOpaqueSmallRadiusCell,*cityWarmupDistanceCell,*cityCurrentDistanceCell;
float* cityCameraPosition;
dx::MatrixTransform* cityWorldVPCell;
float** cityProjectionExtentsCell;
NativeGameOpaqueRenderGate** cityRenderGateCell;
std::int32_t *cityTransparencyNameCell,*citySkyNameCell,*cityLuminosityNameCell;
dx::InitializingDriver** cityDriverCell;
const void *cityIdentity4Cell,*cityIdentityAxesCell;
const std::uint32_t cityZero=0x00000000u,cityThreshold=0x3c23d70au;
const char citySceneSourceFile[]="../..\\prog/engine/Shaders\\scene.cpp";

GameProcessCitySceneRendering& Required(){
    if(!activeRendering)throw std::logic_error("Actual city visibility/warmup service is not active");
    return *activeRendering;
}
//Both are explicit original native prefixes. The canonical934e4c MUST own
//the actual0xd8 WaterRenderer, not an independently allocated0xc4 gate.
NativeGameWaterRenderer* WaterView(NativeGameOpaqueRenderGate* gate){
    static_assert(offsetof(NativeGameOpaqueRenderGate,suppressed)==0xc0);
    static_assert(offsetof(NativeGameWaterRenderer,suppressed)==0xc0);
    static_assert(offsetof(NativeGameWaterRenderer,surfaceHeight)==0xc8);
    return reinterpret_cast<NativeGameWaterRenderer*>(gate);
}
std::uint8_t __fastcall cityFrustumBox(const foundation::Box3* box,
    const foundation::BoxAxes* axes,const foundation::PerspectiveFrustum* frustum){
    return foundation::FrustumIntersectsBox(*box,*axes,*frustum)?1:0;
}
//The original0072125c is precisely FLD[ECX+c8]/RET0; preserve its ST0 ABI.
__declspec(naked) void cityWaterHeight(){__asm {
    fld dword ptr [ecx+0c8h]
    ret
}}
bool __fastcall cityShaderVector(std::int32_t name,const std::uint32_t* words){
    return sh::SetShaderGlobalVector(Required().Materials().Materials().globals,name,words);
}
bool __fastcall cityShaderReal(std::int32_t name,void*,float value){
    return sh::SetShaderGlobalReal(Required().Materials().Materials().globals,name,value);
}
void citySubmitted(){sh::CountRenderElementSubmitted(Required().Materials().Materials().renderCache);}

struct WarmupFrame {
    GameProcessCitySceneRendering& owner;
    GameProcessCitySceneLoader& loader;
    NativeCityShaderSceneMemberData& view;
    const NativeCityShaderSceneMemberData* source;
    const NativeCitySceneLoadCallbackMemberData* callback;
    ScopedNativeCityLightmaps lightmaps;
    bool sceneOpened=false;
    std::uint32_t previousMode;
    WarmupFrame(GameProcessCitySceneRendering& o,GameProcessCitySceneLoader& l,
        NativeCityShaderSceneMemberData& v)
        :owner(o),loader(l),view(v),source(&l.Members()),callback(&l.LoadCallbackMembers()),
          lightmaps(o.Materials(),l),previousMode(GameRenderCacheEnabled()){}
    void Validate()const{
        lightmaps.ValidateCandidate(loader);
        const auto& current=loader.Members();
        if(&current!=source||&loader.LoadCallbackMembers()!=callback||
            view.objects.entries!=current.objects.entries||view.objects.count!=current.objects.count||
            view.lightmaps.entries!=current.lightmaps.entries||view.lightmaps.count!=current.lightmaps.count)
            throw std::logic_error("Native city warmup's same-loader member view was replaced");
    }
    void Finish() noexcept {
        if(sceneOpened){
            try {auto* driver=owner.Materials().Materials().driver;
                if(driver)dx::Methods(*driver).EndScene(driver);
            }catch(...){}
            sceneOpened=false;
        }
        try{SetGameRenderCacheEnabled(static_cast<std::uint8_t>(previousMode));}catch(...){}
        //The existing actual lease restores only its own current resolver,
        //preserving an external replacement. Immediate warmup disables queueing.
        lightmaps.Restore();
    }
};
WarmupFrame* currentWarmup=nullptr;

//Host-only scope: the complete native resolver is borrowed from the ONE
//provider identity map. No duplicate scene/lightmap/allocator/global owner.
struct BorrowedWarmupFrame {
    GameProcessCitySceneRendering& owner;
    NativeCityShaderSceneMemberData& view;
    NativeCitySceneResolverLease& lease;
    bool sceneOpened=false;
    std::uint32_t previousMode;
    BorrowedWarmupFrame(GameProcessCitySceneRendering& o,NativeCityShaderSceneMemberData& v,
        NativeCitySceneResolverLease& l):owner(o),view(v),lease(l),previousMode(GameRenderCacheEnabled()){}
    void Validate()const{
        lease.Validate(view);
        if(owner.Materials().Materials().script.textureResolver!=&lease.Resolver())
            throw std::logic_error("Borrowed native warmup lost its SAME actual raw-lightmap resolver");
    }
    void Finish()noexcept{
        if(sceneOpened){
            try{auto* driver=owner.Materials().Materials().driver;if(driver)dx::Methods(*driver).EndScene(driver);}catch(...){}
            sceneOpened=false;
        }
        try{SetGameRenderCacheEnabled(static_cast<std::uint8_t>(previousMode));}catch(...){}
        //Its caller owns the resolver lease until all real queued borrows
        //have ended. This immediate native warmup does not restore it.
    }
};
BorrowedWarmupFrame* currentBorrowedWarmup=nullptr;

//Relocates the original STORE934fc4 using the EXISTING explicit one-slot
//resolver lease. Native ESI/EDX/EAX/flags survive the saved-register bridge.
void __fastcall cityPublishWarmupResolver(NativeCityShaderSceneMemberData* view){
    if(currentWarmup&&&currentWarmup->view==view){
        currentWarmup->Validate();
        if(Required().Materials().Materials().script.textureResolver!=&currentWarmup->lightmaps.NativeResolver())
            throw std::logic_error("Native warmup lost the canonical shader lightmap resolver");
        return;
    }
    if(currentBorrowedWarmup&&&currentBorrowedWarmup->view==view){currentBorrowedWarmup->Validate();return;}
    throw std::logic_error("Native warmup has no scoped SAME actual raw-lightmap view");
}
std::uint32_t __fastcall cityBeginScene(dx::InitializingDriver* driver){
    if((!currentWarmup&&!currentBorrowedWarmup)||driver!=Required().Materials().Materials().driver)
        throw std::logic_error("Native warmup BeginScene requires its SAME live driver");
    if(currentWarmup)currentWarmup->Validate();else currentBorrowedWarmup->Validate();
    const auto result=dx::Methods(*driver).BeginScene(driver);
    if(currentWarmup)currentWarmup->sceneOpened=result!=0;else currentBorrowedWarmup->sceneOpened=result!=0;
    return result;
}
std::uint32_t __fastcall cityEndScene(dx::InitializingDriver* driver){
    if((!currentWarmup&&!currentBorrowedWarmup)||driver!=Required().Materials().Materials().driver)
        throw std::logic_error("Native warmup EndScene requires its SAME live driver");
    if(currentWarmup)currentWarmup->Validate();else currentBorrowedWarmup->Validate();
    const auto result=dx::Methods(*driver).EndScene(driver);
    if(currentWarmup)currentWarmup->sceneOpened=false;else currentBorrowedWarmup->sceneOpened=false;
    return result;
}
}

__declspec(naked) std::uint8_t __fastcall CheckNativeCitySceneObjectVisibility(
    NativeCitySceneObjectData*,void*,const dx::MatrixTransform*,const float*,
    const foundation::PerspectiveFrustum*) {
    __asm {
        //00662b5c 57
        push edi
        //00662b5d 55
        push ebp
        //00662b5e 83ec38
        sub esp, 038h
        //00662b61 8bf9
        mov edi, ecx
        //00662b63 8b5748
        mov edx, dword ptr [edi + 048h]
        //00662b66 f6c201
        test dl, 1
        //00662b69 0f84ea040000
        je city_00663059
        //00662b6f d94734
        fld dword ptr [edi + 034h]
        //00662b72 d90544329000
        fld dword ptr [cityZero]
        //00662b78 d8d1
        _emit 0d8h
        _emit 0d1h
        //00662b7a dfe0
        _emit 0dfh
        _emit 0e0h
        //00662b7c 9e
        sahf
        //00662b7d 0f8384000000
        jae city_00662c07
        //00662b83 d9059cb59200
        push eax
        mov eax, dword ptr [cityVisibleRangeCell]
        fld dword ptr [eax]
        pop eax
        //00662b89 d8d2
        _emit 0d8h
        _emit 0d2h
        //00662b8b dfe0
        _emit 0dfh
        _emit 0e0h
        //00662b8d 9e
        sahf
        //00662b8e d9ca
        _emit 0d9h
        _emit 0cah
        //00662b90 7202
        jb city_00662b94
        //00662b92 ddd2
        _emit 0ddh
        _emit 0d2h
        city_00662b94:
        //00662b94 d94710
        fld dword ptr [edi + 010h]
        //00662b97 d9cb
        _emit 0d9h
        _emit 0cbh
        //00662b99 d80d98b59200
        push eax
        mov eax, dword ptr [cityVisibleScaleCell]
        fmul dword ptr [eax]
        pop eax
        //00662b9f d8c3
        _emit 0d8h
        _emit 0c3h
        //00662ba1 d8c8
        _emit 0d8h
        _emit 0c8h
        //00662ba3 d94704
        fld dword ptr [edi + 4]
        //00662ba6 d825c0999700
        push eax
        mov eax, dword ptr [cityCameraPosition]
        fsub dword ptr [eax]
        pop eax
        //00662bac d94708
        fld dword ptr [edi + 8]
        //00662baf d9c9
        _emit 0d9h
        _emit 0c9h
        //00662bb1 d8c8
        _emit 0d8h
        _emit 0c8h
        //00662bb3 d9c9
        _emit 0d9h
        _emit 0c9h
        //00662bb5 d825c4999700
        push eax
        mov eax, dword ptr [cityCameraPosition]
        fsub dword ptr [eax + 4]
        pop eax
        //00662bbb d8c8
        _emit 0d8h
        _emit 0c8h
        //00662bbd dec1
        _emit 0deh
        _emit 0c1h
        //00662bbf d9470c
        fld dword ptr [edi + 0ch]
        //00662bc2 d825c8999700
        push eax
        mov eax, dword ptr [cityCameraPosition]
        fsub dword ptr [eax + 8]
        pop eax
        //00662bc8 d8c8
        _emit 0d8h
        _emit 0c8h
        //00662bca dec1
        _emit 0deh
        _emit 0c1h
        //00662bcc d8d1
        _emit 0d8h
        _emit 0d1h
        //00662bce d9c9
        _emit 0d9h
        _emit 0c9h
        //00662bd0 ddd8
        _emit 0ddh
        _emit 0d8h
        //00662bd2 dfe0
        _emit 0dfh
        _emit 0e0h
        //00662bd4 9e
        sahf
        //00662bd5 0f8766040000
        ja city_00663041
        //00662bdb d9055c489300
        push eax
        mov eax, dword ptr [cityCurrentDistanceCell]
        fld dword ptr [eax]
        pop eax
        //00662be1 d8d3
        _emit 0d8h
        _emit 0d3h
        //00662be3 dfe0
        _emit 0dfh
        _emit 0e0h
        //00662be5 9e
        sahf
        //00662be6 0f84e4040000
        je city_006630d0
        //00662bec d9cc
        _emit 0d9h
        _emit 0cch
        //00662bee d8c8
        _emit 0d8h
        _emit 0c8h
        //00662bf0 d9e1
        _emit 0d9h
        _emit 0e1h
        //00662bf2 dee9
        _emit 0deh
        _emit 0e9h
        //00662bf4 d9cb
        _emit 0d9h
        _emit 0cbh
        //00662bf6 d8c8
        _emit 0d8h
        _emit 0c8h
        //00662bf8 d8db
        _emit 0d8h
        _emit 0dbh
        //00662bfa d9ca
        _emit 0d9h
        _emit 0cah
        //00662bfc ddd8
        _emit 0ddh
        _emit 0d8h
        //00662bfe dfe0
        _emit 0dfh
        _emit 0e0h
        //00662c00 9e
        sahf
        //00662c01 0f8226040000
        jb city_0066302d
        city_00662c07:
        //00662c07 8b0d4c4e9300
        mov ecx, dword ptr [cityRenderGateCell]
        mov ecx, dword ptr [ecx]
        //00662c0d 85c9
        test ecx, ecx
        //00662c0f 740f
        je city_00662c20
        //00662c11 0fb681c0000000
        movzx eax, byte ptr [ecx + 0c0h]
        //00662c18 85c0
        test eax, eax
        //00662c1a 0f8543040000
        jne city_00663063
        city_00662c20:
        //00662c20 f6c240
        test dl, 040h
        //00662c23 742e
        je city_00662c53
        //00662c25 a1a0b59200
        mov eax, dword ptr [cityTransparentBigRadiusCell]
        mov eax, dword ptr [eax]
        //00662c2a 8b154c489300
        mov edx, dword ptr [cityTransparentSmallRadiusCell]
        mov edx, dword ptr [edx]
        //00662c30 8b2da8b59200
        mov ebp, dword ptr [cityTransparentBigVisibilityCell]
        mov ebp, dword ptr [ebp]
        //00662c36 8944240c
        mov dword ptr [esp + 0ch], eax
        //00662c3a a1b0b59200
        mov eax, dword ptr [cityTransparentSmallVisibilityCell]
        mov eax, dword ptr [eax]
        //00662c3f 89542408
        mov dword ptr [esp + 8], edx
        //00662c43 892c24
        mov dword ptr [esp], ebp
        //00662c46 89442404
        mov dword ptr [esp + 4], eax
        //00662c4a c644241001
        mov byte ptr [esp + 010h], 1
        //00662c4f d9c9
        _emit 0d9h
        _emit 0c9h
        //00662c51 eb2c
        jmp city_00662c7f
        city_00662c53:
        //00662c53 a1a4b59200
        mov eax, dword ptr [cityOpaqueBigRadiusCell]
        mov eax, dword ptr [eax]
        //00662c58 8b1550489300
        mov edx, dword ptr [cityOpaqueSmallRadiusCell]
        mov edx, dword ptr [edx]
        //00662c5e 8b2dacb59200
        mov ebp, dword ptr [cityOpaqueBigVisibilityCell]
        mov ebp, dword ptr [ebp]
        //00662c64 8944240c
        mov dword ptr [esp + 0ch], eax
        //00662c68 a1b4b59200
        mov eax, dword ptr [cityOpaqueSmallVisibilityCell]
        mov eax, dword ptr [eax]
        //00662c6d 89542408
        mov dword ptr [esp + 8], edx
        //00662c71 892c24
        mov dword ptr [esp], ebp
        //00662c74 89442404
        mov dword ptr [esp + 4], eax
        //00662c78 c644241001
        mov byte ptr [esp + 010h], 1
        //00662c7d d9c9
        _emit 0d9h
        _emit 0c9h
        city_00662c7f:
        //00662c7f d8d9
        _emit 0d8h
        _emit 0d9h
        //00662c81 dfe0
        _emit 0dfh
        _emit 0e0h
        //00662c83 9e
        sahf
        //00662c84 0f86c9000000
        jbe city_00662d53
        //00662c8a d944240c
        fld dword ptr [esp + 0ch]
        //00662c8e d94710
        fld dword ptr [edi + 010h]
        //00662c91 d8d1
        _emit 0d8h
        _emit 0d1h
        //00662c93 dfe0
        _emit 0dfh
        _emit 0e0h
        //00662c95 9e
        sahf
        //00662c96 0f833f040000
        jae city_006630db
        //00662c9c d9442408
        fld dword ptr [esp + 8]
        //00662ca0 d8d1
        _emit 0d8h
        _emit 0d1h
        //00662ca2 dfe0
        _emit 0dfh
        _emit 0e0h
        //00662ca4 9e
        sahf
        //00662ca5 760a
        jbe city_00662cb1
        //00662ca7 ddd8
        _emit 0ddh
        _emit 0d8h
        //00662ca9 ddd9
        _emit 0ddh
        _emit 0d9h
        //00662cab d9442404
        fld dword ptr [esp + 4]
        //00662caf eb2d
        jmp city_00662cde
        city_00662cb1:
        //00662cb1 0fb6442410
        movzx eax, byte ptr [esp + 010h]
        //00662cb6 85c0
        test eax, eax
        //00662cb8 741d
        je city_00662cd7
        //00662cba d9442404
        fld dword ptr [esp + 4]
        //00662cbe d9c2
        _emit 0d9h
        _emit 0c2h
        //00662cc0 d8e2
        _emit 0d8h
        _emit 0e2h
        //00662cc2 d9ca
        _emit 0d9h
        _emit 0cah
        //00662cc4 deec
        _emit 0deh
        _emit 0ech
        //00662cc6 d9cb
        _emit 0d9h
        _emit 0cbh
        //00662cc8 def9
        _emit 0deh
        _emit 0f9h
        //00662cca d90424
        fld dword ptr [esp]
        //00662ccd d8e3
        _emit 0d8h
        _emit 0e3h
        //00662ccf dec9
        _emit 0deh
        _emit 0c9h
        //00662cd1 dec2
        _emit 0deh
        _emit 0c2h
        //00662cd3 d9c9
        _emit 0d9h
        _emit 0c9h
        //00662cd5 eb07
        jmp city_00662cde
        city_00662cd7:
        //00662cd7 ddd8
        _emit 0ddh
        _emit 0d8h
        //00662cd9 ddd9
        _emit 0ddh
        _emit 0d9h
        //00662cdb d90424
        fld dword ptr [esp]
        city_00662cde:
        //00662cde d81548329000
        fcom dword ptr [cityThreshold]
        //00662ce4 dfe0
        _emit 0dfh
        _emit 0e0h
        //00662ce6 9e
        sahf
        //00662ce7 7719
        ja city_00662d02
        //00662ce9 ddd8
        _emit 0ddh
        _emit 0d8h
        //00662ceb ddd8
        _emit 0ddh
        _emit 0d8h
        //00662ced ddd8
        _emit 0ddh
        _emit 0d8h
        //00662cef 8b5748
        mov edx, dword ptr [edi + 048h]
        //00662cf2 83e2fd
        and edx, 0fffffffdh
        //00662cf5 33c0
        xor eax, eax
        //00662cf7 895748
        mov dword ptr [edi + 048h], edx
        //00662cfa 83c438
        add esp, 038h
        //00662cfd 5d
        pop ebp
        //00662cfe 5f
        pop edi
        //00662cff c20c00
        ret 0ch
        city_00662d02:
        //00662d02 dec1
        _emit 0deh
        _emit 0c1h
        //00662d04 d80db8b59200
        push eax
        mov eax, dword ptr [cityVisibilityCoefficientCell]
        fmul dword ptr [eax]
        pop eax
        //00662d0a d94704
        fld dword ptr [edi + 4]
        //00662d0d d9c9
        _emit 0d9h
        _emit 0c9h
        //00662d0f d8c8
        _emit 0d8h
        _emit 0c8h
        //00662d11 d9c9
        _emit 0d9h
        _emit 0c9h
        //00662d13 d825c0999700
        push eax
        mov eax, dword ptr [cityCameraPosition]
        fsub dword ptr [eax]
        pop eax
        //00662d19 d8c8
        _emit 0d8h
        _emit 0c8h
        //00662d1b d94708
        fld dword ptr [edi + 8]
        //00662d1e d825c4999700
        push eax
        mov eax, dword ptr [cityCameraPosition]
        fsub dword ptr [eax + 4]
        pop eax
        //00662d24 d9470c
        fld dword ptr [edi + 0ch]
        //00662d27 d9c9
        _emit 0d9h
        _emit 0c9h
        //00662d29 d8c8
        _emit 0d8h
        _emit 0c8h
        //00662d2b dec2
        _emit 0deh
        _emit 0c2h
        //00662d2d d825c8999700
        push eax
        mov eax, dword ptr [cityCameraPosition]
        fsub dword ptr [eax + 8]
        pop eax
        //00662d33 d8c8
        _emit 0d8h
        _emit 0c8h
        //00662d35 dec1
        _emit 0deh
        _emit 0c1h
        //00662d37 ded9
        _emit 0deh
        _emit 0d9h
        //00662d39 dfe0
        _emit 0dfh
        _emit 0e0h
        //00662d3b 9e
        sahf
        //00662d3c 7615
        jbe city_00662d53
        //00662d3e ddd8
        _emit 0ddh
        _emit 0d8h
        //00662d40 8b5748
        mov edx, dword ptr [edi + 048h]
        //00662d43 83e2fd
        and edx, 0fffffffdh
        //00662d46 33c0
        xor eax, eax
        //00662d48 895748
        mov dword ptr [edi + 048h], edx
        //00662d4b 83c438
        add esp, 038h
        //00662d4e 5d
        pop ebp
        //00662d4f 5f
        pop edi
        //00662d50 c20c00
        ret 0ch
        city_00662d53:
        //00662d53 8d6f04
        lea ebp, [edi + 4]
        //00662d56 8b542444
        mov edx, dword ptr [esp + 044h]
        //00662d5a 8b442448
        mov eax, dword ptr [esp + 048h]
        //00662d5e d94710
        fld dword ptr [edi + 010h]
        //00662d61 d94704
        fld dword ptr [edi + 4]
        //00662d64 d94708
        fld dword ptr [edi + 8]
        //00662d67 d9470c
        fld dword ptr [edi + 0ch]
        //00662d6a d94208
        fld dword ptr [edx + 8]
        //00662d6d d8cb
        _emit 0d8h
        _emit 0cbh
        //00662d6f d84238
        fadd dword ptr [edx + 038h]
        //00662d72 d94218
        fld dword ptr [edx + 018h]
        //00662d75 d8cb
        _emit 0d8h
        _emit 0cbh
        //00662d77 dec1
        _emit 0deh
        _emit 0c1h
        //00662d79 d94228
        fld dword ptr [edx + 028h]
        //00662d7c d8ca
        _emit 0d8h
        _emit 0cah
        //00662d7e dec1
        _emit 0deh
        _emit 0c1h
        //00662d80 d94008
        fld dword ptr [eax + 8]
        //00662d83 d8cd
        _emit 0d8h
        _emit 0cdh
        //00662d85 d9c1
        _emit 0d9h
        _emit 0c1h
        //00662d87 d8c1
        _emit 0d8h
        _emit 0c1h
        //00662d89 d8d7
        _emit 0d8h
        _emit 0d7h
        //00662d8b dfe0
        _emit 0dfh
        _emit 0e0h
        //00662d8d 9e
        sahf
        //00662d8e d95c2430
        fstp dword ptr [esp + 030h]
        //00662d92 7718
        ja city_00662dac
        //00662d94 dddc
        _emit 0ddh
        _emit 0dch
        //00662d96 ddd8
        _emit 0ddh
        _emit 0d8h
        //00662d98 ddd8
        _emit 0ddh
        _emit 0d8h
        //00662d9a ddd8
        _emit 0ddh
        _emit 0d8h
        //00662d9c ddd9
        _emit 0ddh
        _emit 0d9h
        //00662d9e ddd9
        _emit 0ddh
        _emit 0d9h
        //00662da0 ddd8
        _emit 0ddh
        _emit 0d8h
        //00662da2 b8ff0f0200
        mov eax, 020fffh
        //00662da7 e9bc010000
        jmp city_00662f68
        city_00662dac:
        //00662dac d9cc
        _emit 0d9h
        _emit 0cch
        //00662dae d9542434
        fst dword ptr [esp + 034h]
        //00662db2 8b542444
        mov edx, dword ptr [esp + 044h]
        //00662db6 8b442448
        mov eax, dword ptr [esp + 048h]
        //00662dba d9420c
        fld dword ptr [edx + 0ch]
        //00662dbd dec9
        _emit 0deh
        _emit 0c9h
        //00662dbf d9cc
        _emit 0d9h
        _emit 0cch
        //00662dc1 dee9
        _emit 0deh
        _emit 0e9h
        //00662dc3 d9421c
        fld dword ptr [edx + 01ch]
        //00662dc6 d8cb
        _emit 0d8h
        _emit 0cbh
        //00662dc8 dec4
        _emit 0deh
        _emit 0c4h
        //00662dca d9422c
        fld dword ptr [edx + 02ch]
        //00662dcd d8ca
        _emit 0d8h
        _emit 0cah
        //00662dcf dec4
        _emit 0deh
        _emit 0c4h
        //00662dd1 d9cb
        _emit 0d9h
        _emit 0cbh
        //00662dd3 d8423c
        fadd dword ptr [edx + 03ch]
        //00662dd6 d9542428
        fst dword ptr [esp + 028h]
        //00662dda d9400c
        fld dword ptr [eax + 0ch]
        //00662ddd d8cd
        _emit 0d8h
        _emit 0cdh
        //00662ddf d954242c
        fst dword ptr [esp + 02ch]
        //00662de3 dee9
        _emit 0deh
        _emit 0e9h
        //00662de5 d8d3
        _emit 0d8h
        _emit 0d3h
        //00662de7 dfe0
        _emit 0dfh
        _emit 0e0h
        //00662de9 d95c2424
        fstp dword ptr [esp + 024h]
        //00662ded 9e
        sahf
        //00662dee d9442434
        fld dword ptr [esp + 034h]
        //00662df2 7316
        jae city_00662e0a
        //00662df4 ddd8
        _emit 0ddh
        _emit 0d8h
        //00662df6 ddda
        _emit 0ddh
        _emit 0dah
        //00662df8 ddd9
        _emit 0ddh
        _emit 0d9h
        //00662dfa ddd8
        _emit 0ddh
        _emit 0d8h
        //00662dfc ddd8
        _emit 0ddh
        _emit 0d8h
        //00662dfe ddd8
        _emit 0ddh
        _emit 0d8h
        //00662e00 b8ff0f0100
        mov eax, 010fffh
        //00662e05 e95e010000
        jmp city_00662f68
        city_00662e0a:
        //00662e0a 8b542444
        mov edx, dword ptr [esp + 044h]
        //00662e0e 8b442448
        mov eax, dword ptr [esp + 048h]
        //00662e12 d902
        fld dword ptr [edx]
        //00662e14 d8c9
        _emit 0d8h
        _emit 0c9h
        //00662e16 d94210
        fld dword ptr [edx + 010h]
        //00662e19 d8cc
        _emit 0d8h
        _emit 0cch
        //00662e1b dec1
        _emit 0deh
        _emit 0c1h
        //00662e1d d94220
        fld dword ptr [edx + 020h]
        //00662e20 d8cb
        _emit 0d8h
        _emit 0cbh
        //00662e22 dec1
        _emit 0deh
        _emit 0c1h
        //00662e24 d84230
        fadd dword ptr [edx + 030h]
        //00662e27 d9542420
        fst dword ptr [esp + 020h]
        //00662e2b d900
        fld dword ptr [eax]
        //00662e2d d8ce
        _emit 0d8h
        _emit 0ceh
        //00662e2f d9542414
        fst dword ptr [esp + 014h]
        //00662e33 dec1
        _emit 0deh
        _emit 0c1h
        //00662e35 d954241c
        fst dword ptr [esp + 01ch]
        //00662e39 d9442428
        fld dword ptr [esp + 028h]
        //00662e3d d844242c
        fadd dword ptr [esp + 02ch]
        //00662e41 d9e0
        _emit 0d9h
        _emit 0e0h
        //00662e43 d9c9
        _emit 0d9h
        _emit 0c9h
        //00662e45 d8d9
        _emit 0d8h
        _emit 0d9h
        //00662e47 dfe0
        _emit 0dfh
        _emit 0e0h
        //00662e49 d95c2418
        fstp dword ptr [esp + 018h]
        //00662e4d 9e
        sahf
        //00662e4e 0f8603010000
        jbe city_00662f57
        //00662e54 d9442420
        fld dword ptr [esp + 020h]
        //00662e58 d8642414
        fsub dword ptr [esp + 014h]
        //00662e5c d9542420
        fst dword ptr [esp + 020h]
        //00662e60 d9442428
        fld dword ptr [esp + 028h]
        //00662e64 d844242c
        fadd dword ptr [esp + 02ch]
        //00662e68 d9c9
        _emit 0d9h
        _emit 0c9h
        //00662e6a d8d9
        _emit 0d8h
        _emit 0d9h
        //00662e6c dfe0
        _emit 0dfh
        _emit 0e0h
        //00662e6e 9e
        sahf
        //00662e6f d95c2414
        fstp dword ptr [esp + 014h]
        //00662e73 7616
        jbe city_00662e8b
        //00662e75 ddd8
        _emit 0ddh
        _emit 0d8h
        //00662e77 ddda
        _emit 0ddh
        _emit 0dah
        //00662e79 ddd9
        _emit 0ddh
        _emit 0d9h
        //00662e7b ddd8
        _emit 0ddh
        _emit 0d8h
        //00662e7d ddd8
        _emit 0ddh
        _emit 0d8h
        //00662e7f ddd8
        _emit 0ddh
        _emit 0d8h
        //00662e81 b8ff2f0000
        mov eax, 02fffh
        //00662e86 e9dd000000
        jmp city_00662f68
        city_00662e8b:
        //00662e8b 8b542444
        mov edx, dword ptr [esp + 044h]
        //00662e8f 8b442448
        mov eax, dword ptr [esp + 048h]
        //00662e93 d84a04
        fmul dword ptr [edx + 4]
        //00662e96 d9ca
        _emit 0d9h
        _emit 0cah
        //00662e98 d84a14
        fmul dword ptr [edx + 014h]
        //00662e9b dec2
        _emit 0deh
        _emit 0c2h
        //00662e9d d84a24
        fmul dword ptr [edx + 024h]
        //00662ea0 dec1
        _emit 0deh
        _emit 0c1h
        //00662ea2 d84234
        fadd dword ptr [edx + 034h]
        //00662ea5 d94004
        fld dword ptr [eax + 4]
        //00662ea8 decb
        _emit 0deh
        _emit 0cbh
        //00662eaa d9c0
        _emit 0d9h
        _emit 0c0h
        //00662eac d8c3
        _emit 0d8h
        _emit 0c3h
        //00662eae d8542418
        fcom dword ptr [esp + 018h]
        //00662eb2 dfe0
        _emit 0dfh
        _emit 0e0h
        //00662eb4 9e
        sahf
        //00662eb5 0f868b000000
        jbe city_00662f46
        //00662ebb d9cb
        _emit 0d9h
        _emit 0cbh
        //00662ebd dee9
        _emit 0deh
        _emit 0e9h
        //00662ebf d8542414
        fcom dword ptr [esp + 014h]
        //00662ec3 dfe0
        _emit 0dfh
        _emit 0e0h
        //00662ec5 9e
        sahf
        //00662ec6 776f
        ja city_00662f37
        //00662ec8 d9c9
        _emit 0d9h
        _emit 0c9h
        //00662eca d8db
        _emit 0d8h
        _emit 0dbh
        //00662ecc d9ca
        _emit 0d9h
        _emit 0cah
        //00662ece ddd8
        _emit 0ddh
        _emit 0d8h
        //00662ed0 dfe0
        _emit 0dfh
        _emit 0e0h
        //00662ed2 9e
        sahf
        //00662ed3 7657
        jbe city_00662f2c
        //00662ed5 d9442430
        fld dword ptr [esp + 030h]
        //00662ed9 d85c2414
        fcomp dword ptr [esp + 014h]
        //00662edd dfe0
        _emit 0dfh
        _emit 0e0h
        //00662edf 9e
        sahf
        //00662ee0 0f87fe010000
        ja city_006630e4
        //00662ee6 d944242c
        fld dword ptr [esp + 02ch]
        //00662eea d8642428
        fsub dword ptr [esp + 028h]
        //00662eee d954242c
        fst dword ptr [esp + 02ch]
        //00662ef2 d9442420
        fld dword ptr [esp + 020h]
        //00662ef6 ded9
        _emit 0deh
        _emit 0d9h
        //00662ef8 dfe0
        _emit 0dfh
        _emit 0e0h
        //00662efa 9e
        sahf
        //00662efb 0f86ea010000
        jbe city_006630eb
        //00662f01 d944241c
        fld dword ptr [esp + 01ch]
        //00662f05 d85c2424
        fcomp dword ptr [esp + 024h]
        //00662f09 dfe0
        _emit 0dfh
        _emit 0e0h
        //00662f0b 9e
        sahf
        //00662f0c 0f87e0010000
        ja city_006630f2
        //00662f12 d9c9
        _emit 0d9h
        _emit 0c9h
        //00662f14 d85c242c
        fcomp dword ptr [esp + 02ch]
        //00662f18 dfe0
        _emit 0dfh
        _emit 0e0h
        //00662f1a 9e
        sahf
        //00662f1b 7611
        jbe city_00662f2e
        //00662f1d d8542424
        fcom dword ptr [esp + 024h]
        //00662f21 dfe0
        _emit 0dfh
        _emit 0e0h
        //00662f23 9e
        sahf
        //00662f24 7708
        ja city_00662f2e
        //00662f26 ddd8
        _emit 0ddh
        _emit 0d8h
        //00662f28 33c0
        xor eax, eax
        //00662f2a eb3c
        jmp city_00662f68
        city_00662f2c:
        //00662f2c ddd9
        _emit 0ddh
        _emit 0d9h
        city_00662f2e:
        //00662f2e ddd8
        _emit 0ddh
        _emit 0d8h
        //00662f30 b8ff0f0000
        mov eax, 0fffh
        //00662f35 eb31
        jmp city_00662f68
        city_00662f37:
        //00662f37 ddd8
        _emit 0ddh
        _emit 0d8h
        //00662f39 ddd8
        _emit 0ddh
        _emit 0d8h
        //00662f3b ddd8
        _emit 0ddh
        _emit 0d8h
        //00662f3d ddd8
        _emit 0ddh
        _emit 0d8h
        //00662f3f b8ff4f0000
        mov eax, 04fffh
        //00662f44 eb22
        jmp city_00662f68
        city_00662f46:
        //00662f46 ddd9
        _emit 0ddh
        _emit 0d9h
        //00662f48 ddd9
        _emit 0ddh
        _emit 0d9h
        //00662f4a ddd8
        _emit 0ddh
        _emit 0d8h
        //00662f4c ddd8
        _emit 0ddh
        _emit 0d8h
        //00662f4e ddd8
        _emit 0ddh
        _emit 0d8h
        //00662f50 b8ff8f0000
        mov eax, 08fffh
        //00662f55 eb11
        jmp city_00662f68
        city_00662f57:
        //00662f57 ddd8
        _emit 0ddh
        _emit 0d8h
        //00662f59 ddda
        _emit 0ddh
        _emit 0dah
        //00662f5b ddd9
        _emit 0ddh
        _emit 0d9h
        //00662f5d ddd8
        _emit 0ddh
        _emit 0d8h
        //00662f5f ddd8
        _emit 0ddh
        _emit 0d8h
        //00662f61 ddd8
        _emit 0ddh
        _emit 0d8h
        //00662f63 b8ff1f0000
        mov eax, 01fffh
        city_00662f68:
        //00662f68 a900f0ff01
        test eax, 01fff000h
        //00662f6d 0f85a7000000
        jne city_0066301a
        //00662f73 8b4730
        mov eax, dword ptr [edi + 030h]
        //00662f76 85c0
        test eax, eax
        //00662f78 740a
        je city_00662f84
        //00662f7a 83780400
        cmp dword ptr [eax + 4], 0
        //00662f7e 0f8483000000
        je city_00663007
        city_00662f84:
        //00662f84 8b44244c
        mov eax, dword ptr [esp + 04ch]
        //00662f88 85c0
        test eax, eax
        //00662f8a 742c
        je city_00662fb8
        //00662f8c 8d4f18
        lea ecx, [edi + 018h]
        //00662f8f 8b44244c
        mov eax, dword ptr [esp + 04ch]
        //00662f93 50
        push eax
        //00662f94 ba80879700
        mov edx, dword ptr [cityIdentityAxesCell]
        //00662f99 e8de6c0100
        call cityFrustumBox
        //00662f9e 0fb6c0
        movzx eax, al
        //00662fa1 85c0
        test eax, eax
        //00662fa3 7513
        jne city_00662fb8
        //00662fa5 8b5748
        mov edx, dword ptr [edi + 048h]
        //00662fa8 83e2fd
        and edx, 0fffffffdh
        //00662fab 33c0
        xor eax, eax
        //00662fad 895748
        mov dword ptr [edi + 048h], edx
        //00662fb0 83c438
        add esp, 038h
        //00662fb3 5d
        pop ebp
        //00662fb4 5f
        pop edi
        //00662fb5 c20c00
        ret 0ch
        city_00662fb8:
        //00662fb8 8b4748
        mov eax, dword ptr [edi + 048h]
        //00662fbb 83c802
        or eax, 2
        //00662fbe 8b4f44
        mov ecx, dword ptr [edi + 044h]
        //00662fc1 85c9
        test ecx, ecx
        //00662fc3 7421
        je city_00662fe6
        //00662fc5 894748
        mov dword ptr [edi + 048h], eax
        //00662fc8 8b01
        mov eax, dword ptr [ecx]
        //00662fca 8d5718
        lea edx, [edi + 018h]
        //00662fcd 52
        push edx
        //00662fce 55
        push ebp
        //00662fcf ff10
        call dword ptr [eax]
        //00662fd1 0fb6c0
        movzx eax, al
        //00662fd4 85c0
        test eax, eax
        //00662fd6 740b
        je city_00662fe3
        //00662fd8 8b4748
        mov eax, dword ptr [edi + 048h]
        //00662fdb 83c810
        or eax, 010h
        //00662fde 894748
        mov dword ptr [edi + 048h], eax
        //00662fe1 eb09
        jmp city_00662fec
        city_00662fe3:
        //00662fe3 8b4748
        mov eax, dword ptr [edi + 048h]
        city_00662fe6:
        //00662fe6 83e0ef
        and eax, 0ffffffefh
        //00662fe9 894748
        mov dword ptr [edi + 048h], eax
        city_00662fec:
        //00662fec a804
        test al, 4
        //00662fee 740d
        je city_00662ffd
        //00662ff0 b801000000
        mov eax, 1
        //00662ff5 83c438
        add esp, 038h
        //00662ff8 5d
        pop ebp
        //00662ff9 5f
        pop edi
        //00662ffa c20c00
        ret 0ch
        city_00662ffd:
        //00662ffd 33c0
        xor eax, eax
        //00662fff 83c438
        add esp, 038h
        //00663002 5d
        pop ebp
        //00663003 5f
        pop edi
        //00663004 c20c00
        ret 0ch
        city_00663007:
        //00663007 8b5748
        mov edx, dword ptr [edi + 048h]
        //0066300a 83e2fd
        and edx, 0fffffffdh
        //0066300d 33c0
        xor eax, eax
        //0066300f 895748
        mov dword ptr [edi + 048h], edx
        //00663012 83c438
        add esp, 038h
        //00663015 5d
        pop ebp
        //00663016 5f
        pop edi
        //00663017 c20c00
        ret 0ch
        city_0066301a:
        //0066301a 8b5748
        mov edx, dword ptr [edi + 048h]
        //0066301d 83e2fd
        and edx, 0fffffffdh
        //00663020 33c0
        xor eax, eax
        //00663022 895748
        mov dword ptr [edi + 048h], edx
        //00663025 83c438
        add esp, 038h
        //00663028 5d
        pop ebp
        //00663029 5f
        pop edi
        //0066302a c20c00
        ret 0ch
        city_0066302d:
        //0066302d ddd8
        _emit 0ddh
        _emit 0d8h
        //0066302f ddd8
        _emit 0ddh
        _emit 0d8h
        //00663031 83e2fd
        and edx, 0fffffffdh
        //00663034 33c0
        xor eax, eax
        //00663036 895748
        mov dword ptr [edi + 048h], edx
        //00663039 83c438
        add esp, 038h
        //0066303c 5d
        pop ebp
        //0066303d 5f
        pop edi
        //0066303e c20c00
        ret 0ch
        city_00663041:
        //00663041 dddb
        _emit 0ddh
        _emit 0dbh
        //00663043 ddda
        _emit 0ddh
        _emit 0dah
        //00663045 ddd8
        _emit 0ddh
        _emit 0d8h
        //00663047 ddd8
        _emit 0ddh
        _emit 0d8h
        //00663049 83e2fd
        and edx, 0fffffffdh
        //0066304c 33c0
        xor eax, eax
        //0066304e 895748
        mov dword ptr [edi + 048h], edx
        //00663051 83c438
        add esp, 038h
        //00663054 5d
        pop ebp
        //00663055 5f
        pop edi
        //00663056 c20c00
        ret 0ch
        city_00663059:
        //00663059 33c0
        xor eax, eax
        //0066305b 83c438
        add esp, 038h
        //0066305e 5d
        pop ebp
        //0066305f 5f
        pop edi
        //00663060 c20c00
        ret 0ch
        city_00663063:
        //00663063 ddd8
        _emit 0ddh
        _emit 0d8h
        //00663065 ddd8
        _emit 0ddh
        _emit 0d8h
        //00663067 e8f0e10b00
        call cityWaterHeight
        //0066306c d85f1c
        fcomp dword ptr [edi + 01ch]
        //0066306f dfe0
        _emit 0dfh
        _emit 0e0h
        //00663071 9e
        sahf
        //00663072 7333
        jae city_006630a7
        city_00663074:
        //00663074 8d0c24
        lea ecx, [esp]
        //00663077 8d6c2408
        lea ebp, [esp + 8]
        //0066307b 8d542404
        lea edx, [esp + 4]
        //0066307f 8d442410
        lea eax, [esp + 010h]
        //00663083 50
        push eax
        //00663084 52
        push edx
        //00663085 55
        push ebp
        //00663086 51
        push ecx
        //00663087 8d44241c
        lea eax, [esp + 01ch]
        //0066308b 8b0d4c4e9300
        mov ecx, dword ptr [cityRenderGateCell]
        mov ecx, dword ptr [ecx]
        //00663091 50
        push eax
        //00663092 e84959ffff
        call ReadGameWaterSpheres
        //00663097 d94734
        fld dword ptr [edi + 034h]
        //0066309a d90544329000
        fld dword ptr [cityZero]
        //006630a0 d9c9
        _emit 0d9h
        _emit 0c9h
        //006630a2 e9d8fbffff
        jmp city_00662c7f
        city_006630a7:
        //006630a7 8b0d4c4e9300
        mov ecx, dword ptr [cityRenderGateCell]
        mov ecx, dword ptr [ecx]
        //006630ad e8aae10b00
        call cityWaterHeight
        //006630b2 d85f28
        fcomp dword ptr [edi + 028h]
        //006630b5 dfe0
        _emit 0dfh
        _emit 0e0h
        //006630b7 9e
        sahf
        //006630b8 77ba
        ja city_00663074
        //006630ba d90544329000
        fld dword ptr [cityZero]
        //006630c0 c744240c00000000
        mov dword ptr [esp + 0ch], 0
        //006630c8 d94734
        fld dword ptr [edi + 034h]
        //006630cb e9affbffff
        jmp city_00662c7f
        city_006630d0:
        //006630d0 ddd8
        _emit 0ddh
        _emit 0d8h
        //006630d2 dddb
        _emit 0ddh
        _emit 0dbh
        //006630d4 ddda
        _emit 0ddh
        _emit 0dah
        //006630d6 e92cfbffff
        jmp city_00662c07
        city_006630db:
        //006630db ddd9
        _emit 0ddh
        _emit 0d9h
        //006630dd ddd8
        _emit 0ddh
        _emit 0d8h
        //006630df e96ffcffff
        jmp city_00662d53
        city_006630e4:
        //006630e4 ddd9
        _emit 0ddh
        _emit 0d9h
        //006630e6 e943feffff
        jmp city_00662f2e
        city_006630eb:
        //006630eb ddd9
        _emit 0ddh
        _emit 0d9h
        //006630ed e93cfeffff
        jmp city_00662f2e
        city_006630f2:
        //006630f2 ddd9
        _emit 0ddh
        _emit 0d9h
        //006630f4 e935feffff
        jmp city_00662f2e
    }
}

__declspec(naked) void ResetNativeCitySceneLightConstants() {
    __asm {
        //006630fc 83ec20
        sub esp, 020h
        //006630ff 33c0
        xor eax, eax
        //00663101 89442410
        mov dword ptr [esp + 010h], eax
        //00663105 8b0db4b79200
        mov ecx, dword ptr [citySkyNameCell]
        mov ecx, dword ptr [ecx]
        //0066310b 8d542410
        lea edx, [esp + 010h]
        //0066310f c7442414000020c1
        mov dword ptr [esp + 014h], 0c1200000h
        //00663117 89442418
        mov dword ptr [esp + 018h], eax
        //0066311b c744241c0000803f
        mov dword ptr [esp + 01ch], 03f800000h
        //00663123 e8e40affff
        call cityShaderVector
        //00663128 33c0
        xor eax, eax
        //0066312a 8b0db8b79200
        mov ecx, dword ptr [cityLuminosityNameCell]
        mov ecx, dword ptr [ecx]
        //00663130 8d1424
        lea edx, [esp]
        //00663133 890424
        mov dword ptr [esp], eax
        //00663136 89442404
        mov dword ptr [esp + 4], eax
        //0066313a 89442408
        mov dword ptr [esp + 8], eax
        //0066313e 8944240c
        mov dword ptr [esp + 0ch], eax
        //00663142 e8c50affff
        call cityShaderVector
        //00663147 83c420
        add esp, 020h
        //0066314a c3
        ret
    }
}

__declspec(naked) void __fastcall WarmupNativeCitySceneMeshes(NativeCityShaderSceneMemberData*) {
    __asm {
        //00660b7c 56
        push esi
        //00660b7d 53
        push ebx
        //00660b7e 81ec54010000
        sub esp, 0154h
        //00660b84 8bf1
        mov esi, ecx
        //00660b86 0fb605944f9300
        mov eax, dword ptr [cityGameActiveCell]
        movzx eax, byte ptr [eax]
        //00660b8d 85c0
        test eax, eax
        //00660b8f 7509
        jne city_00660b9a
        //00660b91 81c454010000
        add esp, 0154h
        //00660b97 5b
        pop ebx
        //00660b98 5e
        pop esi
        //00660b99 c3
        ret
        city_00660b9a:
        //00660b9a a158489300
        mov eax, dword ptr [cityWarmupDistanceCell]
        mov eax, dword ptr [eax]
        //00660b9f a35c489300
        push ecx
        mov ecx, dword ptr [cityCurrentDistanceCell]
        mov dword ptr [ecx], eax
        pop ecx
        //00660ba4 8935c44f9300
        pushfd
        pushad
        mov ecx, esi
        call cityPublishWarmupResolver
        popad
        popfd
        //00660baa e8d1e5feff
        call GameRenderCacheEnabled
        //00660baf 8bd8
        mov ebx, eax
        //00660bb1 33c9
        xor ecx, ecx
        //00660bb3 e878e4feff
        call SetGameRenderCacheEnabled
        //00660bb8 8b0d0c569b00
        mov ecx, dword ptr [cityDriverCell]
        mov ecx, dword ptr [ecx]
        //00660bbe 8b11
        mov edx, dword ptr [ecx]
        //00660bc0 68e0869700
        push dword ptr [cityIdentity4Cell]
        //00660bc5 6800010000
        push 0100h
        //00660bca ff9204010000
        call dword ptr [edx + 0104h]
        //00660bd0 8b0d0c569b00
        mov ecx, dword ptr [cityDriverCell]
        mov ecx, dword ptr [ecx]
        //00660bd6 8b11
        mov edx, dword ptr [ecx]
        //00660bd8 ff3584b79200
        push eax
        mov eax, dword ptr [cityProjectionExtentsCell]
        mov eax, dword ptr [eax]
        xchg eax, dword ptr [esp]
        //00660bde 68c04e9300
        push dword ptr [cityWorldVPCell]
        //00660be3 ff9214010000
        call dword ptr [edx + 0114h]
        //00660be9 8b0d0c569b00
        mov ecx, dword ptr [cityDriverCell]
        mov ecx, dword ptr [ecx]
        //00660bef 8b11
        mov edx, dword ptr [ecx]
        //00660bf1 8d0424
        lea eax, [esp]
        //00660bf4 50
        push eax
        //00660bf5 6a02
        push 2
        //00660bf7 ff920c010000
        call dword ptr [edx + 010ch]
        //00660bfd 8b1424
        mov edx, dword ptr [esp]
        //00660c00 89542444
        mov dword ptr [esp + 044h], edx
        //00660c04 8b542404
        mov edx, dword ptr [esp + 4]
        //00660c08 89542448
        mov dword ptr [esp + 048h], edx
        //00660c0c 8b542408
        mov edx, dword ptr [esp + 8]
        //00660c10 8954244c
        mov dword ptr [esp + 04ch], edx
        //00660c14 8b542410
        mov edx, dword ptr [esp + 010h]
        //00660c18 89542450
        mov dword ptr [esp + 050h], edx
        //00660c1c 8b542414
        mov edx, dword ptr [esp + 014h]
        //00660c20 89542454
        mov dword ptr [esp + 054h], edx
        //00660c24 8b542418
        mov edx, dword ptr [esp + 018h]
        //00660c28 89542458
        mov dword ptr [esp + 058h], edx
        //00660c2c 8b542420
        mov edx, dword ptr [esp + 020h]
        //00660c30 8954245c
        mov dword ptr [esp + 05ch], edx
        //00660c34 8b542424
        mov edx, dword ptr [esp + 024h]
        //00660c38 89542460
        mov dword ptr [esp + 060h], edx
        //00660c3c 8b542428
        mov edx, dword ptr [esp + 028h]
        //00660c40 89542464
        mov dword ptr [esp + 064h], edx
        //00660c44 8b542430
        mov edx, dword ptr [esp + 030h]
        //00660c48 89542468
        mov dword ptr [esp + 068h], edx
        //00660c4c 8b542434
        mov edx, dword ptr [esp + 034h]
        //00660c50 8954246c
        mov dword ptr [esp + 06ch], edx
        //00660c54 8b542438
        mov edx, dword ptr [esp + 038h]
        //00660c58 89542470
        mov dword ptr [esp + 070h], edx
        //00660c5c 8b542444
        mov edx, dword ptr [esp + 044h]
        //00660c60 8b0d0c569b00
        mov ecx, dword ptr [cityDriverCell]
        mov ecx, dword ptr [ecx]
        //00660c66 8d8424b0000000
        lea eax, [esp + 0b0h]
        //00660c6d 899424ec000000
        mov dword ptr [esp + 0ech], edx
        //00660c74 8b542448
        mov edx, dword ptr [esp + 048h]
        //00660c78 d9442448
        fld dword ptr [esp + 048h]
        //00660c7c d9c0
        _emit 0d9h
        _emit 0c0h
        //00660c7e 899424f0000000
        mov dword ptr [esp + 0f0h], edx
        //00660c85 8b54244c
        mov edx, dword ptr [esp + 04ch]
        //00660c89 899424f4000000
        mov dword ptr [esp + 0f4h], edx
        //00660c90 8b542450
        mov edx, dword ptr [esp + 050h]
        //00660c94 d9442450
        fld dword ptr [esp + 050h]
        //00660c98 d9c0
        _emit 0d9h
        _emit 0c0h
        //00660c9a 899424f8000000
        mov dword ptr [esp + 0f8h], edx
        //00660ca1 8b542454
        mov edx, dword ptr [esp + 054h]
        //00660ca5 d9442454
        fld dword ptr [esp + 054h]
        //00660ca9 899424fc000000
        mov dword ptr [esp + 0fch], edx
        //00660cb0 8b542458
        mov edx, dword ptr [esp + 058h]
        //00660cb4 89942400010000
        mov dword ptr [esp + 0100h], edx
        //00660cbb 8b54245c
        mov edx, dword ptr [esp + 05ch]
        //00660cbf 89942404010000
        mov dword ptr [esp + 0104h], edx
        //00660cc6 8b542460
        mov edx, dword ptr [esp + 060h]
        //00660cca 89942408010000
        mov dword ptr [esp + 0108h], edx
        //00660cd1 8b542464
        mov edx, dword ptr [esp + 064h]
        //00660cd5 8994240c010000
        mov dword ptr [esp + 010ch], edx
        //00660cdc 8b542468
        mov edx, dword ptr [esp + 068h]
        //00660ce0 89942410010000
        mov dword ptr [esp + 0110h], edx
        //00660ce7 8b54246c
        mov edx, dword ptr [esp + 06ch]
        //00660ceb 89942414010000
        mov dword ptr [esp + 0114h], edx
        //00660cf2 8b542470
        mov edx, dword ptr [esp + 070h]
        //00660cf6 89942418010000
        mov dword ptr [esp + 0118h], edx
        //00660cfd d9442444
        fld dword ptr [esp + 044h]
        //00660d01 d8c9
        _emit 0d8h
        _emit 0c9h
        //00660d03 d994243c010000
        fst dword ptr [esp + 013ch]
        //00660d0a d9cc
        _emit 0d9h
        _emit 0cch
        //00660d0c d84c2458
        fmul dword ptr [esp + 058h]
        //00660d10 d9942440010000
        fst dword ptr [esp + 0140h]
        //00660d17 d9ca
        _emit 0d9h
        _emit 0cah
        //00660d19 d84c2460
        fmul dword ptr [esp + 060h]
        //00660d1d d9942444010000
        fst dword ptr [esp + 0144h]
        //00660d24 d9442464
        fld dword ptr [esp + 064h]
        //00660d28 decd
        _emit 0deh
        _emit 0cdh
        //00660d2a d944245c
        fld dword ptr [esp + 05ch]
        //00660d2e d9c0
        _emit 0d9h
        _emit 0c0h
        //00660d30 decc
        _emit 0deh
        _emit 0cch
        //00660d32 d9cb
        _emit 0d9h
        _emit 0cbh
        //00660d34 dec5
        _emit 0deh
        _emit 0c5h
        //00660d36 d944244c
        fld dword ptr [esp + 04ch]
        //00660d3a d9c0
        _emit 0d9h
        _emit 0c0h
        //00660d3c deca
        _emit 0deh
        _emit 0cah
        //00660d3e d9c9
        _emit 0d9h
        _emit 0c9h
        //00660d40 dec5
        _emit 0deh
        _emit 0c5h
        //00660d42 d8c9
        _emit 0d8h
        _emit 0c9h
        //00660d44 deca
        _emit 0deh
        _emit 0cah
        //00660d46 d9c9
        _emit 0d9h
        _emit 0c9h
        //00660d48 deeb
        _emit 0deh
        _emit 0ebh
        //00660d4a d9c3
        _emit 0d9h
        _emit 0c3h
        //00660d4c deca
        _emit 0deh
        _emit 0cah
        //00660d4e d9c0
        _emit 0d9h
        _emit 0c0h
        //00660d50 d9442464
        fld dword ptr [esp + 064h]
        //00660d54 dccb
        _emit 0dch
        _emit 0cbh
        //00660d56 d9cb
        _emit 0d9h
        _emit 0cbh
        //00660d58 deec
        _emit 0deh
        _emit 0ech
        //00660d5a d9442458
        fld dword ptr [esp + 058h]
        //00660d5e d9c0
        _emit 0d9h
        _emit 0c0h
        //00660d60 d9ca
        _emit 0d9h
        _emit 0cah
        //00660d62 d8cc
        _emit 0d8h
        _emit 0cch
        //00660d64 d9442460
        fld dword ptr [esp + 060h]
        //00660d68 dccb
        _emit 0dch
        _emit 0cbh
        //00660d6a d9cf
        _emit 0d9h
        _emit 0cfh
        //00660d6c d9e0
        _emit 0d9h
        _emit 0e0h
        //00660d6e d9cb
        _emit 0d9h
        _emit 0cbh
        //00660d70 d84c2444
        fmul dword ptr [esp + 044h]
        //00660d74 deee
        _emit 0deh
        _emit 0eeh
        //00660d76 d9c6
        _emit 0d9h
        _emit 0c6h
        //00660d78 d8ca
        _emit 0d8h
        _emit 0cah
        //00660d7a dee9
        _emit 0deh
        _emit 0e9h
        //00660d7c d8f5
        _emit 0d8h
        _emit 0f5h
        //00660d7e d9942448010000
        fst dword ptr [esp + 0148h]
        //00660d85 d9ca
        _emit 0d9h
        _emit 0cah
        //00660d87 d8cc
        _emit 0d8h
        _emit 0cch
        //00660d89 d9ca
        _emit 0d9h
        _emit 0cah
        //00660d8b d99c24b4000000
        fstp dword ptr [esp + 0b4h]
        //00660d92 8b9424b4000000
        mov edx, dword ptr [esp + 0b4h]
        //00660d99 d944244c
        fld dword ptr [esp + 04ch]
        //00660d9d dcce
        _emit 0dch
        _emit 0ceh
        //00660d9f d9ce
        _emit 0d9h
        _emit 0ceh
        //00660da1 dec2
        _emit 0deh
        _emit 0c2h
        //00660da3 d9c9
        _emit 0d9h
        _emit 0c9h
        //00660da5 d8f4
        _emit 0d8h
        _emit 0f4h
        //00660da7 d9ca
        _emit 0d9h
        _emit 0cah
        //00660da9 d8cd
        _emit 0d8h
        _emit 0cdh
        //00660dab d9ca
        _emit 0d9h
        _emit 0cah
        //00660dad d994244c010000
        fst dword ptr [esp + 014ch]
        //00660db4 d99c24b8000000
        fstp dword ptr [esp + 0b8h]
        //00660dbb d9842440010000
        fld dword ptr [esp + 0140h]
        //00660dc2 dee2
        _emit 0deh
        _emit 0e2h
        //00660dc4 d9c9
        _emit 0d9h
        _emit 0c9h
        //00660dc6 d8f3
        _emit 0d8h
        _emit 0f3h
        //00660dc8 d9942440010000
        fst dword ptr [esp + 0140h]
        //00660dcf d99c24bc000000
        fstp dword ptr [esp + 0bch]
        //00660dd6 d9442450
        fld dword ptr [esp + 050h]
        //00660dda d9c0
        _emit 0d9h
        _emit 0c0h
        //00660ddc d9e0
        _emit 0d9h
        _emit 0e0h
        //00660dde d8cb
        _emit 0d8h
        _emit 0cbh
        //00660de0 d944245c
        fld dword ptr [esp + 05ch]
        //00660de4 d9c0
        _emit 0d9h
        _emit 0c0h
        //00660de6 d8cc
        _emit 0d8h
        _emit 0cch
        //00660de8 dec2
        _emit 0deh
        _emit 0c2h
        //00660dea d9c9
        _emit 0d9h
        _emit 0c9h
        //00660dec d8f5
        _emit 0d8h
        _emit 0f5h
        //00660dee d9c1
        _emit 0d9h
        _emit 0c1h
        //00660df0 d8cf
        _emit 0d8h
        _emit 0cfh
        //00660df2 d9c9
        _emit 0d9h
        _emit 0c9h
        //00660df4 d9942450010000
        fst dword ptr [esp + 0150h]
        //00660dfb d9cb
        _emit 0d9h
        _emit 0cbh
        //00660dfd dccf
        _emit 0dch
        _emit 0cfh
        //00660dff d9cb
        _emit 0d9h
        _emit 0cbh
        //00660e01 d99c24c0000000
        fstp dword ptr [esp + 0c0h]
        //00660e08 d9442444
        fld dword ptr [esp + 044h]
        //00660e0c dccd
        _emit 0dch
        _emit 0cdh
        //00660e0e d9c9
        _emit 0d9h
        _emit 0c9h
        //00660e10 deed
        _emit 0deh
        _emit 0edh
        //00660e12 d9cc
        _emit 0d9h
        _emit 0cch
        //00660e14 d8f5
        _emit 0d8h
        _emit 0f5h
        //00660e16 d99424c4000000
        fst dword ptr [esp + 0c4h]
        //00660e1d d9cc
        _emit 0d9h
        _emit 0cch
        //00660e1f d9e0
        _emit 0d9h
        _emit 0e0h
        //00660e21 dccb
        _emit 0dch
        _emit 0cbh
        //00660e23 d9ce
        _emit 0d9h
        _emit 0ceh
        //00660e25 dec3
        _emit 0deh
        _emit 0c3h
        //00660e27 d9ca
        _emit 0d9h
        _emit 0cah
        //00660e29 d8f4
        _emit 0d8h
        _emit 0f4h
        //00660e2b d99424c8000000
        fst dword ptr [esp + 0c8h]
        //00660e32 d9442454
        fld dword ptr [esp + 054h]
        //00660e36 d8cb
        _emit 0d8h
        _emit 0cbh
        //00660e38 d9842444010000
        fld dword ptr [esp + 0144h]
        //00660e3f dee1
        _emit 0deh
        _emit 0e1h
        //00660e41 d8f5
        _emit 0d8h
        _emit 0f5h
        //00660e43 d99424cc000000
        fst dword ptr [esp + 0cch]
        //00660e4a d9ce
        _emit 0d9h
        _emit 0ceh
        //00660e4c d84c2460
        fmul dword ptr [esp + 060h]
        //00660e50 d9442448
        fld dword ptr [esp + 048h]
        //00660e54 dccc
        _emit 0dch
        _emit 0cch
        //00660e56 d9cc
        _emit 0d9h
        _emit 0cch
        //00660e58 dec1
        _emit 0deh
        _emit 0c1h
        //00660e5a d8f5
        _emit 0d8h
        _emit 0f5h
        //00660e5c d9cb
        _emit 0d9h
        _emit 0cbh
        //00660e5e deca
        _emit 0deh
        _emit 0cah
        //00660e60 d9ca
        _emit 0d9h
        _emit 0cah
        //00660e62 d99424d0000000
        fst dword ptr [esp + 0d0h]
        //00660e69 d984243c010000
        fld dword ptr [esp + 013ch]
        //00660e70 dee2
        _emit 0deh
        _emit 0e2h
        //00660e72 d9cc
        _emit 0d9h
        _emit 0cch
        //00660e74 def9
        _emit 0deh
        _emit 0f9h
        //00660e76 d99424d4000000
        fst dword ptr [esp + 0d4h]
        //00660e7d d9842448010000
        fld dword ptr [esp + 0148h]
        //00660e84 d9e0
        _emit 0d9h
        _emit 0e0h
        //00660e86 d84c2468
        fmul dword ptr [esp + 068h]
        //00660e8a d9842450010000
        fld dword ptr [esp + 0150h]
        //00660e91 d944246c
        fld dword ptr [esp + 06ch]
        //00660e95 dcc9
        _emit 0dch
        _emit 0c9h
        //00660e97 d9c9
        _emit 0d9h
        _emit 0c9h
        //00660e99 deea
        _emit 0deh
        _emit 0eah
        //00660e9b dccc
        _emit 0dch
        _emit 0cch
        //00660e9d d9442470
        fld dword ptr [esp + 070h]
        //00660ea1 dccf
        _emit 0dch
        _emit 0cfh
        //00660ea3 d9cf
        _emit 0d9h
        _emit 0cfh
        //00660ea5 deea
        _emit 0deh
        _emit 0eah
        //00660ea7 d9c9
        _emit 0d9h
        _emit 0c9h
        //00660ea9 d99c24d8000000
        fstp dword ptr [esp + 0d8h]
        //00660eb0 d9cc
        _emit 0d9h
        _emit 0cch
        //00660eb2 d8cd
        _emit 0d8h
        _emit 0cdh
        //00660eb4 d9cc
        _emit 0d9h
        _emit 0cch
        //00660eb6 deca
        _emit 0deh
        _emit 0cah
        //00660eb8 d984244c010000
        fld dword ptr [esp + 014ch]
        //00660ebf d9e0
        _emit 0d9h
        _emit 0e0h
        //00660ec1 d9cd
        _emit 0d9h
        _emit 0cdh
        //00660ec3 dec9
        _emit 0deh
        _emit 0c9h
        //00660ec5 d9cc
        _emit 0d9h
        _emit 0cch
        //00660ec7 d84c2468
        fmul dword ptr [esp + 068h]
        //00660ecb dee2
        _emit 0deh
        _emit 0e2h
        //00660ecd d9ca
        _emit 0d9h
        _emit 0cah
        //00660ecf dee9
        _emit 0deh
        _emit 0e9h
        //00660ed1 d99c24dc000000
        fstp dword ptr [esp + 0dch]
        //00660ed8 d9842440010000
        fld dword ptr [esp + 0140h]
        //00660edf d9e0
        _emit 0d9h
        _emit 0e0h
        //00660ee1 d84c2468
        fmul dword ptr [esp + 068h]
        //00660ee5 dee1
        _emit 0deh
        _emit 0e1h
        //00660ee7 dee1
        _emit 0deh
        _emit 0e1h
        //00660ee9 d99c24e0000000
        fstp dword ptr [esp + 0e0h]
        //00660ef0 89542474
        mov dword ptr [esp + 074h], edx
        //00660ef4 8b9424b8000000
        mov edx, dword ptr [esp + 0b8h]
        //00660efb 89542478
        mov dword ptr [esp + 078h], edx
        //00660eff 8b9424bc000000
        mov edx, dword ptr [esp + 0bch]
        //00660f06 8954247c
        mov dword ptr [esp + 07ch], edx
        //00660f0a 8b9424c0000000
        mov edx, dword ptr [esp + 0c0h]
        //00660f11 89942480000000
        mov dword ptr [esp + 080h], edx
        //00660f18 8b9424c4000000
        mov edx, dword ptr [esp + 0c4h]
        //00660f1f 89942484000000
        mov dword ptr [esp + 084h], edx
        //00660f26 8b9424c8000000
        mov edx, dword ptr [esp + 0c8h]
        //00660f2d 89942488000000
        mov dword ptr [esp + 088h], edx
        //00660f34 8b9424cc000000
        mov edx, dword ptr [esp + 0cch]
        //00660f3b 8994248c000000
        mov dword ptr [esp + 08ch], edx
        //00660f42 8b9424d0000000
        mov edx, dword ptr [esp + 0d0h]
        //00660f49 89942490000000
        mov dword ptr [esp + 090h], edx
        //00660f50 8b9424d4000000
        mov edx, dword ptr [esp + 0d4h]
        //00660f57 89942494000000
        mov dword ptr [esp + 094h], edx
        //00660f5e 8b9424d8000000
        mov edx, dword ptr [esp + 0d8h]
        //00660f65 89942498000000
        mov dword ptr [esp + 098h], edx
        //00660f6c 8b9424dc000000
        mov edx, dword ptr [esp + 0dch]
        //00660f73 8994249c000000
        mov dword ptr [esp + 09ch], edx
        //00660f7a 8b9424e0000000
        mov edx, dword ptr [esp + 0e0h]
        //00660f81 899424a0000000
        mov dword ptr [esp + 0a0h], edx
        //00660f88 8b11
        mov edx, dword ptr [ecx]
        //00660f8a 50
        push eax
        //00660f8b 8d8424b0000000
        lea eax, [esp + 0b0h]
        //00660f92 50
        push eax
        //00660f93 8d8424f0000000
        lea eax, [esp + 0f0h]
        //00660f9a 50
        push eax
        //00660f9b 8d8424f0000000
        lea eax, [esp + 0f0h]
        //00660fa2 50
        push eax
        //00660fa3 ff921c010000
        call dword ptr [edx + 011ch]
        //00660fa9 85c0
        test eax, eax
        //00660fab ba00000000
        mov edx, 0
        //00660fb0 0f95c2
        setne dl
        //00660fb3 85d2
        test edx, edx
        //00660fb5 7427
        je city_00660fde
        //00660fb7 d98424ac000000
        fld dword ptr [esp + 0ach]
        //00660fbe d98424e4000000
        fld dword ptr [esp + 0e4h]
        //00660fc5 d8f9
        _emit 0d8h
        _emit 0f9h
        //00660fc7 d99c24a4000000
        fstp dword ptr [esp + 0a4h]
        //00660fce d98424e8000000
        fld dword ptr [esp + 0e8h]
        //00660fd5 def9
        _emit 0deh
        _emit 0f9h
        //00660fd7 d99c24a8000000
        fstp dword ptr [esp + 0a8h]
        city_00660fde:
        //00660fde 33c9
        xor ecx, ecx
        //00660fe0 837e0800
        cmp dword ptr [esi + 8], 0
        //00660fe4 0f8e24020000
        jle city_0066120e
        //00660fea 8d0489
        lea eax, [ecx + ecx*4]
        //00660fed 03c0
        add eax, eax
        //00660fef 03c0
        add eax, eax
        //00660ff1 2bc1
        sub eax, ecx
        //00660ff3 03c0
        add eax, eax
        //00660ff5 03c0
        add eax, eax
        //00660ff7 89942420010000
        mov dword ptr [esp + 0120h], edx
        //00660ffe 899c2428010000
        mov dword ptr [esp + 0128h], ebx
        //00661005 89b4242c010000
        mov dword ptr [esp + 012ch], esi
        //0066100c 8bf0
        mov esi, eax
        //0066100e 89bc2434010000
        mov dword ptr [esp + 0134h], edi
        //00661015 8bf9
        mov edi, ecx
        city_00661017:
        //00661017 33c9
        xor ecx, ecx
        //00661019 e812e0feff
        call SetGameRenderCacheEnabled
        //0066101e 8b0d0c569b00
        mov ecx, dword ptr [cityDriverCell]
        mov ecx, dword ptr [ecx]
        //00661024 8b11
        mov edx, dword ptr [ecx]
        //00661026 ff922c010000
        call cityBeginScene
        //0066102c 8b9c242c010000
        mov ebx, dword ptr [esp + 012ch]
        //00661033 8b5b0c
        mov ebx, dword ptr [ebx + 0ch]
        //00661036 8d141e
        lea edx, [esi + ebx]
        //00661039 89942424010000
        mov dword ptr [esp + 0124h], edx
        //00661040 8b942420010000
        mov edx, dword ptr [esp + 0120h]
        //00661047 85d2
        test edx, edx
        //00661049 7406
        je city_00661051
        //0066104b 8d542474
        lea edx, [esp + 074h]
        //0066104f eb02
        jmp city_00661053
        city_00661051:
        //00661051 33d2
        xor edx, edx
        city_00661053:
        //00661053 52
        push edx
        //00661054 ff3584b79200
        push eax
        mov eax, dword ptr [cityProjectionExtentsCell]
        mov eax, dword ptr [eax]
        xchg eax, dword ptr [esp]
        //0066105a 68c04e9300
        push dword ptr [cityWorldVPCell]
        //0066105f 8b8c2430010000
        mov ecx, dword ptr [esp + 0130h]
        //00661066 e8f11a0000
        call CheckNativeCitySceneObjectVisibility
        //0066106b 0fb6c0
        movzx eax, al
        //0066106e 85c0
        test eax, eax
        //00661070 0f8440010000
        je city_006611b6
        //00661076 8b541e48
        mov edx, dword ptr [esi + ebx + 048h]
        //0066107a f6c220
        test dl, 020h
        //0066107d 0f84de000000
        je city_00661161
        //00661083 8b0d4c4e9300
        mov ecx, dword ptr [cityRenderGateCell]
        mov ecx, dword ptr [ecx]
        //00661089 85c9
        test ecx, ecx
        //0066108b 0f84d0000000
        je city_00661161
        //00661091 0fb691c0000000
        movzx edx, byte ptr [ecx + 0c0h]
        //00661098 85d2
        test edx, edx
        //0066109a 0f8516010000
        jne city_006611b6
        //006610a0 33d2
        xor edx, edx
        //006610a2 89942438010000
        mov dword ptr [esp + 0138h], edx
        //006610a9 8b141e
        mov edx, dword ptr [esi + ebx]
        //006610ac 837a0400
        cmp dword ptr [edx + 4], 0
        //006610b0 743e
        je city_006610f0
        //006610b2 8b5208
        mov edx, dword ptr [edx + 8]
        //006610b5 8b5208
        mov edx, dword ptr [edx + 8]
        //006610b8 8b4a0c
        mov ecx, dword ptr [edx + 0ch]
        //006610bb 8b01
        mov eax, dword ptr [ecx]
        //006610bd 8d542440
        lea edx, [esp + 040h]
        //006610c1 6a02
        push 2
        //006610c3 52
        push edx
        //006610c4 6a0c
        push 0ch
        //006610c6 6a00
        push 0
        //006610c8 ff5014
        call dword ptr [eax + 014h]
        //006610cb 8b542440
        mov edx, dword ptr [esp + 040h]
        //006610cf 8b5204
        mov edx, dword ptr [edx + 4]
        //006610d2 89942438010000
        mov dword ptr [esp + 0138h], edx
        //006610d9 8b141e
        mov edx, dword ptr [esi + ebx]
        //006610dc 8b5208
        mov edx, dword ptr [edx + 8]
        //006610df 8b5208
        mov edx, dword ptr [edx + 8]
        //006610e2 8b4a0c
        mov ecx, dword ptr [edx + 0ch]
        //006610e5 8b11
        mov edx, dword ptr [ecx]
        //006610e7 ff5218
        call dword ptr [edx + 018h]
        //006610ea 8b0d4c4e9300
        mov ecx, dword ptr [cityRenderGateCell]
        mov ecx, dword ptr [ecx]
        city_006610f0:
        //006610f0 8b942438010000
        mov edx, dword ptr [esp + 0138h]
        //006610f7 52
        push edx
        //006610f8 8b942428010000
        mov edx, dword ptr [esp + 0128h]
        //006610ff 52
        push edx
        //00661100 e81b84ffff
        call BeginGameWater
        //00661105 33c9
        xor ecx, ecx
        //00661107 8b041e
        mov eax, dword ptr [esi + ebx]
        //0066110a 83780400
        cmp dword ptr [eax + 4], 0
        //0066110e 0f861a010000
        jbe city_0066122e
        //00661114 8d1409
        lea edx, [ecx + ecx]
        //00661117 03d2
        add edx, edx
        //00661119 03d2
        add edx, edx
        //0066111b 03d2
        add edx, edx
        //0066111d 03d2
        add edx, edx
        //0066111f 89bc241c010000
        mov dword ptr [esp + 011ch], edi
        //00661126 8bfa
        mov edi, edx
        //00661128 89ac2430010000
        mov dword ptr [esp + 0130h], ebp
        //0066112f 8be9
        mov ebp, ecx
        city_00661131:
        //00661131 8b4008
        mov eax, dword ptr [eax + 8]
        //00661134 8b0d4c4e9300
        mov ecx, dword ptr [cityRenderGateCell]
        mov ecx, dword ptr [ecx]
        //0066113a ff740704
        push dword ptr [edi + eax + 4]
        //0066113e e8d178ffff
        call BindGameWaterMaterial
        //00661143 83c720
        add edi, 020h
        //00661146 45
        inc ebp
        //00661147 8b041e
        mov eax, dword ptr [esi + ebx]
        //0066114a 3b6804
        cmp ebp, dword ptr [eax + 4]
        //0066114d 72e2
        jb city_00661131
        //0066114f 8bbc241c010000
        mov edi, dword ptr [esp + 011ch]
        //00661156 8bac2430010000
        mov ebp, dword ptr [esp + 0130h]
        //0066115d 8b541e48
        mov edx, dword ptr [esi + ebx + 048h]
        city_00661161:
        //00661161 f6c210
        test dl, 010h
        //00661164 740b
        je city_00661171
        //00661166 8b4c1e44
        mov ecx, dword ptr [esi + ebx + 044h]
        //0066116a 8b11
        mov edx, dword ptr [ecx]
        //0066116c 6a00
        push 0
        //0066116e ff5204
        call dword ptr [edx + 4]
        city_00661171:
        //00661171 8b8c2424010000
        mov ecx, dword ptr [esp + 0124h]
        //00661178 e87f1f0000
        call ResetNativeCitySceneLightConstants
        //0066117d e8dedffeff
        call citySubmitted
        //00661182 8b0c1e
        mov ecx, dword ptr [esi + ebx]
        //00661185 e876bcfeff
        call SubmitFirstGameShaderMesh
        //0066118a 8b541e48
        mov edx, dword ptr [esi + ebx + 048h]
        //0066118e f6c220
        test dl, 020h
        //00661191 7413
        je city_006611a6
        //00661193 8b0d4c4e9300
        mov ecx, dword ptr [cityRenderGateCell]
        mov ecx, dword ptr [ecx]
        //00661199 85c9
        test ecx, ecx
        //0066119b 7409
        je city_006611a6
        //0066119d e83683ffff
        call PrepareGameWater
        //006611a2 8b541e48
        mov edx, dword ptr [esi + ebx + 048h]
        city_006611a6:
        //006611a6 f6c210
        test dl, 010h
        //006611a9 740b
        je city_006611b6
        //006611ab 8b4c1e44
        mov ecx, dword ptr [esi + ebx + 044h]
        //006611af 8b11
        mov edx, dword ptr [ecx]
        //006611b1 6a00
        push 0
        //006611b3 ff5208
        call dword ptr [edx + 8]
        city_006611b6:
        //006611b6 8b0d0c569b00
        mov ecx, dword ptr [cityDriverCell]
        mov ecx, dword ptr [ecx]
        //006611bc 8b11
        mov edx, dword ptr [ecx]
        //006611be ff9230010000
        call cityEndScene
        //006611c4 8b8c2428010000
        mov ecx, dword ptr [esp + 0128h]
        //006611cb e860defeff
        call SetGameRenderCacheEnabled
        //006611d0 8b94242c010000
        mov edx, dword ptr [esp + 012ch]
        //006611d7 8b4a38
        mov ecx, dword ptr [edx + 038h]
        //006611da 85c9
        test ecx, ecx
        //006611dc 740e
        je city_006611ec
        //006611de 8b11
        mov edx, dword ptr [ecx]
        //006611e0 6842010000
        push 0142h
        //006611e5 68684e9f00
        push offset citySceneSourceFile
        //006611ea ff12
        call dword ptr [edx]
        city_006611ec:
        //006611ec 83c64c
        add esi, 04ch
        //006611ef 47
        inc edi
        //006611f0 8b94242c010000
        mov edx, dword ptr [esp + 012ch]
        //006611f7 3b7a08
        cmp edi, dword ptr [edx + 8]
        //006611fa 0f8c17feffff
        jl city_00661017
        //00661200 8b9c2428010000
        mov ebx, dword ptr [esp + 0128h]
        //00661207 8bbc2434010000
        mov edi, dword ptr [esp + 0134h]
        city_0066120e:
        //0066120e 8bcb
        mov ecx, ebx
        //00661210 e81bdefeff
        call SetGameRenderCacheEnabled
        //00661215 680000803f
        push 03f800000h
        //0066121a 8b0d80b79200
        mov ecx, dword ptr [cityTransparencyNameCell]
        mov ecx, dword ptr [ecx]
        //00661220 e88329ffff
        call cityShaderReal
        //00661225 81c454010000
        add esp, 0154h
        //0066122b 5b
        pop ebx
        //0066122c 5e
        pop esi
        //0066122d c3
        ret
        city_0066122e:
        //0066122e 8b541e48
        mov edx, dword ptr [esi + ebx + 048h]
        //00661232 e92affffff
        jmp city_00661161
    }
}

struct GameProcessCitySceneRendering::State {
    GameProcessCitySceneRendering& host;
    GameProcessFoundation& foundation;
    GameProcessShaderLibrary& library;
    GameProcessShaderMaterials& materials;
    GameProcessCityDecals& decals;
    GameRenderCacheServices& cache;
    GamePortalVisibilityServices& portals;
    NativeCitySceneRenderState cells;
    State(GameProcessCitySceneRendering& h,GameProcessFoundation& f,GameProcessShaderLibrary& l,
        GameProcessShaderMaterials& m,GameProcessCityDecals& d,GameRenderCacheServices& c,
        GamePortalVisibilityServices& p,NativeCitySceneRenderState values)
        :host(h),foundation(f),library(l),materials(m),decals(d),cache(c),portals(p),cells(values){}
    void Validate() const {
        if(activeRendering!=&host||&GameFoundationBridge::Required()!=&foundation.Bridge()||
            &GameShaderMaterialServices::Required()!=&materials.Materials()||
            &GameRenderCacheServices::Required()!=&cache||&GamePortalVisibilityServices::Required()!=&portals||
            &cache.foundation!=&foundation.Bridge()||&portals.process!=&foundation||
            &cache.state.scalar!=&materials.Materials().renderCache||
            &cache.script!=&materials.Materials().script||
            &cache.declarations.driver!=&materials.Materials().driver||
            &portals.state.driver!=&materials.Materials().driver||&portals.state.camera!=&cells.camera)
            throw std::logic_error("Actual city visibility/warmup requires SAME canonical native owners");
        if(cells.renderGate){
            if(&GameHdrWaterServices::Required().process!=&foundation)
                throw std::logic_error("Non-null934e4c requires its true canonical0xd8 WaterRenderer owner");
        }
    }
    void Bind(){
        cityGameActiveCell=&cells.gameActive;cityCameraPosition=&cells.camera.position.x;
        cityVisibleScaleCell=&cells.visibleScale;cityVisibleRangeCell=&cells.visibleRange;
        cityTransparentBigRadiusCell=&cells.transparentBigRadius;cityOpaqueBigRadiusCell=&cells.opaqueBigRadius;
        cityTransparentBigVisibilityCell=&cells.transparentBigVisibility;cityOpaqueBigVisibilityCell=&cells.opaqueBigVisibility;
        cityTransparentSmallVisibilityCell=&cells.transparentSmallVisibility;cityOpaqueSmallVisibilityCell=&cells.opaqueSmallVisibility;
        cityVisibilityCoefficientCell=&cells.visibilityCoefficient;
        cityTransparentSmallRadiusCell=&cells.transparentSmallRadius;cityOpaqueSmallRadiusCell=&cells.opaqueSmallRadius;
        cityWarmupDistanceCell=&cells.warmupViewDistance;cityCurrentDistanceCell=&cells.currentViewDistance;
        cityWorldVPCell=&cells.worldViewProjection;cityProjectionExtentsCell=&cells.projectionAxisExtents;
        cityRenderGateCell=&cells.renderGate;cityTransparencyNameCell=&cells.transparencyName;
        citySkyNameCell=&decals.Names().sky;cityLuminosityNameCell=&decals.Names().luminosity;
        cityDriverCell=&materials.Materials().driver;
        //00978780 is the actual identity3. These nine words are the SAME
        //MathTables identity axes; there is no independently initialized copy.
        cityIdentityAxesCell=foundation.MathTables().IdentityAffine().data();
        cityIdentity4Cell=&foundation.MathTables().Identity4();
        static_assert(sizeof(dx::MatrixTransform)==sizeof(foundation::Matrix4x4));
        static_assert(sizeof(foundation::BoxAxes)==9*sizeof(float));
    }
    void RequireDriver() const {
        Validate();auto* driver=materials.Materials().driver;
        if(!library.Loaded()||!driver||!dx::Methods(*driver).GetDriverDevice||
            !dx::Methods(*driver).GetDriverDevice(driver))
            throw std::logic_error("Nonzero gameActive warmup requires actual canonical shader cache and DX9");
        const auto& methods=dx::Methods(*driver);
        if(!methods.SetMatrixTransform||!methods.GetWorldViewProjection||!methods.GetMatrixTransform||
            !methods.GetPerspective||!methods.BeginScene||!methods.EndScene||!cells.projectionAxisExtents)
            throw std::logic_error("Native city warmup requires real driver transform/scene slots and four extents");
    }
};
GameProcessCitySceneRendering::GameProcessCitySceneRendering(GameProcessFoundation& f,
    GameProcessShaderLibrary& l,GameProcessShaderMaterials& m,GameProcessCityDecals& d,
    GameRenderCacheServices& c,GamePortalVisibilityServices& p,NativeCitySceneRenderState cells)
    :state_(std::make_unique<State>(*this,f,l,m,d,c,p,cells)){}
GameProcessCitySceneRendering::~GameProcessCitySceneRendering(){Deactivate();}
void GameProcessCitySceneRendering::Activate(){
    if(activeRendering&&activeRendering!=this)throw std::logic_error("A different canonical city rendering owner is active");
    auto* before=activeRendering;activeRendering=this;
    try{state_->Validate();state_->Bind();}catch(...){activeRendering=before;throw;}
}
void GameProcessCitySceneRendering::Deactivate() noexcept {
    if(activeRendering==this){
        //Owners must not be shut down during a native Begin/End call. A
        //borrowed warmup scope ends before normal process/module teardown.
        if(currentWarmup||currentBorrowedWarmup)return;
        activeRendering=nullptr;cityGameActiveCell=nullptr;cityDriverCell=nullptr;
        cityRenderGateCell=nullptr;cityCameraPosition=nullptr;
    }
}
void GameProcessCitySceneRendering::ValidateBorrowedOwners()const{state_->Validate();}
std::uint8_t GameProcessCitySceneRendering::CheckVisibility(NativeCitySceneObjectData& object,
    const dx::MatrixTransform& matrix,const float* extents,const foundation::PerspectiveFrustum* frustum){
    state_->Validate();if(!extents)throw std::invalid_argument("Actual city visibility requires four projection extents");
    return CheckNativeCitySceneObjectVisibility(&object,nullptr,&matrix,extents,frustum);
}
void GameProcessCitySceneRendering::ResetLightConstants(){state_->Validate();ResetNativeCitySceneLightConstants();}
void GameProcessCitySceneRendering::Warmup(GameProcessCitySceneLoader& loader,
    NativeCityShaderSceneMemberData& view){
    auto& s=*state_;s.Validate();
    if(currentWarmup||currentBorrowedWarmup)throw std::logic_error("Native city warmup is not reentrant on the sole render thread");
    if(!loader.MeshesBuilt()||!loader.LightmapsLoaded()||
        !view.unavailableMethods||
        static_cast<const NativeCityShaderSceneMethods*>(view.unavailableMethods)->lightmap!=
            reinterpret_cast<decltype(NativeCityShaderSceneMethods::lightmap)>(&GetNativeCitySceneLightmap))
        throw std::logic_error("Native city warmup requires real prepared mesh/raw-lightmap/ONE-getter members");
    if(!s.cells.gameActive){
        //Run the original early return, without installing a resolver, changing
        //cache mode, pretending to draw or assigning the gate to zero.
        WarmupNativeCitySceneMeshes(&view);return;
    }
    s.RequireDriver();
    WarmupFrame frame(*this,loader,view);frame.Validate();currentWarmup=&frame;
    try{WarmupNativeCitySceneMeshes(&view);frame.Validate();}
    catch(...){frame.Finish();currentWarmup=nullptr;throw;}
    frame.Finish();currentWarmup=nullptr;
}
void GameProcessCitySceneRendering::Warmup(NativeCityShaderSceneMemberData& view,
    NativeCitySceneResolverLease& lease){
    auto& s=*state_;s.Validate();
    if(currentWarmup||currentBorrowedWarmup)throw std::logic_error("Native city warmup is not reentrant on the sole render thread");
    if(!view.unavailableMethods||
        static_cast<const NativeCityShaderSceneMethods*>(view.unavailableMethods)->lightmap!=
            reinterpret_cast<decltype(NativeCityShaderSceneMethods::lightmap)>(&GetNativeCitySceneLightmap))
        throw std::logic_error("Borrowed native warmup requires the actual complete ONE-getter interface");
    lease.Validate(view);
    if(s.materials.Materials().script.textureResolver!=&lease.Resolver())
        throw std::logic_error("Borrowed native warmup resolver is not currently canonical");
    if(view.objects.count<0||view.lightmaps.count<0||
        (view.objects.count&&!view.objects.entries)||(view.lightmaps.count&&!view.lightmaps.entries))
        throw std::logic_error("Borrowed native warmup has invalid genuine member ranges");
    for(std::int32_t i=0;i<view.objects.count;++i){
        const auto& object=view.objects.entries[i];
        if(!object.mesh||!object.mesh->first.allocator||!object.mesh->second.allocator||
            ((object.renderFlags&0x10u)&&!object.renderer))
            throw std::logic_error("Borrowed native warmup requires truly built mesh and attached renderer owners");
    }
    if(!s.cells.gameActive){WarmupNativeCitySceneMeshes(&view);return;}
    s.RequireDriver();BorrowedWarmupFrame frame(*this,view,lease);frame.Validate();currentBorrowedWarmup=&frame;
    try{WarmupNativeCitySceneMeshes(&view);frame.Validate();}
    catch(...){frame.Finish();currentBorrowedWarmup=nullptr;throw;}
    frame.Finish();currentBorrowedWarmup=nullptr;
}
const NativeCitySceneRenderState& GameProcessCitySceneRendering::Cells()const noexcept{return state_->cells;}
GameProcessFoundation& GameProcessCitySceneRendering::Foundation()const noexcept{return state_->foundation;}
GameProcessShaderMaterials& GameProcessCitySceneRendering::Materials()const noexcept{return state_->materials;}
GameRenderCacheServices& GameProcessCitySceneRendering::RenderCache()const noexcept{return state_->cache;}
GamePortalVisibilityServices& GameProcessCitySceneRendering::Portals()const noexcept{return state_->portals;}
}
