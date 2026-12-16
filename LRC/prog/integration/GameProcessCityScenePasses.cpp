#include "GameProcessCityScenePasses.h"
#include "GameProcessFoundation.h"
#include "GameProcessShaderMaterials.h"
#include "game/GameCubemap.h"
#include "game/GameHdrWaterServices.h"
#include "recovery/foundation_sort.h"
#include "include/native_shader_globals.h"
#include "include/native_dx9_driver_dispatch.h"
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace sh=dagor_native::shaders;
namespace dx=dagor_native::dx9;
namespace {
GameProcessCityScenePasses* activePasses=nullptr;
float *passOpaqueDistance,*passWarmupDistance,*passCurrentDistance,*passVisibilityCoefficient;
dx::MatrixTransform *passWorldVP,*passExtraMatrix;
std::uint8_t *passExtraValid,*passOrderedSecond;
ScoreNativeTable<NativeCitySceneObjectData>** passSortObjects;
std::int32_t *passClipClock,*passTransparencyName,*passHarmonics;
float *passClipPlanes,*passCameraPosition,*passCameraInverse;
float** passProjectionExtents;
std::uint32_t* passClipMask;
const std::uint32_t* passRendererFlags;
NativeGameOpaqueRenderGate** passRenderGate;
dx::InitializingDriver** passDriver;
const void *passIdentity4,*passIdentityAffine;

GameProcessCityScenePasses& Required(){
    if(!activePasses)throw std::logic_error("Actual city scene Render/Additional/Clip owner is not active");
    return *activePasses;
}
struct PassFrame {
    NativeCityShaderSceneMemberData& scene;
    NativeCitySceneResolverLease& lease;
    void Validate()const{
        lease.Validate(scene);
        auto& resolver=lease.Resolver();
        if(Required().Rendering().Materials().Materials().script.textureResolver!=&resolver)
            throw std::logic_error("Native city pass lost its canonical scoped raw-lightmap resolver");
    }
};
PassFrame* currentPass=nullptr;
void __fastcall passPublishResolver(NativeCityShaderSceneMemberData* scene){
    if(!currentPass||scene!=&currentPass->scene)
        throw std::logic_error("Native city Render/Additional has no actual scene resolver lease");
    currentPass->Validate();
}
std::uint32_t __fastcall passShaderReal(std::int32_t name,void*,float value){
    return sh::SetShaderGlobalReal(Required().Rendering().Materials().Materials().globals,name,value);
}
std::uint32_t __fastcall passShaderVector(std::int32_t name,const std::uint32_t* words){
    return sh::SetShaderGlobalVector(Required().Rendering().Materials().Materials().globals,name,words);
}
void passSubmitted(){sh::CountRenderElementSubmitted(Required().Rendering().Materials().Materials().renderCache);}
void passAdvanceOrder(){sh::AdvanceRenderElementOrder(Required().Rendering().Materials().Materials().renderCache);}
const float* passCachedExtents(){
    return sh::GetCachedShaderProjectionAxisExtents(Required().Batch().matrices);
}
const sh::ShaderMatrix* passCachedWorldVP(){
    return sh::GetCachedShaderWorldViewProjection(Required().Batch().matrices);
}
foundation::Matrix4x4* __fastcall passInverse(foundation::Matrix4x4* output,
    const foundation::Matrix4x4* source){*output=foundation::Inverse4x4(*source);return output;}
std::uint32_t passClock(){return foundation::ReadEngineMilliseconds(Required().Rendering().Foundation().Clock());}
using SceneCompare=std::int32_t (__fastcall*)(const void*,const void*);
int compareScene(void* context,const void* left,const void* right){
    return reinterpret_cast<SceneCompare>(context)(left,right);
}
void __fastcall passSort(void* records,std::int32_t count,std::uint32_t stride,SceneCompare compare){
    foundation::SortRecords(records,count,stride,compareScene,reinterpret_cast<void*>(compare));
}
}

namespace {
const std::uint64_t passConstant009031f8=0x3f847ae140000000ull;
const std::uint32_t passConstant00903200=0x42c80000u;
const std::uint32_t passConstant00903220=0x00000000u;
const std::uint32_t passConstant00903224=0xbdcccccdu;
const std::uint32_t passConstant00903228=0x3ff33333u;
const std::uint32_t passConstant00903230=0x3f800000u;
const std::uint32_t passConstant00903234=0x00000000u;
const std::uint32_t passConstant0090323c=0x3f800000u;
const std::uint32_t passConstant00903288=0x00000000u;
const std::uint32_t passConstant0090328c=0x3a83126fu;
const std::uint32_t passConstant00903290=0x3fb6db6eu;
const std::uint32_t passConstant00903294=0x3f800000u;
const std::uint32_t passConstant00903298=0x3ea8f5c3u;
}

#include "GameCityReflectionObject.inc"

__declspec(naked) void __fastcall RenderNativeCityScene(NativeCityShaderSceneMemberData*) {
    __asm {
        //00661238 56
        push esi
        //00661239 53
        push ebx
        //0066123a 81ec34020000
        sub esp, 0234h
        //00661240 8bf1
        mov esi, ecx
        //00661242 d90520329000
        fld dword ptr [passConstant00903220]
        //00661248 c7055c48930000000000
        push eax
        mov eax, dword ptr [passCurrentDistance]
        mov dword ptr [eax], 0
        pop eax
        //00661252 d81554489300
        push eax
        mov eax, dword ptr [passOpaqueDistance]
        fcom dword ptr [eax]
        pop eax
        //00661258 dfe0
        _emit 0dfh
        _emit 0e0h
        //0066125a 9e
        sahf
        //0066125b 0f84b3090000
        je pass_00661c14
        pass_00661261:
        //00661261 ddd8
        _emit 0ddh
        _emit 0d8h
        //00661263 b801000000
        mov eax, 1
        pass_00661268:
        //00661268 85c0
        test eax, eax
        //0066126a 0f8487010000
        je pass_006613f7
        //00661270 0fb64634
        movzx eax, byte ptr [esi + 034h]
        //00661274 85c0
        test eax, eax
        //00661276 0f857b010000
        jne pass_006613f7
        //0066127c d90524329000
        fld dword ptr [passConstant00903224]
        //00661282 a14c4e9300
        mov eax, dword ptr [passRenderGate]
        mov eax, dword ptr [eax]
        //00661287 85c0
        test eax, eax
        //00661289 d805b8b59200
        push eax
        mov eax, dword ptr [passVisibilityCoefficient]
        fadd dword ptr [eax]
        pop eax
        //0066128f d83528329000
        fdiv dword ptr [passConstant00903228]
        //00661295 d90554489300
        push eax
        mov eax, dword ptr [passOpaqueDistance]
        fld dword ptr [eax]
        pop eax
        //0066129b d90558489300
        push eax
        mov eax, dword ptr [passWarmupDistance]
        fld dword ptr [eax]
        pop eax
        //006612a1 d8e1
        _emit 0d8h
        _emit 0e1h
        //006612a3 deca
        _emit 0deh
        _emit 0cah
        //006612a5 dec1
        _emit 0deh
        _emit 0c1h
        //006612a7 d91d5c489300
        push eax
        mov eax, dword ptr [passCurrentDistance]
        fstp dword ptr [eax]
        pop eax
        //006612ad 740f
        je pass_006612be
        //006612af 0fb680c0000000
        movzx eax, byte ptr [eax + 0c0h]
        //006612b6 85c0
        test eax, eax
        //006612b8 0f8539010000
        jne pass_006613f7
        pass_006612be:
        //006612be 8b0d0c569b00
        mov ecx, dword ptr [passDriver]
        mov ecx, dword ptr [ecx]
        //006612c4 8b11
        mov edx, dword ptr [ecx]
        //006612c6 8d442438
        lea eax, [esp + 038h]
        //006612ca 50
        push eax
        //006612cb 6a03
        push 3
        //006612cd ff920c010000
        call dword ptr [edx + 010ch]
        //006612d3 8d4c247c
        lea ecx, [esp + 07ch]
        //006612d7 8d542438
        lea edx, [esp + 038h]
        //006612db e898830100
        call passInverse
        //006612e0 33d2
        xor edx, edx
        //006612e2 33c0
        xor eax, eax
        pass_006612e4:
        //006612e4 8b4c947c
        mov ecx, dword ptr [esp + edx*4 + 07ch]
        //006612e8 8b9c948c000000
        mov ebx, dword ptr [esp + edx*4 + 08ch]
        //006612ef 898c04bc000000
        mov dword ptr [esp + eax + 0bch], ecx
        //006612f6 8b8c949c000000
        mov ecx, dword ptr [esp + edx*4 + 09ch]
        //006612fd 899c04c0000000
        mov dword ptr [esp + eax + 0c0h], ebx
        //00661304 898c04c4000000
        mov dword ptr [esp + eax + 0c4h], ecx
        //0066130b 8b8c94ac000000
        mov ecx, dword ptr [esp + edx*4 + 0ach]
        //00661312 42
        inc edx
        //00661313 898c04c8000000
        mov dword ptr [esp + eax + 0c8h], ecx
        //0066131a 83c010
        add eax, 010h
        //0066131d 83fa04
        cmp edx, 4
        //00661320 7cc2
        jl pass_006612e4
        //00661322 a15c489300
        mov eax, dword ptr [passCurrentDistance]
        mov eax, dword ptr [eax]
        //00661327 33d2
        xor edx, edx
        //00661329 d90520329000
        fld dword ptr [passConstant00903220]
        //0066132f 899424ac010000
        mov dword ptr [esp + 01ach], edx
        //00661336 899424b0010000
        mov dword ptr [esp + 01b0h], edx
        //0066133d c78424b4010000000080bf
        mov dword ptr [esp + 01b4h], 0bf800000h
        //00661348 898424b8010000
        mov dword ptr [esp + 01b8h], eax
        //0066134f 33c0
        xor eax, eax
        //00661351 eb07
        jmp pass_0066135a
        pass_00661353:
        //00661353 d99c84b8010000
        fstp dword ptr [esp + eax*4 + 01b8h]
        pass_0066135a:
        //0066135a 899484bc010000
        mov dword ptr [esp + eax*4 + 01bch], edx
        //00661361 d98424ac010000
        fld dword ptr [esp + 01ach]
        //00661368 d88c84bc000000
        fmul dword ptr [esp + eax*4 + 0bch]
        //0066136f d8c1
        _emit 0d8h
        _emit 0c1h
        //00661371 d99484bc010000
        fst dword ptr [esp + eax*4 + 01bch]
        //00661378 d98424b0010000
        fld dword ptr [esp + 01b0h]
        //0066137f d88c84cc000000
        fmul dword ptr [esp + eax*4 + 0cch]
        //00661386 dec1
        _emit 0deh
        _emit 0c1h
        //00661388 d99484bc010000
        fst dword ptr [esp + eax*4 + 01bch]
        //0066138f d98424b4010000
        fld dword ptr [esp + 01b4h]
        //00661396 d88c84dc000000
        fmul dword ptr [esp + eax*4 + 0dch]
        //0066139d dec1
        _emit 0deh
        _emit 0c1h
        //0066139f d99484bc010000
        fst dword ptr [esp + eax*4 + 01bch]
        //006613a6 d98424b8010000
        fld dword ptr [esp + 01b8h]
        //006613ad d88c84ec000000
        fmul dword ptr [esp + eax*4 + 0ech]
        //006613b4 dec1
        _emit 0deh
        _emit 0c1h
        //006613b6 40
        inc eax
        //006613b7 83f804
        cmp eax, 4
        //006613ba 7c97
        jl pass_00661353
        //006613bc d99c84b8010000
        fstp dword ptr [esp + eax*4 + 01b8h]
        //006613c3 ddd8
        _emit 0ddh
        _emit 0d8h
        //006613c5 8b0d0c569b00
        mov ecx, dword ptr [passDriver]
        mov ecx, dword ptr [ecx]
        //006613cb 8b11
        mov edx, dword ptr [ecx]
        //006613cd 8d8424bc010000
        lea eax, [esp + 01bch]
        //006613d4 50
        push eax
        //006613d5 6a00
        push 0
        //006613d7 ff922c020000
        call dword ptr [edx + 022ch]
        //006613dd 8b0d0c569b00
        mov ecx, dword ptr [passDriver]
        mov ecx, dword ptr [ecx]
        //006613e3 8b01
        mov eax, dword ptr [ecx]
        //006613e5 6a01
        push 1
        //006613e7 ff9034020000
        call dword ptr [eax + 0234h]
        //006613ed c705449a970000000000
        push eax
        mov eax, dword ptr [passClipMask]
        mov dword ptr [eax], 0
        pop eax
        pass_006613f7:
        //006613f7 8935c44f9300
        pushfd
        pushad
        mov ecx, esi
        call passPublishResolver
        popad
        popfd
        //006613fd e87eddfeff
        call GameRenderCacheEnabled
        //00661402 0fb6c0
        movzx eax, al
        //00661405 85c0
        test eax, eax
        //00661407 0f84a9000000
        je pass_006614b6
        //0066140d b9c8879700
        mov ecx, dword ptr [passIdentityAffine]
        //00661412 e821ebfeff
        call SetGameShaderWorldTransform
        //00661417 e8ecd30000
        call passCachedWorldVP
        //0066141c 8b10
        mov edx, dword ptr [eax]
        //0066141e 8915c04e9300
        push eax
        mov eax, dword ptr [passWorldVP]
        mov dword ptr [eax], edx
        pop eax
        //00661424 8b5804
        mov ebx, dword ptr [eax + 4]
        //00661427 891dc44e9300
        push eax
        mov eax, dword ptr [passWorldVP]
        mov dword ptr [eax + 4], ebx
        pop eax
        //0066142d 8b5008
        mov edx, dword ptr [eax + 8]
        //00661430 8915c84e9300
        push eax
        mov eax, dword ptr [passWorldVP]
        mov dword ptr [eax + 8], edx
        pop eax
        //00661436 8b500c
        mov edx, dword ptr [eax + 0ch]
        //00661439 8915cc4e9300
        push eax
        mov eax, dword ptr [passWorldVP]
        mov dword ptr [eax + 12], edx
        pop eax
        //0066143f 8b5010
        mov edx, dword ptr [eax + 010h]
        //00661442 8915d04e9300
        push eax
        mov eax, dword ptr [passWorldVP]
        mov dword ptr [eax + 16], edx
        pop eax
        //00661448 8b5014
        mov edx, dword ptr [eax + 014h]
        //0066144b 8915d44e9300
        push eax
        mov eax, dword ptr [passWorldVP]
        mov dword ptr [eax + 20], edx
        pop eax
        //00661451 8b5018
        mov edx, dword ptr [eax + 018h]
        //00661454 8915d84e9300
        push eax
        mov eax, dword ptr [passWorldVP]
        mov dword ptr [eax + 24], edx
        pop eax
        //0066145a 8b501c
        mov edx, dword ptr [eax + 01ch]
        //0066145d 8915dc4e9300
        push eax
        mov eax, dword ptr [passWorldVP]
        mov dword ptr [eax + 28], edx
        pop eax
        //00661463 8b5020
        mov edx, dword ptr [eax + 020h]
        //00661466 8915e04e9300
        push eax
        mov eax, dword ptr [passWorldVP]
        mov dword ptr [eax + 32], edx
        pop eax
        //0066146c 8b5024
        mov edx, dword ptr [eax + 024h]
        //0066146f 8915e44e9300
        push eax
        mov eax, dword ptr [passWorldVP]
        mov dword ptr [eax + 36], edx
        pop eax
        //00661475 8b5028
        mov edx, dword ptr [eax + 028h]
        //00661478 8915e84e9300
        push eax
        mov eax, dword ptr [passWorldVP]
        mov dword ptr [eax + 40], edx
        pop eax
        //0066147e 8b502c
        mov edx, dword ptr [eax + 02ch]
        //00661481 8915ec4e9300
        push eax
        mov eax, dword ptr [passWorldVP]
        mov dword ptr [eax + 44], edx
        pop eax
        //00661487 8b5030
        mov edx, dword ptr [eax + 030h]
        //0066148a 8915f04e9300
        push eax
        mov eax, dword ptr [passWorldVP]
        mov dword ptr [eax + 48], edx
        pop eax
        //00661490 8b5034
        mov edx, dword ptr [eax + 034h]
        //00661493 8915f44e9300
        push eax
        mov eax, dword ptr [passWorldVP]
        mov dword ptr [eax + 52], edx
        pop eax
        //00661499 8b5038
        mov edx, dword ptr [eax + 038h]
        //0066149c 8915f84e9300
        push eax
        mov eax, dword ptr [passWorldVP]
        mov dword ptr [eax + 56], edx
        pop eax
        //006614a2 8b403c
        mov eax, dword ptr [eax + 03ch]
        //006614a5 a3fc4e9300
        push ecx
        mov ecx, dword ptr [passWorldVP]
        mov dword ptr [ecx + 60], eax
        pop ecx
        //006614aa e841d30000
        call passCachedExtents
        //006614af a384b79200
        push ecx
        mov ecx, dword ptr [passProjectionExtents]
        mov dword ptr [ecx], eax
        pop ecx
        //006614b4 eb31
        jmp pass_006614e7
        pass_006614b6:
        //006614b6 8b0d0c569b00
        mov ecx, dword ptr [passDriver]
        mov ecx, dword ptr [ecx]
        //006614bc 8b01
        mov eax, dword ptr [ecx]
        //006614be 68e0869700
        push dword ptr [passIdentity4]
        //006614c3 6800010000
        push 0100h
        //006614c8 ff9004010000
        call dword ptr [eax + 0104h]
        //006614ce 8b0d0c569b00
        mov ecx, dword ptr [passDriver]
        mov ecx, dword ptr [ecx]
        //006614d4 8b01
        mov eax, dword ptr [ecx]
        //006614d6 ff3584b79200
        push eax
        mov eax, dword ptr [passProjectionExtents]
        mov eax, dword ptr [eax]
        xchg eax, dword ptr [esp]
        //006614dc 68c04e9300
        push dword ptr [passWorldVP]
        //006614e1 ff9014010000
        call dword ptr [eax + 0114h]
        pass_006614e7:
        //006614e7 8b0d0c569b00
        mov ecx, dword ptr [passDriver]
        mov ecx, dword ptr [ecx]
        //006614ed 8b11
        mov edx, dword ptr [ecx]
        //006614ef 8d8424fc000000
        lea eax, [esp + 0fch]
        //006614f6 50
        push eax
        //006614f7 6a02
        push 2
        //006614f9 ff920c010000
        call dword ptr [edx + 010ch]
        //006614ff 8b8424fc000000
        mov eax, dword ptr [esp + 0fch]
        //00661506 8b942400010000
        mov edx, dword ptr [esp + 0100h]
        //0066150d 8b9c2404010000
        mov ebx, dword ptr [esp + 0104h]
        //00661514 8984247c010000
        mov dword ptr [esp + 017ch], eax
        //0066151b 89942480010000
        mov dword ptr [esp + 0180h], edx
        //00661522 899c2484010000
        mov dword ptr [esp + 0184h], ebx
        //00661529 8b84240c010000
        mov eax, dword ptr [esp + 010ch]
        //00661530 8b942410010000
        mov edx, dword ptr [esp + 0110h]
        //00661537 8b9c2414010000
        mov ebx, dword ptr [esp + 0114h]
        //0066153e 89842488010000
        mov dword ptr [esp + 0188h], eax
        //00661545 8994248c010000
        mov dword ptr [esp + 018ch], edx
        //0066154c 899c2490010000
        mov dword ptr [esp + 0190h], ebx
        //00661553 8b84241c010000
        mov eax, dword ptr [esp + 011ch]
        //0066155a 8b942420010000
        mov edx, dword ptr [esp + 0120h]
        //00661561 8b9c2424010000
        mov ebx, dword ptr [esp + 0124h]
        //00661568 89842494010000
        mov dword ptr [esp + 0194h], eax
        //0066156f 89942498010000
        mov dword ptr [esp + 0198h], edx
        //00661576 899c249c010000
        mov dword ptr [esp + 019ch], ebx
        //0066157d 8b84242c010000
        mov eax, dword ptr [esp + 012ch]
        //00661584 8b942430010000
        mov edx, dword ptr [esp + 0130h]
        //0066158b 8b9c2434010000
        mov ebx, dword ptr [esp + 0134h]
        //00661592 898424a0010000
        mov dword ptr [esp + 01a0h], eax
        //00661599 899424a4010000
        mov dword ptr [esp + 01a4h], edx
        //006615a0 899c24a8010000
        mov dword ptr [esp + 01a8h], ebx
        //006615a7 8b94247c010000
        mov edx, dword ptr [esp + 017ch]
        //006615ae 8b9c2480010000
        mov ebx, dword ptr [esp + 0180h]
        //006615b5 8b842484010000
        mov eax, dword ptr [esp + 0184h]
        //006615bc 89942404020000
        mov dword ptr [esp + 0204h], edx
        //006615c3 8b0d0c569b00
        mov ecx, dword ptr [passDriver]
        mov ecx, dword ptr [ecx]
        //006615c9 8d942478010000
        lea edx, [esp + 0178h]
        //006615d0 d9842480010000
        fld dword ptr [esp + 0180h]
        //006615d7 d9c0
        _emit 0d9h
        _emit 0c0h
        //006615d9 899c2408020000
        mov dword ptr [esp + 0208h], ebx
        //006615e0 8d9c2474010000
        lea ebx, [esp + 0174h]
        //006615e7 8984240c020000
        mov dword ptr [esp + 020ch], eax
        //006615ee 8b842488010000
        mov eax, dword ptr [esp + 0188h]
        //006615f5 d9842488010000
        fld dword ptr [esp + 0188h]
        //006615fc d9c0
        _emit 0d9h
        _emit 0c0h
        //006615fe 89842410020000
        mov dword ptr [esp + 0210h], eax
        //00661605 8b84248c010000
        mov eax, dword ptr [esp + 018ch]
        //0066160c d984248c010000
        fld dword ptr [esp + 018ch]
        //00661613 89842414020000
        mov dword ptr [esp + 0214h], eax
        //0066161a 8b842490010000
        mov eax, dword ptr [esp + 0190h]
        //00661621 89842418020000
        mov dword ptr [esp + 0218h], eax
        //00661628 8b842494010000
        mov eax, dword ptr [esp + 0194h]
        //0066162f 8984241c020000
        mov dword ptr [esp + 021ch], eax
        //00661636 8b842498010000
        mov eax, dword ptr [esp + 0198h]
        //0066163d 89842420020000
        mov dword ptr [esp + 0220h], eax
        //00661644 8b84249c010000
        mov eax, dword ptr [esp + 019ch]
        //0066164b 89842424020000
        mov dword ptr [esp + 0224h], eax
        //00661652 8b8424a0010000
        mov eax, dword ptr [esp + 01a0h]
        //00661659 89842428020000
        mov dword ptr [esp + 0228h], eax
        //00661660 8b8424a4010000
        mov eax, dword ptr [esp + 01a4h]
        //00661667 8984242c020000
        mov dword ptr [esp + 022ch], eax
        //0066166e 8b8424a8010000
        mov eax, dword ptr [esp + 01a8h]
        //00661675 89842430020000
        mov dword ptr [esp + 0230h], eax
        //0066167c d984247c010000
        fld dword ptr [esp + 017ch]
        //00661683 d8c9
        _emit 0d8h
        _emit 0c9h
        //00661685 d9542420
        fst dword ptr [esp + 020h]
        //00661689 d9cc
        _emit 0d9h
        _emit 0cch
        //0066168b d88c2490010000
        fmul dword ptr [esp + 0190h]
        //00661692 d9542424
        fst dword ptr [esp + 024h]
        //00661696 d9ca
        _emit 0d9h
        _emit 0cah
        //00661698 d88c2498010000
        fmul dword ptr [esp + 0198h]
        //0066169f d9542428
        fst dword ptr [esp + 028h]
        //006616a3 d984249c010000
        fld dword ptr [esp + 019ch]
        //006616aa decd
        _emit 0deh
        _emit 0cdh
        //006616ac d9842494010000
        fld dword ptr [esp + 0194h]
        //006616b3 d9c0
        _emit 0d9h
        _emit 0c0h
        //006616b5 decc
        _emit 0deh
        _emit 0cch
        //006616b7 d9cb
        _emit 0d9h
        _emit 0cbh
        //006616b9 dec5
        _emit 0deh
        _emit 0c5h
        //006616bb d9842484010000
        fld dword ptr [esp + 0184h]
        //006616c2 d9c0
        _emit 0d9h
        _emit 0c0h
        //006616c4 deca
        _emit 0deh
        _emit 0cah
        //006616c6 d9c9
        _emit 0d9h
        _emit 0c9h
        //006616c8 dec5
        _emit 0deh
        _emit 0c5h
        //006616ca d8c9
        _emit 0d8h
        _emit 0c9h
        //006616cc deca
        _emit 0deh
        _emit 0cah
        //006616ce d9c9
        _emit 0d9h
        _emit 0c9h
        //006616d0 deeb
        _emit 0deh
        _emit 0ebh
        //006616d2 d9c3
        _emit 0d9h
        _emit 0c3h
        //006616d4 deca
        _emit 0deh
        _emit 0cah
        //006616d6 d9c0
        _emit 0d9h
        _emit 0c0h
        //006616d8 d984249c010000
        fld dword ptr [esp + 019ch]
        //006616df dccb
        _emit 0dch
        _emit 0cbh
        //006616e1 d9cb
        _emit 0d9h
        _emit 0cbh
        //006616e3 deec
        _emit 0deh
        _emit 0ech
        //006616e5 d9842490010000
        fld dword ptr [esp + 0190h]
        //006616ec d9c0
        _emit 0d9h
        _emit 0c0h
        //006616ee d9ca
        _emit 0d9h
        _emit 0cah
        //006616f0 d8cc
        _emit 0d8h
        _emit 0cch
        //006616f2 d9842498010000
        fld dword ptr [esp + 0198h]
        //006616f9 dccb
        _emit 0dch
        _emit 0cbh
        //006616fb d9cf
        _emit 0d9h
        _emit 0cfh
        //006616fd d9e0
        _emit 0d9h
        _emit 0e0h
        //006616ff d9cb
        _emit 0d9h
        _emit 0cbh
        //00661701 d88c247c010000
        fmul dword ptr [esp + 017ch]
        //00661708 deee
        _emit 0deh
        _emit 0eeh
        //0066170a d9c6
        _emit 0d9h
        _emit 0c6h
        //0066170c d8ca
        _emit 0d8h
        _emit 0cah
        //0066170e dee9
        _emit 0deh
        _emit 0e9h
        //00661710 d8f5
        _emit 0d8h
        _emit 0f5h
        //00661712 d954242c
        fst dword ptr [esp + 02ch]
        //00661716 d9ca
        _emit 0d9h
        _emit 0cah
        //00661718 d8cc
        _emit 0d8h
        _emit 0cch
        //0066171a d9ca
        _emit 0d9h
        _emit 0cah
        //0066171c d99c24cc010000
        fstp dword ptr [esp + 01cch]
        //00661723 8b8424cc010000
        mov eax, dword ptr [esp + 01cch]
        //0066172a d9842484010000
        fld dword ptr [esp + 0184h]
        //00661731 dcce
        _emit 0dch
        _emit 0ceh
        //00661733 d9ce
        _emit 0d9h
        _emit 0ceh
        //00661735 dec2
        _emit 0deh
        _emit 0c2h
        //00661737 d9c9
        _emit 0d9h
        _emit 0c9h
        //00661739 d8f4
        _emit 0d8h
        _emit 0f4h
        //0066173b d9ca
        _emit 0d9h
        _emit 0cah
        //0066173d d8cd
        _emit 0d8h
        _emit 0cdh
        //0066173f d9ca
        _emit 0d9h
        _emit 0cah
        //00661741 d9542430
        fst dword ptr [esp + 030h]
        //00661745 d99c24d0010000
        fstp dword ptr [esp + 01d0h]
        //0066174c d9442424
        fld dword ptr [esp + 024h]
        //00661750 dee2
        _emit 0deh
        _emit 0e2h
        //00661752 d9c9
        _emit 0d9h
        _emit 0c9h
        //00661754 d8f3
        _emit 0d8h
        _emit 0f3h
        //00661756 d9542424
        fst dword ptr [esp + 024h]
        //0066175a d99c24d4010000
        fstp dword ptr [esp + 01d4h]
        //00661761 d9842488010000
        fld dword ptr [esp + 0188h]
        //00661768 d9c0
        _emit 0d9h
        _emit 0c0h
        //0066176a d9e0
        _emit 0d9h
        _emit 0e0h
        //0066176c d8cb
        _emit 0d8h
        _emit 0cbh
        //0066176e d9842494010000
        fld dword ptr [esp + 0194h]
        //00661775 d9c0
        _emit 0d9h
        _emit 0c0h
        //00661777 d8cc
        _emit 0d8h
        _emit 0cch
        //00661779 dec2
        _emit 0deh
        _emit 0c2h
        //0066177b d9c9
        _emit 0d9h
        _emit 0c9h
        //0066177d d8f5
        _emit 0d8h
        _emit 0f5h
        //0066177f d9c1
        _emit 0d9h
        _emit 0c1h
        //00661781 d8cf
        _emit 0d8h
        _emit 0cfh
        //00661783 d9c9
        _emit 0d9h
        _emit 0c9h
        //00661785 d9542434
        fst dword ptr [esp + 034h]
        //00661789 d9cb
        _emit 0d9h
        _emit 0cbh
        //0066178b dccf
        _emit 0dch
        _emit 0cfh
        //0066178d d9cb
        _emit 0d9h
        _emit 0cbh
        //0066178f d99c24d8010000
        fstp dword ptr [esp + 01d8h]
        //00661796 d984247c010000
        fld dword ptr [esp + 017ch]
        //0066179d dccd
        _emit 0dch
        _emit 0cdh
        //0066179f d9c9
        _emit 0d9h
        _emit 0c9h
        //006617a1 deed
        _emit 0deh
        _emit 0edh
        //006617a3 d9cc
        _emit 0d9h
        _emit 0cch
        //006617a5 d8f5
        _emit 0d8h
        _emit 0f5h
        //006617a7 d99424dc010000
        fst dword ptr [esp + 01dch]
        //006617ae d9cc
        _emit 0d9h
        _emit 0cch
        //006617b0 d9e0
        _emit 0d9h
        _emit 0e0h
        //006617b2 dccb
        _emit 0dch
        _emit 0cbh
        //006617b4 d9ce
        _emit 0d9h
        _emit 0ceh
        //006617b6 dec3
        _emit 0deh
        _emit 0c3h
        //006617b8 d9ca
        _emit 0d9h
        _emit 0cah
        //006617ba d8f4
        _emit 0d8h
        _emit 0f4h
        //006617bc d99424e0010000
        fst dword ptr [esp + 01e0h]
        //006617c3 d984248c010000
        fld dword ptr [esp + 018ch]
        //006617ca d8cb
        _emit 0d8h
        _emit 0cbh
        //006617cc d9442428
        fld dword ptr [esp + 028h]
        //006617d0 dee1
        _emit 0deh
        _emit 0e1h
        //006617d2 d8f5
        _emit 0d8h
        _emit 0f5h
        //006617d4 d99424e4010000
        fst dword ptr [esp + 01e4h]
        //006617db d9ce
        _emit 0d9h
        _emit 0ceh
        //006617dd d88c2498010000
        fmul dword ptr [esp + 0198h]
        //006617e4 d9842480010000
        fld dword ptr [esp + 0180h]
        //006617eb dccc
        _emit 0dch
        _emit 0cch
        //006617ed d9cc
        _emit 0d9h
        _emit 0cch
        //006617ef dec1
        _emit 0deh
        _emit 0c1h
        //006617f1 d8f5
        _emit 0d8h
        _emit 0f5h
        //006617f3 d9cb
        _emit 0d9h
        _emit 0cbh
        //006617f5 deca
        _emit 0deh
        _emit 0cah
        //006617f7 d9ca
        _emit 0d9h
        _emit 0cah
        //006617f9 d99424e8010000
        fst dword ptr [esp + 01e8h]
        //00661800 d9442420
        fld dword ptr [esp + 020h]
        //00661804 dee2
        _emit 0deh
        _emit 0e2h
        //00661806 d9cc
        _emit 0d9h
        _emit 0cch
        //00661808 def9
        _emit 0deh
        _emit 0f9h
        //0066180a d99424ec010000
        fst dword ptr [esp + 01ech]
        //00661811 d944242c
        fld dword ptr [esp + 02ch]
        //00661815 d9e0
        _emit 0d9h
        _emit 0e0h
        //00661817 d88c24a0010000
        fmul dword ptr [esp + 01a0h]
        //0066181e d9442434
        fld dword ptr [esp + 034h]
        //00661822 d98424a4010000
        fld dword ptr [esp + 01a4h]
        //00661829 dcc9
        _emit 0dch
        _emit 0c9h
        //0066182b d9c9
        _emit 0d9h
        _emit 0c9h
        //0066182d deea
        _emit 0deh
        _emit 0eah
        //0066182f dccc
        _emit 0dch
        _emit 0cch
        //00661831 d98424a8010000
        fld dword ptr [esp + 01a8h]
        //00661838 dccf
        _emit 0dch
        _emit 0cfh
        //0066183a d9cf
        _emit 0d9h
        _emit 0cfh
        //0066183c deea
        _emit 0deh
        _emit 0eah
        //0066183e d9c9
        _emit 0d9h
        _emit 0c9h
        //00661840 d99c24f0010000
        fstp dword ptr [esp + 01f0h]
        //00661847 d9cc
        _emit 0d9h
        _emit 0cch
        //00661849 d8cd
        _emit 0d8h
        _emit 0cdh
        //0066184b d9cc
        _emit 0d9h
        _emit 0cch
        //0066184d deca
        _emit 0deh
        _emit 0cah
        //0066184f d9442430
        fld dword ptr [esp + 030h]
        //00661853 d9e0
        _emit 0d9h
        _emit 0e0h
        //00661855 d9cd
        _emit 0d9h
        _emit 0cdh
        //00661857 dec9
        _emit 0deh
        _emit 0c9h
        //00661859 d9cc
        _emit 0d9h
        _emit 0cch
        //0066185b d88c24a0010000
        fmul dword ptr [esp + 01a0h]
        //00661862 dee2
        _emit 0deh
        _emit 0e2h
        //00661864 d9ca
        _emit 0d9h
        _emit 0cah
        //00661866 dee9
        _emit 0deh
        _emit 0e9h
        //00661868 d99c24f4010000
        fstp dword ptr [esp + 01f4h]
        //0066186f d9442424
        fld dword ptr [esp + 024h]
        //00661873 d9e0
        _emit 0d9h
        _emit 0e0h
        //00661875 d88c24a0010000
        fmul dword ptr [esp + 01a0h]
        //0066187c dee1
        _emit 0deh
        _emit 0e1h
        //0066187e dee1
        _emit 0deh
        _emit 0e1h
        //00661880 d99c24f8010000
        fstp dword ptr [esp + 01f8h]
        //00661887 8984243c010000
        mov dword ptr [esp + 013ch], eax
        //0066188e 8b8424d0010000
        mov eax, dword ptr [esp + 01d0h]
        //00661895 89842440010000
        mov dword ptr [esp + 0140h], eax
        //0066189c 8b8424d4010000
        mov eax, dword ptr [esp + 01d4h]
        //006618a3 89842444010000
        mov dword ptr [esp + 0144h], eax
        //006618aa 8b8424d8010000
        mov eax, dword ptr [esp + 01d8h]
        //006618b1 89842448010000
        mov dword ptr [esp + 0148h], eax
        //006618b8 8b8424dc010000
        mov eax, dword ptr [esp + 01dch]
        //006618bf 8984244c010000
        mov dword ptr [esp + 014ch], eax
        //006618c6 8b8424e0010000
        mov eax, dword ptr [esp + 01e0h]
        //006618cd 89842450010000
        mov dword ptr [esp + 0150h], eax
        //006618d4 8b8424e4010000
        mov eax, dword ptr [esp + 01e4h]
        //006618db 89842454010000
        mov dword ptr [esp + 0154h], eax
        //006618e2 8b8424e8010000
        mov eax, dword ptr [esp + 01e8h]
        //006618e9 89842458010000
        mov dword ptr [esp + 0158h], eax
        //006618f0 8b8424ec010000
        mov eax, dword ptr [esp + 01ech]
        //006618f7 8984245c010000
        mov dword ptr [esp + 015ch], eax
        //006618fe 8b8424f0010000
        mov eax, dword ptr [esp + 01f0h]
        //00661905 89842460010000
        mov dword ptr [esp + 0160h], eax
        //0066190c 8b8424f4010000
        mov eax, dword ptr [esp + 01f4h]
        //00661913 89842464010000
        mov dword ptr [esp + 0164h], eax
        //0066191a 8b8424f8010000
        mov eax, dword ptr [esp + 01f8h]
        //00661921 89842468010000
        mov dword ptr [esp + 0168h], eax
        //00661928 8b01
        mov eax, dword ptr [ecx]
        //0066192a 52
        push edx
        //0066192b 53
        push ebx
        //0066192c 8d942408020000
        lea edx, [esp + 0208h]
        //00661933 52
        push edx
        //00661934 8d942408020000
        lea edx, [esp + 0208h]
        //0066193b 52
        push edx
        //0066193c ff901c010000
        call dword ptr [eax + 011ch]
        //00661942 85c0
        test eax, eax
        //00661944 bb00000000
        mov ebx, 0
        //00661949 0f95c3
        setne bl
        //0066194c 85db
        test ebx, ebx
        //0066194e 7427
        je pass_00661977
        //00661950 d9842474010000
        fld dword ptr [esp + 0174h]
        //00661957 d98424fc010000
        fld dword ptr [esp + 01fch]
        //0066195e d8f9
        _emit 0d8h
        _emit 0f9h
        //00661960 d99c246c010000
        fstp dword ptr [esp + 016ch]
        //00661967 d9842400020000
        fld dword ptr [esp + 0200h]
        //0066196e def9
        _emit 0deh
        _emit 0f9h
        //00661970 d99c2470010000
        fstp dword ptr [esp + 0170h]
        pass_00661977:
        //00661977 680000803f
        push 03f800000h
        //0066197c 8b0d80b79200
        mov ecx, dword ptr [passTransparencyName]
        mov ecx, dword ptr [ecx]
        //00661982 e82122ffff
        call passShaderReal
        //00661987 33c0
        xor eax, eax
        //00661989 8b5608
        mov edx, dword ptr [esi + 8]
        //0066198c 85d2
        test edx, edx
        //0066198e 0f8e75020000
        jle pass_00661c09
        //00661994 d90530329000
        fld dword ptr [passConstant00903230]
        //0066199a 895c2408
        mov dword ptr [esp + 8], ebx
        //0066199e 897c2414
        mov dword ptr [esp + 014h], edi
        //006619a2 8bf8
        mov edi, eax
        pass_006619a4:
        //006619a4 8b8ed4000000
        mov ecx, dword ptr [esi + 0d4h]
        //006619aa d814b9
        fcom dword ptr [ecx + edi*4]
        //006619ad dfe0
        _emit 0dfh
        _emit 0e0h
        //006619af 9e
        sahf
        //006619b0 7477
        je pass_00661a29
        pass_006619b2:
        //006619b2 47
        inc edi
        //006619b3 3bfa
        cmp edi, edx
        //006619b5 7ced
        jl pass_006619a4
        //006619b7 8b7c2414
        mov edi, dword ptr [esp + 014h]
        pass_006619bb:
        //006619bb 57
        push edi
        //006619bc 8b0d80b79200
        mov ecx, dword ptr [passTransparencyName]
        mov ecx, dword ptr [ecx]
        //006619c2 d91c24
        fstp dword ptr [esp]
        //006619c5 e8de21ffff
        call passShaderReal
        //006619ca f605b0b7920001
        push eax
        mov eax, dword ptr [passRendererFlags]
        test byte ptr [eax], 1
        pop eax
        //006619d1 7412
        je pass_006619e5
        //006619d3 ff3584b79200
        push eax
        mov eax, dword ptr [passProjectionExtents]
        mov eax, dword ptr [eax]
        xchg eax, dword ptr [esp]
        //006619d9 8bce
        mov ecx, esi
        //006619db 68c04e9300
        push dword ptr [passWorldVP]
        //006619e0 e847020000
        call SubmitNativeCitySceneDecals
        pass_006619e5:
        //006619e5 e8eed9feff
        call FlushGameRenderCache
        //006619ea 0fb64634
        movzx eax, byte ptr [esi + 034h]
        //006619ee 85c0
        test eax, eax
        //006619f0 752e
        jne pass_00661a20
        //006619f2 a14c4e9300
        mov eax, dword ptr [passRenderGate]
        mov eax, dword ptr [eax]
        //006619f7 85c0
        test eax, eax
        //006619f9 740b
        je pass_00661a06
        //006619fb 0fb680c0000000
        movzx eax, byte ptr [eax + 0c0h]
        //00661a02 85c0
        test eax, eax
        //00661a04 751a
        jne pass_00661a20
        pass_00661a06:
        //00661a06 8b0d0c569b00
        mov ecx, dword ptr [passDriver]
        mov ecx, dword ptr [ecx]
        //00661a0c 8b01
        mov eax, dword ptr [ecx]
        //00661a0e 6a00
        push 0
        //00661a10 ff9034020000
        call dword ptr [eax + 0234h]
        //00661a16 c705449a970000000000
        push eax
        mov eax, dword ptr [passClipMask]
        mov dword ptr [eax], 0
        pop eax
        pass_00661a20:
        //00661a20 81c434020000
        add esp, 0234h
        //00661a26 5b
        pop ebx
        //00661a27 5e
        pop esi
        //00661a28 c3
        ret
        pass_00661a29:
        //00661a29 ddd8
        _emit 0ddh
        _emit 0d8h
        //00661a2b 8d1cbf
        lea ebx, [edi + edi*4]
        //00661a2e 03db
        add ebx, ebx
        //00661a30 03db
        add ebx, ebx
        //00661a32 2bdf
        sub ebx, edi
        //00661a34 8d0c1b
        lea ecx, [ebx + ebx]
        //00661a37 03c9
        add ecx, ecx
        //00661a39 8b560c
        mov edx, dword ptr [esi + 0ch]
        //00661a3c 03ca
        add ecx, edx
        //00661a3e 8954241c
        mov dword ptr [esp + 01ch], edx
        //00661a42 8b542408
        mov edx, dword ptr [esp + 8]
        //00661a46 85d2
        test edx, edx
        //00661a48 894c240c
        mov dword ptr [esp + 0ch], ecx
        //00661a4c 7409
        je pass_00661a57
        //00661a4e 8d94243c010000
        lea edx, [esp + 013ch]
        //00661a55 eb02
        jmp pass_00661a59
        pass_00661a57:
        //00661a57 33d2
        xor edx, edx
        pass_00661a59:
        //00661a59 52
        push edx
        //00661a5a ff3584b79200
        push eax
        mov eax, dword ptr [passProjectionExtents]
        mov eax, dword ptr [eax]
        xchg eax, dword ptr [esp]
        //00661a60 68c04e9300
        push dword ptr [passWorldVP]
        //00661a65 e8f2100000
        call CheckNativeCitySceneObjectVisibility
        //00661a6a 0fb6c0
        movzx eax, al
        //00661a6d 85c0
        test eax, eax
        //00661a6f 0f847d010000
        je pass_00661bf2
        //00661a75 8b54241c
        mov edx, dword ptr [esp + 01ch]
        //00661a79 8b549a48
        mov edx, dword ptr [edx + ebx*4 + 048h]
        //00661a7d f6c220
        test dl, 020h
        //00661a80 0f84ea000000
        je pass_00661b70
        //00661a86 8b0d4c4e9300
        mov ecx, dword ptr [passRenderGate]
        mov ecx, dword ptr [ecx]
        //00661a8c 85c9
        test ecx, ecx
        //00661a8e 0f84dc000000
        je pass_00661b70
        //00661a94 0fb691c0000000
        movzx edx, byte ptr [ecx + 0c0h]
        //00661a9b 85d2
        test edx, edx
        //00661a9d 740e
        je pass_00661aad
        //00661a9f d90530329000
        fld dword ptr [passConstant00903230]
        //00661aa5 8b5608
        mov edx, dword ptr [esi + 8]
        //00661aa8 e905ffffff
        jmp pass_006619b2
        pass_00661aad:
        //00661aad 33d2
        xor edx, edx
        //00661aaf 89542418
        mov dword ptr [esp + 018h], edx
        //00661ab3 8b54241c
        mov edx, dword ptr [esp + 01ch]
        //00661ab7 8b149a
        mov edx, dword ptr [edx + ebx*4]
        //00661aba 837a0400
        cmp dword ptr [edx + 4], 0
        //00661abe 743f
        je pass_00661aff
        //00661ac0 8b5208
        mov edx, dword ptr [edx + 8]
        //00661ac3 8b5208
        mov edx, dword ptr [edx + 8]
        //00661ac6 8b4a0c
        mov ecx, dword ptr [edx + 0ch]
        //00661ac9 8b01
        mov eax, dword ptr [ecx]
        //00661acb 8d542478
        lea edx, [esp + 078h]
        //00661acf 6a02
        push 2
        //00661ad1 52
        push edx
        //00661ad2 6a0c
        push 0ch
        //00661ad4 6a00
        push 0
        //00661ad6 ff5014
        call dword ptr [eax + 014h]
        //00661ad9 8b542478
        mov edx, dword ptr [esp + 078h]
        //00661add 8b5204
        mov edx, dword ptr [edx + 4]
        //00661ae0 89542418
        mov dword ptr [esp + 018h], edx
        //00661ae4 8b54241c
        mov edx, dword ptr [esp + 01ch]
        //00661ae8 8b149a
        mov edx, dword ptr [edx + ebx*4]
        //00661aeb 8b5208
        mov edx, dword ptr [edx + 8]
        //00661aee 8b5208
        mov edx, dword ptr [edx + 8]
        //00661af1 8b4a0c
        mov ecx, dword ptr [edx + 0ch]
        //00661af4 8b11
        mov edx, dword ptr [ecx]
        //00661af6 ff5218
        call dword ptr [edx + 018h]
        //00661af9 8b0d4c4e9300
        mov ecx, dword ptr [passRenderGate]
        mov ecx, dword ptr [ecx]
        pass_00661aff:
        //00661aff 8b542418
        mov edx, dword ptr [esp + 018h]
        //00661b03 52
        push edx
        //00661b04 8b542410
        mov edx, dword ptr [esp + 010h]
        //00661b08 52
        push edx
        //00661b09 e8127affff
        call BeginGameWater
        //00661b0e 33c0
        xor eax, eax
        //00661b10 8b54241c
        mov edx, dword ptr [esp + 01ch]
        //00661b14 8b0c9a
        mov ecx, dword ptr [edx + ebx*4]
        //00661b17 83790400
        cmp dword ptr [ecx + 4], 0
        //00661b1b 0f86df000000
        jbe pass_00661c00
        //00661b21 8d1400
        lea edx, [eax + eax]
        //00661b24 03d2
        add edx, edx
        //00661b26 03d2
        add edx, edx
        //00661b28 03d2
        add edx, edx
        //00661b2a 03d2
        add edx, edx
        //00661b2c 893c24
        mov dword ptr [esp], edi
        //00661b2f 8b7c241c
        mov edi, dword ptr [esp + 01ch]
        //00661b33 89742404
        mov dword ptr [esp + 4], esi
        //00661b37 8bf0
        mov esi, eax
        //00661b39 896c2410
        mov dword ptr [esp + 010h], ebp
        //00661b3d 8bea
        mov ebp, edx
        pass_00661b3f:
        //00661b3f 8b4908
        mov ecx, dword ptr [ecx + 8]
        //00661b42 ff740d04
        push dword ptr [ebp + ecx + 4]
        //00661b46 8b0d4c4e9300
        mov ecx, dword ptr [passRenderGate]
        mov ecx, dword ptr [ecx]
        //00661b4c e8c36effff
        call BindGameWaterMaterial
        //00661b51 83c520
        add ebp, 020h
        //00661b54 46
        inc esi
        //00661b55 8b0c9f
        mov ecx, dword ptr [edi + ebx*4]
        //00661b58 3b7104
        cmp esi, dword ptr [ecx + 4]
        //00661b5b 72e2
        jb pass_00661b3f
        //00661b5d 8b3c24
        mov edi, dword ptr [esp]
        //00661b60 8b742404
        mov esi, dword ptr [esp + 4]
        //00661b64 8b6c2410
        mov ebp, dword ptr [esp + 010h]
        //00661b68 8b54241c
        mov edx, dword ptr [esp + 01ch]
        //00661b6c 8b549a48
        mov edx, dword ptr [edx + ebx*4 + 048h]
        pass_00661b70:
        //00661b70 f6c210
        test dl, 010h
        //00661b73 740f
        je pass_00661b84
        //00661b75 8b54241c
        mov edx, dword ptr [esp + 01ch]
        //00661b79 8b4c9a44
        mov ecx, dword ptr [edx + ebx*4 + 044h]
        //00661b7d 8b11
        mov edx, dword ptr [ecx]
        //00661b7f 6a00
        push 0
        //00661b81 ff5204
        call dword ptr [edx + 4]
        pass_00661b84:
        //00661b84 8b4c240c
        mov ecx, dword ptr [esp + 0ch]
        //00661b88 e86f150000
        call ResetNativeCitySceneLightConstants
        //00661b8d e8ced5feff
        call passSubmitted
        //00661b92 8b54241c
        mov edx, dword ptr [esp + 01ch]
        //00661b96 8b0c9a
        mov ecx, dword ptr [edx + ebx*4]
        //00661b99 e862b2feff
        call SubmitFirstGameShaderMesh
        //00661b9e 8b54241c
        mov edx, dword ptr [esp + 01ch]
        //00661ba2 8b549a48
        mov edx, dword ptr [edx + ebx*4 + 048h]
        //00661ba6 f6c220
        test dl, 020h
        //00661ba9 7417
        je pass_00661bc2
        //00661bab 8b0d4c4e9300
        mov ecx, dword ptr [passRenderGate]
        mov ecx, dword ptr [ecx]
        //00661bb1 85c9
        test ecx, ecx
        //00661bb3 740d
        je pass_00661bc2
        //00661bb5 e81e79ffff
        call PrepareGameWater
        //00661bba 8b54241c
        mov edx, dword ptr [esp + 01ch]
        //00661bbe 8b549a48
        mov edx, dword ptr [edx + ebx*4 + 048h]
        pass_00661bc2:
        //00661bc2 f6c210
        test dl, 010h
        //00661bc5 750e
        jne pass_00661bd5
        //00661bc7 d90530329000
        fld dword ptr [passConstant00903230]
        //00661bcd 8b5608
        mov edx, dword ptr [esi + 8]
        //00661bd0 e9ddfdffff
        jmp pass_006619b2
        pass_00661bd5:
        //00661bd5 8b54241c
        mov edx, dword ptr [esp + 01ch]
        //00661bd9 8b4c9a44
        mov ecx, dword ptr [edx + ebx*4 + 044h]
        //00661bdd 8b19
        mov ebx, dword ptr [ecx]
        //00661bdf 6a00
        push 0
        //00661be1 ff5308
        call dword ptr [ebx + 8]
        //00661be4 d90530329000
        fld dword ptr [passConstant00903230]
        //00661bea 8b5608
        mov edx, dword ptr [esi + 8]
        //00661bed e9c0fdffff
        jmp pass_006619b2
        pass_00661bf2:
        //00661bf2 d90530329000
        fld dword ptr [passConstant00903230]
        //00661bf8 8b5608
        mov edx, dword ptr [esi + 8]
        //00661bfb e9b2fdffff
        jmp pass_006619b2
        pass_00661c00:
        //00661c00 8b549a48
        mov edx, dword ptr [edx + ebx*4 + 048h]
        //00661c04 e967ffffff
        jmp pass_00661b70
        pass_00661c09:
        //00661c09 d90530329000
        fld dword ptr [passConstant00903230]
        //00661c0f e9a7fdffff
        jmp pass_006619bb
        pass_00661c14:
        //00661c14 d81558489300
        push eax
        mov eax, dword ptr [passWarmupDistance]
        fcom dword ptr [eax]
        pop eax
        //00661c1a dfe0
        _emit 0dfh
        _emit 0e0h
        //00661c1c 9e
        sahf
        //00661c1d 0f853ef6ffff
        jne pass_00661261
        //00661c23 ddd8
        _emit 0ddh
        _emit 0d8h
        //00661c25 33c0
        xor eax, eax
        //00661c27 e93cf6ffff
        jmp pass_00661268
    }
}

__declspec(naked) void __fastcall RenderAdditionalNativeCityScene(NativeCityShaderSceneMemberData*) {
    __asm {
        //00661f60 57
        push edi
        //00661f61 56
        push esi
        //00661f62 55
        push ebp
        //00661f63 53
        push ebx
        //00661f64 81ec58010000
        sub esp, 0158h
        //00661f6a 8bf1
        mov esi, ecx
        //00661f6c 8935c44f9300
        pushfd
        pushad
        mov ecx, esi
        call passPublishResolver
        popad
        popfd
        //00661f72 e809d2feff
        call GameRenderCacheEnabled
        //00661f77 0fb6c0
        movzx eax, al
        //00661f7a 85c0
        test eax, eax
        //00661f7c 0f84a9000000
        je pass_0066202b
        //00661f82 b9c8879700
        mov ecx, dword ptr [passIdentityAffine]
        //00661f87 e8acdffeff
        call SetGameShaderWorldTransform
        //00661f8c e877c80000
        call passCachedWorldVP
        //00661f91 8b10
        mov edx, dword ptr [eax]
        //00661f93 8915c04e9300
        push eax
        mov eax, dword ptr [passWorldVP]
        mov dword ptr [eax], edx
        pop eax
        //00661f99 8b5804
        mov ebx, dword ptr [eax + 4]
        //00661f9c 891dc44e9300
        push eax
        mov eax, dword ptr [passWorldVP]
        mov dword ptr [eax + 4], ebx
        pop eax
        //00661fa2 8b6808
        mov ebp, dword ptr [eax + 8]
        //00661fa5 892dc84e9300
        push eax
        mov eax, dword ptr [passWorldVP]
        mov dword ptr [eax + 8], ebp
        pop eax
        //00661fab 8b780c
        mov edi, dword ptr [eax + 0ch]
        //00661fae 893dcc4e9300
        push eax
        mov eax, dword ptr [passWorldVP]
        mov dword ptr [eax + 12], edi
        pop eax
        //00661fb4 8b5010
        mov edx, dword ptr [eax + 010h]
        //00661fb7 8915d04e9300
        push eax
        mov eax, dword ptr [passWorldVP]
        mov dword ptr [eax + 16], edx
        pop eax
        //00661fbd 8b5014
        mov edx, dword ptr [eax + 014h]
        //00661fc0 8915d44e9300
        push eax
        mov eax, dword ptr [passWorldVP]
        mov dword ptr [eax + 20], edx
        pop eax
        //00661fc6 8b5018
        mov edx, dword ptr [eax + 018h]
        //00661fc9 8915d84e9300
        push eax
        mov eax, dword ptr [passWorldVP]
        mov dword ptr [eax + 24], edx
        pop eax
        //00661fcf 8b501c
        mov edx, dword ptr [eax + 01ch]
        //00661fd2 8915dc4e9300
        push eax
        mov eax, dword ptr [passWorldVP]
        mov dword ptr [eax + 28], edx
        pop eax
        //00661fd8 8b5020
        mov edx, dword ptr [eax + 020h]
        //00661fdb 8915e04e9300
        push eax
        mov eax, dword ptr [passWorldVP]
        mov dword ptr [eax + 32], edx
        pop eax
        //00661fe1 8b5024
        mov edx, dword ptr [eax + 024h]
        //00661fe4 8915e44e9300
        push eax
        mov eax, dword ptr [passWorldVP]
        mov dword ptr [eax + 36], edx
        pop eax
        //00661fea 8b5028
        mov edx, dword ptr [eax + 028h]
        //00661fed 8915e84e9300
        push eax
        mov eax, dword ptr [passWorldVP]
        mov dword ptr [eax + 40], edx
        pop eax
        //00661ff3 8b502c
        mov edx, dword ptr [eax + 02ch]
        //00661ff6 8915ec4e9300
        push eax
        mov eax, dword ptr [passWorldVP]
        mov dword ptr [eax + 44], edx
        pop eax
        //00661ffc 8b5030
        mov edx, dword ptr [eax + 030h]
        //00661fff 8915f04e9300
        push eax
        mov eax, dword ptr [passWorldVP]
        mov dword ptr [eax + 48], edx
        pop eax
        //00662005 8b5034
        mov edx, dword ptr [eax + 034h]
        //00662008 8915f44e9300
        push eax
        mov eax, dword ptr [passWorldVP]
        mov dword ptr [eax + 52], edx
        pop eax
        //0066200e 8b5038
        mov edx, dword ptr [eax + 038h]
        //00662011 8915f84e9300
        push eax
        mov eax, dword ptr [passWorldVP]
        mov dword ptr [eax + 56], edx
        pop eax
        //00662017 8b403c
        mov eax, dword ptr [eax + 03ch]
        //0066201a a3fc4e9300
        push ecx
        mov ecx, dword ptr [passWorldVP]
        mov dword ptr [ecx + 60], eax
        pop ecx
        //0066201f e8ccc70000
        call passCachedExtents
        //00662024 a384b79200
        push ecx
        mov ecx, dword ptr [passProjectionExtents]
        mov dword ptr [ecx], eax
        pop ecx
        //00662029 eb31
        jmp pass_0066205c
        pass_0066202b:
        //0066202b 8b0d0c569b00
        mov ecx, dword ptr [passDriver]
        mov ecx, dword ptr [ecx]
        //00662031 8b01
        mov eax, dword ptr [ecx]
        //00662033 68e0869700
        push dword ptr [passIdentity4]
        //00662038 6800010000
        push 0100h
        //0066203d ff9004010000
        call dword ptr [eax + 0104h]
        //00662043 8b0d0c569b00
        mov ecx, dword ptr [passDriver]
        mov ecx, dword ptr [ecx]
        //00662049 8b01
        mov eax, dword ptr [ecx]
        //0066204b ff3584b79200
        push eax
        mov eax, dword ptr [passProjectionExtents]
        mov eax, dword ptr [eax]
        xchg eax, dword ptr [esp]
        //00662051 68c04e9300
        push dword ptr [passWorldVP]
        //00662056 ff9014010000
        call dword ptr [eax + 0114h]
        pass_0066205c:
        //0066205c 8b0d0c569b00
        mov ecx, dword ptr [passDriver]
        mov ecx, dword ptr [ecx]
        //00662062 8b11
        mov edx, dword ptr [ecx]
        //00662064 8d442440
        lea eax, [esp + 040h]
        //00662068 50
        push eax
        //00662069 6a02
        push 2
        //0066206b ff920c010000
        call dword ptr [edx + 010ch]
        //00662071 8b442440
        mov eax, dword ptr [esp + 040h]
        //00662075 8b542444
        mov edx, dword ptr [esp + 044h]
        //00662079 8b5c2448
        mov ebx, dword ptr [esp + 048h]
        //0066207d 89842480000000
        mov dword ptr [esp + 080h], eax
        //00662084 89942484000000
        mov dword ptr [esp + 084h], edx
        //0066208b 899c2488000000
        mov dword ptr [esp + 088h], ebx
        //00662092 8b442450
        mov eax, dword ptr [esp + 050h]
        //00662096 8b542454
        mov edx, dword ptr [esp + 054h]
        //0066209a 8b5c2458
        mov ebx, dword ptr [esp + 058h]
        //0066209e 8984248c000000
        mov dword ptr [esp + 08ch], eax
        //006620a5 89942490000000
        mov dword ptr [esp + 090h], edx
        //006620ac 899c2494000000
        mov dword ptr [esp + 094h], ebx
        //006620b3 8b442460
        mov eax, dword ptr [esp + 060h]
        //006620b7 8b542464
        mov edx, dword ptr [esp + 064h]
        //006620bb 8b5c2468
        mov ebx, dword ptr [esp + 068h]
        //006620bf 89842498000000
        mov dword ptr [esp + 098h], eax
        //006620c6 8994249c000000
        mov dword ptr [esp + 09ch], edx
        //006620cd 899c24a0000000
        mov dword ptr [esp + 0a0h], ebx
        //006620d4 8b442470
        mov eax, dword ptr [esp + 070h]
        //006620d8 8b542474
        mov edx, dword ptr [esp + 074h]
        //006620dc 8b5c2478
        mov ebx, dword ptr [esp + 078h]
        //006620e0 898424a4000000
        mov dword ptr [esp + 0a4h], eax
        //006620e7 899424a8000000
        mov dword ptr [esp + 0a8h], edx
        //006620ee 899c24ac000000
        mov dword ptr [esp + 0ach], ebx
        //006620f5 8b942480000000
        mov edx, dword ptr [esp + 080h]
        //006620fc 8b9c2484000000
        mov ebx, dword ptr [esp + 084h]
        //00662103 8bac2488000000
        mov ebp, dword ptr [esp + 088h]
        //0066210a 89942428010000
        mov dword ptr [esp + 0128h], edx
        //00662111 8bbc248c000000
        mov edi, dword ptr [esp + 08ch]
        //00662118 8b842490000000
        mov eax, dword ptr [esp + 090h]
        //0066211f d9842484000000
        fld dword ptr [esp + 084h]
        //00662126 d9c0
        _emit 0d9h
        _emit 0c0h
        //00662128 8b0d0c569b00
        mov ecx, dword ptr [passDriver]
        mov ecx, dword ptr [ecx]
        //0066212e 899c242c010000
        mov dword ptr [esp + 012ch], ebx
        //00662135 8d9c24e8000000
        lea ebx, [esp + 0e8h]
        //0066213c 8d9424ec000000
        lea edx, [esp + 0ech]
        //00662143 89ac2430010000
        mov dword ptr [esp + 0130h], ebp
        //0066214a 8dac2424010000
        lea ebp, [esp + 0124h]
        //00662151 d984248c000000
        fld dword ptr [esp + 08ch]
        //00662158 d9c0
        _emit 0d9h
        _emit 0c0h
        //0066215a 89bc2434010000
        mov dword ptr [esp + 0134h], edi
        //00662161 8dbc2420010000
        lea edi, [esp + 0120h]
        //00662168 d9842490000000
        fld dword ptr [esp + 090h]
        //0066216f 89842438010000
        mov dword ptr [esp + 0138h], eax
        //00662176 8b842494000000
        mov eax, dword ptr [esp + 094h]
        //0066217d 8984243c010000
        mov dword ptr [esp + 013ch], eax
        //00662184 8b842498000000
        mov eax, dword ptr [esp + 098h]
        //0066218b 89842440010000
        mov dword ptr [esp + 0140h], eax
        //00662192 8b84249c000000
        mov eax, dword ptr [esp + 09ch]
        //00662199 89842444010000
        mov dword ptr [esp + 0144h], eax
        //006621a0 8b8424a0000000
        mov eax, dword ptr [esp + 0a0h]
        //006621a7 89842448010000
        mov dword ptr [esp + 0148h], eax
        //006621ae 8b8424a4000000
        mov eax, dword ptr [esp + 0a4h]
        //006621b5 8984244c010000
        mov dword ptr [esp + 014ch], eax
        //006621bc 8b8424a8000000
        mov eax, dword ptr [esp + 0a8h]
        //006621c3 89842450010000
        mov dword ptr [esp + 0150h], eax
        //006621ca 8b8424ac000000
        mov eax, dword ptr [esp + 0ach]
        //006621d1 89842454010000
        mov dword ptr [esp + 0154h], eax
        //006621d8 d9842480000000
        fld dword ptr [esp + 080h]
        //006621df d8c9
        _emit 0d8h
        _emit 0c9h
        //006621e1 d9542418
        fst dword ptr [esp + 018h]
        //006621e5 d9cc
        _emit 0d9h
        _emit 0cch
        //006621e7 d88c2494000000
        fmul dword ptr [esp + 094h]
        //006621ee d9542424
        fst dword ptr [esp + 024h]
        //006621f2 d9ca
        _emit 0d9h
        _emit 0cah
        //006621f4 d88c249c000000
        fmul dword ptr [esp + 09ch]
        //006621fb d9542428
        fst dword ptr [esp + 028h]
        //006621ff d98424a0000000
        fld dword ptr [esp + 0a0h]
        //00662206 decd
        _emit 0deh
        _emit 0cdh
        //00662208 d9842498000000
        fld dword ptr [esp + 098h]
        //0066220f d9c0
        _emit 0d9h
        _emit 0c0h
        //00662211 decc
        _emit 0deh
        _emit 0cch
        //00662213 d9cb
        _emit 0d9h
        _emit 0cbh
        //00662215 dec5
        _emit 0deh
        _emit 0c5h
        //00662217 d9842488000000
        fld dword ptr [esp + 088h]
        //0066221e d9c0
        _emit 0d9h
        _emit 0c0h
        //00662220 deca
        _emit 0deh
        _emit 0cah
        //00662222 d9c9
        _emit 0d9h
        _emit 0c9h
        //00662224 dec5
        _emit 0deh
        _emit 0c5h
        //00662226 d8c9
        _emit 0d8h
        _emit 0c9h
        //00662228 deca
        _emit 0deh
        _emit 0cah
        //0066222a d9c9
        _emit 0d9h
        _emit 0c9h
        //0066222c deeb
        _emit 0deh
        _emit 0ebh
        //0066222e d9c3
        _emit 0d9h
        _emit 0c3h
        //00662230 deca
        _emit 0deh
        _emit 0cah
        //00662232 d9c0
        _emit 0d9h
        _emit 0c0h
        //00662234 d98424a0000000
        fld dword ptr [esp + 0a0h]
        //0066223b dccb
        _emit 0dch
        _emit 0cbh
        //0066223d d9cb
        _emit 0d9h
        _emit 0cbh
        //0066223f deec
        _emit 0deh
        _emit 0ech
        //00662241 d9842494000000
        fld dword ptr [esp + 094h]
        //00662248 d9c0
        _emit 0d9h
        _emit 0c0h
        //0066224a d9ca
        _emit 0d9h
        _emit 0cah
        //0066224c d8cc
        _emit 0d8h
        _emit 0cch
        //0066224e d984249c000000
        fld dword ptr [esp + 09ch]
        //00662255 dccb
        _emit 0dch
        _emit 0cbh
        //00662257 d9cf
        _emit 0d9h
        _emit 0cfh
        //00662259 d9e0
        _emit 0d9h
        _emit 0e0h
        //0066225b d9cb
        _emit 0d9h
        _emit 0cbh
        //0066225d d88c2480000000
        fmul dword ptr [esp + 080h]
        //00662264 deee
        _emit 0deh
        _emit 0eeh
        //00662266 d9c6
        _emit 0d9h
        _emit 0c6h
        //00662268 d8ca
        _emit 0d8h
        _emit 0cah
        //0066226a dee9
        _emit 0deh
        _emit 0e9h
        //0066226c d8f5
        _emit 0d8h
        _emit 0f5h
        //0066226e d954242c
        fst dword ptr [esp + 02ch]
        //00662272 d9ca
        _emit 0d9h
        _emit 0cah
        //00662274 d8cc
        _emit 0d8h
        _emit 0cch
        //00662276 d9ca
        _emit 0d9h
        _emit 0cah
        //00662278 d99c24f0000000
        fstp dword ptr [esp + 0f0h]
        //0066227f 8b8424f0000000
        mov eax, dword ptr [esp + 0f0h]
        //00662286 d9842488000000
        fld dword ptr [esp + 088h]
        //0066228d dcce
        _emit 0dch
        _emit 0ceh
        //0066228f d9ce
        _emit 0d9h
        _emit 0ceh
        //00662291 dec2
        _emit 0deh
        _emit 0c2h
        //00662293 d9c9
        _emit 0d9h
        _emit 0c9h
        //00662295 d8f4
        _emit 0d8h
        _emit 0f4h
        //00662297 d9ca
        _emit 0d9h
        _emit 0cah
        //00662299 d8cd
        _emit 0d8h
        _emit 0cdh
        //0066229b d9ca
        _emit 0d9h
        _emit 0cah
        //0066229d d9542430
        fst dword ptr [esp + 030h]
        //006622a1 d99c24f4000000
        fstp dword ptr [esp + 0f4h]
        //006622a8 d9442424
        fld dword ptr [esp + 024h]
        //006622ac dee2
        _emit 0deh
        _emit 0e2h
        //006622ae d9c9
        _emit 0d9h
        _emit 0c9h
        //006622b0 d8f3
        _emit 0d8h
        _emit 0f3h
        //006622b2 d9542424
        fst dword ptr [esp + 024h]
        //006622b6 d99c24f8000000
        fstp dword ptr [esp + 0f8h]
        //006622bd d984248c000000
        fld dword ptr [esp + 08ch]
        //006622c4 d9c0
        _emit 0d9h
        _emit 0c0h
        //006622c6 d9e0
        _emit 0d9h
        _emit 0e0h
        //006622c8 d8cb
        _emit 0d8h
        _emit 0cbh
        //006622ca d9842498000000
        fld dword ptr [esp + 098h]
        //006622d1 d9c0
        _emit 0d9h
        _emit 0c0h
        //006622d3 d8cc
        _emit 0d8h
        _emit 0cch
        //006622d5 dec2
        _emit 0deh
        _emit 0c2h
        //006622d7 d9c9
        _emit 0d9h
        _emit 0c9h
        //006622d9 d8f5
        _emit 0d8h
        _emit 0f5h
        //006622db d9c1
        _emit 0d9h
        _emit 0c1h
        //006622dd d8cf
        _emit 0d8h
        _emit 0cfh
        //006622df d9c9
        _emit 0d9h
        _emit 0c9h
        //006622e1 d9542434
        fst dword ptr [esp + 034h]
        //006622e5 d9cb
        _emit 0d9h
        _emit 0cbh
        //006622e7 dccf
        _emit 0dch
        _emit 0cfh
        //006622e9 d9cb
        _emit 0d9h
        _emit 0cbh
        //006622eb d99c24fc000000
        fstp dword ptr [esp + 0fch]
        //006622f2 d9842480000000
        fld dword ptr [esp + 080h]
        //006622f9 dccd
        _emit 0dch
        _emit 0cdh
        //006622fb d9c9
        _emit 0d9h
        _emit 0c9h
        //006622fd deed
        _emit 0deh
        _emit 0edh
        //006622ff d9cc
        _emit 0d9h
        _emit 0cch
        //00662301 d8f5
        _emit 0d8h
        _emit 0f5h
        //00662303 d9942400010000
        fst dword ptr [esp + 0100h]
        //0066230a d9cc
        _emit 0d9h
        _emit 0cch
        //0066230c d9e0
        _emit 0d9h
        _emit 0e0h
        //0066230e dccb
        _emit 0dch
        _emit 0cbh
        //00662310 d9ce
        _emit 0d9h
        _emit 0ceh
        //00662312 dec3
        _emit 0deh
        _emit 0c3h
        //00662314 d9ca
        _emit 0d9h
        _emit 0cah
        //00662316 d8f4
        _emit 0d8h
        _emit 0f4h
        //00662318 d9942404010000
        fst dword ptr [esp + 0104h]
        //0066231f d9842490000000
        fld dword ptr [esp + 090h]
        //00662326 d8cb
        _emit 0d8h
        _emit 0cbh
        //00662328 d9442428
        fld dword ptr [esp + 028h]
        //0066232c dee1
        _emit 0deh
        _emit 0e1h
        //0066232e d8f5
        _emit 0d8h
        _emit 0f5h
        //00662330 d9942408010000
        fst dword ptr [esp + 0108h]
        //00662337 d9ce
        _emit 0d9h
        _emit 0ceh
        //00662339 d88c249c000000
        fmul dword ptr [esp + 09ch]
        //00662340 d9842484000000
        fld dword ptr [esp + 084h]
        //00662347 dccc
        _emit 0dch
        _emit 0cch
        //00662349 d9cc
        _emit 0d9h
        _emit 0cch
        //0066234b dec1
        _emit 0deh
        _emit 0c1h
        //0066234d d8f5
        _emit 0d8h
        _emit 0f5h
        //0066234f d9cb
        _emit 0d9h
        _emit 0cbh
        //00662351 deca
        _emit 0deh
        _emit 0cah
        //00662353 d9ca
        _emit 0d9h
        _emit 0cah
        //00662355 d994240c010000
        fst dword ptr [esp + 010ch]
        //0066235c d9442418
        fld dword ptr [esp + 018h]
        //00662360 dee2
        _emit 0deh
        _emit 0e2h
        //00662362 d9cc
        _emit 0d9h
        _emit 0cch
        //00662364 def9
        _emit 0deh
        _emit 0f9h
        //00662366 d9942410010000
        fst dword ptr [esp + 0110h]
        //0066236d d944242c
        fld dword ptr [esp + 02ch]
        //00662371 d9e0
        _emit 0d9h
        _emit 0e0h
        //00662373 d88c24a4000000
        fmul dword ptr [esp + 0a4h]
        //0066237a d9442434
        fld dword ptr [esp + 034h]
        //0066237e d98424a8000000
        fld dword ptr [esp + 0a8h]
        //00662385 dcc9
        _emit 0dch
        _emit 0c9h
        //00662387 d9c9
        _emit 0d9h
        _emit 0c9h
        //00662389 deea
        _emit 0deh
        _emit 0eah
        //0066238b dccc
        _emit 0dch
        _emit 0cch
        //0066238d d98424ac000000
        fld dword ptr [esp + 0ach]
        //00662394 dccf
        _emit 0dch
        _emit 0cfh
        //00662396 d9cf
        _emit 0d9h
        _emit 0cfh
        //00662398 deea
        _emit 0deh
        _emit 0eah
        //0066239a d9c9
        _emit 0d9h
        _emit 0c9h
        //0066239c d99c2414010000
        fstp dword ptr [esp + 0114h]
        //006623a3 d9cc
        _emit 0d9h
        _emit 0cch
        //006623a5 d8cd
        _emit 0d8h
        _emit 0cdh
        //006623a7 d9cc
        _emit 0d9h
        _emit 0cch
        //006623a9 deca
        _emit 0deh
        _emit 0cah
        //006623ab d9442430
        fld dword ptr [esp + 030h]
        //006623af d9e0
        _emit 0d9h
        _emit 0e0h
        //006623b1 d9cd
        _emit 0d9h
        _emit 0cdh
        //006623b3 dec9
        _emit 0deh
        _emit 0c9h
        //006623b5 d9cc
        _emit 0d9h
        _emit 0cch
        //006623b7 d88c24a4000000
        fmul dword ptr [esp + 0a4h]
        //006623be dee2
        _emit 0deh
        _emit 0e2h
        //006623c0 d9ca
        _emit 0d9h
        _emit 0cah
        //006623c2 dee9
        _emit 0deh
        _emit 0e9h
        //006623c4 d99c2418010000
        fstp dword ptr [esp + 0118h]
        //006623cb d9442424
        fld dword ptr [esp + 024h]
        //006623cf d9e0
        _emit 0d9h
        _emit 0e0h
        //006623d1 d88c24a4000000
        fmul dword ptr [esp + 0a4h]
        //006623d8 dee1
        _emit 0deh
        _emit 0e1h
        //006623da dee1
        _emit 0deh
        _emit 0e1h
        //006623dc d99c241c010000
        fstp dword ptr [esp + 011ch]
        //006623e3 898424b0000000
        mov dword ptr [esp + 0b0h], eax
        //006623ea 8b8424f4000000
        mov eax, dword ptr [esp + 0f4h]
        //006623f1 898424b4000000
        mov dword ptr [esp + 0b4h], eax
        //006623f8 8b8424f8000000
        mov eax, dword ptr [esp + 0f8h]
        //006623ff 898424b8000000
        mov dword ptr [esp + 0b8h], eax
        //00662406 8b8424fc000000
        mov eax, dword ptr [esp + 0fch]
        //0066240d 898424bc000000
        mov dword ptr [esp + 0bch], eax
        //00662414 8b842400010000
        mov eax, dword ptr [esp + 0100h]
        //0066241b 898424c0000000
        mov dword ptr [esp + 0c0h], eax
        //00662422 8b842404010000
        mov eax, dword ptr [esp + 0104h]
        //00662429 898424c4000000
        mov dword ptr [esp + 0c4h], eax
        //00662430 8b842408010000
        mov eax, dword ptr [esp + 0108h]
        //00662437 898424c8000000
        mov dword ptr [esp + 0c8h], eax
        //0066243e 8b84240c010000
        mov eax, dword ptr [esp + 010ch]
        //00662445 898424cc000000
        mov dword ptr [esp + 0cch], eax
        //0066244c 8b842410010000
        mov eax, dword ptr [esp + 0110h]
        //00662453 898424d0000000
        mov dword ptr [esp + 0d0h], eax
        //0066245a 8b842414010000
        mov eax, dword ptr [esp + 0114h]
        //00662461 898424d4000000
        mov dword ptr [esp + 0d4h], eax
        //00662468 8b842418010000
        mov eax, dword ptr [esp + 0118h]
        //0066246f 898424d8000000
        mov dword ptr [esp + 0d8h], eax
        //00662476 8b84241c010000
        mov eax, dword ptr [esp + 011ch]
        //0066247d 898424dc000000
        mov dword ptr [esp + 0dch], eax
        //00662484 8b01
        mov eax, dword ptr [ecx]
        //00662486 52
        push edx
        //00662487 53
        push ebx
        //00662488 55
        push ebp
        //00662489 57
        push edi
        //0066248a ff901c010000
        call dword ptr [eax + 011ch]
        //00662490 85c0
        test eax, eax
        //00662492 bb00000000
        mov ebx, 0
        //00662497 0f95c3
        setne bl
        //0066249a 85db
        test ebx, ebx
        //0066249c 7427
        je pass_006624c5
        //0066249e d98424e8000000
        fld dword ptr [esp + 0e8h]
        //006624a5 d9842420010000
        fld dword ptr [esp + 0120h]
        //006624ac d8f9
        _emit 0d8h
        _emit 0f9h
        //006624ae d99c24e0000000
        fstp dword ptr [esp + 0e0h]
        //006624b5 d9842424010000
        fld dword ptr [esp + 0124h]
        //006624bc def9
        _emit 0deh
        _emit 0f9h
        //006624be d99c24e4000000
        fstp dword ptr [esp + 0e4h]
        pass_006624c5:
        //006624c5 0fb605a04e9300
        mov eax, dword ptr [passExtraValid]
        movzx eax, byte ptr [eax]
        //006624cc a801
        test al, 1
        //006624ce 0f85b0000000
        jne pass_00662584
        //006624d4 0d01ffffff
        or eax, 0ffffff01h
        //006624d9 8b15e4869700
        mov edx, dword ptr [passIdentity4]
        mov edx, dword ptr [edx + 4]
        //006624df 8b2de8869700
        mov ebp, dword ptr [passIdentity4]
        mov ebp, dword ptr [ebp + 8]
        //006624e5 a2a04e9300
        push ecx
        mov ecx, dword ptr [passExtraValid]
        mov byte ptr [ecx], al
        pop ecx
        //006624ea a1e0869700
        mov eax, dword ptr [passIdentity4]
        mov eax, dword ptr [eax]
        //006624ef 8b3dec869700
        mov edi, dword ptr [passIdentity4]
        mov edi, dword ptr [edi + 12]
        //006624f5 a3604e9300
        push ecx
        mov ecx, dword ptr [passExtraMatrix]
        mov dword ptr [ecx], eax
        pop ecx
        //006624fa a1f0869700
        mov eax, dword ptr [passIdentity4]
        mov eax, dword ptr [eax + 16]
        //006624ff 8915644e9300
        push eax
        mov eax, dword ptr [passExtraMatrix]
        mov dword ptr [eax + 4], edx
        pop eax
        //00662505 892d684e9300
        push eax
        mov eax, dword ptr [passExtraMatrix]
        mov dword ptr [eax + 8], ebp
        pop eax
        //0066250b 893d6c4e9300
        push eax
        mov eax, dword ptr [passExtraMatrix]
        mov dword ptr [eax + 12], edi
        pop eax
        //00662511 a3704e9300
        push ecx
        mov ecx, dword ptr [passExtraMatrix]
        mov dword ptr [ecx + 16], eax
        pop ecx
        //00662516 a1f4869700
        mov eax, dword ptr [passIdentity4]
        mov eax, dword ptr [eax + 20]
        //0066251b a3744e9300
        push ecx
        mov ecx, dword ptr [passExtraMatrix]
        mov dword ptr [ecx + 20], eax
        pop ecx
        //00662520 a1f8869700
        mov eax, dword ptr [passIdentity4]
        mov eax, dword ptr [eax + 24]
        //00662525 a3784e9300
        push ecx
        mov ecx, dword ptr [passExtraMatrix]
        mov dword ptr [ecx + 24], eax
        pop ecx
        //0066252a a1fc869700
        mov eax, dword ptr [passIdentity4]
        mov eax, dword ptr [eax + 28]
        //0066252f a37c4e9300
        push ecx
        mov ecx, dword ptr [passExtraMatrix]
        mov dword ptr [ecx + 28], eax
        pop ecx
        //00662534 a100879700
        mov eax, dword ptr [passIdentity4]
        mov eax, dword ptr [eax + 32]
        //00662539 a3804e9300
        push ecx
        mov ecx, dword ptr [passExtraMatrix]
        mov dword ptr [ecx + 32], eax
        pop ecx
        //0066253e a104879700
        mov eax, dword ptr [passIdentity4]
        mov eax, dword ptr [eax + 36]
        //00662543 a3844e9300
        push ecx
        mov ecx, dword ptr [passExtraMatrix]
        mov dword ptr [ecx + 36], eax
        pop ecx
        //00662548 a108879700
        mov eax, dword ptr [passIdentity4]
        mov eax, dword ptr [eax + 40]
        //0066254d a3884e9300
        push ecx
        mov ecx, dword ptr [passExtraMatrix]
        mov dword ptr [ecx + 40], eax
        pop ecx
        //00662552 a10c879700
        mov eax, dword ptr [passIdentity4]
        mov eax, dword ptr [eax + 44]
        //00662557 a38c4e9300
        push ecx
        mov ecx, dword ptr [passExtraMatrix]
        mov dword ptr [ecx + 44], eax
        pop ecx
        //0066255c a110879700
        mov eax, dword ptr [passIdentity4]
        mov eax, dword ptr [eax + 48]
        //00662561 a3904e9300
        push ecx
        mov ecx, dword ptr [passExtraMatrix]
        mov dword ptr [ecx + 48], eax
        pop ecx
        //00662566 a114879700
        mov eax, dword ptr [passIdentity4]
        mov eax, dword ptr [eax + 52]
        //0066256b a3944e9300
        push ecx
        mov ecx, dword ptr [passExtraMatrix]
        mov dword ptr [ecx + 52], eax
        pop ecx
        //00662570 a118879700
        mov eax, dword ptr [passIdentity4]
        mov eax, dword ptr [eax + 56]
        //00662575 a3984e9300
        push ecx
        mov ecx, dword ptr [passExtraMatrix]
        mov dword ptr [ecx + 56], eax
        pop ecx
        //0066257a a11c879700
        mov eax, dword ptr [passIdentity4]
        mov eax, dword ptr [eax + 60]
        //0066257f a39c4e9300
        push ecx
        mov ecx, dword ptr [passExtraMatrix]
        mov dword ptr [ecx + 60], eax
        pop ecx
        pass_00662584:
        //00662584 d9053c329000
        fld dword ptr [passConstant0090323c]
        //0066258a 8b0d80b79200
        mov ecx, dword ptr [passTransparencyName]
        mov ecx, dword ptr [ecx]
        //00662590 d95c2418
        fstp dword ptr [esp + 018h]
        //00662594 680000803f
        push 03f800000h
        //00662599 e80a16ffff
        call passShaderReal
        //0066259e 0fb605bcb59200
        mov eax, dword ptr [passOrderedSecond]
        movzx eax, byte ptr [eax]
        //006625a5 85c0
        test eax, eax
        //006625a7 0f853d020000
        jne pass_006627ea
        //006625ad 33ed
        xor ebp, ebp
        //006625af 837e0800
        cmp dword ptr [esi + 8], 0
        //006625b3 0f8e16020000
        jle pass_006627cf
        //006625b9 895c2408
        mov dword ptr [esp + 8], ebx
        pass_006625bd:
        //006625bd 8b96d4000000
        mov edx, dword ptr [esi + 0d4h]
        //006625c3 d904aa
        fld dword ptr [edx + ebp*4]
        //006625c6 8b14aa
        mov edx, dword ptr [edx + ebp*4]
        //006625c9 d8542418
        fcom dword ptr [esp + 018h]
        //006625cd dfe0
        _emit 0dfh
        _emit 0e0h
        //006625cf 9e
        sahf
        //006625d0 0f8478050000
        je pass_00662b4e
        //006625d6 d95c2418
        fstp dword ptr [esp + 018h]
        //006625da 8b0d80b79200
        mov ecx, dword ptr [passTransparencyName]
        mov ecx, dword ptr [ecx]
        //006625e0 52
        push edx
        //006625e1 e8c215ffff
        call passShaderReal
        pass_006625e6:
        //006625e6 d9442418
        fld dword ptr [esp + 018h]
        //006625ea d81d3c329000
        fcomp dword ptr [passConstant0090323c]
        //006625f0 dfe0
        _emit 0dfh
        _emit 0e0h
        //006625f2 9e
        sahf
        //006625f3 7213
        jb pass_00662608
        //006625f5 8d5cad00
        lea ebx, [ebp + ebp*4]
        //006625f9 03db
        add ebx, ebx
        //006625fb 03db
        add ebx, ebx
        //006625fd 2bdd
        sub ebx, ebp
        //006625ff 03db
        add ebx, ebx
        //00662601 03db
        add ebx, ebx
        //00662603 e980010000
        jmp pass_00662788
        pass_00662608:
        //00662608 8d5cad00
        lea ebx, [ebp + ebp*4]
        //0066260c 03db
        add ebx, ebx
        //0066260e 03db
        add ebx, ebx
        //00662610 2bdd
        sub ebx, ebp
        //00662612 03db
        add ebx, ebx
        //00662614 03db
        add ebx, ebx
        //00662616 8b7e0c
        mov edi, dword ptr [esi + 0ch]
        //00662619 03fb
        add edi, ebx
        //0066261b 8b442408
        mov eax, dword ptr [esp + 8]
        //0066261f 897c2404
        mov dword ptr [esp + 4], edi
        //00662623 85c0
        test eax, eax
        //00662625 7409
        je pass_00662630
        //00662627 8d8424b0000000
        lea eax, [esp + 0b0h]
        //0066262e eb02
        jmp pass_00662632
        pass_00662630:
        //00662630 33c0
        xor eax, eax
        pass_00662632:
        //00662632 50
        push eax
        //00662633 ff3584b79200
        push eax
        mov eax, dword ptr [passProjectionExtents]
        mov eax, dword ptr [eax]
        xchg eax, dword ptr [esp]
        //00662639 68c04e9300
        push dword ptr [passWorldVP]
        //0066263e 8bcf
        mov ecx, edi
        //00662640 e817050000
        call CheckNativeCitySceneObjectVisibility
        //00662645 0fb6c0
        movzx eax, al
        //00662648 85c0
        test eax, eax
        //0066264a 0f8438010000
        je pass_00662788
        //00662650 8bc7
        mov eax, edi
        //00662652 8b4048
        mov eax, dword ptr [eax + 048h]
        //00662655 a820
        test al, 020h
        //00662657 0f84cd000000
        je pass_0066272a
        //0066265d 8b0d4c4e9300
        mov ecx, dword ptr [passRenderGate]
        mov ecx, dword ptr [ecx]
        //00662663 85c9
        test ecx, ecx
        //00662665 0f84bf000000
        je pass_0066272a
        //0066266b 0fb681c0000000
        movzx eax, byte ptr [ecx + 0c0h]
        //00662672 85c0
        test eax, eax
        //00662674 0f850e010000
        jne pass_00662788
        //0066267a 33c0
        xor eax, eax
        //0066267c 8bd7
        mov edx, edi
        //0066267e 8944240c
        mov dword ptr [esp + 0ch], eax
        //00662682 8b02
        mov eax, dword ptr [edx]
        //00662684 83780400
        cmp dword ptr [eax + 4], 0
        //00662688 743e
        je pass_006626c8
        //0066268a 8b4008
        mov eax, dword ptr [eax + 8]
        //0066268d 8b5008
        mov edx, dword ptr [eax + 8]
        //00662690 8b4a0c
        mov ecx, dword ptr [edx + 0ch]
        //00662693 8b01
        mov eax, dword ptr [ecx]
        //00662695 8d7c243c
        lea edi, [esp + 03ch]
        //00662699 6a02
        push 2
        //0066269b 57
        push edi
        //0066269c 6a0c
        push 0ch
        //0066269e 6a00
        push 0
        //006626a0 ff5014
        call dword ptr [eax + 014h]
        //006626a3 8b44243c
        mov eax, dword ptr [esp + 03ch]
        //006626a7 8b5004
        mov edx, dword ptr [eax + 4]
        //006626aa 8b7c2404
        mov edi, dword ptr [esp + 4]
        //006626ae 8954240c
        mov dword ptr [esp + 0ch], edx
        //006626b2 8b07
        mov eax, dword ptr [edi]
        //006626b4 8b4008
        mov eax, dword ptr [eax + 8]
        //006626b7 8b4008
        mov eax, dword ptr [eax + 8]
        //006626ba 8b480c
        mov ecx, dword ptr [eax + 0ch]
        //006626bd 8b01
        mov eax, dword ptr [ecx]
        //006626bf ff5018
        call dword ptr [eax + 018h]
        //006626c2 8b0d4c4e9300
        mov ecx, dword ptr [passRenderGate]
        mov ecx, dword ptr [ecx]
        pass_006626c8:
        //006626c8 8b44240c
        mov eax, dword ptr [esp + 0ch]
        //006626cc 50
        push eax
        //006626cd 8bd7
        mov edx, edi
        //006626cf 52
        push edx
        //006626d0 e84b6effff
        call BeginGameWater
        //006626d5 33d2
        xor edx, edx
        //006626d7 8bc7
        mov eax, edi
        //006626d9 8b00
        mov eax, dword ptr [eax]
        //006626db 83780400
        cmp dword ptr [eax + 4], 0
        //006626df 0f869d010000
        jbe pass_00662882
        //006626e5 8d3c12
        lea edi, [edx + edx]
        //006626e8 03ff
        add edi, edi
        //006626ea 03ff
        add edi, edi
        //006626ec 03ff
        add edi, edi
        //006626ee 03ff
        add edi, edi
        //006626f0 896c2410
        mov dword ptr [esp + 010h], ebp
        //006626f4 8bea
        mov ebp, edx
        //006626f6 89742414
        mov dword ptr [esp + 014h], esi
        //006626fa 8b742404
        mov esi, dword ptr [esp + 4]
        pass_006626fe:
        //006626fe 8b4008
        mov eax, dword ptr [eax + 8]
        //00662701 8b0d4c4e9300
        mov ecx, dword ptr [passRenderGate]
        mov ecx, dword ptr [ecx]
        //00662707 ff740704
        push dword ptr [edi + eax + 4]
        //0066270b e80463ffff
        call BindGameWaterMaterial
        //00662710 83c720
        add edi, 020h
        //00662713 45
        inc ebp
        //00662714 8b06
        mov eax, dword ptr [esi]
        //00662716 3b6804
        cmp ebp, dword ptr [eax + 4]
        //00662719 72e3
        jb pass_006626fe
        //0066271b 8b6c2410
        mov ebp, dword ptr [esp + 010h]
        //0066271f 8b742414
        mov esi, dword ptr [esp + 014h]
        //00662723 8b442404
        mov eax, dword ptr [esp + 4]
        //00662727 8b4048
        mov eax, dword ptr [eax + 048h]
        pass_0066272a:
        //0066272a a810
        test al, 010h
        //0066272c 740e
        je pass_0066273c
        //0066272e 8b442404
        mov eax, dword ptr [esp + 4]
        //00662732 8b4844
        mov ecx, dword ptr [eax + 044h]
        //00662735 8b11
        mov edx, dword ptr [ecx]
        //00662737 6a00
        push 0
        //00662739 ff5204
        call dword ptr [edx + 4]
        pass_0066273c:
        //0066273c 8b4c2404
        mov ecx, dword ptr [esp + 4]
        //00662740 e8b7090000
        call ResetNativeCitySceneLightConstants
        //00662745 e816cafeff
        call passSubmitted
        //0066274a 8b442404
        mov eax, dword ptr [esp + 4]
        //0066274e 8b08
        mov ecx, dword ptr [eax]
        //00662750 e8aba6feff
        call SubmitFirstGameShaderMesh
        //00662755 8b442404
        mov eax, dword ptr [esp + 4]
        //00662759 8b4048
        mov eax, dword ptr [eax + 048h]
        //0066275c a820
        test al, 020h
        //0066275e 7416
        je pass_00662776
        //00662760 8b0d4c4e9300
        mov ecx, dword ptr [passRenderGate]
        mov ecx, dword ptr [ecx]
        //00662766 85c9
        test ecx, ecx
        //00662768 740c
        je pass_00662776
        //0066276a e8696dffff
        call PrepareGameWater
        //0066276f 8b442404
        mov eax, dword ptr [esp + 4]
        //00662773 8b4048
        mov eax, dword ptr [eax + 048h]
        pass_00662776:
        //00662776 a810
        test al, 010h
        //00662778 740e
        je pass_00662788
        //0066277a 8b442404
        mov eax, dword ptr [esp + 4]
        //0066277e 8b4844
        mov ecx, dword ptr [eax + 044h]
        //00662781 8b11
        mov edx, dword ptr [ecx]
        //00662783 6a00
        push 0
        //00662785 ff5208
        call dword ptr [edx + 8]
        pass_00662788:
        //00662788 035e0c
        add ebx, dword ptr [esi + 0ch]
        //0066278b 8b5348
        mov edx, dword ptr [ebx + 048h]
        //0066278e 8bc2
        mov eax, edx
        //00662790 83e00b
        and eax, 0bh
        //00662793 83f80b
        cmp eax, 0bh
        //00662796 752d
        jne pass_006627c5
        //00662798 f6c210
        test dl, 010h
        //0066279b 740a
        je pass_006627a7
        //0066279d 8b4b44
        mov ecx, dword ptr [ebx + 044h]
        //006627a0 8b01
        mov eax, dword ptr [ecx]
        //006627a2 6a01
        push 1
        //006627a4 ff5004
        call dword ptr [eax + 4]
        pass_006627a7:
        //006627a7 8bcb
        mov ecx, ebx
        //006627a9 e84e090000
        call ResetNativeCitySceneLightConstants
        //006627ae 8b0b
        mov ecx, dword ptr [ebx]
        //006627b0 e8cfa8feff
        call SubmitSecondGameShaderMesh
        //006627b5 f6434810
        test byte ptr [ebx + 048h], 010h
        //006627b9 740a
        je pass_006627c5
        //006627bb 8b4b44
        mov ecx, dword ptr [ebx + 044h]
        //006627be 8b01
        mov eax, dword ptr [ecx]
        //006627c0 6a01
        push 1
        //006627c2 ff5008
        call dword ptr [eax + 8]
        pass_006627c5:
        //006627c5 45
        inc ebp
        //006627c6 3b6e08
        cmp ebp, dword ptr [esi + 8]
        //006627c9 0f8ceefdffff
        jl pass_006625bd
        pass_006627cf:
        //006627cf 680000803f
        push 03f800000h
        //006627d4 8b0d80b79200
        mov ecx, dword ptr [passTransparencyName]
        mov ecx, dword ptr [ecx]
        //006627da e8c913ffff
        call passShaderReal
        //006627df 81c458010000
        add esp, 0158h
        //006627e5 5b
        pop ebx
        //006627e6 5d
        pop ebp
        //006627e7 5e
        pop esi
        //006627e8 5f
        pop edi
        //006627e9 c3
        ret
        pass_006627ea:
        //006627ea 83beb000000000
        cmp dword ptr [esi + 0b0h], 0
        //006627f1 740b
        je pass_006627fe
        //006627f3 8d7e04
        lea edi, [esi + 4]
        //006627f6 8baeb4000000
        mov ebp, dword ptr [esi + 0b4h]
        //006627fc eb68
        jmp pass_00662866
        pass_006627fe:
        //006627fe 8d7e04
        lea edi, [esi + 4]
        //00662801 8b4704
        mov eax, dword ptr [edi + 4]
        //00662804 3b86ac000000
        cmp eax, dword ptr [esi + 0ach]
        //0066280a 89442404
        mov dword ptr [esp + 4], eax
        //0066280e 7f0e
        jg pass_0066281e
        //00662810 8baeb4000000
        mov ebp, dword ptr [esi + 0b4h]
        //00662816 8986b0000000
        mov dword ptr [esi + 0b0h], eax
        //0066281c eb48
        jmp pass_00662866
        pass_0066281e:
        //0066281e 8b8eb8000000
        mov ecx, dword ptr [esi + 0b8h]
        //00662824 8d1400
        lea edx, [eax + eax]
        //00662827 894c240c
        mov dword ptr [esp + 0ch], ecx
        //0066282b 03d2
        add edx, edx
        //0066282d 8b29
        mov ebp, dword ptr [ecx]
        //0066282f 52
        push edx
        //00662830 ffb6b4000000
        push dword ptr [esi + 0b4h]
        //00662836 ff5520
        call dword ptr [ebp + 020h]
        //00662839 8be8
        mov ebp, eax
        //0066283b 8b4c240c
        mov ecx, dword ptr [esp + 0ch]
        //0066283f 8b11
        mov edx, dword ptr [ecx]
        //00662841 55
        push ebp
        //00662842 ff5208
        call dword ptr [edx + 8]
        //00662845 85ed
        test ebp, ebp
        //00662847 0f84f6020000
        je pass_00662b43
        //0066284d 8b542404
        mov edx, dword ptr [esp + 4]
        //00662851 c1e802
        shr eax, 2
        //00662854 8996b0000000
        mov dword ptr [esi + 0b0h], edx
        //0066285a 8986ac000000
        mov dword ptr [esi + 0ach], eax
        //00662860 89aeb4000000
        mov dword ptr [esi + 0b4h], ebp
        pass_00662866:
        //00662866 33d2
        xor edx, edx
        //00662868 837f0400
        cmp dword ptr [edi + 4], 0
        //0066286c 7f08
        jg pass_00662876
        //0066286e eb22
        jmp pass_00662892
        pass_00662870:
        //00662870 8baeb4000000
        mov ebp, dword ptr [esi + 0b4h]
        pass_00662876:
        //00662876 89549500
        mov dword ptr [ebp + edx*4], edx
        //0066287a 42
        inc edx
        //0066287b 3b5704
        cmp edx, dword ptr [edi + 4]
        //0066287e 7cf0
        jl pass_00662870
        //00662880 eb0a
        jmp pass_0066288c
        pass_00662882:
        //00662882 8bc7
        mov eax, edi
        //00662884 8b4048
        mov eax, dword ptr [eax + 048h]
        //00662887 e99efeffff
        jmp pass_0066272a
        pass_0066288c:
        //0066288c 8baeb4000000
        mov ebp, dword ptr [esi + 0b4h]
        pass_00662892:
        //00662892 893d504f9300
        push eax
        mov eax, dword ptr [passSortObjects]
        mov dword ptr [eax], edi
        pop eax
        //00662898 8bcd
        mov ecx, ebp
        //0066289a 8b96b0000000
        mov edx, dword ptr [esi + 0b0h]
        //006628a0 6828c26500
        push offset CompareNativeCitySceneObjects
        //006628a5 6a04
        push 4
        //006628a7 e8b42a1300
        call passSort
        //006628ac c705504f930000000000
        push eax
        mov eax, dword ptr [passSortObjects]
        mov dword ptr [eax], 0
        pop eax
        //006628b6 33ed
        xor ebp, ebp
        //006628b8 83beb000000000
        cmp dword ptr [esi + 0b0h], 0
        //006628bf 0f8e0affffff
        jle pass_006627cf
        //006628c5 897c2410
        mov dword ptr [esp + 010h], edi
        //006628c9 895c2408
        mov dword ptr [esp + 8], ebx
        //006628cd 89742414
        mov dword ptr [esp + 014h], esi
        pass_006628d1:
        //006628d1 e8facafeff
        call passAdvanceOrder
        //006628d6 8b4c2414
        mov ecx, dword ptr [esp + 014h]
        //006628da 8bb9b4000000
        mov edi, dword ptr [ecx + 0b4h]
        //006628e0 8b14af
        mov edx, dword ptr [edi + ebp*4]
        //006628e3 8b99d4000000
        mov ebx, dword ptr [ecx + 0d4h]
        //006628e9 8b0c93
        mov ecx, dword ptr [ebx + edx*4]
        //006628ec d90493
        fld dword ptr [ebx + edx*4]
        //006628ef d8542418
        fcom dword ptr [esp + 018h]
        //006628f3 dfe0
        _emit 0dfh
        _emit 0e0h
        //006628f5 9e
        sahf
        //006628f6 0f8459020000
        je pass_00662b55
        //006628fc d95c2418
        fstp dword ptr [esp + 018h]
        //00662900 51
        push ecx
        //00662901 8b0d80b79200
        mov ecx, dword ptr [passTransparencyName]
        mov ecx, dword ptr [ecx]
        //00662907 e89c12ffff
        call passShaderReal
        //0066290c 8b14af
        mov edx, dword ptr [edi + ebp*4]
        pass_0066290f:
        //0066290f d9442418
        fld dword ptr [esp + 018h]
        //00662913 d81d3c329000
        fcomp dword ptr [passConstant0090323c]
        //00662919 dfe0
        _emit 0dfh
        _emit 0e0h
        //0066291b 9e
        sahf
        //0066291c 0f83a9010000
        jae pass_00662acb
        //00662922 8d3492
        lea esi, [edx + edx*4]
        //00662925 03f6
        add esi, esi
        //00662927 03f6
        add esi, esi
        //00662929 2bf2
        sub esi, edx
        //0066292b 8d0c36
        lea ecx, [esi + esi]
        //0066292e 03c9
        add ecx, ecx
        //00662930 8b442410
        mov eax, dword ptr [esp + 010h]
        //00662934 8b5008
        mov edx, dword ptr [eax + 8]
        //00662937 03ca
        add ecx, edx
        //00662939 89542420
        mov dword ptr [esp + 020h], edx
        //0066293d 8b5c2408
        mov ebx, dword ptr [esp + 8]
        //00662941 85db
        test ebx, ebx
        //00662943 894c240c
        mov dword ptr [esp + 0ch], ecx
        //00662947 7409
        je pass_00662952
        //00662949 8d8424b0000000
        lea eax, [esp + 0b0h]
        //00662950 eb02
        jmp pass_00662954
        pass_00662952:
        //00662952 33c0
        xor eax, eax
        pass_00662954:
        //00662954 50
        push eax
        //00662955 ff3584b79200
        push eax
        mov eax, dword ptr [passProjectionExtents]
        mov eax, dword ptr [eax]
        xchg eax, dword ptr [esp]
        //0066295b 68c04e9300
        push dword ptr [passWorldVP]
        //00662960 e8f7010000
        call CheckNativeCitySceneObjectVisibility
        //00662965 0fb6c0
        movzx eax, al
        //00662968 85c0
        test eax, eax
        //0066296a 0f8458010000
        je pass_00662ac8
        //00662970 8b442420
        mov eax, dword ptr [esp + 020h]
        //00662974 8b44b048
        mov eax, dword ptr [eax + esi*4 + 048h]
        //00662978 a820
        test al, 020h
        //0066297a 0f84db000000
        je pass_00662a5b
        //00662980 8b0d4c4e9300
        mov ecx, dword ptr [passRenderGate]
        mov ecx, dword ptr [ecx]
        //00662986 85c9
        test ecx, ecx
        //00662988 0f84cd000000
        je pass_00662a5b
        //0066298e 0fb681c0000000
        movzx eax, byte ptr [ecx + 0c0h]
        //00662995 85c0
        test eax, eax
        //00662997 7408
        je pass_006629a1
        //00662999 8b14af
        mov edx, dword ptr [edi + ebp*4]
        //0066299c e92a010000
        jmp pass_00662acb
        pass_006629a1:
        //006629a1 33c0
        xor eax, eax
        //006629a3 8b542420
        mov edx, dword ptr [esp + 020h]
        //006629a7 8944241c
        mov dword ptr [esp + 01ch], eax
        //006629ab 8b04b2
        mov eax, dword ptr [edx + esi*4]
        //006629ae 83780400
        cmp dword ptr [eax + 4], 0
        //006629b2 743f
        je pass_006629f3
        //006629b4 8b4008
        mov eax, dword ptr [eax + 8]
        //006629b7 8b5008
        mov edx, dword ptr [eax + 8]
        //006629ba 8b4a0c
        mov ecx, dword ptr [edx + 0ch]
        //006629bd 8b01
        mov eax, dword ptr [ecx]
        //006629bf 8d5c2438
        lea ebx, [esp + 038h]
        //006629c3 6a02
        push 2
        //006629c5 53
        push ebx
        //006629c6 6a0c
        push 0ch
        //006629c8 6a00
        push 0
        //006629ca ff5014
        call dword ptr [eax + 014h]
        //006629cd 8b442438
        mov eax, dword ptr [esp + 038h]
        //006629d1 8b5004
        mov edx, dword ptr [eax + 4]
        //006629d4 8b5c2420
        mov ebx, dword ptr [esp + 020h]
        //006629d8 8954241c
        mov dword ptr [esp + 01ch], edx
        //006629dc 8b04b3
        mov eax, dword ptr [ebx + esi*4]
        //006629df 8b4008
        mov eax, dword ptr [eax + 8]
        //006629e2 8b4008
        mov eax, dword ptr [eax + 8]
        //006629e5 8b480c
        mov ecx, dword ptr [eax + 0ch]
        //006629e8 8b01
        mov eax, dword ptr [ecx]
        //006629ea ff5018
        call dword ptr [eax + 018h]
        //006629ed 8b0d4c4e9300
        mov ecx, dword ptr [passRenderGate]
        mov ecx, dword ptr [ecx]
        pass_006629f3:
        //006629f3 8b44241c
        mov eax, dword ptr [esp + 01ch]
        //006629f7 50
        push eax
        //006629f8 8b542410
        mov edx, dword ptr [esp + 010h]
        //006629fc 52
        push edx
        //006629fd e81e6bffff
        call BeginGameWater
        //00662a02 33d2
        xor edx, edx
        //00662a04 8b442420
        mov eax, dword ptr [esp + 020h]
        //00662a08 8b04b0
        mov eax, dword ptr [eax + esi*4]
        //00662a0b 83780400
        cmp dword ptr [eax + 4], 0
        //00662a0f 0f8621010000
        jbe pass_00662b36
        //00662a15 8d1c12
        lea ebx, [edx + edx]
        //00662a18 03db
        add ebx, ebx
        //00662a1a 03db
        add ebx, ebx
        //00662a1c 03db
        add ebx, ebx
        //00662a1e 03db
        add ebx, ebx
        //00662a20 893c24
        mov dword ptr [esp], edi
        //00662a23 8bfa
        mov edi, edx
        //00662a25 896c2404
        mov dword ptr [esp + 4], ebp
        //00662a29 8b6c2420
        mov ebp, dword ptr [esp + 020h]
        pass_00662a2d:
        //00662a2d 8b4008
        mov eax, dword ptr [eax + 8]
        //00662a30 8b0d4c4e9300
        mov ecx, dword ptr [passRenderGate]
        mov ecx, dword ptr [ecx]
        //00662a36 ff740304
        push dword ptr [ebx + eax + 4]
        //00662a3a e8d55fffff
        call BindGameWaterMaterial
        //00662a3f 83c320
        add ebx, 020h
        //00662a42 47
        inc edi
        //00662a43 8b44b500
        mov eax, dword ptr [ebp + esi*4]
        //00662a47 3b7804
        cmp edi, dword ptr [eax + 4]
        //00662a4a 72e1
        jb pass_00662a2d
        //00662a4c 8b3c24
        mov edi, dword ptr [esp]
        //00662a4f 8b6c2404
        mov ebp, dword ptr [esp + 4]
        //00662a53 8b442420
        mov eax, dword ptr [esp + 020h]
        //00662a57 8b44b048
        mov eax, dword ptr [eax + esi*4 + 048h]
        pass_00662a5b:
        //00662a5b a810
        test al, 010h
        //00662a5d 740f
        je pass_00662a6e
        //00662a5f 8b442420
        mov eax, dword ptr [esp + 020h]
        //00662a63 8b4cb044
        mov ecx, dword ptr [eax + esi*4 + 044h]
        //00662a67 8b11
        mov edx, dword ptr [ecx]
        //00662a69 6a00
        push 0
        //00662a6b ff5204
        call dword ptr [edx + 4]
        pass_00662a6e:
        //00662a6e 8b4c240c
        mov ecx, dword ptr [esp + 0ch]
        //00662a72 e885060000
        call ResetNativeCitySceneLightConstants
        //00662a77 e8e4c6feff
        call passSubmitted
        //00662a7c 8b442420
        mov eax, dword ptr [esp + 020h]
        //00662a80 8b0cb0
        mov ecx, dword ptr [eax + esi*4]
        //00662a83 e878a3feff
        call SubmitFirstGameShaderMesh
        //00662a88 8b442420
        mov eax, dword ptr [esp + 020h]
        //00662a8c 8b44b048
        mov eax, dword ptr [eax + esi*4 + 048h]
        //00662a90 a820
        test al, 020h
        //00662a92 7417
        je pass_00662aab
        //00662a94 8b0d4c4e9300
        mov ecx, dword ptr [passRenderGate]
        mov ecx, dword ptr [ecx]
        //00662a9a 85c9
        test ecx, ecx
        //00662a9c 740d
        je pass_00662aab
        //00662a9e e8356affff
        call PrepareGameWater
        //00662aa3 8b442420
        mov eax, dword ptr [esp + 020h]
        //00662aa7 8b44b048
        mov eax, dword ptr [eax + esi*4 + 048h]
        pass_00662aab:
        //00662aab a810
        test al, 010h
        //00662aad 7505
        jne pass_00662ab4
        //00662aaf 8b14af
        mov edx, dword ptr [edi + ebp*4]
        //00662ab2 eb17
        jmp pass_00662acb
        pass_00662ab4:
        //00662ab4 8b442420
        mov eax, dword ptr [esp + 020h]
        //00662ab8 8b4cb044
        mov ecx, dword ptr [eax + esi*4 + 044h]
        //00662abc 8b11
        mov edx, dword ptr [ecx]
        //00662abe 6a00
        push 0
        //00662ac0 ff5208
        call dword ptr [edx + 8]
        //00662ac3 8b14af
        mov edx, dword ptr [edi + ebp*4]
        //00662ac6 eb03
        jmp pass_00662acb
        pass_00662ac8:
        //00662ac8 8b14af
        mov edx, dword ptr [edi + ebp*4]
        pass_00662acb:
        //00662acb 8d1c92
        lea ebx, [edx + edx*4]
        //00662ace 03db
        add ebx, ebx
        //00662ad0 03db
        add ebx, ebx
        //00662ad2 2bda
        sub ebx, edx
        //00662ad4 8d3c1b
        lea edi, [ebx + ebx]
        //00662ad7 03ff
        add edi, edi
        //00662ad9 8b742410
        mov esi, dword ptr [esp + 010h]
        //00662add 8b7608
        mov esi, dword ptr [esi + 8]
        //00662ae0 03fe
        add edi, esi
        //00662ae2 8b5748
        mov edx, dword ptr [edi + 048h]
        //00662ae5 8bc2
        mov eax, edx
        //00662ae7 83e00b
        and eax, 0bh
        //00662aea 83f80b
        cmp eax, 0bh
        //00662aed 7531
        jne pass_00662b20
        //00662aef f6c210
        test dl, 010h
        //00662af2 740b
        je pass_00662aff
        //00662af4 8b4c9e44
        mov ecx, dword ptr [esi + ebx*4 + 044h]
        //00662af8 8b01
        mov eax, dword ptr [ecx]
        //00662afa 6a01
        push 1
        //00662afc ff5004
        call dword ptr [eax + 4]
        pass_00662aff:
        //00662aff 8bcf
        mov ecx, edi
        //00662b01 e8f6050000
        call ResetNativeCitySceneLightConstants
        //00662b06 8b0c9e
        mov ecx, dword ptr [esi + ebx*4]
        //00662b09 e876a5feff
        call SubmitSecondGameShaderMesh
        //00662b0e f6449e4810
        test byte ptr [esi + ebx*4 + 048h], 010h
        //00662b13 740b
        je pass_00662b20
        //00662b15 8b4c9e44
        mov ecx, dword ptr [esi + ebx*4 + 044h]
        //00662b19 8b01
        mov eax, dword ptr [ecx]
        //00662b1b 6a01
        push 1
        //00662b1d ff5008
        call dword ptr [eax + 8]
        pass_00662b20:
        //00662b20 45
        inc ebp
        //00662b21 8b442414
        mov eax, dword ptr [esp + 014h]
        //00662b25 3ba8b0000000
        cmp ebp, dword ptr [eax + 0b0h]
        //00662b2b 0f8ca0fdffff
        jl pass_006628d1
        //00662b31 e999fcffff
        jmp pass_006627cf
        pass_00662b36:
        //00662b36 8b442420
        mov eax, dword ptr [esp + 020h]
        //00662b3a 8b44b048
        mov eax, dword ptr [eax + esi*4 + 048h]
        //00662b3e e918ffffff
        jmp pass_00662a5b
        pass_00662b43:
        //00662b43 8baeb4000000
        mov ebp, dword ptr [esi + 0b4h]
        //00662b49 e918fdffff
        jmp pass_00662866
        pass_00662b4e:
        //00662b4e ddd8
        _emit 0ddh
        _emit 0d8h
        //00662b50 e991faffff
        jmp pass_006625e6
        pass_00662b55:
        //00662b55 ddd8
        _emit 0ddh
        _emit 0d8h
        //00662b57 e9b3fdffff
        jmp pass_0066290f
    }
}

__declspec(naked) void __fastcall ClipNativeCityScene(NativeCityShaderSceneMemberData*,void*,const streaming::SceneClip*) {
    __asm {
        //0066314c 55
        push ebp
        //0066314d 8bec
        mov ebp, esp
        //0066314f 83e4f8
        and esp, 0fffffff8h
        //00663152 57
        push edi
        //00663153 56
        push esi
        //00663154 53
        push ebx
        //00663155 81ec8c000000
        sub esp, 08ch
        //0066315b 894c2438
        mov dword ptr [esp + 038h], ecx
        //0066315f 8b7508
        mov esi, dword ptr [ebp + 8]
        //00663162 83b9c000000000
        cmp dword ptr [ecx + 0c0h], 0
        //00663169 0f8e8d0a0000
        jle pass_00663bfc
        //0066316f d9460c
        fld dword ptr [esi + 0ch]
        //00663172 33d2
        xor edx, edx
        //00663174 b901000000
        mov ecx, 1
        //00663179 d81d88329000
        fcomp dword ptr [passConstant00903288]
        //0066317f dfe0
        _emit 0dfh
        _emit 0e0h
        //00663181 9e
        sahf
        //00663182 7202
        jb pass_00663186
        //00663184 8bca
        mov ecx, edx
        pass_00663186:
        //00663186 0fb6c9
        movzx ecx, cl
        //00663189 85c9
        test ecx, ecx
        //0066318b 0f856b0a0000
        jne pass_00663bfc
        //00663191 833d88b7920000
        push eax
        mov eax, dword ptr [passClipClock]
        cmp dword ptr [eax], 0
        pop eax
        //00663198 0f8cda0a0000
        jl pass_00663c78
        pass_0066319e:
        //0066319e e8990b1300
        call passClock
        //006631a3 2b0588b79200
        push ecx
        mov ecx, dword ptr [passClipClock]
        sub eax, dword ptr [ecx]
        pop ecx
        //006631a9 89442430
        mov dword ptr [esp + 030h], eax
        //006631ad db442430
        fild dword ptr [esp + 030h]
        //006631b1 d80d8c329000
        fmul dword ptr [passConstant0090328c]
        //006631b7 d80d90329000
        fmul dword ptr [passConstant00903290]
        //006631bd d95c244c
        fstp dword ptr [esp + 04ch]
        //006631c1 e8760b1300
        call passClock
        //006631c6 a388b79200
        push ecx
        mov ecx, dword ptr [passClipClock]
        mov dword ptr [ecx], eax
        pop ecx
        //006631cb 33c9
        xor ecx, ecx
        //006631cd d90588329000
        fld dword ptr [passConstant00903288]
        //006631d3 d944244c
        fld dword ptr [esp + 04ch]
        //006631d7 d8d9
        _emit 0d8h
        _emit 0d9h
        //006631d9 dfe0
        _emit 0dfh
        _emit 0e0h
        //006631db 9e
        sahf
        //006631dc 7711
        ja pass_006631ef
        //006631de ddd8
        _emit 0ddh
        _emit 0d8h
        //006631e0 81c48c000000
        add esp, 08ch
        //006631e6 5b
        pop ebx
        //006631e7 5e
        pop esi
        //006631e8 5f
        pop edi
        //006631e9 8be5
        mov esp, ebp
        //006631eb 5d
        pop ebp
        //006631ec c20400
        ret 4
        pass_006631ef:
        //006631ef ba0000803f
        mov edx, 03f800000h
        //006631f4 89542424
        mov dword ptr [esp + 024h], edx
        //006631f8 894c2428
        mov dword ptr [esp + 028h], ecx
        //006631fc 894c242c
        mov dword ptr [esp + 02ch], ecx
        //00663200 d905fc999700
        push eax
        mov eax, dword ptr [passCameraInverse]
        fld dword ptr [eax]
        pop eax
        //00663206 d84c2424
        fmul dword ptr [esp + 024h]
        //0066320a d905089a9700
        push eax
        mov eax, dword ptr [passCameraInverse]
        fld dword ptr [eax + 12]
        pop eax
        //00663210 d84c2428
        fmul dword ptr [esp + 028h]
        //00663214 dec1
        _emit 0deh
        _emit 0c1h
        //00663216 d905149a9700
        push eax
        mov eax, dword ptr [passCameraInverse]
        fld dword ptr [eax + 24]
        pop eax
        //0066321c d84c242c
        fmul dword ptr [esp + 02ch]
        //00663220 dec1
        _emit 0deh
        _emit 0c1h
        //00663222 d954245c
        fst dword ptr [esp + 05ch]
        //00663226 d954240c
        fst dword ptr [esp + 0ch]
        //0066322a d905009a9700
        push eax
        mov eax, dword ptr [passCameraInverse]
        fld dword ptr [eax + 4]
        pop eax
        //00663230 d9c9
        _emit 0d9h
        _emit 0c9h
        //00663232 d8c8
        _emit 0d8h
        _emit 0c8h
        //00663234 d9c9
        _emit 0d9h
        _emit 0c9h
        //00663236 d84c2424
        fmul dword ptr [esp + 024h]
        //0066323a d9050c9a9700
        push eax
        mov eax, dword ptr [passCameraInverse]
        fld dword ptr [eax + 16]
        pop eax
        //00663240 d84c2428
        fmul dword ptr [esp + 028h]
        //00663244 dec1
        _emit 0deh
        _emit 0c1h
        //00663246 d905189a9700
        push eax
        mov eax, dword ptr [passCameraInverse]
        fld dword ptr [eax + 28]
        pop eax
        //0066324c d84c242c
        fmul dword ptr [esp + 02ch]
        //00663250 dec1
        _emit 0deh
        _emit 0c1h
        //00663252 d9c0
        _emit 0d9h
        _emit 0c0h
        //00663254 d8c8
        _emit 0d8h
        _emit 0c8h
        //00663256 d9c9
        _emit 0d9h
        _emit 0c9h
        //00663258 d9542410
        fst dword ptr [esp + 010h]
        //0066325c d9c9
        _emit 0d9h
        _emit 0c9h
        //0066325e dec2
        _emit 0deh
        _emit 0c2h
        //00663260 d905049a9700
        push eax
        mov eax, dword ptr [passCameraInverse]
        fld dword ptr [eax + 8]
        pop eax
        //00663266 d84c2424
        fmul dword ptr [esp + 024h]
        //0066326a d905109a9700
        push eax
        mov eax, dword ptr [passCameraInverse]
        fld dword ptr [eax + 20]
        pop eax
        //00663270 d84c2428
        fmul dword ptr [esp + 028h]
        //00663274 dec1
        _emit 0deh
        _emit 0c1h
        //00663276 d9051c9a9700
        push eax
        mov eax, dword ptr [passCameraInverse]
        fld dword ptr [eax + 32]
        pop eax
        //0066327c d84c242c
        fmul dword ptr [esp + 02ch]
        //00663280 dec1
        _emit 0deh
        _emit 0c1h
        //00663282 d9542450
        fst dword ptr [esp + 050h]
        //00663286 d9542414
        fst dword ptr [esp + 014h]
        //0066328a d8c8
        _emit 0d8h
        _emit 0c8h
        //0066328c dec2
        _emit 0deh
        _emit 0c2h
        //0066328e d9c9
        _emit 0d9h
        _emit 0c9h
        //00663290 d9fa
        _emit 0d9h
        _emit 0fah
        //00663292 d8d2
        _emit 0d8h
        _emit 0d2h
        //00663294 dfe0
        _emit 0dfh
        _emit 0e0h
        //00663296 9e
        sahf
        //00663297 0f84b8090000
        je pass_00663c55
        //0066329d d944245c
        fld dword ptr [esp + 05ch]
        //006632a1 d8f1
        _emit 0d8h
        _emit 0f1h
        //006632a3 d9c9
        _emit 0d9h
        _emit 0c9h
        //006632a5 dcfa
        _emit 0dch
        _emit 0fah
        //006632a7 d9c9
        _emit 0d9h
        _emit 0c9h
        //006632a9 d95c245c
        fstp dword ptr [esp + 05ch]
        //006632ad d9442450
        fld dword ptr [esp + 050h]
        //006632b1 def1
        _emit 0deh
        _emit 0f1h
        //006632b3 d95c2450
        fstp dword ptr [esp + 050h]
        pass_006632b7:
        //006632b7 d9460c
        fld dword ptr [esi + 0ch]
        //006632ba dcc9
        _emit 0dch
        _emit 0c9h
        //006632bc d944245c
        fld dword ptr [esp + 05ch]
        //006632c0 d8c9
        _emit 0d8h
        _emit 0c9h
        //006632c2 d95c245c
        fstp dword ptr [esp + 05ch]
        //006632c6 d9442450
        fld dword ptr [esp + 050h]
        //006632ca dec9
        _emit 0deh
        _emit 0c9h
        //006632cc d95c2450
        fstp dword ptr [esp + 050h]
        //006632d0 894c2418
        mov dword ptr [esp + 018h], ecx
        //006632d4 8954241c
        mov dword ptr [esp + 01ch], edx
        //006632d8 894c2420
        mov dword ptr [esp + 020h], ecx
        //006632dc d905fc999700
        push eax
        mov eax, dword ptr [passCameraInverse]
        fld dword ptr [eax]
        pop eax
        //006632e2 d84c2418
        fmul dword ptr [esp + 018h]
        //006632e6 d905089a9700
        push eax
        mov eax, dword ptr [passCameraInverse]
        fld dword ptr [eax + 12]
        pop eax
        //006632ec d84c241c
        fmul dword ptr [esp + 01ch]
        //006632f0 dec1
        _emit 0deh
        _emit 0c1h
        //006632f2 d905149a9700
        push eax
        mov eax, dword ptr [passCameraInverse]
        fld dword ptr [eax + 24]
        pop eax
        //006632f8 d84c2420
        fmul dword ptr [esp + 020h]
        //006632fc dec1
        _emit 0deh
        _emit 0c1h
        //006632fe d9542454
        fst dword ptr [esp + 054h]
        //00663302 d91424
        fst dword ptr [esp]
        //00663305 d8c8
        _emit 0d8h
        _emit 0c8h
        //00663307 d905009a9700
        push eax
        mov eax, dword ptr [passCameraInverse]
        fld dword ptr [eax + 4]
        pop eax
        //0066330d d84c2418
        fmul dword ptr [esp + 018h]
        //00663311 d9050c9a9700
        push eax
        mov eax, dword ptr [passCameraInverse]
        fld dword ptr [eax + 16]
        pop eax
        //00663317 d84c241c
        fmul dword ptr [esp + 01ch]
        //0066331b dec1
        _emit 0deh
        _emit 0c1h
        //0066331d d905189a9700
        push eax
        mov eax, dword ptr [passCameraInverse]
        fld dword ptr [eax + 28]
        pop eax
        //00663323 d84c2420
        fmul dword ptr [esp + 020h]
        //00663327 dec1
        _emit 0deh
        _emit 0c1h
        //00663329 d9542404
        fst dword ptr [esp + 4]
        //0066332d d905049a9700
        push eax
        mov eax, dword ptr [passCameraInverse]
        fld dword ptr [eax + 8]
        pop eax
        //00663333 d84c2418
        fmul dword ptr [esp + 018h]
        //00663337 d905109a9700
        push eax
        mov eax, dword ptr [passCameraInverse]
        fld dword ptr [eax + 20]
        pop eax
        //0066333d d84c241c
        fmul dword ptr [esp + 01ch]
        //00663341 dec1
        _emit 0deh
        _emit 0c1h
        //00663343 d9051c9a9700
        push eax
        mov eax, dword ptr [passCameraInverse]
        fld dword ptr [eax + 32]
        pop eax
        //00663349 d84c2420
        fmul dword ptr [esp + 020h]
        //0066334d dec1
        _emit 0deh
        _emit 0c1h
        //0066334f d9c1
        _emit 0d9h
        _emit 0c1h
        //00663351 d8c8
        _emit 0d8h
        _emit 0c8h
        //00663353 d9c9
        _emit 0d9h
        _emit 0c9h
        //00663355 d9542458
        fst dword ptr [esp + 058h]
        //00663359 d9c9
        _emit 0d9h
        _emit 0c9h
        //0066335b dec3
        _emit 0deh
        _emit 0c3h
        //0066335d d9542408
        fst dword ptr [esp + 8]
        //00663361 d8c8
        _emit 0d8h
        _emit 0c8h
        //00663363 dec2
        _emit 0deh
        _emit 0c2h
        //00663365 d9c9
        _emit 0d9h
        _emit 0c9h
        //00663367 d9fa
        _emit 0d9h
        _emit 0fah
        //00663369 d8d3
        _emit 0d8h
        _emit 0d3h
        //0066336b dfe0
        _emit 0dfh
        _emit 0e0h
        //0066336d 9e
        sahf
        //0066336e 0f84be080000
        je pass_00663c32
        //00663374 d9442454
        fld dword ptr [esp + 054h]
        //00663378 d8f1
        _emit 0d8h
        _emit 0f1h
        //0066337a d9c9
        _emit 0d9h
        _emit 0c9h
        //0066337c dcfa
        _emit 0dch
        _emit 0fah
        //0066337e d9c9
        _emit 0d9h
        _emit 0c9h
        //00663380 d95c2454
        fstp dword ptr [esp + 054h]
        //00663384 d9442458
        fld dword ptr [esp + 058h]
        //00663388 def1
        _emit 0deh
        _emit 0f1h
        //0066338a d95c2458
        fstp dword ptr [esp + 058h]
        pass_0066338e:
        //0066338e d9460c
        fld dword ptr [esi + 0ch]
        //00663391 dcc9
        _emit 0dch
        _emit 0c9h
        //00663393 d9542444
        fst dword ptr [esp + 044h]
        //00663397 d9442454
        fld dword ptr [esp + 054h]
        //0066339b d8c9
        _emit 0d8h
        _emit 0c9h
        //0066339d d95c2454
        fstp dword ptr [esp + 054h]
        //006633a1 d9442458
        fld dword ptr [esp + 058h]
        //006633a5 dec9
        _emit 0deh
        _emit 0c9h
        //006633a7 d95c2458
        fstp dword ptr [esp + 058h]
        //006633ab d905c0999700
        push eax
        mov eax, dword ptr [passCameraPosition]
        fld dword ptr [eax]
        pop eax
        //006633b1 d954243c
        fst dword ptr [esp + 03ch]
        //006633b5 d906
        fld dword ptr [esi]
        //006633b7 d954246c
        fst dword ptr [esp + 06ch]
        //006633bb dee1
        _emit 0deh
        _emit 0e1h
        //006633bd d905c4999700
        push eax
        mov eax, dword ptr [passCameraPosition]
        fld dword ptr [eax + 4]
        pop eax
        //006633c3 d9542440
        fst dword ptr [esp + 040h]
        //006633c7 d94604
        fld dword ptr [esi + 4]
        //006633ca d9542468
        fst dword ptr [esp + 068h]
        //006633ce dee1
        _emit 0deh
        _emit 0e1h
        //006633d0 d9c0
        _emit 0d9h
        _emit 0c0h
        //006633d2 d905c8999700
        push eax
        mov eax, dword ptr [passCameraPosition]
        fld dword ptr [eax + 8]
        pop eax
        //006633d8 d9c9
        _emit 0d9h
        _emit 0c9h
        //006633da d8c8
        _emit 0d8h
        _emit 0c8h
        //006633dc d9c9
        _emit 0d9h
        _emit 0c9h
        //006633de d9542460
        fst dword ptr [esp + 060h]
        //006633e2 d94608
        fld dword ptr [esi + 8]
        //006633e5 d9542464
        fst dword ptr [esp + 064h]
        //006633e9 dee1
        _emit 0deh
        _emit 0e1h
        //006633eb d9c3
        _emit 0d9h
        _emit 0c3h
        //006633ed d8c8
        _emit 0d8h
        _emit 0c8h
        //006633ef dec2
        _emit 0deh
        _emit 0c2h
        //006633f1 d9c0
        _emit 0d9h
        _emit 0c0h
        //006633f3 d8c8
        _emit 0d8h
        _emit 0c8h
        //006633f5 dec2
        _emit 0deh
        _emit 0c2h
        //006633f7 d9c9
        _emit 0d9h
        _emit 0c9h
        //006633f9 d9fa
        _emit 0d9h
        _emit 0fah
        //006633fb d8d6
        _emit 0d8h
        _emit 0d6h
        //006633fd dfe0
        _emit 0dfh
        _emit 0e0h
        //006633ff 9e
        sahf
        //00663400 d95c2448
        fstp dword ptr [esp + 048h]
        //00663404 0f840b080000
        je pass_00663c15
        //0066340a d9442448
        fld dword ptr [esp + 048h]
        //0066340e dcfb
        _emit 0dch
        _emit 0fbh
        //00663410 dcfa
        _emit 0dch
        _emit 0fah
        //00663412 def9
        _emit 0deh
        _emit 0f9h
        pass_00663414:
        //00663414 dddd
        _emit 0ddh
        _emit 0ddh
        //00663416 33c0
        xor eax, eax
        //00663418 8b542438
        mov edx, dword ptr [esp + 038h]
        //0066341c d9442444
        fld dword ptr [esp + 044h]
        //00663420 dcca
        _emit 0dch
        _emit 0cah
        //00663422 dcc9
        _emit 0dch
        _emit 0c9h
        //00663424 decd
        _emit 0deh
        _emit 0cdh
        //00663426 d944246c
        fld dword ptr [esp + 06ch]
        //0066342a dee2
        _emit 0deh
        _emit 0e2h
        //0066342c d9c3
        _emit 0d9h
        _emit 0c3h
        //0066342e d9442468
        fld dword ptr [esp + 068h]
        //00663432 dee2
        _emit 0deh
        _emit 0e2h
        //00663434 d8e9
        _emit 0d8h
        _emit 0e9h
        //00663436 d9c9
        _emit 0d9h
        _emit 0c9h
        //00663438 d95c2468
        fstp dword ptr [esp + 068h]
        //0066343c d9442464
        fld dword ptr [esp + 064h]
        //00663440 dee5
        _emit 0deh
        _emit 0e5h
        //00663442 d9cc
        _emit 0d9h
        _emit 0cch
        //00663444 d9542464
        fst dword ptr [esp + 064h]
        //00663448 d944245c
        fld dword ptr [esp + 05ch]
        //0066344c d9c0
        _emit 0d9h
        _emit 0c0h
        //0066344e d8eb
        _emit 0d8h
        _emit 0ebh
        //00663450 d9ce
        _emit 0d9h
        _emit 0ceh
        //00663452 d9542448
        fst dword ptr [esp + 048h]
        //00663456 d9cb
        _emit 0d9h
        _emit 0cbh
        //00663458 dec1
        _emit 0deh
        _emit 0c1h
        //0066345a d9442450
        fld dword ptr [esp + 050h]
        //0066345e deea
        _emit 0deh
        _emit 0eah
        //00663460 d9c9
        _emit 0d9h
        _emit 0c9h
        //00663462 d9542444
        fst dword ptr [esp + 044h]
        //00663466 d9442454
        fld dword ptr [esp + 054h]
        //0066346a d8ee
        _emit 0d8h
        _emit 0eeh
        //0066346c d95c2474
        fstp dword ptr [esp + 074h]
        //00663470 d9c3
        _emit 0d9h
        _emit 0c3h
        //00663472 deeb
        _emit 0deh
        _emit 0ebh
        //00663474 d9ca
        _emit 0d9h
        _emit 0cah
        //00663476 d95c2478
        fstp dword ptr [esp + 078h]
        //0066347a d9442458
        fld dword ptr [esp + 058h]
        //0066347e d9c0
        _emit 0d9h
        _emit 0c0h
        //00663480 deeb
        _emit 0deh
        _emit 0ebh
        //00663482 d9ca
        _emit 0d9h
        _emit 0cah
        //00663484 d95c247c
        fstp dword ptr [esp + 07ch]
        //00663488 d9cb
        _emit 0d9h
        _emit 0cbh
        //0066348a d8442468
        fadd dword ptr [esp + 068h]
        //0066348e d9442450
        fld dword ptr [esp + 050h]
        //00663492 d8442464
        fadd dword ptr [esp + 064h]
        //00663496 d9442454
        fld dword ptr [esp + 054h]
        //0066349a d9c0
        _emit 0d9h
        _emit 0c0h
        //0066349c d8ee
        _emit 0d8h
        _emit 0eeh
        //0066349e d95c2468
        fstp dword ptr [esp + 068h]
        //006634a2 d9c4
        _emit 0d9h
        _emit 0c4h
        //006634a4 d8eb
        _emit 0d8h
        _emit 0ebh
        //006634a6 d95c2464
        fstp dword ptr [esp + 064h]
        //006634aa d9c3
        _emit 0d9h
        _emit 0c3h
        //006634ac d8ea
        _emit 0d8h
        _emit 0eah
        //006634ae d9942480000000
        fst dword ptr [esp + 080h]
        //006634b5 d9c9
        _emit 0d9h
        _emit 0c9h
        //006634b7 dcc6
        _emit 0dch
        _emit 0c6h
        //006634b9 d9cb
        _emit 0d9h
        _emit 0cbh
        //006634bb d8c5
        _emit 0d8h
        _emit 0c5h
        //006634bd d9ce
        _emit 0d9h
        _emit 0ceh
        //006634bf d95c245c
        fstp dword ptr [esp + 05ch]
        //006634c3 d9c9
        _emit 0d9h
        _emit 0c9h
        //006634c5 d8c3
        _emit 0d8h
        _emit 0c3h
        //006634c7 d9ce
        _emit 0d9h
        _emit 0ceh
        //006634c9 dec2
        _emit 0deh
        _emit 0c2h
        //006634cb d9cc
        _emit 0d9h
        _emit 0cch
        //006634cd d99c2484000000
        fstp dword ptr [esp + 084h]
        //006634d4 d9cc
        _emit 0d9h
        _emit 0cch
        //006634d6 d95c2450
        fstp dword ptr [esp + 050h]
        //006634da d9cb
        _emit 0d9h
        _emit 0cbh
        //006634dc d95c2454
        fstp dword ptr [esp + 054h]
        //006634e0 d8442448
        fadd dword ptr [esp + 048h]
        //006634e4 d99c2488000000
        fstp dword ptr [esp + 088h]
        //006634eb d9c9
        _emit 0d9h
        _emit 0c9h
        //006634ed d8442444
        fadd dword ptr [esp + 044h]
        //006634f1 d95c2458
        fstp dword ptr [esp + 058h]
        //006634f5 d944243c
        fld dword ptr [esp + 03ch]
        //006634f9 d9c0
        _emit 0d9h
        _emit 0c0h
        //006634fb d86c2474
        fsubr dword ptr [esp + 074h]
        //006634ff d9442440
        fld dword ptr [esp + 040h]
        //00663503 d9c0
        _emit 0d9h
        _emit 0c0h
        //00663505 d86c2478
        fsubr dword ptr [esp + 078h]
        //00663509 d9c0
        _emit 0d9h
        _emit 0c0h
        //0066350b d9442460
        fld dword ptr [esp + 060h]
        //0066350f d9c0
        _emit 0d9h
        _emit 0c0h
        //00663511 d9cf
        _emit 0d9h
        _emit 0cfh
        //00663513 dee1
        _emit 0deh
        _emit 0e1h
        //00663515 d9ce
        _emit 0d9h
        _emit 0ceh
        //00663517 d86c247c
        fsubr dword ptr [esp + 07ch]
        //0066351b d9c0
        _emit 0d9h
        _emit 0c0h
        //0066351d d9ca
        _emit 0d9h
        _emit 0cah
        //0066351f d8cf
        _emit 0d8h
        _emit 0cfh
        //00663521 d9ce
        _emit 0d9h
        _emit 0ceh
        //00663523 d86c2468
        fsubr dword ptr [esp + 068h]
        //00663527 dcc9
        _emit 0dch
        _emit 0c9h
        //00663529 d9cd
        _emit 0d9h
        _emit 0cdh
        //0066352b dccf
        _emit 0dch
        _emit 0cfh
        //0066352d d9cc
        _emit 0d9h
        _emit 0cch
        //0066352f d86c2464
        fsubr dword ptr [esp + 064h]
        //00663533 dcca
        _emit 0dch
        _emit 0cah
        //00663535 d9ca
        _emit 0d9h
        _emit 0cah
        //00663537 deee
        _emit 0deh
        _emit 0eeh
        //00663539 dee6
        _emit 0deh
        _emit 0e6h
        //0066353b d9cb
        _emit 0d9h
        _emit 0cbh
        //0066353d dec9
        _emit 0deh
        _emit 0c9h
        //0066353f d9ca
        _emit 0d9h
        _emit 0cah
        //00663541 dec9
        _emit 0deh
        _emit 0c9h
        //00663543 dee1
        _emit 0deh
        _emit 0e1h
        //00663545 d9c9
        _emit 0d9h
        _emit 0c9h
        //00663547 d915004f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fst dword ptr [eax]
        pop eax
        //0066354d d9ca
        _emit 0d9h
        _emit 0cah
        //0066354f d915044f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fst dword ptr [eax + 4]
        pop eax
        //00663555 d9c9
        _emit 0d9h
        _emit 0c9h
        //00663557 d915084f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fst dword ptr [eax + 8]
        pop eax
        //0066355d d905c0999700
        push eax
        mov eax, dword ptr [passCameraPosition]
        fld dword ptr [eax]
        pop eax
        //00663563 dccb
        _emit 0dch
        _emit 0cbh
        //00663565 d9c0
        _emit 0d9h
        _emit 0c0h
        //00663567 d905c4999700
        push eax
        mov eax, dword ptr [passCameraPosition]
        fld dword ptr [eax + 4]
        pop eax
        //0066356d dccc
        _emit 0dch
        _emit 0cch
        //0066356f d9cc
        _emit 0d9h
        _emit 0cch
        //00663571 dec5
        _emit 0deh
        _emit 0c5h
        //00663573 d905c8999700
        push eax
        mov eax, dword ptr [passCameraPosition]
        fld dword ptr [eax + 8]
        pop eax
        //00663579 dccb
        _emit 0dch
        _emit 0cbh
        //0066357b d9cb
        _emit 0d9h
        _emit 0cbh
        //0066357d dec5
        _emit 0deh
        _emit 0c5h
        //0066357f d9cc
        _emit 0d9h
        _emit 0cch
        //00663581 d9e0
        _emit 0d9h
        _emit 0e0h
        //00663583 d9c3
        _emit 0d9h
        _emit 0c3h
        //00663585 d9c3
        _emit 0d9h
        _emit 0c3h
        //00663587 d9ca
        _emit 0d9h
        _emit 0cah
        //00663589 d91d0c4f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fstp dword ptr [eax + 12]
        pop eax
        //0066358f d9cd
        _emit 0d9h
        _emit 0cdh
        //00663591 d86c2468
        fsubr dword ptr [esp + 068h]
        //00663595 d9cd
        _emit 0d9h
        _emit 0cdh
        //00663597 d86c2464
        fsubr dword ptr [esp + 064h]
        //0066359b d9c0
        _emit 0d9h
        _emit 0c0h
        //0066359d d9ca
        _emit 0d9h
        _emit 0cah
        //0066359f d8ac2480000000
        fsubr dword ptr [esp + 080h]
        //006635a6 d9c0
        _emit 0d9h
        _emit 0c0h
        //006635a8 d9cc
        _emit 0d9h
        _emit 0cch
        //006635aa d86c245c
        fsubr dword ptr [esp + 05ch]
        //006635ae dcc9
        _emit 0dch
        _emit 0c9h
        //006635b0 deca
        _emit 0deh
        _emit 0cah
        //006635b2 d9cd
        _emit 0d9h
        _emit 0cdh
        //006635b4 d8ac2484000000
        fsubr dword ptr [esp + 084h]
        //006635bb dccb
        _emit 0dch
        _emit 0cbh
        //006635bd d9cc
        _emit 0d9h
        _emit 0cch
        //006635bf d86c2450
        fsubr dword ptr [esp + 050h]
        //006635c3 dcca
        _emit 0dch
        _emit 0cah
        //006635c5 d9cb
        _emit 0d9h
        _emit 0cbh
        //006635c7 deea
        _emit 0deh
        _emit 0eah
        //006635c9 d9ca
        _emit 0d9h
        _emit 0cah
        //006635cb d8cd
        _emit 0d8h
        _emit 0cdh
        //006635cd deec
        _emit 0deh
        _emit 0ech
        //006635cf d9ca
        _emit 0d9h
        _emit 0cah
        //006635d1 decc
        _emit 0deh
        _emit 0cch
        //006635d3 deeb
        _emit 0deh
        _emit 0ebh
        //006635d5 d915104f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fst dword ptr [eax + 16]
        pop eax
        //006635db d9c9
        _emit 0d9h
        _emit 0c9h
        //006635dd d915144f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fst dword ptr [eax + 20]
        pop eax
        //006635e3 d9ca
        _emit 0d9h
        _emit 0cah
        //006635e5 d915184f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fst dword ptr [eax + 24]
        pop eax
        //006635eb d905c0999700
        push eax
        mov eax, dword ptr [passCameraPosition]
        fld dword ptr [eax]
        pop eax
        //006635f1 dcca
        _emit 0dch
        _emit 0cah
        //006635f3 d905c4999700
        push eax
        mov eax, dword ptr [passCameraPosition]
        fld dword ptr [eax + 4]
        pop eax
        //006635f9 dccc
        _emit 0dch
        _emit 0cch
        //006635fb d9cc
        _emit 0d9h
        _emit 0cch
        //006635fd dec3
        _emit 0deh
        _emit 0c3h
        //006635ff d905c8999700
        push eax
        mov eax, dword ptr [passCameraPosition]
        fld dword ptr [eax + 8]
        pop eax
        //00663605 dcca
        _emit 0dch
        _emit 0cah
        //00663607 d9ca
        _emit 0d9h
        _emit 0cah
        //00663609 dec3
        _emit 0deh
        _emit 0c3h
        //0066360b d9ca
        _emit 0d9h
        _emit 0cah
        //0066360d d9e0
        _emit 0d9h
        _emit 0e0h
        //0066360f d91d1c4f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fstp dword ptr [eax + 28]
        pop eax
        //00663615 d944245c
        fld dword ptr [esp + 05ch]
        //00663619 d8e2
        _emit 0d8h
        _emit 0e2h
        //0066361b d9842484000000
        fld dword ptr [esp + 084h]
        //00663622 d8e4
        _emit 0d8h
        _emit 0e4h
        //00663624 d9c0
        _emit 0d9h
        _emit 0c0h
        //00663626 d9442450
        fld dword ptr [esp + 050h]
        //0066362a d8e4
        _emit 0d8h
        _emit 0e4h
        //0066362c d9c0
        _emit 0d9h
        _emit 0c0h
        //0066362e d9ce
        _emit 0d9h
        _emit 0ceh
        //00663630 d86c2454
        fsubr dword ptr [esp + 054h]
        //00663634 dcc9
        _emit 0dch
        _emit 0c9h
        //00663636 decb
        _emit 0deh
        _emit 0cbh
        //00663638 d9ce
        _emit 0d9h
        _emit 0ceh
        //0066363a d8ac2488000000
        fsubr dword ptr [esp + 088h]
        //00663641 dccd
        _emit 0dch
        _emit 0cdh
        //00663643 d9cc
        _emit 0d9h
        _emit 0cch
        //00663645 d86c2458
        fsubr dword ptr [esp + 058h]
        //00663649 dcc9
        _emit 0dch
        _emit 0c9h
        //0066364b d9cd
        _emit 0d9h
        _emit 0cdh
        //0066364d dee9
        _emit 0deh
        _emit 0e9h
        //0066364f d9542448
        fst dword ptr [esp + 048h]
        //00663653 d9ca
        _emit 0d9h
        _emit 0cah
        //00663655 dccc
        _emit 0dch
        _emit 0cch
        //00663657 d9cc
        _emit 0d9h
        _emit 0cch
        //00663659 deed
        _emit 0deh
        _emit 0edh
        //0066365b d9cc
        _emit 0d9h
        _emit 0cch
        //0066365d d9542450
        fst dword ptr [esp + 050h]
        //00663661 d9ca
        _emit 0d9h
        _emit 0cah
        //00663663 decb
        _emit 0deh
        _emit 0cbh
        //00663665 d9cb
        _emit 0d9h
        _emit 0cbh
        //00663667 deea
        _emit 0deh
        _emit 0eah
        //00663669 d9c9
        _emit 0d9h
        _emit 0c9h
        //0066366b d954245c
        fst dword ptr [esp + 05ch]
        //0066366f d9ca
        _emit 0d9h
        _emit 0cah
        //00663671 d915204f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fst dword ptr [eax + 32]
        pop eax
        //00663677 d9c9
        _emit 0d9h
        _emit 0c9h
        //00663679 d915244f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fst dword ptr [eax + 36]
        pop eax
        //0066367f d9ca
        _emit 0d9h
        _emit 0cah
        //00663681 d915284f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fst dword ptr [eax + 40]
        pop eax
        //00663687 d905c0999700
        push eax
        mov eax, dword ptr [passCameraPosition]
        fld dword ptr [eax]
        pop eax
        //0066368d d9c0
        _emit 0d9h
        _emit 0c0h
        //0066368f decb
        _emit 0deh
        _emit 0cbh
        //00663691 d905c4999700
        push eax
        mov eax, dword ptr [passCameraPosition]
        fld dword ptr [eax + 4]
        pop eax
        //00663697 d9c0
        _emit 0d9h
        _emit 0c0h
        //00663699 decd
        _emit 0deh
        _emit 0cdh
        //0066369b d905c8999700
        push eax
        mov eax, dword ptr [passCameraPosition]
        fld dword ptr [eax + 8]
        pop eax
        //006636a1 d9cd
        _emit 0d9h
        _emit 0cdh
        //006636a3 dec4
        _emit 0deh
        _emit 0c4h
        //006636a5 d9c4
        _emit 0d9h
        _emit 0c4h
        //006636a7 decb
        _emit 0deh
        _emit 0cbh
        //006636a9 d9ca
        _emit 0d9h
        _emit 0cah
        //006636ab dec3
        _emit 0deh
        _emit 0c3h
        //006636ad d9ca
        _emit 0d9h
        _emit 0cah
        //006636af d9e0
        _emit 0d9h
        _emit 0e0h
        //006636b1 d9942484000000
        fst dword ptr [esp + 084h]
        //006636b8 d9c2
        _emit 0d9h
        _emit 0c2h
        //006636ba d9c4
        _emit 0d9h
        _emit 0c4h
        //006636bc d9ca
        _emit 0d9h
        _emit 0cah
        //006636be d91d2c4f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fstp dword ptr [eax + 44]
        pop eax
        //006636c4 d9c2
        _emit 0d9h
        _emit 0c2h
        //006636c6 d9c9
        _emit 0d9h
        _emit 0c9h
        //006636c8 d86c2454
        fsubr dword ptr [esp + 054h]
        //006636cc d9c9
        _emit 0d9h
        _emit 0c9h
        //006636ce d8ac2488000000
        fsubr dword ptr [esp + 088h]
        //006636d5 d9ca
        _emit 0d9h
        _emit 0cah
        //006636d7 d86c2458
        fsubr dword ptr [esp + 058h]
        //006636db d9c0
        _emit 0d9h
        _emit 0c0h
        //006636dd d9c3
        _emit 0d9h
        _emit 0c3h
        //006636df d9ce
        _emit 0d9h
        _emit 0ceh
        //006636e1 d86c2474
        fsubr dword ptr [esp + 074h]
        //006636e5 dcca
        _emit 0dch
        _emit 0cah
        //006636e7 decc
        _emit 0deh
        _emit 0cch
        //006636e9 d9cc
        _emit 0d9h
        _emit 0cch
        //006636eb d86c2478
        fsubr dword ptr [esp + 078h]
        //006636ef dccc
        _emit 0dch
        _emit 0cch
        //006636f1 d9ce
        _emit 0d9h
        _emit 0ceh
        //006636f3 d86c247c
        fsubr dword ptr [esp + 07ch]
        //006636f7 dccd
        _emit 0dch
        _emit 0cdh
        //006636f9 d9cc
        _emit 0d9h
        _emit 0cch
        //006636fb deed
        _emit 0deh
        _emit 0edh
        //006636fd d9cc
        _emit 0d9h
        _emit 0cch
        //006636ff d954243c
        fst dword ptr [esp + 03ch]
        //00663703 d9c9
        _emit 0d9h
        _emit 0c9h
        //00663705 dccb
        _emit 0dch
        _emit 0cbh
        //00663707 d9cb
        _emit 0d9h
        _emit 0cbh
        //00663709 deec
        _emit 0deh
        _emit 0ech
        //0066370b d9cb
        _emit 0d9h
        _emit 0cbh
        //0066370d d9542444
        fst dword ptr [esp + 044h]
        //00663711 d9cc
        _emit 0d9h
        _emit 0cch
        //00663713 deca
        _emit 0deh
        _emit 0cah
        //00663715 dee9
        _emit 0deh
        _emit 0e9h
        //00663717 d9542440
        fst dword ptr [esp + 040h]
        //0066371b d9c9
        _emit 0d9h
        _emit 0c9h
        //0066371d d915304f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fst dword ptr [eax + 48]
        pop eax
        //00663723 d9ca
        _emit 0d9h
        _emit 0cah
        //00663725 d915344f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fst dword ptr [eax + 52]
        pop eax
        //0066372b d9c9
        _emit 0d9h
        _emit 0c9h
        //0066372d d915384f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fst dword ptr [eax + 56]
        pop eax
        //00663733 d9ca
        _emit 0d9h
        _emit 0cah
        //00663735 d80dc0999700
        push eax
        mov eax, dword ptr [passCameraPosition]
        fmul dword ptr [eax]
        pop eax
        //0066373b d9c9
        _emit 0d9h
        _emit 0c9h
        //0066373d d80dc4999700
        push eax
        mov eax, dword ptr [passCameraPosition]
        fmul dword ptr [eax + 4]
        pop eax
        //00663743 dec1
        _emit 0deh
        _emit 0c1h
        //00663745 d9c9
        _emit 0d9h
        _emit 0c9h
        //00663747 d80dc8999700
        push eax
        mov eax, dword ptr [passCameraPosition]
        fmul dword ptr [eax + 8]
        pop eax
        //0066374d dec1
        _emit 0deh
        _emit 0c1h
        //0066374f d9e0
        _emit 0d9h
        _emit 0e0h
        //00663751 d9542460
        fst dword ptr [esp + 060h]
        //00663755 d91d3c4f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fstp dword ptr [eax + 60]
        pop eax
        //0066375b d9442454
        fld dword ptr [esp + 054h]
        //0066375f d9442474
        fld dword ptr [esp + 074h]
        //00663763 dce9
        _emit 0dch
        _emit 0e9h
        //00663765 d9442478
        fld dword ptr [esp + 078h]
        //00663769 d9842488000000
        fld dword ptr [esp + 088h]
        //00663770 d8e1
        _emit 0d8h
        _emit 0e1h
        //00663772 d944247c
        fld dword ptr [esp + 07ch]
        //00663776 d9442458
        fld dword ptr [esp + 058h]
        //0066377a d8e1
        _emit 0d8h
        _emit 0e1h
        //0066377c d9442468
        fld dword ptr [esp + 068h]
        //00663780 dee5
        _emit 0deh
        _emit 0e5h
        //00663782 d9442464
        fld dword ptr [esp + 064h]
        //00663786 dee4
        _emit 0deh
        _emit 0e4h
        //00663788 d9c0
        _emit 0d9h
        _emit 0c0h
        //0066378a d8cc
        _emit 0d8h
        _emit 0cch
        //0066378c d9842480000000
        fld dword ptr [esp + 080h]
        //00663793 dee3
        _emit 0deh
        _emit 0e3h
        //00663795 d9c3
        _emit 0d9h
        _emit 0c3h
        //00663797 d8cb
        _emit 0d8h
        _emit 0cbh
        //00663799 dee1
        _emit 0deh
        _emit 0e1h
        //0066379b d9c9
        _emit 0d9h
        _emit 0c9h
        //0066379d d8cd
        _emit 0d8h
        _emit 0cdh
        //0066379f d9ca
        _emit 0d9h
        _emit 0cah
        //006637a1 d8ce
        _emit 0d8h
        _emit 0ceh
        //006637a3 deea
        _emit 0deh
        _emit 0eah
        //006637a5 d9cc
        _emit 0d9h
        _emit 0cch
        //006637a7 deca
        _emit 0deh
        _emit 0cah
        //006637a9 d9542458
        fst dword ptr [esp + 058h]
        //006637ad d9ca
        _emit 0d9h
        _emit 0cah
        //006637af decc
        _emit 0deh
        _emit 0cch
        //006637b1 deeb
        _emit 0deh
        _emit 0ebh
        //006637b3 d9ca
        _emit 0d9h
        _emit 0cah
        //006637b5 d9542454
        fst dword ptr [esp + 054h]
        //006637b9 d9c9
        _emit 0d9h
        _emit 0c9h
        //006637bb d915404f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fst dword ptr [eax + 64]
        pop eax
        //006637c1 d9ca
        _emit 0d9h
        _emit 0cah
        //006637c3 d915444f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fst dword ptr [eax + 68]
        pop eax
        //006637c9 d9c9
        _emit 0d9h
        _emit 0c9h
        //006637cb d915484f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fst dword ptr [eax + 72]
        pop eax
        //006637d1 d9442474
        fld dword ptr [esp + 074h]
        //006637d5 d8cb
        _emit 0d8h
        _emit 0cbh
        //006637d7 d9442478
        fld dword ptr [esp + 078h]
        //006637db decb
        _emit 0deh
        _emit 0cbh
        //006637dd dec2
        _emit 0deh
        _emit 0c2h
        //006637df d944247c
        fld dword ptr [esp + 07ch]
        //006637e3 dec9
        _emit 0deh
        _emit 0c9h
        //006637e5 dec1
        _emit 0deh
        _emit 0c1h
        //006637e7 d9e0
        _emit 0d9h
        _emit 0e0h
        //006637e9 d9154c4f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fst dword ptr [eax + 76]
        pop eax
        //006637ef 83bac000000000
        cmp dword ptr [edx + 0c0h], 0
        //006637f6 d90588329000
        fld dword ptr [passConstant00903288]
        //006637fc d9842484000000
        fld dword ptr [esp + 084h]
        //00663803 d9442460
        fld dword ptr [esp + 060h]
        //00663807 0f8e7a040000
        jle pass_00663c87
        //0066380d dd05f8319000
        fld qword ptr [passConstant009031f8]
        //00663813 89442470
        mov dword ptr [esp + 070h], eax
        //00663817 ddd8
        _emit 0ddh
        _emit 0d8h
        //00663819 d9cc
        _emit 0d9h
        _emit 0cch
        //0066381b d95c246c
        fstp dword ptr [esp + 06ch]
        //0066381f eb74
        jmp pass_00663895
        pass_00663821:
        //00663821 d9052c4f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fld dword ptr [eax + 44]
        pop eax
        //00663827 d905204f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fld dword ptr [eax + 32]
        pop eax
        //0066382d d95c2448
        fstp dword ptr [esp + 048h]
        //00663831 d905244f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fld dword ptr [eax + 36]
        pop eax
        //00663837 d95c2450
        fstp dword ptr [esp + 050h]
        //0066383b d905284f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fld dword ptr [eax + 40]
        pop eax
        //00663841 d95c245c
        fstp dword ptr [esp + 05ch]
        //00663845 d9053c4f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fld dword ptr [eax + 60]
        pop eax
        //0066384b d905304f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fld dword ptr [eax + 48]
        pop eax
        //00663851 d95c243c
        fstp dword ptr [esp + 03ch]
        //00663855 d905344f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fld dword ptr [eax + 52]
        pop eax
        //0066385b d95c2444
        fstp dword ptr [esp + 044h]
        //0066385f d905384f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fld dword ptr [eax + 56]
        pop eax
        //00663865 d95c2440
        fstp dword ptr [esp + 040h]
        //00663869 d9054c4f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fld dword ptr [eax + 76]
        pop eax
        //0066386f d905404f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fld dword ptr [eax + 64]
        pop eax
        //00663875 d95c246c
        fstp dword ptr [esp + 06ch]
        //00663879 d905444f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fld dword ptr [eax + 68]
        pop eax
        //0066387f d95c2458
        fstp dword ptr [esp + 058h]
        //00663883 d905484f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fld dword ptr [eax + 72]
        pop eax
        //00663889 d95c2454
        fstp dword ptr [esp + 054h]
        //0066388d d9ca
        _emit 0d9h
        _emit 0cah
        //0066388f d9cb
        _emit 0d9h
        _emit 0cbh
        //00663891 d9c9
        _emit 0d9h
        _emit 0c9h
        //00663893 d9cb
        _emit 0d9h
        _emit 0cbh
        pass_00663895:
        //00663895 8b542438
        mov edx, dword ptr [esp + 038h]
        //00663899 8b8ac4000000
        mov ecx, dword ptr [edx + 0c4h]
        //0066389f 8b5c2470
        mov ebx, dword ptr [esp + 070h]
        //006638a3 8b1c99
        mov ebx, dword ptr [ecx + ebx*4]
        //006638a6 8d0c9b
        lea ecx, [ebx + ebx*4]
        //006638a9 03c9
        add ecx, ecx
        //006638ab 03c9
        add ecx, ecx
        //006638ad 2bcb
        sub ecx, ebx
        //006638af 8b520c
        mov edx, dword ptr [edx + 0ch]
        //006638b2 33f6
        xor esi, esi
        //006638b4 33ff
        xor edi, edi
        //006638b6 d905004f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fld dword ptr [eax]
        pop eax
        //006638bc d8d2
        _emit 0d8h
        _emit 0d2h
        //006638be dfe0
        _emit 0dfh
        _emit 0e0h
        //006638c0 9e
        sahf
        //006638c1 720a
        jb pass_006638cd
        //006638c3 d9448a24
        fld dword ptr [edx + ecx*4 + 024h]
        //006638c7 d95c2468
        fstp dword ptr [esp + 068h]
        //006638cb eb08
        jmp pass_006638d5
        pass_006638cd:
        //006638cd d9448a18
        fld dword ptr [edx + ecx*4 + 018h]
        //006638d1 d95c2468
        fstp dword ptr [esp + 068h]
        pass_006638d5:
        //006638d5 d905044f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fld dword ptr [eax + 4]
        pop eax
        //006638db d8d3
        _emit 0d8h
        _emit 0d3h
        //006638dd dfe0
        _emit 0dfh
        _emit 0e0h
        //006638df 9e
        sahf
        //006638e0 720a
        jb pass_006638ec
        //006638e2 d9448a28
        fld dword ptr [edx + ecx*4 + 028h]
        //006638e6 d95c2464
        fstp dword ptr [esp + 064h]
        //006638ea eb08
        jmp pass_006638f4
        pass_006638ec:
        //006638ec d9448a1c
        fld dword ptr [edx + ecx*4 + 01ch]
        //006638f0 d95c2464
        fstp dword ptr [esp + 064h]
        pass_006638f4:
        //006638f4 d905084f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fld dword ptr [eax + 8]
        pop eax
        //006638fa d8d4
        _emit 0d8h
        _emit 0d4h
        //006638fc dfe0
        _emit 0dfh
        _emit 0e0h
        //006638fe 9e
        sahf
        //006638ff 7206
        jb pass_00663907
        //00663901 d9448a2c
        fld dword ptr [edx + ecx*4 + 02ch]
        //00663905 eb04
        jmp pass_0066390b
        pass_00663907:
        //00663907 d9448a20
        fld dword ptr [edx + ecx*4 + 020h]
        pass_0066390b:
        //0066390b d9cb
        _emit 0d9h
        _emit 0cbh
        //0066390d d84c2468
        fmul dword ptr [esp + 068h]
        //00663911 d9cb
        _emit 0d9h
        _emit 0cbh
        //00663913 dec9
        _emit 0deh
        _emit 0c9h
        //00663915 d9ca
        _emit 0d9h
        _emit 0cah
        //00663917 d8050c4f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fadd dword ptr [eax + 12]
        pop eax
        //0066391d d9c9
        _emit 0d9h
        _emit 0c9h
        //0066391f d84c2464
        fmul dword ptr [esp + 064h]
        //00663923 dec1
        _emit 0deh
        _emit 0c1h
        //00663925 dec1
        _emit 0deh
        _emit 0c1h
        //00663927 d9c0
        _emit 0d9h
        _emit 0c0h
        //00663929 d9e1
        _emit 0d9h
        _emit 0e1h
        //0066392b dc1df8319000
        fcomp qword ptr [passConstant009031f8]
        //00663931 dfe0
        _emit 0dfh
        _emit 0e0h
        //00663933 9e
        sahf
        //00663934 730e
        jae pass_00663944
        //00663936 ddd8
        _emit 0ddh
        _emit 0d8h
        //00663938 bf01000000
        mov edi, 1
        //0066393d be01000000
        mov esi, 1
        //00663942 eb13
        jmp pass_00663957
        pass_00663944:
        //00663944 d8da
        _emit 0d8h
        _emit 0dah
        //00663946 dfe0
        _emit 0dfh
        _emit 0e0h
        //00663948 9e
        sahf
        //00663949 7607
        jbe pass_00663952
        //0066394b be01000000
        mov esi, 1
        //00663950 eb05
        jmp pass_00663957
        pass_00663952:
        //00663952 bf01000000
        mov edi, 1
        pass_00663957:
        //00663957 d905104f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fld dword ptr [eax + 16]
        pop eax
        //0066395d d8d2
        _emit 0d8h
        _emit 0d2h
        //0066395f dfe0
        _emit 0dfh
        _emit 0e0h
        //00663961 9e
        sahf
        //00663962 720a
        jb pass_0066396e
        //00663964 d9448a24
        fld dword ptr [edx + ecx*4 + 024h]
        //00663968 d95c2468
        fstp dword ptr [esp + 068h]
        //0066396c eb08
        jmp pass_00663976
        pass_0066396e:
        //0066396e d9448a18
        fld dword ptr [edx + ecx*4 + 018h]
        //00663972 d95c2468
        fstp dword ptr [esp + 068h]
        pass_00663976:
        //00663976 d905144f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fld dword ptr [eax + 20]
        pop eax
        //0066397c d8d3
        _emit 0d8h
        _emit 0d3h
        //0066397e dfe0
        _emit 0dfh
        _emit 0e0h
        //00663980 9e
        sahf
        //00663981 720a
        jb pass_0066398d
        //00663983 d9448a28
        fld dword ptr [edx + ecx*4 + 028h]
        //00663987 d95c2464
        fstp dword ptr [esp + 064h]
        //0066398b eb08
        jmp pass_00663995
        pass_0066398d:
        //0066398d d9448a1c
        fld dword ptr [edx + ecx*4 + 01ch]
        //00663991 d95c2464
        fstp dword ptr [esp + 064h]
        pass_00663995:
        //00663995 d905184f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fld dword ptr [eax + 24]
        pop eax
        //0066399b d8d4
        _emit 0d8h
        _emit 0d4h
        //0066399d dfe0
        _emit 0dfh
        _emit 0e0h
        //0066399f 9e
        sahf
        //006639a0 7206
        jb pass_006639a8
        //006639a2 d9448a2c
        fld dword ptr [edx + ecx*4 + 02ch]
        //006639a6 eb04
        jmp pass_006639ac
        pass_006639a8:
        //006639a8 d9448a20
        fld dword ptr [edx + ecx*4 + 020h]
        pass_006639ac:
        //006639ac d9cb
        _emit 0d9h
        _emit 0cbh
        //006639ae d84c2468
        fmul dword ptr [esp + 068h]
        //006639b2 d9cb
        _emit 0d9h
        _emit 0cbh
        //006639b4 dec9
        _emit 0deh
        _emit 0c9h
        //006639b6 d9ca
        _emit 0d9h
        _emit 0cah
        //006639b8 d8051c4f9300
        push eax
        mov eax, dword ptr [passClipPlanes]
        fadd dword ptr [eax + 28]
        pop eax
        //006639be d9c9
        _emit 0d9h
        _emit 0c9h
        //006639c0 d84c2464
        fmul dword ptr [esp + 064h]
        //006639c4 dec1
        _emit 0deh
        _emit 0c1h
        //006639c6 dec1
        _emit 0deh
        _emit 0c1h
        //006639c8 d9c0
        _emit 0d9h
        _emit 0c0h
        //006639ca d9e1
        _emit 0d9h
        _emit 0e1h
        //006639cc dc1df8319000
        fcomp qword ptr [passConstant009031f8]
        //006639d2 dfe0
        _emit 0dfh
        _emit 0e0h
        //006639d4 9e
        sahf
        //006639d5 7306
        jae pass_006639dd
        //006639d7 ddd8
        _emit 0ddh
        _emit 0d8h
        //006639d9 47
        inc edi
        //006639da 46
        inc esi
        //006639db eb0b
        jmp pass_006639e8
        pass_006639dd:
        //006639dd d8da
        _emit 0d8h
        _emit 0dah
        //006639df dfe0
        _emit 0dfh
        _emit 0e0h
        //006639e1 9e
        sahf
        //006639e2 7603
        jbe pass_006639e7
        //006639e4 46
        inc esi
        //006639e5 eb01
        jmp pass_006639e8
        pass_006639e7:
        //006639e7 47
        inc edi
        pass_006639e8:
        //006639e8 d9442448
        fld dword ptr [esp + 048h]
        //006639ec d8da
        _emit 0d8h
        _emit 0dah
        //006639ee dfe0
        _emit 0dfh
        _emit 0e0h
        //006639f0 9e
        sahf
        //006639f1 7206
        jb pass_006639f9
        //006639f3 d9448a24
        fld dword ptr [edx + ecx*4 + 024h]
        //006639f7 eb04
        jmp pass_006639fd
        pass_006639f9:
        //006639f9 d9448a18
        fld dword ptr [edx + ecx*4 + 018h]
        pass_006639fd:
        //006639fd d9442450
        fld dword ptr [esp + 050h]
        //00663a01 d8db
        _emit 0d8h
        _emit 0dbh
        //00663a03 dfe0
        _emit 0dfh
        _emit 0e0h
        //00663a05 9e
        sahf
        //00663a06 7206
        jb pass_00663a0e
        //00663a08 d9448a28
        fld dword ptr [edx + ecx*4 + 028h]
        //00663a0c eb04
        jmp pass_00663a12
        pass_00663a0e:
        //00663a0e d9448a1c
        fld dword ptr [edx + ecx*4 + 01ch]
        pass_00663a12:
        //00663a12 d944245c
        fld dword ptr [esp + 05ch]
        //00663a16 d8dc
        _emit 0d8h
        _emit 0dch
        //00663a18 dfe0
        _emit 0dfh
        _emit 0e0h
        //00663a1a 9e
        sahf
        //00663a1b 7206
        jb pass_00663a23
        //00663a1d d9448a2c
        fld dword ptr [edx + ecx*4 + 02ch]
        //00663a21 eb04
        jmp pass_00663a27
        pass_00663a23:
        //00663a23 d9448a20
        fld dword ptr [edx + ecx*4 + 020h]
        pass_00663a27:
        //00663a27 d9442448
        fld dword ptr [esp + 048h]
        //00663a2b decb
        _emit 0deh
        _emit 0cbh
        //00663a2d d9ca
        _emit 0d9h
        _emit 0cah
        //00663a2f dec3
        _emit 0deh
        _emit 0c3h
        //00663a31 d9442450
        fld dword ptr [esp + 050h]
        //00663a35 dec9
        _emit 0deh
        _emit 0c9h
        //00663a37 dec2
        _emit 0deh
        _emit 0c2h
        //00663a39 d944245c
        fld dword ptr [esp + 05ch]
        //00663a3d dec9
        _emit 0deh
        _emit 0c9h
        //00663a3f dec1
        _emit 0deh
        _emit 0c1h
        //00663a41 d9c0
        _emit 0d9h
        _emit 0c0h
        //00663a43 d9e1
        _emit 0d9h
        _emit 0e1h
        //00663a45 dc1df8319000
        fcomp qword ptr [passConstant009031f8]
        //00663a4b dfe0
        _emit 0dfh
        _emit 0e0h
        //00663a4d 9e
        sahf
        //00663a4e 7306
        jae pass_00663a56
        //00663a50 ddd8
        _emit 0ddh
        _emit 0d8h
        //00663a52 47
        inc edi
        //00663a53 46
        inc esi
        //00663a54 eb0b
        jmp pass_00663a61
        pass_00663a56:
        //00663a56 d8d9
        _emit 0d8h
        _emit 0d9h
        //00663a58 dfe0
        _emit 0dfh
        _emit 0e0h
        //00663a5a 9e
        sahf
        //00663a5b 7603
        jbe pass_00663a60
        //00663a5d 46
        inc esi
        //00663a5e eb01
        jmp pass_00663a61
        pass_00663a60:
        //00663a60 47
        inc edi
        pass_00663a61:
        //00663a61 d944243c
        fld dword ptr [esp + 03ch]
        //00663a65 d8d9
        _emit 0d8h
        _emit 0d9h
        //00663a67 dfe0
        _emit 0dfh
        _emit 0e0h
        //00663a69 9e
        sahf
        //00663a6a 7206
        jb pass_00663a72
        //00663a6c d9448a24
        fld dword ptr [edx + ecx*4 + 024h]
        //00663a70 eb04
        jmp pass_00663a76
        pass_00663a72:
        //00663a72 d9448a18
        fld dword ptr [edx + ecx*4 + 018h]
        pass_00663a76:
        //00663a76 d9442444
        fld dword ptr [esp + 044h]
        //00663a7a d8da
        _emit 0d8h
        _emit 0dah
        //00663a7c dfe0
        _emit 0dfh
        _emit 0e0h
        //00663a7e 9e
        sahf
        //00663a7f 7206
        jb pass_00663a87
        //00663a81 d9448a28
        fld dword ptr [edx + ecx*4 + 028h]
        //00663a85 eb04
        jmp pass_00663a8b
        pass_00663a87:
        //00663a87 d9448a1c
        fld dword ptr [edx + ecx*4 + 01ch]
        pass_00663a8b:
        //00663a8b d9442440
        fld dword ptr [esp + 040h]
        //00663a8f d8db
        _emit 0d8h
        _emit 0dbh
        //00663a91 dfe0
        _emit 0dfh
        _emit 0e0h
        //00663a93 9e
        sahf
        //00663a94 7206
        jb pass_00663a9c
        //00663a96 d9448a2c
        fld dword ptr [edx + ecx*4 + 02ch]
        //00663a9a eb04
        jmp pass_00663aa0
        pass_00663a9c:
        //00663a9c d9448a20
        fld dword ptr [edx + ecx*4 + 020h]
        pass_00663aa0:
        //00663aa0 d944243c
        fld dword ptr [esp + 03ch]
        //00663aa4 decb
        _emit 0deh
        _emit 0cbh
        //00663aa6 d9ca
        _emit 0d9h
        _emit 0cah
        //00663aa8 dec5
        _emit 0deh
        _emit 0c5h
        //00663aaa d9442444
        fld dword ptr [esp + 044h]
        //00663aae dec9
        _emit 0deh
        _emit 0c9h
        //00663ab0 dec4
        _emit 0deh
        _emit 0c4h
        //00663ab2 d9442440
        fld dword ptr [esp + 040h]
        //00663ab6 dec9
        _emit 0deh
        _emit 0c9h
        //00663ab8 dec3
        _emit 0deh
        _emit 0c3h
        //00663aba d9c2
        _emit 0d9h
        _emit 0c2h
        //00663abc d9e1
        _emit 0d9h
        _emit 0e1h
        //00663abe dc1df8319000
        fcomp qword ptr [passConstant009031f8]
        //00663ac4 dfe0
        _emit 0dfh
        _emit 0e0h
        //00663ac6 9e
        sahf
        //00663ac7 7306
        jae pass_00663acf
        //00663ac9 ddda
        _emit 0ddh
        _emit 0dah
        //00663acb 47
        inc edi
        //00663acc 46
        inc esi
        //00663acd eb0d
        jmp pass_00663adc
        pass_00663acf:
        //00663acf d9ca
        _emit 0d9h
        _emit 0cah
        //00663ad1 d8da
        _emit 0d8h
        _emit 0dah
        //00663ad3 dfe0
        _emit 0dfh
        _emit 0e0h
        //00663ad5 9e
        sahf
        //00663ad6 7603
        jbe pass_00663adb
        //00663ad8 46
        inc esi
        //00663ad9 eb01
        jmp pass_00663adc
        pass_00663adb:
        //00663adb 47
        inc edi
        pass_00663adc:
        //00663adc d944246c
        fld dword ptr [esp + 06ch]
        //00663ae0 d8da
        _emit 0d8h
        _emit 0dah
        //00663ae2 dfe0
        _emit 0dfh
        _emit 0e0h
        //00663ae4 9e
        sahf
        //00663ae5 7206
        jb pass_00663aed
        //00663ae7 d9448a24
        fld dword ptr [edx + ecx*4 + 024h]
        //00663aeb eb04
        jmp pass_00663af1
        pass_00663aed:
        //00663aed d9448a18
        fld dword ptr [edx + ecx*4 + 018h]
        pass_00663af1:
        //00663af1 d9442458
        fld dword ptr [esp + 058h]
        //00663af5 d8db
        _emit 0d8h
        _emit 0dbh
        //00663af7 dfe0
        _emit 0dfh
        _emit 0e0h
        //00663af9 9e
        sahf
        //00663afa 7206
        jb pass_00663b02
        //00663afc d9448a28
        fld dword ptr [edx + ecx*4 + 028h]
        //00663b00 eb04
        jmp pass_00663b06
        pass_00663b02:
        //00663b02 d9448a1c
        fld dword ptr [edx + ecx*4 + 01ch]
        pass_00663b06:
        //00663b06 d9442454
        fld dword ptr [esp + 054h]
        //00663b0a d8dc
        _emit 0d8h
        _emit 0dch
        //00663b0c dfe0
        _emit 0dfh
        _emit 0e0h
        //00663b0e 9e
        sahf
        //00663b0f 7206
        jb pass_00663b17
        //00663b11 d9448a2c
        fld dword ptr [edx + ecx*4 + 02ch]
        //00663b15 eb04
        jmp pass_00663b1b
        pass_00663b17:
        //00663b17 d9448a20
        fld dword ptr [edx + ecx*4 + 020h]
        pass_00663b1b:
        //00663b1b d944246c
        fld dword ptr [esp + 06ch]
        //00663b1f decb
        _emit 0deh
        _emit 0cbh
        //00663b21 d9ca
        _emit 0d9h
        _emit 0cah
        //00663b23 dec3
        _emit 0deh
        _emit 0c3h
        //00663b25 d9442458
        fld dword ptr [esp + 058h]
        //00663b29 dec9
        _emit 0deh
        _emit 0c9h
        //00663b2b dec2
        _emit 0deh
        _emit 0c2h
        //00663b2d d9442454
        fld dword ptr [esp + 054h]
        //00663b31 dec9
        _emit 0deh
        _emit 0c9h
        //00663b33 dec1
        _emit 0deh
        _emit 0c1h
        //00663b35 d9c0
        _emit 0d9h
        _emit 0c0h
        //00663b37 d9e1
        _emit 0d9h
        _emit 0e1h
        //00663b39 dc1df8319000
        fcomp qword ptr [passConstant009031f8]
        //00663b3f dfe0
        _emit 0dfh
        _emit 0e0h
        //00663b41 9e
        sahf
        //00663b42 7306
        jae pass_00663b4a
        //00663b44 ddd8
        _emit 0ddh
        _emit 0d8h
        //00663b46 47
        inc edi
        //00663b47 46
        inc esi
        //00663b48 eb0b
        jmp pass_00663b55
        pass_00663b4a:
        //00663b4a d8d9
        _emit 0d8h
        _emit 0d9h
        //00663b4c dfe0
        _emit 0dfh
        _emit 0e0h
        //00663b4e 9e
        sahf
        //00663b4f 7603
        jbe pass_00663b54
        //00663b51 46
        inc esi
        //00663b52 eb01
        jmp pass_00663b55
        pass_00663b54:
        //00663b54 47
        inc edi
        pass_00663b55:
        //00663b55 83ff05
        cmp edi, 5
        //00663b58 0f84ad000000
        je pass_00663c0b
        //00663b5e 83fe05
        cmp esi, 5
        //00663b61 0f84a4000000
        je pass_00663c0b
        //00663b67 33c0
        xor eax, eax
        pass_00663b69:
        //00663b69 85c0
        test eax, eax
        //00663b6b 744d
        je pass_00663bba
        //00663b6d 8b442438
        mov eax, dword ptr [esp + 038h]
        //00663b71 8bb0d4000000
        mov esi, dword ptr [eax + 0d4h]
        //00663b77 0fb6548a39
        movzx edx, byte ptr [edx + ecx*4 + 039h]
        //00663b7c 83e204
        and edx, 4
        //00663b7f 7408
        je pass_00663b89
        //00663b81 d90588329000
        fld dword ptr [passConstant00903288]
        //00663b87 eb06
        jmp pass_00663b8f
        pass_00663b89:
        //00663b89 d90598329000
        fld dword ptr [passConstant00903298]
        pass_00663b8f:
        //00663b8f d9049e
        fld dword ptr [esi + ebx*4]
        //00663b92 d864244c
        fsub dword ptr [esp + 04ch]
        //00663b96 d8d1
        _emit 0d8h
        _emit 0d1h
        //00663b98 d9c9
        _emit 0d9h
        _emit 0c9h
        //00663b9a ddd8
        _emit 0ddh
        _emit 0d8h
        //00663b9c dfe0
        _emit 0dfh
        _emit 0e0h
        //00663b9e 9e
        sahf
        //00663b9f 7714
        ja pass_00663bb5
        //00663ba1 ddd8
        _emit 0ddh
        _emit 0d8h
        //00663ba3 85d2
        test edx, edx
        //00663ba5 7408
        je pass_00663baf
        //00663ba7 d90588329000
        fld dword ptr [passConstant00903288]
        //00663bad eb06
        jmp pass_00663bb5
        pass_00663baf:
        //00663baf d90598329000
        fld dword ptr [passConstant00903298]
        pass_00663bb5:
        //00663bb5 d91c9e
        fstp dword ptr [esi + ebx*4]
        //00663bb8 eb27
        jmp pass_00663be1
        pass_00663bba:
        //00663bba 8b542438
        mov edx, dword ptr [esp + 038h]
        //00663bbe 8b92d4000000
        mov edx, dword ptr [edx + 0d4h]
        //00663bc4 d9049a
        fld dword ptr [edx + ebx*4]
        //00663bc7 d844244c
        fadd dword ptr [esp + 04ch]
        //00663bcb d81594329000
        fcom dword ptr [passConstant00903294]
        //00663bd1 dfe0
        _emit 0dfh
        _emit 0e0h
        //00663bd3 9e
        sahf
        //00663bd4 7208
        jb pass_00663bde
        //00663bd6 ddd8
        _emit 0ddh
        _emit 0d8h
        //00663bd8 d90594329000
        fld dword ptr [passConstant00903294]
        pass_00663bde:
        //00663bde d91c9a
        fstp dword ptr [edx + ebx*4]
        pass_00663be1:
        //00663be1 8b442470
        mov eax, dword ptr [esp + 070h]
        //00663be5 40
        inc eax
        //00663be6 8b542438
        mov edx, dword ptr [esp + 038h]
        //00663bea 89442470
        mov dword ptr [esp + 070h], eax
        //00663bee 3b82c0000000
        cmp eax, dword ptr [edx + 0c0h]
        //00663bf4 0f8c27fcffff
        jl pass_00663821
        //00663bfa ddd8
        _emit 0ddh
        _emit 0d8h
        pass_00663bfc:
        //00663bfc 81c48c000000
        add esp, 08ch
        //00663c02 5b
        pop ebx
        //00663c03 5e
        pop esi
        //00663c04 5f
        pop edi
        //00663c05 8be5
        mov esp, ebp
        //00663c07 5d
        pop ebp
        //00663c08 c20400
        ret 4
        pass_00663c0b:
        //00663c0b b801000000
        mov eax, 1
        //00663c10 e954ffffff
        jmp pass_00663b69
        pass_00663c15:
        //00663c15 ddd9
        _emit 0ddh
        _emit 0d9h
        //00663c17 ddd8
        _emit 0ddh
        _emit 0d8h
        //00663c19 ddd8
        _emit 0ddh
        _emit 0d8h
        //00663c1b d90588329000
        fld dword ptr [passConstant00903288]
        //00663c21 d90588329000
        fld dword ptr [passConstant00903288]
        //00663c27 d90588329000
        fld dword ptr [passConstant00903288]
        //00663c2d e9e2f7ffff
        jmp pass_00663414
        pass_00663c32:
        //00663c32 ddd8
        _emit 0ddh
        _emit 0d8h
        //00663c34 ddd8
        _emit 0ddh
        _emit 0d8h
        //00663c36 d90588329000
        fld dword ptr [passConstant00903288]
        //00663c3c d95c2454
        fstp dword ptr [esp + 054h]
        //00663c40 d90588329000
        fld dword ptr [passConstant00903288]
        //00663c46 d90588329000
        fld dword ptr [passConstant00903288]
        //00663c4c d95c2458
        fstp dword ptr [esp + 058h]
        //00663c50 e939f7ffff
        jmp pass_0066338e
        pass_00663c55:
        //00663c55 ddd8
        _emit 0ddh
        _emit 0d8h
        //00663c57 ddd8
        _emit 0ddh
        _emit 0d8h
        //00663c59 d90588329000
        fld dword ptr [passConstant00903288]
        //00663c5f d95c245c
        fstp dword ptr [esp + 05ch]
        //00663c63 d90588329000
        fld dword ptr [passConstant00903288]
        //00663c69 d90588329000
        fld dword ptr [passConstant00903288]
        //00663c6f d95c2450
        fstp dword ptr [esp + 050h]
        //00663c73 e93ff6ffff
        jmp pass_006632b7
        pass_00663c78:
        //00663c78 e8bf001300
        call passClock
        //00663c7d a388b79200
        push ecx
        mov ecx, dword ptr [passClipClock]
        mov dword ptr [ecx], eax
        pop ecx
        //00663c82 e917f5ffff
        jmp pass_0066319e
        pass_00663c87:
        //00663c87 ddda
        _emit 0ddh
        _emit 0dah
        //00663c89 ddd8
        _emit 0ddh
        _emit 0d8h
        //00663c8b ddda
        _emit 0ddh
        _emit 0dah
        //00663c8d ddd9
        _emit 0ddh
        _emit 0d9h
        //00663c8f ddd8
        _emit 0ddh
        _emit 0d8h
        //00663c91 81c48c000000
        add esp, 08ch
        //00663c97 5b
        pop ebx
        //00663c98 5e
        pop esi
        //00663c99 5f
        pop edi
        //00663c9a 8be5
        mov esp, ebp
        //00663c9c 5d
        pop ebp
        //00663c9d c20400
        ret 4
    }
}

__declspec(naked) void __fastcall SubmitNativeCitySceneDecals(NativeCityShaderSceneMemberData*,void*,const dx::MatrixTransform*,const float*) {
    __asm {
        //00661c2c 55
        push ebp
        //00661c2d 83ec48
        sub esp, 048h
        //00661c30 8be9
        mov ebp, ecx
        //00661c32 8b4d7c
        mov ecx, dword ptr [ebp + 07ch]
        //00661c35 8b01
        mov eax, dword ptr [ecx]
        //00661c37 ffb5a4000000
        push dword ptr [ebp + 0a4h]
        //00661c3d ffb5a8000000
        push dword ptr [ebp + 0a8h]
        //00661c43 ff5040
        call dword ptr [eax + 040h]
        //00661c46 33c0
        xor eax, eax
        //00661c48 8b5528
        mov edx, dword ptr [ebp + 028h]
        //00661c4b 85d2
        test edx, edx
        //00661c4d 0f86f0020000
        jbe pass_00661f43
        //00661c53 8d8d80000000
        lea ecx, [ebp + 080h]
        //00661c59 894c2420
        mov dword ptr [esp + 020h], ecx
        //00661c5d 895c2414
        mov dword ptr [esp + 014h], ebx
        //00661c61 8bd8
        mov ebx, eax
        //00661c63 89742418
        mov dword ptr [esp + 018h], esi
        //00661c67 8b742454
        mov esi, dword ptr [esp + 054h]
        //00661c6b 897c241c
        mov dword ptr [esp + 01ch], edi
        //00661c6f 8b7c2450
        mov edi, dword ptr [esp + 050h]
        pass_00661c73:
        //00661c73 8b4d2c
        mov ecx, dword ptr [ebp + 02ch]
        //00661c76 8b0c99
        mov ecx, dword ptr [ecx + ebx*4]
        //00661c79 d9410c
        fld dword ptr [ecx + 0ch]
        //00661c7c d901
        fld dword ptr [ecx]
        //00661c7e d94104
        fld dword ptr [ecx + 4]
        //00661c81 d94108
        fld dword ptr [ecx + 8]
        //00661c84 d94708
        fld dword ptr [edi + 8]
        //00661c87 d8cb
        _emit 0d8h
        _emit 0cbh
        //00661c89 d84738
        fadd dword ptr [edi + 038h]
        //00661c8c d94718
        fld dword ptr [edi + 018h]
        //00661c8f d8cb
        _emit 0d8h
        _emit 0cbh
        //00661c91 dec1
        _emit 0deh
        _emit 0c1h
        //00661c93 d94728
        fld dword ptr [edi + 028h]
        //00661c96 d8ca
        _emit 0d8h
        _emit 0cah
        //00661c98 dec1
        _emit 0deh
        _emit 0c1h
        //00661c9a d94608
        fld dword ptr [esi + 8]
        //00661c9d d8cd
        _emit 0d8h
        _emit 0cdh
        //00661c9f d9c1
        _emit 0d9h
        _emit 0c1h
        //00661ca1 d8c1
        _emit 0d8h
        _emit 0c1h
        //00661ca3 d81534329000
        fcom dword ptr [passConstant00903234]
        //00661ca9 dfe0
        _emit 0dfh
        _emit 0e0h
        //00661cab 9e
        sahf
        //00661cac 7718
        ja pass_00661cc6
        //00661cae dddd
        _emit 0ddh
        _emit 0ddh
        //00661cb0 ddd9
        _emit 0ddh
        _emit 0d9h
        //00661cb2 dddb
        _emit 0ddh
        _emit 0dbh
        //00661cb4 ddd8
        _emit 0ddh
        _emit 0d8h
        //00661cb6 ddd8
        _emit 0ddh
        _emit 0d8h
        //00661cb8 ddd9
        _emit 0ddh
        _emit 0d9h
        //00661cba ddd8
        _emit 0ddh
        _emit 0d8h
        //00661cbc b8ff0f0200
        mov eax, 020fffh
        //00661cc1 e9a4010000
        jmp pass_00661e6a
        pass_00661cc6:
        //00661cc6 d9cd
        _emit 0d9h
        _emit 0cdh
        //00661cc8 d9542440
        fst dword ptr [esp + 040h]
        //00661ccc d9c9
        _emit 0d9h
        _emit 0c9h
        //00661cce deea
        _emit 0deh
        _emit 0eah
        //00661cd0 d9470c
        fld dword ptr [edi + 0ch]
        //00661cd3 dec9
        _emit 0deh
        _emit 0c9h
        //00661cd5 d9471c
        fld dword ptr [edi + 01ch]
        //00661cd8 d8cc
        _emit 0d8h
        _emit 0cch
        //00661cda dec1
        _emit 0deh
        _emit 0c1h
        //00661cdc d9472c
        fld dword ptr [edi + 02ch]
        //00661cdf d8cb
        _emit 0d8h
        _emit 0cbh
        //00661ce1 dec1
        _emit 0deh
        _emit 0c1h
        //00661ce3 d8473c
        fadd dword ptr [edi + 03ch]
        //00661ce6 d9542438
        fst dword ptr [esp + 038h]
        //00661cea d9460c
        fld dword ptr [esi + 0ch]
        //00661ced d8ce
        _emit 0d8h
        _emit 0ceh
        //00661cef d954243c
        fst dword ptr [esp + 03ch]
        //00661cf3 dee9
        _emit 0deh
        _emit 0e9h
        //00661cf5 d8d1
        _emit 0d8h
        _emit 0d1h
        //00661cf7 dfe0
        _emit 0dfh
        _emit 0e0h
        //00661cf9 d95c2434
        fstp dword ptr [esp + 034h]
        //00661cfd 9e
        sahf
        //00661cfe d9442440
        fld dword ptr [esp + 040h]
        //00661d02 7316
        jae pass_00661d1a
        //00661d04 ddd8
        _emit 0ddh
        _emit 0d8h
        //00661d06 ddd8
        _emit 0ddh
        _emit 0d8h
        //00661d08 ddda
        _emit 0ddh
        _emit 0dah
        //00661d0a ddd9
        _emit 0ddh
        _emit 0d9h
        //00661d0c ddd8
        _emit 0ddh
        _emit 0d8h
        //00661d0e ddd8
        _emit 0ddh
        _emit 0d8h
        //00661d10 b8ff0f0100
        mov eax, 010fffh
        //00661d15 e950010000
        jmp pass_00661e6a
        pass_00661d1a:
        //00661d1a d907
        fld dword ptr [edi]
        //00661d1c d8c9
        _emit 0d8h
        _emit 0c9h
        //00661d1e d94710
        fld dword ptr [edi + 010h]
        //00661d21 d8cd
        _emit 0d8h
        _emit 0cdh
        //00661d23 dec1
        _emit 0deh
        _emit 0c1h
        //00661d25 d94720
        fld dword ptr [edi + 020h]
        //00661d28 d8cc
        _emit 0d8h
        _emit 0cch
        //00661d2a dec1
        _emit 0deh
        _emit 0c1h
        //00661d2c d84730
        fadd dword ptr [edi + 030h]
        //00661d2f d9542430
        fst dword ptr [esp + 030h]
        //00661d33 d906
        fld dword ptr [esi]
        //00661d35 d8cf
        _emit 0d8h
        _emit 0cfh
        //00661d37 d9542424
        fst dword ptr [esp + 024h]
        //00661d3b dec1
        _emit 0deh
        _emit 0c1h
        //00661d3d d9542428
        fst dword ptr [esp + 028h]
        //00661d41 d9442438
        fld dword ptr [esp + 038h]
        //00661d45 d844243c
        fadd dword ptr [esp + 03ch]
        //00661d49 d9e0
        _emit 0d9h
        _emit 0e0h
        //00661d4b d9c9
        _emit 0d9h
        _emit 0c9h
        //00661d4d d8d9
        _emit 0d8h
        _emit 0d9h
        //00661d4f dfe0
        _emit 0dfh
        _emit 0e0h
        //00661d51 d95c242c
        fstp dword ptr [esp + 02ch]
        //00661d55 9e
        sahf
        //00661d56 0f86fd000000
        jbe pass_00661e59
        //00661d5c d9442430
        fld dword ptr [esp + 030h]
        //00661d60 d8642424
        fsub dword ptr [esp + 024h]
        //00661d64 d9542430
        fst dword ptr [esp + 030h]
        //00661d68 d9442438
        fld dword ptr [esp + 038h]
        //00661d6c d844243c
        fadd dword ptr [esp + 03ch]
        //00661d70 d9c9
        _emit 0d9h
        _emit 0c9h
        //00661d72 d8d9
        _emit 0d8h
        _emit 0d9h
        //00661d74 dfe0
        _emit 0dfh
        _emit 0e0h
        //00661d76 9e
        sahf
        //00661d77 d95c2424
        fstp dword ptr [esp + 024h]
        //00661d7b 7616
        jbe pass_00661d93
        //00661d7d ddd8
        _emit 0ddh
        _emit 0d8h
        //00661d7f ddd8
        _emit 0ddh
        _emit 0d8h
        //00661d81 ddda
        _emit 0ddh
        _emit 0dah
        //00661d83 ddd9
        _emit 0ddh
        _emit 0d9h
        //00661d85 ddd8
        _emit 0ddh
        _emit 0d8h
        //00661d87 ddd8
        _emit 0ddh
        _emit 0d8h
        //00661d89 b8ff2f0000
        mov eax, 02fffh
        //00661d8e e9d7000000
        jmp pass_00661e6a
        pass_00661d93:
        //00661d93 d84f04
        fmul dword ptr [edi + 4]
        //00661d96 d9cb
        _emit 0d9h
        _emit 0cbh
        //00661d98 d84f14
        fmul dword ptr [edi + 014h]
        //00661d9b dec3
        _emit 0deh
        _emit 0c3h
        //00661d9d d9c9
        _emit 0d9h
        _emit 0c9h
        //00661d9f d84f24
        fmul dword ptr [edi + 024h]
        //00661da2 dec2
        _emit 0deh
        _emit 0c2h
        //00661da4 d9c9
        _emit 0d9h
        _emit 0c9h
        //00661da6 d84734
        fadd dword ptr [edi + 034h]
        //00661da9 d94604
        fld dword ptr [esi + 4]
        //00661dac decc
        _emit 0deh
        _emit 0cch
        //00661dae d9c0
        _emit 0d9h
        _emit 0c0h
        //00661db0 d8c4
        _emit 0d8h
        _emit 0c4h
        //00661db2 d854242c
        fcom dword ptr [esp + 02ch]
        //00661db6 dfe0
        _emit 0dfh
        _emit 0e0h
        //00661db8 9e
        sahf
        //00661db9 0f8689000000
        jbe pass_00661e48
        //00661dbf d9cc
        _emit 0d9h
        _emit 0cch
        //00661dc1 dee9
        _emit 0deh
        _emit 0e9h
        //00661dc3 d8542424
        fcom dword ptr [esp + 024h]
        //00661dc7 dfe0
        _emit 0dfh
        _emit 0e0h
        //00661dc9 9e
        sahf
        //00661dca 776d
        ja pass_00661e39
        //00661dcc d9c9
        _emit 0d9h
        _emit 0c9h
        //00661dce d81d34329000
        fcomp dword ptr [passConstant00903234]
        //00661dd4 dfe0
        _emit 0dfh
        _emit 0e0h
        //00661dd6 9e
        sahf
        //00661dd7 7653
        jbe pass_00661e2c
        //00661dd9 d9c9
        _emit 0d9h
        _emit 0c9h
        //00661ddb d85c2424
        fcomp dword ptr [esp + 024h]
        //00661ddf dfe0
        _emit 0dfh
        _emit 0e0h
        //00661de1 9e
        sahf
        //00661de2 0f8762010000
        ja pass_00661f4a
        //00661de8 d944243c
        fld dword ptr [esp + 03ch]
        //00661dec d8642438
        fsub dword ptr [esp + 038h]
        //00661df0 d954243c
        fst dword ptr [esp + 03ch]
        //00661df4 d9442430
        fld dword ptr [esp + 030h]
        //00661df8 ded9
        _emit 0deh
        _emit 0d9h
        //00661dfa dfe0
        _emit 0dfh
        _emit 0e0h
        //00661dfc 9e
        sahf
        //00661dfd 0f864e010000
        jbe pass_00661f51
        //00661e03 d9442428
        fld dword ptr [esp + 028h]
        //00661e07 d85c2434
        fcomp dword ptr [esp + 034h]
        //00661e0b dfe0
        _emit 0dfh
        _emit 0e0h
        //00661e0d 9e
        sahf
        //00661e0e 0f8744010000
        ja pass_00661f58
        //00661e14 d85c243c
        fcomp dword ptr [esp + 03ch]
        //00661e18 dfe0
        _emit 0dfh
        _emit 0e0h
        //00661e1a 9e
        sahf
        //00661e1b 7613
        jbe pass_00661e30
        //00661e1d d8542434
        fcom dword ptr [esp + 034h]
        //00661e21 dfe0
        _emit 0dfh
        _emit 0e0h
        //00661e23 9e
        sahf
        //00661e24 770a
        ja pass_00661e30
        //00661e26 ddd8
        _emit 0ddh
        _emit 0d8h
        //00661e28 33c0
        xor eax, eax
        //00661e2a eb3e
        jmp pass_00661e6a
        pass_00661e2c:
        //00661e2c ddd8
        _emit 0ddh
        _emit 0d8h
        //00661e2e ddd8
        _emit 0ddh
        _emit 0d8h
        pass_00661e30:
        //00661e30 ddd8
        _emit 0ddh
        _emit 0d8h
        //00661e32 b8ff0f0000
        mov eax, 0fffh
        //00661e37 eb31
        jmp pass_00661e6a
        pass_00661e39:
        //00661e39 ddd8
        _emit 0ddh
        _emit 0d8h
        //00661e3b ddd8
        _emit 0ddh
        _emit 0d8h
        //00661e3d ddd8
        _emit 0ddh
        _emit 0d8h
        //00661e3f ddd8
        _emit 0ddh
        _emit 0d8h
        //00661e41 b8ff4f0000
        mov eax, 04fffh
        //00661e46 eb22
        jmp pass_00661e6a
        pass_00661e48:
        //00661e48 ddd9
        _emit 0ddh
        _emit 0d9h
        //00661e4a ddd9
        _emit 0ddh
        _emit 0d9h
        //00661e4c ddd9
        _emit 0ddh
        _emit 0d9h
        //00661e4e ddd9
        _emit 0ddh
        _emit 0d9h
        //00661e50 ddd8
        _emit 0ddh
        _emit 0d8h
        //00661e52 b8ff8f0000
        mov eax, 08fffh
        //00661e57 eb11
        jmp pass_00661e6a
        pass_00661e59:
        //00661e59 ddd8
        _emit 0ddh
        _emit 0d8h
        //00661e5b ddd8
        _emit 0ddh
        _emit 0d8h
        //00661e5d ddda
        _emit 0ddh
        _emit 0dah
        //00661e5f ddd9
        _emit 0ddh
        _emit 0d9h
        //00661e61 ddd8
        _emit 0ddh
        _emit 0d8h
        //00661e63 ddd8
        _emit 0ddh
        _emit 0d8h
        //00661e65 b8ff1f0000
        mov eax, 01fffh
        pass_00661e6a:
        //00661e6a a900f0ff01
        test eax, 01fff000h
        //00661e6f 0f85b9000000
        jne pass_00661f2e
        //00661e75 83c134
        add ecx, 034h
        //00661e78 33c0
        xor eax, eax
        //00661e7a 8bf9
        mov edi, ecx
        //00661e7c 896c2410
        mov dword ptr [esp + 010h], ebp
        //00661e80 8be8
        mov ebp, eax
        pass_00661e82:
        //00661e82 8b17
        mov edx, dword ptr [edi]
        //00661e84 8b4704
        mov eax, dword ptr [edi + 4]
        //00661e87 8b4f08
        mov ecx, dword ptr [edi + 8]
        //00661e8a 891424
        mov dword ptr [esp], edx
        //00661e8d 8d1424
        lea edx, [esp]
        //00661e90 89442404
        mov dword ptr [esp + 4], eax
        //00661e94 894c2408
        mov dword ptr [esp + 8], ecx
        //00661e98 c744240c0000803f
        mov dword ptr [esp + 0ch], 03f800000h
        //00661ea0 8b8d684f9300
        mov ecx, dword ptr [passHarmonics]
        mov ecx, dword ptr [ecx + ebp]
        //00661ea6 e8611dffff
        call passShaderVector
        //00661eab 83c70c
        add edi, 0ch
        //00661eae 83c504
        add ebp, 4
        //00661eb1 83fd24
        cmp ebp, 024h
        //00661eb4 7ccc
        jl pass_00661e82
        //00661eb6 8b7c2450
        mov edi, dword ptr [esp + 050h]
        //00661eba 8b6c2410
        mov ebp, dword ptr [esp + 010h]
        //00661ebe 33c9
        xor ecx, ecx
        //00661ec0 895c2444
        mov dword ptr [esp + 044h], ebx
        //00661ec4 8b552c
        mov edx, dword ptr [ebp + 02ch]
        //00661ec7 898d84000000
        mov dword ptr [ebp + 084h], ecx
        //00661ecd 8b149a
        mov edx, dword ptr [edx + ebx*4]
        //00661ed0 8b5224
        mov edx, dword ptr [edx + 024h]
        //00661ed3 899588000000
        mov dword ptr [ebp + 088h], edx
        //00661ed9 8b552c
        mov edx, dword ptr [ebp + 02ch]
        //00661edc 898d94000000
        mov dword ptr [ebp + 094h], ecx
        //00661ee2 8b149a
        mov edx, dword ptr [edx + ebx*4]
        //00661ee5 8b5218
        mov edx, dword ptr [edx + 018h]
        //00661ee8 899598000000
        mov dword ptr [ebp + 098h], edx
        //00661eee 8b552c
        mov edx, dword ptr [ebp + 02ch]
        //00661ef1 c7859c000000ffffffff
        mov dword ptr [ebp + 09ch], 0ffffffffh
        //00661efb 8b049a
        mov eax, dword ptr [edx + ebx*4]
        //00661efe 8b5818
        mov ebx, dword ptr [eax + 018h]
        //00661f01 b856555555
        mov eax, 055555556h
        //00661f06 f7eb
        imul ebx
        //00661f08 c1fb1f
        sar ebx, 01fh
        //00661f0b 2bd3
        sub edx, ebx
        //00661f0d 8995a0000000
        mov dword ptr [ebp + 0a0h], edx
        //00661f13 51
        push ecx
        //00661f14 8b4c2424
        mov ecx, dword ptr [esp + 024h]
        //00661f18 8b5c2448
        mov ebx, dword ptr [esp + 048h]
        //00661f1c e87b300000
        call RenderGameDrawCall
        //00661f21 c7858800000000000000
        mov dword ptr [ebp + 088h], 0
        //00661f2b 8b5528
        mov edx, dword ptr [ebp + 028h]
        pass_00661f2e:
        //00661f2e 43
        inc ebx
        //00661f2f 3bda
        cmp ebx, edx
        //00661f31 0f823cfdffff
        jb pass_00661c73
        //00661f37 8b5c2414
        mov ebx, dword ptr [esp + 014h]
        //00661f3b 8b742418
        mov esi, dword ptr [esp + 018h]
        //00661f3f 8b7c241c
        mov edi, dword ptr [esp + 01ch]
        pass_00661f43:
        //00661f43 83c448
        add esp, 048h
        //00661f46 5d
        pop ebp
        //00661f47 c20800
        ret 8
        pass_00661f4a:
        //00661f4a ddd8
        _emit 0ddh
        _emit 0d8h
        //00661f4c e9dffeffff
        jmp pass_00661e30
        pass_00661f51:
        //00661f51 ddd8
        _emit 0ddh
        _emit 0d8h
        //00661f53 e9d8feffff
        jmp pass_00661e30
        pass_00661f58:
        //00661f58 ddd8
        _emit 0ddh
        _emit 0d8h
        //00661f5a e9d1feffff
        jmp pass_00661e30
    }
}

__declspec(naked) std::int32_t __fastcall CompareNativeCitySceneObjects(const void*,const void*) {
    __asm {
        //0065c228 57
        push edi
        //0065c229 53
        push ebx
        //0065c22a 8bc2
        mov eax, edx
        //0065c22c 8b1d504f9300
        mov ebx, dword ptr [passSortObjects]
        mov ebx, dword ptr [ebx]
        //0065c232 8b39
        mov edi, dword ptr [ecx]
        //0065c234 8b4b08
        mov ecx, dword ptr [ebx + 8]
        //0065c237 8d14bf
        lea edx, [edi + edi*4]
        //0065c23a 03d2
        add edx, edx
        //0065c23c 03d2
        add edx, edx
        //0065c23e 2bd7
        sub edx, edi
        //0065c240 8b18
        mov ebx, dword ptr [eax]
        //0065c242 8d049b
        lea eax, [ebx + ebx*4]
        //0065c245 03c0
        add eax, eax
        //0065c247 03c0
        add eax, eax
        //0065c249 2bc3
        sub eax, ebx
        //0065c24b 0fb65c9138
        movzx ebx, byte ptr [ecx + edx*4 + 038h]
        //0065c250 0fb67c8138
        movzx edi, byte ptr [ecx + eax*4 + 038h]
        //0065c255 3bdf
        cmp ebx, edi
        //0065c257 7407
        je pass_0065c260
        //0065c259 2bfb
        sub edi, ebx
        //0065c25b 8bc7
        mov eax, edi
        //0065c25d 5b
        pop ebx
        //0065c25e 5f
        pop edi
        //0065c25f c3
        ret
        pass_0065c260:
        //0065c260 d905c0999700
        push eax
        mov eax, dword ptr [passCameraPosition]
        fld dword ptr [eax]
        pop eax
        //0065c266 d9449104
        fld dword ptr [ecx + edx*4 + 4]
        //0065c26a d8e9
        _emit 0d8h
        _emit 0e9h
        //0065c26c d8c8
        _emit 0d8h
        _emit 0c8h
        //0065c26e d905c4999700
        push eax
        mov eax, dword ptr [passCameraPosition]
        fld dword ptr [eax + 4]
        pop eax
        //0065c274 d9449108
        fld dword ptr [ecx + edx*4 + 8]
        //0065c278 d8e9
        _emit 0d8h
        _emit 0e9h
        //0065c27a d8c8
        _emit 0d8h
        _emit 0c8h
        //0065c27c dec2
        _emit 0deh
        _emit 0c2h
        //0065c27e d905c8999700
        push eax
        mov eax, dword ptr [passCameraPosition]
        fld dword ptr [eax + 8]
        pop eax
        //0065c284 d944910c
        fld dword ptr [ecx + edx*4 + 0ch]
        //0065c288 d8e9
        _emit 0d8h
        _emit 0e9h
        //0065c28a d8c8
        _emit 0d8h
        _emit 0c8h
        //0065c28c dec3
        _emit 0deh
        _emit 0c3h
        //0065c28e d90500329000
        fld dword ptr [passConstant00903200]
        //0065c294 dccb
        _emit 0dch
        _emit 0cbh
        //0065c296 d9448104
        fld dword ptr [ecx + eax*4 + 4]
        //0065c29a deed
        _emit 0deh
        _emit 0edh
        //0065c29c d9cc
        _emit 0d9h
        _emit 0cch
        //0065c29e d8c8
        _emit 0d8h
        _emit 0c8h
        //0065c2a0 d9448108
        fld dword ptr [ecx + eax*4 + 8]
        //0065c2a4 deeb
        _emit 0deh
        _emit 0ebh
        //0065c2a6 d9ca
        _emit 0d9h
        _emit 0cah
        //0065c2a8 d8c8
        _emit 0d8h
        _emit 0c8h
        //0065c2aa d944810c
        fld dword ptr [ecx + eax*4 + 0ch]
        //0065c2ae deea
        _emit 0deh
        _emit 0eah
        //0065c2b0 dec2
        _emit 0deh
        _emit 0c2h
        //0065c2b2 d8c8
        _emit 0d8h
        _emit 0c8h
        //0065c2b4 dec1
        _emit 0deh
        _emit 0c1h
        //0065c2b6 deca
        _emit 0deh
        _emit 0cah
        //0065c2b8 d8d1
        _emit 0d8h
        _emit 0d1h
        //0065c2ba dfe0
        _emit 0dfh
        _emit 0e0h
        //0065c2bc 9e
        sahf
        //0065c2bd 7714
        ja pass_0065c2d3
        //0065c2bf ded9
        _emit 0deh
        _emit 0d9h
        //0065c2c1 dfe0
        _emit 0dfh
        _emit 0e0h
        //0065c2c3 9e
        sahf
        //0065c2c4 7308
        jae pass_0065c2ce
        //0065c2c6 b801000000
        mov eax, 1
        //0065c2cb 5b
        pop ebx
        //0065c2cc 5f
        pop edi
        //0065c2cd c3
        ret
        pass_0065c2ce:
        //0065c2ce 33c0
        xor eax, eax
        //0065c2d0 5b
        pop ebx
        //0065c2d1 5f
        pop edi
        //0065c2d2 c3
        ret
        pass_0065c2d3:
        //0065c2d3 ddd9
        _emit 0ddh
        _emit 0d9h
        //0065c2d5 ddd8
        _emit 0ddh
        _emit 0d8h
        //0065c2d7 b8ffffffff
        mov eax, 0ffffffffh
        //0065c2dc 5b
        pop ebx
        //0065c2dd 5f
        pop edi
        //0065c2de c3
        ret
    }
}

namespace {
class LoaderLease final:public NativeCitySceneResolverLease {
    GameProcessCitySceneLoader& source;
    ScopedNativeCityLightmaps& scope;
public:
    LoaderLease(GameProcessCitySceneLoader& l,ScopedNativeCityLightmaps& s):source(l),scope(s){}
    void Validate(const NativeCityShaderSceneMemberData& view)const override{
        scope.ValidateCandidate(source);
        const auto& data=source.Members();
        if(view.objects.entries!=data.objects.entries||view.objects.count!=data.objects.count||
           view.lightmaps.entries!=data.lightmaps.entries||view.lightmaps.count!=data.lightmaps.count)
            throw std::logic_error("Actual city pass requires its SAME retained Loader mesh/raw-lightmap headers");
    }
    sh::ShaderTextureResolver& Resolver()const override{return scope.NativeResolver();}
};
template<class T> void ValidateTab(const ScoreNativeTable<T>& tab){
    if(!tab.allocator||tab.count<0||tab.capacity<tab.count||(tab.count&&!tab.entries))
        throw std::logic_error("Native scene pass requires genuine captured Tab headers");
}
}
struct GameProcessCityScenePasses::State {
    GameProcessCityScenePasses& host;
    GameProcessCitySceneRendering& rendering;
    GameRenderBatchServices& batch;
    GameProcessCityDecals& decals;
    NativeCityScenePassState cells;
    State(GameProcessCityScenePasses& h,GameProcessCitySceneRendering& r,
        GameRenderBatchServices& b,GameProcessCityDecals& d,NativeCityScenePassState c)
        :host(h),rendering(r),batch(b),decals(d),cells(c){}
    void Validate()const{
        rendering.ValidateBorrowedOwners();
        auto& material=rendering.Materials().Materials();
        if(activePasses!=&host||&GameRenderBatchServices::Required()!=&batch||
           &batch.script!=&material.script||&batch.matrices!=&material.matrices||
           &batch.cache!=&material.renderCache||&batch.state.driver!=&material.driver||
           &rendering.RenderCache().matrices!=&batch.matrices)
            throw std::logic_error("Native city passes require the SAME sole Batch/matrix/material/cache owners");
    }
    void Bind(){
        const auto& r=rendering.Cells();
        passOpaqueDistance=&cells.opaqueViewDistance;passWarmupDistance=&r.warmupViewDistance;
        passCurrentDistance=&r.currentViewDistance;passVisibilityCoefficient=&r.visibilityCoefficient;
        passWorldVP=&r.worldViewProjection;passExtraMatrix=&cells.extraMatrix;
        passExtraValid=&cells.extraMatrixValid;passOrderedSecond=&cells.orderedSecondPolicy;
        passSortObjects=&cells.sortObjects;passClipClock=&cells.clipClock;
        passClipPlanes=cells.clipPlanes;passProjectionExtents=&r.projectionAxisExtents;
        passTransparencyName=&r.transparencyName;passClipMask=&batch.state.clipMask;
        passRenderGate=&r.renderGate;passDriver=&batch.state.driver;
        passRendererFlags=&cells.rendererFlags;passCameraPosition=&r.camera.position.x;
        passCameraInverse=reinterpret_cast<float*>(&r.camera.inverse);
        passHarmonics=decals.Names().harmonics.data();
        passIdentity4=&rendering.Foundation().MathTables().Identity4();
        //0064ff38 compares the identity POINTER, not just twelve values.
        //Use its SAME existing ShaderMatrixRuntime.identity owner; passing a
        //second equal MathTables view would spuriously advance worldGeneration.
        passIdentityAffine=&batch.matrices.identity;
        static_assert(sizeof(dx::MatrixTransform)==64);
        static_assert(sizeof(sh::ShaderMatrix)==64);
        static_assert(sizeof(NativeScoreTransform)==48);
        static_assert(offsetof(NativeGameCamera,inverse)==0x3c);
    }
    void ValidateScene(const NativeCityShaderSceneMemberData& scene)const{
        Validate();
        if(!scene.unavailableMethods||
            static_cast<const NativeCityShaderSceneMethods*>(scene.unavailableMethods)->lightmap!=
                reinterpret_cast<decltype(NativeCityShaderSceneMethods::lightmap)>(&GetNativeCitySceneLightmap))
            throw std::logic_error("City passes require the genuine COMPLETE ONE lightmap getter interface");
        ValidateTab(scene.objects);ValidateTab(scene.objectIndicesFlags05);ValidateTab(scene.objectOpacity);
        ValidateTab(scene.dataAC);ValidateTab(scene.lightmaps);ValidateTab(scene.decalObjects);
        if(scene.objectOpacity.count!=scene.objects.count)
            throw std::logic_error("Native city object opacity must match the actual object count");
        for(std::int32_t i=0;i<scene.objectIndicesFlags05.count;++i)
            if(scene.objectIndicesFlags05.entries[i]<0||scene.objectIndicesFlags05.entries[i]>=scene.objects.count)
                throw std::out_of_range("Native scene clip index lies outside actual objects");
    }
    void RequireDriver(const NativeCityShaderSceneMemberData& scene)const{
        ValidateScene(scene);auto* driver=batch.state.driver;
        if(!driver||!dx::Methods(*driver).GetDriverDevice||!dx::Methods(*driver).GetDriverDevice(driver))
            throw std::logic_error("Native city scene passes require the genuine canonical DX9 device");
        const auto& m=dx::Methods(*driver);
        if(!m.SetMatrixTransform||!m.GetMatrixTransform||!m.GetWorldViewProjection||
           !m.GetPerspective||!m.SetClipPlane||!m.SetClipPlaneMask||!rendering.Cells().projectionAxisExtents)
            throw std::logic_error("Native city scene passes require true driver transform/clip slots");
        if((cells.rendererFlags&1u)&&(!decals.Initialized()||
           scene.decalMaterial!=decals.Data().material||scene.decalElement!=decals.Data().element||
           scene.decalIndices8C[0]!=decals.Data().declaration))
            throw std::logic_error("Native bit1 scene render requires the actual shared mandatory Decals owner");
        for(std::int32_t i=0;i<scene.objects.count;++i){
            const auto& object=scene.objects.entries[i];
            if(!object.mesh||!object.mesh->first.allocator||!object.mesh->second.allocator)
                throw std::logic_error("Native city pass has no genuinely prepared native mesh");
            if((object.renderFlags&0x10u)&&!object.renderer)
                throw std::logic_error("Native renderer-marked scene object requires its true attached owner");
        }
    }
    void Run(NativeCityShaderSceneMemberData& scene,NativeCitySceneResolverLease& lease,bool additional){
        RequireDriver(scene);
        if(currentPass)throw std::logic_error("Native city scene passes are not reentrant on the sole shader thread");
        PassFrame frame{scene,lease};frame.Validate();
        auto* previousSort=cells.sortObjects;currentPass=&frame;
        try{
            if(additional)RenderAdditionalNativeCityScene(&scene);else RenderNativeCityScene(&scene);
            frame.Validate();
        }catch(...){cells.sortObjects=previousSort;currentPass=nullptr;throw;}
        cells.sortObjects=previousSort;currentPass=nullptr;
        //Do not restore the caller's resolver or free a scene: queued native
        //cache rows borrow both until the real enclosing Batch Flush/End.
    }
};
GameProcessCityScenePasses::GameProcessCityScenePasses(GameProcessCitySceneRendering& r,
    GameRenderBatchServices& b,GameProcessCityDecals& d,NativeCityScenePassState c)
    :state_(std::make_unique<State>(*this,r,b,d,c)){}
GameProcessCityScenePasses::~GameProcessCityScenePasses(){Deactivate();}
void GameProcessCityScenePasses::Activate(){
    if(activePasses&&activePasses!=this)throw std::logic_error("A different canonical city Pass owner is active");
    auto* previous=activePasses;activePasses=this;
    try{state_->Validate();state_->Bind();}catch(...){activePasses=previous;throw;}
}
void GameProcessCityScenePasses::Deactivate()noexcept{
    if(activePasses==this&&!currentPass){activePasses=nullptr;passDriver=nullptr;passSortObjects=nullptr;}
}
void GameProcessCityScenePasses::ValidateBorrowedOwners()const{state_->Validate();}
void GameProcessCityScenePasses::Render(NativeCityShaderSceneMemberData& s,NativeCitySceneResolverLease& l){state_->Run(s,l,false);}
void GameProcessCityScenePasses::Additional(NativeCityShaderSceneMemberData& s,NativeCitySceneResolverLease& l){state_->Run(s,l,true);}
void GameProcessCityScenePasses::Render(NativeCityShaderSceneMemberData& s,GameProcessCitySceneLoader& l,ScopedNativeCityLightmaps& scope){
    LoaderLease lease(l,scope);state_->Run(s,lease,false);
}
void GameProcessCityScenePasses::Additional(NativeCityShaderSceneMemberData& s,GameProcessCitySceneLoader& l,ScopedNativeCityLightmaps& scope){
    LoaderLease lease(l,scope);state_->Run(s,lease,true);
}
void GameProcessCityScenePasses::Clip(NativeCityShaderSceneMemberData& scene,const streaming::SceneClip& clip){
    state_->ValidateScene(scene);ClipNativeCityScene(&scene,nullptr,&clip);
}
void GameProcessCityScenePasses::SortObjects(ScoreNativeTable<NativeCitySceneObjectData>& objects,
    std::int32_t* indices,std::int32_t count){
    auto& s=*state_;s.Validate();ValidateTab(objects);
    if(count<0||(count&&!indices))throw std::invalid_argument("Native scene sort requires actual index records");
    for(std::int32_t i=0;i<count;++i)if(indices[i]<0||indices[i]>=objects.count)
        throw std::out_of_range("Native scene sort index exceeds its actual objects");
    auto* previous=s.cells.sortObjects;s.cells.sortObjects=&objects;
    try{passSort(indices,count,4,CompareNativeCitySceneObjects);}catch(...){s.cells.sortObjects=previous;throw;}
    s.cells.sortObjects=previous;
}
const NativeCityScenePassState& GameProcessCityScenePasses::Cells()const noexcept{return state_->cells;}
GameProcessCitySceneRendering& GameProcessCityScenePasses::Rendering()const noexcept{return state_->rendering;}
GameRenderBatchServices& GameProcessCityScenePasses::Batch()const noexcept{return state_->batch;}
}
