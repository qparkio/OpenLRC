// Win32 virtual methods and their private callees. The hex suffixes keep
// the native call sites traceable. MSVC resolves all code and data symbols.
extern "C" {
void lrcExp_004492a0();
void raceMethod_00453b54();
void raceMethod_00453ddb();
void raceMethod_00454728();
void raceMethod_00455870();
void raceMethod_004baee4();
void raceMethod_004bc43c();
void raceMethod_004beba0();
void lrcExp_0054474c();
void raceMethod_006890d8();
void raceMethod_0068d548();
void lrcExp_006934bc();
void raceMethod_0069bfe8();
void raceMethod_0069d14c();
void raceMethod_0069d538();
void lrcExp_006a8f60();
void raceMethod_0089a308();
void raceMethod_0089c56c();
void* lrcVt_009c4640[8] = {};
void* lrcVt_009c4660[8] = {};
void* lrcVt_009c4680[8] = {};
void* lrcVt_009c46a0[8] = {};
void* lrcVt_009c46c0[8] = {};
void* lrcVt_009c46e0[8] = {};
void* lrcVt_009c4700[8] = {};
void* lrcVt_009c4720[8] = {};
void* lrcVt_009c4870[8] = {};
void* lrcVt_009c4890[8] = {};
void* lrcVt_009c4b28[8] = {};
void* lrcVt_009c4f00[8] = {};
void* lrcVt_009c4f40[8] = {};
void* lrcVt_009c4f60[8] = {};
void* lrcVt_009c4f80[8] = {};
void* lrcVt_009c4fa0[8] = {};
void* lrcVt_009c4fc0[8] = {};
void* lrcVt_009c4fe0[8] = {};
void* lrcVt_009c5b00[15] = {};
void* lrcVt_009c5b3c[3] = {};
void* lrcVt_009c5b48[3] = {};
void* lrcVt_009c5b54[8] = {};
void* lrcVt_009e7ee0[32] = {};
void* lrcVt_009ec560[32] = {};
void* lrcVt_00a21e60[11] = {};
void* lrcVt_00a21e8c[11] = {};
void* lrcVt_00a21eb8[11] = {};
void* lrcVt_00a21ee4[14] = {};
void* lrcVt_00a22820[8] = {};
void* lrcVt_00a22840[8] = {};
void* lrcVt_00a22bb8[14] = {};
}
#include "RaceStateCallbacks.h"
#include "RaceTiler.h"
#include "RaceMeshResources.h"
#include "RaceSceneModels.h"
#include "RaceMeshStreams.h"
#include "RaceCameraMotion.h"
#include "RaceWidgetEvents.h"
#include "RaceActorCallbacks.h"
#include "RaceNetworkSession.h"
#include "RaceTextureLifetime.h"
#include "RaceEventHub.h"
#include "RaceFolderSelector.h"
#include "RaceWidgetProperties.h"
#include "RaceCameraState.h"
#include "RaceFinish.h"
#include "RaceResourceCleanup.h"
#include "RaceModelReader.h"
#include "RaceModelSubmission.h"
#include "RaceCameraSettings.h"
#include "RaceCameraAim.h"
#include "RaceCarConfiguration.h"
#include "RaceTrafficFactory.h"
#include "RaceTrafficController.h"
#include "RaceTilerDrawing.h"
using lrc::game::ai_strategy::strategyReleaseSharedFlag;
using lrc::game::ai_strategy::strategySharedFlagFree;

static auto const raceCallback_00453994 = &lrcTarget_00453994;
static auto const raceCallback_00899a74 = &initializeReference;
static auto const raceCallback_00899a80 = &releaseBoneTable;
static auto const raceCallback_00899aac = &releaseBoneScratch;

extern "C" __declspec(naked) void raceMethod_00453b54() {
    __asm {
        push ebp //00453b54
        mov ebp, esp //00453b55
        push -1 //00453b57
        push 0 //00453b59
        xor eax, eax //00453b5e
        push eax //00453b64
        sub esp, 0x13c //00453b6c
        mov dword ptr [ebp - 0x10], esp //00453b72
        mov dword ptr [ebp - 0x3c], edi //00453b75
        mov dword ptr [ebp - 0x38], esi //00453b78
        mov dword ptr [ebp - 0x34], ebx //00453b7b
        mov dword ptr [ebp - 0x14], ecx //00453b7e
        xor esi, esi //00453b81
        fld dword ptr [raceFactor_0_0f] //00453b83
L_00453b89:
        lea ebx, [esi + esi*4] //00453b89
        mov eax, dword ptr [ebp - 0x14] //00453b8c
        fild dword ptr [eax] //00453b8f
        fstp dword ptr [eax + ebx*4 + 8] //00453b91
        fst dword ptr [eax + ebx*4 + 0xc] //00453b95
        mov eax, dword ptr [eax + 0xfcc] //00453b99
        test al, 1 //00453b9f
        jne L_004546c9 //00453ba1
L_00453ba7:
        test al, 2 //00453ba7
        jne L_00454669 //00453ba9
L_00453baf:
        inc esi //00453baf
        cmp esi, 0x64 //00453bb0
        jl L_00453b89 //00453bb3
        fstp st //00453bb5
        mov eax, dword ptr [ebp - 0x14] //00453bb7
        mov edx, dword ptr [eax + 0xfbc] //00453bba
        mov ecx, dword ptr [edx + 0x24] //00453bc0
        test ecx, ecx //00453bc3
        je L_004545ae //00453bc5
        lea ebx, [ebp - 0xd0] //00453bcb
        push dword ptr [eax + 0xfc4] //00453bd1
        push dword ptr [edx + 0x28] //00453bd7
        push ebx //00453bda
        call lrcTarget_0043d11c //00453bdb
        fld dword ptr [ebp - 0xd0] //00453be0
        fld st //00453be6
        fmul st, st //00453be8
        fld dword ptr [ebp - 0xcc] //00453bea
        fld st //00453bf0
        fmul st, st //00453bf2
        fld dword ptr [ebp - 0xc8] //00453bf4
        fxch st(1) //00453bfa
        faddp st(3), st //00453bfc
        fld st //00453bfe
        fmul st, st //00453c00
        faddp st(3), st //00453c02
        fxch st(2) //00453c04
        fsqrt //00453c06
        fld dword ptr [raceFactor_0_0f] //00453c08
        fcom st(1) //00453c0e
        fnstsw ax //00453c10
        sahf //00453c12
        fstp dword ptr [ebp - 0x28] //00453c13
        je L_00454595 //00453c16
        fdiv st(3), st //00453c1c
        fdiv st(1), st //00453c1e
        fxch st(3) //00453c20
        fstp dword ptr [ebp - 0x28] //00453c22
        fxch st(2) //00453c25
        fdivp st(1), st //00453c27
L_00453c29:
        fld dword ptr [ebp - 0x28] //00453c29
        mov eax, dword ptr [ebp - 0x14] //00453c2c
        mov edx, dword ptr [eax + 0xfbc] //00453c2f
        fmul dword ptr [eax + 0xfa8] //00453c35
        mov ecx, dword ptr [edx + 0x24] //00453c3b
        fxch st(2) //00453c3e
        fmul dword ptr [eax + 0xfac] //00453c40
        faddp st(2), st //00453c46
        fmul dword ptr [eax + 0xfb0] //00453c48
        faddp st(1), st //00453c4e
        fstp dword ptr [ebp - 0x28] //00453c50
        fld dword ptr [ecx + 0x20] //00453c53
        fstp dword ptr [ebp - 0x20] //00453c56
L_00453c59:
        xor edi, edi //00453c59
        call lrcTarget_004deab4 //00453c5b
        test eax, eax //00453c60
        jle L_00453fe8 //00453c62
L_00453c68:
        mov ecx, edi //00453c68
        call lrcTarget_004deaa0 //00453c6a
        mov ebx, eax //00453c6f
        test ebx, ebx //00453c71
        je L_00453c7d //00453c73
        mov esi, dword ptr [ebx + 0x94] //00453c75
        jmp L_00453c7f //00453c7b
L_00453c7d:
        xor esi, esi //00453c7d
L_00453c7f:
        test esi, esi //00453c7f
        je L_00453ddb //00453c81
        mov edx, dword ptr [ebp - 0x14] //00453c87
        mov edx, dword ptr [edx + 0xfbc] //00453c8a
        cmp esi, edx //00453c90
        je L_00453ddb //00453c92
        mov eax, dword ptr [edx + 0x24] //00453c98
        test eax, eax //00453c9b
        je L_004544f0 //00453c9d
        cmp eax, dword ptr [esi + 0x24] //00453ca3
        je L_00453cf7 //00453ca6
        mov ecx, dword ptr [edx + 0x28] //00453ca8
        test ecx, ecx //00453cab
        jl L_00453ddb //00453cad
        cmp dword ptr [esi + 0x28], 0 //00453cb3
        jl L_00453ddb //00453cb7
        mov edx, dword ptr [eax + 8] //00453cbd
        mov ecx, dword ptr [edx + ecx*4] //00453cc0
        mov edx, dword ptr [ecx] //00453cc3
        call dword ptr [edx + 0x24] //00453cc5
        mov dword ptr [ebp - 0x2c], eax //00453cc8
        mov edx, dword ptr [esi + 0x24] //00453ccb
        mov eax, dword ptr [esi + 0x28] //00453cce
        mov edx, dword ptr [edx + 8] //00453cd1
        mov ecx, dword ptr [edx + eax*4] //00453cd4
        mov edx, dword ptr [ecx] //00453cd7
        call dword ptr [edx + 0x24] //00453cd9
        mov edx, dword ptr [ebp - 0x2c] //00453cdc
        test edx, edx //00453cdf
        jl L_00453ddb //00453ce1
        test eax, eax //00453ce7
        jl L_00453ddb //00453ce9
        cmp edx, eax //00453cef
        jne L_00453ddb //00453cf1
L_00453cf7:
        mov ebx, dword ptr [ebx + 0x94] //00453cf7
        mov ecx, dword ptr [ebx + 8] //00453cfd
        mov eax, dword ptr [ecx] //00453d00
        lea edx, [ebp - 0x13c] //00453d02
        push edx //00453d08
        call dword ptr [eax] //00453d09
        mov eax, dword ptr [ebp - 0x14] //00453d0b
        mov eax, dword ptr [eax + 0xfbc] //00453d0e
        mov ecx, dword ptr [eax + 0x24] //00453d14
        test ecx, ecx //00453d17
        je L_0045452e //00453d19
        lea edx, [ebp - 0xdc] //00453d1f
        push dword ptr [eax + 0x2c] //00453d25
        push dword ptr [eax + 0x28] //00453d28
        push edx //00453d2b
        call lrcTarget_0043d11c //00453d2c
        fld dword ptr [raceFactor_0_0f] //00453d31
        fld dword ptr [ebp - 0xd8] //00453d37
        fmul st, st(1) //00453d3d
        fld dword ptr [ebp - 0xd4] //00453d3f
        fld st //00453d45
        fsubr st, st(2) //00453d47
        fxch st(1) //00453d49
        fmul st, st(3) //00453d4b
        fld dword ptr [ebp - 0xdc] //00453d4d
        fld st //00453d53
        fmul st, st(5) //00453d55
        fsubp st(2), st //00453d57
        fsubrp st(3), st //00453d59
L_00453d5b:
        fld st(1) //00453d5b
        fmul st, st //00453d5d
        fld st(1) //00453d5f
        fmul st, st //00453d61
        faddp st(1), st //00453d63
        fld st(3) //00453d65
        fmul st, st //00453d67
        faddp st(1), st //00453d69
        fsqrt //00453d6b
        fcom st(4) //00453d6d
        fnstsw ax //00453d6f
        sahf //00453d71
        je L_0045450f //00453d72
        fstp st(4) //00453d78
        fxch st(1) //00453d7a
        fdiv st, st(3) //00453d7c
        fxch st(1) //00453d7e
        fdiv st, st(3) //00453d80
        fxch st(3) //00453d82
        fdivp st(2), st //00453d84
        fstp dword ptr [ebp - 0xc4] //00453d86
        fxch st(1) //00453d8c
        fstp dword ptr [ebp - 0xc0] //00453d8e
        fstp dword ptr [ebp - 0xbc] //00453d94
L_00453d9a:
        mov ecx, dword ptr [ebx + 8] //00453d9a
        mov eax, dword ptr [ecx] //00453d9d
        call dword ptr [eax + 0x8c] //00453d9f
        mov ecx, eax //00453da5
        lea eax, [ebp - 0x13c] //00453da7
        lea edx, [ebp - 0xc4] //00453dad
        push edx //00453db3
        push eax //00453db4
        push ecx //00453db5
        mov ecx, dword ptr [ebp - 0x14] //00453db6
        push dword ptr [ebx + 0xc] //00453db9
        lea ebx, [ebp - 0xb8] //00453dbc
        push ebx //00453dc2
        call raceMethod_00454728 //00453dc3
        mov edx, dword ptr [ebp - 0xb8] //00453dc8
        mov eax, dword ptr [ebp - 0xb4] //00453dce
        cmp edx, eax //00453dd4
        mov dword ptr [ebp - 0x18], eax //00453dd6
        jle L_00453dee //00453dd9
L_00453ddb:
        inc edi //00453ddb
        call lrcTarget_004deab4 //00453ddc
        cmp edi, eax //00453de1
        jl L_00453c68 //00453de3
        jmp L_00453fe8 //00453de9
L_00453dee:
        fld dword ptr [raceFactor_0_0f] //00453dee
        cmp edx, eax //00453df4
        fld dword ptr [raceFactor_0_0f] //00453df6
        jg L_008a8cb2 //00453dfc
L_00453e02:
        lea ecx, [edx + edx*4] //00453e02
        mov ebx, dword ptr [ebp - 0x14] //00453e05
        inc edx //00453e08
        fld dword ptr [ebx + ecx*4 + 8] //00453e09
        fcom st(2) //00453e0d
        fnstsw ax //00453e0f
        sahf //00453e11
        jbe L_00453e16 //00453e12
        fst st(2) //00453e14
L_00453e16:
        fstp st //00453e16
        fld dword ptr [ebx + ecx*4 + 0x7d8] //00453e18
        fcom st(1) //00453e1f
        fnstsw ax //00453e21
        sahf //00453e23
        mov eax, dword ptr [ebp - 0x18] //00453e24
        jae L_00453e2b //00453e27
        fst st(1) //00453e29
L_00453e2b:
        fstp st //00453e2b
        cmp edx, eax //00453e2d
        jle L_00453e02 //00453e2f
        fld dword ptr [raceFactor_0_0f] //00453e31
        fcomp st(2) //00453e37
        fxch st(1) //00453e39
        fstp st //00453e3b
        fnstsw ax //00453e3d
        sahf //00453e3f
        jb L_00453e53 //00453e40
        fld dword ptr [raceFactor_0_0f] //00453e42
        fcomp st(1) //00453e48
        fnstsw ax //00453e4a
        sahf //00453e4c
        ja L_00453e53 //00453e4d
        fstp st //00453e4f
        jmp L_00453ddb //00453e51
L_00453e53:
        fstp st //00453e53
        mov ecx, dword ptr [esi + 8] //00453e55
        mov edx, dword ptr [ecx] //00453e58
        lea eax, [ebp - 0x10c] //00453e5a
        push eax //00453e60
        call dword ptr [edx + 4] //00453e61
        mov eax, ebx //00453e64
        mov edx, dword ptr [eax + 0xfbc] //00453e66
        cmp dword ptr [edx + 0x24], 0 //00453e6c
        je L_00453f31 //00453e70
        lea eax, [ebp - 0x100] //00453e76
        mov ecx, dword ptr [esi + 0x24] //00453e7c
        push dword ptr [esi + 0x2c] //00453e7f
        push dword ptr [esi + 0x28] //00453e82
        push eax //00453e85
        call lrcTarget_0043d11c //00453e86
        fld dword ptr [ebp - 0x100] //00453e8b
        fld st //00453e91
        fmul st, st //00453e93
        fld dword ptr [ebp - 0xfc] //00453e95
        fld st //00453e9b
        fmul st, st //00453e9d
        fld dword ptr [ebp - 0xf8] //00453e9f
        fxch st(1) //00453ea5
        faddp st(3), st //00453ea7
        fld st //00453ea9
        fmul st, st //00453eab
        faddp st(3), st //00453ead
        fxch st(2) //00453eaf
        fsqrt //00453eb1
        fld dword ptr [raceFactor_0_0f] //00453eb3
        fcom st(1) //00453eb9
        fnstsw ax //00453ebb
        sahf //00453ebd
        fstp dword ptr [ebp - 0x30] //00453ebe
        je L_004544d7 //00453ec1
        fdiv st(3), st //00453ec7
        fdiv st(1), st //00453ec9
        fxch st(3) //00453ecb
        fstp dword ptr [ebp - 0x30] //00453ecd
        fxch st(2) //00453ed0
        fdivp st(1), st //00453ed2
L_00453ed4:
        fld dword ptr [ebp - 0x30] //00453ed4
        fmul dword ptr [ebp - 0x10c] //00453ed7
        fxch st(2) //00453edd
        fmul dword ptr [ebp - 0x108] //00453edf
        faddp st(2), st //00453ee5
        fmul dword ptr [ebp - 0x104] //00453ee7
        faddp st(1), st //00453eed
        fsub dword ptr [ebp - 0x28] //00453eef
        fstp dword ptr [ebp - 0x30] //00453ef2
L_00453ef5:
        mov eax, dword ptr [esi] //00453ef5
        mov ecx, esi //00453ef7
        call dword ptr [eax + 0x34] //00453ef9
        add esp, -0x14 //00453efc
        lea eax, [ebp - 0xb8] //00453eff
        mov ecx, dword ptr [ebp - 0x14] //00453f05
        mov dword ptr [esp], eax //00453f08
        fsub dword ptr [ecx + 0xfc4] //00453f0b
        fstp dword ptr [esp + 4] //00453f11
        mov dword ptr [esp + 8], esi //00453f15
        fld dword ptr [ebp - 0x30] //00453f19
        fstp dword ptr [esp + 0xc] //00453f1c
        fld dword ptr [ebp - 0x20] //00453f20
        fstp dword ptr [esp + 0x10] //00453f23
        call ApplyAIPathPenalty //00453f27
        jmp L_00453ddb //00453f2c
L_00453f31:
        call lrcTarget_004566a0 //00453f31
        mov ebx, eax //00453f36
        mov edx, dword ptr [esi] //00453f38
        mov ecx, esi //00453f3a
        call dword ptr [edx + 0x34] //00453f3c
        fstp dword ptr [ebp - 0x30] //00453f3f
        mov edx, dword ptr [esi] //00453f42
        mov ecx, esi //00453f44
        call dword ptr [edx + 0x30] //00453f46
        add esp, -0xc //00453f49
        lea edx, [ebp - 0x148] //00453f4c
        mov ecx, ebx //00453f52
        mov dword ptr [esp], edx //00453f54
        fld dword ptr [ebp - 0x30] //00453f57
        fstp dword ptr [esp + 4] //00453f5a
        mov dword ptr [esp + 8], eax //00453f5e
        call writeRoadTangent //00453f62
        fld dword ptr [ebp - 0x148] //00453f67
        fld st //00453f6d
        fmul st, st //00453f6f
        fld dword ptr [ebp - 0x144] //00453f71
        fld st //00453f77
        fmul st, st //00453f79
        fld dword ptr [ebp - 0x140] //00453f7b
        fxch st(1) //00453f81
        faddp st(3), st //00453f83
        fld st //00453f85
        fmul st, st //00453f87
        faddp st(3), st //00453f89
        fxch st(2) //00453f8b
        fsqrt //00453f8d
        fld dword ptr [raceFactor_0_0f] //00453f8f
        fcom st(1) //00453f95
        fnstsw ax //00453f97
        sahf //00453f99
        fstp dword ptr [ebp - 0x30] //00453f9a
        je L_00453fd2 //00453f9d
        fdiv st(3), st //00453f9f
        fdiv st(1), st //00453fa1
        fxch st(3) //00453fa3
        fstp dword ptr [ebp - 0x30] //00453fa5
        fxch st(2) //00453fa8
        fdivp st(1), st //00453faa
L_00453fac:
        fld dword ptr [ebp - 0x30] //00453fac
        fmul dword ptr [ebp - 0x10c] //00453faf
        fxch st(2) //00453fb5
        fmul dword ptr [ebp - 0x108] //00453fb7
        faddp st(2), st //00453fbd
        fmul dword ptr [ebp - 0x104] //00453fbf
        faddp st(1), st //00453fc5
        fsub dword ptr [ebp - 0x28] //00453fc7
        fstp dword ptr [ebp - 0x30] //00453fca
        jmp L_00453ef5 //00453fcd
L_00453fd2:
        fstp st(1) //00453fd2
        fstp st(1) //00453fd4
        fstp st(1) //00453fd6
        fstp st //00453fd8
        fld dword ptr [raceFactor_0_0f] //00453fda
        fld dword ptr [raceFactor_0_0f] //00453fe0
        jmp L_00453fac //00453fe6
L_00453fe8:
        mov eax, dword ptr [ebp - 0x14] //00453fe8
        mov edx, dword ptr [eax + 0xfbc] //00453feb
        cmp dword ptr [edx + 0x24], 0 //00453ff1
        je L_0045446d //00453ff5
        mov edx, dword ptr [raceEditor + 0x4428] //00453ffb
        mov eax, 0 //00454001
        mov dword ptr [ebp - 0xa8], eax //00454006
        mov dword ptr [ebp - 0xac], eax //0045400c
        mov dword ptr [ebp - 0xb0], eax //00454012
        mov dword ptr [ebp - 0xa4], edx //00454018
        mov dword ptr [ebp - 4], 0 //0045401e
        mov eax, dword ptr [ebp - 0x14] //00454025
        mov ebx, dword ptr [eax + 0xfbc] //00454028
        mov ecx, dword ptr [ebx + 8] //0045402e
        add ecx, 0x180 //00454031
        lea edx, [ebp - 0xb0] //00454037
        push 0x43480000 //0045403d
        call queryRaceTraffic //00454042
        mov eax, dword ptr [ebp - 0x14] //00454047
        mov ecx, dword ptr [eax + 0xfbc] //0045404a
        mov edx, dword ptr [ecx + 0x24] //00454050
        mov dword ptr [ebp - 0x2c], edx //00454053
        xor esi, esi //00454056
        cmp dword ptr [ebp - 0xac], 0 //00454058
        jle L_00454251 //0045405f
L_00454065:
        lea ebx, [esi + esi] //00454065
        add ebx, ebx //00454068
        sub ebx, esi //0045406a
        add ebx, ebx //0045406c
        add ebx, ebx //0045406e
        lea edi, [ebx + ebx] //00454070
        add edi, edi //00454073
        add edi, edi //00454075
        sub edi, ebx //00454077
        mov eax, dword ptr [ebp - 0xa8] //00454079
        lea ebx, [eax + edi] //0045407f
        lea edx, [eax + edi + 0x18] //00454082
        mov dword ptr [ebp - 0x18], eax //00454086
        mov eax, dword ptr [ebx + 0x3c] //00454089
        lea ecx, [ebp - 0x88] //0045408c
        mov dword ptr [ebp - 0x1c], edx //00454092
        lea edx, [ebp - 0x94] //00454095
        mov dword ptr [ebp - 0x88], eax //0045409b
        mov eax, dword ptr [ebx + 0x40] //004540a1
        mov dword ptr [ebp - 0x84], eax //004540a4
        mov eax, dword ptr [ebx + 0x44] //004540aa
        mov dword ptr [ebp - 0x80], eax //004540ad
        lea eax, [ebp - 0x68] //004540b0
        push eax //004540b3
        push edx //004540b4
        push ecx //004540b5
        mov ecx, dword ptr [ebp - 0x2c] //004540b6
        call FindGameCarPathParameter //004540b9
        lea edx, [ebp - 0x74] //004540be
        mov ecx, dword ptr [ebp - 0x2c] //004540c1
        push dword ptr [ebp - 0x68] //004540c4
        push eax //004540c7
        push edx //004540c8
        call lrcTarget_0043d11c //004540c9
        fld dword ptr [ebp - 0x94] //004540ce
        mov edx, dword ptr [ebp - 0x18] //004540d4
        fsub dword ptr [edi + edx + 0x3c] //004540d7
        fld st //004540db
        fmul st, st //004540dd
        fld dword ptr [ebp - 0x90] //004540df
        fsub dword ptr [edi + edx + 0x40] //004540e5
        fld dword ptr [ebp - 0x8c] //004540e9
        fxch st(1) //004540ef
        fmul st, st //004540f1
        faddp st(2), st //004540f3
        fsub dword ptr [edi + edx + 0x44] //004540f5
        fld st //004540f9
        fmul st, st //004540fb
        faddp st(2), st //004540fd
        fxch st(1) //004540ff
        fsqrt //00454101
        fld dword ptr [ebp - 0x6c] //00454103
        fld st //00454106
        fchs //00454108
        fld dword ptr [ebp - 0x74] //0045410a
        fxch st(1) //0045410d
        fmulp st(5), st //0045410f
        fmul st(3), st //00454111
        fxch st(3) //00454113
        faddp st(4), st //00454115
        fld dword ptr [raceFactor_0_0f] //00454117
        fxch st(4) //0045411d
        fcomp st(4) //0045411f
        fnstsw ax //00454121
        sahf //00454123
        jbe L_0045412c //00454124
        fxch st(1) //00454126
        fchs //00454128
        fxch st(1) //0045412a
L_0045412c:
        fld dword ptr [ebp - 0x70] //0045412c
        fmul st, st(4) //0045412f
        fld st(1) //00454131
        fsubr st, st(1) //00454133
        fxch st(2) //00454135
        fmul st, st(5) //00454137
        fld st(4) //00454139
        fmul st, st(6) //0045413b
        fsubp st(1), st //0045413d
        fxch st(1) //0045413f
        fsubp st(4), st //00454141
        fld st(1) //00454143
        fmul st, st //00454145
        fld st(1) //00454147
        fmul st, st //00454149
        faddp st(1), st //0045414b
        fld st(4) //0045414d
        fmul st, st //0045414f
        faddp st(1), st //00454151
        fsqrt //00454153
        fcom st(5) //00454155
        fxch st(5) //00454157
        fstp st //00454159
        fnstsw ax //0045415b
        sahf //0045415d
        je L_004544b2 //0045415e
        fxch st(1) //00454164
        fdiv st, st(4) //00454166
        fxch st(1) //00454168
        fdiv st, st(4) //0045416a
        fxch st(4) //0045416c
        fdivp st(3), st //0045416e
        fstp dword ptr [ebp - 0xa0] //00454170
        fxch st(2) //00454176
        fstp dword ptr [ebp - 0x9c] //00454178
        fstp dword ptr [ebp - 0x98] //0045417e
L_00454184:
        add esp, -0x14 //00454184
        lea eax, [ebp - 0x7c] //00454187
        mov edx, dword ptr [ebp - 0x1c] //0045418a
        mov dword ptr [esp], eax //0045418d
        mov ecx, dword ptr [ebp - 0x14] //00454190
        fstp dword ptr [esp + 4] //00454193
        mov dword ptr [esp + 8], ebx //00454197
        mov dword ptr [esp + 0xc], edx //0045419b
        lea ebx, [ebp - 0xa0] //0045419f
        mov dword ptr [esp + 0x10], ebx //004541a5
        call raceMethod_00454728 //004541a9
        mov eax, dword ptr [ebp - 0x7c] //004541ae
        cmp eax, dword ptr [ebp - 0x78] //004541b1
        jg L_0045423b //004541b4
        fld dword ptr [ebp - 0x6c] //004541ba
        fld st //004541bd
        fmul st, st //004541bf
        fld dword ptr [ebp - 0x74] //004541c1
        fld st //004541c4
        fmul st, st //004541c6
        fld dword ptr [ebp - 0x70] //004541c8
        fld st //004541cb
        fmul st, st //004541cd
        faddp st(2), st //004541cf
        fxch st(3) //004541d1
        faddp st(1), st //004541d3
        fsqrt //004541d5
        fld dword ptr [raceFactor_0_0f] //004541d7
        fcom st(1) //004541dd
        fnstsw ax //004541df
        sahf //004541e1
        je L_00454497 //004541e2
        fstp st //004541e8
        fdiv st(1), st //004541ea
        fdiv st(2), st //004541ec
        fdivp st(3), st //004541ee
L_004541f0:
        mov eax, dword ptr [ebp - 0x18] //004541f0
        add esp, -0x14 //004541f3
        lea edx, [ebp - 0x7c] //004541f6
        fmul dword ptr [edi + eax + 0x48] //004541f9
        mov ecx, dword ptr [ebp - 0x14] //004541fd
        fxch st(1) //00454200
        fmul dword ptr [edi + eax + 0x4c] //00454202
        faddp st(1), st //00454206
        fxch st(1) //00454208
        fmul dword ptr [edi + eax + 0x50] //0045420a
        faddp st(1), st //0045420e
        fsub dword ptr [ebp - 0x28] //00454210
        mov dword ptr [esp], edx //00454213
        fld dword ptr [ebp - 0x68] //00454216
        fsub dword ptr [ecx + 0xfc4] //00454219
        fstp dword ptr [esp + 4] //0045421f
        mov dword ptr [esp + 8], 0 //00454223
        fstp dword ptr [esp + 0xc] //0045422b
        fld dword ptr [ebp - 0x20] //0045422f
        fstp dword ptr [esp + 0x10] //00454232
        call ApplyAIPathPenalty //00454236
L_0045423b:
        inc esi //0045423b
        cmp esi, dword ptr [ebp - 0xac] //0045423c
        jl L_00454065 //00454242
        mov eax, dword ptr [ebp - 0x14] //00454248
        mov ecx, dword ptr [eax + 0xfbc] //0045424b
L_00454251:
        mov eax, dword ptr [ecx + 0x28] //00454251
        test eax, eax //00454254
        mov dword ptr [ebp - 0x24], eax //00454256
        jl L_00454450 //00454259
        mov edx, dword ptr [ecx + 0x24] //0045425f
        cmp eax, dword ptr [edx + 4] //00454262
        jge L_00454450 //00454265
        mov ecx, dword ptr [edx + 0x18] //0045426b
        mov edx, dword ptr [ebp - 0x14] //0045426e
        mov ebx, eax //00454271
        fild dword ptr [edx] //00454273
        fadd dword ptr [edx + 0xfc4] //00454275
        fcomp dword ptr [ecx + ebx*4] //0045427b
        fnstsw ax //0045427e
        sahf //00454280
        jbe L_00454450 //00454281
        mov eax, ebx //00454287
        lea edx, [eax + eax] //00454289
        add edx, edx //0045428c
        mov dword ptr [ebp - 0x2c], edx //0045428e
L_00454291:
        call lrcTarget_0043d018 //00454291
        mov dword ptr [ebp - 0x18], eax //00454296
        mov eax, dword ptr [ebp - 0x14] //00454299
        mov edx, dword ptr [eax + 0xfbc] //0045429c
        mov ebx, dword ptr [edx + 0x24] //004542a2
        mov edi, dword ptr [ebx + 8] //004542a5
        mov esi, dword ptr [ebp - 0x2c] //004542a8
        mov ecx, dword ptr [esi + edi] //004542ab
        mov eax, dword ptr [ecx] //004542ae
        call dword ptr [eax + 0x24] //004542b0
        mov dword ptr [ebp - 0x1c], eax //004542b3
        test eax, eax //004542b6
        jl L_00454414 //004542b8
        xor esi, esi //004542be
        mov eax, dword ptr [ebp - 0x18] //004542c0
        mov eax, dword ptr [eax + 0x50] //004542c3
        mov edx, dword ptr [ebp - 0x1c] //004542c6
        add edx, edx //004542c9
        add edx, edx //004542cb
        add edx, edx //004542cd
        add edx, edx //004542cf
        add eax, edx //004542d1
        mov dword ptr [ebp - 0x1c], edx //004542d3
        cmp dword ptr [eax + 4], 0 //004542d6
        jle L_00454414 //004542da
L_004542e0:
        lea edx, [esi + esi] //004542e0
        add edx, edx //004542e3
        lea ebx, [edx + edx] //004542e5
        add ebx, ebx //004542e8
        add ebx, ebx //004542ea
        sub ebx, edx //004542ec
        mov edx, dword ptr [eax + 8] //004542ee
        fld dword ptr [ebx + edx + 0x14] //004542f1
        fld dword ptr [ebx + edx + 0xc] //004542f5
        fld dword ptr [raceFactor_0_3f] //004542f9
        fld dword ptr [raceFactor_neg0_15f] //004542ff
        fadd st, st(3) //00454305
        fsub st, st(2) //00454307
        fdiv st, st(1) //00454309
        fnstcw word ptr [ebp - 0x5c] //0045430b
        movzx eax, word ptr [ebp - 0x5c] //0045430e
        and eax, 0xfffff3ff //00454312
        or eax, 0x400 //00454317
        mov dword ptr [ebp - 0x54], eax //0045431c
        fldcw word ptr [ebp - 0x54] //0045431f
        frndint //00454322
        fldcw word ptr [ebp - 0x5c] //00454324
        fld dword ptr [raceFactor_0_15f] //00454327
        faddp st(4), st //0045432d
        fxch st(2) //0045432f
        faddp st(3), st //00454331
        fdivp st(2), st //00454333
        fxch st(1) //00454335
        fchs //00454337
        fnstcw word ptr [ebp - 0x5c] //00454339
        movzx eax, word ptr [ebp - 0x5c] //0045433c
        and eax, 0xfffff3ff //00454340
        or eax, 0x400 //00454345
        mov dword ptr [ebp - 0x54], eax //0045434a
        fldcw word ptr [ebp - 0x54] //0045434d
        frndint //00454350
        fldcw word ptr [ebp - 0x5c] //00454352
        fchs //00454355
        fld dword ptr [raceFactor_5e01f] //00454357
        fadd st(2), st //0045435d
        fxch st(2) //0045435f
        fnstcw word ptr [ebp - 0x5c] //00454361
        movzx eax, word ptr [ebp - 0x5c] //00454364
        or eax, 0xc00 //00454368
        mov dword ptr [ebp - 0x54], eax //0045436d
        fldcw word ptr [ebp - 0x54] //00454370
        fistp dword ptr [ebp - 0x4c] //00454373
        fldcw word ptr [ebp - 0x5c] //00454376
        mov ecx, dword ptr [ebp - 0x4c] //00454379
        faddp st(1), st //0045437c
        fnstcw word ptr [ebp - 0x5c] //0045437e
        movzx eax, word ptr [ebp - 0x5c] //00454381
        or eax, 0xc00 //00454385
        mov dword ptr [ebp - 0x54], eax //0045438a
        fldcw word ptr [ebp - 0x54] //0045438d
        fistp dword ptr [ebp - 0x4c] //00454390
        fldcw word ptr [ebp - 0x5c] //00454393
        mov eax, dword ptr [ebp - 0x4c] //00454396
        test ecx, ecx //00454399
        mov dword ptr [ebp - 0x64], ecx //0045439b
        mov dword ptr [ebp - 0x60], eax //0045439e
        jl L_00454489 //004543a1
L_004543a7:
        mov eax, dword ptr [ebp - 0x60] //004543a7
        cmp eax, 0x64 //004543aa
        jl L_004543bb //004543ad
        mov eax, 0x63 //004543af
        mov dword ptr [ebp - 0x60], 0x63 //004543b4
L_004543bb:
        cmp ecx, eax //004543bb
        jge L_00454401 //004543bd
        mov ecx, dword ptr [ebp - 0x14] //004543bf
        mov edi, dword ptr [ecx + 0xfbc] //004543c2
        mov eax, dword ptr [edi + 0x24] //004543c8
        mov eax, dword ptr [eax + 0x18] //004543cb
        add esp, -0x14 //004543ce
        lea edi, [ebp - 0x64] //004543d1
        mov dword ptr [esp], edi //004543d4
        fld dword ptr [ebx + edx + 0x18] //004543d7
        fsub dword ptr [ecx + 0xfc4] //004543db
        mov edx, dword ptr [ebp - 0x2c] //004543e1
        xor ebx, ebx //004543e4
        fadd dword ptr [edx + eax] //004543e6
        fstp dword ptr [esp + 4] //004543e9
        mov dword ptr [esp + 8], ebx //004543ed
        mov dword ptr [esp + 0xc], ebx //004543f1
        fld dword ptr [ebp - 0x20] //004543f5
        fstp dword ptr [esp + 0x10] //004543f8
        call ApplyAIPathPenalty //004543fc
L_00454401:
        inc esi //00454401
        mov eax, dword ptr [ebp - 0x18] //00454402
        mov eax, dword ptr [eax + 0x50] //00454405
        add eax, dword ptr [ebp - 0x1c] //00454408
        cmp esi, dword ptr [eax + 4] //0045440b
        jl L_004542e0 //0045440e
L_00454414:
        mov ecx, dword ptr [ebp - 0x24] //00454414
        inc ecx //00454417
        mov eax, dword ptr [ebp - 0x14] //00454418
        mov dword ptr [ebp - 0x24], ecx //0045441b
        mov edx, dword ptr [eax + 0xfbc] //0045441e
        mov eax, dword ptr [edx + 0x24] //00454424
        cmp ecx, dword ptr [eax + 4] //00454427
        jge L_00454450 //0045442a
        mov ebx, dword ptr [eax + 0x18] //0045442c
        mov edx, ecx //0045442f
        lea esi, [edx + edx] //00454431
        add esi, esi //00454434
        mov ecx, dword ptr [ebp - 0x14] //00454436
        mov dword ptr [ebp - 0x2c], esi //00454439
        fild dword ptr [ecx] //0045443c
        fadd dword ptr [ecx + 0xfc4] //0045443e
        fcomp dword ptr [ebx + esi] //00454444
        fnstsw ax //00454447
        sahf //00454449
        ja L_00454291 //0045444a
L_00454450:
        mov dword ptr [ebp - 4], 0xffffffff //00454450
        mov eax, dword ptr [ebp - 0xa8] //00454457
        test eax, eax //0045445d
        je L_0045446d //0045445f
        mov ecx, dword ptr [ebp - 0xa4] //00454461
        mov edx, dword ptr [ecx] //00454467
        push eax //00454469
        call dword ptr [edx + 0x24] //0045446a
L_0045446d:
        mov eax, 1 //0045446d
        mov edi, dword ptr [ebp - 0x3c] //00454472
        mov esi, dword ptr [ebp - 0x38] //00454475
        mov ebx, dword ptr [ebp - 0x34] //00454478
        mov ecx, dword ptr [ebp - 0xc] //0045447b
        mov esp, ebp //00454485
        pop ebp //00454487
        ret //00454488
L_00454489:
        xor ecx, ecx //00454489
        mov dword ptr [ebp - 0x64], 0 //0045448b
        jmp L_004543a7 //00454492
L_00454497:
        fstp st(2) //00454497
        fstp st //00454499
        fstp st(1) //0045449b
        fstp st(1) //0045449d
        fld dword ptr [raceFactor_0_0f] //0045449f
        fld dword ptr [raceFactor_0_0f] //004544a5
        fxch st(2) //004544ab
        jmp L_004541f0 //004544ad
L_004544b2:
        fstp st(1) //004544b2
        fstp st //004544b4
        fstp st(1) //004544b6
        fstp st(1) //004544b8
        xor eax, eax //004544ba
        xor edx, edx //004544bc
        xor ecx, ecx //004544be
        mov dword ptr [ebp - 0xa0], eax //004544c0
        mov dword ptr [ebp - 0x9c], edx //004544c6
        mov dword ptr [ebp - 0x98], ecx //004544cc
        jmp L_00454184 //004544d2
L_004544d7:
        fstp st(1) //004544d7
        fstp st(1) //004544d9
        fstp st(1) //004544db
        fstp st //004544dd
        fld dword ptr [raceFactor_0_0f] //004544df
        fld dword ptr [raceFactor_0_0f] //004544e5
        jmp L_00453ed4 //004544eb
L_004544f0:
        mov ecx, dword ptr [ebx + 0x94] //004544f0
        mov edx, dword ptr [ecx] //004544f6
        call dword ptr [edx + 0x30] //004544f8
        mov edx, dword ptr [ebp - 0x14] //004544fb
        cmp eax, dword ptr [edx + 0xfc8] //004544fe
        jne L_00453ddb //00454504
        jmp L_00453cf7 //0045450a
L_0045450f:
        fstp st(3) //0045450f
        fstp st(1) //00454511
        fstp st //00454513
        fstp st //00454515
        fst dword ptr [ebp - 0xbc] //00454517
        fst dword ptr [ebp - 0xc0] //0045451d
        fstp dword ptr [ebp - 0xc4] //00454523
        jmp L_00453d9a //00454529
L_0045452e:
        call lrcTarget_004566a0 //0045452e
        mov dword ptr [ebp - 0x2c], eax //00454533
        mov eax, dword ptr [ebx] //00454536
        mov ecx, ebx //00454538
        call dword ptr [eax + 0x34] //0045453a
        fstp dword ptr [ebp - 0x30] //0045453d
        mov eax, dword ptr [ebx] //00454540
        mov ecx, ebx //00454542
        call dword ptr [eax + 0x30] //00454544
        add esp, -0xc //00454547
        lea edx, [ebp - 0xf4] //0045454a
        mov ecx, dword ptr [ebp - 0x2c] //00454550
        mov dword ptr [esp], edx //00454553
        fld dword ptr [ebp - 0x30] //00454556
        fstp dword ptr [esp + 4] //00454559
        mov dword ptr [esp + 8], eax //0045455d
        call writeRoadTangent //00454561
        fld dword ptr [raceFactor_0_0f] //00454566
        fld dword ptr [ebp - 0xf0] //0045456c
        fmul st, st(1) //00454572
        fld dword ptr [ebp - 0xec] //00454574
        fld st //0045457a
        fsubr st, st(2) //0045457c
        fxch st(1) //0045457e
        fmul st, st(3) //00454580
        fld dword ptr [ebp - 0xf4] //00454582
        fld st //00454588
        fmul st, st(5) //0045458a
        fsubp st(2), st //0045458c
        fsubrp st(3), st //0045458e
        jmp L_00453d5b //00454590
L_00454595:
        fstp st(1) //00454595
        fstp st(1) //00454597
        fstp st(1) //00454599
        fstp st //0045459b
        fld dword ptr [raceFactor_0_0f] //0045459d
        fld dword ptr [raceFactor_0_0f] //004545a3
        jmp L_00453c29 //004545a9
L_004545ae:
        call lrcTarget_004566a0 //004545ae
        lea ebx, [ebp - 0xe8] //004545b3
        mov edx, dword ptr [ebp - 0x14] //004545b9
        mov ecx, eax //004545bc
        push dword ptr [edx + 0xfc8] //004545be
        push dword ptr [edx + 0xfc4] //004545c4
        push ebx //004545ca
        call writeRoadTangent //004545cb
        fld dword ptr [ebp - 0xe8] //004545d0
        fld st //004545d6
        fmul st, st //004545d8
        fld dword ptr [ebp - 0xe4] //004545da
        fld st //004545e0
        fmul st, st //004545e2
        fld dword ptr [ebp - 0xe0] //004545e4
        fxch st(1) //004545ea
        faddp st(3), st //004545ec
        fld st //004545ee
        fmul st, st //004545f0
        faddp st(3), st //004545f2
        fxch st(2) //004545f4
        fsqrt //004545f6
        fld dword ptr [raceFactor_0_0f] //004545f8
        fcom st(1) //004545fe
        fnstsw ax //00454600
        sahf //00454602
        fstp dword ptr [ebp - 0x28] //00454603
        je L_00454653 //00454606
        fdiv st(3), st //00454608
        fdiv st(1), st //0045460a
        fxch st(3) //0045460c
        fstp dword ptr [ebp - 0x28] //0045460e
        fxch st(2) //00454611
        fdivp st(1), st //00454613
L_00454615:
        fld dword ptr [ebp - 0x28] //00454615
        mov eax, dword ptr [ebp - 0x14] //00454618
        fmul dword ptr [eax + 0xfa8] //0045461b
        fxch st(2) //00454621
        fmul dword ptr [eax + 0xfac] //00454623
        faddp st(2), st //00454629
        fmul dword ptr [eax + 0xfb0] //0045462b
        faddp st(1), st //00454631
        fstp dword ptr [ebp - 0x28] //00454633
        call lrcTarget_004566a0 //00454636
        mov edx, dword ptr [ebp - 0x14] //0045463b
        mov ecx, eax //0045463e
        push dword ptr [edx + 0xfc8] //00454640
        call lrcTarget_00456c1c //00454646
        fstp dword ptr [ebp - 0x20] //0045464b
        jmp L_00453c59 //0045464e
L_00454653:
        fstp st(1) //00454653
        fstp st(1) //00454655
        fstp st(1) //00454657
        fstp st //00454659
        fld dword ptr [raceFactor_0_0f] //0045465b
        fld dword ptr [raceFactor_0_0f] //00454661
        jmp L_00454615 //00454667
L_00454669:
        fstp st //00454669
        mov ecx, dword ptr [ebp - 0x14] //0045466b
        fld dword ptr [ecx + 0xfc4] //0045466e
        fnstcw word ptr [ebp - 0x5c] //00454674
        movzx eax, word ptr [ebp - 0x5c] //00454677
        or eax, 0xc00 //0045467b
        mov dword ptr [ebp - 0x54], eax //00454680
        fldcw word ptr [ebp - 0x54] //00454683
        fistp dword ptr [ebp - 0x4c] //00454686
        fldcw word ptr [ebp - 0x5c] //00454689
        mov eax, dword ptr [ebp - 0x4c] //0045468c
        push dword ptr [ecx + 4] //0045468f
        push dword ptr [ecx + 0xfc8] //00454692
        push -1 //00454698
        push eax //0045469a
        push esi //0045469b
        call FindAIPathObstruction //0045469c
        neg eax //004546a1
        mov dword ptr [ebp - 0x44], eax //004546a3
        fild dword ptr [ebp - 0x44] //004546a6
        mov eax, dword ptr [ebp - 0x14] //004546a9
        fstp dword ptr [eax + ebx*4 + 0x7d8] //004546ac
        fld dword ptr [raceFactor_0_0f] //004546b3
        mov dword ptr [eax + ebx*4 + 0x7dc], 0 //004546b9
        jmp L_00453baf //004546c4
L_004546c9:
        fstp st //004546c9
        mov ecx, dword ptr [ebp - 0x14] //004546cb
        fld dword ptr [ecx + 0xfc4] //004546ce
        fnstcw word ptr [ebp - 0x5c] //004546d4
        movzx eax, word ptr [ebp - 0x5c] //004546d7
        or eax, 0xc00 //004546db
        mov dword ptr [ebp - 0x54], eax //004546e0
        fldcw word ptr [ebp - 0x54] //004546e3
        fistp dword ptr [ebp - 0x4c] //004546e6
        fldcw word ptr [ebp - 0x5c] //004546e9
        mov eax, dword ptr [ebp - 0x4c] //004546ec
        push dword ptr [ecx] //004546ef
        push dword ptr [ecx + 0xfc8] //004546f1
        push 1 //004546f7
        push eax //004546f9
        push esi //004546fa
        call FindAIPathObstruction //004546fb
        mov dword ptr [ebp - 0x44], eax //00454700
        mov eax, dword ptr [ebp - 0x14] //00454703
        fild dword ptr [ebp - 0x44] //00454706
        fstp dword ptr [eax + ebx*4 + 8] //00454709
        fld dword ptr [raceFactor_0_0f] //0045470d
        mov dword ptr [eax + ebx*4 + 0xc], 0 //00454713
        mov eax, dword ptr [eax + 0xfcc] //0045471b
        jmp L_00453ba7 //00454721
L_008a8cb2:
        fstp st(1) //008a8cb2
        fstp st //008a8cb4
        jmp L_00453ddb //008a8cb6
    }
}

extern "C" __declspec(naked) void raceMethod_00453ddb() {
    __asm {
L_00453c68:
        mov ecx, edi //00453c68
        call lrcTarget_004deaa0 //00453c6a
        mov ebx, eax //00453c6f
        test ebx, ebx //00453c71
        je L_00453c7d //00453c73
        mov esi, dword ptr [ebx + 0x94] //00453c75
        jmp L_00453c7f //00453c7b
L_00453c7d:
        xor esi, esi //00453c7d
L_00453c7f:
        test esi, esi //00453c7f
        je L_00453ddb //00453c81
        mov edx, dword ptr [ebp - 0x14] //00453c87
        mov edx, dword ptr [edx + 0xfbc] //00453c8a
        cmp esi, edx //00453c90
        je L_00453ddb //00453c92
        mov eax, dword ptr [edx + 0x24] //00453c98
        test eax, eax //00453c9b
        je L_004544f0 //00453c9d
        cmp eax, dword ptr [esi + 0x24] //00453ca3
        je L_00453cf7 //00453ca6
        mov ecx, dword ptr [edx + 0x28] //00453ca8
        test ecx, ecx //00453cab
        jl L_00453ddb //00453cad
        cmp dword ptr [esi + 0x28], 0 //00453cb3
        jl L_00453ddb //00453cb7
        mov edx, dword ptr [eax + 8] //00453cbd
        mov ecx, dword ptr [edx + ecx*4] //00453cc0
        mov edx, dword ptr [ecx] //00453cc3
        call dword ptr [edx + 0x24] //00453cc5
        mov dword ptr [ebp - 0x2c], eax //00453cc8
        mov edx, dword ptr [esi + 0x24] //00453ccb
        mov eax, dword ptr [esi + 0x28] //00453cce
        mov edx, dword ptr [edx + 8] //00453cd1
        mov ecx, dword ptr [edx + eax*4] //00453cd4
        mov edx, dword ptr [ecx] //00453cd7
        call dword ptr [edx + 0x24] //00453cd9
        mov edx, dword ptr [ebp - 0x2c] //00453cdc
        test edx, edx //00453cdf
        jl L_00453ddb //00453ce1
        test eax, eax //00453ce7
        jl L_00453ddb //00453ce9
        cmp edx, eax //00453cef
        jne L_00453ddb //00453cf1
L_00453cf7:
        mov ebx, dword ptr [ebx + 0x94] //00453cf7
        mov ecx, dword ptr [ebx + 8] //00453cfd
        mov eax, dword ptr [ecx] //00453d00
        lea edx, [ebp - 0x13c] //00453d02
        push edx //00453d08
        call dword ptr [eax] //00453d09
        mov eax, dword ptr [ebp - 0x14] //00453d0b
        mov eax, dword ptr [eax + 0xfbc] //00453d0e
        mov ecx, dword ptr [eax + 0x24] //00453d14
        test ecx, ecx //00453d17
        je L_0045452e //00453d19
        lea edx, [ebp - 0xdc] //00453d1f
        push dword ptr [eax + 0x2c] //00453d25
        push dword ptr [eax + 0x28] //00453d28
        push edx //00453d2b
        call lrcTarget_0043d11c //00453d2c
        fld dword ptr [raceFactor_0_0f] //00453d31
        fld dword ptr [ebp - 0xd8] //00453d37
        fmul st, st(1) //00453d3d
        fld dword ptr [ebp - 0xd4] //00453d3f
        fld st //00453d45
        fsubr st, st(2) //00453d47
        fxch st(1) //00453d49
        fmul st, st(3) //00453d4b
        fld dword ptr [ebp - 0xdc] //00453d4d
        fld st //00453d53
        fmul st, st(5) //00453d55
        fsubp st(2), st //00453d57
        fsubrp st(3), st //00453d59
L_00453d5b:
        fld st(1) //00453d5b
        fmul st, st //00453d5d
        fld st(1) //00453d5f
        fmul st, st //00453d61
        faddp st(1), st //00453d63
        fld st(3) //00453d65
        fmul st, st //00453d67
        faddp st(1), st //00453d69
        fsqrt //00453d6b
        fcom st(4) //00453d6d
        fnstsw ax //00453d6f
        sahf //00453d71
        je L_0045450f //00453d72
        fstp st(4) //00453d78
        fxch st(1) //00453d7a
        fdiv st, st(3) //00453d7c
        fxch st(1) //00453d7e
        fdiv st, st(3) //00453d80
        fxch st(3) //00453d82
        fdivp st(2), st //00453d84
        fstp dword ptr [ebp - 0xc4] //00453d86
        fxch st(1) //00453d8c
        fstp dword ptr [ebp - 0xc0] //00453d8e
        fstp dword ptr [ebp - 0xbc] //00453d94
L_00453d9a:
        mov ecx, dword ptr [ebx + 8] //00453d9a
        mov eax, dword ptr [ecx] //00453d9d
        call dword ptr [eax + 0x8c] //00453d9f
        mov ecx, eax //00453da5
        lea eax, [ebp - 0x13c] //00453da7
        lea edx, [ebp - 0xc4] //00453dad
        push edx //00453db3
        push eax //00453db4
        push ecx //00453db5
        mov ecx, dword ptr [ebp - 0x14] //00453db6
        push dword ptr [ebx + 0xc] //00453db9
        lea ebx, [ebp - 0xb8] //00453dbc
        push ebx //00453dc2
        call raceMethod_00454728 //00453dc3
        mov edx, dword ptr [ebp - 0xb8] //00453dc8
        mov eax, dword ptr [ebp - 0xb4] //00453dce
        cmp edx, eax //00453dd4
        mov dword ptr [ebp - 0x18], eax //00453dd6
        jle L_00453dee //00453dd9
L_00453ddb:
        inc edi //00453ddb
        call lrcTarget_004deab4 //00453ddc
        cmp edi, eax //00453de1
        jl L_00453c68 //00453de3
        jmp L_00453fe8 //00453de9
L_00453dee:
        fld dword ptr [raceFactor_0_0f] //00453dee
        cmp edx, eax //00453df4
        fld dword ptr [raceFactor_0_0f] //00453df6
        jg L_008a8cb2 //00453dfc
L_00453e02:
        lea ecx, [edx + edx*4] //00453e02
        mov ebx, dword ptr [ebp - 0x14] //00453e05
        inc edx //00453e08
        fld dword ptr [ebx + ecx*4 + 8] //00453e09
        fcom st(2) //00453e0d
        fnstsw ax //00453e0f
        sahf //00453e11
        jbe L_00453e16 //00453e12
        fst st(2) //00453e14
L_00453e16:
        fstp st //00453e16
        fld dword ptr [ebx + ecx*4 + 0x7d8] //00453e18
        fcom st(1) //00453e1f
        fnstsw ax //00453e21
        sahf //00453e23
        mov eax, dword ptr [ebp - 0x18] //00453e24
        jae L_00453e2b //00453e27
        fst st(1) //00453e29
L_00453e2b:
        fstp st //00453e2b
        cmp edx, eax //00453e2d
        jle L_00453e02 //00453e2f
        fld dword ptr [raceFactor_0_0f] //00453e31
        fcomp st(2) //00453e37
        fxch st(1) //00453e39
        fstp st //00453e3b
        fnstsw ax //00453e3d
        sahf //00453e3f
        jb L_00453e53 //00453e40
        fld dword ptr [raceFactor_0_0f] //00453e42
        fcomp st(1) //00453e48
        fnstsw ax //00453e4a
        sahf //00453e4c
        ja L_00453e53 //00453e4d
        fstp st //00453e4f
        jmp L_00453ddb //00453e51
L_00453e53:
        fstp st //00453e53
        mov ecx, dword ptr [esi + 8] //00453e55
        mov edx, dword ptr [ecx] //00453e58
        lea eax, [ebp - 0x10c] //00453e5a
        push eax //00453e60
        call dword ptr [edx + 4] //00453e61
        mov eax, ebx //00453e64
        mov edx, dword ptr [eax + 0xfbc] //00453e66
        cmp dword ptr [edx + 0x24], 0 //00453e6c
        je L_00453f31 //00453e70
        lea eax, [ebp - 0x100] //00453e76
        mov ecx, dword ptr [esi + 0x24] //00453e7c
        push dword ptr [esi + 0x2c] //00453e7f
        push dword ptr [esi + 0x28] //00453e82
        push eax //00453e85
        call lrcTarget_0043d11c //00453e86
        fld dword ptr [ebp - 0x100] //00453e8b
        fld st //00453e91
        fmul st, st //00453e93
        fld dword ptr [ebp - 0xfc] //00453e95
        fld st //00453e9b
        fmul st, st //00453e9d
        fld dword ptr [ebp - 0xf8] //00453e9f
        fxch st(1) //00453ea5
        faddp st(3), st //00453ea7
        fld st //00453ea9
        fmul st, st //00453eab
        faddp st(3), st //00453ead
        fxch st(2) //00453eaf
        fsqrt //00453eb1
        fld dword ptr [raceFactor_0_0f] //00453eb3
        fcom st(1) //00453eb9
        fnstsw ax //00453ebb
        sahf //00453ebd
        fstp dword ptr [ebp - 0x30] //00453ebe
        je L_004544d7 //00453ec1
        fdiv st(3), st //00453ec7
        fdiv st(1), st //00453ec9
        fxch st(3) //00453ecb
        fstp dword ptr [ebp - 0x30] //00453ecd
        fxch st(2) //00453ed0
        fdivp st(1), st //00453ed2
L_00453ed4:
        fld dword ptr [ebp - 0x30] //00453ed4
        fmul dword ptr [ebp - 0x10c] //00453ed7
        fxch st(2) //00453edd
        fmul dword ptr [ebp - 0x108] //00453edf
        faddp st(2), st //00453ee5
        fmul dword ptr [ebp - 0x104] //00453ee7
        faddp st(1), st //00453eed
        fsub dword ptr [ebp - 0x28] //00453eef
        fstp dword ptr [ebp - 0x30] //00453ef2
L_00453ef5:
        mov eax, dword ptr [esi] //00453ef5
        mov ecx, esi //00453ef7
        call dword ptr [eax + 0x34] //00453ef9
        add esp, -0x14 //00453efc
        lea eax, [ebp - 0xb8] //00453eff
        mov ecx, dword ptr [ebp - 0x14] //00453f05
        mov dword ptr [esp], eax //00453f08
        fsub dword ptr [ecx + 0xfc4] //00453f0b
        fstp dword ptr [esp + 4] //00453f11
        mov dword ptr [esp + 8], esi //00453f15
        fld dword ptr [ebp - 0x30] //00453f19
        fstp dword ptr [esp + 0xc] //00453f1c
        fld dword ptr [ebp - 0x20] //00453f20
        fstp dword ptr [esp + 0x10] //00453f23
        call ApplyAIPathPenalty //00453f27
        jmp L_00453ddb //00453f2c
L_00453f31:
        call lrcTarget_004566a0 //00453f31
        mov ebx, eax //00453f36
        mov edx, dword ptr [esi] //00453f38
        mov ecx, esi //00453f3a
        call dword ptr [edx + 0x34] //00453f3c
        fstp dword ptr [ebp - 0x30] //00453f3f
        mov edx, dword ptr [esi] //00453f42
        mov ecx, esi //00453f44
        call dword ptr [edx + 0x30] //00453f46
        add esp, -0xc //00453f49
        lea edx, [ebp - 0x148] //00453f4c
        mov ecx, ebx //00453f52
        mov dword ptr [esp], edx //00453f54
        fld dword ptr [ebp - 0x30] //00453f57
        fstp dword ptr [esp + 4] //00453f5a
        mov dword ptr [esp + 8], eax //00453f5e
        call writeRoadTangent //00453f62
        fld dword ptr [ebp - 0x148] //00453f67
        fld st //00453f6d
        fmul st, st //00453f6f
        fld dword ptr [ebp - 0x144] //00453f71
        fld st //00453f77
        fmul st, st //00453f79
        fld dword ptr [ebp - 0x140] //00453f7b
        fxch st(1) //00453f81
        faddp st(3), st //00453f83
        fld st //00453f85
        fmul st, st //00453f87
        faddp st(3), st //00453f89
        fxch st(2) //00453f8b
        fsqrt //00453f8d
        fld dword ptr [raceFactor_0_0f] //00453f8f
        fcom st(1) //00453f95
        fnstsw ax //00453f97
        sahf //00453f99
        fstp dword ptr [ebp - 0x30] //00453f9a
        je L_00453fd2 //00453f9d
        fdiv st(3), st //00453f9f
        fdiv st(1), st //00453fa1
        fxch st(3) //00453fa3
        fstp dword ptr [ebp - 0x30] //00453fa5
        fxch st(2) //00453fa8
        fdivp st(1), st //00453faa
L_00453fac:
        fld dword ptr [ebp - 0x30] //00453fac
        fmul dword ptr [ebp - 0x10c] //00453faf
        fxch st(2) //00453fb5
        fmul dword ptr [ebp - 0x108] //00453fb7
        faddp st(2), st //00453fbd
        fmul dword ptr [ebp - 0x104] //00453fbf
        faddp st(1), st //00453fc5
        fsub dword ptr [ebp - 0x28] //00453fc7
        fstp dword ptr [ebp - 0x30] //00453fca
        jmp L_00453ef5 //00453fcd
L_00453fd2:
        fstp st(1) //00453fd2
        fstp st(1) //00453fd4
        fstp st(1) //00453fd6
        fstp st //00453fd8
        fld dword ptr [raceFactor_0_0f] //00453fda
        fld dword ptr [raceFactor_0_0f] //00453fe0
        jmp L_00453fac //00453fe6
L_00453fe8:
        mov eax, dword ptr [ebp - 0x14] //00453fe8
        mov edx, dword ptr [eax + 0xfbc] //00453feb
        cmp dword ptr [edx + 0x24], 0 //00453ff1
        je L_0045446d //00453ff5
        mov edx, dword ptr [raceEditor + 0x4428] //00453ffb
        mov eax, 0 //00454001
        mov dword ptr [ebp - 0xa8], eax //00454006
        mov dword ptr [ebp - 0xac], eax //0045400c
        mov dword ptr [ebp - 0xb0], eax //00454012
        mov dword ptr [ebp - 0xa4], edx //00454018
        mov dword ptr [ebp - 4], 0 //0045401e
        mov eax, dword ptr [ebp - 0x14] //00454025
        mov ebx, dword ptr [eax + 0xfbc] //00454028
        mov ecx, dword ptr [ebx + 8] //0045402e
        add ecx, 0x180 //00454031
        lea edx, [ebp - 0xb0] //00454037
        push 0x43480000 //0045403d
        call queryRaceTraffic //00454042
        mov eax, dword ptr [ebp - 0x14] //00454047
        mov ecx, dword ptr [eax + 0xfbc] //0045404a
        mov edx, dword ptr [ecx + 0x24] //00454050
        mov dword ptr [ebp - 0x2c], edx //00454053
        xor esi, esi //00454056
        cmp dword ptr [ebp - 0xac], 0 //00454058
        jle L_00454251 //0045405f
L_00454065:
        lea ebx, [esi + esi] //00454065
        add ebx, ebx //00454068
        sub ebx, esi //0045406a
        add ebx, ebx //0045406c
        add ebx, ebx //0045406e
        lea edi, [ebx + ebx] //00454070
        add edi, edi //00454073
        add edi, edi //00454075
        sub edi, ebx //00454077
        mov eax, dword ptr [ebp - 0xa8] //00454079
        lea ebx, [eax + edi] //0045407f
        lea edx, [eax + edi + 0x18] //00454082
        mov dword ptr [ebp - 0x18], eax //00454086
        mov eax, dword ptr [ebx + 0x3c] //00454089
        lea ecx, [ebp - 0x88] //0045408c
        mov dword ptr [ebp - 0x1c], edx //00454092
        lea edx, [ebp - 0x94] //00454095
        mov dword ptr [ebp - 0x88], eax //0045409b
        mov eax, dword ptr [ebx + 0x40] //004540a1
        mov dword ptr [ebp - 0x84], eax //004540a4
        mov eax, dword ptr [ebx + 0x44] //004540aa
        mov dword ptr [ebp - 0x80], eax //004540ad
        lea eax, [ebp - 0x68] //004540b0
        push eax //004540b3
        push edx //004540b4
        push ecx //004540b5
        mov ecx, dword ptr [ebp - 0x2c] //004540b6
        call FindGameCarPathParameter //004540b9
        lea edx, [ebp - 0x74] //004540be
        mov ecx, dword ptr [ebp - 0x2c] //004540c1
        push dword ptr [ebp - 0x68] //004540c4
        push eax //004540c7
        push edx //004540c8
        call lrcTarget_0043d11c //004540c9
        fld dword ptr [ebp - 0x94] //004540ce
        mov edx, dword ptr [ebp - 0x18] //004540d4
        fsub dword ptr [edi + edx + 0x3c] //004540d7
        fld st //004540db
        fmul st, st //004540dd
        fld dword ptr [ebp - 0x90] //004540df
        fsub dword ptr [edi + edx + 0x40] //004540e5
        fld dword ptr [ebp - 0x8c] //004540e9
        fxch st(1) //004540ef
        fmul st, st //004540f1
        faddp st(2), st //004540f3
        fsub dword ptr [edi + edx + 0x44] //004540f5
        fld st //004540f9
        fmul st, st //004540fb
        faddp st(2), st //004540fd
        fxch st(1) //004540ff
        fsqrt //00454101
        fld dword ptr [ebp - 0x6c] //00454103
        fld st //00454106
        fchs //00454108
        fld dword ptr [ebp - 0x74] //0045410a
        fxch st(1) //0045410d
        fmulp st(5), st //0045410f
        fmul st(3), st //00454111
        fxch st(3) //00454113
        faddp st(4), st //00454115
        fld dword ptr [raceFactor_0_0f] //00454117
        fxch st(4) //0045411d
        fcomp st(4) //0045411f
        fnstsw ax //00454121
        sahf //00454123
        jbe L_0045412c //00454124
        fxch st(1) //00454126
        fchs //00454128
        fxch st(1) //0045412a
L_0045412c:
        fld dword ptr [ebp - 0x70] //0045412c
        fmul st, st(4) //0045412f
        fld st(1) //00454131
        fsubr st, st(1) //00454133
        fxch st(2) //00454135
        fmul st, st(5) //00454137
        fld st(4) //00454139
        fmul st, st(6) //0045413b
        fsubp st(1), st //0045413d
        fxch st(1) //0045413f
        fsubp st(4), st //00454141
        fld st(1) //00454143
        fmul st, st //00454145
        fld st(1) //00454147
        fmul st, st //00454149
        faddp st(1), st //0045414b
        fld st(4) //0045414d
        fmul st, st //0045414f
        faddp st(1), st //00454151
        fsqrt //00454153
        fcom st(5) //00454155
        fxch st(5) //00454157
        fstp st //00454159
        fnstsw ax //0045415b
        sahf //0045415d
        je L_004544b2 //0045415e
        fxch st(1) //00454164
        fdiv st, st(4) //00454166
        fxch st(1) //00454168
        fdiv st, st(4) //0045416a
        fxch st(4) //0045416c
        fdivp st(3), st //0045416e
        fstp dword ptr [ebp - 0xa0] //00454170
        fxch st(2) //00454176
        fstp dword ptr [ebp - 0x9c] //00454178
        fstp dword ptr [ebp - 0x98] //0045417e
L_00454184:
        add esp, -0x14 //00454184
        lea eax, [ebp - 0x7c] //00454187
        mov edx, dword ptr [ebp - 0x1c] //0045418a
        mov dword ptr [esp], eax //0045418d
        mov ecx, dword ptr [ebp - 0x14] //00454190
        fstp dword ptr [esp + 4] //00454193
        mov dword ptr [esp + 8], ebx //00454197
        mov dword ptr [esp + 0xc], edx //0045419b
        lea ebx, [ebp - 0xa0] //0045419f
        mov dword ptr [esp + 0x10], ebx //004541a5
        call raceMethod_00454728 //004541a9
        mov eax, dword ptr [ebp - 0x7c] //004541ae
        cmp eax, dword ptr [ebp - 0x78] //004541b1
        jg L_0045423b //004541b4
        fld dword ptr [ebp - 0x6c] //004541ba
        fld st //004541bd
        fmul st, st //004541bf
        fld dword ptr [ebp - 0x74] //004541c1
        fld st //004541c4
        fmul st, st //004541c6
        fld dword ptr [ebp - 0x70] //004541c8
        fld st //004541cb
        fmul st, st //004541cd
        faddp st(2), st //004541cf
        fxch st(3) //004541d1
        faddp st(1), st //004541d3
        fsqrt //004541d5
        fld dword ptr [raceFactor_0_0f] //004541d7
        fcom st(1) //004541dd
        fnstsw ax //004541df
        sahf //004541e1
        je L_00454497 //004541e2
        fstp st //004541e8
        fdiv st(1), st //004541ea
        fdiv st(2), st //004541ec
        fdivp st(3), st //004541ee
L_004541f0:
        mov eax, dword ptr [ebp - 0x18] //004541f0
        add esp, -0x14 //004541f3
        lea edx, [ebp - 0x7c] //004541f6
        fmul dword ptr [edi + eax + 0x48] //004541f9
        mov ecx, dword ptr [ebp - 0x14] //004541fd
        fxch st(1) //00454200
        fmul dword ptr [edi + eax + 0x4c] //00454202
        faddp st(1), st //00454206
        fxch st(1) //00454208
        fmul dword ptr [edi + eax + 0x50] //0045420a
        faddp st(1), st //0045420e
        fsub dword ptr [ebp - 0x28] //00454210
        mov dword ptr [esp], edx //00454213
        fld dword ptr [ebp - 0x68] //00454216
        fsub dword ptr [ecx + 0xfc4] //00454219
        fstp dword ptr [esp + 4] //0045421f
        mov dword ptr [esp + 8], 0 //00454223
        fstp dword ptr [esp + 0xc] //0045422b
        fld dword ptr [ebp - 0x20] //0045422f
        fstp dword ptr [esp + 0x10] //00454232
        call ApplyAIPathPenalty //00454236
L_0045423b:
        inc esi //0045423b
        cmp esi, dword ptr [ebp - 0xac] //0045423c
        jl L_00454065 //00454242
        mov eax, dword ptr [ebp - 0x14] //00454248
        mov ecx, dword ptr [eax + 0xfbc] //0045424b
L_00454251:
        mov eax, dword ptr [ecx + 0x28] //00454251
        test eax, eax //00454254
        mov dword ptr [ebp - 0x24], eax //00454256
        jl L_00454450 //00454259
        mov edx, dword ptr [ecx + 0x24] //0045425f
        cmp eax, dword ptr [edx + 4] //00454262
        jge L_00454450 //00454265
        mov ecx, dword ptr [edx + 0x18] //0045426b
        mov edx, dword ptr [ebp - 0x14] //0045426e
        mov ebx, eax //00454271
        fild dword ptr [edx] //00454273
        fadd dword ptr [edx + 0xfc4] //00454275
        fcomp dword ptr [ecx + ebx*4] //0045427b
        fnstsw ax //0045427e
        sahf //00454280
        jbe L_00454450 //00454281
        mov eax, ebx //00454287
        lea edx, [eax + eax] //00454289
        add edx, edx //0045428c
        mov dword ptr [ebp - 0x2c], edx //0045428e
L_00454291:
        call lrcTarget_0043d018 //00454291
        mov dword ptr [ebp - 0x18], eax //00454296
        mov eax, dword ptr [ebp - 0x14] //00454299
        mov edx, dword ptr [eax + 0xfbc] //0045429c
        mov ebx, dword ptr [edx + 0x24] //004542a2
        mov edi, dword ptr [ebx + 8] //004542a5
        mov esi, dword ptr [ebp - 0x2c] //004542a8
        mov ecx, dword ptr [esi + edi] //004542ab
        mov eax, dword ptr [ecx] //004542ae
        call dword ptr [eax + 0x24] //004542b0
        mov dword ptr [ebp - 0x1c], eax //004542b3
        test eax, eax //004542b6
        jl L_00454414 //004542b8
        xor esi, esi //004542be
        mov eax, dword ptr [ebp - 0x18] //004542c0
        mov eax, dword ptr [eax + 0x50] //004542c3
        mov edx, dword ptr [ebp - 0x1c] //004542c6
        add edx, edx //004542c9
        add edx, edx //004542cb
        add edx, edx //004542cd
        add edx, edx //004542cf
        add eax, edx //004542d1
        mov dword ptr [ebp - 0x1c], edx //004542d3
        cmp dword ptr [eax + 4], 0 //004542d6
        jle L_00454414 //004542da
L_004542e0:
        lea edx, [esi + esi] //004542e0
        add edx, edx //004542e3
        lea ebx, [edx + edx] //004542e5
        add ebx, ebx //004542e8
        add ebx, ebx //004542ea
        sub ebx, edx //004542ec
        mov edx, dword ptr [eax + 8] //004542ee
        fld dword ptr [ebx + edx + 0x14] //004542f1
        fld dword ptr [ebx + edx + 0xc] //004542f5
        fld dword ptr [raceFactor_0_3f] //004542f9
        fld dword ptr [raceFactor_neg0_15f] //004542ff
        fadd st, st(3) //00454305
        fsub st, st(2) //00454307
        fdiv st, st(1) //00454309
        fnstcw word ptr [ebp - 0x5c] //0045430b
        movzx eax, word ptr [ebp - 0x5c] //0045430e
        and eax, 0xfffff3ff //00454312
        or eax, 0x400 //00454317
        mov dword ptr [ebp - 0x54], eax //0045431c
        fldcw word ptr [ebp - 0x54] //0045431f
        frndint //00454322
        fldcw word ptr [ebp - 0x5c] //00454324
        fld dword ptr [raceFactor_0_15f] //00454327
        faddp st(4), st //0045432d
        fxch st(2) //0045432f
        faddp st(3), st //00454331
        fdivp st(2), st //00454333
        fxch st(1) //00454335
        fchs //00454337
        fnstcw word ptr [ebp - 0x5c] //00454339
        movzx eax, word ptr [ebp - 0x5c] //0045433c
        and eax, 0xfffff3ff //00454340
        or eax, 0x400 //00454345
        mov dword ptr [ebp - 0x54], eax //0045434a
        fldcw word ptr [ebp - 0x54] //0045434d
        frndint //00454350
        fldcw word ptr [ebp - 0x5c] //00454352
        fchs //00454355
        fld dword ptr [raceFactor_5e01f] //00454357
        fadd st(2), st //0045435d
        fxch st(2) //0045435f
        fnstcw word ptr [ebp - 0x5c] //00454361
        movzx eax, word ptr [ebp - 0x5c] //00454364
        or eax, 0xc00 //00454368
        mov dword ptr [ebp - 0x54], eax //0045436d
        fldcw word ptr [ebp - 0x54] //00454370
        fistp dword ptr [ebp - 0x4c] //00454373
        fldcw word ptr [ebp - 0x5c] //00454376
        mov ecx, dword ptr [ebp - 0x4c] //00454379
        faddp st(1), st //0045437c
        fnstcw word ptr [ebp - 0x5c] //0045437e
        movzx eax, word ptr [ebp - 0x5c] //00454381
        or eax, 0xc00 //00454385
        mov dword ptr [ebp - 0x54], eax //0045438a
        fldcw word ptr [ebp - 0x54] //0045438d
        fistp dword ptr [ebp - 0x4c] //00454390
        fldcw word ptr [ebp - 0x5c] //00454393
        mov eax, dword ptr [ebp - 0x4c] //00454396
        test ecx, ecx //00454399
        mov dword ptr [ebp - 0x64], ecx //0045439b
        mov dword ptr [ebp - 0x60], eax //0045439e
        jl L_00454489 //004543a1
L_004543a7:
        mov eax, dword ptr [ebp - 0x60] //004543a7
        cmp eax, 0x64 //004543aa
        jl L_004543bb //004543ad
        mov eax, 0x63 //004543af
        mov dword ptr [ebp - 0x60], 0x63 //004543b4
L_004543bb:
        cmp ecx, eax //004543bb
        jge L_00454401 //004543bd
        mov ecx, dword ptr [ebp - 0x14] //004543bf
        mov edi, dword ptr [ecx + 0xfbc] //004543c2
        mov eax, dword ptr [edi + 0x24] //004543c8
        mov eax, dword ptr [eax + 0x18] //004543cb
        add esp, -0x14 //004543ce
        lea edi, [ebp - 0x64] //004543d1
        mov dword ptr [esp], edi //004543d4
        fld dword ptr [ebx + edx + 0x18] //004543d7
        fsub dword ptr [ecx + 0xfc4] //004543db
        mov edx, dword ptr [ebp - 0x2c] //004543e1
        xor ebx, ebx //004543e4
        fadd dword ptr [edx + eax] //004543e6
        fstp dword ptr [esp + 4] //004543e9
        mov dword ptr [esp + 8], ebx //004543ed
        mov dword ptr [esp + 0xc], ebx //004543f1
        fld dword ptr [ebp - 0x20] //004543f5
        fstp dword ptr [esp + 0x10] //004543f8
        call ApplyAIPathPenalty //004543fc
L_00454401:
        inc esi //00454401
        mov eax, dword ptr [ebp - 0x18] //00454402
        mov eax, dword ptr [eax + 0x50] //00454405
        add eax, dword ptr [ebp - 0x1c] //00454408
        cmp esi, dword ptr [eax + 4] //0045440b
        jl L_004542e0 //0045440e
L_00454414:
        mov ecx, dword ptr [ebp - 0x24] //00454414
        inc ecx //00454417
        mov eax, dword ptr [ebp - 0x14] //00454418
        mov dword ptr [ebp - 0x24], ecx //0045441b
        mov edx, dword ptr [eax + 0xfbc] //0045441e
        mov eax, dword ptr [edx + 0x24] //00454424
        cmp ecx, dword ptr [eax + 4] //00454427
        jge L_00454450 //0045442a
        mov ebx, dword ptr [eax + 0x18] //0045442c
        mov edx, ecx //0045442f
        lea esi, [edx + edx] //00454431
        add esi, esi //00454434
        mov ecx, dword ptr [ebp - 0x14] //00454436
        mov dword ptr [ebp - 0x2c], esi //00454439
        fild dword ptr [ecx] //0045443c
        fadd dword ptr [ecx + 0xfc4] //0045443e
        fcomp dword ptr [ebx + esi] //00454444
        fnstsw ax //00454447
        sahf //00454449
        ja L_00454291 //0045444a
L_00454450:
        mov dword ptr [ebp - 4], 0xffffffff //00454450
        mov eax, dword ptr [ebp - 0xa8] //00454457
        test eax, eax //0045445d
        je L_0045446d //0045445f
        mov ecx, dword ptr [ebp - 0xa4] //00454461
        mov edx, dword ptr [ecx] //00454467
        push eax //00454469
        call dword ptr [edx + 0x24] //0045446a
L_0045446d:
        mov eax, 1 //0045446d
        mov edi, dword ptr [ebp - 0x3c] //00454472
        mov esi, dword ptr [ebp - 0x38] //00454475
        mov ebx, dword ptr [ebp - 0x34] //00454478
        mov ecx, dword ptr [ebp - 0xc] //0045447b
        mov esp, ebp //00454485
        pop ebp //00454487
        ret //00454488
L_00454489:
        xor ecx, ecx //00454489
        mov dword ptr [ebp - 0x64], 0 //0045448b
        jmp L_004543a7 //00454492
L_00454497:
        fstp st(2) //00454497
        fstp st //00454499
        fstp st(1) //0045449b
        fstp st(1) //0045449d
        fld dword ptr [raceFactor_0_0f] //0045449f
        fld dword ptr [raceFactor_0_0f] //004544a5
        fxch st(2) //004544ab
        jmp L_004541f0 //004544ad
L_004544b2:
        fstp st(1) //004544b2
        fstp st //004544b4
        fstp st(1) //004544b6
        fstp st(1) //004544b8
        xor eax, eax //004544ba
        xor edx, edx //004544bc
        xor ecx, ecx //004544be
        mov dword ptr [ebp - 0xa0], eax //004544c0
        mov dword ptr [ebp - 0x9c], edx //004544c6
        mov dword ptr [ebp - 0x98], ecx //004544cc
        jmp L_00454184 //004544d2
L_004544d7:
        fstp st(1) //004544d7
        fstp st(1) //004544d9
        fstp st(1) //004544db
        fstp st //004544dd
        fld dword ptr [raceFactor_0_0f] //004544df
        fld dword ptr [raceFactor_0_0f] //004544e5
        jmp L_00453ed4 //004544eb
L_004544f0:
        mov ecx, dword ptr [ebx + 0x94] //004544f0
        mov edx, dword ptr [ecx] //004544f6
        call dword ptr [edx + 0x30] //004544f8
        mov edx, dword ptr [ebp - 0x14] //004544fb
        cmp eax, dword ptr [edx + 0xfc8] //004544fe
        jne L_00453ddb //00454504
        jmp L_00453cf7 //0045450a
L_0045450f:
        fstp st(3) //0045450f
        fstp st(1) //00454511
        fstp st //00454513
        fstp st //00454515
        fst dword ptr [ebp - 0xbc] //00454517
        fst dword ptr [ebp - 0xc0] //0045451d
        fstp dword ptr [ebp - 0xc4] //00454523
        jmp L_00453d9a //00454529
L_0045452e:
        call lrcTarget_004566a0 //0045452e
        mov dword ptr [ebp - 0x2c], eax //00454533
        mov eax, dword ptr [ebx] //00454536
        mov ecx, ebx //00454538
        call dword ptr [eax + 0x34] //0045453a
        fstp dword ptr [ebp - 0x30] //0045453d
        mov eax, dword ptr [ebx] //00454540
        mov ecx, ebx //00454542
        call dword ptr [eax + 0x30] //00454544
        add esp, -0xc //00454547
        lea edx, [ebp - 0xf4] //0045454a
        mov ecx, dword ptr [ebp - 0x2c] //00454550
        mov dword ptr [esp], edx //00454553
        fld dword ptr [ebp - 0x30] //00454556
        fstp dword ptr [esp + 4] //00454559
        mov dword ptr [esp + 8], eax //0045455d
        call writeRoadTangent //00454561
        fld dword ptr [raceFactor_0_0f] //00454566
        fld dword ptr [ebp - 0xf0] //0045456c
        fmul st, st(1) //00454572
        fld dword ptr [ebp - 0xec] //00454574
        fld st //0045457a
        fsubr st, st(2) //0045457c
        fxch st(1) //0045457e
        fmul st, st(3) //00454580
        fld dword ptr [ebp - 0xf4] //00454582
        fld st //00454588
        fmul st, st(5) //0045458a
        fsubp st(2), st //0045458c
        fsubrp st(3), st //0045458e
        jmp L_00453d5b //00454590
L_008a8cb2:
        fstp st(1) //008a8cb2
        fstp st //008a8cb4
        jmp L_00453ddb //008a8cb6
    }
}

extern "C" __declspec(naked) void raceMethod_00454728() {
    __asm {
        push ebp //00454728
        mov ebp, esp //00454729
        sub esp, 0xc4 //0045472b
        mov dword ptr [ebp - 0x1c], edi //00454731
        mov dword ptr [ebp - 0x18], esi //00454734
        mov dword ptr [ebp - 0x14], ebx //00454737
        mov ebx, ecx //0045473a
        mov edx, dword ptr [ebp + 0x10] //0045473c
        mov eax, dword ptr [edx] //0045473f
        xor ecx, ecx //00454741
        mov dword ptr [ebp - 0x4c], eax //00454743
        mov eax, dword ptr [edx + 8] //00454746
        mov esi, dword ptr [ebp - 0x4c] //00454749
        mov dword ptr [ebp - 0x44], eax //0045474c
        mov eax, dword ptr [edx + 0xc] //0045474f
        mov dword ptr [ebp - 0x40], eax //00454752
        mov eax, dword ptr [edx + 0x14] //00454755
        mov edx, dword ptr [ebp - 0x44] //00454758
        mov dword ptr [ebp - 0x38], eax //0045475b
        mov eax, dword ptr [ebp - 0x40] //0045475e
        mov edi, dword ptr [ebp - 0x38] //00454761
        fld dword ptr [raceFactor_0_0f] //00454764
        mov dword ptr [ebp - 0x48], ecx //0045476a
        mov dword ptr [ebp - 0x3c], ecx //0045476d
        mov dword ptr [ebp - 0x70], eax //00454770
        mov dword ptr [ebp - 0x6c], ecx //00454773
        mov dword ptr [ebp - 0x68], edx //00454776
        mov dword ptr [ebp - 0x7c], esi //00454779
        mov dword ptr [ebp - 0x78], ecx //0045477c
        mov dword ptr [ebp - 0x74], edi //0045477f
        mov dword ptr [ebp - 0x64], eax //00454782
        mov dword ptr [ebp - 0x60], 0 //00454785
        mov dword ptr [ebp - 0x5c], edx //0045478c
        mov dword ptr [ebp - 0x58], esi //0045478f
        mov edx, dword ptr [ebp + 0x14] //00454792
        mov dword ptr [ebp - 0x54], 0 //00454795
        mov dword ptr [ebp - 0x50], edi //0045479c
        fld dword ptr [edx] //0045479f
        fmul dword ptr [ebp - 0x4c] //004547a1
        fadd dword ptr [edx + 0x24] //004547a4
        fld dword ptr [edx + 0xc] //004547a7
        fmul dword ptr [ebp - 0x48] //004547aa
        faddp st(1), st //004547ad
        fld dword ptr [edx + 0x18] //004547af
        fmul dword ptr [ebp - 0x44] //004547b2
        faddp st(1), st //004547b5
        fstp dword ptr [ebp - 0x88] //004547b7
        fld dword ptr [edx + 4] //004547bd
        fmul dword ptr [ebp - 0x4c] //004547c0
        fadd dword ptr [edx + 0x28] //004547c3
        fld dword ptr [edx + 0x10] //004547c6
        fmul dword ptr [ebp - 0x48] //004547c9
        faddp st(1), st //004547cc
        fld dword ptr [edx + 0x1c] //004547ce
        fmul dword ptr [ebp - 0x44] //004547d1
        faddp st(1), st //004547d4
        fstp dword ptr [ebp - 0x84] //004547d6
        fld dword ptr [edx + 8] //004547dc
        fmul dword ptr [ebp - 0x4c] //004547df
        fadd dword ptr [edx + 0x2c] //004547e2
        fld dword ptr [edx + 0x14] //004547e5
        fmul dword ptr [ebp - 0x48] //004547e8
        faddp st(1), st //004547eb
        fld dword ptr [edx + 0x20] //004547ed
        fmul dword ptr [ebp - 0x44] //004547f0
        faddp st(1), st //004547f3
        fstp dword ptr [ebp - 0x80] //004547f5
        mov eax, dword ptr [ebp - 0x88] //004547f8
        mov dword ptr [ebp - 0x4c], eax //004547fe
        mov eax, dword ptr [ebp - 0x84] //00454801
        mov dword ptr [ebp - 0x48], eax //00454807
        mov eax, dword ptr [ebp - 0x80] //0045480a
        mov dword ptr [ebp - 0x44], eax //0045480d
        fld dword ptr [edx] //00454810
        fmul dword ptr [ebp - 0x40] //00454812
        fadd dword ptr [edx + 0x24] //00454815
        fld dword ptr [edx + 0xc] //00454818
        fmul dword ptr [ebp - 0x3c] //0045481b
        faddp st(1), st //0045481e
        fld dword ptr [edx + 0x18] //00454820
        fmul dword ptr [ebp - 0x38] //00454823
        faddp st(1), st //00454826
        fstp dword ptr [ebp - 0x94] //00454828
        fld dword ptr [edx + 4] //0045482e
        fmul dword ptr [ebp - 0x40] //00454831
        fadd dword ptr [edx + 0x28] //00454834
        fld dword ptr [edx + 0x10] //00454837
        fmul dword ptr [ebp - 0x3c] //0045483a
        faddp st(1), st //0045483d
        fld dword ptr [edx + 0x1c] //0045483f
        fmul dword ptr [ebp - 0x38] //00454842
        faddp st(1), st //00454845
        fstp dword ptr [ebp - 0x90] //00454847
        fld dword ptr [edx + 8] //0045484d
        fmul dword ptr [ebp - 0x40] //00454850
        fadd dword ptr [edx + 0x2c] //00454853
        fld dword ptr [edx + 0x14] //00454856
        fmul dword ptr [ebp - 0x3c] //00454859
        faddp st(1), st //0045485c
        fld dword ptr [edx + 0x20] //0045485e
        fmul dword ptr [ebp - 0x38] //00454861
        faddp st(1), st //00454864
        fstp dword ptr [ebp - 0x8c] //00454866
        mov eax, dword ptr [ebp - 0x94] //0045486c
        mov dword ptr [ebp - 0x40], eax //00454872
        mov eax, dword ptr [ebp - 0x8c] //00454875
        mov dword ptr [ebp - 0x38], eax //0045487b
        mov dword ptr [ebp - 0x3c], ecx //0045487e
        mov dword ptr [ebp - 0x48], ecx //00454881
        fld dword ptr [edx] //00454884
        fmul dword ptr [ebp - 0x64] //00454886
        fadd dword ptr [edx + 0x24] //00454889
        fld dword ptr [edx + 0xc] //0045488c
        fmul dword ptr [ebp - 0x60] //0045488f
        faddp st(1), st //00454892
        fld dword ptr [edx + 0x18] //00454894
        fmul dword ptr [ebp - 0x5c] //00454897
        faddp st(1), st //0045489a
        fstp dword ptr [ebp - 0xa0] //0045489c
        fld dword ptr [edx + 4] //004548a2
        fmul dword ptr [ebp - 0x64] //004548a5
        fadd dword ptr [edx + 0x28] //004548a8
        fld dword ptr [edx + 0x10] //004548ab
        fmul dword ptr [ebp - 0x60] //004548ae
        faddp st(1), st //004548b1
        fld dword ptr [edx + 0x1c] //004548b3
        fmul dword ptr [ebp - 0x5c] //004548b6
        faddp st(1), st //004548b9
        fstp dword ptr [ebp - 0x9c] //004548bb
        fld dword ptr [edx + 8] //004548c1
        fmul dword ptr [ebp - 0x64] //004548c4
        fadd dword ptr [edx + 0x2c] //004548c7
        fld dword ptr [edx + 0x14] //004548ca
        fmul dword ptr [ebp - 0x60] //004548cd
        faddp st(1), st //004548d0
        fld dword ptr [edx + 0x20] //004548d2
        fmul dword ptr [ebp - 0x5c] //004548d5
        faddp st(1), st //004548d8
        fstp dword ptr [ebp - 0x98] //004548da
        mov eax, dword ptr [ebp - 0xa0] //004548e0
        mov dword ptr [ebp - 0x64], eax //004548e6
        mov eax, dword ptr [ebp - 0x9c] //004548e9
        mov dword ptr [ebp - 0x60], eax //004548ef
        mov eax, dword ptr [ebp - 0x98] //004548f2
        mov dword ptr [ebp - 0x5c], eax //004548f8
        fld dword ptr [edx] //004548fb
        fmul dword ptr [ebp - 0x58] //004548fd
        fadd dword ptr [edx + 0x24] //00454900
        fld dword ptr [edx + 0xc] //00454903
        fmul dword ptr [ebp - 0x54] //00454906
        faddp st(1), st //00454909
        fld dword ptr [edx + 0x18] //0045490b
        fmul dword ptr [ebp - 0x50] //0045490e
        faddp st(1), st //00454911
        fstp dword ptr [ebp - 0xac] //00454913
        fld dword ptr [edx + 4] //00454919
        fmul dword ptr [ebp - 0x58] //0045491c
        fadd dword ptr [edx + 0x28] //0045491f
        fld dword ptr [edx + 0x10] //00454922
        fmul dword ptr [ebp - 0x54] //00454925
        faddp st(1), st //00454928
        fld dword ptr [edx + 0x1c] //0045492a
        fmul dword ptr [ebp - 0x50] //0045492d
        faddp st(1), st //00454930
        fstp dword ptr [ebp - 0xa8] //00454932
        fld dword ptr [edx + 8] //00454938
        fmul dword ptr [ebp - 0x58] //0045493b
        fadd dword ptr [edx + 0x2c] //0045493e
        fld dword ptr [edx + 0x14] //00454941
        fmul dword ptr [ebp - 0x54] //00454944
        faddp st(1), st //00454947
        fld dword ptr [edx + 0x20] //00454949
        fmul dword ptr [ebp - 0x50] //0045494c
        faddp st(1), st //0045494f
        fstp dword ptr [ebp - 0xa4] //00454951
        mov eax, dword ptr [ebp - 0xac] //00454957
        mov dword ptr [ebp - 0x58], eax //0045495d
        mov eax, dword ptr [ebp - 0xa4] //00454960
        mov dword ptr [ebp - 0x50], eax //00454966
        mov dword ptr [ebp - 0x54], ecx //00454969
        mov dword ptr [ebp - 0x60], ecx //0045496c
        fld dword ptr [ebp - 0x40] //0045496f
        fsub dword ptr [ebp - 0x4c] //00454972
        fld dword ptr [ebp - 0x3c] //00454975
        fld st(1) //00454978
        fmul st, st //0045497a
        fxch st(1) //0045497c
        fsub dword ptr [ebp - 0x48] //0045497e
        fld st //00454981
        fmul st, st //00454983
        fld dword ptr [ebp - 0x38] //00454985
        fxch st(1) //00454988
        faddp st(3), st //0045498a
        fsub dword ptr [ebp - 0x44] //0045498c
        fld st //0045498f
        fmul st, st //00454991
        fxch st(4) //00454993
        fst dword ptr [ebp - 0xb8] //00454995
        mov eax, dword ptr [ebp - 0xb8] //0045499b
        fxch st(4) //004549a1
        faddp st(3), st //004549a3
        fxch st(1) //004549a5
        fst dword ptr [ebp - 0xb4] //004549a7
        fxch st(2) //004549ad
        fsqrt //004549af
        fxch st(1) //004549b1
        fst dword ptr [ebp - 0xb0] //004549b3
        mov dword ptr [ebp - 0x34], eax //004549b9
        mov eax, dword ptr [ebp - 0xb4] //004549bc
        mov dword ptr [ebp - 0x30], eax //004549c2
        mov eax, dword ptr [ebp - 0xb0] //004549c5
        mov dword ptr [ebp - 0x2c], eax //004549cb
        fxch st(1) //004549ce
        fst dword ptr [ebp - 8] //004549d0
        fcomp st(4) //004549d3
        fnstsw ax //004549d5
        sahf //004549d7
        je L_00454b1c //004549d8
        fld dword ptr [ebp - 8] //004549de
        fdiv st(3), st //004549e1
        fdiv st(2), st //004549e3
        fxch st(3) //004549e5
        fst dword ptr [ebp - 0x34] //004549e7
        fxch st(3) //004549ea
        fdivp st(1), st //004549ec
        fxch st(1) //004549ee
        fst dword ptr [ebp - 0x30] //004549f0
        fxch st(1) //004549f3
        fst dword ptr [ebp - 0x2c] //004549f5
L_004549f8:
        fld dword ptr [ebp - 0x58] //004549f8
        fsub dword ptr [ebp - 0x64] //004549fb
        fst dword ptr [ebp - 0x10] //004549fe
        fld dword ptr [ebp - 0x54] //00454a01
        fsub dword ptr [ebp - 0x60] //00454a04
        fld st //00454a07
        fmul st, st //00454a09
        fld dword ptr [ebp - 0x50] //00454a0b
        fsub dword ptr [ebp - 0x5c] //00454a0e
        fst dword ptr [ebp - 4] //00454a11
        fxch st(3) //00454a14
        fst dword ptr [ebp - 0xc4] //00454a16
        fxch st(2) //00454a1c
        fst dword ptr [ebp - 0xc0] //00454a1e
        mov edx, dword ptr [ebp - 0xc4] //00454a24
        mov esi, dword ptr [ebp - 0xc0] //00454a2a
        fxch st(3) //00454a30
        fst dword ptr [ebp - 0xbc] //00454a32
        mov edi, dword ptr [ebp - 0xbc] //00454a38
        mov dword ptr [ebp - 0x28], edx //00454a3e
        fmul st, st //00454a41
        mov dword ptr [ebp - 0x24], esi //00454a43
        fxch st(2) //00454a46
        fmul st, st //00454a48
        faddp st(1), st //00454a4a
        mov dword ptr [ebp - 0x20], edi //00454a4c
        faddp st(1), st //00454a4f
        fsqrt //00454a51
        fst dword ptr [ebp - 0xc] //00454a53
        fcomp st(5) //00454a56
        fnstsw ax //00454a58
        sahf //00454a5a
        fld dword ptr [ebp - 4] //00454a5b
        je L_00454af8 //00454a5e
        fstp st(5) //00454a64
        fld dword ptr [ebp - 0x10] //00454a66
        fld dword ptr [ebp - 0xc] //00454a69
        fdiv st(1), st //00454a6c
        fdiv st(2), st //00454a6e
        fdivp st(6), st //00454a70
        fst dword ptr [ebp - 0x28] //00454a72
        fxch st(1) //00454a75
        fst dword ptr [ebp - 0x24] //00454a77
        fxch st(5) //00454a7a
        fst dword ptr [ebp - 0x20] //00454a7c
L_00454a7f:
        fstp dword ptr [ebp - 4] //00454a7f
        mov edx, dword ptr [ebp + 0x18] //00454a82
        add esp, -0xc //00454a85
        fld dword ptr [edx] //00454a88
        fmul st(4), st //00454a8a
        fmulp st(1), st //00454a8c
        fld dword ptr [edx + 4] //00454a8e
        fmul st(3), st //00454a91
        fxch st(3) //00454a93
        faddp st(4), st //00454a95
        fld dword ptr [edx + 8] //00454a97
        fmul st(2), st //00454a9a
        fxch st(2) //00454a9c
        faddp st(4), st //00454a9e
        fxch st(3) //00454aa0
        fabs //00454aa2
        fxch st(4) //00454aa4
        fmulp st(2), st //00454aa6
        fxch st(1) //00454aa8
        faddp st(2), st //00454aaa
        fxch st(2) //00454aac
        fmul dword ptr [ebp - 8] //00454aae
        mov esi, dword ptr [ebp + 8] //00454ab1
        mov edi, dword ptr [ebp + 0xc] //00454ab4
        fxch st(2) //00454ab7
        fmul dword ptr [ebp - 4] //00454ab9
        faddp st(1), st //00454abc
        fabs //00454abe
        fmul dword ptr [ebp - 0xc] //00454ac0
        fcom st(1) //00454ac3
        fnstsw ax //00454ac5
        sahf //00454ac7
        jb L_00454acc //00454ac8
        fst st(1) //00454aca
L_00454acc:
        fstp st //00454acc
        mov ecx, ebx //00454ace
        mov dword ptr [esp], esi //00454ad0
        mov dword ptr [esp + 4], edi //00454ad3
        fmul dword ptr [raceFactor_0_5f] //00454ad7
        fstp dword ptr [esp + 8] //00454add
        call WriteAIPathInterval //00454ae1
        mov eax, dword ptr [ebp + 8] //00454ae6
        mov ebx, dword ptr [ebp - 0x14] //00454ae9
        mov esi, dword ptr [ebp - 0x18] //00454aec
        mov edi, dword ptr [ebp - 0x1c] //00454aef
        mov esp, ebp //00454af2
        pop ebp //00454af4
        ret 0x14 //00454af5
L_00454af8:
        fstp st //00454af8
        fstp st //00454afa
        fld dword ptr [raceFactor_0_0f] //00454afc
        xor eax, eax //00454b02
        mov dword ptr [ebp - 0x20], eax //00454b04
        fld dword ptr [raceFactor_0_0f] //00454b07
        mov dword ptr [ebp - 0x24], eax //00454b0d
        mov dword ptr [ebp - 0x28], eax //00454b10
        fxch st(5) //00454b13
        fxch st(1) //00454b15
        jmp L_00454a7f //00454b17
L_00454b1c:
        fstp st //00454b1c
        fstp st //00454b1e
        fstp st //00454b20
        fld dword ptr [raceFactor_0_0f] //00454b22
        xor eax, eax //00454b28
        mov dword ptr [ebp - 0x2c], eax //00454b2a
        fld dword ptr [raceFactor_0_0f] //00454b2d
        mov dword ptr [ebp - 0x30], eax //00454b33
        fld dword ptr [raceFactor_0_0f] //00454b36
        mov dword ptr [ebp - 0x34], eax //00454b3c
        fxch st(2) //00454b3f
        jmp L_004549f8 //00454b41
    }
}

extern "C" __declspec(naked) void raceMethod_00455870() {
    __asm {
        push ebp //00455870
        sub esp, 0x5c //00455871
        mov ebp, ecx //00455874
        mov ecx, dword ptr [ebp + 4] //00455876
        fld dword ptr [raceVinyls + 0x2a0] //00455879
        lea eax, [esp] //0045587f
        fstp dword ptr [esp + 0x58] //00455882
        fld dword ptr [ecx + 0xfb4] //00455886
        fstp dword ptr [esp + 0x54] //0045588c
        fld dword ptr [raceFactor_0_0f] //00455890
        fstp dword ptr [esp + 0x48] //00455896
        fld dword ptr [raceFactor_0_0f] //0045589a
        fstp dword ptr [esp + 0x50] //004558a0
        push dword ptr [ecx + 0xfb4] //004558a4
        push dword ptr [ecx + 0xfb8] //004558aa
        push eax //004558b0
        call WriteAIPathInterval //004558b1
        mov eax, dword ptr [ebp + 4] //004558b6
        mov edx, dword ptr [esp + 4] //004558b9
        test edx, edx //004558bd
        jl L_004559a5 //004558bf
        mov ecx, dword ptr [esp] //004558c5
        cmp ecx, 0x64 //004558c8
        jge L_004559a5 //004558cb
        fild dword ptr [eax] //004558d1
        cmp ecx, edx //004558d3
        jg L_004559ab //004558d5
        mov dword ptr [esp + 0x38], ebx //004558db
        mov ebx, eax //004558df
        mov dword ptr [esp + 0x3c], esi //004558e1
        mov dword ptr [esp + 0x40], edi //004558e5
L_004558e9:
        test ecx, ecx //004558e9
        jl L_004558f2 //004558eb
        cmp ecx, 0x64 //004558ed
        jl L_00455904 //004558f0
L_004558f2:
        fld dword ptr [raceFactor_0_0f] //004558f2
        lea esi, [ecx + ecx*4] //004558f8
        add esi, esi //004558fb
        add esi, esi //004558fd
        lea edi, [ebx + esi] //004558ff
        jmp L_0045591a //00455902
L_00455904:
        lea esi, [ecx + ecx*4] //00455904
        add esi, esi //00455907
        add esi, esi //00455909
        lea edi, [ebx + esi] //0045590b
        fld dword ptr [edi + 0xc] //0045590e
        fmul qword ptr [raceFactor_0_8] //00455911
        fadd dword ptr [edi + 8] //00455917
L_0045591a:
        cmp dword ptr [esi + ebx + 0x18], 0 //0045591a
        je L_00455983 //0045591f
        fild dword ptr [esi + ebx + 0x14] //00455921
        mov esi, dword ptr [edi + 0x10] //00455925
        fsub dword ptr [ebx + 0xfc0] //00455928
        fld st //0045592e
        fild dword ptr [edi + 0x10] //00455930
        fsubr st(1), st //00455933
        mov dword ptr [esp + 0x28], ecx //00455935
        fild dword ptr [esp + 0x28] //00455939
        fcom st(2) //0045593d
        fxch st(2) //0045593f
        fstp st //00455941
        fnstsw ax //00455943
        sahf //00455945
        jae L_00455959 //00455946
        fadd st, st(2) //00455948
        fcom st(1) //0045594a
        fnstsw ax //0045594c
        sahf //0045594e
        jae L_00455959 //0045594f
        fstp st(2) //00455951
        fstp st //00455953
        fstp st //00455955
        jmp L_00455983 //00455957
L_00455959:
        fstp st(3) //00455959
        fstp st(2) //0045595b
        fstp st(1) //0045595d
        fstp st //0045595f
        test esi, esi //00455961
        jl L_0045596a //00455963
        cmp esi, 0x64 //00455965
        jl L_00455972 //00455968
L_0045596a:
        fld dword ptr [raceFactor_0_0f] //0045596a
        jmp L_00455983 //00455970
L_00455972:
        lea esi, [esi + esi*4] //00455972
        fld dword ptr [ebx + esi*4 + 0xc] //00455975
        fmul qword ptr [raceFactor_0_8] //00455979
        fadd dword ptr [ebx + esi*4 + 8] //0045597f
L_00455983:
        fcom st(1) //00455983
        fnstsw ax //00455985
        sahf //00455987
        jae L_0045598c //00455988
        fst st(1) //0045598a
L_0045598c:
        fstp st //0045598c
        inc ecx //0045598e
        cmp ecx, edx //0045598f
        jle L_004558e9 //00455991
        mov ebx, dword ptr [esp + 0x38] //00455997
        mov esi, dword ptr [esp + 0x3c] //0045599b
        mov edi, dword ptr [esp + 0x40] //0045599f
        jmp L_004559ab //004559a3
L_004559a5:
        fld dword ptr [raceFactor_0_0f] //004559a5
L_004559ab:
        mov edx, dword ptr [esp + 0x68] //004559ab
        fst dword ptr [edx] //004559af
        mov edx, dword ptr [ebp + 4] //004559b1
        fild dword ptr [edx] //004559b4
        fcompp //004559b6
        fnstsw ax //004559b8
        sahf //004559ba
        je L_00455f6b //004559bb
        movzx eax, byte ptr [raceVinyls + 0x274] //004559c1
        test al, 1 //004559c8
        jne L_004559f5 //004559ca
        or eax, 0xffffff01 //004559cc
        mov byte ptr [raceVinyls + 0x274], al //004559d1
        mov dword ptr [raceVinyls + 0x278], 0xc1700001 //004559d6
        mov dword ptr [raceVinyls + 0x27c], 0x41700001 //004559e0
        push dword ptr [raceCallback_00453994] //004559ea
        call lrcTarget_007be280 //004559ef
        pop ecx //004559f4
L_004559f5:
        fld dword ptr [raceFactor_0_0f] //004559f5
        fld dword ptr [esp + 0x58] //004559fb
        fcomp dword ptr [raceFactor_0_0f] //004559ff
        fnstsw ax //00455a05
        sahf //00455a07
        jbe L_00455f83 //00455a08
        mov edx, dword ptr [ebp + 4] //00455a0e
        fld dword ptr [raceFactor_0_3f] //00455a11
        fld dword ptr [raceFactor_neg0_15f] //00455a17
        fld dword ptr [esp + 0x54] //00455a1d
        fsub st(1), st //00455a21
        fld dword ptr [raceFactor_0_3f] //00455a23
        fxch st(1) //00455a29
        fadd dword ptr [raceFactor_0_15f] //00455a2b
        fstp dword ptr [esp + 0x54] //00455a31
        fld dword ptr [raceFactor_5e01f] //00455a35
        fld qword ptr [raceFactor_0_8] //00455a3b
        mov dword ptr [esp + 0x38], ebx //00455a41
        mov dword ptr [esp + 0x3c], esi //00455a45
        mov dword ptr [esp + 0x40], edi //00455a49
        fstp st //00455a4d
        fstp st //00455a4f
        fstp st //00455a51
        fstp dword ptr [esp + 0x4c] //00455a53
        fld dword ptr [esp + 0x48] //00455a57
L_00455a5b:
        fld dword ptr [edx + 0xfb8] //00455a5b
        fld st(3) //00455a61
        fadd st, st(1) //00455a63
        fld dword ptr [raceVinyls + 0x278] //00455a65
        fld dword ptr [raceVinyls + 0x27c] //00455a6b
        fcom st(1) //00455a71
        fnstsw ax //00455a73
        sahf //00455a75
        jbe L_00455a7f //00455a76
        mov ecx, offset raceVinyls + 0x278 //00455a78
        jmp L_00455a84 //00455a7d
L_00455a7f:
        mov ecx, offset raceVinyls + 0x27c //00455a7f
L_00455a84:
        fxch st(2) //00455a84
        fcom dword ptr [ecx] //00455a86
        fnstsw ax //00455a88
        sahf //00455a8a
        jae L_00455a91 //00455a8b
        xor eax, eax //00455a8d
        jmp L_00455ab8 //00455a8f
L_00455a91:
        fxch st(1) //00455a91
        fcom st(2) //00455a93
        fnstsw ax //00455a95
        sahf //00455a97
        jbe L_00455aa1 //00455a98
        mov ecx, offset raceVinyls + 0x278 //00455a9a
        jmp L_00455aa6 //00455a9f
L_00455aa1:
        mov ecx, offset raceVinyls + 0x27c //00455aa1
L_00455aa6:
        fxch st(1) //00455aa6
        fcom dword ptr [ecx] //00455aa8
        fnstsw ax //00455aaa
        sahf //00455aac
        ja L_00455ab6 //00455aad
        mov eax, 1 //00455aaf
        jmp L_00455ab8 //00455ab4
L_00455ab6:
        xor eax, eax //00455ab6
L_00455ab8:
        test eax, eax //00455ab8
        jne L_00455ac3 //00455aba
        fstp st //00455abc
        jmp L_00455cc4 //00455abe
L_00455ac3:
        fstp st(3) //00455ac3
        fstp st //00455ac5
        fstp st //00455ac7
        fld dword ptr [esp + 0x4c] //00455ac9
        fadd st, st(1) //00455acd
        fld dword ptr [raceFactor_0_3f] //00455acf
        fdiv st(1), st //00455ad5
        fxch st(1) //00455ad7
        fnstcw word ptr [esp + 0x18] //00455ad9
        movzx eax, word ptr [esp + 0x18] //00455add
        and eax, 0xfffff3ff //00455ae2
        or eax, 0x400 //00455ae7
        mov dword ptr [esp + 0x20], eax //00455aec
        fldcw word ptr [esp + 0x20] //00455af0
        frndint //00455af4
        fldcw word ptr [esp + 0x18] //00455af6
        fld dword ptr [esp + 0x54] //00455afa
        fadd st, st(3) //00455afe
        fdivrp st(2), st //00455b00
        fxch st(1) //00455b02
        fchs //00455b04
        fnstcw word ptr [esp + 0x18] //00455b06
        movzx eax, word ptr [esp + 0x18] //00455b0a
        and eax, 0xfffff3ff //00455b0f
        or eax, 0x400 //00455b14
        mov dword ptr [esp + 0x20], eax //00455b19
        fldcw word ptr [esp + 0x20] //00455b1d
        frndint //00455b21
        fldcw word ptr [esp + 0x18] //00455b23
        fchs //00455b27
        fld dword ptr [raceFactor_5e01f] //00455b29
        fadd st(2), st //00455b2f
        faddp st(1), st //00455b31
        fxch st(1) //00455b33
        fnstcw word ptr [esp + 0x18] //00455b35
        movzx eax, word ptr [esp + 0x18] //00455b39
        or eax, 0xc00 //00455b3e
        mov dword ptr [esp + 0x20], eax //00455b43
        fldcw word ptr [esp + 0x20] //00455b47
        fistp dword ptr [esp + 0x30] //00455b4b
        fldcw word ptr [esp + 0x18] //00455b4f
        mov esi, dword ptr [esp + 0x30] //00455b53
        fnstcw word ptr [esp + 0x18] //00455b57
        movzx eax, word ptr [esp + 0x18] //00455b5b
        or eax, 0xc00 //00455b60
        mov dword ptr [esp + 0x20], eax //00455b65
        fldcw word ptr [esp + 0x20] //00455b69
        fistp dword ptr [esp + 0x30] //00455b6d
        fldcw word ptr [esp + 0x18] //00455b71
        mov eax, dword ptr [esp + 0x30] //00455b75
        test esi, esi //00455b79
        mov dword ptr [esp + 0x10], esi //00455b7b
        mov dword ptr [esp + 0x14], eax //00455b7f
        jl L_00455f5c //00455b83
L_00455b89:
        mov ebx, dword ptr [esp + 0x14] //00455b89
        cmp ebx, 0x64 //00455b8d
        jl L_00455b9f //00455b90
        mov ebx, 0x63 //00455b92
        mov dword ptr [esp + 0x14], 0x63 //00455b97
L_00455b9f:
        mov edx, dword ptr [ebp + 4] //00455b9f
        test ebx, ebx //00455ba2
        jl L_00455c8b //00455ba4
        cmp esi, 0x64 //00455baa
        jge L_00455c8b //00455bad
        fild dword ptr [edx] //00455bb3
        cmp esi, ebx //00455bb5
        jg L_00455c91 //00455bb7
        lea ecx, [esi + esi*4] //00455bbd
        add ecx, ecx //00455bc0
        add ecx, ecx //00455bc2
        fstp st(3) //00455bc4
        fxch st(3) //00455bc6
        fstp dword ptr [esp + 0x44] //00455bc8
        fstp dword ptr [esp + 0x48] //00455bcc
        fld qword ptr [raceFactor_0_8] //00455bd0
L_00455bd6:
        test esi, esi //00455bd6
        jl L_00455bdf //00455bd8
        cmp esi, 0x64 //00455bda
        jl L_00455bea //00455bdd
L_00455bdf:
        fld dword ptr [raceFactor_0_0f] //00455bdf
        lea eax, [edx + ecx] //00455be5
        jmp L_00455bf5 //00455be8
L_00455bea:
        lea eax, [edx + ecx] //00455bea
        fld dword ptr [eax + 0xc] //00455bed
        fmul st, st(1) //00455bf0
        fadd dword ptr [eax + 8] //00455bf2
L_00455bf5:
        cmp dword ptr [eax + 0x18], 0 //00455bf5
        je L_00455c58 //00455bf9
        fild dword ptr [eax + 0x14] //00455bfb
        mov edi, dword ptr [eax + 0x10] //00455bfe
        fsub dword ptr [edx + 0xfc0] //00455c01
        fld st //00455c07
        fild dword ptr [eax + 0x10] //00455c09
        fsubr st(1), st //00455c0c
        mov dword ptr [esp + 0x28], esi //00455c0e
        fild dword ptr [esp + 0x28] //00455c12
        fcom st(2) //00455c16
        fxch st(2) //00455c18
        fstp st //00455c1a
        fnstsw ax //00455c1c
        sahf //00455c1e
        jae L_00455c32 //00455c1f
        fadd st, st(2) //00455c21
        fcom st(1) //00455c23
        fnstsw ax //00455c25
        sahf //00455c27
        jae L_00455c32 //00455c28
        fstp st(2) //00455c2a
        fstp st //00455c2c
        fstp st //00455c2e
        jmp L_00455c58 //00455c30
L_00455c32:
        fstp st(3) //00455c32
        fstp st(2) //00455c34
        fstp st(1) //00455c36
        fstp st //00455c38
        test edi, edi //00455c3a
        jl L_00455c43 //00455c3c
        cmp edi, 0x64 //00455c3e
        jl L_00455c4b //00455c41
L_00455c43:
        fld dword ptr [raceFactor_0_0f] //00455c43
        jmp L_00455c58 //00455c49
L_00455c4b:
        lea eax, [edi + edi*4] //00455c4b
        fld dword ptr [edx + eax*4 + 0xc] //00455c4e
        fmul st, st(1) //00455c52
        fadd dword ptr [edx + eax*4 + 8] //00455c54
L_00455c58:
        fcom st(2) //00455c58
        fnstsw ax //00455c5a
        sahf //00455c5c
        jae L_00455c61 //00455c5d
        fst st(2) //00455c5f
L_00455c61:
        fstp st //00455c61
        add ecx, 0x14 //00455c63
        inc esi //00455c66
        cmp esi, ebx //00455c67
        jle L_00455bd6 //00455c69
        fstp st //00455c6f
        fld dword ptr [raceFactor_0_3f] //00455c71
        fld dword ptr [esp + 0x44] //00455c77
        fld dword ptr [esp + 0x48] //00455c7b
        fxch st(2) //00455c7f
        fxch st(3) //00455c81
        fxch st(1) //00455c83
        fxch st(4) //00455c85
        fxch st(1) //00455c87
        jmp L_00455c91 //00455c89
L_00455c8b:
        fld dword ptr [raceFactor_0_0f] //00455c8b
L_00455c91:
        fld dword ptr [edx + 0xfb8] //00455c91
        fxch st(1) //00455c97
        fcom st(3) //00455c99
        fnstsw ax //00455c9b
        sahf //00455c9d
        fld dword ptr [raceVinyls + 0x278] //00455c9e
        fld dword ptr [raceVinyls + 0x27c] //00455ca4
        jbe L_00455cbc //00455caa
        fstp st(5) //00455cac
        fxch st(3) //00455cae
        fstp dword ptr [esp + 0x50] //00455cb0
        fxch st(3) //00455cb4
        fxch st(1) //00455cb6
        fxch st(2) //00455cb8
        jmp L_00455cc4 //00455cba
L_00455cbc:
        fstp st(2) //00455cbc
        fstp st(3) //00455cbe
        fxch st(1) //00455cc0
        fxch st(2) //00455cc2
L_00455cc4:
        fxch st(2) //00455cc4
        fsub st, st(5) //00455cc6
        fxch st(2) //00455cc8
        fcom st(1) //00455cca
        fnstsw ax //00455ccc
        sahf //00455cce
        jae L_00455cd8 //00455ccf
        mov ecx, offset raceVinyls + 0x278 //00455cd1
        jmp L_00455cdd //00455cd6
L_00455cd8:
        mov ecx, offset raceVinyls + 0x27c //00455cd8
L_00455cdd:
        fxch st(2) //00455cdd
        fcom dword ptr [ecx] //00455cdf
        fnstsw ax //00455ce1
        sahf //00455ce3
        jae L_00455cee //00455ce4
        fstp st(2) //00455ce6
        fstp st //00455ce8
        xor eax, eax //00455cea
        jmp L_00455d13 //00455cec
L_00455cee:
        fxch st(2) //00455cee
        fcompp //00455cf0
        fnstsw ax //00455cf2
        sahf //00455cf4
        jbe L_00455cfe //00455cf5
        mov ecx, offset raceVinyls + 0x278 //00455cf7
        jmp L_00455d03 //00455cfc
L_00455cfe:
        mov ecx, offset raceVinyls + 0x27c //00455cfe
L_00455d03:
        fcom dword ptr [ecx] //00455d03
        fnstsw ax //00455d05
        sahf //00455d07
        ja L_00455d11 //00455d08
        mov eax, 1 //00455d0a
        jmp L_00455d13 //00455d0f
L_00455d11:
        xor eax, eax //00455d11
L_00455d13:
        test eax, eax //00455d13
        je L_00455ef4 //00455d15
        fld dword ptr [esp + 0x4c] //00455d1b
        fadd st, st(1) //00455d1f
        fld dword ptr [raceFactor_0_3f] //00455d21
        fdiv st(1), st //00455d27
        fxch st(1) //00455d29
        fnstcw word ptr [esp + 0x18] //00455d2b
        movzx eax, word ptr [esp + 0x18] //00455d2f
        and eax, 0xfffff3ff //00455d34
        or eax, 0x400 //00455d39
        mov dword ptr [esp + 0x20], eax //00455d3e
        fldcw word ptr [esp + 0x20] //00455d42
        frndint //00455d46
        fldcw word ptr [esp + 0x18] //00455d48
        fld dword ptr [esp + 0x54] //00455d4c
        fadd st, st(3) //00455d50
        fdivrp st(2), st //00455d52
        fxch st(1) //00455d54
        fchs //00455d56
        fnstcw word ptr [esp + 0x18] //00455d58
        movzx eax, word ptr [esp + 0x18] //00455d5c
        and eax, 0xfffff3ff //00455d61
        or eax, 0x400 //00455d66
        mov dword ptr [esp + 0x20], eax //00455d6b
        fldcw word ptr [esp + 0x20] //00455d6f
        frndint //00455d73
        fldcw word ptr [esp + 0x18] //00455d75
        fchs //00455d79
        fld dword ptr [raceFactor_5e01f] //00455d7b
        fadd st(2), st //00455d81
        faddp st(1), st //00455d83
        fxch st(1) //00455d85
        fnstcw word ptr [esp + 0x18] //00455d87
        movzx eax, word ptr [esp + 0x18] //00455d8b
        or eax, 0xc00 //00455d90
        mov dword ptr [esp + 0x20], eax //00455d95
        fldcw word ptr [esp + 0x20] //00455d99
        fistp dword ptr [esp + 0x30] //00455d9d
        fldcw word ptr [esp + 0x18] //00455da1
        mov esi, dword ptr [esp + 0x30] //00455da5
        fnstcw word ptr [esp + 0x18] //00455da9
        movzx eax, word ptr [esp + 0x18] //00455dad
        or eax, 0xc00 //00455db2
        mov dword ptr [esp + 0x20], eax //00455db7
        fldcw word ptr [esp + 0x20] //00455dbb
        fistp dword ptr [esp + 0x30] //00455dbf
        fldcw word ptr [esp + 0x18] //00455dc3
        mov eax, dword ptr [esp + 0x30] //00455dc7
        test esi, esi //00455dcb
        mov dword ptr [esp + 8], esi //00455dcd
        mov dword ptr [esp + 0xc], eax //00455dd1
        jl L_00455f4d //00455dd5
L_00455ddb:
        mov ebx, dword ptr [esp + 0xc] //00455ddb
        cmp ebx, 0x64 //00455ddf
        jl L_00455df1 //00455de2
        mov ebx, 0x63 //00455de4
        mov dword ptr [esp + 0xc], 0x63 //00455de9
L_00455df1:
        mov edx, dword ptr [ebp + 4] //00455df1
        test ebx, ebx //00455df4
        jl L_00455edd //00455df6
        cmp esi, 0x64 //00455dfc
        jge L_00455edd //00455dff
        fild dword ptr [edx] //00455e05
        cmp esi, ebx //00455e07
        jg L_00455ee3 //00455e09
        lea ecx, [esi + esi*4] //00455e0f
        add ecx, ecx //00455e12
        add ecx, ecx //00455e14
        fstp st(3) //00455e16
        fxch st(3) //00455e18
        fstp dword ptr [esp + 0x44] //00455e1a
        fstp dword ptr [esp + 0x48] //00455e1e
        fld qword ptr [raceFactor_0_8] //00455e22
L_00455e28:
        test esi, esi //00455e28
        jl L_00455e31 //00455e2a
        cmp esi, 0x64 //00455e2c
        jl L_00455e3c //00455e2f
L_00455e31:
        fld dword ptr [raceFactor_0_0f] //00455e31
        lea eax, [edx + ecx] //00455e37
        jmp L_00455e47 //00455e3a
L_00455e3c:
        lea eax, [edx + ecx] //00455e3c
        fld dword ptr [eax + 0xc] //00455e3f
        fmul st, st(1) //00455e42
        fadd dword ptr [eax + 8] //00455e44
L_00455e47:
        cmp dword ptr [eax + 0x18], 0 //00455e47
        je L_00455eaa //00455e4b
        fild dword ptr [eax + 0x14] //00455e4d
        mov edi, dword ptr [eax + 0x10] //00455e50
        fsub dword ptr [edx + 0xfc0] //00455e53
        fld st //00455e59
        fild dword ptr [eax + 0x10] //00455e5b
        fsubr st(1), st //00455e5e
        mov dword ptr [esp + 0x28], esi //00455e60
        fild dword ptr [esp + 0x28] //00455e64
        fcom st(2) //00455e68
        fxch st(2) //00455e6a
        fstp st //00455e6c
        fnstsw ax //00455e6e
        sahf //00455e70
        jae L_00455e84 //00455e71
        fadd st, st(2) //00455e73
        fcom st(1) //00455e75
        fnstsw ax //00455e77
        sahf //00455e79
        jae L_00455e84 //00455e7a
        fstp st(2) //00455e7c
        fstp st //00455e7e
        fstp st //00455e80
        jmp L_00455eaa //00455e82
L_00455e84:
        fstp st(3) //00455e84
        fstp st(2) //00455e86
        fstp st(1) //00455e88
        fstp st //00455e8a
        test edi, edi //00455e8c
        jl L_00455e95 //00455e8e
        cmp edi, 0x64 //00455e90
        jl L_00455e9d //00455e93
L_00455e95:
        fld dword ptr [raceFactor_0_0f] //00455e95
        jmp L_00455eaa //00455e9b
L_00455e9d:
        lea eax, [edi + edi*4] //00455e9d
        fld dword ptr [edx + eax*4 + 0xc] //00455ea0
        fmul st, st(1) //00455ea4
        fadd dword ptr [edx + eax*4 + 8] //00455ea6
L_00455eaa:
        fcom st(2) //00455eaa
        fnstsw ax //00455eac
        sahf //00455eae
        jae L_00455eb3 //00455eaf
        fst st(2) //00455eb1
L_00455eb3:
        fstp st //00455eb3
        add ecx, 0x14 //00455eb5
        inc esi //00455eb8
        cmp esi, ebx //00455eb9
        jle L_00455e28 //00455ebb
        fstp st //00455ec1
        fld dword ptr [raceFactor_0_3f] //00455ec3
        fld dword ptr [esp + 0x44] //00455ec9
        fld dword ptr [esp + 0x48] //00455ecd
        fxch st(2) //00455ed1
        fxch st(3) //00455ed3
        fxch st(4) //00455ed5
        fxch st(1) //00455ed7
        fxch st(4) //00455ed9
        jmp L_00455ee3 //00455edb
L_00455edd:
        fld dword ptr [raceFactor_0_0f] //00455edd
L_00455ee3:
        fcom st(2) //00455ee3
        fnstsw ax //00455ee5
        sahf //00455ee7
        jbe L_00455f87 //00455ee8
        fstp st(2) //00455eee
        fst dword ptr [esp + 0x50] //00455ef0
L_00455ef4:
        fstp st //00455ef4
        fxch st(1) //00455ef6
        fadd st(2), st //00455ef8
        fxch st(2) //00455efa
        fcom dword ptr [esp + 0x58] //00455efc
        fnstsw ax //00455f00
        sahf //00455f02
        fxch st(2) //00455f03
        fxch st(1) //00455f05
        jb L_00455a5b //00455f07
        fstp st(1) //00455f0d
        fstp st(1) //00455f0f
        fstp dword ptr [esp + 0x48] //00455f11
        mov ebx, dword ptr [esp + 0x38] //00455f15
        mov esi, dword ptr [esp + 0x3c] //00455f19
        mov edi, dword ptr [esp + 0x40] //00455f1d
L_00455f21:
        mov edx, dword ptr [esp + 0x64] //00455f21
        xor ecx, ecx //00455f25
        fld dword ptr [esp + 0x50] //00455f27
        fstp dword ptr [edx] //00455f2b
        fld dword ptr [esp + 0x48] //00455f2d
        fcomp dword ptr [raceFactor_1e01f] //00455f31
        fnstsw ax //00455f37
        sahf //00455f39
        mov eax, 1 //00455f3a
        jae L_00455f43 //00455f3f
        mov eax, ecx //00455f41
L_00455f43:
        movzx eax, al //00455f43
        add esp, 0x5c //00455f46
        pop ebp //00455f49
        ret 8 //00455f4a
L_00455f4d:
        xor esi, esi //00455f4d
        mov dword ptr [esp + 8], 0 //00455f4f
        jmp L_00455ddb //00455f57
L_00455f5c:
        xor esi, esi //00455f5c
        mov dword ptr [esp + 0x10], 0 //00455f5e
        jmp L_00455b89 //00455f66
L_00455f6b:
        mov edx, dword ptr [edx + 0xfb8] //00455f6b
        mov ecx, dword ptr [esp + 0x64] //00455f71
        mov eax, 1 //00455f75
        mov dword ptr [ecx], edx //00455f7a
        add esp, 0x5c //00455f7c
        pop ebp //00455f7f
        ret 8 //00455f80
L_00455f83:
        fstp st //00455f83
        jmp L_00455f21 //00455f85
L_00455f87:
        fstp st //00455f87
        jmp L_00455ef4 //00455f89
    }
}

extern "C" __declspec(naked) void raceMethod_004baee4() {
    __asm {
        push edi //004baee4
        push esi //004baee5
        push ebp //004baee6
        push ebx //004baee7
        sub esp, 0x2a0 //004baee8
        mov ebx, ecx //004baeee
        mov ecx, dword ptr [ebx + 0x28] //004baef0
        test ecx, ecx //004baef3
        je L_004bc3ba //004baef5
        fld dword ptr [ebx + 0x110] //004baefb
        mov edx, dword ptr [ebx + 0x114] //004baf01
        fadd dword ptr [esp + 0x2b4] //004baf07
        fld dword ptr [ebx + 0x114] //004baf0e
        fcom st(1) //004baf14
        fnstsw ax //004baf16
        sahf //004baf18
        ja L_004baf50 //004baf19
        movzx eax, byte ptr [ebx + 0x120] //004baf1b
        test eax, eax //004baf22
        jne L_004baf32 //004baf24
        fstp st(1) //004baf26
        fld st //004baf28
        mov dword ptr [ebx + 0x110], edx //004baf2a
        jmp L_004baf58 //004baf30
L_004baf32:
        fcom st(1) //004baf32
        fnstsw ax //004baf34
        sahf //004baf36
        ja L_004bc207 //004baf37
L_004baf3d:
        fsub st(1), st //004baf3d
        fcom st(1) //004baf3f
        fnstsw ax //004baf41
        sahf //004baf43
        jbe L_004baf3d //004baf44
        fxch st(1) //004baf46
        fst dword ptr [ebx + 0x110] //004baf48
        jmp L_004baf58 //004baf4e
L_004baf50:
        fxch st(1) //004baf50
        fst dword ptr [ebx + 0x110] //004baf52
L_004baf58:
        mov edx, dword ptr [ebx + 0x138] //004baf58
        test edx, edx //004baf5e
        je L_004bb120 //004baf60
        fdivrp st(1), st //004baf66
        mov esi, dword ptr [edx + 8] //004baf68
        fmul dword ptr [ebx + 0x11c] //004baf6b
        fnstcw word ptr [esp] //004baf71
        movzx eax, word ptr [esp] //004baf74
        or eax, 0xc00 //004baf78
        mov dword ptr [esp + 8], eax //004baf7d
        fldcw word ptr [esp + 8] //004baf81
        fistp dword ptr [esp + 0x10] //004baf85
        fldcw word ptr [esp] //004baf89
        mov ebp, dword ptr [esp + 0x10] //004baf8c
        cmp esi, 1 //004baf90
        je L_004bc24c //004baf93
        mov eax, dword ptr [edx + 4] //004baf99
        cmp ebp, dword ptr [eax] //004baf9c
        jle L_004bb0d4 //004baf9e
        cmp ebp, dword ptr [eax + esi*4 - 4] //004bafa4
        jge L_004bb0a6 //004bafa8
        xor edi, edi //004bafae
        mov dword ptr [esp + 0x2c], edi //004bafb0
        lea edi, [esi - 1] //004bafb4
        dec esi //004bafb7
        cmp esi, 1 //004bafb8
        mov dword ptr [esp + 0x28], edi //004bafbb
        jle L_004bb007 //004bafbf
        mov dword ptr [esp + 0x20], ecx //004bafc1
        mov ecx, edi //004bafc5
        mov dword ptr [esp + 0x24], ebx //004bafc7
        mov ebx, dword ptr [esp + 0x2c] //004bafcb
L_004bafcf:
        lea esi, [ecx + ebx] //004bafcf
        mov edi, esi //004bafd2
        shr edi, 0x1f //004bafd4
        add esi, edi //004bafd7
        sar esi, 1 //004bafd9
        mov edi, dword ptr [eax + esi*4] //004bafdb
        cmp edi, ebp //004bafde
        je L_004bc214 //004bafe0
        jge L_004bafec //004bafe6
        mov ebx, esi //004bafe8
        jmp L_004bafee //004bafea
L_004bafec:
        mov ecx, esi //004bafec
L_004bafee:
        mov esi, ecx //004bafee
        sub esi, ebx //004baff0
        cmp esi, 1 //004baff2
        jg L_004bafcf //004baff5
        mov dword ptr [esp + 0x28], ecx //004baff7
        mov ecx, dword ptr [esp + 0x20] //004baffb
        mov dword ptr [esp + 0x2c], ebx //004bafff
        mov ebx, dword ptr [esp + 0x24] //004bb003
L_004bb007:
        mov esi, dword ptr [esp + 0x2c] //004bb007
        lea edi, [esi + esi] //004bb00b
        add edi, edi //004bb00e
        sub edi, esi //004bb010
        add edi, edi //004bb012
        mov edx, dword ptr [edx] //004bb014
        fld dword ptr [edx + edi*8 + 0x24] //004bb016
        mov esi, dword ptr [eax + esi*4] //004bb01a
        sub ebp, esi //004bb01d
        fld dword ptr [edx + edi*8 + 0x28] //004bb01f
        fld dword ptr [edx + edi*8 + 0x2c] //004bb023
        mov dword ptr [esp + 0x18], ebp //004bb027
        mov ebp, dword ptr [esp + 0x28] //004bb02b
        mov eax, dword ptr [eax + ebp*4] //004bb02f
        fild dword ptr [esp + 0x18] //004bb032
        sub eax, esi //004bb036
        mov dword ptr [esp + 0x18], eax //004bb038
        fild dword ptr [esp + 0x18] //004bb03c
        fdivp st(1), st //004bb040
        fmul st(3), st //004bb042
        fmul st(2), st //004bb044
        fmul st(1), st //004bb046
        fxch st(3) //004bb048
        fadd dword ptr [edx + edi*8 + 0x18] //004bb04a
        fxch st(2) //004bb04e
        fadd dword ptr [edx + edi*8 + 0x1c] //004bb050
        fxch st(2) //004bb054
        fmul st, st(3) //004bb056
        fxch st(2) //004bb058
        fmul st, st(3) //004bb05a
        fxch st(1) //004bb05c
        fadd dword ptr [edx + edi*8 + 0x20] //004bb05e
        fmul st, st(3) //004bb062
        fxch st(2) //004bb064
        fadd dword ptr [edx + edi*8 + 0xc] //004bb066
        fmul st, st(3) //004bb06a
        fxch st(1) //004bb06c
        fadd dword ptr [edx + edi*8 + 0x10] //004bb06e
        fmul st, st(3) //004bb072
        fxch st(2) //004bb074
        fadd dword ptr [edx + edi*8 + 0x14] //004bb076
        fmulp st(3), st //004bb07a
        fadd dword ptr [edx + edi*8] //004bb07c
        fxch st(1) //004bb07f
        fadd dword ptr [edx + edi*8 + 4] //004bb081
        fxch st(2) //004bb085
        fadd dword ptr [edx + edi*8 + 8] //004bb087
        fxch st(1) //004bb08b
        fstp dword ptr [esp + 0x1f8] //004bb08d
        fxch st(1) //004bb094
        fstp dword ptr [esp + 0x1fc] //004bb096
        fstp dword ptr [esp + 0x200] //004bb09d
        jmp L_004bb0f4 //004bb0a4
L_004bb0a6:
        lea eax, [esi + esi] //004bb0a6
        add eax, eax //004bb0a9
        sub eax, esi //004bb0ab
        add eax, eax //004bb0ad
        mov esi, dword ptr [edx] //004bb0af
        mov edx, dword ptr [esi + eax*8 - 0x30] //004bb0b1
        mov dword ptr [esp + 0x1f8], edx //004bb0b5
        mov ebp, dword ptr [esi + eax*8 - 0x2c] //004bb0bc
        mov dword ptr [esp + 0x1fc], ebp //004bb0c0
        mov edi, dword ptr [esi + eax*8 - 0x28] //004bb0c7
        mov dword ptr [esp + 0x200], edi //004bb0cb
        jmp L_004bb0f4 //004bb0d2
L_004bb0d4:
        mov ebp, dword ptr [edx] //004bb0d4
        mov eax, dword ptr [ebp] //004bb0d6
        mov dword ptr [esp + 0x1f8], eax //004bb0d9
        mov edx, dword ptr [ebp + 4] //004bb0e0
        mov dword ptr [esp + 0x1fc], edx //004bb0e3
        mov esi, dword ptr [ebp + 8] //004bb0ea
        mov dword ptr [esp + 0x200], esi //004bb0ed
L_004bb0f4:
        mov eax, dword ptr [esp + 0x1f8] //004bb0f4
        mov edx, dword ptr [esp + 0x1fc] //004bb0fb
        mov ebp, dword ptr [esp + 0x200] //004bb102
        mov dword ptr [esp + 0x288], eax //004bb109
        mov dword ptr [esp + 0x28c], edx //004bb110
        mov dword ptr [esp + 0x290], ebp //004bb117
        jmp L_004bb14b //004bb11e
L_004bb120:
        fstp st(1) //004bb120
        fstp st //004bb122
        mov eax, dword ptr [ebx + 0x98] //004bb124
        mov dword ptr [esp + 0x288], eax //004bb12a
        mov edx, dword ptr [ebx + 0x9c] //004bb131
        mov dword ptr [esp + 0x28c], edx //004bb137
        mov ebp, dword ptr [ebx + 0xa0] //004bb13e
        mov dword ptr [esp + 0x290], ebp //004bb144
L_004bb14b:
        mov edx, dword ptr [ecx] //004bb14b
        lea eax, [esp + 0x138] //004bb14d
        push eax //004bb154
        call dword ptr [edx + 4] //004bb155
        fld dword ptr [esp + 0x288] //004bb158
        mov edx, dword ptr [ebx + 0x134] //004bb15f
        fadd dword ptr [esp + 0x15c] //004bb165
        fld dword ptr [esp + 0x28c] //004bb16c
        fadd dword ptr [esp + 0x160] //004bb173
        fld dword ptr [esp + 0x290] //004bb17a
        fadd dword ptr [esp + 0x164] //004bb181
        fxch st(2) //004bb188
        fstp dword ptr [esp + 0x288] //004bb18a
        fstp dword ptr [esp + 0x28c] //004bb191
        fstp dword ptr [esp + 0x290] //004bb198
        fld dword ptr [ebx + 0x110] //004bb19f
        mov edi, dword ptr [edx + 8] //004bb1a5
        fdiv dword ptr [ebx + 0x114] //004bb1a8
        fmul dword ptr [ebx + 0x118] //004bb1ae
        fnstcw word ptr [esp] //004bb1b4
        movzx eax, word ptr [esp] //004bb1b7
        or eax, 0xc00 //004bb1bb
        mov dword ptr [esp + 8], eax //004bb1c0
        fldcw word ptr [esp + 8] //004bb1c4
        fistp dword ptr [esp + 0x10] //004bb1c8
        fldcw word ptr [esp] //004bb1cc
        mov esi, dword ptr [esp + 0x10] //004bb1cf
        cmp edi, 1 //004bb1d3
        je L_004bc392 //004bb1d6
        mov ebp, dword ptr [edx + 4] //004bb1dc
        cmp esi, dword ptr [ebp] //004bb1df
        jle L_004bb2f7 //004bb1e2
        cmp esi, dword ptr [ebp + edi*4 - 4] //004bb1e8
        jge L_004bb2c5 //004bb1ec
        xor ecx, ecx //004bb1f2
        lea eax, [edi - 1] //004bb1f4
        dec edi //004bb1f7
        cmp edi, 1 //004bb1f8
        jle L_004bb22e //004bb1fb
        mov dword ptr [esp + 0x24], ebx //004bb1fd
L_004bb201:
        lea edi, [eax + ecx] //004bb201
        mov ebx, edi //004bb204
        shr ebx, 0x1f //004bb206
        add edi, ebx //004bb209
        sar edi, 1 //004bb20b
        mov ebx, dword ptr [ebp + edi*4] //004bb20d
        cmp ebx, esi //004bb211
        je L_004bc271 //004bb213
        jge L_004bb21f //004bb219
        mov ecx, edi //004bb21b
        jmp L_004bb221 //004bb21d
L_004bb21f:
        mov eax, edi //004bb21f
L_004bb221:
        mov ebx, eax //004bb221
        sub ebx, ecx //004bb223
        cmp ebx, 1 //004bb225
        jg L_004bb201 //004bb228
        mov ebx, dword ptr [esp + 0x24] //004bb22a
L_004bb22e:
        lea edi, [ecx + ecx] //004bb22e
        add edi, edi //004bb231
        sub edi, ecx //004bb233
        add edi, edi //004bb235
        mov edx, dword ptr [edx] //004bb237
        mov ecx, dword ptr [ebp + ecx*4] //004bb239
        fld dword ptr [edx + edi*8 + 0x24] //004bb23d
        sub esi, ecx //004bb241
        mov eax, dword ptr [ebp + eax*4] //004bb243
        fld dword ptr [edx + edi*8 + 0x28] //004bb247
        sub eax, ecx //004bb24b
        fld dword ptr [edx + edi*8 + 0x2c] //004bb24d
        mov dword ptr [esp + 0x18], esi //004bb251
        fild dword ptr [esp + 0x18] //004bb255
        mov dword ptr [esp + 0x18], eax //004bb259
        fild dword ptr [esp + 0x18] //004bb25d
        fdivp st(1), st //004bb261
        fmul st(3), st //004bb263
        fmul st(2), st //004bb265
        fmul st(1), st //004bb267
        fxch st(3) //004bb269
        fadd dword ptr [edx + edi*8 + 0x18] //004bb26b
        fmul st, st(3) //004bb26f
        fxch st(2) //004bb271
        fadd dword ptr [edx + edi*8 + 0x1c] //004bb273
        fmul st, st(3) //004bb277
        fxch st(1) //004bb279
        fadd dword ptr [edx + edi*8 + 0x20] //004bb27b
        fmul st, st(3) //004bb27f
        fxch st(2) //004bb281
        fadd dword ptr [edx + edi*8 + 0xc] //004bb283
        fmul st, st(3) //004bb287
        fxch st(1) //004bb289
        fadd dword ptr [edx + edi*8 + 0x10] //004bb28b
        fmul st, st(3) //004bb28f
        fxch st(2) //004bb291
        fadd dword ptr [edx + edi*8 + 0x14] //004bb293
        fmulp st(3), st //004bb297
        fadd dword ptr [edx + edi*8] //004bb299
        fxch st(1) //004bb29c
        fadd dword ptr [edx + edi*8 + 4] //004bb29e
        fxch st(2) //004bb2a2
        fadd dword ptr [edx + edi*8 + 8] //004bb2a4
        fxch st(1) //004bb2a8
        fstp dword ptr [esp + 0x264] //004bb2aa
        fxch st(1) //004bb2b1
        fst dword ptr [esp + 0x268] //004bb2b3
        fxch st(1) //004bb2ba
        fstp dword ptr [esp + 0x26c] //004bb2bc
        jmp L_004bb31a //004bb2c3
L_004bb2c5:
        lea ebp, [edi + edi] //004bb2c5
        add ebp, ebp //004bb2c8
        sub ebp, edi //004bb2ca
        add ebp, ebp //004bb2cc
        mov eax, dword ptr [edx] //004bb2ce
        mov edx, dword ptr [eax + ebp*8 - 0x30] //004bb2d0
        mov dword ptr [esp + 0x264], edx //004bb2d4
        mov edi, dword ptr [eax + ebp*8 - 0x2c] //004bb2db
        fld dword ptr [eax + ebp*8 - 0x2c] //004bb2df
        mov dword ptr [esp + 0x268], edi //004bb2e3
        mov esi, dword ptr [eax + ebp*8 - 0x28] //004bb2ea
        mov dword ptr [esp + 0x26c], esi //004bb2ee
        jmp L_004bb31a //004bb2f5
L_004bb2f7:
        mov ebp, dword ptr [edx] //004bb2f7
        mov eax, dword ptr [ebp] //004bb2f9
        mov dword ptr [esp + 0x264], eax //004bb2fc
        mov edx, dword ptr [ebp + 4] //004bb303
        fld dword ptr [ebp + 4] //004bb306
        mov dword ptr [esp + 0x268], edx //004bb309
        mov esi, dword ptr [ebp + 8] //004bb310
        mov dword ptr [esp + 0x26c], esi //004bb313
L_004bb31a:
        movzx eax, byte ptr [ebx + 0x128] //004bb31a
        test eax, eax //004bb321
        je L_004bb364 //004bb323
        fld dword ptr [ebx + 0x12c] //004bb325
        fmul st(1), st //004bb32b
        fld dword ptr [esp + 0x264] //004bb32d
        fmul st, st(1) //004bb334
        fstp dword ptr [esp + 0x264] //004bb336
        fld dword ptr [esp + 0x26c] //004bb33d
        fmul st, st(1) //004bb344
        fstp dword ptr [esp + 0x26c] //004bb346
        fld dword ptr [raceFactor_1_0f] //004bb34d
        fsubrp st(1), st //004bb353
        fmul dword ptr [raceFactor_2_0f] //004bb355
        faddp st(1), st //004bb35b
        fst dword ptr [esp + 0x268] //004bb35d
L_004bb364:
        fstp st //004bb364
        lea ebp, [esp + 0x270] //004bb366
        lea edx, [esp + 0x264] //004bb36d
        lea eax, [esp + 0x138] //004bb374
        push eax //004bb37b
        mov ecx, ebx //004bb37c
        push edx //004bb37e
        push ebp //004bb37f
        call followOffset //004bb380
        lea eax, [esp + 0x210] //004bb385
        mov ecx, ebx //004bb38c
        push eax //004bb38e
        call getCameraTranslation //004bb38f
        fld dword ptr [esp + 0x270] //004bb394
        fsub dword ptr [esp + 0x210] //004bb39b
        fld dword ptr [esp + 0x274] //004bb3a2
        fxch st(1) //004bb3a9
        fmul st, st //004bb3ab
        fxch st(1) //004bb3ad
        fsub dword ptr [esp + 0x214] //004bb3af
        fmul st, st //004bb3b6
        faddp st(1), st //004bb3b8
        fld dword ptr [esp + 0x278] //004bb3ba
        fsub dword ptr [esp + 0x218] //004bb3c1
        fmul st, st //004bb3c8
        faddp st(1), st //004bb3ca
        fcomp dword ptr [raceFactor_1e04f] //004bb3cc
        fnstsw ax //004bb3d2
        sahf //004bb3d4
        ja L_004bbd6c //004bb3d5
        movzx eax, byte ptr [ebx + 0xbc] //004bb3db
        test eax, eax //004bb3e2
        je L_004bb414 //004bb3e4
        lea edx, [esp + 0x270] //004bb3e6
        lea eax, [esp + 0x288] //004bb3ed
        mov ecx, ebx //004bb3f4
        push eax //004bb3f6
        push edx //004bb3f7
        call traceChaseCamera //004bb3f8
        lea edx, [esp + 0x270] //004bb3fd
        lea eax, [esp + 0x288] //004bb404
        mov ecx, ebx //004bb40b
        push eax //004bb40d
        push edx //004bb40e
        call avoidChaseVehicles //004bb40f
L_004bb414:
        lea eax, [esp + 0x1ec] //004bb414
        mov ecx, ebx //004bb41b
        push eax //004bb41d
        call getCameraTranslation //004bb41e
        lea ebp, [esp + 0x27c] //004bb423
        lea edx, [esp + 0x1ec] //004bb42a
        lea eax, [esp + 0x270] //004bb431
        push dword ptr [esp + 0x2b4] //004bb438
        mov ecx, ebx //004bb43f
        push eax //004bb441
        push edx //004bb442
        push ebp //004bb443
        call followSpring //004bb444
        movzx eax, byte ptr [ebx + 0xbc] //004bb449
        test eax, eax //004bb450
        je L_004bb482 //004bb452
        lea edx, [esp + 0x27c] //004bb454
        lea eax, [esp + 0x288] //004bb45b
        mov ecx, ebx //004bb462
        push eax //004bb464
        push edx //004bb465
        call avoidChaseVehicles //004bb466
        lea edx, [esp + 0x27c] //004bb46b
        lea eax, [esp + 0x288] //004bb472
        mov ecx, ebx //004bb479
        push eax //004bb47b
        push edx //004bb47c
        call traceChaseCamera //004bb47d
L_004bb482:
        lea eax, [esp + 0x27c] //004bb482
        mov ecx, ebx //004bb489
        push eax //004bb48b
        call setCameraTranslation //004bb48c
        movzx eax, byte ptr [ebx + 0xbc] //004bb491
        test eax, eax //004bb498
        jne L_004bb8ef //004bb49a
        movzx eax, byte ptr [ebx + 0x128] //004bb4a0
        test eax, eax //004bb4a7
        je L_004bb8ef //004bb4a9
        mov edx, 0x7f7fffff //004bb4af
        mov ebp, 0xff7fffff //004bb4b4
        mov dword ptr [esp + 0xf8], edx //004bb4b9
        mov dword ptr [esp + 0xfc], edx //004bb4c0
        mov dword ptr [esp + 0x100], edx //004bb4c7
        mov dword ptr [esp + 0xc8], 0x7f7fffff //004bb4ce
        mov dword ptr [esp + 0xcc], 0x7f7fffff //004bb4d9
        mov dword ptr [esp + 0xd0], 0x7f7fffff //004bb4e4
        mov dword ptr [esp + 0xec], ebp //004bb4ef
        mov dword ptr [esp + 0xf0], ebp //004bb4f6
        mov dword ptr [esp + 0xf4], ebp //004bb4fd
        xor ebp, ebp //004bb504
        mov dword ptr [esp + 0xd4], 0xff7fffff //004bb506
        mov dword ptr [esp + 0xd8], 0xff7fffff //004bb511
        mov dword ptr [esp + 0xdc], 0xff7fffff //004bb51c
        fld dword ptr [esp + 0x288] //004bb527
        fld dword ptr [esp + 0x27c] //004bb52e
        fsubr st(1), st //004bb535
        fld st(1) //004bb537
        fld dword ptr [esp + 0x28c] //004bb539
        fxch st(1) //004bb540
        fmul st, st //004bb542
        fld dword ptr [esp + 0x280] //004bb544
        fsubr st(2), st //004bb54b
        fld st(2) //004bb54d
        fld dword ptr [esp + 0x290] //004bb54f
        fxch st(1) //004bb556
        fmul st, st //004bb558
        faddp st(3), st //004bb55a
        fld dword ptr [esp + 0x284] //004bb55c
        fsubr st(1), st //004bb563
        fld st(1) //004bb565
        fmul st, st //004bb567
        faddp st(4), st //004bb569
        fxch st(3) //004bb56b
        fcom dword ptr [raceFactor_9_0f] //004bb56d
        fnstsw ax //004bb573
        sahf //004bb575
        ja L_004bb58b //004bb576
        fstp st //004bb578
        fstp st(3) //004bb57a
        fstp st(4) //004bb57c
        fstp st(1) //004bb57e
        fstp st //004bb580
        fstp st(1) //004bb582
        fstp st //004bb584
        jmp L_004bb896 //004bb586
L_004bb58b:
        fsqrt //004bb58b
        xor ecx, ecx //004bb58d
        fld dword ptr [raceFactor_0_0f] //004bb58f
        fcom st(1) //004bb595
        fnstsw ax //004bb597
        sahf //004bb599
        je L_004bc2c5 //004bb59a
        fxch st(1) //004bb5a0
        fdiv st(7), st //004bb5a2
        fdiv st(5), st //004bb5a4
        fdivp st(2), st //004bb5a6
L_004bb5a8:
        fld dword ptr [raceFactor_1_5f] //004bb5a8
        fmul st(7), st //004bb5ae
        fmul st(5), st //004bb5b0
        fmulp st(2), st //004bb5b2
        fxch st(6) //004bb5b4
        faddp st(5), st //004bb5b6
        fxch st(3) //004bb5b8
        faddp st(1), st //004bb5ba
        fxch st(2) //004bb5bc
        faddp st(1), st //004bb5be
        mov edx, 0x3f800000 //004bb5c0
        mov dword ptr [esp + 0xa8], edx //004bb5c5
        mov dword ptr [esp + 0xac], edx //004bb5cc
        fxch st(2) //004bb5d3
        fstp dword ptr [esp + 0x6c] //004bb5d5
        mov esi, dword ptr [esp + 0x6c] //004bb5d9
        fstp dword ptr [esp + 0x70] //004bb5dd
        fstp dword ptr [esp + 0x74] //004bb5e1
        mov dword ptr [esp + 0xd4], esi //004bb5e5
        mov edi, dword ptr [esp + 0x70] //004bb5ec
        mov dword ptr [esp + 0xd8], edi //004bb5f0
        mov eax, dword ptr [esp + 0x74] //004bb5f7
        mov dword ptr [esp + 0xdc], eax //004bb5fb
        mov dword ptr [esp + 0xc8], esi //004bb602
        mov dword ptr [esp + 0xcc], edi //004bb609
        mov dword ptr [esp + 0xd0], eax //004bb610
        fld dword ptr [esp + 0x288] //004bb617
        mov eax, dword ptr [esp + 0x288] //004bb61e
        mov dword ptr [esp + 0x78], eax //004bb625
        mov eax, dword ptr [esp + 0x28c] //004bb629
        fld dword ptr [esp + 0x28c] //004bb630
        mov dword ptr [esp + 0x7c], eax //004bb637
        fld dword ptr [esp + 0x290] //004bb63b
        mov eax, dword ptr [esp + 0x290] //004bb642
        mov dword ptr [esp + 0x80], eax //004bb649
        fld dword ptr [esp + 0x6c] //004bb650
        fsubr st, st(3) //004bb654
        fld st //004bb656
        fmul st, st //004bb658
        fxch st(3) //004bb65a
        fsub dword ptr [esp + 0x70] //004bb65c
        fld st //004bb660
        fmul st, st //004bb662
        fxch st(3) //004bb664
        fsub dword ptr [esp + 0x74] //004bb666
        fxch st(3) //004bb66a
        faddp st(4), st //004bb66c
        fld st(2) //004bb66e
        fxch st(2) //004bb670
        fst dword ptr [esp + 0x84] //004bb672
        fxch st(2) //004bb679
        fmul st, st //004bb67b
        faddp st(4), st //004bb67d
        fst dword ptr [esp + 0x88] //004bb67f
        fxch st(2) //004bb686
        fst dword ptr [esp + 0x8c] //004bb688
        fld dword ptr [raceFactor_1eneg10f] //004bb68f
        fcom st(4) //004bb695
        fnstsw ax //004bb697
        sahf //004bb699
        jbe L_004bb69e //004bb69a
        fst st(4) //004bb69c
L_004bb69e:
        fstp st //004bb69e
        fld st(3) //004bb6a0
        fsqrt //004bb6a2
        fxch st(4) //004bb6a4
        fst dword ptr [esp + 0xb4] //004bb6a6
        fxch st(6) //004bb6ad
        fcomp st(4) //004bb6af
        fnstsw ax //004bb6b1
        sahf //004bb6b3
        fxch st(3) //004bb6b4
        fst dword ptr [esp + 0xb0] //004bb6b6
        je L_004bc2a9 //004bb6bd
        fld st(1) //004bb6c3
        fdiv st, st(1) //004bb6c5
        fld st(3) //004bb6c7
        fxch st(1) //004bb6c9
        fstp dword ptr [esp + 0x90] //004bb6cb
        fdiv st, st(1) //004bb6d2
        fxch st(1) //004bb6d4
        fdivr st, st(4) //004bb6d6
        fxch st(1) //004bb6d8
        fstp dword ptr [esp + 0x94] //004bb6da
        fstp dword ptr [esp + 0x98] //004bb6e1
L_004bb6e8:
        fdiv st, st(4) //004bb6e8
        fxch st(1) //004bb6ea
        fdiv st, st(4) //004bb6ec
        fxch st(4) //004bb6ee
        fdivp st(2), st //004bb6f0
        fstp dword ptr [esp + 0x9c] //004bb6f2
        lea edi, [esp + 0x3c] //004bb6f9
        lea esi, [esp + 0x104] //004bb6fd
        fxch st(2) //004bb704
        fstp dword ptr [esp + 0xa0] //004bb706
        lea edx, [esp + 0xe0] //004bb70d
        fxch st(1) //004bb714
        fstp dword ptr [esp + 0xa4] //004bb716
        fld dword ptr [esp + 0xc8] //004bb71d
        fcom st(1) //004bb724
        fnstsw ax //004bb726
        sahf //004bb728
        fxch st(1) //004bb729
        jbe L_004bb72f //004bb72b
        fst st(1) //004bb72d
L_004bb72f:
        fld dword ptr [esp + 0xd4] //004bb72f
        fcom st(1) //004bb736
        fnstsw ax //004bb738
        sahf //004bb73a
        jb L_004bb73f //004bb73b
        fst st(1) //004bb73d
L_004bb73f:
        fstp st //004bb73f
        fst dword ptr [esp + 0xd4] //004bb741
        fld dword ptr [esp + 0x7c] //004bb748
        fld dword ptr [esp + 0xcc] //004bb74c
        fcom st(1) //004bb753
        fnstsw ax //004bb755
        sahf //004bb757
        fxch st(1) //004bb758
        jbe L_004bb75e //004bb75a
        fst st(1) //004bb75c
L_004bb75e:
        fld dword ptr [esp + 0xd8] //004bb75e
        fcom st(1) //004bb765
        fnstsw ax //004bb767
        sahf //004bb769
        jb L_004bb76e //004bb76a
        fst st(1) //004bb76c
L_004bb76e:
        fstp st //004bb76e
        fst dword ptr [esp + 0xd8] //004bb770
        fld dword ptr [esp + 0x80] //004bb777
        fld dword ptr [esp + 0xd0] //004bb77e
        fcom st(1) //004bb785
        fnstsw ax //004bb787
        sahf //004bb789
        fxch st(1) //004bb78a
        jbe L_004bb790 //004bb78c
        fst st(1) //004bb78e
L_004bb790:
        fld dword ptr [esp + 0xdc] //004bb790
        fcom st(1) //004bb797
        fnstsw ax //004bb799
        sahf //004bb79b
        lea eax, [esp + 0x30] //004bb79c
        jb L_004bb7a4 //004bb7a0
        fst st(1) //004bb7a2
L_004bb7a4:
        fstp st //004bb7a4
        fst dword ptr [esp + 0xdc] //004bb7a6
        fld dword ptr [esp + 0xa8] //004bb7ad
        fsub st(6), st //004bb7b4
        fsub st(4), st //004bb7b6
        fxch st(6) //004bb7b8
        fstp dword ptr [esp + 0xc8] //004bb7ba
        fxch st(5) //004bb7c1
        fsubp st(1), st //004bb7c3
        fxch st(2) //004bb7c5
        fstp dword ptr [esp + 0xcc] //004bb7c7
        fxch st(1) //004bb7ce
        fstp dword ptr [esp + 0xd0] //004bb7d0
        fld dword ptr [esp + 0xa8] //004bb7d7
        fadd st(2), st //004bb7de
        fadd st(1), st //004bb7e0
        fxch st(2) //004bb7e2
        fstp dword ptr [esp + 0xd4] //004bb7e4
        fxch st(1) //004bb7eb
        faddp st(2), st //004bb7ed
        fstp dword ptr [esp + 0xd8] //004bb7ef
        fstp dword ptr [esp + 0xdc] //004bb7f6
        fld dword ptr [esp + 0x90] //004bb7fd
        fld st //004bb804
        fchs //004bb806
        fld dword ptr [esp + 0x94] //004bb808
        fld st //004bb80f
        fchs //004bb811
        fld dword ptr [esp + 0x98] //004bb813
        fld st //004bb81a
        fchs //004bb81c
        fxch st(4) //004bb81e
        fmul dword ptr [esp + 0x6c] //004bb820
        fxch st(2) //004bb824
        fmul dword ptr [esp + 0x70] //004bb826
        faddp st(2), st //004bb82a
        fxch st(3) //004bb82c
        fmul dword ptr [esp + 0x74] //004bb82e
        faddp st(1), st //004bb832
        fstp dword ptr [esp + 0xc0] //004bb834
        fld dword ptr [esp + 0x78] //004bb83b
        fmulp st(3), st //004bb83f
        fld dword ptr [esp + 0x7c] //004bb841
        fmulp st(1), st //004bb845
        faddp st(2), st //004bb847
        fld dword ptr [esp + 0x80] //004bb849
        fmulp st(1), st //004bb850
        faddp st(1), st //004bb852
        fstp dword ptr [esp + 0xc4] //004bb854
        mov dword ptr [esp + 0x104], ecx //004bb85b
        mov dword ptr [esp + 0xe0], ecx //004bb862
        mov dword ptr [esp + 0xe4], ecx //004bb869
        mov dword ptr [esp + 0xe8], ecx //004bb870
        lea ecx, [esp + 0x48] //004bb877
        push edx //004bb87b
        push esi //004bb87c
        push edi //004bb87d
        push eax //004bb87e
        push ecx //004bb87f
        mov ecx, offset raceVideo + 0x450 //004bb880
        call TraceGroundElements //004bb885
        movzx eax, al //004bb88a
        test eax, eax //004bb88d
        je L_004bb896 //004bb88f
        mov ebp, 1 //004bb891
L_004bb896:
        test ebp, ebp //004bb896
        je L_004bb8b5 //004bb898
        fld dword ptr [raceFactor_neg1_5f] //004bb89a
        fmul dword ptr [esp + 0x2b4] //004bb8a0
        fadd dword ptr [ebx + 0x12c] //004bb8a7
        fst dword ptr [ebx + 0x12c] //004bb8ad
        jmp L_004bb8ce //004bb8b3
L_004bb8b5:
        fld dword ptr [raceFactor_1_2f] //004bb8b5
        fmul dword ptr [esp + 0x2b4] //004bb8bb
        fadd dword ptr [ebx + 0x12c] //004bb8c2
        fst dword ptr [ebx + 0x12c] //004bb8c8
L_004bb8ce:
        add esp, -0xc //004bb8ce
        fstp dword ptr [esp] //004bb8d1
        mov dword ptr [esp + 4], 0x3dcccccd //004bb8d4
        mov dword ptr [esp + 8], 0x3f800000 //004bb8dc
        call limitAnalogValue //004bb8e4
        fstp dword ptr [ebx + 0x12c] //004bb8e9
L_004bb8ef:
        mov edx, dword ptr [esp + 0x27c] //004bb8ef
        mov dword ptr [ebx + 0x50], edx //004bb8f6
        mov ebp, dword ptr [esp + 0x280] //004bb8f9
        mov dword ptr [ebx + 0x54], ebp //004bb900
        mov esi, dword ptr [esp + 0x284] //004bb903
        mov dword ptr [ebx + 0x58], esi //004bb90a
        fld dword ptr [esp + 0x288] //004bb90d
        fsub dword ptr [esp + 0x27c] //004bb914
        fld dword ptr [esp + 0x28c] //004bb91b
        fld st(1) //004bb922
        fmul st, st //004bb924
        fxch st(1) //004bb926
        fsub dword ptr [esp + 0x280] //004bb928
        fld st //004bb92f
        fmul st, st //004bb931
        fld dword ptr [esp + 0x290] //004bb933
        fxch st(1) //004bb93a
        faddp st(3), st //004bb93c
        fsub dword ptr [esp + 0x284] //004bb93e
        fld st //004bb945
        fmul st, st //004bb947
        faddp st(3), st //004bb949
        fxch st(2) //004bb94b
        fsqrt //004bb94d
        fld dword ptr [raceFactor_0_0f] //004bb94f
        fcom st(1) //004bb955
        fnstsw ax //004bb957
        sahf //004bb959
        je L_004bc318 //004bb95a
        fxch st(1) //004bb960
        fdiv st(4), st //004bb962
        fdiv st(2), st //004bb964
        fdivp st(3), st //004bb966
        fxch st(3) //004bb968
        fstp dword ptr [esp + 0x204] //004bb96a
        fstp dword ptr [esp + 0x208] //004bb971
        fstp dword ptr [esp + 0x20c] //004bb978
L_004bb97f:
        mov edx, dword ptr [esp + 0x204] //004bb97f
        fld st //004bb986
        fld dword ptr [esp + 0x204] //004bb988
        fmul st(1), st //004bb98f
        mov dword ptr [ebx + 0x44], edx //004bb991
        mov ebp, dword ptr [esp + 0x208] //004bb994
        fld dword ptr [esp + 0x208] //004bb99b
        fmul st, st(3) //004bb9a2
        mov dword ptr [ebx + 0x48], ebp //004bb9a4
        mov esi, dword ptr [esp + 0x20c] //004bb9a7
        fld dword ptr [esp + 0x20c] //004bb9ae
        fld st //004bb9b5
        fsub st, st(2) //004bb9b7
        mov dword ptr [ebx + 0x4c], esi //004bb9b9
        fxch st(5) //004bb9bc
        fmulp st(1), st //004bb9be
        faddp st(3), st //004bb9c0
        fsubrp st(1), st //004bb9c2
        fld st(2) //004bb9c4
        fmul st, st //004bb9c6
        fld st(2) //004bb9c8
        fmul st, st //004bb9ca
        faddp st(1), st //004bb9cc
        fld st(1) //004bb9ce
        fmul st, st //004bb9d0
        faddp st(1), st //004bb9d2
        fsqrt //004bb9d4
        fcom qword ptr [raceFactor_0_0] //004bb9d6
        fnstsw ax //004bb9dc
        sahf //004bb9de
        je L_004bc2ee //004bb9df
        fdiv st(3), st //004bb9e5
        fdiv st(2), st //004bb9e7
        fdivp st(1), st //004bb9e9
        fxch st(2) //004bb9eb
        fstp dword ptr [esp + 0x294] //004bb9ed
        fstp dword ptr [esp + 0x298] //004bb9f4
        fstp dword ptr [esp + 0x29c] //004bb9fb
L_004bba02:
        mov eax, dword ptr [esp + 0x294] //004bba02
        mov dword ptr [ebx + 0x2c], eax //004bba09
        mov edx, dword ptr [esp + 0x298] //004bba0c
        mov dword ptr [ebx + 0x30], edx //004bba13
        mov ebp, dword ptr [esp + 0x29c] //004bba16
        mov dword ptr [ebx + 0x34], ebp //004bba1d
        fld dword ptr [ebx + 0x44] //004bba20
        fld dword ptr [ebx + 0x48] //004bba23
        fld dword ptr [ebx + 0x4c] //004bba26
        fld st(1) //004bba29
        fld dword ptr [esp + 0x298] //004bba2b
        fld st //004bba32
        fchs //004bba34
        fld dword ptr [esp + 0x29c] //004bba36
        fmul st(3), st //004bba3d
        fxch st(1) //004bba3f
        fmul st, st(4) //004bba41
        faddp st(3), st //004bba43
        fchs //004bba45
        fmul st, st(5) //004bba47
        fld dword ptr [esp + 0x294] //004bba49
        fmul st(4), st //004bba50
        fxch st(4) //004bba52
        faddp st(1), st //004bba54
        fxch st(1) //004bba56
        fmulp st(5), st //004bba58
        fxch st(2) //004bba5a
        fchs //004bba5c
        fmulp st(3), st //004bba5e
        fxch st(2) //004bba60
        faddp st(3), st //004bba62
        fxch st(1) //004bba64
        fstp dword ptr [esp + 0x24c] //004bba66
        fstp dword ptr [esp + 0x250] //004bba6d
        fstp dword ptr [esp + 0x254] //004bba74
        mov esi, dword ptr [esp + 0x24c] //004bba7b
        mov dword ptr [ebx + 0x38], esi //004bba82
        mov edi, dword ptr [esp + 0x250] //004bba85
        mov dword ptr [ebx + 0x3c], edi //004bba8c
        mov eax, dword ptr [esp + 0x254] //004bba8f
        mov dword ptr [ebx + 0x40], eax //004bba96
        xor eax, eax //004bba99
        mov dword ptr [esp + 0x21c], eax //004bba9b
        mov dword ptr [esp + 0x220], eax //004bbaa2
        mov dword ptr [esp + 0x224], eax //004bbaa9
        mov dword ptr [esp + 0x228], eax //004bbab0
        mov dword ptr [esp + 0x22c], eax //004bbab7
        mov dword ptr [esp + 0x230], eax //004bbabe
        mov dword ptr [esp + 0x234], eax //004bbac5
        mov dword ptr [esp + 0x238], eax //004bbacc
        mov dword ptr [esp + 0x23c], eax //004bbad3
        mov dword ptr [esp + 0x240], eax //004bbada
        mov dword ptr [esp + 0x244], eax //004bbae1
        mov dword ptr [esp + 0x248], eax //004bbae8
        fld dword ptr [raceFactor_1_0f] //004bbaef
        mov eax, 0x3f800000 //004bbaf5
        mov dword ptr [esp + 0x23c], eax //004bbafa
        mov dword ptr [esp + 0x22c], eax //004bbb01
        mov dword ptr [esp + 0x21c], eax //004bbb08
        fld dword ptr [ebx + 0x44] //004bbb0f
        fld dword ptr [ebx + 0x2c] //004bbb12
        fld st //004bbb15
        fmul st, st(3) //004bbb17
        fld dword ptr [ebx + 0x38] //004bbb19
        fld st //004bbb1c
        fld st(1) //004bbb1e
        fld dword ptr [esp + 0x220] //004bbb20
        fmul st(2), st //004bbb27
        fxch st(2) //004bbb29
        faddp st(4), st //004bbb2b
        fld st(5) //004bbb2d
        fmul dword ptr [esp + 0x224] //004bbb2f
        faddp st(4), st //004bbb36
        fld st(2) //004bbb38
        fmul st, st(7) //004bbb3a
        fxch st(4) //004bbb3c
        fstp dword ptr [esp + 0x1a4] //004bbb3e
        fld st(4) //004bbb45
        mov edx, dword ptr [esp + 0x1a4] //004bbb47
        fmul dword ptr [esp + 0x228] //004bbb4e
        faddp st(4), st //004bbb55
        fld st(5) //004bbb57
        fmul dword ptr [esp + 0x230] //004bbb59
        faddp st(4), st //004bbb60
        fld st(4) //004bbb62
        fxch st(4) //004bbb64
        fstp dword ptr [esp + 0x1b0] //004bbb66
        mov edi, dword ptr [esp + 0x1b0] //004bbb6d
        fxch st(3) //004bbb74
        fmul dword ptr [esp + 0x234] //004bbb76
        fld dword ptr [esp + 0x238] //004bbb7d
        fmul st(4), st //004bbb84
        fxch st(4) //004bbb86
        faddp st(1), st //004bbb88
        fld st(5) //004bbb8a
        fmul st, st(7) //004bbb8c
        faddp st(1), st //004bbb8e
        fstp dword ptr [esp + 0x1bc] //004bbb90
        fxch st(3) //004bbb97
        fmul dword ptr [esp + 0x240] //004bbb99
        fadd dword ptr [ebx + 0x50] //004bbba0
        fxch st(1) //004bbba3
        fmul dword ptr [esp + 0x244] //004bbba5
        faddp st(1), st //004bbbac
        fxch st(3) //004bbbae
        fmul dword ptr [esp + 0x248] //004bbbb0
        faddp st(3), st //004bbbb7
        fxch st(2) //004bbbb9
        fstp dword ptr [esp + 0x1c8] //004bbbbb
        fld dword ptr [ebx + 0x30] //004bbbc2
        fld st //004bbbc5
        fmul st, st(4) //004bbbc7
        fld dword ptr [ebx + 0x3c] //004bbbc9
        fld st //004bbbcc
        fmulp st(4), st //004bbbce
        fxch st(3) //004bbbd0
        faddp st(1), st //004bbbd2
        fld dword ptr [ebx + 0x48] //004bbbd4
        fld st //004bbbd7
        fld st(1) //004bbbd9
        fxch st(1) //004bbbdb
        fmul dword ptr [esp + 0x224] //004bbbdd
        faddp st(3), st //004bbbe4
        fld st(3) //004bbbe6
        fxch st(3) //004bbbe8
        fstp dword ptr [esp + 0x1a8] //004bbbea
        fld st(4) //004bbbf1
        fmul st, st(7) //004bbbf3
        fxch st(3) //004bbbf5
        fmul dword ptr [esp + 0x228] //004bbbf7
        faddp st(3), st //004bbbfe
        mov ebp, dword ptr [esp + 0x1a8] //004bbc00
        fld dword ptr [esp + 0x230] //004bbc07
        fmul st(1), st //004bbc0e
        fxch st(1) //004bbc10
        faddp st(3), st //004bbc12
        fxch st(2) //004bbc14
        fstp dword ptr [esp + 0x1b4] //004bbc16
        fld st(2) //004bbc1d
        fld st(4) //004bbc1f
        fxch st(1) //004bbc21
        fmul dword ptr [esp + 0x234] //004bbc23
        fxch st(1) //004bbc2a
        fmul st, st(6) //004bbc2c
        faddp st(1), st //004bbc2e
        fld st(1) //004bbc30
        fmul st, st(7) //004bbc32
        faddp st(1), st //004bbc34
        fstp dword ptr [esp + 0x1c0] //004bbc36
        mov eax, dword ptr [esp + 0x1b4] //004bbc3d
        fxch st(2) //004bbc44
        fmul dword ptr [esp + 0x240] //004bbc46
        fadd dword ptr [ebx + 0x54] //004bbc4d
        fxch st(3) //004bbc50
        fmul dword ptr [esp + 0x244] //004bbc52
        faddp st(3), st //004bbc59
        fxch st(1) //004bbc5b
        fmul dword ptr [esp + 0x248] //004bbc5d
        faddp st(2), st //004bbc64
        fxch st(1) //004bbc66
        fstp dword ptr [esp + 0x1cc] //004bbc68
        fld dword ptr [ebx + 0x34] //004bbc6f
        fld st //004bbc72
        fmul st, st(4) //004bbc74
        fld dword ptr [ebx + 0x40] //004bbc76
        fmul st(4), st //004bbc79
        fld dword ptr [esp + 0x220] //004bbc7b
        fmul st, st(1) //004bbc82
        faddp st(2), st //004bbc84
        fld dword ptr [ebx + 0x4c] //004bbc86
        fmul st(4), st //004bbc89
        fld dword ptr [esp + 0x224] //004bbc8b
        fmul st, st(1) //004bbc92
        faddp st(3), st //004bbc94
        fxch st(2) //004bbc96
        fstp dword ptr [esp + 0x1ac] //004bbc98
        fld st //004bbc9f
        fmul st, st(6) //004bbca1
        fld dword ptr [esp + 0x228] //004bbca3
        fmul st, st(4) //004bbcaa
        faddp st(1), st //004bbcac
        faddp st(4), st //004bbcae
        fxch st(1) //004bbcb0
        fmul st(5), st //004bbcb2
        fxch st(3) //004bbcb4
        fstp dword ptr [esp + 0x1b8] //004bbcb6
        mov esi, dword ptr [esp + 0x1ac] //004bbcbd
        fld dword ptr [esp + 0x234] //004bbcc4
        fmul st, st(2) //004bbccb
        faddp st(4), st //004bbccd
        fxch st(4) //004bbccf
        faddp st(3), st //004bbcd1
        fxch st(2) //004bbcd3
        fstp dword ptr [esp + 0x1c4] //004bbcd5
        fxch st(1) //004bbcdc
        fmul dword ptr [esp + 0x240] //004bbcde
        fadd dword ptr [ebx + 0x58] //004bbce5
        fxch st(2) //004bbce8
        fmul dword ptr [esp + 0x244] //004bbcea
        faddp st(2), st //004bbcf1
        fmul dword ptr [esp + 0x248] //004bbcf3
        faddp st(1), st //004bbcfa
        fstp dword ptr [esp + 0x1d0] //004bbcfc
        mov dword ptr [ebx + 0x2c], edx //004bbd03
        mov dword ptr [ebx + 0x30], ebp //004bbd06
        mov dword ptr [ebx + 0x34], esi //004bbd09
        mov dword ptr [ebx + 0x38], edi //004bbd0c
        mov dword ptr [ebx + 0x3c], eax //004bbd0f
        mov eax, dword ptr [esp + 0x1b8] //004bbd12
        mov dword ptr [ebx + 0x40], eax //004bbd19
        mov eax, dword ptr [esp + 0x1bc] //004bbd1c
        mov dword ptr [ebx + 0x44], eax //004bbd23
        mov eax, dword ptr [esp + 0x1c0] //004bbd26
        mov dword ptr [ebx + 0x48], eax //004bbd2d
        mov eax, dword ptr [esp + 0x1c4] //004bbd30
        mov dword ptr [ebx + 0x4c], eax //004bbd37
        mov eax, dword ptr [esp + 0x1c8] //004bbd3a
        mov dword ptr [ebx + 0x50], eax //004bbd41
        mov eax, dword ptr [esp + 0x1cc] //004bbd44
        mov dword ptr [ebx + 0x54], eax //004bbd4b
        mov eax, dword ptr [esp + 0x1d0] //004bbd4e
        mov dword ptr [ebx + 0x58], eax //004bbd55
        mov byte ptr [ebx + 0x8c], 0 //004bbd58
        add esp, 0x2a0 //004bbd5f
        pop ebx //004bbd65
        pop ebp //004bbd66
        pop esi //004bbd67
        pop edi //004bbd68
        ret 4 //004bbd69
L_004bbd6c:
        lea eax, [esp + 0x270] //004bbd6c
        mov ecx, ebx //004bbd73
        push eax //004bbd75
        call setCameraTranslation //004bbd76
        lea eax, [esp + 0x1e0] //004bbd7b
        mov ecx, ebx //004bbd82
        push eax //004bbd84
        call getCameraTranslation //004bbd85
        mov edx, dword ptr [esp + 0x1e0] //004bbd8a
        mov dword ptr [ebx + 0x50], edx //004bbd91
        mov ebp, dword ptr [esp + 0x1e4] //004bbd94
        mov dword ptr [ebx + 0x54], ebp //004bbd9b
        mov esi, dword ptr [esp + 0x1e8] //004bbd9e
        mov dword ptr [ebx + 0x58], esi //004bbda5
        fld dword ptr [esp + 0x288] //004bbda8
        fsub dword ptr [esp + 0x1e0] //004bbdaf
        fld dword ptr [esp + 0x28c] //004bbdb6
        fld st(1) //004bbdbd
        fmul st, st //004bbdbf
        fxch st(1) //004bbdc1
        fsub dword ptr [esp + 0x1e4] //004bbdc3
        fld st //004bbdca
        fmul st, st //004bbdcc
        fld dword ptr [esp + 0x290] //004bbdce
        fxch st(1) //004bbdd5
        faddp st(3), st //004bbdd7
        fsub dword ptr [esp + 0x1e8] //004bbdd9
        fld st //004bbde0
        fmul st, st //004bbde2
        faddp st(3), st //004bbde4
        fxch st(2) //004bbde6
        fsqrt //004bbde8
        fld dword ptr [raceFactor_0_0f] //004bbdea
        fcom st(1) //004bbdf0
        fnstsw ax //004bbdf2
        sahf //004bbdf4
        je L_004bc36a //004bbdf5
        fxch st(1) //004bbdfb
        fdiv st(4), st //004bbdfd
        fdiv st(2), st //004bbdff
        fdivp st(3), st //004bbe01
        fxch st(3) //004bbe03
        fstp dword ptr [esp + 0x168] //004bbe05
        fstp dword ptr [esp + 0x16c] //004bbe0c
        fstp dword ptr [esp + 0x170] //004bbe13
L_004bbe1a:
        mov edx, dword ptr [esp + 0x168] //004bbe1a
        fld st //004bbe21
        fld dword ptr [esp + 0x168] //004bbe23
        fmul st(1), st //004bbe2a
        mov dword ptr [ebx + 0x44], edx //004bbe2c
        mov ebp, dword ptr [esp + 0x16c] //004bbe2f
        fld dword ptr [esp + 0x16c] //004bbe36
        fmul st, st(3) //004bbe3d
        mov dword ptr [ebx + 0x48], ebp //004bbe3f
        mov esi, dword ptr [esp + 0x170] //004bbe42
        fld dword ptr [esp + 0x170] //004bbe49
        fld st //004bbe50
        fsub st, st(2) //004bbe52
        mov dword ptr [ebx + 0x4c], esi //004bbe54
        fxch st(5) //004bbe57
        fmulp st(1), st //004bbe59
        faddp st(3), st //004bbe5b
        fsubrp st(1), st //004bbe5d
        fld st(2) //004bbe5f
        fmul st, st //004bbe61
        fld st(2) //004bbe63
        fmul st, st //004bbe65
        faddp st(1), st //004bbe67
        fld st(1) //004bbe69
        fmul st, st //004bbe6b
        faddp st(1), st //004bbe6d
        fsqrt //004bbe6f
        fcom qword ptr [raceFactor_0_0] //004bbe71
        fnstsw ax //004bbe77
        sahf //004bbe79
        je L_004bc340 //004bbe7a
        fdiv st(3), st //004bbe80
        fdiv st(2), st //004bbe82
        fdivp st(1), st //004bbe84
        fxch st(2) //004bbe86
        fstp dword ptr [esp + 0x258] //004bbe88
        fstp dword ptr [esp + 0x25c] //004bbe8f
        fstp dword ptr [esp + 0x260] //004bbe96
L_004bbe9d:
        mov eax, dword ptr [esp + 0x258] //004bbe9d
        mov dword ptr [ebx + 0x2c], eax //004bbea4
        mov edx, dword ptr [esp + 0x25c] //004bbea7
        mov dword ptr [ebx + 0x30], edx //004bbeae
        mov ebp, dword ptr [esp + 0x260] //004bbeb1
        mov dword ptr [ebx + 0x34], ebp //004bbeb8
        fld dword ptr [ebx + 0x44] //004bbebb
        fld dword ptr [ebx + 0x48] //004bbebe
        fld dword ptr [ebx + 0x4c] //004bbec1
        fld st(1) //004bbec4
        fld dword ptr [esp + 0x25c] //004bbec6
        fld st //004bbecd
        fchs //004bbecf
        fld dword ptr [esp + 0x260] //004bbed1
        fmul st(3), st //004bbed8
        fxch st(1) //004bbeda
        fmul st, st(4) //004bbedc
        faddp st(3), st //004bbede
        fchs //004bbee0
        fmul st, st(5) //004bbee2
        fld dword ptr [esp + 0x258] //004bbee4
        fmul st(4), st //004bbeeb
        fxch st(4) //004bbeed
        faddp st(1), st //004bbeef
        fxch st(1) //004bbef1
        fmulp st(5), st //004bbef3
        fxch st(2) //004bbef5
        fchs //004bbef7
        fmulp st(3), st //004bbef9
        fxch st(2) //004bbefb
        faddp st(3), st //004bbefd
        fxch st(1) //004bbeff
        fstp dword ptr [esp + 0x1d4] //004bbf01
        fstp dword ptr [esp + 0x1d8] //004bbf08
        fstp dword ptr [esp + 0x1dc] //004bbf0f
        mov esi, dword ptr [esp + 0x1d4] //004bbf16
        mov dword ptr [ebx + 0x38], esi //004bbf1d
        mov edi, dword ptr [esp + 0x1d8] //004bbf20
        mov dword ptr [ebx + 0x3c], edi //004bbf27
        mov eax, dword ptr [esp + 0x1dc] //004bbf2a
        mov dword ptr [ebx + 0x40], eax //004bbf31
        xor eax, eax //004bbf34
        mov dword ptr [esp + 0x174], eax //004bbf36
        mov dword ptr [esp + 0x178], eax //004bbf3d
        mov dword ptr [esp + 0x17c], eax //004bbf44
        mov dword ptr [esp + 0x180], eax //004bbf4b
        mov dword ptr [esp + 0x184], eax //004bbf52
        mov dword ptr [esp + 0x188], eax //004bbf59
        mov dword ptr [esp + 0x18c], eax //004bbf60
        mov dword ptr [esp + 0x190], eax //004bbf67
        mov dword ptr [esp + 0x194], eax //004bbf6e
        mov dword ptr [esp + 0x198], eax //004bbf75
        mov dword ptr [esp + 0x19c], eax //004bbf7c
        mov dword ptr [esp + 0x1a0], eax //004bbf83
        fld dword ptr [raceFactor_1_0f] //004bbf8a
        mov eax, 0x3f800000 //004bbf90
        mov dword ptr [esp + 0x194], eax //004bbf95
        mov dword ptr [esp + 0x184], eax //004bbf9c
        mov dword ptr [esp + 0x174], eax //004bbfa3
        fld dword ptr [ebx + 0x44] //004bbfaa
        fld dword ptr [ebx + 0x2c] //004bbfad
        fld st //004bbfb0
        fmul st, st(3) //004bbfb2
        fld dword ptr [ebx + 0x38] //004bbfb4
        fld st //004bbfb7
        fld st(1) //004bbfb9
        fld dword ptr [esp + 0x178] //004bbfbb
        fmul st(2), st //004bbfc2
        fxch st(2) //004bbfc4
        faddp st(4), st //004bbfc6
        fld st(5) //004bbfc8
        fmul dword ptr [esp + 0x17c] //004bbfca
        faddp st(4), st //004bbfd1
        fld st(2) //004bbfd3
        fmul st, st(7) //004bbfd5
        fxch st(4) //004bbfd7
        fstp dword ptr [esp + 0x108] //004bbfd9
        fld st(4) //004bbfe0
        mov edx, dword ptr [esp + 0x108] //004bbfe2
        fmul dword ptr [esp + 0x180] //004bbfe9
        faddp st(4), st //004bbff0
        fld st(5) //004bbff2
        fmul dword ptr [esp + 0x188] //004bbff4
        faddp st(4), st //004bbffb
        fld st(4) //004bbffd
        fxch st(4) //004bbfff
        fstp dword ptr [esp + 0x114] //004bc001
        mov edi, dword ptr [esp + 0x114] //004bc008
        fxch st(3) //004bc00f
        fmul dword ptr [esp + 0x18c] //004bc011
        fld dword ptr [esp + 0x190] //004bc018
        fmul st(4), st //004bc01f
        fxch st(4) //004bc021
        faddp st(1), st //004bc023
        fld st(5) //004bc025
        fmul st, st(7) //004bc027
        faddp st(1), st //004bc029
        fstp dword ptr [esp + 0x120] //004bc02b
        fxch st(3) //004bc032
        fmul dword ptr [esp + 0x198] //004bc034
        fadd dword ptr [ebx + 0x50] //004bc03b
        fxch st(1) //004bc03e
        fmul dword ptr [esp + 0x19c] //004bc040
        faddp st(1), st //004bc047
        fxch st(3) //004bc049
        fmul dword ptr [esp + 0x1a0] //004bc04b
        faddp st(3), st //004bc052
        fxch st(2) //004bc054
        fstp dword ptr [esp + 0x12c] //004bc056
        fld dword ptr [ebx + 0x30] //004bc05d
        fld st //004bc060
        fmul st, st(4) //004bc062
        fld dword ptr [ebx + 0x3c] //004bc064
        fld st //004bc067
        fmulp st(4), st //004bc069
        fxch st(3) //004bc06b
        faddp st(1), st //004bc06d
        fld dword ptr [ebx + 0x48] //004bc06f
        fld st //004bc072
        fld st(1) //004bc074
        fxch st(1) //004bc076
        fmul dword ptr [esp + 0x17c] //004bc078
        faddp st(3), st //004bc07f
        fld st(3) //004bc081
        fxch st(3) //004bc083
        fstp dword ptr [esp + 0x10c] //004bc085
        fld st(4) //004bc08c
        fmul st, st(7) //004bc08e
        fxch st(3) //004bc090
        fmul dword ptr [esp + 0x180] //004bc092
        faddp st(3), st //004bc099
        mov ebp, dword ptr [esp + 0x10c] //004bc09b
        fld dword ptr [esp + 0x188] //004bc0a2
        fmul st(1), st //004bc0a9
        fxch st(1) //004bc0ab
        faddp st(3), st //004bc0ad
        fxch st(2) //004bc0af
        fstp dword ptr [esp + 0x118] //004bc0b1
        fld st(2) //004bc0b8
        fld st(4) //004bc0ba
        fxch st(1) //004bc0bc
        fmul dword ptr [esp + 0x18c] //004bc0be
        fxch st(1) //004bc0c5
        fmul st, st(6) //004bc0c7
        faddp st(1), st //004bc0c9
        fld st(1) //004bc0cb
        fmul st, st(7) //004bc0cd
        faddp st(1), st //004bc0cf
        fstp dword ptr [esp + 0x124] //004bc0d1
        mov eax, dword ptr [esp + 0x118] //004bc0d8
        fxch st(2) //004bc0df
        fmul dword ptr [esp + 0x198] //004bc0e1
        fadd dword ptr [ebx + 0x54] //004bc0e8
        fxch st(3) //004bc0eb
        fmul dword ptr [esp + 0x19c] //004bc0ed
        faddp st(3), st //004bc0f4
        fxch st(1) //004bc0f6
        fmul dword ptr [esp + 0x1a0] //004bc0f8
        faddp st(2), st //004bc0ff
        fxch st(1) //004bc101
        fstp dword ptr [esp + 0x130] //004bc103
        fld dword ptr [ebx + 0x34] //004bc10a
        fld st //004bc10d
        fmul st, st(4) //004bc10f
        fld dword ptr [ebx + 0x40] //004bc111
        fmul st(4), st //004bc114
        fld dword ptr [esp + 0x178] //004bc116
        fmul st, st(1) //004bc11d
        faddp st(2), st //004bc11f
        fld dword ptr [ebx + 0x4c] //004bc121
        fmul st(4), st //004bc124
        fld dword ptr [esp + 0x17c] //004bc126
        fmul st, st(1) //004bc12d
        faddp st(3), st //004bc12f
        fxch st(2) //004bc131
        fstp dword ptr [esp + 0x110] //004bc133
        fld st //004bc13a
        fmul st, st(6) //004bc13c
        fld dword ptr [esp + 0x180] //004bc13e
        fmul st, st(4) //004bc145
        faddp st(1), st //004bc147
        faddp st(4), st //004bc149
        fxch st(1) //004bc14b
        fmul st(5), st //004bc14d
        fxch st(3) //004bc14f
        fstp dword ptr [esp + 0x11c] //004bc151
        mov esi, dword ptr [esp + 0x110] //004bc158
        fld dword ptr [esp + 0x18c] //004bc15f
        fmul st, st(2) //004bc166
        faddp st(4), st //004bc168
        fxch st(4) //004bc16a
        faddp st(3), st //004bc16c
        fxch st(2) //004bc16e
        fstp dword ptr [esp + 0x128] //004bc170
        fxch st(1) //004bc177
        fmul dword ptr [esp + 0x198] //004bc179
        fadd dword ptr [ebx + 0x58] //004bc180
        fxch st(2) //004bc183
        fmul dword ptr [esp + 0x19c] //004bc185
        faddp st(2), st //004bc18c
        fmul dword ptr [esp + 0x1a0] //004bc18e
        faddp st(1), st //004bc195
        fstp dword ptr [esp + 0x134] //004bc197
        mov dword ptr [ebx + 0x2c], edx //004bc19e
        mov dword ptr [ebx + 0x30], ebp //004bc1a1
        mov dword ptr [ebx + 0x34], esi //004bc1a4
        mov dword ptr [ebx + 0x38], edi //004bc1a7
        mov dword ptr [ebx + 0x3c], eax //004bc1aa
        mov eax, dword ptr [esp + 0x11c] //004bc1ad
        mov dword ptr [ebx + 0x40], eax //004bc1b4
        mov eax, dword ptr [esp + 0x120] //004bc1b7
        mov dword ptr [ebx + 0x44], eax //004bc1be
        mov eax, dword ptr [esp + 0x124] //004bc1c1
        mov dword ptr [ebx + 0x48], eax //004bc1c8
        mov eax, dword ptr [esp + 0x128] //004bc1cb
        mov dword ptr [ebx + 0x4c], eax //004bc1d2
        mov eax, dword ptr [esp + 0x12c] //004bc1d5
        mov dword ptr [ebx + 0x50], eax //004bc1dc
        mov eax, dword ptr [esp + 0x130] //004bc1df
        mov dword ptr [ebx + 0x54], eax //004bc1e6
        mov eax, dword ptr [esp + 0x134] //004bc1e9
        mov dword ptr [ebx + 0x58], eax //004bc1f0
        mov byte ptr [ebx + 0x8c], 0 //004bc1f3
        add esp, 0x2a0 //004bc1fa
        pop ebx //004bc200
        pop ebp //004bc201
        pop esi //004bc202
        pop edi //004bc203
        ret 4 //004bc204
L_004bc207:
        fxch st(1) //004bc207
        fst dword ptr [ebx + 0x110] //004bc209
        jmp L_004baf58 //004bc20f
L_004bc214:
        mov ecx, dword ptr [esp + 0x20] //004bc214
        mov ebx, dword ptr [esp + 0x24] //004bc218
        lea eax, [esi + esi] //004bc21c
        add eax, eax //004bc21f
        sub eax, esi //004bc221
        add eax, eax //004bc223
        mov esi, dword ptr [edx] //004bc225
        mov edx, dword ptr [esi + eax*8] //004bc227
        mov dword ptr [esp + 0x1f8], edx //004bc22a
        mov ebp, dword ptr [esi + eax*8 + 4] //004bc231
        mov dword ptr [esp + 0x1fc], ebp //004bc235
        mov edi, dword ptr [esi + eax*8 + 8] //004bc23c
        mov dword ptr [esp + 0x200], edi //004bc240
        jmp L_004bb0f4 //004bc247
L_004bc24c:
        mov ebp, dword ptr [edx] //004bc24c
        mov eax, dword ptr [ebp] //004bc24e
        mov dword ptr [esp + 0x1f8], eax //004bc251
        mov edx, dword ptr [ebp + 4] //004bc258
        mov dword ptr [esp + 0x1fc], edx //004bc25b
        mov esi, dword ptr [ebp + 8] //004bc262
        mov dword ptr [esp + 0x200], esi //004bc265
        jmp L_004bb0f4 //004bc26c
L_004bc271:
        mov ebx, dword ptr [esp + 0x24] //004bc271
        lea ebp, [edi + edi] //004bc275
        add ebp, ebp //004bc278
        sub ebp, edi //004bc27a
        add ebp, ebp //004bc27c
        mov eax, dword ptr [edx] //004bc27e
        mov edx, dword ptr [eax + ebp*8] //004bc280
        mov dword ptr [esp + 0x264], edx //004bc283
        fld dword ptr [eax + ebp*8 + 4] //004bc28a
        mov edi, dword ptr [eax + ebp*8 + 4] //004bc28e
        mov dword ptr [esp + 0x268], edi //004bc292
        mov esi, dword ptr [eax + ebp*8 + 8] //004bc299
        mov dword ptr [esp + 0x26c], esi //004bc29d
        jmp L_004bb31a //004bc2a4
L_004bc2a9:
        fstp st //004bc2a9
        mov dword ptr [esp + 0x90], edx //004bc2ab
        mov dword ptr [esp + 0x94], ecx //004bc2b2
        mov dword ptr [esp + 0x98], ecx //004bc2b9
        jmp L_004bb6e8 //004bc2c0
L_004bc2c5:
        fstp st(1) //004bc2c5
        fstp st(4) //004bc2c7
        fstp st(5) //004bc2c9
        fstp st(4) //004bc2cb
        fld dword ptr [raceFactor_0_0f] //004bc2cd
        fld dword ptr [raceFactor_0_0f] //004bc2d3
        fld dword ptr [raceFactor_0_0f] //004bc2d9
        fxch st(1) //004bc2df
        fxch st(4) //004bc2e1
        fxch st(2) //004bc2e3
        fxch st(6) //004bc2e5
        fxch st(2) //004bc2e7
        jmp L_004bb5a8 //004bc2e9
L_004bc2ee:
        fstp st(1) //004bc2ee
        fstp st(2) //004bc2f0
        fstp st //004bc2f2
        fstp st //004bc2f4
        mov dword ptr [esp + 0x294], 0x3f800000 //004bc2f6
        xor eax, eax //004bc301
        xor edx, edx //004bc303
        mov dword ptr [esp + 0x298], eax //004bc305
        mov dword ptr [esp + 0x29c], edx //004bc30c
        jmp L_004bba02 //004bc313
L_004bc318:
        fstp st(1) //004bc318
        fstp st(3) //004bc31a
        fstp st //004bc31c
        fstp st //004bc31e
        xor eax, eax //004bc320
        xor edx, edx //004bc322
        xor ebp, ebp //004bc324
        mov dword ptr [esp + 0x204], eax //004bc326
        mov dword ptr [esp + 0x208], edx //004bc32d
        mov dword ptr [esp + 0x20c], ebp //004bc334
        jmp L_004bb97f //004bc33b
L_004bc340:
        fstp st(1) //004bc340
        fstp st(2) //004bc342
        fstp st //004bc344
        fstp st //004bc346
        mov dword ptr [esp + 0x258], 0x3f800000 //004bc348
        xor eax, eax //004bc353
        xor edx, edx //004bc355
        mov dword ptr [esp + 0x25c], eax //004bc357
        mov dword ptr [esp + 0x260], edx //004bc35e
        jmp L_004bbe9d //004bc365
L_004bc36a:
        fstp st(1) //004bc36a
        fstp st(3) //004bc36c
        fstp st //004bc36e
        fstp st //004bc370
        xor eax, eax //004bc372
        xor edx, edx //004bc374
        xor ebp, ebp //004bc376
        mov dword ptr [esp + 0x168], eax //004bc378
        mov dword ptr [esp + 0x16c], edx //004bc37f
        mov dword ptr [esp + 0x170], ebp //004bc386
        jmp L_004bbe1a //004bc38d
L_004bc392:
        mov ebp, dword ptr [edx] //004bc392
        mov eax, dword ptr [ebp] //004bc394
        mov dword ptr [esp + 0x264], eax //004bc397
        mov edx, dword ptr [ebp + 4] //004bc39e
        fld dword ptr [ebp + 4] //004bc3a1
        mov dword ptr [esp + 0x268], edx //004bc3a4
        mov esi, dword ptr [ebp + 8] //004bc3ab
        mov dword ptr [esp + 0x26c], esi //004bc3ae
        jmp L_004bb31a //004bc3b5
L_004bc3ba:
        add esp, 0x2a0 //004bc3ba
        pop ebx //004bc3c0
        pop ebp //004bc3c1
        pop esi //004bc3c2
        pop edi //004bc3c3
        ret 4 //004bc3c4
    }
}

extern "C" __declspec(naked) void raceMethod_004bc43c() {
    __asm {
        push edi //004bc43c
        push esi //004bc43d
        push ebp //004bc43e
        push ebx //004bc43f
        sub esp, 0x1b8 //004bc440
        mov ebx, ecx //004bc446
        cmp dword ptr [ebx + 0x28], 0 //004bc448
        je L_004bea30 //004bc44c
        mov ecx, ebx //004bc452
        call camera_state::resetFollow //004bc454
        lea edx, [ebx + 0x2c] //004bc459
        xor eax, eax //004bc45c
        mov dword ptr [edx], eax //004bc45e
        mov dword ptr [edx + 4], eax //004bc460
        mov dword ptr [edx + 8], eax //004bc463
        mov dword ptr [edx + 0xc], eax //004bc466
        mov dword ptr [edx + 0x10], eax //004bc469
        mov dword ptr [edx + 0x14], eax //004bc46c
        mov dword ptr [edx + 0x18], eax //004bc46f
        mov dword ptr [edx + 0x1c], eax //004bc472
        mov dword ptr [edx + 0x20], eax //004bc475
        mov dword ptr [edx + 0x24], eax //004bc478
        mov dword ptr [edx + 0x28], eax //004bc47b
        mov dword ptr [edx + 0x2c], eax //004bc47e
        mov eax, 0x3f800000 //004bc481
        mov ecx, dword ptr [ebx + 0x28] //004bc486
        lea edx, [esp + 0xd4] //004bc489
        mov dword ptr [ebx + 0x4c], eax //004bc490
        mov dword ptr [ebx + 0x3c], eax //004bc493
        mov dword ptr [ebx + 0x2c], eax //004bc496
        mov ebp, dword ptr [ecx] //004bc499
        push edx //004bc49b
        call dword ptr [ebp + 4] //004bc49c
        mov esi, dword ptr [ebx + 0x140] //004bc49f
        mov edx, dword ptr [esi + 8] //004bc4a5
        cmp edx, 1 //004bc4a8
        je L_004bea0b //004bc4ab
        mov ebp, dword ptr [esi + 4] //004bc4b1
        cmp dword ptr [ebp], 0 //004bc4b4
        jge L_004bc5c2 //004bc4b8
        cmp dword ptr [ebp + edx*4 - 4], 0 //004bc4be
        jle L_004bc594 //004bc4c3
        xor eax, eax //004bc4c9
        lea ecx, [edx - 1] //004bc4cb
        dec edx //004bc4ce
        cmp edx, 1 //004bc4cf
        jle L_004bc4fd //004bc4d2
L_004bc4d4:
        lea edx, [ecx + eax] //004bc4d4
        mov edi, edx //004bc4d7
        shr edi, 0x1f //004bc4d9
        add edx, edi //004bc4dc
        sar edx, 1 //004bc4de
        mov edi, dword ptr [ebp + edx*4] //004bc4e0
        test edi, edi //004bc4e4
        je L_004be89d //004bc4e6
        jge L_004bc4f2 //004bc4ec
        mov eax, edx //004bc4ee
        jmp L_004bc4f4 //004bc4f0
L_004bc4f2:
        mov ecx, edx //004bc4f2
L_004bc4f4:
        mov edx, ecx //004bc4f4
        sub edx, eax //004bc4f6
        cmp edx, 1 //004bc4f8
        jg L_004bc4d4 //004bc4fb
L_004bc4fd:
        lea edx, [eax + eax] //004bc4fd
        add edx, edx //004bc500
        sub edx, eax //004bc502
        add edx, edx //004bc504
        mov esi, dword ptr [esi] //004bc506
        mov eax, dword ptr [ebp + eax*4] //004bc508
        fld dword ptr [esi + edx*8 + 0x24] //004bc50c
        mov edi, eax //004bc510
        neg edi //004bc512
        fld dword ptr [esi + edx*8 + 0x28] //004bc514
        mov ebp, dword ptr [ebp + ecx*4] //004bc518
        sub ebp, eax //004bc51c
        fld dword ptr [esi + edx*8 + 0x2c] //004bc51e
        mov dword ptr [esp + 4], edi //004bc522
        fild dword ptr [esp + 4] //004bc526
        mov dword ptr [esp + 0xc], ebp //004bc52a
        fild dword ptr [esp + 0xc] //004bc52e
        fdivp st(1), st //004bc532
        fmul st(3), st //004bc534
        fmul st(2), st //004bc536
        fmul st(1), st //004bc538
        fxch st(3) //004bc53a
        fadd dword ptr [esi + edx*8 + 0x18] //004bc53c
        fmul st, st(3) //004bc540
        fxch st(2) //004bc542
        fadd dword ptr [esi + edx*8 + 0x1c] //004bc544
        fmul st, st(3) //004bc548
        fxch st(1) //004bc54a
        fadd dword ptr [esi + edx*8 + 0x20] //004bc54c
        fmul st, st(3) //004bc550
        fxch st(2) //004bc552
        fadd dword ptr [esi + edx*8 + 0xc] //004bc554
        fmul st, st(3) //004bc558
        fxch st(1) //004bc55a
        fadd dword ptr [esi + edx*8 + 0x10] //004bc55c
        fmul st, st(3) //004bc560
        fxch st(2) //004bc562
        fadd dword ptr [esi + edx*8 + 0x14] //004bc564
        fmulp st(3), st //004bc568
        fadd dword ptr [esi + edx*8] //004bc56a
        fxch st(1) //004bc56d
        fadd dword ptr [esi + edx*8 + 4] //004bc56f
        fxch st(2) //004bc573
        fadd dword ptr [esi + edx*8 + 8] //004bc575
        fxch st(1) //004bc579
        fstp dword ptr [esp + 0x14c] //004bc57b
        fxch st(1) //004bc582
        fstp dword ptr [esp + 0x150] //004bc584
        fstp dword ptr [esp + 0x154] //004bc58b
        jmp L_004bc5e2 //004bc592
L_004bc594:
        lea ebp, [edx + edx] //004bc594
        add ebp, ebp //004bc597
        sub ebp, edx //004bc599
        add ebp, ebp //004bc59b
        mov eax, dword ptr [esi] //004bc59d
        mov edx, dword ptr [eax + ebp*8 - 0x30] //004bc59f
        mov dword ptr [esp + 0x14c], edx //004bc5a3
        mov esi, dword ptr [eax + ebp*8 - 0x2c] //004bc5aa
        mov dword ptr [esp + 0x150], esi //004bc5ae
        mov edi, dword ptr [eax + ebp*8 - 0x28] //004bc5b5
        mov dword ptr [esp + 0x154], edi //004bc5b9
        jmp L_004bc5e2 //004bc5c0
L_004bc5c2:
        mov ebp, dword ptr [esi] //004bc5c2
        mov eax, dword ptr [ebp] //004bc5c4
        mov dword ptr [esp + 0x14c], eax //004bc5c7
        mov edx, dword ptr [ebp + 4] //004bc5ce
        mov dword ptr [esp + 0x150], edx //004bc5d1
        mov esi, dword ptr [ebp + 8] //004bc5d8
        mov dword ptr [esp + 0x154], esi //004bc5db
L_004bc5e2:
        movzx eax, byte ptr [ebx + 0x138] //004bc5e2
        test eax, eax //004bc5e9
        je L_004bd3d6 //004bc5eb
        mov eax, dword ptr [esp + 0x14c] //004bc5f1
        mov dword ptr [ebx + 0x50], eax //004bc5f8
        mov edx, dword ptr [esp + 0x150] //004bc5fb
        mov eax, dword ptr [ebx + 0x144] //004bc602
        mov dword ptr [ebx + 0x54], edx //004bc608
        mov ebp, dword ptr [esp + 0x154] //004bc60b
        mov dword ptr [ebx + 0x58], ebp //004bc612
        mov edx, dword ptr [eax + 8] //004bc615
        cmp edx, 1 //004bc618
        je L_004be914 //004bc61b
        mov esi, dword ptr [eax + 4] //004bc621
        cmp dword ptr [esi], 0 //004bc624
        jge L_004bd36d //004bc627
        cmp dword ptr [esi + edx*4 - 4], 0 //004bc62d
        jle L_004bd329 //004bc632
        xor ebp, ebp //004bc638
        lea ecx, [edx - 1] //004bc63a
        dec edx //004bc63d
        cmp edx, 1 //004bc63e
        jle L_004bc66b //004bc641
L_004bc643:
        lea edx, [ecx + ebp] //004bc643
        mov edi, edx //004bc646
        shr edi, 0x1f //004bc648
        add edx, edi //004bc64b
        sar edx, 1 //004bc64d
        mov edi, dword ptr [esi + edx*4] //004bc64f
        test edi, edi //004bc652
        je L_004be8cd //004bc654
        jge L_004bc660 //004bc65a
        mov ebp, edx //004bc65c
        jmp L_004bc662 //004bc65e
L_004bc660:
        mov ecx, edx //004bc660
L_004bc662:
        mov edx, ecx //004bc662
        sub edx, ebp //004bc664
        cmp edx, 1 //004bc666
        jg L_004bc643 //004bc669
L_004bc66b:
        mov edi, dword ptr [eax] //004bc66b
        lea edx, [ebp + ebp] //004bc66d
        add edx, edx //004bc671
        add edx, edx //004bc673
        lea eax, [ecx + ecx] //004bc675
        add eax, eax //004bc678
        fld dword ptr [edi + edx*8 + 0x10] //004bc67a
        add eax, eax //004bc67e
        fld dword ptr [edi + edx*8 + 0x14] //004bc680
        fld dword ptr [edi + edx*8 + 0x18] //004bc684
        fld dword ptr [edi + edx*8 + 0x1c] //004bc688
        fstp qword ptr [esp + 0xbc] //004bc68c
        fld dword ptr [edi + edx*8 + 0x20] //004bc693
        fstp dword ptr [esp + 0xb8] //004bc697
        fld dword ptr [edi + edx*8 + 0x24] //004bc69e
        fstp dword ptr [esp + 0x7c] //004bc6a2
        fld dword ptr [edi + edx*8 + 0x28] //004bc6a6
        fstp dword ptr [esp + 0x6c] //004bc6aa
        fld dword ptr [edi + edx*8 + 0x2c] //004bc6ae
        fstp dword ptr [esp + 0x80] //004bc6b2
        fld dword ptr [edi + edx*8 + 0x30] //004bc6b9
        fstp dword ptr [esp + 0x20] //004bc6bd
        fld dword ptr [edi + edx*8 + 0x34] //004bc6c1
        fstp dword ptr [esp + 0x1c] //004bc6c5
        fld dword ptr [edi + edx*8 + 0x38] //004bc6c9
        fstp dword ptr [esp + 0x18] //004bc6cd
        fld dword ptr [edi + edx*8 + 0x3c] //004bc6d1
        fstp dword ptr [esp + 0x24] //004bc6d5
        fld dword ptr [edi + eax*8 + 0x10] //004bc6d9
        fst dword ptr [esp + 0x5c] //004bc6dd
        fld dword ptr [edi + eax*8 + 0x14] //004bc6e1
        fst dword ptr [esp + 0x3c] //004bc6e5
        fld dword ptr [edi + eax*8 + 0x18] //004bc6e9
        fst dword ptr [esp + 0x4c] //004bc6ed
        fld dword ptr [edi + eax*8 + 0x1c] //004bc6f1
        mov eax, dword ptr [esi + ebp*4] //004bc6f5
        mov ebp, eax //004bc6f8
        fstp dword ptr [esp + 0x78] //004bc6fa
        neg ebp //004bc6fe
        mov esi, dword ptr [esi + ecx*4] //004bc700
        mov dword ptr [esp + 0xc], ebp //004bc703
        sub esi, eax //004bc707
        fild dword ptr [esp + 0xc] //004bc709
        mov dword ptr [esp + 0xc], esi //004bc70d
        fild dword ptr [esp + 0xc] //004bc711
        fdivp st(1), st //004bc715
        fld st(6) //004bc717
        fxch st(1) //004bc719
        fstp dword ptr [esp + 0x14] //004bc71b
        fmulp st(3), st //004bc71f
        fld st(4) //004bc721
        fmulp st(2), st //004bc723
        fxch st(1) //004bc725
        faddp st(2), st //004bc727
        fld st(2) //004bc729
        fmulp st(1), st //004bc72b
        faddp st(1), st //004bc72d
        fld qword ptr [esp + 0xbc] //004bc72f
        fld st //004bc736
        fmul dword ptr [esp + 0x78] //004bc738
        faddp st(2), st //004bc73c
        fxch st(1) //004bc73e
        fst dword ptr [esp + 0x34] //004bc740
        fld dword ptr [raceFactor_0_0f] //004bc744
        fst dword ptr [esp + 0x54] //004bc74a
        fcompp //004bc74e
        fnstsw ax //004bc750
        sahf //004bc752
        fld dword ptr [esp + 0xb8] //004bc753
        ja L_004bc95e //004bc75a
        fld dword ptr [raceFactor_0_5f] //004bc760
        fst dword ptr [esp + 0x44] //004bc766
        fld dword ptr [raceFactor_1_0f] //004bc76a
        fstp dword ptr [esp + 0x28] //004bc770
        fld dword ptr [raceFactor_neg0_8227969f] //004bc774
        fstp dword ptr [esp + 0x74] //004bc77a
        fld dword ptr [raceFactor_0_5854922f] //004bc77e
        fstp dword ptr [esp + 0x2c] //004bc784
        fld dword ptr [raceFactor_neg3_0f] //004bc788
        fstp dword ptr [esp + 0x64] //004bc78e
        fld dword ptr [esp + 0x14] //004bc792
        fcompp //004bc796
        fnstsw ax //004bc798
        sahf //004bc79a
        ja L_004bc7f1 //004bc79b
        fxch st(2) //004bc79d
        fstp qword ptr [esp + 0xc4] //004bc79f
        fstp qword ptr [esp + 0xbc] //004bc7a6
        fld dword ptr [esp + 0x34] //004bc7ad
        fmul dword ptr [esp + 0x74] //004bc7b1
        fld dword ptr [esp + 0x28] //004bc7b5
        fadd st(1), st //004bc7b9
        fxch st(1) //004bc7bb
        fmul st, st //004bc7bd
        fmul dword ptr [esp + 0x2c] //004bc7bf
        fld dword ptr [esp + 0x14] //004bc7c3
        fld st //004bc7c7
        fmul st, st(2) //004bc7c9
        fld dword ptr [esp + 0x64] //004bc7cb
        fadd st, st(2) //004bc7cf
        fadd st, st(2) //004bc7d1
        fmulp st(1), st //004bc7d3
        fadd st, st(3) //004bc7d5
        faddp st(2), st //004bc7d7
        fmul st(1), st //004bc7d9
        fsubp st(2), st //004bc7db
        fstp dword ptr [esp + 0x70] //004bc7dd
        fld qword ptr [esp + 0xbc] //004bc7e1
        fld qword ptr [esp + 0xc4] //004bc7e8
        jmp L_004bc847 //004bc7ef
L_004bc7f1:
        fxch st(2) //004bc7f1
        fstp qword ptr [esp + 0xc4] //004bc7f3
        fstp qword ptr [esp + 0xbc] //004bc7fa
        fld dword ptr [esp + 0x28] //004bc801
        fld st //004bc805
        fsub dword ptr [esp + 0x14] //004bc807
        fld st //004bc80b
        fld dword ptr [esp + 0x34] //004bc80d
        fmul dword ptr [esp + 0x74] //004bc811
        fadd st, st(3) //004bc815
        fmul st, st //004bc817
        fmul dword ptr [esp + 0x2c] //004bc819
        fmul st(1), st //004bc81d
        fld dword ptr [esp + 0x64] //004bc81f
        fadd st, st(3) //004bc823
        fadd st, st(3) //004bc825
        fmulp st(2), st //004bc827
        fxch st(1) //004bc829
        fadd st, st(3) //004bc82b
        faddp st(1), st //004bc82d
        fmul st, st(1) //004bc82f
        fsubp st(2), st //004bc831
        fxch st(1) //004bc833
        fstp dword ptr [esp + 0x70] //004bc835
        fld qword ptr [esp + 0xbc] //004bc839
        fld qword ptr [esp + 0xc4] //004bc840
L_004bc847:
        fld dword ptr [esp + 0x5c] //004bc847
        fsub st, st(6) //004bc84b
        fld dword ptr [esp + 0x70] //004bc84d
        fmul st(1), st //004bc851
        fxch st(1) //004bc853
        faddp st(7), st //004bc855
        fld dword ptr [esp + 0x3c] //004bc857
        fsub st, st(6) //004bc85b
        fmul st, st(1) //004bc85d
        faddp st(6), st //004bc85f
        fld dword ptr [esp + 0x4c] //004bc861
        fsub st, st(2) //004bc865
        fmul st, st(1) //004bc867
        faddp st(2), st //004bc869
        fxch st(1) //004bc86b
        fst qword ptr [esp + 0xc4] //004bc86d
        fmul st, st //004bc874
        fld dword ptr [esp + 0x78] //004bc876
        fsub st, st(3) //004bc87a
        fmulp st(2), st //004bc87c
        fxch st(1) //004bc87e
        faddp st(2), st //004bc880
        fld st(5) //004bc882
        fmul st, st //004bc884
        fxch st(2) //004bc886
        fst qword ptr [esp + 0xbc] //004bc888
        fld st(5) //004bc88f
        fmul st, st //004bc891
        faddp st(3), st //004bc893
        fxch st(1) //004bc895
        faddp st(2), st //004bc897
        fmul st, st //004bc899
        faddp st(1), st //004bc89b
        fst dword ptr [esp + 0x3c] //004bc89d
        fld dword ptr [raceFactor_1_0214351f] //004bc8a1
        fst dword ptr [esp + 0x30] //004bc8a7
        fld dword ptr [raceFactor_neg0_959066f] //004bc8ab
        fst dword ptr [esp + 0x4c] //004bc8b1
        fadd st, st(2) //004bc8b5
        fld dword ptr [raceFactor_neg0_5325156f] //004bc8b7
        fmul st(1), st //004bc8bd
        fxch st(2) //004bc8bf
        faddp st(1), st //004bc8c1
        fxch st(1) //004bc8c3
        fstp dword ptr [esp + 0x34] //004bc8c5
        fstp dword ptr [esp + 0x78] //004bc8c9
        fld qword ptr [raceFactor_0_91521198] //004bc8cd
        fxch st(1) //004bc8d3
        fcomp st(1) //004bc8d5
        fnstsw ax //004bc8d7
        sahf //004bc8d9
        fstp qword ptr [esp + 0x5c] //004bc8da
        fld qword ptr [esp + 0xbc] //004bc8de
        fld qword ptr [esp + 0xc4] //004bc8e5
        ja L_004bc94d //004bc8ec
        fxch st(1) //004bc8ee
        fstp qword ptr [esp + 0xbc] //004bc8f0
        fld dword ptr [esp + 0x78] //004bc8f7
        fld st //004bc8fb
        fmul st, st //004bc8fd
        fld dword ptr [esp + 0x3c] //004bc8ff
        fmul st(1), st //004bc903
        fxch st(1) //004bc905
        fadd dword ptr [esp + 0x4c] //004bc907
        fmul dword ptr [esp + 0x34] //004bc90b
        fadd dword ptr [esp + 0x30] //004bc90f
        fmulp st(2), st //004bc913
        fxch st(1) //004bc915
        fstp dword ptr [esp + 0x78] //004bc917
        fcomp qword ptr [raceFactor_0_6521197] //004bc91b
        fnstsw ax //004bc921
        sahf //004bc923
        fld qword ptr [esp + 0xbc] //004bc924
        fxch st(1) //004bc92b
        ja L_004bc94d //004bc92d
        fld dword ptr [esp + 0x78] //004bc92f
        fld st //004bc933
        fmul st, st //004bc935
        fmul dword ptr [esp + 0x3c] //004bc937
        fadd dword ptr [esp + 0x4c] //004bc93b
        fmul dword ptr [esp + 0x34] //004bc93f
        fadd dword ptr [esp + 0x30] //004bc943
        fmulp st(1), st //004bc947
        fstp dword ptr [esp + 0x78] //004bc949
L_004bc94d:
        fld dword ptr [esp + 0x78] //004bc94d
        fmul st(6), st //004bc951
        fmul st(5), st //004bc953
        fmul st(1), st //004bc955
        fmulp st(2), st //004bc957
        jmp L_004bcb89 //004bc959
L_004bc95e:
        fld dword ptr [esp + 0x5c] //004bc95e
        fchs //004bc962
        fstp dword ptr [esp + 0x5c] //004bc964
        fld dword ptr [esp + 0x3c] //004bc968
        fchs //004bc96c
        fstp dword ptr [esp + 0x3c] //004bc96e
        fld dword ptr [esp + 0x4c] //004bc972
        fchs //004bc976
        fstp dword ptr [esp + 0x4c] //004bc978
        fld dword ptr [esp + 0x78] //004bc97c
        fchs //004bc980
        fstp dword ptr [esp + 0x78] //004bc982
        fld dword ptr [esp + 0x34] //004bc986
        fchs //004bc98a
        fstp dword ptr [esp + 0x34] //004bc98c
        fld dword ptr [raceFactor_0_5f] //004bc990
        fst dword ptr [esp + 0x44] //004bc996
        fld dword ptr [raceFactor_1_0f] //004bc99a
        fstp dword ptr [esp + 0x28] //004bc9a0
        fld dword ptr [raceFactor_neg0_8227969f] //004bc9a4
        fstp dword ptr [esp + 0x74] //004bc9aa
        fld dword ptr [raceFactor_0_5854922f] //004bc9ae
        fstp dword ptr [esp + 0x2c] //004bc9b4
        fld dword ptr [raceFactor_neg3_0f] //004bc9b8
        fstp dword ptr [esp + 0x64] //004bc9be
        fld dword ptr [esp + 0x14] //004bc9c2
        fcompp //004bc9c6
        fnstsw ax //004bc9c8
        sahf //004bc9ca
        ja L_004bca21 //004bc9cb
        fxch st(2) //004bc9cd
        fstp qword ptr [esp + 0xc4] //004bc9cf
        fstp qword ptr [esp + 0xbc] //004bc9d6
        fld dword ptr [esp + 0x34] //004bc9dd
        fmul dword ptr [esp + 0x74] //004bc9e1
        fld dword ptr [esp + 0x28] //004bc9e5
        fadd st(1), st //004bc9e9
        fxch st(1) //004bc9eb
        fmul st, st //004bc9ed
        fmul dword ptr [esp + 0x2c] //004bc9ef
        fld dword ptr [esp + 0x14] //004bc9f3
        fld st //004bc9f7
        fmul st, st(2) //004bc9f9
        fld dword ptr [esp + 0x64] //004bc9fb
        fadd st, st(2) //004bc9ff
        fadd st, st(2) //004bca01
        fmulp st(1), st //004bca03
        fadd st, st(3) //004bca05
        faddp st(2), st //004bca07
        fmul st(1), st //004bca09
        fsubp st(2), st //004bca0b
        fstp dword ptr [esp + 0x70] //004bca0d
        fld qword ptr [esp + 0xbc] //004bca11
        fld qword ptr [esp + 0xc4] //004bca18
        jmp L_004bca77 //004bca1f
L_004bca21:
        fxch st(2) //004bca21
        fstp qword ptr [esp + 0xc4] //004bca23
        fstp qword ptr [esp + 0xbc] //004bca2a
        fld dword ptr [esp + 0x28] //004bca31
        fld st //004bca35
        fsub dword ptr [esp + 0x14] //004bca37
        fld st //004bca3b
        fld dword ptr [esp + 0x34] //004bca3d
        fmul dword ptr [esp + 0x74] //004bca41
        fadd st, st(3) //004bca45
        fmul st, st //004bca47
        fmul dword ptr [esp + 0x2c] //004bca49
        fmul st(1), st //004bca4d
        fld dword ptr [esp + 0x64] //004bca4f
        fadd st, st(3) //004bca53
        fadd st, st(3) //004bca55
        fmulp st(2), st //004bca57
        fxch st(1) //004bca59
        fadd st, st(3) //004bca5b
        faddp st(1), st //004bca5d
        fmul st, st(1) //004bca5f
        fsubp st(2), st //004bca61
        fxch st(1) //004bca63
        fstp dword ptr [esp + 0x70] //004bca65
        fld qword ptr [esp + 0xbc] //004bca69
        fld qword ptr [esp + 0xc4] //004bca70
L_004bca77:
        fld dword ptr [esp + 0x5c] //004bca77
        fsub st, st(6) //004bca7b
        fld dword ptr [esp + 0x70] //004bca7d
        fmul st(1), st //004bca81
        fxch st(1) //004bca83
        faddp st(7), st //004bca85
        fld dword ptr [esp + 0x3c] //004bca87
        fsub st, st(6) //004bca8b
        fmul st, st(1) //004bca8d
        faddp st(6), st //004bca8f
        fld dword ptr [esp + 0x4c] //004bca91
        fsub st, st(2) //004bca95
        fmul st, st(1) //004bca97
        faddp st(2), st //004bca99
        fxch st(1) //004bca9b
        fst qword ptr [esp + 0xc4] //004bca9d
        fmul st, st //004bcaa4
        fld dword ptr [esp + 0x78] //004bcaa6
        fsub st, st(3) //004bcaaa
        fmulp st(2), st //004bcaac
        fxch st(1) //004bcaae
        faddp st(2), st //004bcab0
        fld st(5) //004bcab2
        fmul st, st //004bcab4
        fxch st(2) //004bcab6
        fst qword ptr [esp + 0xbc] //004bcab8
        fld st(5) //004bcabf
        fmul st, st //004bcac1
        faddp st(3), st //004bcac3
        fxch st(1) //004bcac5
        faddp st(2), st //004bcac7
        fmul st, st //004bcac9
        faddp st(1), st //004bcacb
        fst dword ptr [esp + 0x3c] //004bcacd
        fld dword ptr [raceFactor_1_0214351f] //004bcad1
        fst dword ptr [esp + 0x30] //004bcad7
        fld dword ptr [raceFactor_neg0_959066f] //004bcadb
        fst dword ptr [esp + 0x4c] //004bcae1
        fadd st, st(2) //004bcae5
        fld dword ptr [raceFactor_neg0_5325156f] //004bcae7
        fmul st(1), st //004bcaed
        fxch st(2) //004bcaef
        faddp st(1), st //004bcaf1
        fxch st(1) //004bcaf3
        fstp dword ptr [esp + 0x34] //004bcaf5
        fstp dword ptr [esp + 0x78] //004bcaf9
        fld qword ptr [raceFactor_0_91521198] //004bcafd
        fxch st(1) //004bcb03
        fcomp st(1) //004bcb05
        fnstsw ax //004bcb07
        sahf //004bcb09
        fstp qword ptr [esp + 0x5c] //004bcb0a
        fld qword ptr [esp + 0xbc] //004bcb0e
        fld qword ptr [esp + 0xc4] //004bcb15
        ja L_004bcb7d //004bcb1c
        fxch st(1) //004bcb1e
        fstp qword ptr [esp + 0xbc] //004bcb20
        fld dword ptr [esp + 0x78] //004bcb27
        fld st //004bcb2b
        fmul st, st //004bcb2d
        fld dword ptr [esp + 0x3c] //004bcb2f
        fmul st(1), st //004bcb33
        fxch st(1) //004bcb35
        fadd dword ptr [esp + 0x4c] //004bcb37
        fmul dword ptr [esp + 0x34] //004bcb3b
        fadd dword ptr [esp + 0x30] //004bcb3f
        fmulp st(2), st //004bcb43
        fxch st(1) //004bcb45
        fstp dword ptr [esp + 0x78] //004bcb47
        fcomp qword ptr [raceFactor_0_6521197] //004bcb4b
        fnstsw ax //004bcb51
        sahf //004bcb53
        fld qword ptr [esp + 0xbc] //004bcb54
        fxch st(1) //004bcb5b
        ja L_004bcb7d //004bcb5d
        fld dword ptr [esp + 0x78] //004bcb5f
        fld st //004bcb63
        fmul st, st //004bcb65
        fmul dword ptr [esp + 0x3c] //004bcb67
        fadd dword ptr [esp + 0x4c] //004bcb6b
        fmul dword ptr [esp + 0x34] //004bcb6f
        fadd dword ptr [esp + 0x30] //004bcb73
        fmulp st(1), st //004bcb77
        fstp dword ptr [esp + 0x78] //004bcb79
L_004bcb7d:
        fld dword ptr [esp + 0x78] //004bcb7d
        fmul st(6), st //004bcb81
        fmul st(5), st //004bcb83
        fmul st(1), st //004bcb85
        fmulp st(2), st //004bcb87
L_004bcb89:
        fld st(3) //004bcb89
        fmul dword ptr [esp + 0x20] //004bcb8b
        fld dword ptr [esp + 0x7c] //004bcb8f
        fmul dword ptr [esp + 0x1c] //004bcb93
        faddp st(1), st //004bcb97
        fld dword ptr [esp + 0x6c] //004bcb99
        fmul dword ptr [esp + 0x18] //004bcb9d
        faddp st(1), st //004bcba1
        fld dword ptr [esp + 0x80] //004bcba3
        fmul dword ptr [esp + 0x24] //004bcbaa
        faddp st(1), st //004bcbae
        fst dword ptr [esp + 0x70] //004bcbb0
        fcomp dword ptr [esp + 0x54] //004bcbb4
        fnstsw ax //004bcbb8
        sahf //004bcbba
        jb L_004bcdcd //004bcbbb
        fld dword ptr [esp + 0x70] //004bcbc1
        fmul dword ptr [esp + 0x74] //004bcbc5
        fstp dword ptr [esp + 0x70] //004bcbc9
        fld dword ptr [esp + 0x14] //004bcbcd
        fcomp dword ptr [esp + 0x44] //004bcbd1
        fnstsw ax //004bcbd5
        sahf //004bcbd7
        ja L_004bcc40 //004bcbd8
        fxch st(4) //004bcbda
        fstp qword ptr [esp + 0xcc] //004bcbdc
        fxch st(3) //004bcbe3
        fstp qword ptr [esp + 0xc4] //004bcbe5
        fxch st(2) //004bcbec
        fstp qword ptr [esp + 0xbc] //004bcbee
        fld dword ptr [esp + 0x28] //004bcbf5
        fld dword ptr [esp + 0x70] //004bcbf9
        fadd st, st(1) //004bcbfd
        fmul st, st //004bcbff
        fmul dword ptr [esp + 0x2c] //004bcc01
        fld dword ptr [esp + 0x14] //004bcc05
        fld st //004bcc09
        fmul st, st(2) //004bcc0b
        fld dword ptr [esp + 0x64] //004bcc0d
        fadd st, st(2) //004bcc11
        fadd st, st(2) //004bcc13
        fmulp st(1), st //004bcc15
        faddp st(3), st //004bcc17
        fxch st(1) //004bcc19
        faddp st(2), st //004bcc1b
        fmulp st(1), st //004bcc1d
        fstp dword ptr [esp + 0x78] //004bcc1f
        fld qword ptr [esp + 0xbc] //004bcc23
        fld qword ptr [esp + 0xc4] //004bcc2a
        fld qword ptr [esp + 0xcc] //004bcc31
        fxch st(4) //004bcc38
        fxch st(2) //004bcc3a
        fxch st(1) //004bcc3c
        jmp L_004bcc8e //004bcc3e
L_004bcc40:
        fstp qword ptr [esp + 0xc4] //004bcc40
        fld st(1) //004bcc47
        fxch st(1) //004bcc49
        fstp qword ptr [esp + 0xbc] //004bcc4b
        fld dword ptr [esp + 0x28] //004bcc52
        fld dword ptr [esp + 0x70] //004bcc56
        fadd st, st(1) //004bcc5a
        fmul st, st //004bcc5c
        fmul dword ptr [esp + 0x2c] //004bcc5e
        fmul st(2), st //004bcc62
        fld dword ptr [esp + 0x64] //004bcc64
        fadd st, st(4) //004bcc68
        fadd st, st(4) //004bcc6a
        fmulp st(3), st //004bcc6c
        fxch st(1) //004bcc6e
        fadd st(2), st //004bcc70
        fxch st(1) //004bcc72
        faddp st(2), st //004bcc74
        fxch st(1) //004bcc76
        fmul st, st(2) //004bcc78
        fsubp st(1), st //004bcc7a
        fstp dword ptr [esp + 0x78] //004bcc7c
        fld qword ptr [esp + 0xbc] //004bcc80
        fld qword ptr [esp + 0xc4] //004bcc87
L_004bcc8e:
        fxch st(4) //004bcc8e
        fstp qword ptr [esp + 0xcc] //004bcc90
        fxch st(3) //004bcc97
        fstp qword ptr [esp + 0xc4] //004bcc99
        fxch st(2) //004bcca0
        fstp qword ptr [esp + 0xbc] //004bcca2
        fld dword ptr [esp + 0x20] //004bcca9
        fsub st, st(1) //004bccad
        fld dword ptr [esp + 0x78] //004bccaf
        fmul st(1), st //004bccb3
        fxch st(1) //004bccb5
        faddp st(2), st //004bccb7
        fld dword ptr [esp + 0x7c] //004bccb9
        fld dword ptr [esp + 0x1c] //004bccbd
        fsub st, st(1) //004bccc1
        fmul st, st(2) //004bccc3
        faddp st(1), st //004bccc5
        fst dword ptr [esp + 0x7c] //004bccc7
        fmul st, st //004bcccb
        fld dword ptr [esp + 0x6c] //004bcccd
        fld dword ptr [esp + 0x18] //004bccd1
        fsub st, st(1) //004bccd5
        fmul st, st(3) //004bccd7
        faddp st(1), st //004bccd9
        fst dword ptr [esp + 0x6c] //004bccdb
        fmul st, st //004bccdf
        fld dword ptr [esp + 0x80] //004bcce1
        fld dword ptr [esp + 0x24] //004bcce8
        fsub st, st(1) //004bccec
        fmulp st(4), st //004bccee
        faddp st(3), st //004bccf0
        fxch st(2) //004bccf2
        fst dword ptr [esp + 0x80] //004bccf4
        fld st(3) //004bccfb
        fmul st, st //004bccfd
        faddp st(2), st //004bccff
        fxch st(2) //004bcd01
        faddp st(1), st //004bcd03
        fxch st(1) //004bcd05
        fmul st, st //004bcd07
        faddp st(1), st //004bcd09
        fst dword ptr [esp + 0x3c] //004bcd0b
        fld dword ptr [esp + 0x4c] //004bcd0f
        fadd st, st(1) //004bcd13
        fmul dword ptr [esp + 0x34] //004bcd15
        fadd dword ptr [esp + 0x30] //004bcd19
        fstp dword ptr [esp + 0x78] //004bcd1d
        fcomp qword ptr [esp + 0x5c] //004bcd21
        fnstsw ax //004bcd25
        sahf //004bcd27
        fld qword ptr [esp + 0xbc] //004bcd28
        fld qword ptr [esp + 0xc4] //004bcd2f
        fld qword ptr [esp + 0xcc] //004bcd36
        ja L_004bcd9e //004bcd3d
        fxch st(2) //004bcd3f
        fstp qword ptr [esp + 0xbc] //004bcd41
        fld dword ptr [esp + 0x78] //004bcd48
        fld st //004bcd4c
        fmul st, st //004bcd4e
        fld dword ptr [esp + 0x3c] //004bcd50
        fmul st(1), st //004bcd54
        fxch st(1) //004bcd56
        fadd dword ptr [esp + 0x4c] //004bcd58
        fmul dword ptr [esp + 0x34] //004bcd5c
        fadd dword ptr [esp + 0x30] //004bcd60
        fmulp st(2), st //004bcd64
        fxch st(1) //004bcd66
        fstp dword ptr [esp + 0x78] //004bcd68
        fcomp qword ptr [raceFactor_0_6521197] //004bcd6c
        fnstsw ax //004bcd72
        sahf //004bcd74
        fld qword ptr [esp + 0xbc] //004bcd75
        fxch st(2) //004bcd7c
        ja L_004bcd9e //004bcd7e
        fld dword ptr [esp + 0x78] //004bcd80
        fld st //004bcd84
        fmul st, st //004bcd86
        fmul dword ptr [esp + 0x3c] //004bcd88
        fadd dword ptr [esp + 0x4c] //004bcd8c
        fmul dword ptr [esp + 0x34] //004bcd90
        fadd dword ptr [esp + 0x30] //004bcd94
        fmulp st(1), st //004bcd98
        fstp dword ptr [esp + 0x78] //004bcd9a
L_004bcd9e:
        fld dword ptr [esp + 0x78] //004bcd9e
        fmul st(4), st //004bcda2
        fld dword ptr [esp + 0x7c] //004bcda4
        fmul st, st(1) //004bcda8
        fstp dword ptr [esp + 0x7c] //004bcdaa
        fld dword ptr [esp + 0x6c] //004bcdae
        fmul st, st(1) //004bcdb2
        fstp dword ptr [esp + 0x6c] //004bcdb4
        fld dword ptr [esp + 0x80] //004bcdb8
        fmulp st(1), st //004bcdbf
        fstp dword ptr [esp + 0x80] //004bcdc1
        jmp L_004bcffe //004bcdc8
L_004bcdcd:
        fld dword ptr [esp + 0x20] //004bcdcd
        fchs //004bcdd1
        fstp dword ptr [esp + 0x20] //004bcdd3
        fld dword ptr [esp + 0x1c] //004bcdd7
        fchs //004bcddb
        fstp dword ptr [esp + 0x1c] //004bcddd
        fld dword ptr [esp + 0x18] //004bcde1
        fchs //004bcde5
        fstp dword ptr [esp + 0x18] //004bcde7
        fld dword ptr [esp + 0x24] //004bcdeb
        fchs //004bcdef
        fstp dword ptr [esp + 0x24] //004bcdf1
        fld dword ptr [esp + 0x70] //004bcdf5
        fchs //004bcdf9
        fmul dword ptr [esp + 0x74] //004bcdfb
        fstp dword ptr [esp + 0x70] //004bcdff
        fld dword ptr [esp + 0x14] //004bce03
        fcomp dword ptr [esp + 0x44] //004bce07
        fnstsw ax //004bce0b
        sahf //004bce0d
        ja L_004bce76 //004bce0e
        fxch st(4) //004bce10
        fstp qword ptr [esp + 0xcc] //004bce12
        fxch st(3) //004bce19
        fstp qword ptr [esp + 0xc4] //004bce1b
        fxch st(2) //004bce22
        fstp qword ptr [esp + 0xbc] //004bce24
        fld dword ptr [esp + 0x28] //004bce2b
        fld dword ptr [esp + 0x70] //004bce2f
        fadd st, st(1) //004bce33
        fmul st, st //004bce35
        fmul dword ptr [esp + 0x2c] //004bce37
        fld dword ptr [esp + 0x14] //004bce3b
        fld st //004bce3f
        fmul st, st(2) //004bce41
        fld dword ptr [esp + 0x64] //004bce43
        fadd st, st(2) //004bce47
        fadd st, st(2) //004bce49
        fmulp st(1), st //004bce4b
        faddp st(3), st //004bce4d
        fxch st(1) //004bce4f
        faddp st(2), st //004bce51
        fmulp st(1), st //004bce53
        fstp dword ptr [esp + 0x78] //004bce55
        fld qword ptr [esp + 0xbc] //004bce59
        fld qword ptr [esp + 0xc4] //004bce60
        fld qword ptr [esp + 0xcc] //004bce67
        fxch st(4) //004bce6e
        fxch st(2) //004bce70
        fxch st(1) //004bce72
        jmp L_004bcec4 //004bce74
L_004bce76:
        fstp qword ptr [esp + 0xc4] //004bce76
        fld st(1) //004bce7d
        fxch st(1) //004bce7f
        fstp qword ptr [esp + 0xbc] //004bce81
        fld dword ptr [esp + 0x28] //004bce88
        fld dword ptr [esp + 0x70] //004bce8c
        fadd st, st(1) //004bce90
        fmul st, st //004bce92
        fmul dword ptr [esp + 0x2c] //004bce94
        fmul st(2), st //004bce98
        fld dword ptr [esp + 0x64] //004bce9a
        fadd st, st(4) //004bce9e
        fadd st, st(4) //004bcea0
        fmulp st(3), st //004bcea2
        fxch st(1) //004bcea4
        fadd st(2), st //004bcea6
        fxch st(1) //004bcea8
        faddp st(2), st //004bceaa
        fxch st(1) //004bceac
        fmul st, st(2) //004bceae
        fsubp st(1), st //004bceb0
        fstp dword ptr [esp + 0x78] //004bceb2
        fld qword ptr [esp + 0xbc] //004bceb6
        fld qword ptr [esp + 0xc4] //004bcebd
L_004bcec4:
        fxch st(4) //004bcec4
        fstp qword ptr [esp + 0xcc] //004bcec6
        fxch st(3) //004bcecd
        fstp qword ptr [esp + 0xc4] //004bcecf
        fxch st(2) //004bced6
        fstp qword ptr [esp + 0xbc] //004bced8
        fld dword ptr [esp + 0x20] //004bcedf
        fsub st, st(1) //004bcee3
        fld dword ptr [esp + 0x78] //004bcee5
        fmul st(1), st //004bcee9
        fxch st(1) //004bceeb
        faddp st(2), st //004bceed
        fld dword ptr [esp + 0x7c] //004bceef
        fld dword ptr [esp + 0x1c] //004bcef3
        fsub st, st(1) //004bcef7
        fmul st, st(2) //004bcef9
        faddp st(1), st //004bcefb
        fst dword ptr [esp + 0x7c] //004bcefd
        fmul st, st //004bcf01
        fld dword ptr [esp + 0x6c] //004bcf03
        fld dword ptr [esp + 0x18] //004bcf07
        fsub st, st(1) //004bcf0b
        fmul st, st(3) //004bcf0d
        faddp st(1), st //004bcf0f
        fst dword ptr [esp + 0x6c] //004bcf11
        fmul st, st //004bcf15
        fld dword ptr [esp + 0x80] //004bcf17
        fld dword ptr [esp + 0x24] //004bcf1e
        fsub st, st(1) //004bcf22
        fmulp st(4), st //004bcf24
        faddp st(3), st //004bcf26
        fxch st(2) //004bcf28
        fst dword ptr [esp + 0x80] //004bcf2a
        fld st(3) //004bcf31
        fmul st, st //004bcf33
        faddp st(2), st //004bcf35
        fxch st(2) //004bcf37
        faddp st(1), st //004bcf39
        fxch st(1) //004bcf3b
        fmul st, st //004bcf3d
        faddp st(1), st //004bcf3f
        fst dword ptr [esp + 0x3c] //004bcf41
        fld dword ptr [esp + 0x4c] //004bcf45
        fadd st, st(1) //004bcf49
        fmul dword ptr [esp + 0x34] //004bcf4b
        fadd dword ptr [esp + 0x30] //004bcf4f
        fstp dword ptr [esp + 0x78] //004bcf53
        fcomp qword ptr [esp + 0x5c] //004bcf57
        fnstsw ax //004bcf5b
        sahf //004bcf5d
        fld qword ptr [esp + 0xbc] //004bcf5e
        fld qword ptr [esp + 0xc4] //004bcf65
        fld qword ptr [esp + 0xcc] //004bcf6c
        ja L_004bcfd4 //004bcf73
        fxch st(2) //004bcf75
        fstp qword ptr [esp + 0xbc] //004bcf77
        fld dword ptr [esp + 0x78] //004bcf7e
        fld st //004bcf82
        fmul st, st //004bcf84
        fld dword ptr [esp + 0x3c] //004bcf86
        fmul st(1), st //004bcf8a
        fxch st(1) //004bcf8c
        fadd dword ptr [esp + 0x4c] //004bcf8e
        fmul dword ptr [esp + 0x34] //004bcf92
        fadd dword ptr [esp + 0x30] //004bcf96
        fmulp st(2), st //004bcf9a
        fxch st(1) //004bcf9c
        fstp dword ptr [esp + 0x78] //004bcf9e
        fcomp qword ptr [raceFactor_0_6521197] //004bcfa2
        fnstsw ax //004bcfa8
        sahf //004bcfaa
        fld qword ptr [esp + 0xbc] //004bcfab
        fxch st(2) //004bcfb2
        ja L_004bcfd4 //004bcfb4
        fld dword ptr [esp + 0x78] //004bcfb6
        fld st //004bcfba
        fmul st, st //004bcfbc
        fmul dword ptr [esp + 0x3c] //004bcfbe
        fadd dword ptr [esp + 0x4c] //004bcfc2
        fmul dword ptr [esp + 0x34] //004bcfc6
        fadd dword ptr [esp + 0x30] //004bcfca
        fmulp st(1), st //004bcfce
        fstp dword ptr [esp + 0x78] //004bcfd0
L_004bcfd4:
        fld dword ptr [esp + 0x78] //004bcfd4
        fmul st(4), st //004bcfd8
        fld dword ptr [esp + 0x7c] //004bcfda
        fmul st, st(1) //004bcfde
        fstp dword ptr [esp + 0x7c] //004bcfe0
        fld dword ptr [esp + 0x6c] //004bcfe4
        fmul st, st(1) //004bcfe8
        fstp dword ptr [esp + 0x6c] //004bcfea
        fld dword ptr [esp + 0x80] //004bcfee
        fmulp st(1), st //004bcff5
        fstp dword ptr [esp + 0x80] //004bcff7
L_004bcffe:
        fxch st(4) //004bcffe
        fmul dword ptr [raceFactor_2_0f] //004bd000
        fld st(5) //004bd006
        fmul st, st(4) //004bd008
        fxch st(1) //004bd00a
        fmul dword ptr [esp + 0x14] //004bd00c
        fld st(5) //004bd010
        fmul dword ptr [esp + 0x7c] //004bd012
        faddp st(2), st //004bd016
        fld st(2) //004bd018
        fmul dword ptr [esp + 0x6c] //004bd01a
        faddp st(2), st //004bd01e
        fld st(3) //004bd020
        fmul dword ptr [esp + 0x80] //004bd022
        faddp st(2), st //004bd029
        fxch st(1) //004bd02b
        fst dword ptr [esp + 0x78] //004bd02d
        fcomp dword ptr [esp + 0x54] //004bd031
        fnstsw ax //004bd035
        sahf //004bd037
        jb L_004bd19e //004bd038
        fld dword ptr [esp + 0x74] //004bd03e
        fmul dword ptr [esp + 0x78] //004bd042
        fstp dword ptr [esp + 0x74] //004bd046
        fcom dword ptr [esp + 0x44] //004bd04a
        fnstsw ax //004bd04e
        sahf //004bd050
        ja L_004bd09b //004bd051
        fxch st(1) //004bd053
        fstp qword ptr [esp + 0xc4] //004bd055
        fxch st(1) //004bd05c
        fstp qword ptr [esp + 0xbc] //004bd05e
        fld dword ptr [esp + 0x28] //004bd065
        fld dword ptr [esp + 0x74] //004bd069
        fadd st, st(1) //004bd06d
        fmul st, st //004bd06f
        fld dword ptr [esp + 0x2c] //004bd071
        fmulp st(1), st //004bd075
        fld st(2) //004bd077
        fmul st, st(1) //004bd079
        fld dword ptr [esp + 0x64] //004bd07b
        fadd st, st(4) //004bd07f
        fadd st, st(4) //004bd081
        fmulp st(1), st //004bd083
        faddp st(2), st //004bd085
        faddp st(1), st //004bd087
        fmulp st(1), st //004bd089
        fld qword ptr [esp + 0xbc] //004bd08b
        fld qword ptr [esp + 0xc4] //004bd092
        jmp L_004bd0e5 //004bd099
L_004bd09b:
        fxch st(1) //004bd09b
        fstp qword ptr [esp + 0xc4] //004bd09d
        fxch st(1) //004bd0a4
        fstp qword ptr [esp + 0xbc] //004bd0a6
        fld dword ptr [esp + 0x28] //004bd0ad
        fsubr st(1), st //004bd0b1
        fld dword ptr [esp + 0x74] //004bd0b3
        fadd st, st(1) //004bd0b7
        fmul st, st //004bd0b9
        fld dword ptr [esp + 0x2c] //004bd0bb
        fmulp st(1), st //004bd0bf
        fld st(2) //004bd0c1
        fmul st, st(1) //004bd0c3
        fld dword ptr [esp + 0x64] //004bd0c5
        fadd st, st(4) //004bd0c9
        fadd st, st(4) //004bd0cb
        fmulp st(1), st //004bd0cd
        fadd st, st(2) //004bd0cf
        faddp st(1), st //004bd0d1
        fmulp st(2), st //004bd0d3
        fsubrp st(1), st //004bd0d5
        fld qword ptr [esp + 0xbc] //004bd0d7
        fld qword ptr [esp + 0xc4] //004bd0de
L_004bd0e5:
        fxch st(3) //004bd0e5
        fsub st, st(5) //004bd0e7
        fmul st, st(2) //004bd0e9
        faddp st(5), st //004bd0eb
        fld dword ptr [esp + 0x7c] //004bd0ed
        fsub st, st(4) //004bd0f1
        fmul st, st(2) //004bd0f3
        faddp st(4), st //004bd0f5
        fld st(3) //004bd0f7
        fmul st, st //004bd0f9
        fld dword ptr [esp + 0x6c] //004bd0fb
        fsub st, st(4) //004bd0ff
        fmul st, st(3) //004bd101
        faddp st(4), st //004bd103
        fld dword ptr [esp + 0x80] //004bd105
        fsub st, st(2) //004bd10c
        fmulp st(3), st //004bd10e
        fxch st(2) //004bd110
        faddp st(1), st //004bd112
        fld st(4) //004bd114
        fmul st, st //004bd116
        faddp st(2), st //004bd118
        fld st(2) //004bd11a
        fmul st, st //004bd11c
        faddp st(2), st //004bd11e
        fld st //004bd120
        fmul st, st //004bd122
        faddp st(2), st //004bd124
        fld dword ptr [esp + 0x4c] //004bd126
        fadd st, st(2) //004bd12a
        fmul dword ptr [esp + 0x34] //004bd12c
        fadd dword ptr [esp + 0x30] //004bd130
        fxch st(2) //004bd134
        fcom qword ptr [esp + 0x5c] //004bd136
        fnstsw ax //004bd13a
        sahf //004bd13c
        ja L_004bd176 //004bd13d
        fld st(2) //004bd13f
        fmul st, st //004bd141
        fmul st, st(1) //004bd143
        fadd dword ptr [esp + 0x4c] //004bd145
        fmul dword ptr [esp + 0x34] //004bd149
        fadd dword ptr [esp + 0x30] //004bd14d
        fmulp st(3), st //004bd151
        fcom qword ptr [raceFactor_0_6521197] //004bd153
        fnstsw ax //004bd159
        sahf //004bd15b
        ja L_004bd176 //004bd15c
        fld st(2) //004bd15e
        fmul st, st //004bd160
        fmulp st(1), st //004bd162
        fld dword ptr [esp + 0x4c] //004bd164
        faddp st(1), st //004bd168
        fmul dword ptr [esp + 0x34] //004bd16a
        fld dword ptr [esp + 0x30] //004bd16e
        fadd st, st(1) //004bd172
        fmulp st(3), st //004bd174
L_004bd176:
        fstp st //004bd176
        fxch st(1) //004bd178
        fmul st(4), st //004bd17a
        fmul st(3), st //004bd17c
        fmul st(2), st //004bd17e
        fxch st(3) //004bd180
        fstp dword ptr [esp + 0x140] //004bd182
        fmulp st(2), st //004bd189
        fstp dword ptr [esp + 0x144] //004bd18b
        fstp dword ptr [esp + 0x148] //004bd192
        jmp L_004bd3a4 //004bd199
L_004bd19e:
        fxch st(3) //004bd19e
        fchs //004bd1a0
        fld dword ptr [esp + 0x7c] //004bd1a2
        fchs //004bd1a6
        fstp dword ptr [esp + 0x7c] //004bd1a8
        fld dword ptr [esp + 0x6c] //004bd1ac
        fchs //004bd1b0
        fstp dword ptr [esp + 0x6c] //004bd1b2
        fld dword ptr [esp + 0x80] //004bd1b6
        fchs //004bd1bd
        fstp dword ptr [esp + 0x80] //004bd1bf
        fld dword ptr [esp + 0x78] //004bd1c6
        fchs //004bd1ca
        fld dword ptr [esp + 0x74] //004bd1cc
        fmulp st(1), st //004bd1d0
        fstp dword ptr [esp + 0x74] //004bd1d2
        fxch st(3) //004bd1d6
        fcom dword ptr [esp + 0x44] //004bd1d8
        fnstsw ax //004bd1dc
        sahf //004bd1de
        ja L_004bd229 //004bd1df
        fxch st(1) //004bd1e1
        fstp qword ptr [esp + 0xc4] //004bd1e3
        fxch st(1) //004bd1ea
        fstp qword ptr [esp + 0xbc] //004bd1ec
        fld dword ptr [esp + 0x28] //004bd1f3
        fld dword ptr [esp + 0x74] //004bd1f7
        fadd st, st(1) //004bd1fb
        fmul st, st //004bd1fd
        fld dword ptr [esp + 0x2c] //004bd1ff
        fmulp st(1), st //004bd203
        fld st(2) //004bd205
        fmul st, st(1) //004bd207
        fld dword ptr [esp + 0x64] //004bd209
        fadd st, st(4) //004bd20d
        fadd st, st(4) //004bd20f
        fmulp st(1), st //004bd211
        faddp st(2), st //004bd213
        faddp st(1), st //004bd215
        fmulp st(1), st //004bd217
        fld qword ptr [esp + 0xbc] //004bd219
        fld qword ptr [esp + 0xc4] //004bd220
        jmp L_004bd273 //004bd227
L_004bd229:
        fxch st(1) //004bd229
        fstp qword ptr [esp + 0xc4] //004bd22b
        fxch st(1) //004bd232
        fstp qword ptr [esp + 0xbc] //004bd234
        fld dword ptr [esp + 0x28] //004bd23b
        fsubr st(1), st //004bd23f
        fld dword ptr [esp + 0x74] //004bd241
        fadd st, st(1) //004bd245
        fmul st, st //004bd247
        fld dword ptr [esp + 0x2c] //004bd249
        fmulp st(1), st //004bd24d
        fld st(2) //004bd24f
        fmul st, st(1) //004bd251
        fld dword ptr [esp + 0x64] //004bd253
        fadd st, st(4) //004bd257
        fadd st, st(4) //004bd259
        fmulp st(1), st //004bd25b
        fadd st, st(2) //004bd25d
        faddp st(1), st //004bd25f
        fmulp st(2), st //004bd261
        fsubrp st(1), st //004bd263
        fld qword ptr [esp + 0xbc] //004bd265
        fld qword ptr [esp + 0xc4] //004bd26c
L_004bd273:
        fxch st(3) //004bd273
        fsub st, st(5) //004bd275
        fmul st, st(2) //004bd277
        faddp st(5), st //004bd279
        fld dword ptr [esp + 0x7c] //004bd27b
        fsub st, st(4) //004bd27f
        fmul st, st(2) //004bd281
        faddp st(4), st //004bd283
        fld st(3) //004bd285
        fmul st, st //004bd287
        fld dword ptr [esp + 0x6c] //004bd289
        fsub st, st(4) //004bd28d
        fmul st, st(3) //004bd28f
        faddp st(4), st //004bd291
        fld dword ptr [esp + 0x80] //004bd293
        fsub st, st(2) //004bd29a
        fmulp st(3), st //004bd29c
        fxch st(2) //004bd29e
        faddp st(1), st //004bd2a0
        fld st(4) //004bd2a2
        fmul st, st //004bd2a4
        faddp st(2), st //004bd2a6
        fld st(2) //004bd2a8
        fmul st, st //004bd2aa
        faddp st(2), st //004bd2ac
        fld st //004bd2ae
        fmul st, st //004bd2b0
        faddp st(2), st //004bd2b2
        fld dword ptr [esp + 0x4c] //004bd2b4
        fadd st, st(2) //004bd2b8
        fmul dword ptr [esp + 0x34] //004bd2ba
        fadd dword ptr [esp + 0x30] //004bd2be
        fxch st(2) //004bd2c2
        fcom qword ptr [esp + 0x5c] //004bd2c4
        fnstsw ax //004bd2c8
        sahf //004bd2ca
        ja L_004bd304 //004bd2cb
        fld st(2) //004bd2cd
        fmul st, st //004bd2cf
        fmul st, st(1) //004bd2d1
        fadd dword ptr [esp + 0x4c] //004bd2d3
        fmul dword ptr [esp + 0x34] //004bd2d7
        fadd dword ptr [esp + 0x30] //004bd2db
        fmulp st(3), st //004bd2df
        fcom qword ptr [raceFactor_0_6521197] //004bd2e1
        fnstsw ax //004bd2e7
        sahf //004bd2e9
        ja L_004bd304 //004bd2ea
        fld st(2) //004bd2ec
        fmul st, st //004bd2ee
        fmulp st(1), st //004bd2f0
        fld dword ptr [esp + 0x4c] //004bd2f2
        faddp st(1), st //004bd2f6
        fmul dword ptr [esp + 0x34] //004bd2f8
        fld dword ptr [esp + 0x30] //004bd2fc
        fadd st, st(1) //004bd300
        fmulp st(3), st //004bd302
L_004bd304:
        fstp st //004bd304
        fxch st(1) //004bd306
        fmul st(4), st //004bd308
        fmul st(3), st //004bd30a
        fmul st(2), st //004bd30c
        fxch st(3) //004bd30e
        fstp dword ptr [esp + 0x140] //004bd310
        fmulp st(2), st //004bd317
        fstp dword ptr [esp + 0x144] //004bd319
        fstp dword ptr [esp + 0x148] //004bd320
        jmp L_004bd3a4 //004bd327
L_004bd329:
        add edx, edx //004bd329
        add edx, edx //004bd32b
        add edx, edx //004bd32d
        mov edi, dword ptr [eax] //004bd32f
        mov eax, dword ptr [edi + edx*8 - 0x30] //004bd331
        fld dword ptr [edi + edx*8 - 0x30] //004bd335
        mov dword ptr [esp + 0x13c], eax //004bd339
        mov ebp, dword ptr [edi + edx*8 - 0x2c] //004bd340
        mov dword ptr [esp + 0x140], ebp //004bd344
        mov esi, dword ptr [edi + edx*8 - 0x28] //004bd34b
        mov dword ptr [esp + 0x144], esi //004bd34f
        mov edx, dword ptr [edi + edx*8 - 0x24] //004bd356
        mov dword ptr [esp + 0x148], edx //004bd35a
        fld dword ptr [raceFactor_0_0f] //004bd361
        fstp dword ptr [esp + 0x54] //004bd367
        jmp L_004bd3a4 //004bd36b
L_004bd36d:
        mov esi, dword ptr [eax] //004bd36d
        mov eax, dword ptr [esi + 0x10] //004bd36f
        fld dword ptr [esi + 0x10] //004bd372
        mov dword ptr [esp + 0x13c], eax //004bd375
        mov edx, dword ptr [esi + 0x14] //004bd37c
        mov dword ptr [esp + 0x140], edx //004bd37f
        mov ebp, dword ptr [esi + 0x18] //004bd386
        mov dword ptr [esp + 0x144], ebp //004bd389
        mov edi, dword ptr [esi + 0x1c] //004bd390
        mov dword ptr [esp + 0x148], edi //004bd393
        fld dword ptr [raceFactor_0_0f] //004bd39a
        fstp dword ptr [esp + 0x54] //004bd3a0
L_004bd3a4:
        fstp dword ptr [ebx + 0x128] //004bd3a4
        mov eax, dword ptr [esp + 0x140] //004bd3aa
        mov dword ptr [ebx + 0x12c], eax //004bd3b1
        mov edx, dword ptr [esp + 0x144] //004bd3b7
        mov dword ptr [ebx + 0x130], edx //004bd3be
        mov ebp, dword ptr [esp + 0x148] //004bd3c4
        mov dword ptr [ebx + 0x134], ebp //004bd3cb
        jmp L_004be863 //004bd3d1
L_004bd3d6:
        lea ebp, [esp + 0x110] //004bd3d6
        lea edx, [esp + 0x14c] //004bd3dd
        lea eax, [esp + 0xd4] //004bd3e4
        push eax //004bd3eb
        mov ecx, ebx //004bd3ec
        push edx //004bd3ee
        push ebp //004bd3ef
        call followOffset //004bd3f0
        mov eax, dword ptr [esp + 0x110] //004bd3f5
        mov dword ptr [ebx + 0x50], eax //004bd3fc
        mov edx, dword ptr [esp + 0x114] //004bd3ff
        mov eax, dword ptr [ebx + 0x144] //004bd406
        mov dword ptr [ebx + 0x54], edx //004bd40c
        mov ebp, dword ptr [esp + 0x118] //004bd40f
        mov dword ptr [ebx + 0x58], ebp //004bd416
        mov edx, dword ptr [eax + 8] //004bd419
        cmp edx, 1 //004bd41c
        je L_004be9b4 //004bd41f
        mov esi, dword ptr [eax + 4] //004bd425
        cmp dword ptr [esi], 0 //004bd428
        jge L_004be075 //004bd42b
        cmp dword ptr [esi + edx*4 - 4], 0 //004bd431
        jle L_004be014 //004bd436
        xor ebp, ebp //004bd43c
        lea ecx, [edx - 1] //004bd43e
        dec edx //004bd441
        cmp edx, 1 //004bd442
        jle L_004bd46f //004bd445
L_004bd447:
        lea edx, [ecx + ebp] //004bd447
        mov edi, edx //004bd44a
        shr edi, 0x1f //004bd44c
        add edx, edi //004bd44f
        sar edx, 1 //004bd451
        mov edi, dword ptr [esi + edx*4] //004bd453
        test edi, edi //004bd456
        je L_004be950 //004bd458
        jge L_004bd464 //004bd45e
        mov ebp, edx //004bd460
        jmp L_004bd466 //004bd462
L_004bd464:
        mov ecx, edx //004bd464
L_004bd466:
        mov edx, ecx //004bd466
        sub edx, ebp //004bd468
        cmp edx, 1 //004bd46a
        jg L_004bd447 //004bd46d
L_004bd46f:
        mov edi, dword ptr [eax] //004bd46f
        lea edx, [ebp + ebp] //004bd471
        add edx, edx //004bd475
        add edx, edx //004bd477
        lea eax, [ecx + ecx] //004bd479
        add eax, eax //004bd47c
        fld dword ptr [edi + edx*8 + 0x10] //004bd47e
        add eax, eax //004bd482
        fst qword ptr [esp + 0x4c] //004bd484
        fld dword ptr [edi + edx*8 + 0x14] //004bd488
        fst qword ptr [esp + 0x5c] //004bd48c
        fld dword ptr [edi + edx*8 + 0x18] //004bd490
        fst qword ptr [esp + 0x3c] //004bd494
        fld dword ptr [edi + edx*8 + 0x1c] //004bd498
        fstp qword ptr [esp + 0x44] //004bd49c
        fld dword ptr [edi + edx*8 + 0x20] //004bd4a0
        fstp dword ptr [esp + 0xcc] //004bd4a4
        fld dword ptr [edi + edx*8 + 0x24] //004bd4ab
        fstp dword ptr [esp + 0x80] //004bd4af
        fld dword ptr [edi + edx*8 + 0x28] //004bd4b6
        fstp dword ptr [esp + 0xc4] //004bd4ba
        fld dword ptr [edi + edx*8 + 0x2c] //004bd4c1
        fstp dword ptr [esp + 0xbc] //004bd4c5
        fld dword ptr [edi + edx*8 + 0x30] //004bd4cc
        fstp dword ptr [esp + 0x6c] //004bd4d0
        fld dword ptr [edi + edx*8 + 0x34] //004bd4d4
        fstp dword ptr [esp + 0x74] //004bd4d8
        fld dword ptr [edi + edx*8 + 0x38] //004bd4dc
        fstp dword ptr [esp + 0x70] //004bd4e0
        fld dword ptr [edi + edx*8 + 0x3c] //004bd4e4
        fstp dword ptr [esp + 0x14] //004bd4e8
        fld dword ptr [edi + eax*8 + 0x10] //004bd4ec
        fmul st(3), st //004bd4f0
        fstp dword ptr [esp + 0x28] //004bd4f2
        fld dword ptr [edi + eax*8 + 0x14] //004bd4f6
        fst dword ptr [esp + 0x24] //004bd4fa
        fmulp st(2), st //004bd4fe
        fxch st(1) //004bd500
        faddp st(2), st //004bd502
        fld dword ptr [edi + eax*8 + 0x18] //004bd504
        fmul st(1), st //004bd508
        fxch st(1) //004bd50a
        faddp st(2), st //004bd50c
        fstp dword ptr [esp + 0x30] //004bd50e
        fld dword ptr [edi + eax*8 + 0x1c] //004bd512
        fstp dword ptr [esp + 0x7c] //004bd516
        mov eax, dword ptr [esi + ebp*4] //004bd51a
        mov ebp, eax //004bd51d
        neg ebp //004bd51f
        mov esi, dword ptr [esi + ecx*4] //004bd521
        sub esi, eax //004bd524
        mov dword ptr [esp + 0xc], ebp //004bd526
        fild dword ptr [esp + 0xc] //004bd52a
        mov dword ptr [esp + 0xc], esi //004bd52e
        fild dword ptr [esp + 0xc] //004bd532
        fdivp st(1), st //004bd536
        fstp dword ptr [esp + 0x18] //004bd538
        fld qword ptr [esp + 0x44] //004bd53c
        fmul dword ptr [esp + 0x7c] //004bd540
        faddp st(1), st //004bd544
        fld dword ptr [raceFactor_0_0f] //004bd546
        fst dword ptr [esp + 0x54] //004bd54c
        fcomp st(1) //004bd550
        fnstsw ax //004bd552
        sahf //004bd554
        fld dword ptr [esp + 0xbc] //004bd555
        fld dword ptr [esp + 0xc4] //004bd55c
        fld dword ptr [esp + 0xcc] //004bd563
        ja L_004bd774 //004bd56a
        fld dword ptr [raceFactor_0_5f] //004bd570
        fst dword ptr [esp + 0x34] //004bd576
        fld dword ptr [raceFactor_1_0f] //004bd57a
        fld dword ptr [raceFactor_neg0_8227969f] //004bd580
        fstp dword ptr [esp + 0x78] //004bd586
        fld dword ptr [raceFactor_0_5854922f] //004bd58a
        fstp dword ptr [esp + 0x1c] //004bd590
        fld dword ptr [raceFactor_neg3_0f] //004bd594
        fstp dword ptr [esp + 0x2c] //004bd59a
        fld dword ptr [esp + 0x18] //004bd59e
        fcomp st(2) //004bd5a2
        fxch st(1) //004bd5a4
        fstp st //004bd5a6
        fnstsw ax //004bd5a8
        sahf //004bd5aa
        ja L_004bd5e1 //004bd5ab
        fxch st(4) //004bd5ad
        fmul dword ptr [esp + 0x78] //004bd5af
        fadd st, st(4) //004bd5b3
        fmul st, st //004bd5b5
        fmul dword ptr [esp + 0x1c] //004bd5b7
        fld dword ptr [esp + 0x18] //004bd5bb
        fld st //004bd5bf
        fmul st, st(2) //004bd5c1
        fld dword ptr [esp + 0x2c] //004bd5c3
        fadd st, st(2) //004bd5c7
        fadd st, st(2) //004bd5c9
        fmulp st(1), st //004bd5cb
        fadd st, st(6) //004bd5cd
        faddp st(2), st //004bd5cf
        fmul st(1), st //004bd5d1
        fld st(5) //004bd5d3
        fsubrp st(1), st //004bd5d5
        fxch st(1) //004bd5d7
        fstp dword ptr [esp + 0x64] //004bd5d9
        fxch st(4) //004bd5dd
        jmp L_004bd60f //004bd5df
L_004bd5e1:
        fld st //004bd5e1
        fsub dword ptr [esp + 0x18] //004bd5e3
        fxch st(5) //004bd5e7
        fmul dword ptr [esp + 0x78] //004bd5e9
        fadd st, st(1) //004bd5ed
        fmul st, st //004bd5ef
        fmul dword ptr [esp + 0x1c] //004bd5f1
        fld st(5) //004bd5f5
        fmul st, st(1) //004bd5f7
        fld dword ptr [esp + 0x2c] //004bd5f9
        fadd st, st(7) //004bd5fd
        fadd st, st(7) //004bd5ff
        fmulp st(1), st //004bd601
        fadd st, st(2) //004bd603
        faddp st(1), st //004bd605
        fmul st, st(5) //004bd607
        fsubr st, st(1) //004bd609
        fstp dword ptr [esp + 0x64] //004bd60b
L_004bd60f:
        fxch st(3) //004bd60f
        fstp dword ptr [esp + 0xbc] //004bd611
        fxch st(3) //004bd618
        fstp dword ptr [esp + 0xb8] //004bd61a
        fxch st(1) //004bd621
        fstp dword ptr [esp + 0xb4] //004bd623
        fld qword ptr [esp + 0x4c] //004bd62a
        fld dword ptr [esp + 0x28] //004bd62e
        fsub st, st(1) //004bd632
        fld dword ptr [esp + 0x64] //004bd634
        fmul st(1), st //004bd638
        fxch st(1) //004bd63a
        faddp st(2), st //004bd63c
        fxch st(1) //004bd63e
        fst qword ptr [esp + 0x4c] //004bd640
        fmul st, st //004bd644
        fld dword ptr [esp + 0x24] //004bd646
        fld qword ptr [esp + 0x5c] //004bd64a
        fsub st(1), st //004bd64e
        fxch st(1) //004bd650
        fmul st, st(3) //004bd652
        faddp st(1), st //004bd654
        fst qword ptr [esp + 0x5c] //004bd656
        fmul st, st //004bd65a
        fld dword ptr [esp + 0x30] //004bd65c
        fxch st(1) //004bd660
        faddp st(2), st //004bd662
        fld qword ptr [esp + 0x3c] //004bd664
        fsub st(1), st //004bd668
        fxch st(1) //004bd66a
        fmul st, st(3) //004bd66c
        faddp st(1), st //004bd66e
        fst qword ptr [esp + 0x3c] //004bd670
        fld dword ptr [esp + 0x7c] //004bd674
        fxch st(1) //004bd678
        fmul st, st //004bd67a
        fld qword ptr [esp + 0x44] //004bd67c
        fsub st(2), st //004bd680
        fxch st(2) //004bd682
        fmulp st(4), st //004bd684
        fxch st(3) //004bd686
        faddp st(1), st //004bd688
        fxch st(2) //004bd68a
        faddp st(1), st //004bd68c
        fxch st(1) //004bd68e
        fst qword ptr [esp + 0x44] //004bd690
        fmul st, st //004bd694
        faddp st(1), st //004bd696
        fst dword ptr [esp + 0x30] //004bd698
        fld dword ptr [raceFactor_1_0214351f] //004bd69c
        fst dword ptr [esp + 0x20] //004bd6a2
        fld dword ptr [raceFactor_neg0_959066f] //004bd6a6
        fst dword ptr [esp + 0x24] //004bd6ac
        fadd st, st(2) //004bd6b0
        fld dword ptr [raceFactor_neg0_5325156f] //004bd6b2
        fmul st(1), st //004bd6b8
        fxch st(2) //004bd6ba
        faddp st(1), st //004bd6bc
        fxch st(1) //004bd6be
        fstp dword ptr [esp + 0x28] //004bd6c0
        fld qword ptr [raceFactor_0_91521198] //004bd6c4
        fst qword ptr [esp + 0x64] //004bd6ca
        fcomp st(2) //004bd6ce
        fxch st(1) //004bd6d0
        fstp st //004bd6d2
        fnstsw ax //004bd6d4
        sahf //004bd6d6
        fld dword ptr [esp + 0xb4] //004bd6d7
        fld dword ptr [esp + 0xb8] //004bd6de
        fld dword ptr [esp + 0xbc] //004bd6e5
        jb L_004bd729 //004bd6ec
        fld st(3) //004bd6ee
        fmul st, st //004bd6f0
        fld dword ptr [esp + 0x30] //004bd6f2
        fmul st(1), st //004bd6f6
        fxch st(1) //004bd6f8
        fadd dword ptr [esp + 0x24] //004bd6fa
        fmul dword ptr [esp + 0x28] //004bd6fe
        fadd dword ptr [esp + 0x20] //004bd702
        fmulp st(5), st //004bd706
        fcomp qword ptr [raceFactor_0_6521197] //004bd708
        fnstsw ax //004bd70e
        sahf //004bd710
        ja L_004bd729 //004bd711
        fld st(3) //004bd713
        fmul st, st //004bd715
        fmul dword ptr [esp + 0x30] //004bd717
        fadd dword ptr [esp + 0x24] //004bd71b
        fmul dword ptr [esp + 0x28] //004bd71f
        fadd dword ptr [esp + 0x20] //004bd723
        fmulp st(4), st //004bd727
L_004bd729:
        fld qword ptr [esp + 0x4c] //004bd729
        fmul st, st(4) //004bd72d
        fst qword ptr [esp + 0x4c] //004bd72f
        fstp dword ptr [esp + 0x12c] //004bd733
        fld qword ptr [esp + 0x5c] //004bd73a
        fmul st, st(4) //004bd73e
        fst qword ptr [esp + 0x5c] //004bd740
        fstp dword ptr [esp + 0x130] //004bd744
        fld qword ptr [esp + 0x3c] //004bd74b
        fmul st, st(4) //004bd74f
        fst qword ptr [esp + 0x3c] //004bd751
        fstp dword ptr [esp + 0x134] //004bd755
        fld qword ptr [esp + 0x44] //004bd75c
        fmulp st(4), st //004bd760
        fxch st(3) //004bd762
        fst qword ptr [esp + 0x44] //004bd764
        fstp dword ptr [esp + 0x138] //004bd768
        jmp L_004bd9a1 //004bd76f
L_004bd774:
        fld dword ptr [esp + 0x28] //004bd774
        fchs //004bd778
        fxch st(4) //004bd77a
        fchs //004bd77c
        fxch st(4) //004bd77e
        fstp dword ptr [esp + 0x28] //004bd780
        fld dword ptr [esp + 0x24] //004bd784
        fchs //004bd788
        fstp dword ptr [esp + 0x24] //004bd78a
        fld dword ptr [esp + 0x30] //004bd78e
        fchs //004bd792
        fstp dword ptr [esp + 0x30] //004bd794
        fld dword ptr [esp + 0x7c] //004bd798
        fchs //004bd79c
        fstp dword ptr [esp + 0x7c] //004bd79e
        fld dword ptr [raceFactor_0_5f] //004bd7a2
        fst dword ptr [esp + 0x34] //004bd7a8
        fld dword ptr [raceFactor_1_0f] //004bd7ac
        fld dword ptr [raceFactor_neg0_8227969f] //004bd7b2
        fstp dword ptr [esp + 0x78] //004bd7b8
        fld dword ptr [raceFactor_0_5854922f] //004bd7bc
        fstp dword ptr [esp + 0x1c] //004bd7c2
        fld dword ptr [raceFactor_neg3_0f] //004bd7c6
        fstp dword ptr [esp + 0x2c] //004bd7cc
        fld dword ptr [esp + 0x18] //004bd7d0
        fcomp st(2) //004bd7d4
        fxch st(1) //004bd7d6
        fstp st //004bd7d8
        fnstsw ax //004bd7da
        sahf //004bd7dc
        ja L_004bd813 //004bd7dd
        fxch st(4) //004bd7df
        fmul dword ptr [esp + 0x78] //004bd7e1
        fadd st, st(4) //004bd7e5
        fmul st, st //004bd7e7
        fmul dword ptr [esp + 0x1c] //004bd7e9
        fld dword ptr [esp + 0x18] //004bd7ed
        fld st //004bd7f1
        fmul st, st(2) //004bd7f3
        fld dword ptr [esp + 0x2c] //004bd7f5
        fadd st, st(2) //004bd7f9
        fadd st, st(2) //004bd7fb
        fmulp st(1), st //004bd7fd
        fadd st, st(6) //004bd7ff
        faddp st(2), st //004bd801
        fmul st(1), st //004bd803
        fld st(5) //004bd805
        fsubrp st(1), st //004bd807
        fxch st(1) //004bd809
        fstp dword ptr [esp + 0x64] //004bd80b
        fxch st(4) //004bd80f
        jmp L_004bd841 //004bd811
L_004bd813:
        fld st //004bd813
        fsub dword ptr [esp + 0x18] //004bd815
        fxch st(5) //004bd819
        fmul dword ptr [esp + 0x78] //004bd81b
        fadd st, st(1) //004bd81f
        fmul st, st //004bd821
        fmul dword ptr [esp + 0x1c] //004bd823
        fld st(5) //004bd827
        fmul st, st(1) //004bd829
        fld dword ptr [esp + 0x2c] //004bd82b
        fadd st, st(7) //004bd82f
        fadd st, st(7) //004bd831
        fmulp st(1), st //004bd833
        fadd st, st(2) //004bd835
        faddp st(1), st //004bd837
        fmul st, st(5) //004bd839
        fsubr st, st(1) //004bd83b
        fstp dword ptr [esp + 0x64] //004bd83d
L_004bd841:
        fxch st(3) //004bd841
        fstp dword ptr [esp + 0xbc] //004bd843
        fxch st(3) //004bd84a
        fstp dword ptr [esp + 0xb8] //004bd84c
        fxch st(1) //004bd853
        fstp dword ptr [esp + 0xb4] //004bd855
        fld qword ptr [esp + 0x4c] //004bd85c
        fld dword ptr [esp + 0x28] //004bd860
        fsub st, st(1) //004bd864
        fld dword ptr [esp + 0x64] //004bd866
        fmul st(1), st //004bd86a
        fxch st(1) //004bd86c
        faddp st(2), st //004bd86e
        fxch st(1) //004bd870
        fst qword ptr [esp + 0x4c] //004bd872
        fmul st, st //004bd876
        fld dword ptr [esp + 0x24] //004bd878
        fld qword ptr [esp + 0x5c] //004bd87c
        fsub st(1), st //004bd880
        fxch st(1) //004bd882
        fmul st, st(3) //004bd884
        faddp st(1), st //004bd886
        fst qword ptr [esp + 0x5c] //004bd888
        fmul st, st //004bd88c
        fld dword ptr [esp + 0x30] //004bd88e
        fxch st(1) //004bd892
        faddp st(2), st //004bd894
        fld qword ptr [esp + 0x3c] //004bd896
        fsub st(1), st //004bd89a
        fxch st(1) //004bd89c
        fmul st, st(3) //004bd89e
        faddp st(1), st //004bd8a0
        fst qword ptr [esp + 0x3c] //004bd8a2
        fld dword ptr [esp + 0x7c] //004bd8a6
        fxch st(1) //004bd8aa
        fmul st, st //004bd8ac
        fld qword ptr [esp + 0x44] //004bd8ae
        fsub st(2), st //004bd8b2
        fxch st(2) //004bd8b4
        fmulp st(4), st //004bd8b6
        fxch st(3) //004bd8b8
        faddp st(1), st //004bd8ba
        fxch st(2) //004bd8bc
        faddp st(1), st //004bd8be
        fxch st(1) //004bd8c0
        fst qword ptr [esp + 0x44] //004bd8c2
        fmul st, st //004bd8c6
        faddp st(1), st //004bd8c8
        fst dword ptr [esp + 0x30] //004bd8ca
        fld dword ptr [raceFactor_1_0214351f] //004bd8ce
        fst dword ptr [esp + 0x20] //004bd8d4
        fld dword ptr [raceFactor_neg0_959066f] //004bd8d8
        fst dword ptr [esp + 0x24] //004bd8de
        fadd st, st(2) //004bd8e2
        fld dword ptr [raceFactor_neg0_5325156f] //004bd8e4
        fmul st(1), st //004bd8ea
        fxch st(2) //004bd8ec
        faddp st(1), st //004bd8ee
        fxch st(1) //004bd8f0
        fstp dword ptr [esp + 0x28] //004bd8f2
        fld qword ptr [raceFactor_0_91521198] //004bd8f6
        fst qword ptr [esp + 0x64] //004bd8fc
        fcomp st(2) //004bd900
        fxch st(1) //004bd902
        fstp st //004bd904
        fnstsw ax //004bd906
        sahf //004bd908
        fld dword ptr [esp + 0xb4] //004bd909
        fld dword ptr [esp + 0xb8] //004bd910
        fld dword ptr [esp + 0xbc] //004bd917
        jb L_004bd95b //004bd91e
        fld st(3) //004bd920
        fmul st, st //004bd922
        fld dword ptr [esp + 0x30] //004bd924
        fmul st(1), st //004bd928
        fxch st(1) //004bd92a
        fadd dword ptr [esp + 0x24] //004bd92c
        fmul dword ptr [esp + 0x28] //004bd930
        fadd dword ptr [esp + 0x20] //004bd934
        fmulp st(5), st //004bd938
        fcomp qword ptr [raceFactor_0_6521197] //004bd93a
        fnstsw ax //004bd940
        sahf //004bd942
        ja L_004bd95b //004bd943
        fld st(3) //004bd945
        fmul st, st //004bd947
        fmul dword ptr [esp + 0x30] //004bd949
        fadd dword ptr [esp + 0x24] //004bd94d
        fmul dword ptr [esp + 0x28] //004bd951
        fadd dword ptr [esp + 0x20] //004bd955
        fmulp st(4), st //004bd959
L_004bd95b:
        fld qword ptr [esp + 0x4c] //004bd95b
        fmul st, st(4) //004bd95f
        fst qword ptr [esp + 0x4c] //004bd961
        fstp dword ptr [esp + 0x12c] //004bd965
        fld qword ptr [esp + 0x5c] //004bd96c
        fmul st, st(4) //004bd970
        fst qword ptr [esp + 0x5c] //004bd972
        fstp dword ptr [esp + 0x130] //004bd976
        fld qword ptr [esp + 0x3c] //004bd97d
        fmul st, st(4) //004bd981
        fst qword ptr [esp + 0x3c] //004bd983
        fstp dword ptr [esp + 0x134] //004bd987
        fld qword ptr [esp + 0x44] //004bd98e
        fmulp st(4), st //004bd992
        fxch st(3) //004bd994
        fst qword ptr [esp + 0x44] //004bd996
        fstp dword ptr [esp + 0x138] //004bd99a
L_004bd9a1:
        fld st(4) //004bd9a1
        fld st(4) //004bd9a3
        fxch st(1) //004bd9a5
        fmul dword ptr [esp + 0x6c] //004bd9a7
        fld dword ptr [esp + 0x80] //004bd9ab
        fmul dword ptr [esp + 0x74] //004bd9b2
        faddp st(1), st //004bd9b6
        fld st(4) //004bd9b8
        fxch st(2) //004bd9ba
        fmul dword ptr [esp + 0x70] //004bd9bc
        faddp st(1), st //004bd9c0
        fxch st(1) //004bd9c2
        fmul dword ptr [esp + 0x14] //004bd9c4
        faddp st(1), st //004bd9c8
        fcom dword ptr [esp + 0x54] //004bd9ca
        fnstsw ax //004bd9ce
        sahf //004bd9d0
        jb L_004bdb2f //004bd9d1
        fmul dword ptr [esp + 0x78] //004bd9d7
        fld dword ptr [esp + 0x18] //004bd9db
        fcomp dword ptr [esp + 0x34] //004bd9df
        fnstsw ax //004bd9e3
        sahf //004bd9e5
        ja L_004bda1e //004bd9e6
        fxch st(1) //004bd9e8
        fstp dword ptr [esp + 0xb8] //004bd9ea
        fadd st, st(1) //004bd9f1
        fmul st, st //004bd9f3
        fmul dword ptr [esp + 0x1c] //004bd9f5
        fld dword ptr [esp + 0x18] //004bd9f9
        fld st //004bd9fd
        fmul st, st(2) //004bd9ff
        fld dword ptr [esp + 0x2c] //004bda01
        fadd st, st(2) //004bda05
        fadd st, st(2) //004bda07
        fmulp st(1), st //004bda09
        fadd st, st(3) //004bda0b
        faddp st(2), st //004bda0d
        fmulp st(1), st //004bda0f
        fstp dword ptr [esp + 0x7c] //004bda11
        fld dword ptr [esp + 0xb8] //004bda15
        jmp L_004bda44 //004bda1c
L_004bda1e:
        fadd st, st(2) //004bda1e
        fmul st, st //004bda20
        fld st(1) //004bda22
        fxch st(1) //004bda24
        fmul dword ptr [esp + 0x1c] //004bda26
        fmul st(1), st //004bda2a
        fld dword ptr [esp + 0x2c] //004bda2c
        fadd st, st(3) //004bda30
        fadd st, st(3) //004bda32
        fmulp st(2), st //004bda34
        fxch st(1) //004bda36
        fadd st, st(3) //004bda38
        faddp st(1), st //004bda3a
        fmul st, st(1) //004bda3c
        fsubr st, st(2) //004bda3e
        fstp dword ptr [esp + 0x7c] //004bda40
L_004bda44:
        fld dword ptr [esp + 0x6c] //004bda44
        fsub st, st(5) //004bda48
        fld dword ptr [esp + 0x7c] //004bda4a
        fmul st(1), st //004bda4e
        fxch st(1) //004bda50
        faddp st(6), st //004bda52
        fld dword ptr [esp + 0x74] //004bda54
        fld dword ptr [esp + 0x80] //004bda58
        fsub st(1), st //004bda5f
        fxch st(1) //004bda61
        fmul st, st(2) //004bda63
        faddp st(1), st //004bda65
        fst dword ptr [esp + 0x80] //004bda67
        fmul st, st //004bda6e
        fld dword ptr [esp + 0x70] //004bda70
        fsub st, st(6) //004bda74
        fmul st, st(2) //004bda76
        faddp st(6), st //004bda78
        fld dword ptr [esp + 0x14] //004bda7a
        fsub st, st(5) //004bda7e
        fmulp st(2), st //004bda80
        fxch st(1) //004bda82
        faddp st(4), st //004bda84
        fld st(5) //004bda86
        fmul st, st //004bda88
        faddp st(1), st //004bda8a
        fld st(4) //004bda8c
        fmul st, st //004bda8e
        faddp st(1), st //004bda90
        fld st(3) //004bda92
        fmul st, st //004bda94
        faddp st(1), st //004bda96
        fst dword ptr [esp + 0x30] //004bda98
        fld dword ptr [esp + 0x24] //004bda9c
        fadd st, st(1) //004bdaa0
        fmul dword ptr [esp + 0x28] //004bdaa2
        fadd dword ptr [esp + 0x20] //004bdaa6
        fxch st(1) //004bdaaa
        fcomp qword ptr [esp + 0x64] //004bdaac
        fnstsw ax //004bdab0
        sahf //004bdab2
        ja L_004bdaf0 //004bdab3
        fld st //004bdab5
        fmul st, st //004bdab7
        fld dword ptr [esp + 0x30] //004bdab9
        fmul st(1), st //004bdabd
        fxch st(1) //004bdabf
        fadd dword ptr [esp + 0x24] //004bdac1
        fmul dword ptr [esp + 0x28] //004bdac5
        fadd dword ptr [esp + 0x20] //004bdac9
        fmulp st(2), st //004bdacd
        fcomp qword ptr [raceFactor_0_6521197] //004bdacf
        fnstsw ax //004bdad5
        sahf //004bdad7
        ja L_004bdaf0 //004bdad8
        fld st //004bdada
        fmul st, st //004bdadc
        fmul dword ptr [esp + 0x30] //004bdade
        fadd dword ptr [esp + 0x24] //004bdae2
        fmul dword ptr [esp + 0x28] //004bdae6
        fadd dword ptr [esp + 0x20] //004bdaea
        fmulp st(1), st //004bdaee
L_004bdaf0:
        fmul st(5), st //004bdaf0
        fmul st(4), st //004bdaf2
        fmul st(3), st //004bdaf4
        fxch st(5) //004bdaf6
        fst dword ptr [esp + 0x11c] //004bdaf8
        fld dword ptr [esp + 0x80] //004bdaff
        fmulp st(6), st //004bdb06
        fxch st(5) //004bdb08
        fst dword ptr [esp + 0x80] //004bdb0a
        fstp dword ptr [esp + 0x120] //004bdb11
        fxch st(3) //004bdb18
        fst dword ptr [esp + 0x124] //004bdb1a
        fxch st(2) //004bdb21
        fst dword ptr [esp + 0x128] //004bdb23
        jmp L_004bdcb0 //004bdb2a
L_004bdb2f:
        fld dword ptr [esp + 0x6c] //004bdb2f
        fchs //004bdb33
        fxch st(1) //004bdb35
        fchs //004bdb37
        fxch st(1) //004bdb39
        fstp dword ptr [esp + 0x6c] //004bdb3b
        fld dword ptr [esp + 0x74] //004bdb3f
        fchs //004bdb43
        fstp dword ptr [esp + 0x74] //004bdb45
        fld dword ptr [esp + 0x70] //004bdb49
        fchs //004bdb4d
        fstp dword ptr [esp + 0x70] //004bdb4f
        fld dword ptr [esp + 0x14] //004bdb53
        fchs //004bdb57
        fstp dword ptr [esp + 0x14] //004bdb59
        fmul dword ptr [esp + 0x78] //004bdb5d
        fld dword ptr [esp + 0x18] //004bdb61
        fcomp dword ptr [esp + 0x34] //004bdb65
        fnstsw ax //004bdb69
        sahf //004bdb6b
        ja L_004bdba4 //004bdb6c
        fxch st(1) //004bdb6e
        fstp dword ptr [esp + 0xb8] //004bdb70
        fadd st, st(1) //004bdb77
        fmul st, st //004bdb79
        fmul dword ptr [esp + 0x1c] //004bdb7b
        fld dword ptr [esp + 0x18] //004bdb7f
        fld st //004bdb83
        fmul st, st(2) //004bdb85
        fld dword ptr [esp + 0x2c] //004bdb87
        fadd st, st(2) //004bdb8b
        fadd st, st(2) //004bdb8d
        fmulp st(1), st //004bdb8f
        fadd st, st(3) //004bdb91
        faddp st(2), st //004bdb93
        fmulp st(1), st //004bdb95
        fstp dword ptr [esp + 0x7c] //004bdb97
        fld dword ptr [esp + 0xb8] //004bdb9b
        jmp L_004bdbca //004bdba2
L_004bdba4:
        fadd st, st(2) //004bdba4
        fmul st, st //004bdba6
        fld st(1) //004bdba8
        fxch st(1) //004bdbaa
        fmul dword ptr [esp + 0x1c] //004bdbac
        fmul st(1), st //004bdbb0
        fld dword ptr [esp + 0x2c] //004bdbb2
        fadd st, st(3) //004bdbb6
        fadd st, st(3) //004bdbb8
        fmulp st(2), st //004bdbba
        fxch st(1) //004bdbbc
        fadd st, st(3) //004bdbbe
        faddp st(1), st //004bdbc0
        fmul st, st(1) //004bdbc2
        fsubr st, st(2) //004bdbc4
        fstp dword ptr [esp + 0x7c] //004bdbc6
L_004bdbca:
        fld dword ptr [esp + 0x6c] //004bdbca
        fsub st, st(5) //004bdbce
        fld dword ptr [esp + 0x7c] //004bdbd0
        fmul st(1), st //004bdbd4
        fxch st(1) //004bdbd6
        faddp st(6), st //004bdbd8
        fld dword ptr [esp + 0x74] //004bdbda
        fld dword ptr [esp + 0x80] //004bdbde
        fsub st(1), st //004bdbe5
        fxch st(1) //004bdbe7
        fmul st, st(2) //004bdbe9
        faddp st(1), st //004bdbeb
        fst dword ptr [esp + 0x80] //004bdbed
        fmul st, st //004bdbf4
        fld dword ptr [esp + 0x70] //004bdbf6
        fsub st, st(6) //004bdbfa
        fmul st, st(2) //004bdbfc
        faddp st(6), st //004bdbfe
        fld dword ptr [esp + 0x14] //004bdc00
        fsub st, st(5) //004bdc04
        fmulp st(2), st //004bdc06
        fxch st(1) //004bdc08
        faddp st(4), st //004bdc0a
        fld st(5) //004bdc0c
        fmul st, st //004bdc0e
        faddp st(1), st //004bdc10
        fld st(4) //004bdc12
        fmul st, st //004bdc14
        faddp st(1), st //004bdc16
        fld st(3) //004bdc18
        fmul st, st //004bdc1a
        faddp st(1), st //004bdc1c
        fst dword ptr [esp + 0x30] //004bdc1e
        fld dword ptr [esp + 0x24] //004bdc22
        fadd st, st(1) //004bdc26
        fmul dword ptr [esp + 0x28] //004bdc28
        fadd dword ptr [esp + 0x20] //004bdc2c
        fxch st(1) //004bdc30
        fcomp qword ptr [esp + 0x64] //004bdc32
        fnstsw ax //004bdc36
        sahf //004bdc38
        ja L_004bdc76 //004bdc39
        fld st //004bdc3b
        fmul st, st //004bdc3d
        fld dword ptr [esp + 0x30] //004bdc3f
        fmul st(1), st //004bdc43
        fxch st(1) //004bdc45
        fadd dword ptr [esp + 0x24] //004bdc47
        fmul dword ptr [esp + 0x28] //004bdc4b
        fadd dword ptr [esp + 0x20] //004bdc4f
        fmulp st(2), st //004bdc53
        fcomp qword ptr [raceFactor_0_6521197] //004bdc55
        fnstsw ax //004bdc5b
        sahf //004bdc5d
        ja L_004bdc76 //004bdc5e
        fld st //004bdc60
        fmul st, st //004bdc62
        fmul dword ptr [esp + 0x30] //004bdc64
        fadd dword ptr [esp + 0x24] //004bdc68
        fmul dword ptr [esp + 0x28] //004bdc6c
        fadd dword ptr [esp + 0x20] //004bdc70
        fmulp st(1), st //004bdc74
L_004bdc76:
        fmul st(5), st //004bdc76
        fmul st(4), st //004bdc78
        fmul st(3), st //004bdc7a
        fxch st(5) //004bdc7c
        fst dword ptr [esp + 0x11c] //004bdc7e
        fld dword ptr [esp + 0x80] //004bdc85
        fmulp st(6), st //004bdc8c
        fxch st(5) //004bdc8e
        fst dword ptr [esp + 0x80] //004bdc90
        fstp dword ptr [esp + 0x120] //004bdc97
        fxch st(3) //004bdc9e
        fst dword ptr [esp + 0x124] //004bdca0
        fxch st(2) //004bdca7
        fst dword ptr [esp + 0x128] //004bdca9
L_004bdcb0:
        fld dword ptr [raceFactor_2_0f] //004bdcb0
        fmul st(4), st //004bdcb6
        fxch st(4) //004bdcb8
        fmul dword ptr [esp + 0x18] //004bdcba
        fld qword ptr [esp + 0x4c] //004bdcbe
        fmul st, st(6) //004bdcc2
        fld qword ptr [esp + 0x5c] //004bdcc4
        fmul dword ptr [esp + 0x80] //004bdcc8
        faddp st(1), st //004bdccf
        fld qword ptr [esp + 0x3c] //004bdcd1
        fmul st, st(5) //004bdcd5
        faddp st(1), st //004bdcd7
        fld qword ptr [esp + 0x44] //004bdcd9
        fmul st, st(3) //004bdcdd
        faddp st(1), st //004bdcdf
        fst dword ptr [esp + 0x7c] //004bdce1
        fcomp dword ptr [esp + 0x54] //004bdce5
        fnstsw ax //004bdce9
        sahf //004bdceb
        jb L_004bde72 //004bdcec
        fld dword ptr [esp + 0x78] //004bdcf2
        fmul dword ptr [esp + 0x7c] //004bdcf6
        fstp dword ptr [esp + 0x78] //004bdcfa
        fcom dword ptr [esp + 0x34] //004bdcfe
        fnstsw ax //004bdd02
        sahf //004bdd04
        ja L_004bdd41 //004bdd05
        fxch st(4) //004bdd07
        fstp dword ptr [esp + 0x98] //004bdd09
        fld dword ptr [esp + 0x78] //004bdd10
        fadd st, st(2) //004bdd14
        fmul st, st //004bdd16
        fld dword ptr [esp + 0x1c] //004bdd18
        fmulp st(1), st //004bdd1c
        fld st(4) //004bdd1e
        fmul st, st(1) //004bdd20
        fld dword ptr [esp + 0x2c] //004bdd22
        fadd st, st(6) //004bdd26
        fadd st, st(6) //004bdd28
        fmulp st(1), st //004bdd2a
        fadd st, st(3) //004bdd2c
        faddp st(1), st //004bdd2e
        fmulp st(4), st //004bdd30
        fld dword ptr [esp + 0x98] //004bdd32
        fxch st(2) //004bdd39
        fxch st(1) //004bdd3b
        fxch st(2) //004bdd3d
        jmp L_004bdd79 //004bdd3f
L_004bdd41:
        fxch st(4) //004bdd41
        fstp dword ptr [esp + 0x98] //004bdd43
        fxch st(1) //004bdd4a
        fsubr st(3), st //004bdd4c
        fld dword ptr [esp + 0x78] //004bdd4e
        fadd st, st(1) //004bdd52
        fmul st, st //004bdd54
        fld dword ptr [esp + 0x1c] //004bdd56
        fmulp st(1), st //004bdd5a
        fld st(4) //004bdd5c
        fmul st, st(1) //004bdd5e
        fld dword ptr [esp + 0x2c] //004bdd60
        fadd st, st(6) //004bdd64
        fadd st, st(6) //004bdd66
        fmulp st(1), st //004bdd68
        fadd st, st(2) //004bdd6a
        faddp st(1), st //004bdd6c
        fmulp st(4), st //004bdd6e
        fsubr st(3), st //004bdd70
        fld dword ptr [esp + 0x98] //004bdd72
L_004bdd79:
        fld qword ptr [esp + 0x4c] //004bdd79
        fsub st(6), st //004bdd7d
        fxch st(5) //004bdd7f
        fmul st(6), st //004bdd81
        fxch st(6) //004bdd83
        faddp st(5), st //004bdd85
        fxch st(4) //004bdd87
        fst qword ptr [esp + 0x4c] //004bdd89
        fld qword ptr [esp + 0x5c] //004bdd8d
        fxch st(1) //004bdd91
        fmul st, st //004bdd93
        fld dword ptr [esp + 0x80] //004bdd95
        fsub st, st(2) //004bdd9c
        fmul st, st(7) //004bdd9e
        faddp st(2), st //004bdda0
        fxch st(1) //004bdda2
        fst qword ptr [esp + 0x5c] //004bdda4
        fld qword ptr [esp + 0x3c] //004bdda8
        fsub st(5), st //004bddac
        fxch st(5) //004bddae
        fmul st, st(7) //004bddb0
        faddp st(5), st //004bddb2
        fmul st, st //004bddb4
        fxch st(4) //004bddb6
        fst qword ptr [esp + 0x3c] //004bddb8
        fxch st(4) //004bddbc
        faddp st(1), st //004bddbe
        fld qword ptr [esp + 0x44] //004bddc0
        fsub st(3), st //004bddc4
        fxch st(3) //004bddc6
        fmulp st(6), st //004bddc8
        fxch st(5) //004bddca
        faddp st(2), st //004bddcc
        fxch st(2) //004bddce
        fmul st, st //004bddd0
        faddp st(4), st //004bddd2
        fst qword ptr [esp + 0x44] //004bddd4
        fmul st, st //004bddd8
        faddp st(3), st //004bddda
        fld dword ptr [esp + 0x24] //004bdddc
        fadd st, st(3) //004bdde0
        fmul dword ptr [esp + 0x28] //004bdde2
        fadd dword ptr [esp + 0x20] //004bdde6
        fxch st(3) //004bddea
        fcom qword ptr [esp + 0x64] //004bddec
        fnstsw ax //004bddf0
        sahf //004bddf2
        ja L_004bde2c //004bddf3
        fld st(3) //004bddf5
        fmul st, st //004bddf7
        fmul st, st(1) //004bddf9
        fadd dword ptr [esp + 0x24] //004bddfb
        fmul dword ptr [esp + 0x28] //004bddff
        fadd dword ptr [esp + 0x20] //004bde03
        fmulp st(4), st //004bde07
        fcom qword ptr [raceFactor_0_6521197] //004bde09
        fnstsw ax //004bde0f
        sahf //004bde11
        ja L_004bde2c //004bde12
        fld st(3) //004bde14
        fmul st, st //004bde16
        fmulp st(1), st //004bde18
        fld dword ptr [esp + 0x24] //004bde1a
        faddp st(1), st //004bde1e
        fmul dword ptr [esp + 0x28] //004bde20
        fld dword ptr [esp + 0x20] //004bde24
        fadd st, st(1) //004bde28
        fmulp st(4), st //004bde2a
L_004bde2c:
        fstp st //004bde2c
        fld qword ptr [esp + 0x4c] //004bde2e
        fmul st, st(3) //004bde32
        fst qword ptr [esp + 0x4c] //004bde34
        fstp dword ptr [esp + 0x188] //004bde38
        fld qword ptr [esp + 0x5c] //004bde3f
        fmul st, st(3) //004bde43
        fst qword ptr [esp + 0x5c] //004bde45
        fstp dword ptr [esp + 0x18c] //004bde49
        fld qword ptr [esp + 0x3c] //004bde50
        fmul st, st(3) //004bde54
        fst qword ptr [esp + 0x3c] //004bde56
        fstp dword ptr [esp + 0x190] //004bde5a
        fld qword ptr [esp + 0x44] //004bde61
        fmulp st(3), st //004bde65
        fxch st(2) //004bde67
        fstp qword ptr [esp + 0x44] //004bde69
        jmp L_004be0c7 //004bde6d
L_004bde72:
        fxch st(5) //004bde72
        fchs //004bde74
        fxch st(3) //004bde76
        fchs //004bde78
        fxch st(1) //004bde7a
        fchs //004bde7c
        fld dword ptr [esp + 0x80] //004bde7e
        fchs //004bde85
        fstp dword ptr [esp + 0x80] //004bde87
        fld dword ptr [esp + 0x7c] //004bde8e
        fchs //004bde92
        fld dword ptr [esp + 0x78] //004bde94
        fmulp st(1), st //004bde98
        fstp dword ptr [esp + 0x78] //004bde9a
        fxch st(5) //004bde9e
        fcom dword ptr [esp + 0x34] //004bdea0
        fnstsw ax //004bdea4
        sahf //004bdea6
        ja L_004bdee3 //004bdea7
        fxch st(4) //004bdea9
        fstp dword ptr [esp + 0x98] //004bdeab
        fld dword ptr [esp + 0x78] //004bdeb2
        fadd st, st(2) //004bdeb6
        fmul st, st //004bdeb8
        fld dword ptr [esp + 0x1c] //004bdeba
        fmulp st(1), st //004bdebe
        fld st(4) //004bdec0
        fmul st, st(1) //004bdec2
        fld dword ptr [esp + 0x2c] //004bdec4
        fadd st, st(6) //004bdec8
        fadd st, st(6) //004bdeca
        fmulp st(1), st //004bdecc
        fadd st, st(3) //004bdece
        faddp st(1), st //004bded0
        fmulp st(4), st //004bded2
        fld dword ptr [esp + 0x98] //004bded4
        fxch st(1) //004bdedb
        fxch st(2) //004bdedd
        fxch st(1) //004bdedf
        jmp L_004bdf1b //004bdee1
L_004bdee3:
        fxch st(4) //004bdee3
        fstp dword ptr [esp + 0x98] //004bdee5
        fxch st(1) //004bdeec
        fsubr st(3), st //004bdeee
        fld dword ptr [esp + 0x78] //004bdef0
        fadd st, st(1) //004bdef4
        fmul st, st //004bdef6
        fld dword ptr [esp + 0x1c] //004bdef8
        fmulp st(1), st //004bdefc
        fld st(4) //004bdefe
        fmul st, st(1) //004bdf00
        fld dword ptr [esp + 0x2c] //004bdf02
        fadd st, st(6) //004bdf06
        fadd st, st(6) //004bdf08
        fmulp st(1), st //004bdf0a
        fadd st, st(2) //004bdf0c
        faddp st(1), st //004bdf0e
        fmulp st(4), st //004bdf10
        fsubr st(3), st //004bdf12
        fld dword ptr [esp + 0x98] //004bdf14
L_004bdf1b:
        fld qword ptr [esp + 0x4c] //004bdf1b
        fsub st(4), st //004bdf1f
        fxch st(4) //004bdf21
        fmul st, st(5) //004bdf23
        faddp st(4), st //004bdf25
        fxch st(3) //004bdf27
        fst qword ptr [esp + 0x4c] //004bdf29
        fld qword ptr [esp + 0x5c] //004bdf2d
        fxch st(1) //004bdf31
        fmul st, st //004bdf33
        fld dword ptr [esp + 0x80] //004bdf35
        fsub st, st(2) //004bdf3c
        fmul st, st(6) //004bdf3e
        faddp st(2), st //004bdf40
        fxch st(1) //004bdf42
        fst qword ptr [esp + 0x5c] //004bdf44
        fld qword ptr [esp + 0x3c] //004bdf48
        fsub st(4), st //004bdf4c
        fxch st(4) //004bdf4e
        fmul st, st(6) //004bdf50
        faddp st(4), st //004bdf52
        fmul st, st //004bdf54
        fxch st(3) //004bdf56
        fst qword ptr [esp + 0x3c] //004bdf58
        fxch st(3) //004bdf5c
        faddp st(1), st //004bdf5e
        fld qword ptr [esp + 0x44] //004bdf60
        fsub st(6), st //004bdf64
        fxch st(6) //004bdf66
        fmulp st(5), st //004bdf68
        fxch st(4) //004bdf6a
        faddp st(5), st //004bdf6c
        fxch st(1) //004bdf6e
        fmul st, st //004bdf70
        faddp st(3), st //004bdf72
        fxch st(3) //004bdf74
        fst qword ptr [esp + 0x44] //004bdf76
        fmul st, st //004bdf7a
        faddp st(2), st //004bdf7c
        fld dword ptr [esp + 0x24] //004bdf7e
        fadd st, st(2) //004bdf82
        fmul dword ptr [esp + 0x28] //004bdf84
        fadd dword ptr [esp + 0x20] //004bdf88
        fxch st(2) //004bdf8c
        fcom qword ptr [esp + 0x64] //004bdf8e
        fnstsw ax //004bdf92
        sahf //004bdf94
        ja L_004bdfce //004bdf95
        fld st(2) //004bdf97
        fmul st, st //004bdf99
        fmul st, st(1) //004bdf9b
        fadd dword ptr [esp + 0x24] //004bdf9d
        fmul dword ptr [esp + 0x28] //004bdfa1
        fadd dword ptr [esp + 0x20] //004bdfa5
        fmulp st(3), st //004bdfa9
        fcom qword ptr [raceFactor_0_6521197] //004bdfab
        fnstsw ax //004bdfb1
        sahf //004bdfb3
        ja L_004bdfce //004bdfb4
        fld st(2) //004bdfb6
        fmul st, st //004bdfb8
        fmulp st(1), st //004bdfba
        fld dword ptr [esp + 0x24] //004bdfbc
        faddp st(1), st //004bdfc0
        fmul dword ptr [esp + 0x28] //004bdfc2
        fld dword ptr [esp + 0x20] //004bdfc6
        fadd st, st(1) //004bdfca
        fmulp st(3), st //004bdfcc
L_004bdfce:
        fstp st //004bdfce
        fld qword ptr [esp + 0x4c] //004bdfd0
        fmul st, st(2) //004bdfd4
        fst qword ptr [esp + 0x4c] //004bdfd6
        fstp dword ptr [esp + 0x188] //004bdfda
        fld qword ptr [esp + 0x5c] //004bdfe1
        fmul st, st(2) //004bdfe5
        fst qword ptr [esp + 0x5c] //004bdfe7
        fstp dword ptr [esp + 0x18c] //004bdfeb
        fld qword ptr [esp + 0x3c] //004bdff2
        fmul st, st(2) //004bdff6
        fst qword ptr [esp + 0x3c] //004bdff8
        fstp dword ptr [esp + 0x190] //004bdffc
        fld qword ptr [esp + 0x44] //004be003
        fmulp st(2), st //004be007
        fxch st(1) //004be009
        fstp qword ptr [esp + 0x44] //004be00b
        jmp L_004be0c7 //004be00f
L_004be014:
        add edx, edx //004be014
        add edx, edx //004be016
        add edx, edx //004be018
        mov edi, dword ptr [eax] //004be01a
        mov eax, dword ptr [edi + edx*8 - 0x30] //004be01c
        fld dword ptr [edi + edx*8 - 0x30] //004be020
        fstp qword ptr [esp + 0x4c] //004be024
        mov dword ptr [esp + 0x188], eax //004be028
        mov ebp, dword ptr [edi + edx*8 - 0x2c] //004be02f
        fld dword ptr [edi + edx*8 - 0x2c] //004be033
        fstp qword ptr [esp + 0x5c] //004be037
        mov dword ptr [esp + 0x18c], ebp //004be03b
        mov esi, dword ptr [edi + edx*8 - 0x28] //004be042
        fld dword ptr [edi + edx*8 - 0x28] //004be046
        fstp qword ptr [esp + 0x3c] //004be04a
        mov dword ptr [esp + 0x190], esi //004be04e
        fld dword ptr [edi + edx*8 - 0x24] //004be055
        fstp qword ptr [esp + 0x44] //004be059
        fld dword ptr [raceFactor_1_0f] //004be05d
        fld dword ptr [raceFactor_0_0f] //004be063
        fstp dword ptr [esp + 0x54] //004be069
        fld dword ptr [raceFactor_2_0f] //004be06d
        jmp L_004be0c7 //004be073
L_004be075:
        mov esi, dword ptr [eax] //004be075
        mov eax, dword ptr [esi + 0x10] //004be077
        fld dword ptr [esi + 0x10] //004be07a
        fstp qword ptr [esp + 0x4c] //004be07d
        mov dword ptr [esp + 0x188], eax //004be081
        mov edx, dword ptr [esi + 0x14] //004be088
        fld dword ptr [esi + 0x14] //004be08b
        fstp qword ptr [esp + 0x5c] //004be08e
        mov dword ptr [esp + 0x18c], edx //004be092
        mov ebp, dword ptr [esi + 0x18] //004be099
        fld dword ptr [esi + 0x18] //004be09c
        fstp qword ptr [esp + 0x3c] //004be09f
        mov dword ptr [esp + 0x190], ebp //004be0a3
        fld dword ptr [esi + 0x1c] //004be0aa
        fstp qword ptr [esp + 0x44] //004be0ad
        fld dword ptr [raceFactor_1_0f] //004be0b1
        fld dword ptr [raceFactor_0_0f] //004be0b7
        fstp dword ptr [esp + 0x54] //004be0bd
        fld dword ptr [raceFactor_2_0f] //004be0c1
L_004be0c7:
        fxch st(1) //004be0c7
        fst dword ptr [esp + 0xb4] //004be0c9
        mov edx, dword ptr [esp + 0xd4] //004be0d0
        mov ebp, dword ptr [esp + 0xd8] //004be0d7
        fxch st(1) //004be0de
        fstp dword ptr [esp + 0x98] //004be0e0
        mov esi, dword ptr [esp + 0xdc] //004be0e7
        mov edi, dword ptr [esp + 0xe0] //004be0ee
        fld dword ptr [raceFactor_1_5707964f] //004be0f5
        mov eax, dword ptr [esp + 0xe4] //004be0fb
        fsincos //004be102
        fstp dword ptr [esp + 0x2c] //004be104
        fld dword ptr [esp + 0x54] //004be108
        fmul st, st(1) //004be10c
        fxch st(2) //004be10e
        fmulp st(1), st //004be110
        fxch st(1) //004be112
        fstp dword ptr [esp + 0x30] //004be114
        fstp dword ptr [esp + 0x34] //004be118
        mov dword ptr [esp + 0x158], edx //004be11c
        fld dword ptr [esp + 0xd8] //004be123
        fst dword ptr [esp + 0x18] //004be12a
        fld st //004be12e
        mov dword ptr [esp + 0x15c], ebp //004be130
        fld dword ptr [esp + 0xdc] //004be137
        fst dword ptr [esp + 0x20] //004be13e
        mov dword ptr [esp + 0x160], esi //004be142
        fld dword ptr [esp + 0xe0] //004be149
        fmul st(3), st //004be150
        fst dword ptr [esp + 0x1c] //004be152
        mov dword ptr [esp + 0x164], edi //004be156
        mov dword ptr [esp + 0x168], eax //004be15d
        mov eax, dword ptr [esp + 0xe8] //004be164
        fld dword ptr [esp + 0xe8] //004be16b
        fmul st(3), st //004be172
        fst dword ptr [esp + 0x14] //004be174
        mov dword ptr [esp + 0x16c], eax //004be178
        mov eax, dword ptr [esp + 0xec] //004be17f
        fld dword ptr [esp + 0xec] //004be186
        fmul st(4), st //004be18d
        fst dword ptr [esp + 0x24] //004be18f
        mov dword ptr [esp + 0x170], eax //004be193
        mov eax, dword ptr [esp + 0xf0] //004be19a
        fld dword ptr [esp + 0xf0] //004be1a1
        fst dword ptr [esp + 0x28] //004be1a8
        fmul st(2), st //004be1ac
        mov dword ptr [esp + 0x174], eax //004be1ae
        mov eax, dword ptr [esp + 0xf4] //004be1b5
        mov dword ptr [esp + 0x178], eax //004be1bc
        mov eax, dword ptr [esp + 0xf8] //004be1c3
        mov dword ptr [esp + 0x17c], eax //004be1ca
        mov eax, dword ptr [esp + 0xfc] //004be1d1
        mov dword ptr [esp + 0x180], eax //004be1d8
        mov eax, dword ptr [esp + 0x100] //004be1df
        mov dword ptr [esp + 0x184], eax //004be1e6
        fld dword ptr [esp + 0xd4] //004be1ed
        fmul dword ptr [esp + 0xe4] //004be1f4
        fmul dword ptr [esp + 0xf4] //004be1fb
        faddp st(6), st //004be202
        fmulp st(3), st //004be204
        fxch st(2) //004be206
        fmul st, st(3) //004be208
        faddp st(4), st //004be20a
        fld dword ptr [esp + 0xe4] //004be20c
        fmul st(3), st //004be213
        fxch st(2) //004be215
        fmulp st(3), st //004be217
        fxch st(2) //004be219
        fsubp st(3), st //004be21b
        fld dword ptr [esp + 0xf4] //004be21d
        fmul st(4), st //004be224
        fxch st(4) //004be226
        fsubp st(3), st //004be228
        fld dword ptr [esp + 0xd4] //004be22a
        fmul st(2), st //004be231
        fxch st(2) //004be233
        fsubp st(3), st //004be235
        fxch st(2) //004be237
        fcomp dword ptr [esp + 0x54] //004be239
        fnstsw ax //004be23d
        sahf //004be23f
        fld dword ptr [esp + 0x98] //004be240
        fld dword ptr [esp + 0xb4] //004be247
        jae L_004be2b6 //004be24e
        fstp st(4) //004be250
        fld qword ptr [esp + 0x44] //004be252
        fstp dword ptr [esp + 0x194] //004be256
        fld dword ptr [esp + 0x174] //004be25d
        fchs //004be264
        fld dword ptr [esp + 0x178] //004be266
        fchs //004be26d
        fld dword ptr [esp + 0x24] //004be26f
        fchs //004be273
        fst dword ptr [esp + 0x24] //004be275
        fxch st(2) //004be279
        fst dword ptr [esp + 0x28] //004be27b
        fxch st(2) //004be27f
        fstp dword ptr [esp + 0x104] //004be281
        fxch st(1) //004be288
        fstp dword ptr [esp + 0x108] //004be28a
        fst dword ptr [esp + 0x10c] //004be291
        mov eax, dword ptr [esp + 0x104] //004be298
        mov edx, dword ptr [esp + 0x108] //004be29f
        mov dword ptr [esp + 0x170], eax //004be2a6
        mov dword ptr [esp + 0x174], edx //004be2ad
        fxch st(4) //004be2b4
L_004be2b6:
        fld st //004be2b6
        fadd st, st(3) //004be2b8
        fld st(4) //004be2ba
        fsubr st, st(1) //004be2bc
        fsub st, st(6) //004be2be
        fcom dword ptr [esp + 0x54] //004be2c0
        fnstsw ax //004be2c4
        sahf //004be2c6
        jae L_004be2d1 //004be2c7
        fstp st //004be2c9
        fld dword ptr [esp + 0x54] //004be2cb
        jmp L_004be2d9 //004be2cf
L_004be2d1:
        fsqrt //004be2d1
        fmul dword ptr [raceFactor_0_5f] //004be2d3
L_004be2d9:
        fst dword ptr [esp + 0x1b0] //004be2d9
        fchs //004be2e0
        fxch st(4) //004be2e2
        fsubp st(2), st //004be2e4
        fxch st(3) //004be2e6
        fstp dword ptr [esp + 0x1b4] //004be2e8
        fld st(3) //004be2ef
        fadd st, st(1) //004be2f1
        fsub st, st(5) //004be2f3
        fcom dword ptr [esp + 0x54] //004be2f5
        fnstsw ax //004be2f9
        sahf //004be2fb
        jae L_004be306 //004be2fc
        fstp st //004be2fe
        fld dword ptr [esp + 0x54] //004be300
        jmp L_004be30e //004be304
L_004be306:
        fsqrt //004be306
        fmul dword ptr [raceFactor_0_5f] //004be308
L_004be30e:
        fst dword ptr [esp + 0x1a8] //004be30e
        fchs //004be315
        fxch st(1) //004be317
        fsub st, st(4) //004be319
        fxch st(1) //004be31b
        fstp dword ptr [esp + 0x1ac] //004be31d
        fadd st, st(4) //004be324
        fcom dword ptr [esp + 0x54] //004be326
        fnstsw ax //004be32a
        sahf //004be32c
        jae L_004be337 //004be32d
        fstp st //004be32f
        fld dword ptr [esp + 0x54] //004be331
        jmp L_004be33f //004be335
L_004be337:
        fsqrt //004be337
        fmul dword ptr [raceFactor_0_5f] //004be339
L_004be33f:
        fst dword ptr [esp + 0x1a0] //004be33f
        fchs //004be346
        fxch st(3) //004be348
        faddp st(2), st //004be34a
        fxch st(2) //004be34c
        fstp dword ptr [esp + 0x1a4] //004be34e
        faddp st(2), st //004be355
        fxch st(1) //004be357
        fcom dword ptr [esp + 0x54] //004be359
        fnstsw ax //004be35d
        sahf //004be35f
        jae L_004be36a //004be360
        fstp st //004be362
        fld dword ptr [esp + 0x54] //004be364
        jmp L_004be372 //004be368
L_004be36a:
        fsqrt //004be36a
        fmul dword ptr [raceFactor_0_5f] //004be36c
L_004be372:
        fst dword ptr [esp + 0x198] //004be372
        fld st //004be379
        fchs //004be37b
        fst dword ptr [esp + 0x19c] //004be37d
        xor edx, edx //004be384
        fldz //004be386
        fld dword ptr [raceFactor_3_4028235e38f] //004be388
        fldz //004be38e
        fldz //004be390
        fxch st(3) //004be392
        fstp dword ptr [esp + 0x78] //004be394
        fldz //004be398
        fxch st(1) //004be39a
        fstp dword ptr [esp + 0x7c] //004be39c
        fld dword ptr [raceFactor_neg2_0f] //004be3a0
        fxch st(1) //004be3a6
        fstp dword ptr [esp + 0x70] //004be3a8
        fxch st(2) //004be3ac
        fstp dword ptr [esp + 0x74] //004be3ae
        fstp dword ptr [esp + 0x80] //004be3b2
        fxch st(2) //004be3b9
        fstp dword ptr [esp + 0x6c] //004be3bb
L_004be3bf:
        xor ebp, ebp //004be3bf
        fld st(2) //004be3c1
        fld st(1) //004be3c3
        fld dword ptr [esp + edx*4 + 0x1b0] //004be3c5
        fmul st(1), st //004be3cc
        fld st(4) //004be3ce
        fld dword ptr [esp + 0x6c] //004be3d0
        fmul st, st(2) //004be3d4
        fmul st(4), st //004be3d6
        fmul st, st(6) //004be3d8
        fxch st(1) //004be3da
        fmul st, st(3) //004be3dc
        fxch st(3) //004be3de
        fmul st, st(7) //004be3e0
        fstp dword ptr [esp + 0x8c] //004be3e2
        fxch st(2) //004be3e9
        fstp dword ptr [esp + 0x88] //004be3eb
        fxch st(1) //004be3f2
        fstp dword ptr [esp + 0x84] //004be3f4
        fxch st(1) //004be3fb
        fstp dword ptr [esp + 0x64] //004be3fd
        fstp dword ptr [esp + 0x94] //004be401
        fxch st(2) //004be408
        fstp dword ptr [esp + 0x98] //004be40a
        fxch st(1) //004be411
        fstp dword ptr [esp + 0x90] //004be413
L_004be41a:
        xor esi, esi //004be41a
        fld dword ptr [esp + ebp*4 + 0x1a8] //004be41c
        fld dword ptr [esp + 0x94] //004be423
        fld st //004be42a
        fmul st, st(2) //004be42c
        fld dword ptr [esp + 0x98] //004be42e
        fmul st(1), st //004be435
        fxch st(1) //004be437
        fsub dword ptr [esp + 0x1c] //004be439
        fxch st(2) //004be43d
        fmul st, st(3) //004be43f
        fmul st, st(1) //004be441
        fsub dword ptr [esp + 0x18] //004be443
        fld st(1) //004be447
        fld dword ptr [esp + 0x6c] //004be449
        fmul st, st(5) //004be44d
        fmul st(1), st //004be44f
        fmul st, st(6) //004be451
        fld dword ptr [esp + 0x90] //004be453
        fmul st, st(6) //004be45a
        fmul st(4), st //004be45c
        fmul st, st(7) //004be45e
        fstp dword ptr [esp + 0x9c] //004be460
        fxch st(3) //004be467
        fstp dword ptr [esp + 0xa0] //004be469
        fxch st(2) //004be470
        fstp dword ptr [esp + 0xa4] //004be472
        fxch st(1) //004be479
        fstp dword ptr [esp + 0xa8] //004be47b
        fstp dword ptr [esp + 0xac] //004be482
        fstp dword ptr [esp + 0xb0] //004be489
        fstp dword ptr [esp + 0xb4] //004be490
        fstp st //004be497
L_004be499:
        fld dword ptr [esp + esi*4 + 0x1a0] //004be499
        inc esi //004be4a0
        fld dword ptr [esp + 0x6c] //004be4a1
        fmul st, st(1) //004be4a5
        fld dword ptr [raceFactor_neg2_0f] //004be4a7
        fmul st, st(1) //004be4ad
        fadd dword ptr [esp + 0xb0] //004be4af
        fmul st, st //004be4b6
        fld dword ptr [esp + 0x94] //004be4b8
        fld st //004be4bf
        fmul st, st(4) //004be4c1
        fld dword ptr [esp + 0x98] //004be4c3
        fmul st(1), st //004be4ca
        fmul st(4), st //004be4cc
        fxch st(1) //004be4ce
        fsub dword ptr [esp + 0x24] //004be4d0
        fxch st(2) //004be4d4
        fmul st, st(5) //004be4d6
        fxch st(2) //004be4d8
        fst dword ptr [esp + 0xcc] //004be4da
        fxch st(1) //004be4e1
        fmul st(2), st //004be4e3
        fld dword ptr [esp + 0xa8] //004be4e5
        faddp st(2), st //004be4ec
        fxch st(1) //004be4ee
        fmul st, st //004be4f0
        fxch st(4) //004be4f2
        fadd dword ptr [esp + 0xac] //004be4f4
        fmul st, st //004be4fb
        fxch st(4) //004be4fd
        faddp st(3), st //004be4ff
        fxch st(3) //004be501
        fstp dword ptr [esp + 0xc4] //004be503
        fld dword ptr [esp + 0xb4] //004be50a
        fld st //004be511
        fmul st, st(5) //004be513
        fmul st, st(4) //004be515
        fsub dword ptr [esp + 0x28] //004be517
        fxch st(1) //004be51b
        fmul st, st(5) //004be51d
        fxch st(1) //004be51f
        fst dword ptr [esp + 0xbc] //004be521
        fxch st(4) //004be528
        fmulp st(1), st //004be52a
        fld dword ptr [esp + 0x84] //004be52c
        faddp st(4), st //004be533
        fxch st(3) //004be535
        fmul st, st //004be537
        fxch st(1) //004be539
        fsub dword ptr [esp + 0x20] //004be53b
        fld dword ptr [esp + 0xa4] //004be53f
        fadd st, st(1) //004be546
        fmul st, st //004be548
        fxch st(4) //004be54a
        fsub dword ptr [esp + 0x14] //004be54c
        fld dword ptr [esp + 0x64] //004be550
        fadd st, st(1) //004be554
        fmul st, st //004be556
        fxch st(4) //004be558
        fadd dword ptr [esp + 0xc4] //004be55a
        faddp st(3), st //004be561
        fxch st(4) //004be563
        faddp st(2), st //004be565
        fxch st(2) //004be567
        faddp st(1), st //004be569
        fst dword ptr [esp + 0xb8] //004be56b
        fcomp dword ptr [esp + 0x80] //004be572
        fnstsw ax //004be579
        sahf //004be57b
        fld dword ptr [esp + 0xcc] //004be57c
        fld dword ptr [esp + 0xbc] //004be583
        jae L_004be5c0 //004be58a
        fld dword ptr [esp + 0xb8] //004be58c
        fstp dword ptr [esp + 0x80] //004be593
        fld dword ptr [esp + 0x94] //004be59a
        fstp dword ptr [esp + 0x74] //004be5a1
        fld dword ptr [esp + 0xb4] //004be5a5
        fstp dword ptr [esp + 0x78] //004be5ac
        fxch st(4) //004be5b0
        fst dword ptr [esp + 0x70] //004be5b2
        fld dword ptr [esp + 0x6c] //004be5b6
        fstp dword ptr [esp + 0x7c] //004be5ba
        fxch st(4) //004be5be
L_004be5c0:
        fld st(4) //004be5c0
        fmul dword ptr [esp + 0x90] //004be5c2
        fld dword ptr [raceFactor_neg2_0f] //004be5c9
        fmul st, st(1) //004be5cf
        fadd dword ptr [esp + 0xb0] //004be5d1
        fmul st, st //004be5d8
        fxch st(3) //004be5da
        fadd dword ptr [esp + 0xa0] //004be5dc
        fmul st, st //004be5e3
        faddp st(3), st //004be5e5
        fmul dword ptr [esp + 0x98] //004be5e7
        fadd dword ptr [esp + 0xac] //004be5ee
        fmul st, st //004be5f5
        faddp st(2), st //004be5f7
        fadd dword ptr [esp + 0x88] //004be5f9
        fmul st, st //004be600
        faddp st(1), st //004be602
        fxch st(1) //004be604
        fadd dword ptr [esp + 0x9c] //004be606
        fmul st, st //004be60d
        faddp st(1), st //004be60f
        fxch st(1) //004be611
        fadd dword ptr [esp + 0x8c] //004be613
        fmul st, st //004be61a
        faddp st(1), st //004be61c
        fcom dword ptr [esp + 0x80] //004be61e
        fnstsw ax //004be625
        sahf //004be627
        jae L_004be65a //004be628
        fst dword ptr [esp + 0x80] //004be62a
        fld dword ptr [esp + 0x94] //004be631
        fstp dword ptr [esp + 0x74] //004be638
        fld dword ptr [esp + 0xb4] //004be63c
        fstp dword ptr [esp + 0x78] //004be643
        fxch st(1) //004be647
        fst dword ptr [esp + 0x70] //004be649
        fld dword ptr [esp + 0x90] //004be64d
        fstp dword ptr [esp + 0x7c] //004be654
        fxch st(1) //004be658
L_004be65a:
        fstp st(1) //004be65a
        fstp st //004be65c
        cmp esi, 2 //004be65e
        jl L_004be499 //004be661
        fld dword ptr [raceFactor_neg2_0f] //004be667
        inc ebp //004be66d
        cmp ebp, 2 //004be66e
        jl L_004be41a //004be671
        fld dword ptr [esp + 0x98] //004be677
        inc edx //004be67e
        cmp edx, 2 //004be67f
        fld dword ptr [esp + 0x90] //004be682
        fxch st(1) //004be689
        fxch st(2) //004be68b
        fxch st(1) //004be68d
        jl L_004be3bf //004be68f
        fstp st(2) //004be695
        fstp st //004be697
        fstp st //004be699
        fld dword ptr [esp + 0x70] //004be69b
        fld dword ptr [esp + 0x74] //004be69f
        fld dword ptr [esp + 0x30] //004be6a3
        fld st //004be6a7
        fchs //004be6a9
        fst dword ptr [esp + 0xcc] //004be6ab
        fld st(1) //004be6b2
        fld dword ptr [esp + 0x7c] //004be6b4
        fmul st(1), st //004be6b8
        fxch st(1) //004be6ba
        fst dword ptr [esp + 0xc4] //004be6bc
        fld dword ptr [esp + 0x2c] //004be6c3
        fmul st, st(5) //004be6c7
        faddp st(1), st //004be6c9
        fld dword ptr [esp + 0x34] //004be6cb
        fld st //004be6cf
        fmul st, st(7) //004be6d1
        faddp st(2), st //004be6d3
        fld dword ptr [esp + 0x78] //004be6d5
        fmul st, st(4) //004be6d9
        faddp st(2), st //004be6db
        fld st(4) //004be6dd
        fxch st(2) //004be6df
        fstp dword ptr [esp + 0xbc] //004be6e1
        fld st(6) //004be6e8
        fmulp st(4), st //004be6ea
        fxch st(3) //004be6ec
        fst dword ptr [esp + 0xb8] //004be6ee
        fxch st(1) //004be6f5
        fmul st, st(5) //004be6f7
        fld st(3) //004be6f9
        fmulp st(3), st //004be6fb
        faddp st(2), st //004be6fd
        faddp st(1), st //004be6ff
        fld dword ptr [esp + 0x2c] //004be701
        fld st //004be705
        fxch st(3) //004be707
        fchs //004be709
        fld dword ptr [esp + 0x78] //004be70b
        fmul st(4), st //004be70f
        fxch st(4) //004be711
        faddp st(3), st //004be713
        fld st(5) //004be715
        fmul st, st(1) //004be717
        fxch st(2) //004be719
        fmul st(7), st //004be71b
        fxch st(2) //004be71d
        fadd dword ptr [esp + 0xc4] //004be71f
        faddp st(7), st //004be726
        fxch st(3) //004be728
        fmul st(4), st //004be72a
        fxch st(4) //004be72c
        faddp st(6), st //004be72e
        fxch st(3) //004be730
        fmulp st(2), st //004be732
        fxch st(4) //004be734
        fst dword ptr [esp + 0xb4] //004be736
        fld dword ptr [esp + 0xcc] //004be73d
        fmulp st(4), st //004be744
        fxch st(2) //004be746
        fmul dword ptr [esp + 0x7c] //004be748
        faddp st(3), st //004be74c
        fxch st(2) //004be74e
        fadd dword ptr [esp + 0xb8] //004be750
        faddp st(2), st //004be757
        fld qword ptr [esp + 0x5c] //004be759
        fchs //004be75d
        fst dword ptr [esp + 0xc4] //004be75f
        fld qword ptr [esp + 0x44] //004be766
        fxch st(1) //004be76a
        fmul st, st(2) //004be76c
        fld dword ptr [esp + 0xbc] //004be76e
        fmul st(2), st //004be775
        fld qword ptr [esp + 0x3c] //004be777
        fld st //004be77b
        fmul st, st(7) //004be77d
        faddp st(4), st //004be77f
        fxch st(2) //004be781
        faddp st(3), st //004be783
        fld qword ptr [esp + 0x4c] //004be785
        fld st //004be789
        fmul st, st(6) //004be78b
        faddp st(4), st //004be78d
        fxch st(2) //004be78f
        fchs //004be791
        fxch st(3) //004be793
        fstp dword ptr [esp + 0xb8] //004be795
        fxch st(2) //004be79c
        fst dword ptr [esp + 0xb0] //004be79e
        fmul st, st(2) //004be7a5
        fld qword ptr [esp + 0x44] //004be7a7
        fld st //004be7ab
        fmul st, st(7) //004be7ad
        faddp st(2), st //004be7af
        fld st(2) //004be7b1
        fmulp st(5), st //004be7b3
        fxch st(4) //004be7b5
        faddp st(1), st //004be7b7
        fxch st(1) //004be7b9
        fchs //004be7bb
        fld qword ptr [esp + 0x5c] //004be7bd
        fld st //004be7c1
        fmul st, st(6) //004be7c3
        faddp st(3), st //004be7c5
        fmul st, st(3) //004be7c7
        fld st(1) //004be7c9
        fxch st(3) //004be7cb
        fstp dword ptr [esp + 0xac] //004be7cd
        fxch st(2) //004be7d4
        fmul st, st(6) //004be7d6
        faddp st(2), st //004be7d8
        fld st(3) //004be7da
        fxch st(1) //004be7dc
        fmulp st(3), st //004be7de
        fld dword ptr [esp + 0xb4] //004be7e0
        fmul st(1), st //004be7e7
        fxch st(1) //004be7e9
        faddp st(2), st //004be7eb
        fld qword ptr [esp + 0x3c] //004be7ed
        fmul st, st(5) //004be7f1
        faddp st(2), st //004be7f3
        fxch st(5) //004be7f5
        fmul dword ptr [esp + 0xc4] //004be7f7
        faddp st(2), st //004be7fe
        fxch st(2) //004be800
        fmulp st(3), st //004be802
        fxch st(3) //004be804
        fmul dword ptr [esp + 0xb0] //004be806
        faddp st(3), st //004be80d
        fxch st(1) //004be80f
        faddp st(2), st //004be811
        fld dword ptr [esp + 0xac] //004be813
        fstp dword ptr [esp + 0x18c] //004be81a
        fstp dword ptr [esp + 0x190] //004be821
        fstp dword ptr [esp + 0x194] //004be828
        fld dword ptr [esp + 0xb8] //004be82f
        fstp dword ptr [ebx + 0x128] //004be836
        mov eax, dword ptr [esp + 0x18c] //004be83c
        mov dword ptr [ebx + 0x12c], eax //004be843
        mov edx, dword ptr [esp + 0x190] //004be849
        mov dword ptr [ebx + 0x130], edx //004be850
        mov ebp, dword ptr [esp + 0x194] //004be856
        mov dword ptr [ebx + 0x134], ebp //004be85d
L_004be863:
        mov eax, dword ptr [ebx + 0x124] //004be863
        mov dword ptr [racePerspectiveScale], eax //004be869
        fld qword ptr [raceFactor_1_0] //004be86e
        fdiv dword ptr [ebx + 0x124] //004be874
        fstp dword ptr [esp] //004be87a
        call lrcTarget_007abcc8 //004be87d
        fstp dword ptr [raceProjection + 0x4] //004be882
        fld dword ptr [esp + 0x54] //004be888
        fstp dword ptr [ebx + 0x110] //004be88c
        add esp, 0x1b8 //004be892
        pop ebx //004be898
        pop ebp //004be899
        pop esi //004be89a
        pop edi //004be89b
        ret //004be89c
L_004be89d:
        lea ebp, [edx + edx] //004be89d
        add ebp, ebp //004be8a0
        sub ebp, edx //004be8a2
        add ebp, ebp //004be8a4
        mov eax, dword ptr [esi] //004be8a6
        mov edx, dword ptr [eax + ebp*8] //004be8a8
        mov dword ptr [esp + 0x14c], edx //004be8ab
        mov esi, dword ptr [eax + ebp*8 + 4] //004be8b2
        mov dword ptr [esp + 0x150], esi //004be8b6
        mov edi, dword ptr [eax + ebp*8 + 8] //004be8bd
        mov dword ptr [esp + 0x154], edi //004be8c1
        jmp L_004bc5e2 //004be8c8
L_004be8cd:
        add edx, edx //004be8cd
        add edx, edx //004be8cf
        add edx, edx //004be8d1
        mov edi, dword ptr [eax] //004be8d3
        mov eax, dword ptr [edi + edx*8 + 0x10] //004be8d5
        fld dword ptr [edi + edx*8 + 0x10] //004be8d9
        mov dword ptr [esp + 0x13c], eax //004be8dd
        mov ebp, dword ptr [edi + edx*8 + 0x14] //004be8e4
        mov dword ptr [esp + 0x140], ebp //004be8e8
        mov esi, dword ptr [edi + edx*8 + 0x18] //004be8ef
        mov dword ptr [esp + 0x144], esi //004be8f3
        mov edx, dword ptr [edi + edx*8 + 0x1c] //004be8fa
        mov dword ptr [esp + 0x148], edx //004be8fe
        fld dword ptr [raceFactor_0_0f] //004be905
        fstp dword ptr [esp + 0x54] //004be90b
        jmp L_004bd3a4 //004be90f
L_004be914:
        mov esi, dword ptr [eax] //004be914
        mov eax, dword ptr [esi + 0x10] //004be916
        fld dword ptr [esi + 0x10] //004be919
        mov dword ptr [esp + 0x13c], eax //004be91c
        mov edx, dword ptr [esi + 0x14] //004be923
        mov dword ptr [esp + 0x140], edx //004be926
        mov ebp, dword ptr [esi + 0x18] //004be92d
        mov dword ptr [esp + 0x144], ebp //004be930
        mov edi, dword ptr [esi + 0x1c] //004be937
        mov dword ptr [esp + 0x148], edi //004be93a
        fld dword ptr [raceFactor_0_0f] //004be941
        fstp dword ptr [esp + 0x54] //004be947
        jmp L_004bd3a4 //004be94b
L_004be950:
        add edx, edx //004be950
        add edx, edx //004be952
        add edx, edx //004be954
        mov edi, dword ptr [eax] //004be956
        mov eax, dword ptr [edi + edx*8 + 0x10] //004be958
        fld dword ptr [edi + edx*8 + 0x10] //004be95c
        fstp qword ptr [esp + 0x4c] //004be960
        mov dword ptr [esp + 0x188], eax //004be964
        mov ebp, dword ptr [edi + edx*8 + 0x14] //004be96b
        fld dword ptr [edi + edx*8 + 0x14] //004be96f
        fstp qword ptr [esp + 0x5c] //004be973
        mov dword ptr [esp + 0x18c], ebp //004be977
        mov esi, dword ptr [edi + edx*8 + 0x18] //004be97e
        fld dword ptr [edi + edx*8 + 0x18] //004be982
        fstp qword ptr [esp + 0x3c] //004be986
        mov dword ptr [esp + 0x190], esi //004be98a
        fld dword ptr [edi + edx*8 + 0x1c] //004be991
        fstp qword ptr [esp + 0x44] //004be995
        fld dword ptr [raceFactor_1_0f] //004be999
        fld dword ptr [raceFactor_0_0f] //004be99f
        fstp dword ptr [esp + 0x54] //004be9a5
        fld dword ptr [raceFactor_2_0f] //004be9a9
        jmp L_004be0c7 //004be9af
L_004be9b4:
        mov esi, dword ptr [eax] //004be9b4
        mov eax, dword ptr [esi + 0x10] //004be9b6
        fld dword ptr [esi + 0x10] //004be9b9
        fstp qword ptr [esp + 0x4c] //004be9bc
        mov dword ptr [esp + 0x188], eax //004be9c0
        mov edx, dword ptr [esi + 0x14] //004be9c7
        fld dword ptr [esi + 0x14] //004be9ca
        fstp qword ptr [esp + 0x5c] //004be9cd
        mov dword ptr [esp + 0x18c], edx //004be9d1
        mov ebp, dword ptr [esi + 0x18] //004be9d8
        fld dword ptr [esi + 0x18] //004be9db
        fstp qword ptr [esp + 0x3c] //004be9de
        mov dword ptr [esp + 0x190], ebp //004be9e2
        fld dword ptr [esi + 0x1c] //004be9e9
        fstp qword ptr [esp + 0x44] //004be9ec
        fld dword ptr [raceFactor_1_0f] //004be9f0
        fld dword ptr [raceFactor_0_0f] //004be9f6
        fstp dword ptr [esp + 0x54] //004be9fc
        fld dword ptr [raceFactor_2_0f] //004bea00
        jmp L_004be0c7 //004bea06
L_004bea0b:
        mov ebp, dword ptr [esi] //004bea0b
        mov eax, dword ptr [ebp] //004bea0d
        mov dword ptr [esp + 0x14c], eax //004bea10
        mov edx, dword ptr [ebp + 4] //004bea17
        mov dword ptr [esp + 0x150], edx //004bea1a
        mov esi, dword ptr [ebp + 8] //004bea21
        mov dword ptr [esp + 0x154], esi //004bea24
        jmp L_004bc5e2 //004bea2b
L_004bea30:
        add esp, 0x1b8 //004bea30
        pop ebx //004bea36
        pop ebp //004bea37
        pop esi //004bea38
        pop edi //004bea39
        ret //004bea3a
    }
}


extern "C" __declspec(naked) void raceMethod_004beba0() {
    __asm {
        push edi //004beba0
        push esi //004beba1
        push ebp //004beba2
        push ebx //004beba3
        sub esp, 0x29c //004beba4
        mov ebx, ecx //004bebaa
        mov ecx, dword ptr [ebx + 0x28] //004bebac
        test ecx, ecx //004bebaf
        je L_004c11f1 //004bebb1
        fld dword ptr [ebx + 0x110] //004bebb7
        mov edx, dword ptr [ebx + 0x114] //004bebbd
        fadd dword ptr [esp + 0x2b0] //004bebc3
        fld dword ptr [ebx + 0x114] //004bebca
        fcom st(1) //004bebd0
        fnstsw ax //004bebd2
        sahf //004bebd4
        ja L_004bec0c //004bebd5
        movzx eax, byte ptr [ebx + 0x120] //004bebd7
        test eax, eax //004bebde
        jne L_004bebee //004bebe0
        fstp st //004bebe2
        fstp st //004bebe4
        mov dword ptr [ebx + 0x110], edx //004bebe6
        jmp L_004bec14 //004bebec
L_004bebee:
        fcom st(1) //004bebee
        fnstsw ax //004bebf0
        sahf //004bebf2
        ja L_004c10c0 //004bebf3
L_004bebf9:
        fsub st(1), st //004bebf9
        fcom st(1) //004bebfb
        fnstsw ax //004bebfd
        sahf //004bebff
        jbe L_004bebf9 //004bec00
        fstp st //004bec02
        fstp dword ptr [ebx + 0x110] //004bec04
        jmp L_004bec14 //004bec0a
L_004bec0c:
        fstp st //004bec0c
        fstp dword ptr [ebx + 0x110] //004bec0e
L_004bec14:
        mov edx, dword ptr [ecx] //004bec14
        lea eax, [esp + 0xe0] //004bec16
        push eax //004bec1d
        call dword ptr [edx + 4] //004bec1e
        mov edx, dword ptr [ebx + 0x140] //004bec21
        mov ecx, dword ptr [edx + 8] //004bec27
        fld dword ptr [ebx + 0x110] //004bec2a
        fdiv dword ptr [ebx + 0x114] //004bec30
        fld dword ptr [ebx + 0x118] //004bec36
        fmul st, st(1) //004bec3c
        fnstcw word ptr [esp + 4] //004bec3e
        movzx eax, word ptr [esp + 4] //004bec42
        or eax, 0xc00 //004bec47
        mov dword ptr [esp + 0xc], eax //004bec4c
        fldcw word ptr [esp + 0xc] //004bec50
        fistp dword ptr [esp + 0x14] //004bec54
        fldcw word ptr [esp + 4] //004bec58
        mov edi, dword ptr [esp + 0x14] //004bec5c
        cmp ecx, 1 //004bec60
        je L_004c11cc //004bec63
        mov esi, dword ptr [edx + 4] //004bec69
        cmp edi, dword ptr [esi] //004bec6c
        jle L_004bed7b //004bec6e
        cmp edi, dword ptr [esi + ecx*4 - 4] //004bec74
        jge L_004bed4d //004bec78
        xor ebp, ebp //004bec7e
        lea eax, [ecx - 1] //004bec80
        dec ecx //004bec83
        cmp ecx, 1 //004bec84
        jle L_004becb9 //004bec87
        mov dword ptr [esp + 0x24], ebx //004bec89
L_004bec8d:
        lea ecx, [eax + ebp] //004bec8d
        mov ebx, ecx //004bec90
        shr ebx, 0x1f //004bec92
        add ecx, ebx //004bec95
        sar ecx, 1 //004bec97
        mov ebx, dword ptr [esi + ecx*4] //004bec99
        cmp ebx, edi //004bec9c
        je L_004c10cd //004bec9e
        jge L_004becaa //004beca4
        mov ebp, ecx //004beca6
        jmp L_004becac //004beca8
L_004becaa:
        mov eax, ecx //004becaa
L_004becac:
        mov ecx, eax //004becac
        sub ecx, ebp //004becae
        cmp ecx, 1 //004becb0
        jg L_004bec8d //004becb3
        mov ebx, dword ptr [esp + 0x24] //004becb5
L_004becb9:
        lea ecx, [ebp + ebp] //004becb9
        add ecx, ecx //004becbd
        sub ecx, ebp //004becbf
        add ecx, ecx //004becc1
        mov edx, dword ptr [edx] //004becc3
        mov ebp, dword ptr [esi + ebp*4] //004becc5
        fld dword ptr [edx + ecx*8 + 0x24] //004becc8
        sub edi, ebp //004beccc
        mov eax, dword ptr [esi + eax*4] //004becce
        fld dword ptr [edx + ecx*8 + 0x28] //004becd1
        sub eax, ebp //004becd5
        fld dword ptr [edx + ecx*8 + 0x2c] //004becd7
        mov dword ptr [esp + 0x1c], edi //004becdb
        fild dword ptr [esp + 0x1c] //004becdf
        mov dword ptr [esp + 0x1c], eax //004bece3
        fild dword ptr [esp + 0x1c] //004bece7
        fdivp st(1), st //004beceb
        fmul st(3), st //004beced
        fmul st(2), st //004becef
        fmul st(1), st //004becf1
        fxch st(3) //004becf3
        fadd dword ptr [edx + ecx*8 + 0x18] //004becf5
        fmul st, st(3) //004becf9
        fxch st(2) //004becfb
        fadd dword ptr [edx + ecx*8 + 0x1c] //004becfd
        fmul st, st(3) //004bed01
        fxch st(1) //004bed03
        fadd dword ptr [edx + ecx*8 + 0x20] //004bed05
        fmul st, st(3) //004bed09
        fxch st(2) //004bed0b
        fadd dword ptr [edx + ecx*8 + 0xc] //004bed0d
        fmul st, st(3) //004bed11
        fxch st(1) //004bed13
        fadd dword ptr [edx + ecx*8 + 0x10] //004bed15
        fmul st, st(3) //004bed19
        fxch st(2) //004bed1b
        fadd dword ptr [edx + ecx*8 + 0x14] //004bed1d
        fmulp st(3), st //004bed21
        fadd dword ptr [edx + ecx*8] //004bed23
        fxch st(1) //004bed26
        fadd dword ptr [edx + ecx*8 + 4] //004bed28
        fxch st(2) //004bed2c
        fadd dword ptr [edx + ecx*8 + 8] //004bed2e
        fxch st(1) //004bed32
        fstp dword ptr [esp + 0x200] //004bed34
        fxch st(1) //004bed3b
        fstp dword ptr [esp + 0x204] //004bed3d
        fstp dword ptr [esp + 0x208] //004bed44
        jmp L_004bed9b //004bed4b
L_004bed4d:
        lea esi, [ecx + ecx] //004bed4d
        add esi, esi //004bed50
        sub esi, ecx //004bed52
        add esi, esi //004bed54
        mov ebp, dword ptr [edx] //004bed56
        mov edx, dword ptr [ebp + esi*8 - 0x30] //004bed58
        mov dword ptr [esp + 0x200], edx //004bed5c
        mov eax, dword ptr [ebp + esi*8 - 0x2c] //004bed63
        mov dword ptr [esp + 0x204], eax //004bed67
        mov edi, dword ptr [ebp + esi*8 - 0x28] //004bed6e
        mov dword ptr [esp + 0x208], edi //004bed72
        jmp L_004bed9b //004bed79
L_004bed7b:
        mov ebp, dword ptr [edx] //004bed7b
        mov eax, dword ptr [ebp] //004bed7d
        mov dword ptr [esp + 0x200], eax //004bed80
        mov edx, dword ptr [ebp + 4] //004bed87
        mov dword ptr [esp + 0x204], edx //004bed8a
        mov esi, dword ptr [ebp + 8] //004bed91
        mov dword ptr [esp + 0x208], esi //004bed94
L_004bed9b:
        mov edx, dword ptr [ebx + 0x144] //004bed9b
        mov ecx, dword ptr [edx + 8] //004beda1
        fld dword ptr [ebx + 0x11c] //004beda4
        fmulp st(1), st //004bedaa
        fnstcw word ptr [esp + 4] //004bedac
        movzx eax, word ptr [esp + 4] //004bedb0
        or eax, 0xc00 //004bedb5
        mov dword ptr [esp + 0xc], eax //004bedba
        fldcw word ptr [esp + 0xc] //004bedbe
        fistp dword ptr [esp + 0x14] //004bedc2
        fldcw word ptr [esp + 4] //004bedc6
        mov edi, dword ptr [esp + 0x14] //004bedca
        cmp ecx, 1 //004bedce
        je L_004c1182 //004bedd1
        mov esi, dword ptr [edx + 4] //004bedd7
        cmp edi, dword ptr [esi] //004bedda
        jle L_004bfaf1 //004beddc
        cmp edi, dword ptr [esi + ecx*4 - 4] //004bede2
        jge L_004bfa9d //004bede6
        xor ebp, ebp //004bedec
        lea eax, [ecx - 1] //004bedee
        dec ecx //004bedf1
        cmp ecx, 1 //004bedf2
        jle L_004bee27 //004bedf5
        mov dword ptr [esp + 0x24], ebx //004bedf7
L_004bedfb:
        lea ecx, [eax + ebp] //004bedfb
        mov ebx, ecx //004bedfe
        shr ebx, 0x1f //004bee00
        add ecx, ebx //004bee03
        sar ecx, 1 //004bee05
        mov ebx, dword ptr [esi + ecx*4] //004bee07
        cmp ebx, edi //004bee0a
        je L_004c1102 //004bee0c
        jge L_004bee18 //004bee12
        mov ebp, ecx //004bee14
        jmp L_004bee1a //004bee16
L_004bee18:
        mov eax, ecx //004bee18
L_004bee1a:
        mov ecx, eax //004bee1a
        sub ecx, ebp //004bee1c
        cmp ecx, 1 //004bee1e
        jg L_004bedfb //004bee21
        mov ebx, dword ptr [esp + 0x24] //004bee23
L_004bee27:
        mov dword ptr [esp + 0x24], ebx //004bee27
        mov ecx, dword ptr [edx] //004bee2b
        lea edx, [ebp + ebp] //004bee2d
        add edx, edx //004bee31
        add edx, edx //004bee33
        lea ebx, [eax + eax] //004bee35
        fld dword ptr [ecx + edx*8 + 0x10] //004bee38
        add ebx, ebx //004bee3c
        add ebx, ebx //004bee3e
        fst qword ptr [esp + 0x74] //004bee40
        mov ebp, dword ptr [esi + ebp*4] //004bee44
        sub edi, ebp //004bee47
        fld dword ptr [ecx + edx*8 + 0x14] //004bee49
        mov esi, dword ptr [esi + eax*4] //004bee4d
        sub esi, ebp //004bee50
        fst dword ptr [esp + 0x88] //004bee52
        fld dword ptr [ecx + edx*8 + 0x18] //004bee59
        fst qword ptr [esp + 0x54] //004bee5d
        fld dword ptr [ecx + edx*8 + 0x1c] //004bee61
        fstp qword ptr [esp + 0x64] //004bee65
        fld dword ptr [ecx + edx*8 + 0x30] //004bee69
        fstp dword ptr [esp + 0x6c] //004bee6d
        fld dword ptr [ecx + edx*8 + 0x34] //004bee71
        fstp dword ptr [esp + 0x7c] //004bee75
        fld dword ptr [ecx + edx*8 + 0x38] //004bee79
        fstp dword ptr [esp + 0x80] //004bee7d
        fld dword ptr [ecx + edx*8 + 0x3c] //004bee84
        fstp dword ptr [esp + 0x28] //004bee88
        fld dword ptr [ecx + ebx*8 + 0x10] //004bee8c
        fst dword ptr [esp + 0x44] //004bee90
        fmulp st(3), st //004bee94
        fld dword ptr [ecx + ebx*8 + 0x14] //004bee96
        fmul st(2), st //004bee9a
        fxch st(2) //004bee9c
        faddp st(3), st //004bee9e
        fxch st(1) //004beea0
        fstp dword ptr [esp + 0x40] //004beea2
        fld dword ptr [ecx + ebx*8 + 0x18] //004beea6
        fst dword ptr [esp + 0x38] //004beeaa
        fmulp st(1), st //004beeae
        faddp st(1), st //004beeb0
        fld dword ptr [ecx + ebx*8 + 0x1c] //004beeb2
        mov ebx, dword ptr [esp + 0x24] //004beeb6
        fstp dword ptr [esp + 0x48] //004beeba
        mov dword ptr [esp + 0x1c], edi //004beebe
        fild dword ptr [esp + 0x1c] //004beec2
        mov dword ptr [esp + 0x1c], esi //004beec6
        fild dword ptr [esp + 0x1c] //004beeca
        fdivp st(1), st //004beece
        fstp dword ptr [esp + 0x2c] //004beed0
        fld dword ptr [ecx + edx*8 + 0x1c] //004beed4
        fmul dword ptr [esp + 0x48] //004beed8
        faddp st(1), st //004beedc
        fcom dword ptr [raceFactor_0_0f] //004beede
        fnstsw ax //004beee4
        sahf //004beee6
        fld dword ptr [ecx + edx*8 + 0x2c] //004beee7
        fld dword ptr [ecx + edx*8 + 0x28] //004beeeb
        fld dword ptr [ecx + edx*8 + 0x24] //004beeef
        fld dword ptr [ecx + edx*8 + 0x20] //004beef3
        jb L_004bf140 //004beef7
        fld dword ptr [raceFactor_0_5f] //004beefd
        fst dword ptr [esp + 0x4c] //004bef03
        fld dword ptr [raceFactor_1_0f] //004bef07
        fstp dword ptr [esp + 0x34] //004bef0d
        fld dword ptr [raceFactor_neg0_8227969f] //004bef11
        fstp dword ptr [esp + 0x84] //004bef17
        fld dword ptr [raceFactor_0_5854922f] //004bef1e
        fstp dword ptr [esp + 0x30] //004bef24
        fld dword ptr [raceFactor_neg3_0f] //004bef28
        fstp dword ptr [esp + 0x3c] //004bef2e
        fld dword ptr [esp + 0x2c] //004bef32
        fcompp //004bef36
        fnstsw ax //004bef38
        sahf //004bef3a
        ja L_004bef8a //004bef3b
        fxch st(3) //004bef3d
        fstp dword ptr [esp + 0xcc] //004bef3f
        fxch st(3) //004bef46
        fmul dword ptr [esp + 0x84] //004bef48
        fld dword ptr [esp + 0x34] //004bef4f
        fadd st(1), st //004bef53
        fxch st(1) //004bef55
        fmul st, st //004bef57
        fmul dword ptr [esp + 0x30] //004bef59
        fld dword ptr [esp + 0x2c] //004bef5d
        fld st //004bef61
        fmul st, st(2) //004bef63
        fld dword ptr [esp + 0x3c] //004bef65
        fadd st, st(2) //004bef69
        fadd st, st(2) //004bef6b
        fmulp st(1), st //004bef6d
        fadd st, st(3) //004bef6f
        faddp st(2), st //004bef71
        fmul st(1), st //004bef73
        fsubp st(2), st //004bef75
        fstp dword ptr [esp + 0x5c] //004bef77
        fld dword ptr [esp + 0xcc] //004bef7b
        fxch st(1) //004bef82
        fxch st(4) //004bef84
        fxch st(1) //004bef86
        jmp L_004befcf //004bef88
L_004bef8a:
        fxch st(3) //004bef8a
        fstp dword ptr [esp + 0xcc] //004bef8c
        fld dword ptr [esp + 0x34] //004bef93
        fld st //004bef97
        fsub dword ptr [esp + 0x2c] //004bef99
        fxch st(5) //004bef9d
        fmul dword ptr [esp + 0x84] //004bef9f
        fadd st, st(1) //004befa6
        fmul st, st //004befa8
        fmul dword ptr [esp + 0x30] //004befaa
        fld st(5) //004befae
        fmul st, st(1) //004befb0
        fld dword ptr [esp + 0x3c] //004befb2
        fadd st, st(7) //004befb6
        fadd st, st(7) //004befb8
        fmulp st(1), st //004befba
        fadd st, st(2) //004befbc
        faddp st(1), st //004befbe
        fmul st, st(5) //004befc0
        fsubp st(1), st //004befc2
        fstp dword ptr [esp + 0x5c] //004befc4
        fld dword ptr [esp + 0xcc] //004befc8
L_004befcf:
        fxch st(2) //004befcf
        fstp dword ptr [esp + 0xc8] //004befd1
        fxch st(1) //004befd8
        fstp dword ptr [esp + 0xcc] //004befda
        fxch st(2) //004befe1
        fstp dword ptr [esp + 0xc4] //004befe3
        fld qword ptr [esp + 0x74] //004befea
        fld dword ptr [esp + 0x44] //004befee
        fsub st, st(1) //004beff2
        fld dword ptr [esp + 0x5c] //004beff4
        fmul st(1), st //004beff8
        fxch st(1) //004beffa
        faddp st(2), st //004beffc
        fxch st(1) //004beffe
        fst qword ptr [esp + 0x74] //004bf000
        fmul st, st //004bf004
        fld dword ptr [esp + 0x40] //004bf006
        fld dword ptr [esp + 0x88] //004bf00a
        fsub st(1), st //004bf011
        fxch st(1) //004bf013
        fmul st, st(3) //004bf015
        faddp st(1), st //004bf017
        fst dword ptr [esp + 0x88] //004bf019
        fmul st, st //004bf020
        fld dword ptr [esp + 0x38] //004bf022
        fxch st(1) //004bf026
        faddp st(2), st //004bf028
        fld qword ptr [esp + 0x54] //004bf02a
        fsub st(1), st //004bf02e
        fxch st(1) //004bf030
        fmul st, st(3) //004bf032
        faddp st(1), st //004bf034
        fst qword ptr [esp + 0x54] //004bf036
        fld dword ptr [esp + 0x48] //004bf03a
        fxch st(1) //004bf03e
        fmul st, st //004bf040
        fld qword ptr [esp + 0x64] //004bf042
        fsub st(2), st //004bf046
        fxch st(2) //004bf048
        fmulp st(4), st //004bf04a
        fxch st(3) //004bf04c
        faddp st(1), st //004bf04e
        fxch st(2) //004bf050
        faddp st(1), st //004bf052
        fxch st(1) //004bf054
        fst qword ptr [esp + 0x64] //004bf056
        fmul st, st //004bf05a
        faddp st(1), st //004bf05c
        fst dword ptr [esp + 0x44] //004bf05e
        fld dword ptr [raceFactor_1_0214351f] //004bf062
        fst dword ptr [esp + 0x38] //004bf068
        fld dword ptr [raceFactor_neg0_959066f] //004bf06c
        fst dword ptr [esp + 0x40] //004bf072
        fadd st, st(2) //004bf076
        fld dword ptr [raceFactor_neg0_5325156f] //004bf078
        fmul st(1), st //004bf07e
        fxch st(2) //004bf080
        faddp st(1), st //004bf082
        fxch st(1) //004bf084
        fstp dword ptr [esp + 0x48] //004bf086
        fld qword ptr [raceFactor_0_91521198] //004bf08a
        fst qword ptr [esp + 0x5c] //004bf090
        fcomp st(2) //004bf094
        fxch st(1) //004bf096
        fstp st //004bf098
        fnstsw ax //004bf09a
        sahf //004bf09c
        fld dword ptr [esp + 0xc4] //004bf09d
        fld dword ptr [esp + 0xcc] //004bf0a4
        fld dword ptr [esp + 0xc8] //004bf0ab
        jb L_004bf0ef //004bf0b2
        fld st(3) //004bf0b4
        fmul st, st //004bf0b6
        fld dword ptr [esp + 0x44] //004bf0b8
        fmul st(1), st //004bf0bc
        fxch st(1) //004bf0be
        fadd dword ptr [esp + 0x40] //004bf0c0
        fmul dword ptr [esp + 0x48] //004bf0c4
        fadd dword ptr [esp + 0x38] //004bf0c8
        fmulp st(5), st //004bf0cc
        fcomp qword ptr [raceFactor_0_6521197] //004bf0ce
        fnstsw ax //004bf0d4
        sahf //004bf0d6
        ja L_004bf0ef //004bf0d7
        fld st(3) //004bf0d9
        fmul st, st //004bf0db
        fmul dword ptr [esp + 0x44] //004bf0dd
        fadd dword ptr [esp + 0x40] //004bf0e1
        fmul dword ptr [esp + 0x48] //004bf0e5
        fadd dword ptr [esp + 0x38] //004bf0e9
        fmulp st(4), st //004bf0ed
L_004bf0ef:
        fld qword ptr [esp + 0x74] //004bf0ef
        fmul st, st(4) //004bf0f3
        fst qword ptr [esp + 0x74] //004bf0f5
        fstp dword ptr [esp + 0x21c] //004bf0f9
        fld dword ptr [esp + 0x88] //004bf100
        fmul st, st(4) //004bf107
        fst dword ptr [esp + 0x88] //004bf109
        fstp dword ptr [esp + 0x220] //004bf110
        fld qword ptr [esp + 0x54] //004bf117
        fmul st, st(4) //004bf11b
        fst qword ptr [esp + 0x54] //004bf11d
        fstp dword ptr [esp + 0x224] //004bf121
        fld qword ptr [esp + 0x64] //004bf128
        fmulp st(4), st //004bf12c
        fxch st(3) //004bf12e
        fst qword ptr [esp + 0x64] //004bf130
        fstp dword ptr [esp + 0x228] //004bf134
        jmp L_004bf3ac //004bf13b
L_004bf140:
        fld dword ptr [esp + 0x44] //004bf140
        fchs //004bf144
        fxch st(5) //004bf146
        fchs //004bf148
        fxch st(5) //004bf14a
        fstp dword ptr [esp + 0x44] //004bf14c
        fld dword ptr [esp + 0x40] //004bf150
        fchs //004bf154
        fstp dword ptr [esp + 0x40] //004bf156
        fld dword ptr [esp + 0x38] //004bf15a
        fchs //004bf15e
        fstp dword ptr [esp + 0x38] //004bf160
        fld dword ptr [esp + 0x48] //004bf164
        fchs //004bf168
        fstp dword ptr [esp + 0x48] //004bf16a
        fld dword ptr [raceFactor_0_5f] //004bf16e
        fst dword ptr [esp + 0x4c] //004bf174
        fld dword ptr [raceFactor_1_0f] //004bf178
        fstp dword ptr [esp + 0x34] //004bf17e
        fld dword ptr [raceFactor_neg0_8227969f] //004bf182
        fstp dword ptr [esp + 0x84] //004bf188
        fld dword ptr [raceFactor_0_5854922f] //004bf18f
        fstp dword ptr [esp + 0x30] //004bf195
        fld dword ptr [raceFactor_neg3_0f] //004bf199
        fstp dword ptr [esp + 0x3c] //004bf19f
        fld dword ptr [esp + 0x2c] //004bf1a3
        fcompp //004bf1a7
        fnstsw ax //004bf1a9
        sahf //004bf1ab
        ja L_004bf1fb //004bf1ac
        fxch st(3) //004bf1ae
        fstp dword ptr [esp + 0xcc] //004bf1b0
        fxch st(3) //004bf1b7
        fmul dword ptr [esp + 0x84] //004bf1b9
        fld dword ptr [esp + 0x34] //004bf1c0
        fadd st(1), st //004bf1c4
        fxch st(1) //004bf1c6
        fmul st, st //004bf1c8
        fmul dword ptr [esp + 0x30] //004bf1ca
        fld dword ptr [esp + 0x2c] //004bf1ce
        fld st //004bf1d2
        fmul st, st(2) //004bf1d4
        fld dword ptr [esp + 0x3c] //004bf1d6
        fadd st, st(2) //004bf1da
        fadd st, st(2) //004bf1dc
        fmulp st(1), st //004bf1de
        fadd st, st(3) //004bf1e0
        faddp st(2), st //004bf1e2
        fmul st(1), st //004bf1e4
        fsubp st(2), st //004bf1e6
        fstp dword ptr [esp + 0x5c] //004bf1e8
        fld dword ptr [esp + 0xcc] //004bf1ec
        fxch st(1) //004bf1f3
        fxch st(4) //004bf1f5
        fxch st(1) //004bf1f7
        jmp L_004bf240 //004bf1f9
L_004bf1fb:
        fxch st(3) //004bf1fb
        fstp dword ptr [esp + 0xcc] //004bf1fd
        fld dword ptr [esp + 0x34] //004bf204
        fld st //004bf208
        fsub dword ptr [esp + 0x2c] //004bf20a
        fxch st(5) //004bf20e
        fmul dword ptr [esp + 0x84] //004bf210
        fadd st, st(1) //004bf217
        fmul st, st //004bf219
        fmul dword ptr [esp + 0x30] //004bf21b
        fld st(5) //004bf21f
        fmul st, st(1) //004bf221
        fld dword ptr [esp + 0x3c] //004bf223
        fadd st, st(7) //004bf227
        fadd st, st(7) //004bf229
        fmulp st(1), st //004bf22b
        fadd st, st(2) //004bf22d
        faddp st(1), st //004bf22f
        fmul st, st(5) //004bf231
        fsubp st(1), st //004bf233
        fstp dword ptr [esp + 0x5c] //004bf235
        fld dword ptr [esp + 0xcc] //004bf239
L_004bf240:
        fxch st(2) //004bf240
        fstp dword ptr [esp + 0xc8] //004bf242
        fxch st(1) //004bf249
        fstp dword ptr [esp + 0xcc] //004bf24b
        fxch st(2) //004bf252
        fstp dword ptr [esp + 0xc4] //004bf254
        fld qword ptr [esp + 0x74] //004bf25b
        fld dword ptr [esp + 0x44] //004bf25f
        fsub st, st(1) //004bf263
        fld dword ptr [esp + 0x5c] //004bf265
        fmul st(1), st //004bf269
        fxch st(1) //004bf26b
        faddp st(2), st //004bf26d
        fxch st(1) //004bf26f
        fst qword ptr [esp + 0x74] //004bf271
        fmul st, st //004bf275
        fld dword ptr [esp + 0x40] //004bf277
        fld dword ptr [esp + 0x88] //004bf27b
        fsub st(1), st //004bf282
        fxch st(1) //004bf284
        fmul st, st(3) //004bf286
        faddp st(1), st //004bf288
        fst dword ptr [esp + 0x88] //004bf28a
        fmul st, st //004bf291
        fld dword ptr [esp + 0x38] //004bf293
        fxch st(1) //004bf297
        faddp st(2), st //004bf299
        fld qword ptr [esp + 0x54] //004bf29b
        fsub st(1), st //004bf29f
        fxch st(1) //004bf2a1
        fmul st, st(3) //004bf2a3
        faddp st(1), st //004bf2a5
        fst qword ptr [esp + 0x54] //004bf2a7
        fld dword ptr [esp + 0x48] //004bf2ab
        fxch st(1) //004bf2af
        fmul st, st //004bf2b1
        fld qword ptr [esp + 0x64] //004bf2b3
        fsub st(2), st //004bf2b7
        fxch st(2) //004bf2b9
        fmulp st(4), st //004bf2bb
        fxch st(3) //004bf2bd
        faddp st(1), st //004bf2bf
        fxch st(2) //004bf2c1
        faddp st(1), st //004bf2c3
        fxch st(1) //004bf2c5
        fst qword ptr [esp + 0x64] //004bf2c7
        fmul st, st //004bf2cb
        faddp st(1), st //004bf2cd
        fst dword ptr [esp + 0x44] //004bf2cf
        fld dword ptr [raceFactor_1_0214351f] //004bf2d3
        fst dword ptr [esp + 0x38] //004bf2d9
        fld dword ptr [raceFactor_neg0_959066f] //004bf2dd
        fst dword ptr [esp + 0x40] //004bf2e3
        fadd st, st(2) //004bf2e7
        fld dword ptr [raceFactor_neg0_5325156f] //004bf2e9
        fmul st(1), st //004bf2ef
        fxch st(2) //004bf2f1
        faddp st(1), st //004bf2f3
        fxch st(1) //004bf2f5
        fstp dword ptr [esp + 0x48] //004bf2f7
        fld qword ptr [raceFactor_0_91521198] //004bf2fb
        fst qword ptr [esp + 0x5c] //004bf301
        fcomp st(2) //004bf305
        fxch st(1) //004bf307
        fstp st //004bf309
        fnstsw ax //004bf30b
        sahf //004bf30d
        fld dword ptr [esp + 0xc4] //004bf30e
        fld dword ptr [esp + 0xcc] //004bf315
        fld dword ptr [esp + 0xc8] //004bf31c
        jb L_004bf360 //004bf323
        fld st(3) //004bf325
        fmul st, st //004bf327
        fld dword ptr [esp + 0x44] //004bf329
        fmul st(1), st //004bf32d
        fxch st(1) //004bf32f
        fadd dword ptr [esp + 0x40] //004bf331
        fmul dword ptr [esp + 0x48] //004bf335
        fadd dword ptr [esp + 0x38] //004bf339
        fmulp st(5), st //004bf33d
        fcomp qword ptr [raceFactor_0_6521197] //004bf33f
        fnstsw ax //004bf345
        sahf //004bf347
        ja L_004bf360 //004bf348
        fld st(3) //004bf34a
        fmul st, st //004bf34c
        fmul dword ptr [esp + 0x44] //004bf34e
        fadd dword ptr [esp + 0x40] //004bf352
        fmul dword ptr [esp + 0x48] //004bf356
        fadd dword ptr [esp + 0x38] //004bf35a
        fmulp st(4), st //004bf35e
L_004bf360:
        fld qword ptr [esp + 0x74] //004bf360
        fmul st, st(4) //004bf364
        fst qword ptr [esp + 0x74] //004bf366
        fstp dword ptr [esp + 0x21c] //004bf36a
        fld dword ptr [esp + 0x88] //004bf371
        fmul st, st(4) //004bf378
        fst dword ptr [esp + 0x88] //004bf37a
        fstp dword ptr [esp + 0x220] //004bf381
        fld qword ptr [esp + 0x54] //004bf388
        fmul st, st(4) //004bf38c
        fst qword ptr [esp + 0x54] //004bf38e
        fstp dword ptr [esp + 0x224] //004bf392
        fld qword ptr [esp + 0x64] //004bf399
        fmulp st(4), st //004bf39d
        fxch st(3) //004bf39f
        fst qword ptr [esp + 0x64] //004bf3a1
        fstp dword ptr [esp + 0x228] //004bf3a5
L_004bf3ac:
        fld st(3) //004bf3ac
        fld st(5) //004bf3ae
        fld st(4) //004bf3b0
        fxch st(2) //004bf3b2
        fmul dword ptr [esp + 0x6c] //004bf3b4
        fxch st(1) //004bf3b8
        fmul dword ptr [esp + 0x7c] //004bf3ba
        faddp st(1), st //004bf3be
        fld st(2) //004bf3c0
        fxch st(2) //004bf3c2
        fmul dword ptr [esp + 0x80] //004bf3c4
        faddp st(1), st //004bf3cb
        fxch st(1) //004bf3cd
        fmul dword ptr [esp + 0x28] //004bf3cf
        faddp st(1), st //004bf3d3
        fcom dword ptr [raceFactor_0_0f] //004bf3d5
        fnstsw ax //004bf3db
        sahf //004bf3dd
        jb L_004bf552 //004bf3de
        fmul dword ptr [esp + 0x84] //004bf3e4
        fld dword ptr [esp + 0x2c] //004bf3eb
        fcomp dword ptr [esp + 0x4c] //004bf3ef
        fnstsw ax //004bf3f3
        sahf //004bf3f5
        ja L_004bf446 //004bf3f6
        fxch st(1) //004bf3f8
        fstp dword ptr [esp + 0xcc] //004bf3fa
        fxch st(1) //004bf401
        fstp dword ptr [esp + 0xc4] //004bf403
        fld dword ptr [esp + 0x34] //004bf40a
        fadd st(1), st //004bf40e
        fxch st(1) //004bf410
        fmul st, st //004bf412
        fmul dword ptr [esp + 0x30] //004bf414
        fld dword ptr [esp + 0x2c] //004bf418
        fld st //004bf41c
        fmul st, st(2) //004bf41e
        fld dword ptr [esp + 0x3c] //004bf420
        fadd st, st(2) //004bf424
        fadd st, st(2) //004bf426
        fmulp st(1), st //004bf428
        faddp st(3), st //004bf42a
        fxch st(1) //004bf42c
        faddp st(2), st //004bf42e
        fmulp st(1), st //004bf430
        fstp dword ptr [esp + 0x44] //004bf432
        fld dword ptr [esp + 0xc4] //004bf436
        fld dword ptr [esp + 0xcc] //004bf43d
        jmp L_004bf480 //004bf444
L_004bf446:
        fxch st(1) //004bf446
        fstp dword ptr [esp + 0xcc] //004bf448
        fld st(1) //004bf44f
        fld dword ptr [esp + 0x34] //004bf451
        fadd st(2), st //004bf455
        fxch st(2) //004bf457
        fmul st, st //004bf459
        fmul dword ptr [esp + 0x30] //004bf45b
        fmul st(1), st //004bf45f
        fld dword ptr [esp + 0x3c] //004bf461
        fadd st, st(4) //004bf465
        fadd st, st(4) //004bf467
        fmulp st(2), st //004bf469
        fxch st(1) //004bf46b
        fadd st, st(2) //004bf46d
        faddp st(1), st //004bf46f
        fmul st, st(2) //004bf471
        fsubp st(1), st //004bf473
        fstp dword ptr [esp + 0x44] //004bf475
        fld dword ptr [esp + 0xcc] //004bf479
L_004bf480:
        fld dword ptr [esp + 0x6c] //004bf480
        fsub st, st(4) //004bf484
        fld dword ptr [esp + 0x44] //004bf486
        fmul st(1), st //004bf48a
        fxch st(1) //004bf48c
        faddp st(5), st //004bf48e
        fld dword ptr [esp + 0x7c] //004bf490
        fsub st, st(6) //004bf494
        fmul st, st(1) //004bf496
        faddp st(6), st //004bf498
        fld dword ptr [esp + 0x80] //004bf49a
        fsub st, st(4) //004bf4a1
        fmul st, st(1) //004bf4a3
        faddp st(4), st //004bf4a5
        fld dword ptr [esp + 0x28] //004bf4a7
        fsub st, st(2) //004bf4ab
        fmulp st(1), st //004bf4ad
        faddp st(1), st //004bf4af
        fld st(3) //004bf4b1
        fmul st, st //004bf4b3
        fld st(5) //004bf4b5
        fmul st, st //004bf4b7
        faddp st(1), st //004bf4b9
        fld st(3) //004bf4bb
        fmul st, st //004bf4bd
        faddp st(1), st //004bf4bf
        fld st(1) //004bf4c1
        fmul st, st //004bf4c3
        faddp st(1), st //004bf4c5
        fst dword ptr [esp + 0x44] //004bf4c7
        fld dword ptr [esp + 0x40] //004bf4cb
        fadd st, st(1) //004bf4cf
        fmul dword ptr [esp + 0x48] //004bf4d1
        fadd dword ptr [esp + 0x38] //004bf4d5
        fxch st(1) //004bf4d9
        fcomp qword ptr [esp + 0x5c] //004bf4db
        fnstsw ax //004bf4df
        sahf //004bf4e1
        ja L_004bf51f //004bf4e2
        fld st //004bf4e4
        fmul st, st //004bf4e6
        fld dword ptr [esp + 0x44] //004bf4e8
        fmul st(1), st //004bf4ec
        fxch st(1) //004bf4ee
        fadd dword ptr [esp + 0x40] //004bf4f0
        fmul dword ptr [esp + 0x48] //004bf4f4
        fadd dword ptr [esp + 0x38] //004bf4f8
        fmulp st(2), st //004bf4fc
        fcomp qword ptr [raceFactor_0_6521197] //004bf4fe
        fnstsw ax //004bf504
        sahf //004bf506
        ja L_004bf51f //004bf507
        fld st //004bf509
        fmul st, st //004bf50b
        fmul dword ptr [esp + 0x44] //004bf50d
        fadd dword ptr [esp + 0x40] //004bf511
        fmul dword ptr [esp + 0x48] //004bf515
        fadd dword ptr [esp + 0x38] //004bf519
        fmulp st(1), st //004bf51d
L_004bf51f:
        fmul st(4), st //004bf51f
        fmul st(5), st //004bf521
        fmul st(3), st //004bf523
        fxch st(4) //004bf525
        fst dword ptr [esp + 0x20c] //004bf527
        fxch st(4) //004bf52e
        fmulp st(1), st //004bf530
        fxch st(4) //004bf532
        fst dword ptr [esp + 0x210] //004bf534
        fxch st(2) //004bf53b
        fst dword ptr [esp + 0x214] //004bf53d
        fxch st(4) //004bf544
        fst dword ptr [esp + 0x218] //004bf546
        jmp L_004bf6ef //004bf54d
L_004bf552:
        fld dword ptr [esp + 0x6c] //004bf552
        fchs //004bf556
        fxch st(1) //004bf558
        fchs //004bf55a
        fxch st(1) //004bf55c
        fstp dword ptr [esp + 0x6c] //004bf55e
        fld dword ptr [esp + 0x7c] //004bf562
        fchs //004bf566
        fstp dword ptr [esp + 0x7c] //004bf568
        fld dword ptr [esp + 0x80] //004bf56c
        fchs //004bf573
        fstp dword ptr [esp + 0x80] //004bf575
        fld dword ptr [esp + 0x28] //004bf57c
        fchs //004bf580
        fstp dword ptr [esp + 0x28] //004bf582
        fmul dword ptr [esp + 0x84] //004bf586
        fld dword ptr [esp + 0x2c] //004bf58d
        fcomp dword ptr [esp + 0x4c] //004bf591
        fnstsw ax //004bf595
        sahf //004bf597
        ja L_004bf5e8 //004bf598
        fxch st(1) //004bf59a
        fstp dword ptr [esp + 0xcc] //004bf59c
        fxch st(1) //004bf5a3
        fstp dword ptr [esp + 0xc4] //004bf5a5
        fld dword ptr [esp + 0x34] //004bf5ac
        fadd st(1), st //004bf5b0
        fxch st(1) //004bf5b2
        fmul st, st //004bf5b4
        fmul dword ptr [esp + 0x30] //004bf5b6
        fld dword ptr [esp + 0x2c] //004bf5ba
        fld st //004bf5be
        fmul st, st(2) //004bf5c0
        fld dword ptr [esp + 0x3c] //004bf5c2
        fadd st, st(2) //004bf5c6
        fadd st, st(2) //004bf5c8
        fmulp st(1), st //004bf5ca
        faddp st(3), st //004bf5cc
        fxch st(1) //004bf5ce
        faddp st(2), st //004bf5d0
        fmulp st(1), st //004bf5d2
        fstp dword ptr [esp + 0x44] //004bf5d4
        fld dword ptr [esp + 0xc4] //004bf5d8
        fld dword ptr [esp + 0xcc] //004bf5df
        jmp L_004bf622 //004bf5e6
L_004bf5e8:
        fxch st(1) //004bf5e8
        fstp dword ptr [esp + 0xcc] //004bf5ea
        fld st(1) //004bf5f1
        fld dword ptr [esp + 0x34] //004bf5f3
        fadd st(2), st //004bf5f7
        fxch st(2) //004bf5f9
        fmul st, st //004bf5fb
        fmul dword ptr [esp + 0x30] //004bf5fd
        fmul st(1), st //004bf601
        fld dword ptr [esp + 0x3c] //004bf603
        fadd st, st(4) //004bf607
        fadd st, st(4) //004bf609
        fmulp st(2), st //004bf60b
        fxch st(1) //004bf60d
        fadd st, st(2) //004bf60f
        faddp st(1), st //004bf611
        fmul st, st(2) //004bf613
        fsubp st(1), st //004bf615
        fstp dword ptr [esp + 0x44] //004bf617
        fld dword ptr [esp + 0xcc] //004bf61b
L_004bf622:
        fld dword ptr [esp + 0x6c] //004bf622
        fsub st, st(4) //004bf626
        fld dword ptr [esp + 0x44] //004bf628
        fmul st(1), st //004bf62c
        fxch st(1) //004bf62e
        faddp st(5), st //004bf630
        fld dword ptr [esp + 0x7c] //004bf632
        fsub st, st(6) //004bf636
        fmul st, st(1) //004bf638
        faddp st(6), st //004bf63a
        fld dword ptr [esp + 0x80] //004bf63c
        fsub st, st(4) //004bf643
        fmul st, st(1) //004bf645
        faddp st(4), st //004bf647
        fld dword ptr [esp + 0x28] //004bf649
        fsub st, st(2) //004bf64d
        fmulp st(1), st //004bf64f
        faddp st(1), st //004bf651
        fld st(3) //004bf653
        fmul st, st //004bf655
        fld st(5) //004bf657
        fmul st, st //004bf659
        faddp st(1), st //004bf65b
        fld st(3) //004bf65d
        fmul st, st //004bf65f
        faddp st(1), st //004bf661
        fld st(1) //004bf663
        fmul st, st //004bf665
        faddp st(1), st //004bf667
        fst dword ptr [esp + 0x44] //004bf669
        fld dword ptr [esp + 0x40] //004bf66d
        fadd st, st(1) //004bf671
        fmul dword ptr [esp + 0x48] //004bf673
        fadd dword ptr [esp + 0x38] //004bf677
        fxch st(1) //004bf67b
        fcomp qword ptr [esp + 0x5c] //004bf67d
        fnstsw ax //004bf681
        sahf //004bf683
        ja L_004bf6c1 //004bf684
        fld st //004bf686
        fmul st, st //004bf688
        fld dword ptr [esp + 0x44] //004bf68a
        fmul st(1), st //004bf68e
        fxch st(1) //004bf690
        fadd dword ptr [esp + 0x40] //004bf692
        fmul dword ptr [esp + 0x48] //004bf696
        fadd dword ptr [esp + 0x38] //004bf69a
        fmulp st(2), st //004bf69e
        fcomp qword ptr [raceFactor_0_6521197] //004bf6a0
        fnstsw ax //004bf6a6
        sahf //004bf6a8
        ja L_004bf6c1 //004bf6a9
        fld st //004bf6ab
        fmul st, st //004bf6ad
        fmul dword ptr [esp + 0x44] //004bf6af
        fadd dword ptr [esp + 0x40] //004bf6b3
        fmul dword ptr [esp + 0x48] //004bf6b7
        fadd dword ptr [esp + 0x38] //004bf6bb
        fmulp st(1), st //004bf6bf
L_004bf6c1:
        fmul st(4), st //004bf6c1
        fmul st(5), st //004bf6c3
        fmul st(3), st //004bf6c5
        fxch st(4) //004bf6c7
        fst dword ptr [esp + 0x20c] //004bf6c9
        fxch st(4) //004bf6d0
        fmulp st(1), st //004bf6d2
        fxch st(4) //004bf6d4
        fst dword ptr [esp + 0x210] //004bf6d6
        fxch st(2) //004bf6dd
        fst dword ptr [esp + 0x214] //004bf6df
        fxch st(4) //004bf6e6
        fst dword ptr [esp + 0x218] //004bf6e8
L_004bf6ef:
        fld dword ptr [raceFactor_2_0f] //004bf6ef
        fmul st(2), st //004bf6f5
        fxch st(2) //004bf6f7
        fmul dword ptr [esp + 0x2c] //004bf6f9
        fld qword ptr [esp + 0x74] //004bf6fd
        fmul st, st(5) //004bf701
        fld dword ptr [esp + 0x88] //004bf703
        fmul st, st(5) //004bf70a
        faddp st(1), st //004bf70c
        fld qword ptr [esp + 0x54] //004bf70e
        fmul st, st(7) //004bf712
        faddp st(1), st //004bf714
        fld qword ptr [esp + 0x64] //004bf716
        fmul st, st(3) //004bf71a
        faddp st(1), st //004bf71c
        fcom dword ptr [raceFactor_0_0f] //004bf71e
        fnstsw ax //004bf724
        sahf //004bf726
        jb L_004bf8de //004bf727
        fld dword ptr [esp + 0x84] //004bf72d
        fmulp st(1), st //004bf734
        fstp dword ptr [esp + 0x84] //004bf736
        fcom dword ptr [esp + 0x4c] //004bf73d
        fnstsw ax //004bf741
        sahf //004bf743
        ja L_004bf791 //004bf744
        fxch st(1) //004bf746
        fstp dword ptr [esp + 0xcc] //004bf748
        fxch st(1) //004bf74f
        fstp dword ptr [esp + 0xac] //004bf751
        fld dword ptr [esp + 0x34] //004bf758
        fld dword ptr [esp + 0x84] //004bf75c
        fadd st, st(1) //004bf763
        fmul st, st //004bf765
        fld dword ptr [esp + 0x30] //004bf767
        fmulp st(1), st //004bf76b
        fld st(2) //004bf76d
        fmul st, st(1) //004bf76f
        fld dword ptr [esp + 0x3c] //004bf771
        fadd st, st(4) //004bf775
        fadd st, st(4) //004bf777
        fmulp st(1), st //004bf779
        faddp st(2), st //004bf77b
        faddp st(1), st //004bf77d
        fmulp st(1), st //004bf77f
        fld dword ptr [esp + 0xac] //004bf781
        fld dword ptr [esp + 0xcc] //004bf788
        jmp L_004bf7de //004bf78f
L_004bf791:
        fxch st(1) //004bf791
        fstp dword ptr [esp + 0xcc] //004bf793
        fxch st(1) //004bf79a
        fstp dword ptr [esp + 0xac] //004bf79c
        fld dword ptr [esp + 0x34] //004bf7a3
        fsubr st(1), st //004bf7a7
        fld dword ptr [esp + 0x84] //004bf7a9
        fadd st, st(1) //004bf7b0
        fmul st, st //004bf7b2
        fld dword ptr [esp + 0x30] //004bf7b4
        fmulp st(1), st //004bf7b8
        fld st(2) //004bf7ba
        fmul st, st(1) //004bf7bc
        fld dword ptr [esp + 0x3c] //004bf7be
        fadd st, st(4) //004bf7c2
        fadd st, st(4) //004bf7c4
        fmulp st(1), st //004bf7c6
        fadd st, st(2) //004bf7c8
        faddp st(1), st //004bf7ca
        fmulp st(2), st //004bf7cc
        fsubrp st(1), st //004bf7ce
        fld dword ptr [esp + 0xac] //004bf7d0
        fld dword ptr [esp + 0xcc] //004bf7d7
L_004bf7de:
        fld qword ptr [esp + 0x74] //004bf7de
        fsub st(5), st //004bf7e2
        fxch st(3) //004bf7e4
        fmul st(5), st //004bf7e6
        fxch st(5) //004bf7e8
        faddp st(3), st //004bf7ea
        fxch st(2) //004bf7ec
        fst qword ptr [esp + 0x74] //004bf7ee
        fld dword ptr [esp + 0x88] //004bf7f2
        fsub st(4), st //004bf7f9
        fxch st(4) //004bf7fb
        fmul st, st(5) //004bf7fd
        faddp st(4), st //004bf7ff
        fmul st, st //004bf801
        fxch st(3) //004bf803
        fst dword ptr [esp + 0x88] //004bf805
        fmul st, st //004bf80c
        fld qword ptr [esp + 0x54] //004bf80e
        fsub st(6), st //004bf812
        fxch st(5) //004bf814
        fmul st(6), st //004bf816
        fxch st(6) //004bf818
        faddp st(5), st //004bf81a
        faddp st(3), st //004bf81c
        fxch st(3) //004bf81e
        fst qword ptr [esp + 0x54] //004bf820
        fmul st, st //004bf824
        fld qword ptr [esp + 0x64] //004bf826
        fsub st(2), st //004bf82a
        fxch st(2) //004bf82c
        fmulp st(5), st //004bf82e
        fxch st(4) //004bf830
        faddp st(1), st //004bf832
        fxch st(3) //004bf834
        faddp st(1), st //004bf836
        fxch st(2) //004bf838
        fst qword ptr [esp + 0x64] //004bf83a
        fmul st, st //004bf83e
        faddp st(2), st //004bf840
        fld dword ptr [esp + 0x40] //004bf842
        fadd st, st(2) //004bf846
        fmul dword ptr [esp + 0x48] //004bf848
        fadd dword ptr [esp + 0x38] //004bf84c
        fxch st(2) //004bf850
        fcom qword ptr [esp + 0x5c] //004bf852
        fnstsw ax //004bf856
        sahf //004bf858
        ja L_004bf892 //004bf859
        fld st(2) //004bf85b
        fmul st, st //004bf85d
        fmul st, st(1) //004bf85f
        fadd dword ptr [esp + 0x40] //004bf861
        fmul dword ptr [esp + 0x48] //004bf865
        fadd dword ptr [esp + 0x38] //004bf869
        fmulp st(3), st //004bf86d
        fcom qword ptr [raceFactor_0_6521197] //004bf86f
        fnstsw ax //004bf875
        sahf //004bf877
        ja L_004bf892 //004bf878
        fld st(2) //004bf87a
        fmul st, st //004bf87c
        fmulp st(1), st //004bf87e
        fld dword ptr [esp + 0x40] //004bf880
        faddp st(1), st //004bf884
        fmul dword ptr [esp + 0x48] //004bf886
        fld dword ptr [esp + 0x38] //004bf88a
        fadd st, st(1) //004bf88e
        fmulp st(3), st //004bf890
L_004bf892:
        fstp st //004bf892
        fld qword ptr [esp + 0x74] //004bf894
        fmul st, st(2) //004bf898
        fst qword ptr [esp + 0x74] //004bf89a
        fstp dword ptr [esp + 0x26c] //004bf89e
        fld dword ptr [esp + 0x88] //004bf8a5
        fmul st, st(2) //004bf8ac
        fst dword ptr [esp + 0x88] //004bf8ae
        fstp dword ptr [esp + 0x270] //004bf8b5
        fld qword ptr [esp + 0x54] //004bf8bc
        fmul st, st(2) //004bf8c0
        fst qword ptr [esp + 0x54] //004bf8c2
        fstp dword ptr [esp + 0x274] //004bf8c6
        fld qword ptr [esp + 0x64] //004bf8cd
        fmulp st(2), st //004bf8d1
        fxch st(1) //004bf8d3
        fstp qword ptr [esp + 0x64] //004bf8d5
        jmp L_004bfb36 //004bf8d9
L_004bf8de:
        fxch st(5) //004bf8de
        fchs //004bf8e0
        fxch st(4) //004bf8e2
        fchs //004bf8e4
        fxch st(6) //004bf8e6
        fchs //004bf8e8
        fxch st(2) //004bf8ea
        fchs //004bf8ec
        fxch st(5) //004bf8ee
        fchs //004bf8f0
        fld dword ptr [esp + 0x84] //004bf8f2
        fmulp st(1), st //004bf8f9
        fstp dword ptr [esp + 0x84] //004bf8fb
        fcom dword ptr [esp + 0x4c] //004bf902
        fnstsw ax //004bf906
        sahf //004bf908
        ja L_004bf956 //004bf909
        fxch st(4) //004bf90b
        fstp dword ptr [esp + 0xcc] //004bf90d
        fxch st(1) //004bf914
        fstp dword ptr [esp + 0xac] //004bf916
        fld dword ptr [esp + 0x34] //004bf91d
        fld dword ptr [esp + 0x84] //004bf921
        fadd st, st(1) //004bf928
        fmul st, st //004bf92a
        fld dword ptr [esp + 0x30] //004bf92c
        fmulp st(1), st //004bf930
        fld st(4) //004bf932
        fmul st, st(1) //004bf934
        fld dword ptr [esp + 0x3c] //004bf936
        fadd st, st(6) //004bf93a
        fadd st, st(6) //004bf93c
        fmulp st(1), st //004bf93e
        faddp st(2), st //004bf940
        faddp st(1), st //004bf942
        fmulp st(3), st //004bf944
        fld dword ptr [esp + 0xac] //004bf946
        fld dword ptr [esp + 0xcc] //004bf94d
        jmp L_004bf9a3 //004bf954
L_004bf956:
        fxch st(4) //004bf956
        fstp dword ptr [esp + 0xcc] //004bf958
        fxch st(1) //004bf95f
        fstp dword ptr [esp + 0xac] //004bf961
        fld dword ptr [esp + 0x34] //004bf968
        fsubr st(3), st //004bf96c
        fld dword ptr [esp + 0x84] //004bf96e
        fadd st, st(1) //004bf975
        fmul st, st //004bf977
        fld dword ptr [esp + 0x30] //004bf979
        fmulp st(1), st //004bf97d
        fld st(4) //004bf97f
        fmul st, st(1) //004bf981
        fld dword ptr [esp + 0x3c] //004bf983
        fadd st, st(6) //004bf987
        fadd st, st(6) //004bf989
        fmulp st(1), st //004bf98b
        fadd st, st(2) //004bf98d
        faddp st(1), st //004bf98f
        fmulp st(4), st //004bf991
        fsubrp st(3), st //004bf993
        fld dword ptr [esp + 0xac] //004bf995
        fld dword ptr [esp + 0xcc] //004bf99c
L_004bf9a3:
        fld qword ptr [esp + 0x74] //004bf9a3
        fsub st(4), st //004bf9a7
        fxch st(4) //004bf9a9
        fmul st, st(5) //004bf9ab
        faddp st(4), st //004bf9ad
        fxch st(3) //004bf9af
        fst qword ptr [esp + 0x74] //004bf9b1
        fld dword ptr [esp + 0x88] //004bf9b5
        fsub st(6), st //004bf9bc
        fxch st(5) //004bf9be
        fmul st(6), st //004bf9c0
        fxch st(6) //004bf9c2
        faddp st(5), st //004bf9c4
        fmul st, st //004bf9c6
        fxch st(4) //004bf9c8
        fst dword ptr [esp + 0x88] //004bf9ca
        fmul st, st //004bf9d1
        fld qword ptr [esp + 0x54] //004bf9d3
        fsub st(3), st //004bf9d7
        fxch st(3) //004bf9d9
        fmul st, st(6) //004bf9db
        faddp st(3), st //004bf9dd
        faddp st(4), st //004bf9df
        fxch st(1) //004bf9e1
        fst qword ptr [esp + 0x54] //004bf9e3
        fmul st, st //004bf9e7
        fld qword ptr [esp + 0x64] //004bf9e9
        fsub st(3), st //004bf9ed
        fxch st(3) //004bf9ef
        fmulp st(5), st //004bf9f1
        fxch st(4) //004bf9f3
        faddp st(2), st //004bf9f5
        fxch st(3) //004bf9f7
        faddp st(2), st //004bf9f9
        fst qword ptr [esp + 0x64] //004bf9fb
        fmul st, st //004bf9ff
        faddp st(1), st //004bfa01
        fld dword ptr [esp + 0x40] //004bfa03
        fadd st, st(1) //004bfa07
        fmul dword ptr [esp + 0x48] //004bfa09
        fadd dword ptr [esp + 0x38] //004bfa0d
        fxch st(1) //004bfa11
        fcom qword ptr [esp + 0x5c] //004bfa13
        fnstsw ax //004bfa17
        sahf //004bfa19
        ja L_004bfa53 //004bfa1a
        fld st(1) //004bfa1c
        fmul st, st //004bfa1e
        fmul st, st(1) //004bfa20
        fadd dword ptr [esp + 0x40] //004bfa22
        fmul dword ptr [esp + 0x48] //004bfa26
        fadd dword ptr [esp + 0x38] //004bfa2a
        fmulp st(2), st //004bfa2e
        fcom qword ptr [raceFactor_0_6521197] //004bfa30
        fnstsw ax //004bfa36
        sahf //004bfa38
        ja L_004bfa53 //004bfa39
        fld st(1) //004bfa3b
        fmul st, st //004bfa3d
        fmulp st(1), st //004bfa3f
        fld dword ptr [esp + 0x40] //004bfa41
        faddp st(1), st //004bfa45
        fmul dword ptr [esp + 0x48] //004bfa47
        fld dword ptr [esp + 0x38] //004bfa4b
        fadd st, st(1) //004bfa4f
        fmulp st(2), st //004bfa51
L_004bfa53:
        fstp st //004bfa53
        fld qword ptr [esp + 0x74] //004bfa55
        fmul st, st(1) //004bfa59
        fst qword ptr [esp + 0x74] //004bfa5b
        fstp dword ptr [esp + 0x26c] //004bfa5f
        fld dword ptr [esp + 0x88] //004bfa66
        fmul st, st(1) //004bfa6d
        fst dword ptr [esp + 0x88] //004bfa6f
        fstp dword ptr [esp + 0x270] //004bfa76
        fld qword ptr [esp + 0x54] //004bfa7d
        fmul st, st(1) //004bfa81
        fst qword ptr [esp + 0x54] //004bfa83
        fstp dword ptr [esp + 0x274] //004bfa87
        fld qword ptr [esp + 0x64] //004bfa8e
        fmulp st(1), st //004bfa92
        fstp qword ptr [esp + 0x64] //004bfa94
        jmp L_004bfb36 //004bfa98
L_004bfa9d:
        add ecx, ecx //004bfa9d
        add ecx, ecx //004bfa9f
        add ecx, ecx //004bfaa1
        mov esi, dword ptr [edx] //004bfaa3
        mov eax, dword ptr [esi + ecx*8 - 0x30] //004bfaa5
        fld dword ptr [esi + ecx*8 - 0x30] //004bfaa9
        fstp qword ptr [esp + 0x74] //004bfaad
        mov dword ptr [esp + 0x26c], eax //004bfab1
        mov edx, dword ptr [esi + ecx*8 - 0x2c] //004bfab8
        fld dword ptr [esi + ecx*8 - 0x2c] //004bfabc
        fstp dword ptr [esp + 0x88] //004bfac0
        mov dword ptr [esp + 0x270], edx //004bfac7
        mov ebp, dword ptr [esi + ecx*8 - 0x28] //004bface
        fld dword ptr [esi + ecx*8 - 0x28] //004bfad2
        fstp qword ptr [esp + 0x54] //004bfad6
        mov dword ptr [esp + 0x274], ebp //004bfada
        fld dword ptr [esi + ecx*8 - 0x24] //004bfae1
        fstp qword ptr [esp + 0x64] //004bfae5
        fld dword ptr [raceFactor_2_0f] //004bfae9
        jmp L_004bfb36 //004bfaef
L_004bfaf1:
        mov esi, dword ptr [edx] //004bfaf1
        mov eax, dword ptr [esi + 0x10] //004bfaf3
        fld dword ptr [esi + 0x10] //004bfaf6
        fstp qword ptr [esp + 0x74] //004bfaf9
        mov dword ptr [esp + 0x26c], eax //004bfafd
        mov edx, dword ptr [esi + 0x14] //004bfb04
        fld dword ptr [esi + 0x14] //004bfb07
        fstp dword ptr [esp + 0x88] //004bfb0a
        mov dword ptr [esp + 0x270], edx //004bfb11
        mov ebp, dword ptr [esi + 0x18] //004bfb18
        fld dword ptr [esi + 0x18] //004bfb1b
        fstp qword ptr [esp + 0x54] //004bfb1e
        mov dword ptr [esp + 0x274], ebp //004bfb22
        fld dword ptr [esi + 0x1c] //004bfb29
        fstp qword ptr [esp + 0x64] //004bfb2c
        fld dword ptr [raceFactor_2_0f] //004bfb30
L_004bfb36:
        movzx eax, byte ptr [ebx + 0x138] //004bfb36
        test eax, eax //004bfb3d
        je L_004bfbd6 //004bfb3f
        fld qword ptr [esp + 0x64] //004bfb45
        lea esi, [ebx + 0x2c] //004bfb49
        lea edx, [ebx + 0x50] //004bfb4c
        fstp dword ptr [esp + 0x278] //004bfb4f
        mov eax, dword ptr [esp + 0x200] //004bfb56
        mov dword ptr [esp + 0x8c], edx //004bfb5d
        mov dword ptr [edx], eax //004bfb64
        lea eax, [ebx + 0x54] //004bfb66
        mov ebp, dword ptr [esp + 0x204] //004bfb69
        lea edx, [ebx + 0x58] //004bfb70
        mov dword ptr [eax], ebp //004bfb73
        mov edi, dword ptr [esp + 0x208] //004bfb75
        mov dword ptr [edx], edi //004bfb7c
        mov ebp, dword ptr [esp + 0x26c] //004bfb7e
        fld dword ptr [esp + 0x26c] //004bfb85
        mov dword ptr [ebx + 0x128], ebp //004bfb8c
        fld dword ptr [esp + 0x270] //004bfb92
        mov ebp, dword ptr [esp + 0x270] //004bfb99
        mov dword ptr [ebx + 0x12c], ebp //004bfba0
        mov ebp, dword ptr [esp + 0x274] //004bfba6
        fld dword ptr [esp + 0x274] //004bfbad
        mov dword ptr [ebx + 0x130], ebp //004bfbb4
        fld dword ptr [esp + 0x278] //004bfbba
        mov ebp, dword ptr [esp + 0x278] //004bfbc1
        mov dword ptr [ebx + 0x134], ebp //004bfbc8
        lea ebp, [ebx + 0x50] //004bfbce
        jmp L_004c0cf6 //004bfbd1
L_004bfbd6:
        fstp dword ptr [esp + 0xac] //004bfbd6
        mov edx, dword ptr [esp + 0xe0] //004bfbdd
        mov ebp, dword ptr [esp + 0xe4] //004bfbe4
        fld dword ptr [raceFactor_1_5707964f] //004bfbeb
        mov esi, dword ptr [esp + 0xe8] //004bfbf1
        mov edi, dword ptr [esp + 0xec] //004bfbf8
        fsincos //004bfbff
        mov eax, dword ptr [esp + 0xf0] //004bfc01
        fstp dword ptr [esp + 0x40] //004bfc08
        fld dword ptr [raceFactor_0_0f] //004bfc0c
        fst dword ptr [esp + 0x4c] //004bfc12
        fmul st, st(1) //004bfc16
        fstp dword ptr [esp + 0x44] //004bfc18
        fmul dword ptr [raceFactor_1_0f] //004bfc1c
        fstp dword ptr [esp + 0x48] //004bfc22
        mov dword ptr [esp + 0x23c], edx //004bfc26
        fld dword ptr [esp + 0xe4] //004bfc2d
        fld st //004bfc34
        fxch st(1) //004bfc36
        fst dword ptr [esp + 0x2c] //004bfc38
        mov dword ptr [esp + 0x240], ebp //004bfc3c
        fld dword ptr [esp + 0xe8] //004bfc43
        fst dword ptr [esp + 0x34] //004bfc4a
        mov dword ptr [esp + 0x244], esi //004bfc4e
        fld dword ptr [esp + 0xec] //004bfc55
        fmul st(2), st //004bfc5c
        fst dword ptr [esp + 0x30] //004bfc5e
        mov dword ptr [esp + 0x248], edi //004bfc62
        mov dword ptr [esp + 0x24c], eax //004bfc69
        mov eax, dword ptr [esp + 0xf4] //004bfc70
        fld dword ptr [esp + 0xf4] //004bfc77
        fmul st(4), st //004bfc7e
        fst dword ptr [esp + 0x28] //004bfc80
        mov dword ptr [esp + 0x250], eax //004bfc84
        mov eax, dword ptr [esp + 0xf8] //004bfc8b
        fld dword ptr [esp + 0xf8] //004bfc92
        fmul st(5), st //004bfc99
        fst dword ptr [esp + 0x38] //004bfc9b
        mov dword ptr [esp + 0x254], eax //004bfc9f
        mov eax, dword ptr [esp + 0xfc] //004bfca6
        fld dword ptr [esp + 0xfc] //004bfcad
        fst dword ptr [esp + 0x3c] //004bfcb4
        fmul st(2), st //004bfcb8
        mov dword ptr [esp + 0x258], eax //004bfcba
        mov eax, dword ptr [esp + 0x100] //004bfcc1
        mov dword ptr [esp + 0x25c], eax //004bfcc8
        mov eax, dword ptr [esp + 0x104] //004bfccf
        mov dword ptr [esp + 0x260], eax //004bfcd6
        mov eax, dword ptr [esp + 0x108] //004bfcdd
        mov dword ptr [esp + 0x264], eax //004bfce4
        mov eax, dword ptr [esp + 0x10c] //004bfceb
        mov dword ptr [esp + 0x268], eax //004bfcf2
        fld dword ptr [esp + 0xe0] //004bfcf9
        fmul dword ptr [esp + 0xf0] //004bfd00
        fmul dword ptr [esp + 0x100] //004bfd07
        faddp st(7), st //004bfd0e
        fmulp st(3), st //004bfd10
        fxch st(2) //004bfd12
        fmul st, st(3) //004bfd14
        faddp st(5), st //004bfd16
        fld dword ptr [esp + 0xf0] //004bfd18
        fmul st(3), st //004bfd1f
        fxch st(2) //004bfd21
        fmulp st(3), st //004bfd23
        fxch st(2) //004bfd25
        fsubp st(4), st //004bfd27
        fld dword ptr [esp + 0x100] //004bfd29
        fmul st(3), st //004bfd30
        fxch st(3) //004bfd32
        fsubp st(4), st //004bfd34
        fld dword ptr [esp + 0xe0] //004bfd36
        fmul st(2), st //004bfd3d
        fxch st(2) //004bfd3f
        fsubp st(4), st //004bfd41
        fxch st(3) //004bfd43
        fcomp dword ptr [raceFactor_0_0f] //004bfd45
        fnstsw ax //004bfd4b
        sahf //004bfd4d
        fld dword ptr [esp + 0xac] //004bfd4e
        jae L_004bfdcb //004bfd55
        fstp st(2) //004bfd57
        fld qword ptr [esp + 0x64] //004bfd59
        fstp dword ptr [esp + 0x278] //004bfd5d
        fld dword ptr [esp + 0x258] //004bfd64
        fchs //004bfd6b
        fld dword ptr [esp + 0x25c] //004bfd6d
        fchs //004bfd74
        fld dword ptr [esp + 0x38] //004bfd76
        fchs //004bfd7a
        fst dword ptr [esp + 0x38] //004bfd7c
        fxch st(2) //004bfd80
        fst dword ptr [esp + 0x3c] //004bfd82
        fxch st(2) //004bfd86
        fstp dword ptr [esp + 0x140] //004bfd88
        fxch st(1) //004bfd8f
        fstp dword ptr [esp + 0x144] //004bfd91
        fst dword ptr [esp + 0x148] //004bfd98
        mov eax, dword ptr [esp + 0x140] //004bfd9f
        mov edx, dword ptr [esp + 0x144] //004bfda6
        mov dword ptr [esp + 0x254], eax //004bfdad
        mov ebp, dword ptr [esp + 0x148] //004bfdb4
        mov dword ptr [esp + 0x258], edx //004bfdbb
        mov dword ptr [esp + 0x25c], ebp //004bfdc2
        fxch st(2) //004bfdc9
L_004bfdcb:
        fld dword ptr [raceFactor_1_0f] //004bfdcb
        fadd st, st(2) //004bfdd1
        fld st(4) //004bfdd3
        fsubr st, st(1) //004bfdd5
        fsub st, st(4) //004bfdd7
        fcom dword ptr [esp + 0x4c] //004bfdd9
        fnstsw ax //004bfddd
        sahf //004bfddf
        jae L_004bfdec //004bfde0
        fstp st //004bfde2
        fld dword ptr [raceFactor_0_0f] //004bfde4
        jmp L_004bfdf4 //004bfdea
L_004bfdec:
        fsqrt //004bfdec
        fmul dword ptr [raceFactor_0_5f] //004bfdee
L_004bfdf4:
        fst dword ptr [esp + 0x294] //004bfdf4
        fchs //004bfdfb
        fstp dword ptr [esp + 0x298] //004bfdfd
        fld st(4) //004bfe04
        fxch st(3) //004bfe06
        fsubr dword ptr [raceFactor_1_0f] //004bfe08
        fadd st(3), st //004bfe0e
        fxch st(3) //004bfe10
        fsub st, st(4) //004bfe12
        fcom dword ptr [esp + 0x4c] //004bfe14
        fnstsw ax //004bfe18
        sahf //004bfe1a
        jae L_004bfe27 //004bfe1b
        fstp st //004bfe1d
        fld dword ptr [raceFactor_0_0f] //004bfe1f
        jmp L_004bfe2f //004bfe25
L_004bfe27:
        fsqrt //004bfe27
        fmul dword ptr [raceFactor_0_5f] //004bfe29
L_004bfe2f:
        fst dword ptr [esp + 0x28c] //004bfe2f
        fchs //004bfe36
        fxch st(3) //004bfe38
        fsub st, st(5) //004bfe3a
        fxch st(3) //004bfe3c
        fstp dword ptr [esp + 0x290] //004bfe3e
        fxch st(2) //004bfe45
        fadd st, st(3) //004bfe47
        fcom dword ptr [esp + 0x4c] //004bfe49
        fnstsw ax //004bfe4d
        sahf //004bfe4f
        jae L_004bfe5c //004bfe50
        fstp st //004bfe52
        fld dword ptr [raceFactor_0_0f] //004bfe54
        jmp L_004bfe64 //004bfe5a
L_004bfe5c:
        fsqrt //004bfe5c
        fmul dword ptr [raceFactor_0_5f] //004bfe5e
L_004bfe64:
        fst dword ptr [esp + 0x284] //004bfe64
        fchs //004bfe6b
        fxch st(4) //004bfe6d
        faddp st(2), st //004bfe6f
        fxch st(3) //004bfe71
        fstp dword ptr [esp + 0x288] //004bfe73
        faddp st(1), st //004bfe7a
        fcom dword ptr [esp + 0x4c] //004bfe7c
        fnstsw ax //004bfe80
        sahf //004bfe82
        jae L_004bfe8f //004bfe83
        fstp st //004bfe85
        fld dword ptr [raceFactor_0_0f] //004bfe87
        jmp L_004bfe97 //004bfe8d
L_004bfe8f:
        fsqrt //004bfe8f
        fmul dword ptr [raceFactor_0_5f] //004bfe91
L_004bfe97:
        fst dword ptr [esp + 0x27c] //004bfe97
        fld st //004bfe9e
        fchs //004bfea0
        fst dword ptr [esp + 0x280] //004bfea2
        xor edx, edx //004bfea9
        fldz //004bfeab
        fld dword ptr [raceFactor_3_4028235e38f] //004bfead
        fldz //004bfeb3
        fldz //004bfeb5
        fxch st(3) //004bfeb7
        fstp dword ptr [esp + 0x80] //004bfeb9
        fldz //004bfec0
        fxch st(1) //004bfec2
        fstp dword ptr [esp + 0x84] //004bfec4
        fld dword ptr [raceFactor_neg2_0f] //004bfecb
        fxch st(1) //004bfed1
        fstp dword ptr [esp + 0x5c] //004bfed3
        fxch st(2) //004bfed7
        fstp dword ptr [esp + 0x6c] //004bfed9
        fstp dword ptr [esp + 0x7c] //004bfedd
        fxch st(2) //004bfee1
        fstp dword ptr [esp + 0x90] //004bfee3
L_004bfeea:
        xor ebp, ebp //004bfeea
        fld st(2) //004bfeec
        fld st(1) //004bfeee
        fld dword ptr [esp + edx*4 + 0x294] //004bfef0
        fmul st(1), st //004bfef7
        fld st(4) //004bfef9
        fld dword ptr [esp + 0x90] //004bfefb
        fmul st, st(2) //004bff02
        fmul st(4), st //004bff04
        fmul st, st(6) //004bff06
        fxch st(1) //004bff08
        fmul st, st(3) //004bff0a
        fxch st(3) //004bff0c
        fmul st, st(7) //004bff0e
        fxch st(7) //004bff10
        fstp dword ptr [esp + 0xac] //004bff12
        fxch st(6) //004bff19
        fstp dword ptr [esp + 0xa0] //004bff1b
        fxch st(1) //004bff22
        fstp dword ptr [esp + 0x9c] //004bff24
        fxch st(4) //004bff2b
        fstp dword ptr [esp + 0x98] //004bff2d
        fstp dword ptr [esp + 0x94] //004bff34
        fxch st(2) //004bff3b
        fstp dword ptr [esp + 0xa8] //004bff3d
        fxch st(1) //004bff44
        fstp dword ptr [esp + 0xa4] //004bff46
L_004bff4d:
        xor esi, esi //004bff4d
        fld dword ptr [esp + ebp*4 + 0x28c] //004bff4f
        fld dword ptr [esp + 0xa8] //004bff56
        fld st //004bff5d
        fmul st, st(2) //004bff5f
        fld dword ptr [esp + 0xac] //004bff61
        fmul st(1), st //004bff68
        fxch st(1) //004bff6a
        fsub dword ptr [esp + 0x30] //004bff6c
        fxch st(2) //004bff70
        fmul st, st(3) //004bff72
        fmul st, st(1) //004bff74
        fsub dword ptr [esp + 0x2c] //004bff76
        fld st(1) //004bff7a
        fld dword ptr [esp + 0x90] //004bff7c
        fmul st, st(5) //004bff83
        fmul st(1), st //004bff85
        fmul st, st(6) //004bff87
        fld dword ptr [esp + 0xa4] //004bff89
        fmul st, st(6) //004bff90
        fmul st(4), st //004bff92
        fmul st, st(7) //004bff94
        fstp dword ptr [esp + 0xb0] //004bff96
        fxch st(3) //004bff9d
        fstp dword ptr [esp + 0xb4] //004bff9f
        fxch st(2) //004bffa6
        fstp dword ptr [esp + 0xb8] //004bffa8
        fxch st(1) //004bffaf
        fstp dword ptr [esp + 0xbc] //004bffb1
        fstp dword ptr [esp + 0xc4] //004bffb8
        fstp dword ptr [esp + 0xc0] //004bffbf
        fstp dword ptr [esp + 0xc8] //004bffc6
        fstp st //004bffcd
L_004bffcf:
        fld dword ptr [esp + esi*4 + 0x284] //004bffcf
        inc esi //004bffd6
        fld dword ptr [esp + 0x90] //004bffd7
        fmul st, st(1) //004bffde
        fld dword ptr [raceFactor_neg2_0f] //004bffe0
        fmul st, st(1) //004bffe6
        fadd dword ptr [esp + 0xc0] //004bffe8
        fmul st, st //004bffef
        fld dword ptr [esp + 0xa8] //004bfff1
        fld st //004bfff8
        fmul st, st(4) //004bfffa
        fld dword ptr [esp + 0xac] //004bfffc
        fmul st(1), st //004c0003
        fmul st(4), st //004c0005
        fxch st(1) //004c0007
        fsub dword ptr [esp + 0x38] //004c0009
        fxch st(2) //004c000d
        fmul st, st(5) //004c000f
        fxch st(2) //004c0011
        fst dword ptr [esp + 0xd0] //004c0013
        fxch st(1) //004c001a
        fmul st(2), st //004c001c
        fld dword ptr [esp + 0xbc] //004c001e
        faddp st(2), st //004c0025
        fxch st(1) //004c0027
        fmul st, st //004c0029
        fxch st(4) //004c002b
        fadd dword ptr [esp + 0xc4] //004c002d
        fmul st, st //004c0034
        fxch st(4) //004c0036
        faddp st(3), st //004c0038
        fxch st(3) //004c003a
        fstp dword ptr [esp + 0xd4] //004c003c
        fld dword ptr [esp + 0xc8] //004c0043
        fld st //004c004a
        fmul st, st(5) //004c004c
        fmul st, st(4) //004c004e
        fsub dword ptr [esp + 0x3c] //004c0050
        fxch st(1) //004c0054
        fmul st, st(5) //004c0056
        fxch st(1) //004c0058
        fst dword ptr [esp + 0xd8] //004c005a
        fxch st(4) //004c0061
        fmulp st(1), st //004c0063
        fld dword ptr [esp + 0x98] //004c0065
        faddp st(4), st //004c006c
        fxch st(3) //004c006e
        fmul st, st //004c0070
        fxch st(1) //004c0072
        fsub dword ptr [esp + 0x34] //004c0074
        fld dword ptr [esp + 0xb8] //004c0078
        fadd st, st(1) //004c007f
        fmul st, st //004c0081
        fxch st(4) //004c0083
        fsub dword ptr [esp + 0x28] //004c0085
        fld dword ptr [esp + 0x94] //004c0089
        fadd st, st(1) //004c0090
        fmul st, st //004c0092
        fxch st(4) //004c0094
        fadd dword ptr [esp + 0xd4] //004c0096
        faddp st(3), st //004c009d
        fxch st(4) //004c009f
        faddp st(2), st //004c00a1
        fxch st(2) //004c00a3
        faddp st(1), st //004c00a5
        fst dword ptr [esp + 0xcc] //004c00a7
        fcomp dword ptr [esp + 0x7c] //004c00ae
        fnstsw ax //004c00b2
        sahf //004c00b4
        fld dword ptr [esp + 0xd0] //004c00b5
        fld dword ptr [esp + 0xd8] //004c00bc
        jae L_004c00ff //004c00c3
        fld dword ptr [esp + 0xcc] //004c00c5
        fstp dword ptr [esp + 0x7c] //004c00cc
        fld dword ptr [esp + 0xa8] //004c00d0
        fstp dword ptr [esp + 0x6c] //004c00d7
        fld dword ptr [esp + 0xc8] //004c00db
        fstp dword ptr [esp + 0x80] //004c00e2
        fxch st(4) //004c00e9
        fst dword ptr [esp + 0x5c] //004c00eb
        fld dword ptr [esp + 0x90] //004c00ef
        fstp dword ptr [esp + 0x84] //004c00f6
        fxch st(4) //004c00fd
L_004c00ff:
        fld st(4) //004c00ff
        fmul dword ptr [esp + 0xa4] //004c0101
        fld dword ptr [raceFactor_neg2_0f] //004c0108
        fmul st, st(1) //004c010e
        fadd dword ptr [esp + 0xc0] //004c0110
        fmul st, st //004c0117
        fxch st(3) //004c0119
        fadd dword ptr [esp + 0xb4] //004c011b
        fmul st, st //004c0122
        faddp st(3), st //004c0124
        fmul dword ptr [esp + 0xac] //004c0126
        fadd dword ptr [esp + 0xc4] //004c012d
        fmul st, st //004c0134
        faddp st(2), st //004c0136
        fadd dword ptr [esp + 0x9c] //004c0138
        fmul st, st //004c013f
        faddp st(1), st //004c0141
        fxch st(1) //004c0143
        fadd dword ptr [esp + 0xb0] //004c0145
        fmul st, st //004c014c
        faddp st(1), st //004c014e
        fxch st(1) //004c0150
        fadd dword ptr [esp + 0xa0] //004c0152
        fmul st, st //004c0159
        faddp st(1), st //004c015b
        fcom dword ptr [esp + 0x7c] //004c015d
        fnstsw ax //004c0161
        sahf //004c0163
        jae L_004c0199 //004c0164
        fst dword ptr [esp + 0x7c] //004c0166
        fld dword ptr [esp + 0xa8] //004c016a
        fstp dword ptr [esp + 0x6c] //004c0171
        fld dword ptr [esp + 0xc8] //004c0175
        fstp dword ptr [esp + 0x80] //004c017c
        fxch st(1) //004c0183
        fst dword ptr [esp + 0x5c] //004c0185
        fld dword ptr [esp + 0xa4] //004c0189
        fstp dword ptr [esp + 0x84] //004c0190
        fxch st(1) //004c0197
L_004c0199:
        fstp st(1) //004c0199
        fstp st //004c019b
        cmp esi, 2 //004c019d
        jl L_004bffcf //004c01a0
        fld dword ptr [raceFactor_neg2_0f] //004c01a6
        inc ebp //004c01ac
        cmp ebp, 2 //004c01ad
        jl L_004bff4d //004c01b0
        fld dword ptr [esp + 0xac] //004c01b6
        inc edx //004c01bd
        cmp edx, 2 //004c01be
        fld dword ptr [esp + 0xa4] //004c01c1
        fxch st(1) //004c01c8
        fxch st(2) //004c01ca
        fxch st(1) //004c01cc
        jl L_004bfeea //004c01ce
        fstp st(2) //004c01d4
        fstp st //004c01d6
        fstp st //004c01d8
        fld dword ptr [esp + 0x5c] //004c01da
        fld dword ptr [esp + 0x6c] //004c01de
        fld dword ptr [esp + 0x44] //004c01e2
        fld st //004c01e6
        fchs //004c01e8
        fst dword ptr [esp + 0xd8] //004c01ea
        fld st(1) //004c01f1
        fld dword ptr [esp + 0x84] //004c01f3
        fmul st(1), st //004c01fa
        fxch st(1) //004c01fc
        fst dword ptr [esp + 0xd4] //004c01fe
        fld dword ptr [esp + 0x40] //004c0205
        fmul st, st(5) //004c0209
        faddp st(1), st //004c020b
        fld dword ptr [esp + 0x48] //004c020d
        fld st //004c0211
        fmul st, st(7) //004c0213
        faddp st(2), st //004c0215
        fld dword ptr [esp + 0x80] //004c0217
        fmul st, st(4) //004c021e
        faddp st(2), st //004c0220
        fld st(4) //004c0222
        fxch st(2) //004c0224
        fstp dword ptr [esp + 0x3c] //004c0226
        fld st(6) //004c022a
        fmulp st(4), st //004c022c
        fxch st(3) //004c022e
        fst dword ptr [esp + 0xd0] //004c0230
        fxch st(1) //004c0237
        fmul st, st(5) //004c0239
        fld st(3) //004c023b
        fmulp st(3), st //004c023d
        faddp st(2), st //004c023f
        faddp st(1), st //004c0241
        fld dword ptr [esp + 0x40] //004c0243
        fld st //004c0247
        fxch st(3) //004c0249
        fchs //004c024b
        fld dword ptr [esp + 0x80] //004c024d
        fmul st(4), st //004c0254
        fxch st(4) //004c0256
        faddp st(3), st //004c0258
        fld st(5) //004c025a
        fmul st, st(1) //004c025c
        fxch st(2) //004c025e
        fmul st(7), st //004c0260
        fxch st(2) //004c0262
        fadd dword ptr [esp + 0xd4] //004c0264
        faddp st(7), st //004c026b
        fxch st(3) //004c026d
        fmul st(4), st //004c026f
        fxch st(4) //004c0271
        faddp st(6), st //004c0273
        fxch st(3) //004c0275
        fmulp st(2), st //004c0277
        fxch st(4) //004c0279
        fst dword ptr [esp + 0xcc] //004c027b
        fld dword ptr [esp + 0xd8] //004c0282
        fmulp st(4), st //004c0289
        fxch st(2) //004c028b
        fmul dword ptr [esp + 0x84] //004c028d
        faddp st(3), st //004c0294
        fxch st(2) //004c0296
        fadd dword ptr [esp + 0xd0] //004c0298
        faddp st(2), st //004c029f
        fld dword ptr [esp + 0x88] //004c02a1
        fchs //004c02a8
        fst dword ptr [esp + 0xd4] //004c02aa
        fld qword ptr [esp + 0x64] //004c02b1
        fxch st(1) //004c02b5
        fmul st, st(2) //004c02b7
        fld dword ptr [esp + 0x3c] //004c02b9
        fmul st(2), st //004c02bd
        fld qword ptr [esp + 0x54] //004c02bf
        fld st //004c02c3
        fmul st, st(7) //004c02c5
        faddp st(4), st //004c02c7
        fxch st(2) //004c02c9
        faddp st(3), st //004c02cb
        fld qword ptr [esp + 0x74] //004c02cd
        fld st //004c02d1
        fmul st, st(6) //004c02d3
        faddp st(4), st //004c02d5
        fxch st(2) //004c02d7
        fchs //004c02d9
        fxch st(3) //004c02db
        fstp dword ptr [esp + 0x7c] //004c02dd
        fxch st(2) //004c02e1
        fst dword ptr [esp + 0xd0] //004c02e3
        fmul st, st(2) //004c02ea
        fld qword ptr [esp + 0x64] //004c02ec
        fld st //004c02f0
        fmul st, st(7) //004c02f2
        faddp st(2), st //004c02f4
        fld st(2) //004c02f6
        fmulp st(5), st //004c02f8
        fxch st(4) //004c02fa
        faddp st(1), st //004c02fc
        fxch st(1) //004c02fe
        fchs //004c0300
        fld dword ptr [esp + 0x88] //004c0302
        fld st //004c0309
        fmul st, st(6) //004c030b
        faddp st(3), st //004c030d
        fmul st, st(3) //004c030f
        fld st(4) //004c0311
        fxch st(3) //004c0313
        fstp dword ptr [esp + 0x6c] //004c0315
        fld st(1) //004c0319
        fmul st, st(7) //004c031b
        faddp st(1), st //004c031d
        fxch st(1) //004c031f
        fmulp st(3), st //004c0321
        fld dword ptr [esp + 0xcc] //004c0323
        fmul st(2), st //004c032a
        fxch st(2) //004c032c
        faddp st(1), st //004c032e
        fld qword ptr [esp + 0x54] //004c0330
        fmul st, st(5) //004c0334
        faddp st(1), st //004c0336
        fst dword ptr [esp + 0x88] //004c0338
        fxch st(3) //004c033f
        fmulp st(4), st //004c0341
        fxch st(4) //004c0343
        fmul dword ptr [esp + 0xd4] //004c0345
        faddp st(1), st //004c034c
        fxch st(3) //004c034e
        fmul dword ptr [esp + 0xd0] //004c0350
        faddp st(3), st //004c0357
        fxch st(1) //004c0359
        faddp st(2), st //004c035b
        fxch st(1) //004c035d
        fst dword ptr [esp + 0x3c] //004c035f
        fld dword ptr [esp + 0x7c] //004c0363
        fst dword ptr [esp + 0x26c] //004c0367
        fld dword ptr [esp + 0x6c] //004c036e
        fst dword ptr [esp + 0x270] //004c0372
        fxch st(3) //004c0379
        fst dword ptr [esp + 0x274] //004c037b
        fxch st(2) //004c0382
        fst dword ptr [esp + 0x278] //004c0384
        fld dword ptr [ebx + 0x128] //004c038b
        fst dword ptr [esp + 0x74] //004c0391
        fmulp st(2), st //004c0395
        fld dword ptr [ebx + 0x12c] //004c0397
        fst dword ptr [esp + 0x54] //004c039d
        fld dword ptr [ebx + 0x130] //004c03a1
        fxch st(5) //004c03a7
        fmulp st(1), st //004c03a9
        fxch st(4) //004c03ab
        fst dword ptr [esp + 0x48] //004c03ad
        fxch st(4) //004c03b1
        faddp st(2), st //004c03b3
        fld dword ptr [ebx + 0x134] //004c03b5
        fxch st(3) //004c03bb
        fmulp st(4), st //004c03bd
        fxch st(3) //004c03bf
        faddp st(1), st //004c03c1
        fxch st(1) //004c03c3
        fst dword ptr [esp + 0x5c] //004c03c5
        fmulp st(2), st //004c03c9
        faddp st(1), st //004c03cb
        fst dword ptr [esp + 0x80] //004c03cd
        fcomp dword ptr [raceFactor_0_9999f] //004c03d4
        fnstsw ax //004c03da
        sahf //004c03dc
        jae L_004c067e //004c03dd
        fld dword ptr [esp + 0x80] //004c03e3
        fcomp dword ptr [raceFactor_neg0_9999f] //004c03ea
        fnstsw ax //004c03f0
        sahf //004c03f2
        jbe L_004c05f0 //004c03f3
        fld dword ptr [esp + 0x80] //004c03f9
        fstp dword ptr [esp] //004c0400
        call raceArcCosine //004c0403
        fstp dword ptr [esp + 0x84] //004c0408
        fld dword ptr [esp + 0x80] //004c040f
        fcomp dword ptr [esp + 0x4c] //004c0416
        fnstsw ax //004c041a
        sahf //004c041c
        jb L_004c0502 //004c041d
        fld dword ptr [esp + 0x84] //004c0423
        fstp dword ptr [esp] //004c042a
        call raceSine //004c042d
        fstp dword ptr [esp + 0x64] //004c0432
        fld dword ptr [raceFactor_0_95f] //004c0436
        fmul dword ptr [esp + 0x84] //004c043c
        fstp dword ptr [esp] //004c0443
        call raceSine //004c0446
        fdiv dword ptr [esp + 0x64] //004c044b
        fld dword ptr [esp + 0x74] //004c044f
        fmul st, st(1) //004c0453
        fstp dword ptr [esp + 0x74] //004c0455
        fld dword ptr [esp + 0x54] //004c0459
        fmul st, st(1) //004c045d
        fstp dword ptr [esp + 0x54] //004c045f
        fld dword ptr [esp + 0x48] //004c0463
        fmul st, st(1) //004c0467
        fstp dword ptr [esp + 0x48] //004c0469
        fld dword ptr [esp + 0x5c] //004c046d
        fmulp st(1), st //004c0471
        fstp dword ptr [esp + 0x5c] //004c0473
        fld dword ptr [esp + 0x84] //004c0477
        fmul dword ptr [raceFactor_0_05f] //004c047e
        fstp dword ptr [esp] //004c0484
        call raceSine //004c0487
        fdiv dword ptr [esp + 0x64] //004c048c
        fld dword ptr [esp + 0x7c] //004c0490
        fmul st, st(1) //004c0494
        fld dword ptr [esp + 0x6c] //004c0496
        fmul st, st(2) //004c049a
        fld dword ptr [esp + 0x88] //004c049c
        fmul st, st(3) //004c04a3
        fld dword ptr [esp + 0x3c] //004c04a5
        fmulp st(4), st //004c04a9
        fld dword ptr [esp + 0x74] //004c04ab
        faddp st(3), st //004c04af
        fxch st(2) //004c04b1
        fst dword ptr [esp + 0x74] //004c04b3
        fld dword ptr [esp + 0x54] //004c04b7
        faddp st(2), st //004c04bb
        fxch st(1) //004c04bd
        fst dword ptr [esp + 0x54] //004c04bf
        fld dword ptr [esp + 0x48] //004c04c3
        faddp st(3), st //004c04c7
        fxch st(2) //004c04c9
        fst dword ptr [esp + 0x48] //004c04cb
        fld dword ptr [esp + 0x5c] //004c04cf
        faddp st(4), st //004c04d3
        fxch st(3) //004c04d5
        fst dword ptr [esp + 0x5c] //004c04d7
        fxch st(1) //004c04db
        fstp dword ptr [esp + 0x22c] //004c04dd
        fxch st(1) //004c04e4
        fstp dword ptr [esp + 0x230] //004c04e6
        fxch st(1) //004c04ed
        fstp dword ptr [esp + 0x234] //004c04ef
        fstp dword ptr [esp + 0x238] //004c04f6
        jmp L_004c0707 //004c04fd
L_004c0502:
        fld dword ptr [esp + 0x84] //004c0502
        fsubr dword ptr [raceFactor_3_1415927f] //004c0509
        fst dword ptr [esp + 0x84] //004c050f
        fstp dword ptr [esp] //004c0516
        call raceSine //004c0519
        fstp dword ptr [esp + 0x64] //004c051e
        fld dword ptr [raceFactor_0_95f] //004c0522
        fmul dword ptr [esp + 0x84] //004c0528
        fstp dword ptr [esp] //004c052f
        call raceSine //004c0532
        fchs //004c0537
        fdiv dword ptr [esp + 0x64] //004c0539
        fld dword ptr [esp + 0x74] //004c053d
        fmul st, st(1) //004c0541
        fstp dword ptr [esp + 0x74] //004c0543
        fld dword ptr [esp + 0x54] //004c0547
        fmul st, st(1) //004c054b
        fstp dword ptr [esp + 0x54] //004c054d
        fld dword ptr [esp + 0x48] //004c0551
        fmul st, st(1) //004c0555
        fstp dword ptr [esp + 0x48] //004c0557
        fld dword ptr [esp + 0x5c] //004c055b
        fmulp st(1), st //004c055f
        fstp dword ptr [esp + 0x5c] //004c0561
        fld dword ptr [esp + 0x84] //004c0565
        fmul dword ptr [raceFactor_0_05f] //004c056c
        fstp dword ptr [esp] //004c0572
        call raceSine //004c0575
        fdiv dword ptr [esp + 0x64] //004c057a
        fld dword ptr [esp + 0x7c] //004c057e
        fmul st, st(1) //004c0582
        fld dword ptr [esp + 0x6c] //004c0584
        fmul st, st(2) //004c0588
        fld dword ptr [esp + 0x88] //004c058a
        fmul st, st(3) //004c0591
        fld dword ptr [esp + 0x3c] //004c0593
        fmulp st(4), st //004c0597
        fld dword ptr [esp + 0x74] //004c0599
        faddp st(3), st //004c059d
        fxch st(2) //004c059f
        fst dword ptr [esp + 0x74] //004c05a1
        fld dword ptr [esp + 0x54] //004c05a5
        faddp st(2), st //004c05a9
        fxch st(1) //004c05ab
        fst dword ptr [esp + 0x54] //004c05ad
        fld dword ptr [esp + 0x48] //004c05b1
        faddp st(3), st //004c05b5
        fxch st(2) //004c05b7
        fst dword ptr [esp + 0x48] //004c05b9
        fld dword ptr [esp + 0x5c] //004c05bd
        faddp st(4), st //004c05c1
        fxch st(3) //004c05c3
        fst dword ptr [esp + 0x5c] //004c05c5
        fxch st(1) //004c05c9
        fstp dword ptr [esp + 0x22c] //004c05cb
        fxch st(1) //004c05d2
        fstp dword ptr [esp + 0x230] //004c05d4
        fxch st(1) //004c05db
        fstp dword ptr [esp + 0x234] //004c05dd
        fstp dword ptr [esp + 0x238] //004c05e4
        jmp L_004c0707 //004c05eb
L_004c05f0:
        fld dword ptr [raceFactor_neg0_95f] //004c05f0
        fld dword ptr [esp + 0x74] //004c05f6
        fmul st, st(1) //004c05fa
        fld dword ptr [esp + 0x54] //004c05fc
        fmul st, st(2) //004c0600
        fld dword ptr [esp + 0x48] //004c0602
        fmul st, st(3) //004c0606
        fld dword ptr [esp + 0x5c] //004c0608
        fmulp st(4), st //004c060c
        fxch st(3) //004c060e
        fstp dword ptr [esp + 0x5c] //004c0610
        fld dword ptr [raceFactor_0_05f] //004c0614
        fld dword ptr [esp + 0x7c] //004c061a
        fmul st, st(1) //004c061e
        faddp st(3), st //004c0620
        fld dword ptr [esp + 0x6c] //004c0622
        fmul st, st(1) //004c0626
        faddp st(2), st //004c0628
        fld dword ptr [esp + 0x88] //004c062a
        fmul st, st(1) //004c0631
        faddp st(4), st //004c0633
        fld dword ptr [esp + 0x3c] //004c0635
        fmulp st(1), st //004c0639
        fxch st(2) //004c063b
        fst dword ptr [esp + 0x74] //004c063d
        fxch st(1) //004c0641
        fst dword ptr [esp + 0x54] //004c0643
        fxch st(3) //004c0647
        fst dword ptr [esp + 0x48] //004c0649
        fld dword ptr [esp + 0x5c] //004c064d
        faddp st(3), st //004c0651
        fxch st(2) //004c0653
        fst dword ptr [esp + 0x5c] //004c0655
        fxch st(1) //004c0659
        fstp dword ptr [esp + 0x22c] //004c065b
        fxch st(2) //004c0662
        fstp dword ptr [esp + 0x230] //004c0664
        fstp dword ptr [esp + 0x234] //004c066b
        fstp dword ptr [esp + 0x238] //004c0672
        jmp L_004c0707 //004c0679
L_004c067e:
        fld dword ptr [raceFactor_0_95f] //004c067e
        fld dword ptr [esp + 0x74] //004c0684
        fmul st, st(1) //004c0688
        fld dword ptr [esp + 0x54] //004c068a
        fmul st, st(2) //004c068e
        fld dword ptr [esp + 0x48] //004c0690
        fmul st, st(3) //004c0694
        fld dword ptr [esp + 0x5c] //004c0696
        fmulp st(4), st //004c069a
        fxch st(3) //004c069c
        fstp dword ptr [esp + 0x5c] //004c069e
        fld dword ptr [raceFactor_0_05f] //004c06a2
        fld dword ptr [esp + 0x7c] //004c06a8
        fmul st, st(1) //004c06ac
        faddp st(3), st //004c06ae
        fld dword ptr [esp + 0x6c] //004c06b0
        fmul st, st(1) //004c06b4
        faddp st(2), st //004c06b6
        fld dword ptr [esp + 0x88] //004c06b8
        fmul st, st(1) //004c06bf
        faddp st(4), st //004c06c1
        fld dword ptr [esp + 0x3c] //004c06c3
        fmulp st(1), st //004c06c7
        fxch st(2) //004c06c9
        fst dword ptr [esp + 0x74] //004c06cb
        fxch st(1) //004c06cf
        fst dword ptr [esp + 0x54] //004c06d1
        fxch st(3) //004c06d5
        fst dword ptr [esp + 0x48] //004c06d7
        fld dword ptr [esp + 0x5c] //004c06db
        faddp st(3), st //004c06df
        fxch st(2) //004c06e1
        fst dword ptr [esp + 0x5c] //004c06e3
        fxch st(1) //004c06e7
        fstp dword ptr [esp + 0x22c] //004c06e9
        fxch st(2) //004c06f0
        fstp dword ptr [esp + 0x230] //004c06f2
        fstp dword ptr [esp + 0x234] //004c06f9
        fstp dword ptr [esp + 0x238] //004c0700
L_004c0707:
        fld dword ptr [esp + 0x74] //004c0707
        fmul st, st //004c070b
        fld dword ptr [esp + 0x54] //004c070d
        fmul st, st //004c0711
        faddp st(1), st //004c0713
        fld dword ptr [esp + 0x48] //004c0715
        fmul st, st //004c0719
        faddp st(1), st //004c071b
        fld dword ptr [esp + 0x5c] //004c071d
        fmul st, st //004c0721
        faddp st(1), st //004c0723
        fsqrt //004c0725
        fcom dword ptr [esp + 0x4c] //004c0727
        fnstsw ax //004c072b
        sahf //004c072d
        je L_004c115d //004c072e
        fld dword ptr [esp + 0x74] //004c0734
        fdiv st, st(1) //004c0738
        fstp dword ptr [esp + 0x4c] //004c073a
        fld dword ptr [esp + 0x54] //004c073e
        fdiv st, st(1) //004c0742
        fstp dword ptr [esp + 0x54] //004c0744
        fld dword ptr [esp + 0x48] //004c0748
        fdiv st, st(1) //004c074c
        fstp dword ptr [esp + 0x48] //004c074e
        fld dword ptr [esp + 0x5c] //004c0752
        fdivrp st(1), st //004c0756
        fstp dword ptr [esp + 0x5c] //004c0758
L_004c075c:
        fld dword ptr [esp + 0x4c] //004c075c
        lea edi, [esp + 0x200] //004c0760
        lea esi, [esp + 0xe0] //004c0767
        fst dword ptr [esp + 0x26c] //004c076e
        mov ecx, ebx //004c0775
        fld dword ptr [esp + 0x54] //004c0777
        fstp dword ptr [esp + 0x270] //004c077b
        fld dword ptr [esp + 0x48] //004c0782
        fstp dword ptr [esp + 0x274] //004c0786
        fld dword ptr [esp + 0x5c] //004c078d
        fstp dword ptr [esp + 0x278] //004c0791
        fstp dword ptr [ebx + 0x128] //004c0798
        mov eax, dword ptr [esp + 0x270] //004c079e
        mov dword ptr [ebx + 0x12c], eax //004c07a5
        mov edx, dword ptr [esp + 0x274] //004c07ab
        lea eax, [esp + 0x1f4] //004c07b2
        mov dword ptr [ebx + 0x130], edx //004c07b9
        mov ebp, dword ptr [esp + 0x278] //004c07bf
        mov dword ptr [ebx + 0x134], ebp //004c07c6
        push esi //004c07cc
        push edi //004c07cd
        push eax //004c07ce
        call followOffset //004c07cf
        lea esi, [ebx + 0x2c] //004c07d4
        lea ebp, [ebx + 0x50] //004c07d7
        mov edx, dword ptr [ebp] //004c07da
        fld dword ptr [esp + 0x1f4] //004c07dd
        fsub dword ptr [ebp] //004c07e4
        fld dword ptr [esp + 0x1f8] //004c07e7
        fxch st(1) //004c07ee
        fmul st, st //004c07f0
        fxch st(1) //004c07f2
        fsub dword ptr [ebp + 4] //004c07f4
        fmul st, st //004c07f7
        faddp st(1), st //004c07f9
        fld dword ptr [esp + 0x1fc] //004c07fb
        fsub dword ptr [ebp + 8] //004c0802
        fmul st, st //004c0805
        faddp st(1), st //004c0807
        fcomp dword ptr [raceFactor_1e04f] //004c0809
        fnstsw ax //004c080f
        sahf //004c0811
        jbe L_004c0c3e //004c0812
        mov edi, dword ptr [esp + 0x1f4] //004c0818
        mov dword ptr [esi + 0x24], edi //004c081f
        mov eax, dword ptr [esp + 0x1f8] //004c0822
        mov dword ptr [esi + 0x28], eax //004c0829
        mov eax, dword ptr [esp + 0x1fc] //004c082c
        mov dword ptr [esi + 0x2c], eax //004c0833
        mov eax, dword ptr [esp + 0x1f4] //004c0836
        mov edx, dword ptr [esp + 0x1f8] //004c083d
        mov ebp, dword ptr [esp + 0x1fc] //004c0844
        fld dword ptr [esp + 0x26c] //004c084b
        fld st //004c0852
        fmul st, st //004c0854
        fld dword ptr [esp + 0x270] //004c0856
        fld st(2) //004c085d
        fld dword ptr [esp + 0x274] //004c085f
        fld st //004c0866
        fxch st(1) //004c0868
        fmul st(2), st //004c086a
        fld dword ptr [esp + 0x278] //004c086c
        fld st //004c0873
        fmul st, st //004c0875
        fxch st(6) //004c0877
        fadd dword ptr [raceFactor_neg0_5f] //004c0879
        fadd st, st(6) //004c087f
        fxch st(1) //004c0881
        fmul st(3), st //004c0883
        fxch st(1) //004c0885
        fmul dword ptr [raceFactor_2_0f] //004c0887
        fstp dword ptr [esp + 0x110] //004c088d
        fld st(6) //004c0894
        fmul st, st(5) //004c0896
        fsub st, st(3) //004c0898
        fmul dword ptr [raceFactor_2_0f] //004c089a
        mov edi, dword ptr [esp + 0x110] //004c08a0
        fstp dword ptr [esp + 0x11c] //004c08a7
        fld st(4) //004c08ae
        fmul st, st(1) //004c08b0
        fadd st(4), st //004c08b2
        fxch st(1) //004c08b4
        fmul st, st(7) //004c08b6
        fxch st(4) //004c08b8
        fmul dword ptr [raceFactor_2_0f] //004c08ba
        fstp dword ptr [esp + 0x128] //004c08c0
        fld st(4) //004c08c7
        fmul st, st(7) //004c08c9
        faddp st(3), st //004c08cb
        fxch st(2) //004c08cd
        fmul dword ptr [raceFactor_2_0f] //004c08cf
        fld st(4) //004c08d5
        fmul st, st //004c08d7
        fxch st(1) //004c08d9
        fstp dword ptr [esp + 0x114] //004c08db
        fxch st(1) //004c08e2
        fmul st(6), st //004c08e4
        fxch st(2) //004c08e6
        fsubp st(6), st //004c08e8
        fadd dword ptr [raceFactor_neg0_5f] //004c08ea
        fadd st, st(4) //004c08f0
        fmul dword ptr [raceFactor_2_0f] //004c08f2
        fstp dword ptr [esp + 0x120] //004c08f8
        fld st(2) //004c08ff
        fmul st, st(1) //004c0901
        fsub st, st(2) //004c0903
        fmul dword ptr [raceFactor_2_0f] //004c0905
        fxch st(1) //004c090b
        fmul st(3), st //004c090d
        fxch st(2) //004c090f
        faddp st(3), st //004c0911
        fstp dword ptr [esp + 0x12c] //004c0913
        fmul st, st //004c091a
        fxch st(3) //004c091c
        fmul dword ptr [raceFactor_2_0f] //004c091e
        fstp dword ptr [esp + 0x118] //004c0924
        fmul dword ptr [raceFactor_2_0f] //004c092b
        fstp dword ptr [esp + 0x124] //004c0931
        fxch st(1) //004c0938
        fadd dword ptr [raceFactor_neg0_5f] //004c093a
        faddp st(1), st //004c0940
        fmul dword ptr [raceFactor_2_0f] //004c0942
        fstp dword ptr [esp + 0x130] //004c0948
        mov dword ptr [esp + 0x134], eax //004c094f
        mov dword ptr [esp + 0x138], edx //004c0956
        mov dword ptr [esp + 0x13c], ebp //004c095d
        mov dword ptr [ebx + 0x2c], edi //004c0964
        mov edi, dword ptr [esp + 0x114] //004c0967
        mov dword ptr [ebx + 0x30], edi //004c096e
        mov edi, dword ptr [esp + 0x118] //004c0971
        mov dword ptr [ebx + 0x34], edi //004c0978
        mov edi, dword ptr [esp + 0x11c] //004c097b
        mov dword ptr [ebx + 0x38], edi //004c0982
        mov edi, dword ptr [esp + 0x120] //004c0985
        mov dword ptr [ebx + 0x3c], edi //004c098c
        mov edi, dword ptr [esp + 0x124] //004c098f
        mov dword ptr [ebx + 0x40], edi //004c0996
        mov edi, dword ptr [esp + 0x128] //004c0999
        mov dword ptr [ebx + 0x44], edi //004c09a0
        mov edi, dword ptr [esp + 0x12c] //004c09a3
        mov dword ptr [ebx + 0x48], edi //004c09aa
        mov edi, dword ptr [esp + 0x130] //004c09ad
        mov dword ptr [ebx + 0x4c], edi //004c09b4
        mov dword ptr [ebx + 0x50], eax //004c09b7
        mov dword ptr [ebx + 0x54], edx //004c09ba
        mov dword ptr [ebx + 0x58], ebp //004c09bd
        fld dword ptr [esi + 0x10] //004c09c0
        fld dword ptr [esi] //004c09c3
        fmul st, st(1) //004c09c5
        fst dword ptr [esp + 0xd8] //004c09c7
        fld dword ptr [esi + 4] //004c09ce
        fld st //004c09d1
        fmul dword ptr [esi + 0x14] //004c09d3
        fst dword ptr [esp + 0xd4] //004c09d6
        fld dword ptr [esi + 0xc] //004c09dd
        fld st //004c09e0
        fmul dword ptr [esi + 0x1c] //004c09e2
        fst dword ptr [esp + 0xd0] //004c09e5
        fld dword ptr [esi + 0x20] //004c09ec
        fmulp st(5), st //004c09ef
        fld dword ptr [esi + 0x18] //004c09f1
        fld st //004c09f4
        fmulp st(4), st //004c09f6
        fxch st(3) //004c09f8
        faddp st(5), st //004c09fa
        fld dword ptr [esi + 8] //004c09fc
        fld st //004c09ff
        fmulp st(2), st //004c0a01
        fxch st(1) //004c0a03
        faddp st(5), st //004c0a05
        fmul st, st(5) //004c0a07
        fmulp st(2), st //004c0a09
        fxch st(1) //004c0a0b
        fsubp st(3), st //004c0a0d
        fld st(1) //004c0a0f
        fmulp st(1), st //004c0a11
        fld st(3) //004c0a13
        fld dword ptr [esi + 0x20] //004c0a15
        fmul st(2), st //004c0a18
        fxch st(2) //004c0a1a
        fsubp st(4), st //004c0a1c
        fld dword ptr [esi + 0x14] //004c0a1e
        fld st //004c0a21
        fxch st(2) //004c0a23
        fmul st, st(3) //004c0a25
        fld dword ptr [esi + 0x1c] //004c0a27
        fmul st(3), st //004c0a2a
        fxch st(5) //004c0a2c
        fchs //004c0a2e
        fxch st(3) //004c0a30
        fmul dword ptr [esi] //004c0a32
        fsubp st(6), st //004c0a34
        fld st(4) //004c0a36
        fmul st, st(2) //004c0a38
        fsubp st(1), st //004c0a3a
        fdiv st, st(5) //004c0a3c
        fst dword ptr [esp + 0xcc] //004c0a3e
        fxch st(2) //004c0a45
        fmul st, st(3) //004c0a47
        fxch st(2) //004c0a49
        fstp dword ptr [esp + 0x14c] //004c0a4b
        fld dword ptr [esi + 8] //004c0a52
        fmul st(4), st //004c0a55
        fxch st(4) //004c0a57
        faddp st(2), st //004c0a59
        fxch st(1) //004c0a5b
        fdiv st, st(4) //004c0a5d
        fxch st(3) //004c0a5f
        fmul st(5), st //004c0a61
        fxch st(3) //004c0a63
        fst dword ptr [esp + 0xc8] //004c0a65
        fstp dword ptr [esp + 0x150] //004c0a6c
        fld dword ptr [esp + 0xd4] //004c0a73
        fsubrp st(5), st //004c0a7a
        fxch st(3) //004c0a7c
        fdiv st(4), st //004c0a7e
        fxch st(4) //004c0a80
        fst dword ptr [esp + 0xd4] //004c0a82
        mov eax, dword ptr [esp + 0x150] //004c0a89
        fstp dword ptr [esp + 0x154] //004c0a90
        fld dword ptr [esi + 0xc] //004c0a97
        fld st //004c0a9a
        fchs //004c0a9c
        fmul st, st(2) //004c0a9e
        fld dword ptr [esi + 0x18] //004c0aa0
        fld st //004c0aa3
        fmul st, st(6) //004c0aa5
        faddp st(2), st //004c0aa7
        fxch st(1) //004c0aa9
        fdiv st, st(6) //004c0aab
        fld st(1) //004c0aad
        fxch st(1) //004c0aaf
        fst dword ptr [esp + 0xc4] //004c0ab1
        fxch st(1) //004c0ab8
        fmul st, st(5) //004c0aba
        fxch st(3) //004c0abc
        fmul st(5), st //004c0abe
        fxch st(1) //004c0ac0
        fstp dword ptr [esp + 0x158] //004c0ac2
        fld dword ptr [esi] //004c0ac9
        fmul st(4), st //004c0acb
        fxch st(3) //004c0acd
        fsubp st(4), st //004c0acf
        fxch st(3) //004c0ad1
        fdiv st, st(6) //004c0ad3
        fst dword ptr [esp + 0x15c] //004c0ad5
        fxch st(2) //004c0adc
        fchs //004c0ade
        fmul st(5), st //004c0ae0
        fxch st(4) //004c0ae2
        faddp st(5), st //004c0ae4
        fxch st(4) //004c0ae6
        fdiv st, st(5) //004c0ae8
        fxch st(1) //004c0aea
        fchs //004c0aec
        fxch st(1) //004c0aee
        fst dword ptr [esp + 0x160] //004c0af0
        fchs //004c0af7
        fld dword ptr [esi + 0x10] //004c0af9
        fmul st, st(5) //004c0afc
        fld dword ptr [esp + 0xd0] //004c0afe
        fsubrp st(1), st //004c0b05
        fdiv st, st(6) //004c0b07
        fst dword ptr [esp + 0x164] //004c0b09
        fchs //004c0b10
        fxch st(4) //004c0b12
        fmul dword ptr [esi + 0x1c] //004c0b14
        fld dword ptr [esi + 4] //004c0b17
        fmul st(6), st //004c0b1a
        fxch st(6) //004c0b1c
        faddp st(1), st //004c0b1e
        fdiv st, st(6) //004c0b20
        fst dword ptr [esp + 0x168] //004c0b22
        fxch st(5) //004c0b29
        fmulp st(3), st //004c0b2b
        fxch st(4) //004c0b2d
        fchs //004c0b2f
        fld dword ptr [esp + 0xd8] //004c0b31
        fsubrp st(3), st //004c0b38
        fxch st(5) //004c0b3a
        fdivp st(2), st //004c0b3c
        fxch st(1) //004c0b3e
        fst dword ptr [esp + 0x16c] //004c0b40
        fchs //004c0b47
        fld dword ptr [esp + 0xcc] //004c0b49
        fchs //004c0b50
        fmul dword ptr [esi + 0x24] //004c0b52
        fld dword ptr [esp + 0xc4] //004c0b55
        fchs //004c0b5c
        fmul dword ptr [esi + 0x28] //004c0b5e
        faddp st(1), st //004c0b61
        fxch st(3) //004c0b63
        fmul dword ptr [esi + 0x2c] //004c0b65
        faddp st(3), st //004c0b68
        fxch st(2) //004c0b6a
        fstp dword ptr [esp + 0x170] //004c0b6c
        fld dword ptr [esp + 0xc8] //004c0b73
        fchs //004c0b7a
        fmul dword ptr [esi + 0x24] //004c0b7c
        fxch st(1) //004c0b7f
        fmul dword ptr [esi + 0x28] //004c0b81
        faddp st(1), st //004c0b84
        fxch st(3) //004c0b86
        fmul dword ptr [esi + 0x2c] //004c0b88
        faddp st(3), st //004c0b8b
        fxch st(2) //004c0b8d
        fstp dword ptr [esp + 0x174] //004c0b8f
        fld dword ptr [esp + 0xd4] //004c0b96
        fchs //004c0b9d
        fmul dword ptr [esi + 0x24] //004c0b9f
        fxch st(1) //004c0ba2
        fmul dword ptr [esi + 0x28] //004c0ba4
        faddp st(1), st //004c0ba7
        fxch st(1) //004c0ba9
        fmul dword ptr [esi + 0x2c] //004c0bab
        faddp st(1), st //004c0bae
        mov esi, dword ptr [esp + 0x14c] //004c0bb0
        fstp dword ptr [esp + 0x178] //004c0bb7
        mov dword ptr [ebx + 0x5c], esi //004c0bbe
        mov dword ptr [ebx + 0x60], eax //004c0bc1
        mov eax, dword ptr [esp + 0x154] //004c0bc4
        mov dword ptr [ebx + 0x64], eax //004c0bcb
        mov eax, dword ptr [esp + 0x158] //004c0bce
        mov dword ptr [ebx + 0x68], eax //004c0bd5
        mov eax, dword ptr [esp + 0x15c] //004c0bd8
        mov dword ptr [ebx + 0x6c], eax //004c0bdf
        mov eax, dword ptr [esp + 0x160] //004c0be2
        mov dword ptr [ebx + 0x70], eax //004c0be9
        mov eax, dword ptr [esp + 0x164] //004c0bec
        mov dword ptr [ebx + 0x74], eax //004c0bf3
        mov eax, dword ptr [esp + 0x168] //004c0bf6
        mov dword ptr [ebx + 0x78], eax //004c0bfd
        mov eax, dword ptr [esp + 0x16c] //004c0c00
        mov dword ptr [ebx + 0x7c], eax //004c0c07
        mov eax, dword ptr [esp + 0x170] //004c0c0a
        mov dword ptr [ebx + 0x80], eax //004c0c11
        mov eax, dword ptr [esp + 0x174] //004c0c17
        mov dword ptr [ebx + 0x84], eax //004c0c1e
        mov eax, dword ptr [esp + 0x178] //004c0c24
        mov dword ptr [ebx + 0x88], eax //004c0c2b
        add esp, 0x29c //004c0c31
        pop ebx //004c0c37
        pop ebp //004c0c38
        pop esi //004c0c39
        pop edi //004c0c3a
        ret 4 //004c0c3b
L_004c0c3e:
        mov dword ptr [esp + 0x17c], edx //004c0c3e
        mov eax, dword ptr [ebx + 0x54] //004c0c45
        lea edi, [esp + 0x1f4] //004c0c48
        mov dword ptr [esp + 0x180], eax //004c0c4f
        mov edx, dword ptr [ebx + 0x58] //004c0c56
        lea eax, [esp + 0x17c] //004c0c59
        mov dword ptr [esp + 0x184], edx //004c0c60
        lea edx, [esp + 0x1b8] //004c0c67
        mov ecx, ebx //004c0c6e
        push dword ptr [esp + 0x2b0] //004c0c70
        push edi //004c0c77
        push eax //004c0c78
        push edx //004c0c79
        call followSpring //004c0c7a
        lea edx, [esp + 0x1b8] //004c0c7f
        lea eax, [esp + 0x1f4] //004c0c86
        mov ecx, ebx //004c0c8d
        push eax //004c0c8f
        push edx //004c0c90
        call avoidChaseVehicles //004c0c91
        lea edx, [esp + 0x1b8] //004c0c96
        lea eax, [esp + 0x1f4] //004c0c9d
        mov ecx, ebx //004c0ca4
        push eax //004c0ca6
        push edx //004c0ca7
        call traceChaseCamera //004c0ca8
        lea edx, [ebx + 0x50] //004c0cad
        mov eax, dword ptr [esp + 0x1b8] //004c0cb0
        mov dword ptr [esp + 0x8c], edx //004c0cb7
        mov dword ptr [edx], eax //004c0cbe
        lea eax, [ebx + 0x54] //004c0cc0
        mov edi, dword ptr [esp + 0x1bc] //004c0cc3
        lea edx, [ebx + 0x58] //004c0cca
        mov dword ptr [eax], edi //004c0ccd
        mov edi, dword ptr [esp + 0x1c0] //004c0ccf
        mov dword ptr [edx], edi //004c0cd6
        fld dword ptr [raceFactor_2_0f] //004c0cd8
        fld dword ptr [ebx + 0x128] //004c0cde
        fld dword ptr [ebx + 0x12c] //004c0ce4
        fld dword ptr [ebx + 0x130] //004c0cea
        fld dword ptr [ebx + 0x134] //004c0cf0
L_004c0cf6:
        mov dword ptr [esp + 0xdc], edx //004c0cf6
        mov edi, dword ptr [ebp] //004c0cfd
        mov ecx, dword ptr [ebp + 4] //004c0d00
        fst dword ptr [esp + 0xd8] //004c0d03
        mov edx, dword ptr [ebp + 8] //004c0d0a
        fld st //004c0d0d
        fmul st, st //004c0d0f
        fld st(4) //004c0d11
        fmul st, st //004c0d13
        fadd dword ptr [raceFactor_neg0_5f] //004c0d15
        fadd st, st(1) //004c0d1b
        fmul st, st(6) //004c0d1d
        fstp dword ptr [esp + 0x188] //004c0d1f
        fld st(2) //004c0d26
        fmul st, st(2) //004c0d28
        fld st(5) //004c0d2a
        fmul st, st(5) //004c0d2c
        fsub st, st(1) //004c0d2e
        fmul st, st(7) //004c0d30
        mov ebp, dword ptr [esp + 0x188] //004c0d32
        fstp dword ptr [esp + 0x194] //004c0d39
        fld st(4) //004c0d40
        fmulp st(3), st //004c0d42
        fld st(5) //004c0d44
        fmul st, st(4) //004c0d46
        fadd st, st(3) //004c0d48
        fmul st, st(7) //004c0d4a
        fstp dword ptr [esp + 0x1a0] //004c0d4c
        fld st(4) //004c0d53
        fmul st, st(6) //004c0d55
        faddp st(1), st //004c0d57
        fmul st, st(6) //004c0d59
        fld st(4) //004c0d5b
        fmul st, st //004c0d5d
        fxch st(1) //004c0d5f
        fstp dword ptr [esp + 0x18c] //004c0d61
        fadd dword ptr [raceFactor_neg0_5f] //004c0d68
        fadd st, st(1) //004c0d6e
        fmul st, st(6) //004c0d70
        fstp dword ptr [esp + 0x198] //004c0d72
        fld st(3) //004c0d79
        fmul st, st(3) //004c0d7b
        fld dword ptr [esp + 0xd8] //004c0d7d
        fmul st, st(6) //004c0d84
        fsub st(1), st //004c0d86
        fxch st(1) //004c0d88
        fmul st, st(7) //004c0d8a
        fxch st(4) //004c0d8c
        fmul st(6), st //004c0d8e
        fxch st(3) //004c0d90
        fsubp st(6), st //004c0d92
        fxch st(3) //004c0d94
        fstp dword ptr [esp + 0x1a4] //004c0d96
        fxch st(4) //004c0d9d
        fmul st, st(5) //004c0d9f
        fxch st(1) //004c0da1
        fmul st(3), st //004c0da3
        fxch st(1) //004c0da5
        fstp dword ptr [esp + 0x190] //004c0da7
        fxch st(1) //004c0dae
        faddp st(2), st //004c0db0
        fxch st(1) //004c0db2
        fmul st, st(3) //004c0db4
        fstp dword ptr [esp + 0x19c] //004c0db6
        fmul st, st //004c0dbd
        fadd dword ptr [raceFactor_neg0_5f] //004c0dbf
        faddp st(1), st //004c0dc5
        fmulp st(1), st //004c0dc7
        fstp dword ptr [esp + 0x1a8] //004c0dc9
        mov dword ptr [esp + 0x1ac], edi //004c0dd0
        mov dword ptr [esp + 0x1b0], ecx //004c0dd7
        mov dword ptr [esp + 0x1b4], edx //004c0dde
        mov dword ptr [ebx + 0x2c], ebp //004c0de5
        mov ebp, dword ptr [esp + 0x18c] //004c0de8
        mov dword ptr [ebx + 0x30], ebp //004c0def
        mov ebp, dword ptr [esp + 0x190] //004c0df2
        mov dword ptr [ebx + 0x34], ebp //004c0df9
        mov ebp, dword ptr [esp + 0x194] //004c0dfc
        mov dword ptr [ebx + 0x38], ebp //004c0e03
        mov ebp, dword ptr [esp + 0x198] //004c0e06
        mov dword ptr [ebx + 0x3c], ebp //004c0e0d
        mov ebp, dword ptr [esp + 0x19c] //004c0e10
        mov dword ptr [ebx + 0x40], ebp //004c0e17
        mov ebp, dword ptr [esp + 0x1a0] //004c0e1a
        mov dword ptr [ebx + 0x44], ebp //004c0e21
        mov ebp, dword ptr [esp + 0x1a4] //004c0e24
        mov dword ptr [ebx + 0x48], ebp //004c0e2b
        mov ebp, dword ptr [esp + 0x1a8] //004c0e2e
        mov dword ptr [ebx + 0x4c], ebp //004c0e35
        mov dword ptr [ebx + 0x50], edi //004c0e38
        mov dword ptr [ebx + 0x54], ecx //004c0e3b
        mov dword ptr [ebx + 0x58], edx //004c0e3e
        fld dword ptr [esi + 0x10] //004c0e41
        mov edx, dword ptr [esp + 0xdc] //004c0e44
        fld dword ptr [esi] //004c0e4b
        fmul st, st(1) //004c0e4d
        fst dword ptr [esp + 0xd8] //004c0e4f
        fld dword ptr [esi + 4] //004c0e56
        fld st //004c0e59
        fmul dword ptr [esi + 0x14] //004c0e5b
        fst dword ptr [esp + 0xd4] //004c0e5e
        fld dword ptr [esi + 0xc] //004c0e65
        fld st //004c0e68
        fmul dword ptr [esi + 0x1c] //004c0e6a
        fst dword ptr [esp + 0xd0] //004c0e6d
        fld dword ptr [esi + 0x20] //004c0e74
        fmulp st(5), st //004c0e77
        fld dword ptr [esi + 0x18] //004c0e79
        fld st //004c0e7c
        fmulp st(4), st //004c0e7e
        fxch st(3) //004c0e80
        faddp st(5), st //004c0e82
        fld dword ptr [esi + 8] //004c0e84
        fld st //004c0e87
        fmulp st(2), st //004c0e89
        fxch st(1) //004c0e8b
        faddp st(5), st //004c0e8d
        fmul st, st(5) //004c0e8f
        fmulp st(2), st //004c0e91
        fxch st(1) //004c0e93
        fsubp st(3), st //004c0e95
        fld st(1) //004c0e97
        fmulp st(1), st //004c0e99
        fld st(3) //004c0e9b
        fld dword ptr [esi + 0x20] //004c0e9d
        fmul st(2), st //004c0ea0
        fxch st(2) //004c0ea2
        fsubp st(4), st //004c0ea4
        fld dword ptr [esi + 0x14] //004c0ea6
        fld st //004c0ea9
        fxch st(2) //004c0eab
        fmul st, st(3) //004c0ead
        fld dword ptr [esi + 0x1c] //004c0eaf
        fmul st(3), st //004c0eb2
        fxch st(5) //004c0eb4
        fchs //004c0eb6
        fxch st(3) //004c0eb8
        fmul dword ptr [esi] //004c0eba
        fsubp st(6), st //004c0ebc
        fld st(4) //004c0ebe
        fmul st, st(2) //004c0ec0
        fsubp st(1), st //004c0ec2
        fdiv st, st(5) //004c0ec4
        fst dword ptr [esp + 0xcc] //004c0ec6
        fxch st(2) //004c0ecd
        fmul st, st(3) //004c0ecf
        fxch st(2) //004c0ed1
        fstp dword ptr [esp + 0x1c4] //004c0ed3
        fld dword ptr [esi + 8] //004c0eda
        fmul st(4), st //004c0edd
        fxch st(4) //004c0edf
        faddp st(2), st //004c0ee1
        fxch st(1) //004c0ee3
        fdiv st, st(4) //004c0ee5
        fxch st(3) //004c0ee7
        fmul st(5), st //004c0ee9
        fxch st(3) //004c0eeb
        fst dword ptr [esp + 0xc8] //004c0eed
        fstp dword ptr [esp + 0x1c8] //004c0ef4
        fld dword ptr [esp + 0xd4] //004c0efb
        fsubrp st(5), st //004c0f02
        fxch st(3) //004c0f04
        fdiv st(4), st //004c0f06
        fxch st(4) //004c0f08
        fst dword ptr [esp + 0xd4] //004c0f0a
        fstp dword ptr [esp + 0x1cc] //004c0f11
        fld dword ptr [esi + 0xc] //004c0f18
        fld st //004c0f1b
        fchs //004c0f1d
        fmul st, st(2) //004c0f1f
        fld dword ptr [esi + 0x18] //004c0f21
        fld st //004c0f24
        fmul st, st(6) //004c0f26
        faddp st(2), st //004c0f28
        fxch st(1) //004c0f2a
        fdiv st, st(6) //004c0f2c
        fld st(1) //004c0f2e
        fmul st, st(5) //004c0f30
        fxch st(1) //004c0f32
        fst dword ptr [esp + 0xc4] //004c0f34
        fxch st(3) //004c0f3b
        fmul st(5), st //004c0f3d
        fxch st(3) //004c0f3f
        fstp dword ptr [esp + 0x1d0] //004c0f41
        fld dword ptr [esi] //004c0f48
        fmul st(4), st //004c0f4a
        fxch st(1) //004c0f4c
        fsubp st(4), st //004c0f4e
        fxch st(3) //004c0f50
        fdiv st, st(6) //004c0f52
        fst dword ptr [esp + 0x1d4] //004c0f54
        fxch st(3) //004c0f5b
        fchs //004c0f5d
        fmul st(5), st //004c0f5f
        fxch st(4) //004c0f61
        faddp st(5), st //004c0f63
        fxch st(4) //004c0f65
        fdiv st, st(5) //004c0f67
        fxch st(2) //004c0f69
        fchs //004c0f6b
        fxch st(2) //004c0f6d
        fst dword ptr [esp + 0x1d8] //004c0f6f
        fchs //004c0f76
        fld dword ptr [esi + 0x10] //004c0f78
        fmul st, st(5) //004c0f7b
        fld dword ptr [esp + 0xd0] //004c0f7d
        fsubrp st(1), st //004c0f84
        fdiv st, st(6) //004c0f86
        fst dword ptr [esp + 0x1dc] //004c0f88
        fchs //004c0f8f
        fxch st(4) //004c0f91
        fmul dword ptr [esi + 0x1c] //004c0f93
        fld dword ptr [esi + 4] //004c0f96
        fmul st(6), st //004c0f99
        fxch st(6) //004c0f9b
        faddp st(1), st //004c0f9d
        fdiv st, st(6) //004c0f9f
        fst dword ptr [esp + 0x1e0] //004c0fa1
        fxch st(5) //004c0fa8
        fmulp st(2), st //004c0faa
        mov esi, dword ptr [esp + 0x8c] //004c0fac
        fld dword ptr [esp + 0xd8] //004c0fb3
        fsubrp st(2), st //004c0fba
        fxch st(5) //004c0fbc
        fdivp st(1), st //004c0fbe
        fst dword ptr [esp + 0x1e4] //004c0fc0
        fxch st(3) //004c0fc7
        fchs //004c0fc9
        fxch st(3) //004c0fcb
        fchs //004c0fcd
        fld dword ptr [esp + 0xcc] //004c0fcf
        fchs //004c0fd6
        fmul dword ptr [esi] //004c0fd8
        fld dword ptr [esp + 0xc4] //004c0fda
        fchs //004c0fe1
        fmul dword ptr [eax] //004c0fe3
        faddp st(1), st //004c0fe5
        fxch st(3) //004c0fe7
        fmul dword ptr [edx] //004c0fe9
        faddp st(3), st //004c0feb
        fxch st(2) //004c0fed
        fstp dword ptr [esp + 0x1e8] //004c0fef
        fld dword ptr [esp + 0xc8] //004c0ff6
        fchs //004c0ffd
        fmul dword ptr [esi] //004c0fff
        fxch st(1) //004c1001
        fmul dword ptr [eax] //004c1003
        faddp st(1), st //004c1005
        fxch st(2) //004c1007
        fmul dword ptr [edx] //004c1009
        faddp st(2), st //004c100b
        fxch st(1) //004c100d
        fstp dword ptr [esp + 0x1ec] //004c100f
        fld dword ptr [esp + 0xd4] //004c1016
        fchs //004c101d
        fmul dword ptr [esi] //004c101f
        fxch st(2) //004c1021
        fmul dword ptr [eax] //004c1023
        faddp st(2), st //004c1025
        mov eax, dword ptr [esp + 0x1c4] //004c1027
        fmul dword ptr [edx] //004c102e
        faddp st(1), st //004c1030
        fstp dword ptr [esp + 0x1f0] //004c1032
        mov dword ptr [ebx + 0x5c], eax //004c1039
        mov eax, dword ptr [esp + 0x1c8] //004c103c
        mov dword ptr [ebx + 0x60], eax //004c1043
        mov eax, dword ptr [esp + 0x1cc] //004c1046
        mov dword ptr [ebx + 0x64], eax //004c104d
        mov eax, dword ptr [esp + 0x1d0] //004c1050
        mov dword ptr [ebx + 0x68], eax //004c1057
        mov eax, dword ptr [esp + 0x1d4] //004c105a
        mov dword ptr [ebx + 0x6c], eax //004c1061
        mov eax, dword ptr [esp + 0x1d8] //004c1064
        mov dword ptr [ebx + 0x70], eax //004c106b
        mov eax, dword ptr [esp + 0x1dc] //004c106e
        mov dword ptr [ebx + 0x74], eax //004c1075
        mov eax, dword ptr [esp + 0x1e0] //004c1078
        mov dword ptr [ebx + 0x78], eax //004c107f
        mov eax, dword ptr [esp + 0x1e4] //004c1082
        mov dword ptr [ebx + 0x7c], eax //004c1089
        mov eax, dword ptr [esp + 0x1e8] //004c108c
        mov dword ptr [ebx + 0x80], eax //004c1093
        mov eax, dword ptr [esp + 0x1ec] //004c1099
        mov dword ptr [ebx + 0x84], eax //004c10a0
        mov eax, dword ptr [esp + 0x1f0] //004c10a6
        mov dword ptr [ebx + 0x88], eax //004c10ad
        add esp, 0x29c //004c10b3
        pop ebx //004c10b9
        pop ebp //004c10ba
        pop esi //004c10bb
        pop edi //004c10bc
        ret 4 //004c10bd
L_004c10c0:
        fstp st //004c10c0
        fstp dword ptr [ebx + 0x110] //004c10c2
        jmp L_004bec14 //004c10c8
L_004c10cd:
        mov ebx, dword ptr [esp + 0x24] //004c10cd
        lea esi, [ecx + ecx] //004c10d1
        add esi, esi //004c10d4
        sub esi, ecx //004c10d6
        add esi, esi //004c10d8
        mov ebp, dword ptr [edx] //004c10da
        mov edx, dword ptr [ebp + esi*8] //004c10dc
        mov dword ptr [esp + 0x200], edx //004c10e0
        mov eax, dword ptr [ebp + esi*8 + 4] //004c10e7
        mov dword ptr [esp + 0x204], eax //004c10eb
        mov edi, dword ptr [ebp + esi*8 + 8] //004c10f2
        mov dword ptr [esp + 0x208], edi //004c10f6
        jmp L_004bed9b //004c10fd
L_004c1102:
        mov ebx, dword ptr [esp + 0x24] //004c1102
        add ecx, ecx //004c1106
        add ecx, ecx //004c1108
        add ecx, ecx //004c110a
        mov esi, dword ptr [edx] //004c110c
        mov eax, dword ptr [esi + ecx*8 + 0x10] //004c110e
        fld dword ptr [esi + ecx*8 + 0x10] //004c1112
        fstp qword ptr [esp + 0x74] //004c1116
        mov dword ptr [esp + 0x26c], eax //004c111a
        mov edx, dword ptr [esi + ecx*8 + 0x14] //004c1121
        fld dword ptr [esi + ecx*8 + 0x14] //004c1125
        fstp dword ptr [esp + 0x88] //004c1129
        mov dword ptr [esp + 0x270], edx //004c1130
        mov ebp, dword ptr [esi + ecx*8 + 0x18] //004c1137
        fld dword ptr [esi + ecx*8 + 0x18] //004c113b
        fstp qword ptr [esp + 0x54] //004c113f
        mov dword ptr [esp + 0x274], ebp //004c1143
        fld dword ptr [esi + ecx*8 + 0x1c] //004c114a
        fstp qword ptr [esp + 0x64] //004c114e
        fld dword ptr [raceFactor_2_0f] //004c1152
        jmp L_004bfb36 //004c1158
L_004c115d:
        fstp st //004c115d
        fld dword ptr [raceFactor_0_0f] //004c115f
        fstp dword ptr [esp + 0x54] //004c1165
        fld dword ptr [raceFactor_0_0f] //004c1169
        fstp dword ptr [esp + 0x48] //004c116f
        fld dword ptr [raceFactor_0_0f] //004c1173
        fstp dword ptr [esp + 0x5c] //004c1179
        jmp L_004c075c //004c117d
L_004c1182:
        mov esi, dword ptr [edx] //004c1182
        mov eax, dword ptr [esi + 0x10] //004c1184
        fld dword ptr [esi + 0x10] //004c1187
        fstp qword ptr [esp + 0x74] //004c118a
        mov dword ptr [esp + 0x26c], eax //004c118e
        mov edx, dword ptr [esi + 0x14] //004c1195
        fld dword ptr [esi + 0x14] //004c1198
        fstp dword ptr [esp + 0x88] //004c119b
        mov dword ptr [esp + 0x270], edx //004c11a2
        mov ebp, dword ptr [esi + 0x18] //004c11a9
        fld dword ptr [esi + 0x18] //004c11ac
        fstp qword ptr [esp + 0x54] //004c11af
        mov dword ptr [esp + 0x274], ebp //004c11b3
        fld dword ptr [esi + 0x1c] //004c11ba
        fstp qword ptr [esp + 0x64] //004c11bd
        fld dword ptr [raceFactor_2_0f] //004c11c1
        jmp L_004bfb36 //004c11c7
L_004c11cc:
        mov ebp, dword ptr [edx] //004c11cc
        mov eax, dword ptr [ebp] //004c11ce
        mov dword ptr [esp + 0x200], eax //004c11d1
        mov edx, dword ptr [ebp + 4] //004c11d8
        mov dword ptr [esp + 0x204], edx //004c11db
        mov esi, dword ptr [ebp + 8] //004c11e2
        mov dword ptr [esp + 0x208], esi //004c11e5
        jmp L_004bed9b //004c11ec
L_004c11f1:
        add esp, 0x29c //004c11f1
        pop ebx //004c11f7
        pop ebp //004c11f8
        pop esi //004c11f9
        pop edi //004c11fa
        ret 4 //004c11fb
    }
}


extern "C" __declspec(naked) void raceMethod_006890d8() {
    __asm {
        push ebp //006890d8
        mov ebp, esp //006890d9
        push -1 //006890db
        push 0 //006890dd
        xor eax, eax //006890e2
        push eax //006890e8
        sub esp, 0xb4 //006890f0
        mov dword ptr [ebp - 0x10], esp //006890f6
        mov dword ptr [ebp - 0x38], edi //006890f9
        mov dword ptr [ebp - 0x34], esi //006890fc
        mov dword ptr [ebp - 0x30], ebx //006890ff
        mov dword ptr [ebp - 0x1c], ecx //00689102
        mov ecx, dword ptr [ebp + 0x10] //00689105
        test ecx, ecx //00689108
        mov dword ptr [ebp - 0x8c], ecx //0068910a
        je L_0068911b //00689110
        call retainObject //00689116
L_0068911b:
        mov dword ptr [ebp - 4], 0 //0068911b
        mov eax, dword ptr [ebp - 0x1c] //00689122
        mov ebx, dword ptr [eax + 0xc] //00689125
        mov ecx, dword ptr [ebp - 0x8c] //00689128
        mov dword ptr [eax + 0xc], ecx //0068912e
        test ecx, ecx //00689131
        je L_0068913a //00689133
        call retainObject //00689135
L_0068913a:
        test ebx, ebx //0068913a
        je L_00689145 //0068913c
        mov ecx, ebx //0068913e
        call releaseObject //00689140
L_00689145:
        mov dword ptr [ebp - 4], 0xffffffff //00689145
        mov ecx, dword ptr [ebp - 0x8c] //0068914c
        test ecx, ecx //00689152
        mov dword ptr [ebp - 0x8c], 0 //00689154
        je L_00689165 //0068915e
        call releaseObject //00689160
L_00689165:
        mov eax, dword ptr [ebp + 0x14] //00689165
        test eax, eax //00689168
        mov dword ptr [ebp - 0x90], eax //0068916a
        je L_0068917e //00689170
        mov ecx, dword ptr [ebp + 0x14] //00689176
        call retainObject //00689179
L_0068917e:
        mov dword ptr [ebp - 4], 1 //0068917e
        mov eax, dword ptr [ebp - 0x1c] //00689185
        mov ebx, dword ptr [eax + 0x10] //00689188
        mov ecx, dword ptr [ebp - 0x90] //0068918b
        mov dword ptr [eax + 0x10], ecx //00689191
        test ecx, ecx //00689194
        je L_0068919d //00689196
        call retainObject //00689198
L_0068919d:
        test ebx, ebx //0068919d
        je L_006891a8 //0068919f
        mov ecx, ebx //006891a1
        call releaseObject //006891a3
L_006891a8:
        mov dword ptr [ebp - 4], 0xffffffff //006891a8
        mov ecx, dword ptr [ebp - 0x90] //006891af
        test ecx, ecx //006891b5
        mov dword ptr [ebp - 0x90], 0 //006891b7
        je L_006891c8 //006891c1
        call releaseObject //006891c3
L_006891c8:
        mov eax, dword ptr [ebp + 0x18] //006891c8
        test eax, eax //006891cb
        mov dword ptr [ebp - 0x94], eax //006891cd
        je L_006891e1 //006891d3
        mov ecx, dword ptr [ebp + 0x18] //006891d9
        call retainObject //006891dc
L_006891e1:
        mov dword ptr [ebp - 4], 2 //006891e1
        mov eax, dword ptr [ebp - 0x1c] //006891e8
        mov ebx, dword ptr [eax + 0x14] //006891eb
        mov ecx, dword ptr [ebp - 0x94] //006891ee
        mov dword ptr [eax + 0x14], ecx //006891f4
        test ecx, ecx //006891f7
        je L_00689200 //006891f9
        call retainObject //006891fb
L_00689200:
        test ebx, ebx //00689200
        je L_0068920b //00689202
        mov ecx, ebx //00689204
        call releaseObject //00689206
L_0068920b:
        mov dword ptr [ebp - 4], 0xffffffff //0068920b
        mov ecx, dword ptr [ebp - 0x94] //00689212
        test ecx, ecx //00689218
        mov dword ptr [ebp - 0x94], 0 //0068921a
        je L_0068922b //00689224
        call releaseObject //00689226
L_0068922b:
        mov ecx, dword ptr [ebp + 8] //0068922b
        mov edx, dword ptr [ecx] //0068922e
        lea eax, [ebp - 0x48] //00689230
        push 4 //00689233
        push eax //00689235
        call dword ptr [edx + 4] //00689236
        mov eax, dword ptr [ebp - 0x48] //00689239
        cmp eax, 0x30737264 //0068923c
        je L_00689284 //00689241
        cmp eax, 0x31737264 //00689243
        je L_00689284 //00689248
        cmp eax, 0x32737264 //0068924a
        je L_00689284 //0068924f
        mov ecx, dword ptr [ebp + 8] //00689251
        mov eax, dword ptr [ecx] //00689254
        call dword ptr [eax + 0xc] //00689256
        mov dword ptr [ebp - 0xc0], offset raceText_prog_engine_core_DynSceneRes_cpp //00689259
        mov dword ptr [ebp - 0xbc], 0x170 //00689263
        mov dword ptr [ebp - 0xb8], eax //0068926d
        lea eax, [ebp - 0xc0] //00689273
        push 2 //00689279
        push eax //0068927e
        call raceRaise //0068927f
L_00689284:
        mov ecx, dword ptr [ebp + 8] //00689284
        mov edx, dword ptr [ecx] //00689287
        lea eax, [ebp - 0x9c] //00689289
        push 4 //0068928f
        push eax //00689291
        call dword ptr [edx + 4] //00689292
        mov eax, dword ptr [ebp - 0x9c] //00689295
        mov edx, dword ptr [ebp - 0x1c] //0068929b
        cmp eax, dword ptr [edx + 0x18] //0068929e
        mov dword ptr [ebp - 0x24], eax //006892a1
        jg L_006893d1 //006892a4
        mov ecx, edx //006892aa
        mov ecx, dword ptr [ecx + 0x1c] //006892ac
        cmp ecx, eax //006892af
        jge L_00689335 //006892b1
        cmp ecx, eax //006892b7
        jge L_0068a086 //006892b9
L_006892bf:
        lea edx, [ecx + ecx] //006892bf
        add edx, edx //006892c2
        add edx, edx //006892c4
        sub edx, ecx //006892c6
        lea ebx, [edx + edx] //006892c8
        add ebx, ebx //006892cb
        add ebx, ebx //006892cd
        mov eax, dword ptr [ebp - 0x1c] //006892cf
        mov eax, dword ptr [eax + 0x20] //006892d2
        add ebx, eax //006892d5
        je L_00689328 //006892d7
        mov dword ptr [ebp - 4], 7 //006892d9
        mov ebx, dword ptr [raceEditor + 0x4430] //006892e0
        xor edi, edi //006892e6
        mov dword ptr [eax + edx*8 + 8], edi //006892e8
        mov dword ptr [eax + edx*8 + 4], edi //006892ec
        mov dword ptr [eax + edx*8], edi //006892f0
        mov esi, dword ptr [raceEditor + 0x4430] //006892f3
        mov dword ptr [eax + edx*8 + 0xc], ebx //006892f9
        mov dword ptr [eax + edx*8 + 0x18], edi //006892fd
        mov dword ptr [eax + edx*8 + 0x14], edi //00689301
        mov dword ptr [eax + edx*8 + 0x10], edi //00689305
        mov dword ptr [eax + edx*8 + 0x1c], esi //00689309
        mov dword ptr [eax + edx*8 + 0x24], edi //0068930d
        mov dword ptr [eax + edx*8 + 0x28], edi //00689311
        mov dword ptr [eax + edx*8 + 0x2c], edi //00689315
        mov dword ptr [eax + edx*8 + 0x30], edi //00689319
        mov dword ptr [eax + edx*8 + 0x34], edi //0068931d
        mov dword ptr [ebp - 4], 0xffffffff //00689321
L_00689328:
        inc ecx //00689328
        mov eax, dword ptr [ebp - 0x24] //00689329
        cmp ecx, eax //0068932c
        jl L_006892bf //0068932e
        jmp L_0068a086 //00689330
L_00689335:
        cmp eax, ecx //00689335
        mov dword ptr [ebp - 0x20], eax //00689337
        jge L_0068a086 //0068933a
L_00689340:
        mov eax, dword ptr [ebp - 0x20] //00689340
        lea ecx, [eax + eax] //00689343
        add ecx, ecx //00689346
        add ecx, ecx //00689348
        sub ecx, eax //0068934a
        add ecx, ecx //0068934c
        add ecx, ecx //0068934e
        add ecx, ecx //00689350
        mov edx, dword ptr [ebp - 0x1c] //00689352
        add ecx, dword ptr [edx + 0x20] //00689355
        mov dword ptr [ebp - 0x80], ecx //00689358
        mov dword ptr [ebp - 4], 3 //0068935b
        mov dword ptr [ebp - 4], 4 //00689362
        mov dword ptr [ebp - 4], 3 //00689369
        mov edx, dword ptr [ebp - 0x80] //00689370
        xor eax, eax //00689373
        cmp dword ptr [edx + 0x14], 0 //00689375
        mov dword ptr [ebp - 0x28], edx //00689379
        mov dword ptr [ebp - 0x2c], eax //0068937c
        jle L_0068a094 //0068937f
L_00689385:
        mov eax, dword ptr [ebp - 0x2c] //00689385
        lea edx, [eax + eax] //00689388
        add edx, edx //0068938b
        lea esi, [edx + edx] //0068938d
        add esi, edx //00689390
        mov ecx, dword ptr [ebp - 0x28] //00689392
        add esi, dword ptr [ecx + 0x18] //00689395
        mov dword ptr [ebp - 0x58], esi //00689398
        mov dword ptr [ebp - 4], 5 //0068939b
        mov dword ptr [ebp - 4], 3 //006893a2
        mov eax, dword ptr [ebp - 0x58] //006893a9
        mov ecx, dword ptr [eax] //006893ac
        test ecx, ecx //006893ae
        mov dword ptr [eax], 0 //006893b0
        je L_006893bd //006893b6
        call releaseObject //006893b8
L_006893bd:
        mov eax, dword ptr [ebp - 0x2c] //006893bd
        inc eax //006893c0
        mov edx, dword ptr [ebp - 0x28] //006893c1
        mov dword ptr [ebp - 0x2c], eax //006893c4
        cmp eax, dword ptr [edx + 0x14] //006893c7
        jl L_00689385 //006893ca
        jmp L_0068a094 //006893cc
L_006893d1:
        mov ebx, edx //006893d1
        mov ecx, dword ptr [ebx + 0x24] //006893d3
        mov dword ptr [ebp - 0x2c], ecx //006893d6
        lea edx, [eax + eax] //006893d9
        add edx, edx //006893dc
        add edx, edx //006893de
        sub edx, eax //006893e0
        add edx, edx //006893e2
        add edx, edx //006893e4
        add edx, edx //006893e6
        mov esi, dword ptr [ecx] //006893e8
        push edx //006893ea
        push dword ptr [ebx + 0x20] //006893eb
        call dword ptr [esi + 0x20] //006893ee
        mov ebx, eax //006893f1
        mov ecx, dword ptr [ebp - 0x2c] //006893f3
        mov edx, dword ptr [ecx] //006893f6
        push ebx //006893f8
        call dword ptr [edx + 8] //006893f9
        mov edx, eax //006893fc
        test ebx, ebx //006893fe
        je L_0068a12f //00689400
        shr edx, 3 //00689406
        mov eax, 0x24924925 //00689409
        mov ecx, dword ptr [ebp - 0x1c] //0068940e
        mul edx //00689411
        mov eax, dword ptr [ecx + 0x1c] //00689413
        mov dword ptr [ecx + 0x18], edx //00689416
        mov esi, dword ptr [ebp - 0x24] //00689419
        cmp eax, esi //0068941c
        mov dword ptr [ecx + 0x20], ebx //0068941e
        jge L_00689488 //00689421
        mov edx, esi //00689423
        cmp eax, edx //00689425
        jge L_006895be //00689427
L_0068942d:
        lea esi, [eax + eax] //0068942d
        add esi, esi //00689430
        add esi, esi //00689432
        sub esi, eax //00689434
        add esi, esi //00689436
        add esi, esi //00689438
        add esi, esi //0068943a
        add esi, ebx //0068943c
        je L_00689474 //0068943e
        mov edx, dword ptr [raceEditor + 0x4430] //00689440
        xor ebx, ebx //00689446
        mov dword ptr [esi + 8], ebx //00689448
        mov dword ptr [esi + 4], ebx //0068944b
        mov dword ptr [esi], ebx //0068944e
        mov ecx, dword ptr [raceEditor + 0x4430] //00689450
        mov dword ptr [esi + 0xc], edx //00689456
        mov dword ptr [esi + 0x18], ebx //00689459
        mov dword ptr [esi + 0x14], ebx //0068945c
        mov dword ptr [esi + 0x10], ebx //0068945f
        mov dword ptr [esi + 0x1c], ecx //00689462
        mov dword ptr [esi + 0x24], ebx //00689465
        mov dword ptr [esi + 0x28], ebx //00689468
        mov dword ptr [esi + 0x2c], ebx //0068946b
        mov dword ptr [esi + 0x30], ebx //0068946e
        mov dword ptr [esi + 0x34], ebx //00689471
L_00689474:
        inc eax //00689474
        mov edx, dword ptr [ebp - 0x24] //00689475
        cmp eax, edx //00689478
        jge L_006895be //0068947a
        mov edx, dword ptr [ebp - 0x1c] //00689480
        mov ebx, dword ptr [edx + 0x20] //00689483
        jmp L_0068942d //00689486
L_00689488:
        mov edx, esi //00689488
        cmp edx, eax //0068948a
        mov dword ptr [ebp - 0x28], edx //0068948c
        jge L_006895be //0068948f
L_00689495:
        mov edx, dword ptr [ebp - 0x28] //00689495
        lea ecx, [edx + edx] //00689498
        add ecx, ecx //0068949b
        add ecx, ecx //0068949d
        sub ecx, edx //0068949f
        add ecx, ecx //006894a1
        add ecx, ecx //006894a3
        add ecx, ecx //006894a5
        add ecx, ebx //006894a7
        mov dword ptr [ebp - 0x98], ecx //006894a9
        mov dword ptr [ebp - 4], 8 //006894af
        mov dword ptr [ebp - 4], 9 //006894b6
        mov dword ptr [ebp - 4], 8 //006894bd
        mov edx, dword ptr [ebp - 0x98] //006894c4
        xor eax, eax //006894ca
        cmp dword ptr [edx + 0x14], 0 //006894cc
        mov dword ptr [ebp - 0x20], edx //006894d0
        mov dword ptr [ebp - 0x2c], eax //006894d3
        jle L_0068951f //006894d6
L_006894d8:
        mov eax, dword ptr [ebp - 0x2c] //006894d8
        lea edx, [eax + eax] //006894db
        add edx, edx //006894de
        lea esi, [edx + edx] //006894e0
        add esi, edx //006894e3
        mov ecx, dword ptr [ebp - 0x20] //006894e5
        add esi, dword ptr [ecx + 0x18] //006894e8
        mov dword ptr [ebp - 0x70], esi //006894eb
        mov dword ptr [ebp - 4], 0xa //006894ee
        mov dword ptr [ebp - 4], 8 //006894f5
        mov eax, dword ptr [ebp - 0x70] //006894fc
        mov ecx, dword ptr [eax] //006894ff
        test ecx, ecx //00689501
        mov dword ptr [eax], 0 //00689503
        je L_00689510 //00689509
        call releaseObject //0068950b
L_00689510:
        mov eax, dword ptr [ebp - 0x2c] //00689510
        inc eax //00689513
        mov edx, dword ptr [ebp - 0x20] //00689514
        mov dword ptr [ebp - 0x2c], eax //00689517
        cmp eax, dword ptr [edx + 0x14] //0068951a
        jl L_006894d8 //0068951d
L_0068951f:
        mov eax, edx //0068951f
        mov edx, dword ptr [eax + 0x18] //00689521
        test edx, edx //00689524
        je L_00689531 //00689526
        mov ecx, dword ptr [eax + 0x1c] //00689528
        mov ebx, dword ptr [ecx] //0068952b
        push edx //0068952d
        call dword ptr [ebx + 0x24] //0068952e
L_00689531:
        mov dword ptr [ebp - 4], 0xffffffff //00689531
        mov edx, dword ptr [ebp - 0x98] //00689538
        xor eax, eax //0068953e
        cmp dword ptr [edx + 4], 0 //00689540
        mov dword ptr [ebp - 0x20], edx //00689544
        mov dword ptr [ebp - 0x2c], eax //00689547
        jle L_00689593 //0068954a
L_0068954c:
        mov eax, dword ptr [ebp - 0x2c] //0068954c
        lea edx, [eax + eax] //0068954f
        add edx, edx //00689552
        lea esi, [edx + edx] //00689554
        add esi, edx //00689557
        mov ecx, dword ptr [ebp - 0x20] //00689559
        add esi, dword ptr [ecx + 8] //0068955c
        mov dword ptr [ebp - 0x78], esi //0068955f
        mov dword ptr [ebp - 4], 0xb //00689562
        mov dword ptr [ebp - 4], 0xffffffff //00689569
        mov eax, dword ptr [ebp - 0x78] //00689570
        mov ecx, dword ptr [eax] //00689573
        test ecx, ecx //00689575
        mov dword ptr [eax], 0 //00689577
        je L_00689584 //0068957d
        call releaseObject //0068957f
L_00689584:
        mov eax, dword ptr [ebp - 0x2c] //00689584
        inc eax //00689587
        mov edx, dword ptr [ebp - 0x20] //00689588
        mov dword ptr [ebp - 0x2c], eax //0068958b
        cmp eax, dword ptr [edx + 4] //0068958e
        jl L_0068954c //00689591
L_00689593:
        mov eax, edx //00689593
        mov edx, dword ptr [eax + 8] //00689595
        test edx, edx //00689598
        je L_006895a5 //0068959a
        mov ecx, dword ptr [eax + 0xc] //0068959c
        mov ebx, dword ptr [ecx] //0068959f
        push edx //006895a1
        call dword ptr [ebx + 0x24] //006895a2
L_006895a5:
        mov eax, dword ptr [ebp - 0x28] //006895a5
        inc eax //006895a8
        mov edx, dword ptr [ebp - 0x1c] //006895a9
        mov dword ptr [ebp - 0x28], eax //006895ac
        cmp eax, dword ptr [edx + 0x1c] //006895af
        jge L_006895be //006895b2
        mov eax, edx //006895b4
        mov ebx, dword ptr [eax + 0x20] //006895b6
        jmp L_00689495 //006895b9
L_006895be:
        mov eax, dword ptr [ebp - 0x24] //006895be
        mov edx, dword ptr [ebp - 0x1c] //006895c1
        mov dword ptr [edx + 0x1c], eax //006895c4
L_006895c7:
        xor eax, eax //006895c7
        mov edx, dword ptr [ebp - 0x24] //006895c9
        test edx, edx //006895cc
        mov dword ptr [ebp - 0x2c], eax //006895ce
        jle L_00689a0c //006895d1
L_006895d7:
        mov eax, dword ptr [ebp - 0x2c] //006895d7
        lea edx, [eax + eax] //006895da
        add edx, edx //006895dd
        add edx, edx //006895df
        sub edx, eax //006895e1
        mov ebx, dword ptr [ebp - 0x1c] //006895e3
        mov dword ptr [ebp - 0x14], edx //006895e6
        mov esi, dword ptr [ebx + 0x20] //006895e9
        mov ecx, dword ptr [ebp + 8] //006895ec
        mov dword ptr [ebp - 0x18], esi //006895ef
        mov eax, dword ptr [ecx] //006895f2
        lea edi, [ebp - 0x3c] //006895f4
        push 2 //006895f7
        push edi //006895f9
        call dword ptr [eax + 4] //006895fa
        movzx eax, word ptr [ebp - 0x3c] //006895fd
        mov edx, esi //00689601
        mov ebx, dword ptr [ebp - 0x14] //00689603
        mov dword ptr [edx + ebx*8 + 0x20], eax //00689606
        mov ecx, dword ptr [ebp + 8] //0068960a
        mov edi, dword ptr [ecx] //0068960d
        lea esi, [ebp - 0x3c] //0068960f
        push 2 //00689612
        push esi //00689614
        call dword ptr [edi + 4] //00689615
        movzx eax, word ptr [ebp - 0x3c] //00689618
        mov edx, dword ptr [ebp - 0x18] //0068961c
        mov ecx, ebx //0068961f
        mov dword ptr [ebp - 0x24], eax //00689621
        cmp eax, dword ptr [edx + ecx*8] //00689624
        jg L_006896f2 //00689627
        mov ecx, edx //0068962d
        mov eax, ebx //0068962f
        mov ecx, dword ptr [ecx + eax*8 + 4] //00689631
        mov edx, dword ptr [ebp - 0x24] //00689635
        cmp ecx, edx //00689638
        jge L_00689692 //0068963a
        mov eax, edx //0068963c
        cmp ecx, eax //0068963e
        jge L_0068980c //00689640
L_00689646:
        lea edx, [ecx + ecx] //00689646
        add edx, edx //00689649
        lea eax, [edx + edx] //0068964b
        add eax, edx //0068964e
        mov ebx, dword ptr [ebp - 0x18] //00689650
        mov esi, dword ptr [ebp - 0x14] //00689653
        mov dword ptr [ebp - 0x20], eax //00689656
        mov edx, dword ptr [ebx + esi*8 + 8] //00689659
        mov edi, edx //0068965d
        add edi, eax //0068965f
        je L_00689685 //00689661
        mov dword ptr [ebp - 4], 0xd //00689663
        xor eax, eax //0068966a
        mov ebx, dword ptr [ebp - 0x20] //0068966c
        mov dword ptr [ebx + edx], eax //0068966f
        mov dword ptr [ebx + edx + 4], 0xffffffff //00689672
        mov byte ptr [ebx + edx + 8], al //0068967a
        mov dword ptr [ebp - 4], 0xffffffff //0068967e
L_00689685:
        inc ecx //00689685
        mov eax, dword ptr [ebp - 0x24] //00689686
        cmp ecx, eax //00689689
        jl L_00689646 //0068968b
        jmp L_0068980c //0068968d
L_00689692:
        mov eax, edx //00689692
        cmp eax, ecx //00689694
        mov dword ptr [ebp - 0x20], eax //00689696
        jge L_0068980c //00689699
L_0068969f:
        mov eax, dword ptr [ebp - 0x20] //0068969f
        lea edx, [eax + eax] //006896a2
        add edx, edx //006896a5
        lea edi, [edx + edx] //006896a7
        add edi, edx //006896aa
        mov ecx, dword ptr [ebp - 0x18] //006896ac
        mov esi, dword ptr [ebp - 0x14] //006896af
        add edi, dword ptr [ecx + esi*8 + 8] //006896b2
        mov dword ptr [ebp - 0x50], edi //006896b6
        mov dword ptr [ebp - 4], 0xc //006896b9
        mov dword ptr [ebp - 4], 0xffffffff //006896c0
        mov eax, dword ptr [ebp - 0x50] //006896c7
        mov ecx, dword ptr [eax] //006896ca
        test ecx, ecx //006896cc
        mov dword ptr [eax], 0 //006896ce
        je L_006896db //006896d4
        call releaseObject //006896d6
L_006896db:
        mov eax, dword ptr [ebp - 0x20] //006896db
        inc eax //006896de
        mov edx, dword ptr [ebp - 0x18] //006896df
        mov dword ptr [ebp - 0x20], eax //006896e2
        mov ecx, esi //006896e5
        cmp eax, dword ptr [edx + ecx*8 + 4] //006896e7
        jl L_0068969f //006896eb
        jmp L_0068980c //006896ed
L_006896f2:
        mov eax, edx //006896f2
        mov edx, ecx //006896f4
        mov ecx, dword ptr [eax + edx*8 + 0xc] //006896f6
        mov dword ptr [ebp - 0x20], ecx //006896fa
        mov ebx, dword ptr [ebp - 0x24] //006896fd
        lea esi, [ebx + ebx] //00689700
        add esi, esi //00689703
        lea edi, [esi + esi] //00689705
        add edi, esi //00689708
        mov ebx, dword ptr [ecx] //0068970a
        push edi //0068970c
        push dword ptr [eax + edx*8 + 8] //0068970d
        call dword ptr [ebx + 0x20] //00689711
        mov ebx, eax //00689714
        mov ecx, dword ptr [ebp - 0x20] //00689716
        mov edx, dword ptr [ecx] //00689719
        push ebx //0068971b
        call dword ptr [edx + 8] //0068971c
        mov edx, eax //0068971f
        test ebx, ebx //00689721
        je L_0068a074 //00689723
        mov eax, 0xaaaaaaab //00689729
        mov ecx, dword ptr [ebp - 0x18] //0068972e
        mov esi, dword ptr [ebp - 0x14] //00689731
        mul edx //00689734
        shr edx, 3 //00689736
        mov dword ptr [ecx + esi*8], edx //00689739
        mov edi, dword ptr [ecx + esi*8 + 4] //0068973c
        mov edx, dword ptr [ebp - 0x24] //00689740
        mov dword ptr [ecx + esi*8 + 8], ebx //00689743
        cmp edi, edx //00689747
        mov dword ptr [ebp - 0x28], edi //00689749
        jge L_006897aa //0068974c
        mov ecx, edx //0068974e
        mov edx, edi //00689750
        cmp edx, ecx //00689752
        jge L_0068a062 //00689754
L_0068975a:
        mov edx, dword ptr [ebp - 0x28] //0068975a
        lea ecx, [edx + edx] //0068975d
        add ecx, ecx //00689760
        lea esi, [ecx + ecx] //00689762
        add esi, ecx //00689765
        add esi, ebx //00689767
        mov dword ptr [ebp - 0x20], esi //00689769
        je L_0068978c //0068976c
        mov dword ptr [ebp - 4], 0xf //0068976e
        xor eax, eax //00689775
        mov edx, esi //00689777
        mov dword ptr [edx], eax //00689779
        mov dword ptr [edx + 4], 0xffffffff //0068977b
        mov byte ptr [edx + 8], al //00689782
        mov dword ptr [ebp - 4], 0xffffffff //00689785
L_0068978c:
        mov eax, dword ptr [ebp - 0x28] //0068978c
        inc eax //0068978f
        mov edx, dword ptr [ebp - 0x24] //00689790
        mov dword ptr [ebp - 0x28], eax //00689793
        cmp eax, edx //00689796
        jge L_0068a062 //00689798
        mov eax, dword ptr [ebp - 0x18] //0068979e
        mov edx, dword ptr [ebp - 0x14] //006897a1
        mov ebx, dword ptr [eax + edx*8 + 8] //006897a4
        jmp L_0068975a //006897a8
L_006897aa:
        mov ecx, edi //006897aa
        cmp edx, ecx //006897ac
        mov dword ptr [ebp - 0x20], edx //006897ae
        jge L_0068a062 //006897b1
L_006897b7:
        mov edx, dword ptr [ebp - 0x20] //006897b7
        lea ecx, [edx + edx] //006897ba
        add ecx, ecx //006897bd
        lea esi, [ecx + ecx] //006897bf
        add esi, ecx //006897c2
        add esi, ebx //006897c4
        mov dword ptr [ebp - 0x68], esi //006897c6
        mov dword ptr [ebp - 4], 0xe //006897c9
        mov dword ptr [ebp - 4], 0xffffffff //006897d0
        mov eax, dword ptr [ebp - 0x68] //006897d7
        mov ecx, dword ptr [eax] //006897da
        test ecx, ecx //006897dc
        mov dword ptr [eax], 0 //006897de
        je L_006897eb //006897e4
        call releaseObject //006897e6
L_006897eb:
        mov eax, dword ptr [ebp - 0x20] //006897eb
        inc eax //006897ee
        mov edx, dword ptr [ebp - 0x18] //006897ef
        mov dword ptr [ebp - 0x20], eax //006897f2
        mov ecx, dword ptr [ebp - 0x14] //006897f5
        cmp eax, dword ptr [edx + ecx*8 + 4] //006897f8
        jge L_0068a062 //006897fc
        mov eax, edx //00689802
        mov edx, ecx //00689804
        mov ebx, dword ptr [eax + edx*8 + 8] //00689806
        jmp L_006897b7 //0068980a
L_0068980c:
        mov eax, dword ptr [ebp - 0x24] //0068980c
        mov edx, dword ptr [ebp - 0x18] //0068980f
        mov ecx, dword ptr [ebp - 0x14] //00689812
        mov dword ptr [edx + ecx*8 + 4], eax //00689815
L_00689819:
        xor eax, eax //00689819
        mov edx, dword ptr [ebp - 0x24] //0068981b
        test edx, edx //0068981e
        mov dword ptr [ebp - 0x28], eax //00689820
        jle L_006899c4 //00689823
L_00689829:
        mov ecx, dword ptr [ebp + 8] //00689829
        mov edx, dword ptr [ecx] //0068982c
        lea eax, [ebp - 0x3c] //0068982e
        push 2 //00689831
        push eax //00689833
        call dword ptr [edx + 4] //00689834
        movzx eax, word ptr [ebp - 0x3c] //00689837
        cmp eax, 0xffff //0068983b
        je L_0068a058 //00689840
L_00689846:
        mov edx, dword ptr [ebp - 0x28] //00689846
        lea ecx, [edx + edx] //00689849
        add ecx, ecx //0068984c
        lea edi, [ecx + ecx] //0068984e
        add edi, ecx //00689851
        mov ebx, dword ptr [ebp - 0x18] //00689853
        mov dword ptr [ebp - 0x24], edi //00689856
        mov esi, dword ptr [ebp - 0x14] //00689859
        mov edx, dword ptr [ebx + esi*8 + 8] //0068985c
        mov dword ptr [edi + edx + 4], eax //00689860
        mov eax, dword ptr [ebp - 0x48] //00689864
        cmp eax, 0x30737264 //00689867
        je L_00689fd7 //0068986c
        cmp eax, 0x31737264 //00689872
        je L_00689fd7 //00689877
        mov ecx, dword ptr [ebp + 8] //0068987d
        mov eax, dword ptr [ecx] //00689880
        call dword ptr [eax + 0x1c] //00689882
        xor esi, esi //00689885
        mov eax, dword ptr [ebp + 0x24] //00689887
        test eax, eax //0068988a
        je L_00689fc6 //0068988c
        xor ebx, ebx //00689892
        mov eax, dword ptr [ebp + 0x24] //00689894
        mov ecx, dword ptr [eax + 4] //00689897
        test ecx, ecx //0068989a
        jle L_00689fb4 //0068989c
        mov eax, dword ptr [ebp - 0x18] //006898a2
        mov edi, dword ptr [ebp - 0x14] //006898a5
        mov edx, dword ptr [eax + edi*8 + 8] //006898a8
        mov dword ptr [ebp - 0x20], edx //006898ac
        mov eax, dword ptr [ebp + 0x24] //006898af
        mov eax, dword ptr [eax + 8] //006898b2
        mov edi, dword ptr [ebp - 0x24] //006898b5
        mov edx, dword ptr [edi + edx + 4] //006898b8
L_006898bc:
        cmp edx, dword ptr [eax + ebx*4] //006898bc
        je L_006898c8 //006898bf
        inc ebx //006898c1
        cmp ebx, ecx //006898c2
        jl L_006898bc //006898c4
        jmp L_006898cd //006898c6
L_006898c8:
        mov esi, 1 //006898c8
L_006898cd:
        test esi, esi //006898cd
        je L_00689937 //006898cf
        mov dword ptr [ebp - 0x44], 0 //006898d1
        mov dword ptr [ebp - 4], 0x11 //006898d8
        mov eax, dword ptr [ebp - 0x24] //006898df
        mov edx, dword ptr [ebp - 0x20] //006898e2
        mov ebx, dword ptr [eax + edx] //006898e5
        mov ecx, dword ptr [ebp - 0x44] //006898e8
        test ecx, ecx //006898eb
        mov dword ptr [eax + edx], ecx //006898ed
        je L_006898f7 //006898f0
        call retainObject //006898f2
L_006898f7:
        test ebx, ebx //006898f7
        je L_00689902 //006898f9
        mov ecx, ebx //006898fb
        call releaseObject //006898fd
L_00689902:
        mov dword ptr [ebp - 4], 0xffffffff //00689902
        mov ecx, dword ptr [ebp - 0x44] //00689909
        test ecx, ecx //0068990c
        mov dword ptr [ebp - 0x44], 0 //0068990e
        je L_0068991c //00689915
        call releaseObject //00689917
L_0068991c:
        mov eax, dword ptr [ebp - 0x18] //0068991c
        mov edx, dword ptr [ebp - 0x14] //0068991f
        mov esi, dword ptr [eax + edx*8 + 8] //00689922
        mov ebx, dword ptr [ebp - 0x24] //00689926
        mov ecx, dword ptr [ebp + 0x14] //00689929
        push dword ptr [ebx + esi + 4] //0068992c
        call sceneNameAt //00689930
        jmp L_006899a5 //00689935
L_00689937:
        mov ecx, dword ptr [ebp - 0x1c] //00689937
        mov eax, dword ptr [ecx] //0068993a
        mov edx, dword ptr [ebp + 0x20] //0068993c
        push edx //0068993f
        mov ebx, dword ptr [ebp + 0x1c] //00689940
        mov esi, dword ptr [ebp + 0xc] //00689943
        push ebx //00689946
        mov edi, dword ptr [ebp + 8] //00689947
        push esi //0068994a
        push edi //0068994b
        call dword ptr [eax + 0x3c] //0068994c
        mov dword ptr [ebp - 0x40], eax //0068994f
        test eax, eax //00689952
        je L_00689961 //00689954
        mov ecx, eax //0068995a
        call retainObject //0068995c
L_00689961:
        mov dword ptr [ebp - 4], 0x10 //00689961
        mov eax, dword ptr [ebp - 0x24] //00689968
        mov edx, dword ptr [ebp - 0x20] //0068996b
        mov ebx, dword ptr [eax + edx] //0068996e
        mov ecx, dword ptr [ebp - 0x40] //00689971
        test ecx, ecx //00689974
        mov dword ptr [eax + edx], ecx //00689976
        je L_00689980 //00689979
        call retainObject //0068997b
L_00689980:
        test ebx, ebx //00689980
        je L_0068998b //00689982
        mov ecx, ebx //00689984
        call releaseObject //00689986
L_0068998b:
        mov dword ptr [ebp - 4], 0xffffffff //0068998b
        mov ecx, dword ptr [ebp - 0x40] //00689992
        test ecx, ecx //00689995
        mov dword ptr [ebp - 0x40], 0 //00689997
        je L_006899a5 //0068999e
        call releaseObject //006899a0
L_006899a5:
        mov ecx, dword ptr [ebp + 8] //006899a5
        mov eax, dword ptr [ecx] //006899a8
        call dword ptr [eax + 0x20] //006899aa
L_006899ad:
        mov eax, dword ptr [ebp - 0x28] //006899ad
        inc eax //006899b0
        mov edx, dword ptr [ebp - 0x18] //006899b1
        mov dword ptr [ebp - 0x28], eax //006899b4
        mov ecx, dword ptr [ebp - 0x14] //006899b7
        cmp eax, dword ptr [edx + ecx*8 + 4] //006899ba
        jl L_00689829 //006899be
L_006899c4:
        mov eax, dword ptr [ebp - 0x48] //006899c4
        cmp eax, 0x31737264 //006899c7
        je L_00689c8e //006899cc
        cmp eax, 0x32737264 //006899d2
        je L_00689c8e //006899d7
L_006899dd:
        xor eax, eax //006899dd
        mov edx, dword ptr [ebp - 0x18] //006899df
        mov ecx, dword ptr [ebp - 0x14] //006899e2
        mov dword ptr [edx + ecx*8 + 0x24], eax //006899e5
        mov ebx, dword ptr [ebp - 0x2c] //006899e9
        inc ebx //006899ec
        mov dword ptr [edx + ecx*8 + 0x28], eax //006899ed
        mov esi, dword ptr [ebp - 0x1c] //006899f1
        mov dword ptr [edx + ecx*8 + 0x2c], eax //006899f4
        mov dword ptr [edx + ecx*8 + 0x30], 0x447a0000 //006899f8
        mov dword ptr [ebp - 0x2c], ebx //00689a00
        cmp ebx, dword ptr [esi + 0x1c] //00689a03
        jl L_006895d7 //00689a06
L_00689a0c:
        mov ecx, dword ptr [ebp + 8] //00689a0c
        mov edx, dword ptr [ecx] //00689a0f
        lea eax, [ebp - 0x9c] //00689a11
        push 4 //00689a17
        push eax //00689a19
        call dword ptr [edx + 4] //00689a1a
        mov eax, dword ptr [ebp - 0x9c] //00689a1d
        mov edx, dword ptr [ebp - 0x1c] //00689a23
        cmp eax, dword ptr [edx + 0x28] //00689a26
        mov dword ptr [ebp - 0x28], eax //00689a29
        jg L_00689ad0 //00689a2c
        mov edx, dword ptr [edx + 0x2c] //00689a32
        cmp edx, eax //00689a35
        jge L_00689a78 //00689a37
        cmp edx, eax //00689a39
        jge L_00689ba6 //00689a3b
L_00689a41:
        lea eax, [edx + edx] //00689a41
        lea esi, [eax + eax] //00689a44
        mov ecx, dword ptr [ebp - 0x1c] //00689a47
        mov ebx, dword ptr [ecx + 0x30] //00689a4a
        add esi, ebx //00689a4d
        mov dword ptr [ebp - 0x24], ebx //00689a4f
        je L_00689a6b //00689a52
        mov dword ptr [ebp - 4], 0x19 //00689a54
        mov ecx, ebx //00689a5b
        mov dword ptr [ecx + eax*2], 0 //00689a5d
        mov dword ptr [ebp - 4], 0xffffffff //00689a64
L_00689a6b:
        inc edx //00689a6b
        mov eax, dword ptr [ebp - 0x28] //00689a6c
        cmp edx, eax //00689a6f
        jl L_00689a41 //00689a71
        jmp L_00689ba6 //00689a73
L_00689a78:
        cmp eax, edx //00689a78
        mov dword ptr [ebp - 0x24], eax //00689a7a
        jge L_00689ba6 //00689a7d
L_00689a83:
        mov eax, dword ptr [ebp - 0x24] //00689a83
        lea ecx, [eax + eax] //00689a86
        add ecx, ecx //00689a89
        mov edx, dword ptr [ebp - 0x1c] //00689a8b
        add ecx, dword ptr [edx + 0x30] //00689a8e
        mov dword ptr [ebp - 0xa8], ecx //00689a91
        mov dword ptr [ebp - 4], 0x18 //00689a97
        mov dword ptr [ebp - 4], 0xffffffff //00689a9e
        mov eax, dword ptr [ebp - 0xa8] //00689aa5
        mov ecx, dword ptr [eax] //00689aab
        test ecx, ecx //00689aad
        mov dword ptr [eax], 0 //00689aaf
        je L_00689abc //00689ab5
        call releaseObject //00689ab7
L_00689abc:
        mov eax, dword ptr [ebp - 0x24] //00689abc
        inc eax //00689abf
        mov edx, dword ptr [ebp - 0x1c] //00689ac0
        mov dword ptr [ebp - 0x24], eax //00689ac3
        cmp eax, dword ptr [edx + 0x2c] //00689ac6
        jl L_00689a83 //00689ac9
        jmp L_00689ba6 //00689acb
L_00689ad0:
        mov ebx, edx //00689ad0
        mov ecx, dword ptr [ebx + 0x34] //00689ad2
        mov dword ptr [ebp - 0x2c], ecx //00689ad5
        lea edx, [eax + eax] //00689ad8
        add edx, edx //00689adb
        mov esi, dword ptr [ecx] //00689add
        push edx //00689adf
        push dword ptr [ebx + 0x30] //00689ae0
        call dword ptr [esi + 0x20] //00689ae3
        mov ebx, eax //00689ae6
        mov ecx, dword ptr [ebp - 0x2c] //00689ae8
        mov edx, dword ptr [ecx] //00689aeb
        push ebx //00689aed
        call dword ptr [edx + 8] //00689aee
        test ebx, ebx //00689af1
        je L_00689c80 //00689af3
        shr eax, 2 //00689af9
        mov edx, dword ptr [ebp - 0x1c] //00689afc
        mov ecx, dword ptr [ebp - 0x28] //00689aff
        mov dword ptr [edx + 0x28], eax //00689b02
        mov eax, dword ptr [edx + 0x2c] //00689b05
        cmp eax, ecx //00689b08
        mov dword ptr [edx + 0x30], ebx //00689b0a
        jge L_00689b4a //00689b0d
        mov edx, ecx //00689b0f
        cmp eax, edx //00689b11
        jge L_00689c72 //00689b13
L_00689b19:
        lea edx, [eax + eax] //00689b19
        add edx, edx //00689b1c
        add edx, ebx //00689b1e
        je L_00689b36 //00689b20
        mov dword ptr [ebp - 4], 0x1b //00689b22
        mov dword ptr [edx], 0 //00689b29
        mov dword ptr [ebp - 4], 0xffffffff //00689b2f
L_00689b36:
        inc eax //00689b36
        mov edx, dword ptr [ebp - 0x28] //00689b37
        cmp eax, edx //00689b3a
        jge L_00689c72 //00689b3c
        mov edx, dword ptr [ebp - 0x1c] //00689b42
        mov ebx, dword ptr [edx + 0x30] //00689b45
        jmp L_00689b19 //00689b48
L_00689b4a:
        mov edx, ecx //00689b4a
        cmp edx, eax //00689b4c
        mov dword ptr [ebp - 0x2c], edx //00689b4e
        jge L_00689c72 //00689b51
L_00689b57:
        mov edx, dword ptr [ebp - 0x2c] //00689b57
        lea ecx, [edx + edx] //00689b5a
        add ecx, ecx //00689b5d
        add ecx, ebx //00689b5f
        mov dword ptr [ebp - 0xb0], ecx //00689b61
        mov dword ptr [ebp - 4], 0x1a //00689b67
        mov dword ptr [ebp - 4], 0xffffffff //00689b6e
        mov eax, dword ptr [ebp - 0xb0] //00689b75
        mov ecx, dword ptr [eax] //00689b7b
        test ecx, ecx //00689b7d
        mov dword ptr [eax], 0 //00689b7f
        je L_00689b8c //00689b85
        call releaseObject //00689b87
L_00689b8c:
        mov eax, dword ptr [ebp - 0x2c] //00689b8c
        inc eax //00689b8f
        mov edx, dword ptr [ebp - 0x1c] //00689b90
        mov dword ptr [ebp - 0x2c], eax //00689b93
        cmp eax, dword ptr [edx + 0x2c] //00689b96
        jge L_00689c72 //00689b99
        mov eax, edx //00689b9f
        mov ebx, dword ptr [eax + 0x30] //00689ba1
        jmp L_00689b57 //00689ba4
L_00689ba6:
        mov eax, dword ptr [ebp - 0x28] //00689ba6
        mov edx, dword ptr [ebp - 0x1c] //00689ba9
        mov dword ptr [edx + 0x2c], eax //00689bac
L_00689baf:
        xor eax, eax //00689baf
        mov edx, dword ptr [ebp - 0x28] //00689bb1
        test edx, edx //00689bb4
        mov dword ptr [ebp - 0x2c], eax //00689bb6
        jle L_00689c59 //00689bb9
L_00689bbf:
        mov edx, dword ptr [ebp - 0x2c] //00689bbf
        lea ebx, [edx + edx] //00689bc2
        mov ecx, dword ptr [ebp - 0x1c] //00689bc5
        mov dword ptr [ebp - 0x24], ebx //00689bc8
        mov esi, dword ptr [ecx + 0x30] //00689bcb
        mov eax, dword ptr [ecx] //00689bce
        mov dword ptr [ebp - 0x20], esi //00689bd0
        mov edi, dword ptr [ebp + 0x20] //00689bd3
        mov edx, dword ptr [ebp + 0x1c] //00689bd6
        push edi //00689bd9
        push edx //00689bda
        mov edx, dword ptr [ebp + 0xc] //00689bdb
        push edx //00689bde
        mov edx, dword ptr [ebp + 8] //00689bdf
        push edx //00689be2
        call dword ptr [eax + 0x40] //00689be3
        mov dword ptr [ebp - 0x84], eax //00689be6
        test eax, eax //00689bec
        je L_00689bfb //00689bee
        mov ecx, eax //00689bf4
        call retainObject //00689bf6
L_00689bfb:
        mov dword ptr [ebp - 4], 0x1c //00689bfb
        mov eax, esi //00689c02
        mov edx, ebx //00689c04
        mov ebx, dword ptr [eax + edx*2] //00689c06
        mov ecx, dword ptr [ebp - 0x84] //00689c09
        test ecx, ecx //00689c0f
        mov dword ptr [eax + edx*2], ecx //00689c11
        je L_00689c1b //00689c14
        call retainObject //00689c16
L_00689c1b:
        test ebx, ebx //00689c1b
        je L_00689c26 //00689c1d
        mov ecx, ebx //00689c1f
        call releaseObject //00689c21
L_00689c26:
        mov dword ptr [ebp - 4], 0xffffffff //00689c26
        mov ecx, dword ptr [ebp - 0x84] //00689c2d
        test ecx, ecx //00689c33
        mov dword ptr [ebp - 0x84], 0 //00689c35
        je L_00689c46 //00689c3f
        call releaseObject //00689c41
L_00689c46:
        mov eax, dword ptr [ebp - 0x2c] //00689c46
        inc eax //00689c49
        mov edx, dword ptr [ebp - 0x1c] //00689c4a
        mov dword ptr [ebp - 0x2c], eax //00689c4d
        cmp eax, dword ptr [edx + 0x2c] //00689c50
        jl L_00689bbf //00689c53
L_00689c59:
        mov edi, dword ptr [ebp - 0x38] //00689c59
        mov esi, dword ptr [ebp - 0x34] //00689c5c
        mov ebx, dword ptr [ebp - 0x30] //00689c5f
        mov ecx, dword ptr [ebp - 0xc] //00689c62
        mov esp, ebp //00689c6c
        pop ebp //00689c6e
        ret 0x20 //00689c6f
L_00689c72:
        mov eax, dword ptr [ebp - 0x28] //00689c72
        mov edx, dword ptr [ebp - 0x1c] //00689c75
        mov dword ptr [edx + 0x2c], eax //00689c78
        jmp L_00689baf //00689c7b
L_00689c80:
        mov eax, dword ptr [ebp - 0x1c] //00689c80
        mov edx, dword ptr [eax + 0x2c] //00689c83
        mov dword ptr [ebp - 0x28], edx //00689c86
        jmp L_00689baf //00689c89
L_00689c8e:
        mov ecx, dword ptr [ebp + 8] //00689c8e
        mov edx, dword ptr [ecx] //00689c91
        lea eax, [ebp - 0x3c] //00689c93
        push 2 //00689c96
        push eax //00689c98
        call dword ptr [edx + 4] //00689c99
        movzx eax, word ptr [ebp - 0x3c] //00689c9c
        mov edx, dword ptr [ebp - 0x18] //00689ca0
        mov ecx, dword ptr [ebp - 0x14] //00689ca3
        mov dword ptr [ebp - 0x24], eax //00689ca6
        cmp eax, dword ptr [edx + ecx*8 + 0x10] //00689ca9
        jg L_00689d80 //00689cad
        mov eax, ecx //00689cb3
        mov edx, dword ptr [edx + eax*8 + 0x14] //00689cb5
        mov ecx, dword ptr [ebp - 0x24] //00689cb9
        cmp edx, ecx //00689cbc
        jge L_00689d1a //00689cbe
        mov eax, ecx //00689cc0
        cmp edx, eax //00689cc2
        jge L_00689e9e //00689cc4
L_00689cca:
        lea ecx, [edx + edx] //00689cca
        add ecx, ecx //00689ccd
        lea eax, [ecx + ecx] //00689ccf
        add eax, ecx //00689cd2
        mov ebx, dword ptr [ebp - 0x18] //00689cd4
        mov esi, dword ptr [ebp - 0x14] //00689cd7
        mov dword ptr [ebp - 0x20], eax //00689cda
        mov edi, dword ptr [ebx + esi*8 + 0x18] //00689cdd
        mov dword ptr [ebp - 0x28], edi //00689ce1
        add edi, eax //00689ce4
        je L_00689d0d //00689ce6
        mov dword ptr [ebp - 4], 0x14 //00689ce8
        xor eax, eax //00689cef
        mov ecx, dword ptr [ebp - 0x20] //00689cf1
        mov ebx, dword ptr [ebp - 0x28] //00689cf4
        mov dword ptr [ecx + ebx], eax //00689cf7
        mov dword ptr [ecx + ebx + 4], 0xffffffff //00689cfa
        mov byte ptr [ecx + ebx + 8], al //00689d02
        mov dword ptr [ebp - 4], 0xffffffff //00689d06
L_00689d0d:
        inc edx //00689d0d
        mov eax, dword ptr [ebp - 0x24] //00689d0e
        cmp edx, eax //00689d11
        jl L_00689cca //00689d13
        jmp L_00689e9e //00689d15
L_00689d1a:
        mov eax, ecx //00689d1a
        cmp eax, edx //00689d1c
        mov dword ptr [ebp - 0x20], eax //00689d1e
        jge L_00689e9e //00689d21
L_00689d27:
        mov eax, dword ptr [ebp - 0x20] //00689d27
        lea edx, [eax + eax] //00689d2a
        add edx, edx //00689d2d
        lea edi, [edx + edx] //00689d2f
        add edi, edx //00689d32
        mov ecx, dword ptr [ebp - 0x18] //00689d34
        mov esi, dword ptr [ebp - 0x14] //00689d37
        add edi, dword ptr [ecx + esi*8 + 0x18] //00689d3a
        mov dword ptr [ebp - 0x88], edi //00689d3e
        mov dword ptr [ebp - 4], 0x13 //00689d44
        mov dword ptr [ebp - 4], 0xffffffff //00689d4b
        mov eax, dword ptr [ebp - 0x88] //00689d52
        mov ecx, dword ptr [eax] //00689d58
        test ecx, ecx //00689d5a
        mov dword ptr [eax], 0 //00689d5c
        je L_00689d69 //00689d62
        call releaseObject //00689d64
L_00689d69:
        mov eax, dword ptr [ebp - 0x20] //00689d69
        inc eax //00689d6c
        mov edx, dword ptr [ebp - 0x18] //00689d6d
        mov dword ptr [ebp - 0x20], eax //00689d70
        mov ecx, esi //00689d73
        cmp eax, dword ptr [edx + ecx*8 + 0x14] //00689d75
        jl L_00689d27 //00689d79
        jmp L_00689e9e //00689d7b
L_00689d80:
        mov eax, edx //00689d80
        mov edx, ecx //00689d82
        mov ebx, dword ptr [eax + edx*8 + 0x1c] //00689d84
        mov esi, dword ptr [ebp - 0x24] //00689d88
        lea edi, [esi + esi] //00689d8b
        add edi, edi //00689d8e
        lea esi, [edi + edi] //00689d90
        add esi, edi //00689d93
        mov edi, dword ptr [ebx] //00689d95
        push esi //00689d97
        mov ecx, ebx //00689d98
        push dword ptr [eax + edx*8 + 0x18] //00689d9a
        call dword ptr [edi + 0x20] //00689d9e
        mov dword ptr [ebp - 0x20], eax //00689da1
        mov edx, dword ptr [ebx] //00689da4
        mov ecx, ebx //00689da6
        push eax //00689da8
        call dword ptr [edx + 8] //00689da9
        mov ecx, eax //00689dac
        mov edx, dword ptr [ebp - 0x20] //00689dae
        test edx, edx //00689db1
        je L_00689fa2 //00689db3
        mov eax, 0xaaaaaaab //00689db9
        mov ebx, dword ptr [ebp - 0x18] //00689dbe
        mov esi, dword ptr [ebp - 0x14] //00689dc1
        mul ecx //00689dc4
        shr edx, 3 //00689dc6
        mov dword ptr [ebx + esi*8 + 0x10], edx //00689dc9
        mov ecx, dword ptr [ebp - 0x20] //00689dcd
        mov eax, dword ptr [ebx + esi*8 + 0x14] //00689dd0
        mov dword ptr [ebx + esi*8 + 0x18], ecx //00689dd4
        mov edi, dword ptr [ebp - 0x24] //00689dd8
        cmp eax, edi //00689ddb
        jge L_00689e32 //00689ddd
        mov edx, edi //00689ddf
        cmp eax, edx //00689de1
        jge L_00689f90 //00689de3
L_00689de9:
        lea edx, [eax + eax] //00689de9
        add edx, edx //00689dec
        lea ecx, [edx + edx] //00689dee
        add ecx, edx //00689df1
        add ecx, dword ptr [ebp - 0x20] //00689df3
        mov dword ptr [ebp - 0x28], ecx //00689df6
        je L_00689e17 //00689df9
        mov dword ptr [ebp - 4], 0x16 //00689dfb
        xor edx, edx //00689e02
        mov dword ptr [ecx], edx //00689e04
        mov dword ptr [ecx + 4], 0xffffffff //00689e06
        mov byte ptr [ecx + 8], dl //00689e0d
        mov dword ptr [ebp - 4], 0xffffffff //00689e10
L_00689e17:
        inc eax //00689e17
        mov edx, dword ptr [ebp - 0x24] //00689e18
        cmp eax, edx //00689e1b
        jge L_00689f90 //00689e1d
        mov edx, dword ptr [ebp - 0x18] //00689e23
        mov ecx, dword ptr [ebp - 0x14] //00689e26
        mov ebx, dword ptr [edx + ecx*8 + 0x18] //00689e29
        mov dword ptr [ebp - 0x20], ebx //00689e2d
        jmp L_00689de9 //00689e30
L_00689e32:
        mov edx, edi //00689e32
        cmp edx, eax //00689e34
        mov dword ptr [ebp - 0x28], edx //00689e36
        jge L_00689f90 //00689e39
L_00689e3f:
        mov eax, dword ptr [ebp - 0x28] //00689e3f
        lea edx, [eax + eax] //00689e42
        add edx, edx //00689e45
        lea ecx, [edx + edx] //00689e47
        add ecx, edx //00689e4a
        add ecx, dword ptr [ebp - 0x20] //00689e4c
        mov dword ptr [ebp - 0xa0], ecx //00689e4f
        mov dword ptr [ebp - 4], 0x15 //00689e55
        mov dword ptr [ebp - 4], 0xffffffff //00689e5c
        mov eax, dword ptr [ebp - 0xa0] //00689e63
        mov ecx, dword ptr [eax] //00689e69
        test ecx, ecx //00689e6b
        mov dword ptr [eax], 0 //00689e6d
        je L_00689e7a //00689e73
        call releaseObject //00689e75
L_00689e7a:
        mov eax, dword ptr [ebp - 0x28] //00689e7a
        inc eax //00689e7d
        mov edx, dword ptr [ebp - 0x18] //00689e7e
        mov dword ptr [ebp - 0x28], eax //00689e81
        mov ecx, dword ptr [ebp - 0x14] //00689e84
        cmp eax, dword ptr [edx + ecx*8 + 0x14] //00689e87
        jge L_00689f90 //00689e8b
        mov eax, edx //00689e91
        mov edx, ecx //00689e93
        mov ecx, dword ptr [eax + edx*8 + 0x18] //00689e95
        mov dword ptr [ebp - 0x20], ecx //00689e99
        jmp L_00689e3f //00689e9c
L_00689e9e:
        mov eax, dword ptr [ebp - 0x24] //00689e9e
        mov edx, dword ptr [ebp - 0x18] //00689ea1
        mov ecx, dword ptr [ebp - 0x14] //00689ea4
        mov dword ptr [edx + ecx*8 + 0x14], eax //00689ea7
L_00689eab:
        xor eax, eax //00689eab
        mov edx, dword ptr [ebp - 0x24] //00689ead
        test edx, edx //00689eb0
        mov dword ptr [ebp - 0x28], eax //00689eb2
        jle L_006899dd //00689eb5
L_00689ebb:
        mov ecx, dword ptr [ebp + 8] //00689ebb
        mov edx, dword ptr [ecx] //00689ebe
        lea eax, [ebp - 0x3c] //00689ec0
        push 2 //00689ec3
        push eax //00689ec5
        call dword ptr [edx + 4] //00689ec6
        movzx eax, word ptr [ebp - 0x3c] //00689ec9
        cmp eax, 0xffff //00689ecd
        je L_00689f86 //00689ed2
L_00689ed8:
        mov edx, dword ptr [ebp - 0x28] //00689ed8
        lea ebx, [edx + edx] //00689edb
        add ebx, ebx //00689ede
        lea esi, [ebx + ebx] //00689ee0
        add esi, ebx //00689ee3
        mov edx, dword ptr [ebp - 0x18] //00689ee5
        mov dword ptr [ebp - 0x20], esi //00689ee8
        mov ecx, dword ptr [ebp - 0x14] //00689eeb
        mov edi, dword ptr [edx + ecx*8 + 0x18] //00689eee
        mov dword ptr [esi + edi + 4], eax //00689ef2
        mov eax, dword ptr [edx + ecx*8 + 0x18] //00689ef6
        mov ecx, dword ptr [ebp - 0x1c] //00689efa
        mov dword ptr [ebp - 0x24], eax //00689efd
        mov eax, dword ptr [ecx] //00689f00
        mov edx, dword ptr [ebp + 0x20] //00689f02
        push edx //00689f05
        mov edx, dword ptr [ebp + 0x1c] //00689f06
        push edx //00689f09
        mov edx, dword ptr [ebp + 0xc] //00689f0a
        push edx //00689f0d
        mov edx, dword ptr [ebp + 8] //00689f0e
        push edx //00689f11
        call dword ptr [eax + 0x44] //00689f12
        mov dword ptr [ebp - 0x64], eax //00689f15
        test eax, eax //00689f18
        je L_00689f27 //00689f1a
        mov ecx, eax //00689f20
        call retainObject //00689f22
L_00689f27:
        mov dword ptr [ebp - 4], 0x17 //00689f27
        mov eax, esi //00689f2e
        mov edx, dword ptr [ebp - 0x24] //00689f30
        mov ebx, dword ptr [eax + edx] //00689f33
        mov ecx, dword ptr [ebp - 0x64] //00689f36
        test ecx, ecx //00689f39
        mov dword ptr [eax + edx], ecx //00689f3b
        je L_00689f45 //00689f3e
        call retainObject //00689f40
L_00689f45:
        test ebx, ebx //00689f45
        je L_00689f50 //00689f47
        mov ecx, ebx //00689f49
        call releaseObject //00689f4b
L_00689f50:
        mov dword ptr [ebp - 4], 0xffffffff //00689f50
        mov ecx, dword ptr [ebp - 0x64] //00689f57
        test ecx, ecx //00689f5a
        mov dword ptr [ebp - 0x64], 0 //00689f5c
        je L_00689f6a //00689f63
        call releaseObject //00689f65
L_00689f6a:
        mov eax, dword ptr [ebp - 0x28] //00689f6a
        inc eax //00689f6d
        mov edx, dword ptr [ebp - 0x18] //00689f6e
        mov dword ptr [ebp - 0x28], eax //00689f71
        mov ecx, dword ptr [ebp - 0x14] //00689f74
        cmp eax, dword ptr [edx + ecx*8 + 0x14] //00689f77
        jl L_00689ebb //00689f7b
        jmp L_006899dd //00689f81
L_00689f86:
        mov eax, 0xffffffff //00689f86
        jmp L_00689ed8 //00689f8b
L_00689f90:
        mov eax, dword ptr [ebp - 0x24] //00689f90
        mov edx, dword ptr [ebp - 0x18] //00689f93
        mov ecx, dword ptr [ebp - 0x14] //00689f96
        mov dword ptr [edx + ecx*8 + 0x14], eax //00689f99
        jmp L_00689eab //00689f9d
L_00689fa2:
        mov eax, dword ptr [ebp - 0x18] //00689fa2
        mov edx, dword ptr [ebp - 0x14] //00689fa5
        mov ecx, dword ptr [eax + edx*8 + 0x14] //00689fa8
        mov dword ptr [ebp - 0x24], ecx //00689fac
        jmp L_00689eab //00689faf
L_00689fb4:
        mov eax, dword ptr [ebp - 0x18] //00689fb4
        mov edx, dword ptr [ebp - 0x14] //00689fb7
        mov ecx, dword ptr [eax + edx*8 + 8] //00689fba
        mov dword ptr [ebp - 0x20], ecx //00689fbe
        jmp L_006898cd //00689fc1
L_00689fc6:
        mov eax, ebx //00689fc6
        mov edx, dword ptr [ebp - 0x14] //00689fc8
        mov ecx, dword ptr [eax + edx*8 + 8] //00689fcb
        mov dword ptr [ebp - 0x20], ecx //00689fcf
        jmp L_006898cd //00689fd2
L_00689fd7:
        mov edx, ebx //00689fd7
        mov ebx, esi //00689fd9
        mov esi, dword ptr [edx + ebx*8 + 8] //00689fdb
        mov dword ptr [ebp - 0x20], esi //00689fdf
        mov ecx, dword ptr [ebp - 0x1c] //00689fe2
        mov eax, dword ptr [ecx] //00689fe5
        mov edi, dword ptr [ebp + 0x20] //00689fe7
        mov edx, dword ptr [ebp + 0x1c] //00689fea
        push edi //00689fed
        push edx //00689fee
        mov edx, dword ptr [ebp + 0xc] //00689fef
        push edx //00689ff2
        mov edx, dword ptr [ebp + 8] //00689ff3
        push edx //00689ff6
        call dword ptr [eax + 0x3c] //00689ff7
        mov dword ptr [ebp - 0x4c], eax //00689ffa
        test eax, eax //00689ffd
        je L_0068a00c //00689fff
        mov ecx, eax //0068a005
        call retainObject //0068a007
L_0068a00c:
        mov dword ptr [ebp - 4], 0x12 //0068a00c
        mov edx, esi //0068a013
        mov eax, dword ptr [ebp - 0x24] //0068a015
        mov ebx, dword ptr [eax + edx] //0068a018
        mov ecx, dword ptr [ebp - 0x4c] //0068a01b
        test ecx, ecx //0068a01e
        mov dword ptr [eax + edx], ecx //0068a020
        je L_0068a02a //0068a023
        call retainObject //0068a025
L_0068a02a:
        test ebx, ebx //0068a02a
        je L_0068a035 //0068a02c
        mov ecx, ebx //0068a02e
        call releaseObject //0068a030
L_0068a035:
        mov dword ptr [ebp - 4], 0xffffffff //0068a035
        mov ecx, dword ptr [ebp - 0x4c] //0068a03c
        test ecx, ecx //0068a03f
        mov dword ptr [ebp - 0x4c], 0 //0068a041
        je L_006899ad //0068a048
        call releaseObject //0068a04e
        jmp L_006899ad //0068a053
L_0068a058:
        mov eax, 0xffffffff //0068a058
        jmp L_00689846 //0068a05d
L_0068a062:
        mov eax, dword ptr [ebp - 0x24] //0068a062
        mov edx, dword ptr [ebp - 0x18] //0068a065
        mov ecx, dword ptr [ebp - 0x14] //0068a068
        mov dword ptr [edx + ecx*8 + 4], eax //0068a06b
        jmp L_00689819 //0068a06f
L_0068a074:
        mov eax, dword ptr [ebp - 0x18] //0068a074
        mov edx, dword ptr [ebp - 0x14] //0068a077
        mov ecx, dword ptr [eax + edx*8 + 4] //0068a07a
        mov dword ptr [ebp - 0x24], ecx //0068a07e
        jmp L_00689819 //0068a081
L_0068a086:
        mov eax, dword ptr [ebp - 0x24] //0068a086
        mov edx, dword ptr [ebp - 0x1c] //0068a089
        mov dword ptr [edx + 0x1c], eax //0068a08c
        jmp L_006895c7 //0068a08f
L_0068a094:
        mov eax, edx //0068a094
        mov edx, dword ptr [eax + 0x18] //0068a096
        test edx, edx //0068a099
        je L_0068a0a6 //0068a09b
        mov ecx, dword ptr [eax + 0x1c] //0068a09d
        mov ebx, dword ptr [ecx] //0068a0a0
        push edx //0068a0a2
        call dword ptr [ebx + 0x24] //0068a0a3
L_0068a0a6:
        mov dword ptr [ebp - 4], 0xffffffff //0068a0a6
        mov edx, dword ptr [ebp - 0x80] //0068a0ad
        xor eax, eax //0068a0b0
        cmp dword ptr [edx + 4], 0 //0068a0b2
        mov dword ptr [ebp - 0x28], edx //0068a0b6
        mov dword ptr [ebp - 0x2c], eax //0068a0b9
        jle L_0068a105 //0068a0bc
L_0068a0be:
        mov eax, dword ptr [ebp - 0x2c] //0068a0be
        lea edx, [eax + eax] //0068a0c1
        add edx, edx //0068a0c4
        lea esi, [edx + edx] //0068a0c6
        add esi, edx //0068a0c9
        mov ecx, dword ptr [ebp - 0x28] //0068a0cb
        add esi, dword ptr [ecx + 8] //0068a0ce
        mov dword ptr [ebp - 0x60], esi //0068a0d1
        mov dword ptr [ebp - 4], 6 //0068a0d4
        mov dword ptr [ebp - 4], 0xffffffff //0068a0db
        mov eax, dword ptr [ebp - 0x60] //0068a0e2
        mov ecx, dword ptr [eax] //0068a0e5
        test ecx, ecx //0068a0e7
        mov dword ptr [eax], 0 //0068a0e9
        je L_0068a0f6 //0068a0ef
        call releaseObject //0068a0f1
L_0068a0f6:
        mov eax, dword ptr [ebp - 0x2c] //0068a0f6
        inc eax //0068a0f9
        mov edx, dword ptr [ebp - 0x28] //0068a0fa
        mov dword ptr [ebp - 0x2c], eax //0068a0fd
        cmp eax, dword ptr [edx + 4] //0068a100
        jl L_0068a0be //0068a103
L_0068a105:
        mov eax, edx //0068a105
        mov edx, dword ptr [eax + 8] //0068a107
        test edx, edx //0068a10a
        je L_0068a117 //0068a10c
        mov ecx, dword ptr [eax + 0xc] //0068a10e
        mov ebx, dword ptr [ecx] //0068a111
        push edx //0068a113
        call dword ptr [ebx + 0x24] //0068a114
L_0068a117:
        mov eax, dword ptr [ebp - 0x20] //0068a117
        inc eax //0068a11a
        mov edx, dword ptr [ebp - 0x1c] //0068a11b
        mov dword ptr [ebp - 0x20], eax //0068a11e
        cmp eax, dword ptr [edx + 0x1c] //0068a121
        jl L_00689340 //0068a124
        jmp L_0068a086 //0068a12a
L_0068a12f:
        mov eax, dword ptr [ebp - 0x1c] //0068a12f
        mov edx, dword ptr [eax + 0x1c] //0068a132
        mov dword ptr [ebp - 0x24], edx //0068a135
        jmp L_006895c7 //0068a138
    }
}

extern "C" __declspec(naked) void raceMethod_0068d548() {
    __asm {
        push edi //0068d548
        push esi //0068d549
        push ebp //0068d54a
        push ebx //0068d54b
        sub esp, 0xfc //0068d54c
        mov dword ptr [esp + 0x14], ecx //0068d552
        xor ecx, ecx //0068d556
        xor eax, eax //0068d558
        mov dword ptr [esp + 0x18], edx //0068d55a
        mov dword ptr [esp + 0x1c], ecx //0068d55e
        jmp L_0068d569 //0068d562
L_0068d564:
        mov eax, dword ptr [esp + 0x20] //0068d564
        inc eax //0068d568
L_0068d569:
        mov edx, dword ptr [esp + 0x14] //0068d569
        cmp eax, dword ptr [edx + 0x1c] //0068d56d
        jge L_0068df48 //0068d570
        xor ebx, ebx //0068d576
        mov ecx, dword ptr [edx + 0x20] //0068d578
        lea esi, [eax + eax] //0068d57b
        add esi, esi //0068d57e
        add esi, esi //0068d580
        sub esi, eax //0068d582
        lea ebp, [esi + esi] //0068d584
        add ebp, ebp //0068d587
        add ebp, ebp //0068d589
        lea edi, [ecx + ebp] //0068d58b
        mov edx, dword ptr [edi + 4] //0068d58e
        mov dword ptr [esp + 0x28], ebp //0068d591
        mov ebp, dword ptr [esp + 0x110] //0068d595
        mov dword ptr [esp + 0x2c], ebx //0068d59c
        mov dword ptr [esp + 0x20], eax //0068d5a0
L_0068d5a4:
        mov eax, dword ptr [esp + 0x2c] //0068d5a4
        cmp eax, edx //0068d5a8
        jge L_0068d564 //0068d5aa
        mov ebx, eax //0068d5ac
        lea eax, [ebx + ebx] //0068d5ae
        add eax, eax //0068d5b1
        lea ebx, [eax + eax] //0068d5b3
        add ebx, eax //0068d5b6
        mov eax, dword ptr [edi + 8] //0068d5b8
        movzx eax, byte ptr [ebx + eax + 8] //0068d5bb
        test eax, eax //0068d5c0
        jne L_0068ddf9 //0068d5c2
        mov eax, dword ptr [edi + 8] //0068d5c8
        cmp dword ptr [ebx + eax], 0 //0068d5cb
        je L_0068ddf9 //0068d5cf
        mov eax, dword ptr [ebp] //0068d5d5
        push dword ptr [ecx + esi*8 + 0x20] //0068d5d8
        mov ecx, ebp //0068d5dc
        call dword ptr [eax + 0x10] //0068d5de
        mov dword ptr [esp + 0x24], eax //0068d5e1
        mov eax, dword ptr [esp + 0x14] //0068d5e5
        mov edx, dword ptr [eax + 0x20] //0068d5e9
        mov edi, dword ptr [edx + esi*8 + 8] //0068d5ec
        mov edx, dword ptr [ebx + edi] //0068d5f0
        mov edx, dword ptr [edx + 0xc] //0068d5f3
        mov dword ptr [esp + 0xf4], edx //0068d5f6
        mov eax, dword ptr [eax + 0x20] //0068d5fd
        mov eax, dword ptr [eax + esi*8 + 8] //0068d600
        mov ebx, dword ptr [ebx + eax] //0068d604
        mov eax, dword ptr [ebx + 0xc] //0068d607
        add eax, 0x10 //0068d60a
        mov dword ptr [esp + 0xf8], eax //0068d60d
        xor eax, eax //0068d614
        mov dword ptr [esp + 0x30], esi //0068d616
L_0068d61a:
        xor ecx, ecx //0068d61a
        mov edx, dword ptr [esp + eax*4 + 0xf4] //0068d61c
        mov edi, dword ptr [edx + 4] //0068d623
        mov dword ptr [esp + 0x38], edx //0068d626
        mov dword ptr [esp + 0x3c], ecx //0068d62a
        mov dword ptr [esp + 0x34], eax //0068d62e
L_0068d632:
        mov eax, dword ptr [esp + 0x3c] //0068d632
        cmp eax, edi //0068d636
        jae L_0068ddcf //0068d638
        mov esi, eax //0068d63e
        lea esi, [esi + esi] //0068d640
        add esi, esi //0068d643
        mov eax, dword ptr [esp + 0x38] //0068d645
        mov edx, dword ptr [eax + 8] //0068d649
        cmp dword ptr [edx + esi*8 + 8], 0 //0068d64c
        mov dword ptr [esp + 0x40], edx //0068d651
        je L_0068ddc6 //0068d655
        mov eax, edx //0068d65b
        mov edx, dword ptr [eax + esi*8] //0068d65d
        xor ebp, ebp //0068d660
        mov ebx, 0xffffffff //0068d662
        xor ecx, ecx //0068d667
        mov eax, dword ptr [edx + 0xc] //0068d669
        add eax, 0x4c //0068d66c
        cmp dword ptr [eax + 4], 0 //0068d66f
        jbe L_0068ddc6 //0068d673
        lea edi, [ecx + ecx] //0068d679
        add edi, edi //0068d67c
        sub edi, ecx //0068d67e
        add edi, edi //0068d680
        add edi, edi //0068d682
        add edi, edi //0068d684
        mov dword ptr [esp + 0x4c], ecx //0068d686
        mov dword ptr [esp + 0x48], edx //0068d68a
        mov dword ptr [esp + 0x44], esi //0068d68e
L_0068d692:
        mov esi, dword ptr [eax + 8] //0068d692
        cmp dword ptr [edi + esi], 1 //0068d695
        je L_0068defd //0068d699
        mov eax, dword ptr [edi + esi + 8] //0068d69f
L_0068d6a3:
        xor esi, esi //0068d6a3
        test eax, eax //0068d6a5
        je L_0068def3 //0068d6a7
        cmp eax, 0x10000 //0068d6ad
        je L_0068dee9 //0068d6b2
        cmp eax, 0x20000 //0068d6b8
        je L_0068dedf //0068d6bd
        cmp eax, 0x30000 //0068d6c3
        je L_0068ded5 //0068d6c8
        cmp eax, 0x60000 //0068d6ce
        je L_0068decb //0068d6d3
        cmp eax, 0x70000 //0068d6d9
        je L_0068d718 //0068d6de
        cmp eax, 0x40000 //0068d6e0
        jne L_0068d6ee //0068d6e5
        mov esi, 4 //0068d6e7
        jmp L_0068d71d //0068d6ec
L_0068d6ee:
        cmp eax, 0x50000 //0068d6ee
        jne L_0068d6fc //0068d6f3
        mov esi, 4 //0068d6f5
        jmp L_0068d71d //0068d6fa
L_0068d6fc:
        mov ecx, offset raceText_prog_engine_core_DynSceneRes_cpp //0068d6fc
        mov edx, 0x31b //0068d701
        call lrcTarget_0079455c //0068d706
        push offset raceText_Unknown_channel_type //0068d70b
        call lrcTarget_0079429c //0068d710
        pop ecx //0068d715
        jmp L_0068d71d //0068d716
L_0068d718:
        mov esi, 8 //0068d718
L_0068d71d:
        add ebp, esi //0068d71d
        add edi, 0x18 //0068d71f
        mov edx, dword ptr [esp + 0x4c] //0068d722
        inc edx //0068d726
        mov eax, dword ptr [esp + 0x48] //0068d727
        mov eax, dword ptr [eax + 0xc] //0068d72b
        mov dword ptr [esp + 0x4c], edx //0068d72e
        add eax, 0x4c //0068d732
        cmp edx, dword ptr [eax + 4] //0068d735
        jb L_0068d692 //0068d738
        mov esi, dword ptr [esp + 0x44] //0068d73e
        cmp ebx, -1 //0068d742
        jne L_0068d75e //0068d745
        mov eax, dword ptr [esp + 0x34] //0068d747
        mov edx, dword ptr [esp + eax*4 + 0xf4] //0068d74b
        mov edi, dword ptr [edx + 4] //0068d752
        mov dword ptr [esp + 0x38], edx //0068d755
        jmp L_0068ddc6 //0068d759
L_0068d75e:
        mov dword ptr [esp + 0x50], ebx //0068d75e
        mov edx, dword ptr [esp + 0x40] //0068d762
        mov edi, dword ptr [edx + esi*8 + 8] //0068d766
        mov ecx, dword ptr [edi + 0x10] //0068d76a
        mov eax, dword ptr [ecx] //0068d76d
        mov ebx, dword ptr [edx + esi*8 + 0x18] //0068d76f
        add ebx, ebx //0068d773
        mov edi, dword ptr [edx + esi*8 + 0x1c] //0068d775
        lea edx, [edi + edi] //0068d779
        add edx, edi //0068d77c
        add edx, edx //0068d77e
        lea edi, [esp + 0xc8] //0068d780
        push 2 //0068d787
        push edi //0068d789
        push edx //0068d78a
        push ebx //0068d78b
        mov ebx, dword ptr [esp + 0x60] //0068d78c
        call dword ptr [eax + 0x14] //0068d790
        mov dword ptr [esp + 0x50], ebx //0068d793
        mov edi, dword ptr [esp + 0x40] //0068d797
        mov edx, dword ptr [edi + esi*8 + 8] //0068d79b
        mov ecx, dword ptr [edx + 0xc] //0068d79f
        mov eax, dword ptr [ecx] //0068d7a2
        mov ebx, dword ptr [edi + esi*8 + 0x10] //0068d7a4
        imul ebx, ebp //0068d7a8
        mov edi, dword ptr [edi + esi*8 + 0x14] //0068d7ab
        imul edi, ebp //0068d7af
        lea edx, [esp + 0xcc] //0068d7b2
        push 2 //0068d7b9
        push edx //0068d7bb
        push edi //0068d7bc
        push ebx //0068d7bd
        mov ebx, dword ptr [esp + 0x60] //0068d7be
        call dword ptr [eax + 0x14] //0068d7c2
        xor eax, eax //0068d7c5
        mov edx, dword ptr [esp + 0x40] //0068d7c7
        cmp dword ptr [edx + esi*8 + 0x1c], 0 //0068d7cb
        jbe L_0068dd96 //0068d7d0
        lea edi, [eax + eax] //0068d7d6
        add edi, eax //0068d7d9
        add edi, edi //0068d7db
        mov dword ptr [esp + 0x4c], eax //0068d7dd
        mov dword ptr [esp + 0x50], ebx //0068d7e1
        mov dword ptr [esp + 0x5c], ebp //0068d7e5
        mov dword ptr [esp + 0x44], esi //0068d7e9
L_0068d7ed:
        mov edx, dword ptr [esp + 0xc8] //0068d7ed
        movzx ebx, word ptr [edi + edx] //0068d7f4
        mov ecx, dword ptr [esp + 0x40] //0068d7f8
        mov ebp, dword ptr [esp + 0x44] //0068d7fc
        movzx eax, word ptr [edi + edx + 2] //0068d800
        movzx esi, word ptr [edi + edx + 4] //0068d805
        sub ebx, dword ptr [ecx + ebp*8 + 0x10] //0068d80a
        sub eax, dword ptr [ecx + ebp*8 + 0x10] //0068d80e
        sub esi, dword ptr [ecx + ebp*8 + 0x10] //0068d812
        mov ebp, dword ptr [esp + 0xcc] //0068d816
        mov ecx, dword ptr [esp + 0x5c] //0068d81d
        imul ebx, ecx //0068d821
        mov edx, dword ptr [ebx + ebp] //0068d824
        imul eax, ecx //0068d827
        fld dword ptr [ebx + ebp] //0068d82a
        imul esi, ecx //0068d82d
        mov dword ptr [esp + 0xe8], edx //0068d830
        mov edx, dword ptr [ebx + ebp + 4] //0068d837
        fld dword ptr [ebx + ebp + 4] //0068d83b
        mov dword ptr [esp + 0xec], edx //0068d83f
        mov edx, dword ptr [ebx + ebp + 8] //0068d846
        fld dword ptr [ebx + ebp + 8] //0068d84a
        mov dword ptr [esp + 0xf0], edx //0068d84e
        mov edx, dword ptr [eax + ebp] //0068d855
        mov dword ptr [esp + 0xdc], edx //0068d858
        mov edx, dword ptr [eax + ebp + 4] //0068d85f
        mov dword ptr [esp + 0xe0], edx //0068d863
        mov eax, dword ptr [eax + ebp + 8] //0068d86a
        mov edx, dword ptr [esp + 0x24] //0068d86e
        mov dword ptr [esp + 0xe4], eax //0068d872
        mov eax, dword ptr [esi + ebp] //0068d879
        mov dword ptr [esp + 0xd0], eax //0068d87c
        mov eax, dword ptr [esi + ebp + 4] //0068d883
        mov dword ptr [esp + 0xd4], eax //0068d887
        mov eax, dword ptr [esi + ebp + 8] //0068d88e
        mov dword ptr [esp + 0xd8], eax //0068d892
        fxch st(2) //0068d899
        fmul dword ptr [edx] //0068d89b
        fadd dword ptr [edx + 0x24] //0068d89d
        fxch st(1) //0068d8a0
        fmul dword ptr [edx + 0xc] //0068d8a2
        faddp st(1), st //0068d8a5
        fxch st(1) //0068d8a7
        fmul dword ptr [edx + 0x18] //0068d8a9
        faddp st(1), st //0068d8ac
        fstp dword ptr [esp + 0xbc] //0068d8ae
        fld dword ptr [edx + 4] //0068d8b5
        fmul dword ptr [esp + 0xe8] //0068d8b8
        fadd dword ptr [edx + 0x28] //0068d8bf
        fld dword ptr [edx + 0x10] //0068d8c2
        fmul dword ptr [esp + 0xec] //0068d8c5
        faddp st(1), st //0068d8cc
        fld dword ptr [edx + 0x1c] //0068d8ce
        fmul dword ptr [esp + 0xf0] //0068d8d1
        faddp st(1), st //0068d8d8
        fstp dword ptr [esp + 0xc0] //0068d8da
        fld dword ptr [edx + 8] //0068d8e1
        fmul dword ptr [esp + 0xe8] //0068d8e4
        fadd dword ptr [edx + 0x2c] //0068d8eb
        fld dword ptr [edx + 0x14] //0068d8ee
        fmul dword ptr [esp + 0xec] //0068d8f1
        faddp st(1), st //0068d8f8
        fld dword ptr [edx + 0x20] //0068d8fa
        fmul dword ptr [esp + 0xf0] //0068d8fd
        faddp st(1), st //0068d904
        fstp dword ptr [esp + 0xc4] //0068d906
        mov eax, dword ptr [esp + 0xbc] //0068d90d
        mov dword ptr [esp + 0xe8], eax //0068d914
        mov eax, dword ptr [esp + 0xc0] //0068d91b
        mov dword ptr [esp + 0xec], eax //0068d922
        mov eax, dword ptr [esp + 0xc4] //0068d929
        mov dword ptr [esp + 0xf0], eax //0068d930
        fld dword ptr [edx] //0068d937
        fmul dword ptr [esp + 0xdc] //0068d939
        fadd dword ptr [edx + 0x24] //0068d940
        fld dword ptr [edx + 0xc] //0068d943
        fmul dword ptr [esp + 0xe0] //0068d946
        faddp st(1), st //0068d94d
        fld dword ptr [edx + 0x18] //0068d94f
        fmul dword ptr [esp + 0xe4] //0068d952
        faddp st(1), st //0068d959
        fstp dword ptr [esp + 0xb0] //0068d95b
        fld dword ptr [edx + 4] //0068d962
        fmul dword ptr [esp + 0xdc] //0068d965
        fadd dword ptr [edx + 0x28] //0068d96c
        fld dword ptr [edx + 0x10] //0068d96f
        fmul dword ptr [esp + 0xe0] //0068d972
        faddp st(1), st //0068d979
        fld dword ptr [edx + 0x1c] //0068d97b
        fmul dword ptr [esp + 0xe4] //0068d97e
        faddp st(1), st //0068d985
        fstp dword ptr [esp + 0xb4] //0068d987
        fld dword ptr [edx + 8] //0068d98e
        fmul dword ptr [esp + 0xdc] //0068d991
        fadd dword ptr [edx + 0x2c] //0068d998
        fld dword ptr [edx + 0x14] //0068d99b
        fmul dword ptr [esp + 0xe0] //0068d99e
        faddp st(1), st //0068d9a5
        fld dword ptr [edx + 0x20] //0068d9a7
        fmul dword ptr [esp + 0xe4] //0068d9aa
        faddp st(1), st //0068d9b1
        fstp dword ptr [esp + 0xb8] //0068d9b3
        mov eax, dword ptr [esp + 0xb0] //0068d9ba
        mov dword ptr [esp + 0xdc], eax //0068d9c1
        mov eax, dword ptr [esp + 0xb4] //0068d9c8
        mov dword ptr [esp + 0xe0], eax //0068d9cf
        mov eax, dword ptr [esp + 0xb8] //0068d9d6
        mov dword ptr [esp + 0xe4], eax //0068d9dd
        fld dword ptr [edx] //0068d9e4
        fmul dword ptr [esp + 0xd0] //0068d9e6
        fadd dword ptr [edx + 0x24] //0068d9ed
        fld dword ptr [edx + 0xc] //0068d9f0
        fmul dword ptr [esp + 0xd4] //0068d9f3
        faddp st(1), st //0068d9fa
        fld dword ptr [edx + 0x18] //0068d9fc
        fmul dword ptr [esp + 0xd8] //0068d9ff
        faddp st(1), st //0068da06
        fst dword ptr [esp + 0xa4] //0068da08
        fld dword ptr [edx + 4] //0068da0f
        fmul dword ptr [esp + 0xd0] //0068da12
        fadd dword ptr [edx + 0x28] //0068da19
        fld dword ptr [edx + 0x10] //0068da1c
        fmul dword ptr [esp + 0xd4] //0068da1f
        faddp st(1), st //0068da26
        fld dword ptr [edx + 0x1c] //0068da28
        fmul dword ptr [esp + 0xd8] //0068da2b
        faddp st(1), st //0068da32
        fstp dword ptr [esp + 0xa8] //0068da34
        fld dword ptr [edx + 8] //0068da3b
        fmul dword ptr [esp + 0xd0] //0068da3e
        fadd dword ptr [edx + 0x2c] //0068da45
        fld dword ptr [edx + 0x14] //0068da48
        fmul dword ptr [esp + 0xd4] //0068da4b
        faddp st(1), st //0068da52
        fld dword ptr [edx + 0x20] //0068da54
        fmul dword ptr [esp + 0xd8] //0068da57
        faddp st(1), st //0068da5e
        fstp dword ptr [esp + 0xac] //0068da60
        mov eax, dword ptr [esp + 0xa4] //0068da67
        mov dword ptr [esp + 0xd0], eax //0068da6e
        fld dword ptr [esp + 0xa8] //0068da75
        mov eax, dword ptr [esp + 0xa8] //0068da7c
        mov dword ptr [esp + 0xd4], eax //0068da83
        mov eax, dword ptr [esp + 0xac] //0068da8a
        mov dword ptr [esp + 0xd8], eax //0068da91
        mov eax, dword ptr [esp + 0x118] //0068da98
        fld dword ptr [esp + 0xe8] //0068da9f
        fsub st(2), st //0068daa6
        fst dword ptr [esp + 0x58] //0068daa8
        fld dword ptr [esp + 0xdc] //0068daac
        fsubrp st(1), st //0068dab3
        fst dword ptr [esp + 0x78] //0068dab5
        fld dword ptr [esp + 0xec] //0068dab9
        fsub st(2), st //0068dac0
        fst dword ptr [esp + 0x60] //0068dac2
        fld dword ptr [esp + 0xe0] //0068dac6
        fsubrp st(1), st //0068dacd
        fstp dword ptr [esp + 0x74] //0068dacf
        fld dword ptr [esp + 0xf0] //0068dad3
        fst dword ptr [esp + 0x54] //0068dada
        fld dword ptr [esp + 0xe4] //0068dade
        fsub st, st(1) //0068dae5
        fstp dword ptr [esp + 0x7c] //0068dae7
        fxch st(3) //0068daeb
        fst dword ptr [esp + 0x84] //0068daed
        fxch st(2) //0068daf4
        fst dword ptr [esp + 0x70] //0068daf6
        fld dword ptr [esp + 0xac] //0068dafa
        fsubrp st(4), st //0068db01
        fxch st(3) //0068db03
        fst dword ptr [esp + 0x6c] //0068db05
        fld dword ptr [eax + 8] //0068db09
        fld st //0068db0c
        fchs //0068db0e
        fmul st, st(5) //0068db10
        fxch st(1) //0068db12
        fmul st, st(4) //0068db14
        fld dword ptr [eax + 4] //0068db16
        fld st //0068db19
        fmul st, st(4) //0068db1b
        faddp st(3), st //0068db1d
        fchs //0068db1f
        fmulp st(5), st //0068db21
        fxch st(1) //0068db23
        fstp dword ptr [esp + 0x80] //0068db25
        fld dword ptr [eax] //0068db2c
        fld st //0068db2e
        fchs //0068db30
        fmulp st(3), st //0068db32
        fxch st(2) //0068db34
        faddp st(1), st //0068db36
        fxch st(4) //0068db38
        fmulp st(1), st //0068db3a
        faddp st(2), st //0068db3c
        fmul dword ptr [esp + 0x80] //0068db3e
        fld dword ptr [esp + 0x74] //0068db45
        fmul st, st(3) //0068db49
        faddp st(1), st //0068db4b
        fld dword ptr [esp + 0x7c] //0068db4d
        fmul st, st(2) //0068db51
        faddp st(1), st //0068db53
        fst dword ptr [esp + 0x68] //0068db55
        fcomp dword ptr [raceFactor_1eneg06f] //0068db59
        fnstsw ax //0068db5f
        sahf //0068db61
        jae L_0068db6f //0068db62
        fstp st(1) //0068db64
        fstp st //0068db66
        xor eax, eax //0068db68
        jmp L_0068dcc9 //0068db6a
L_0068db6f:
        mov eax, dword ptr [esp + 0x114] //0068db6f
        fld dword ptr [eax] //0068db76
        fsub dword ptr [esp + 0x58] //0068db78
        fst dword ptr [esp + 0x64] //0068db7c
        fld dword ptr [eax + 4] //0068db80
        fsub dword ptr [esp + 0x60] //0068db83
        fst dword ptr [esp + 0x58] //0068db87
        fmulp st(3), st //0068db8b
        fld dword ptr [eax + 8] //0068db8d
        fsub dword ptr [esp + 0x54] //0068db90
        fst dword ptr [esp + 0x60] //0068db94
        fmulp st(2), st //0068db98
        fld dword ptr [esp + 0x80] //0068db9a
        fmulp st(1), st //0068dba1
        faddp st(2), st //0068dba3
        faddp st(1), st //0068dba5
        fst dword ptr [esp + 0x80] //0068dba7
        fstp dword ptr [esp] //0068dbae
        call raceFloatSign //0068dbb1
        test eax, eax //0068dbb6
        jne L_0068dbca //0068dbb8
        fld dword ptr [esp + 0x80] //0068dbba
        fcomp dword ptr [esp + 0x68] //0068dbc1
        fnstsw ax //0068dbc5
        sahf //0068dbc7
        jbe L_0068dbd1 //0068dbc8
L_0068dbca:
        xor eax, eax //0068dbca
        jmp L_0068dcc9 //0068dbcc
L_0068dbd1:
        fld dword ptr [esp + 0x58] //0068dbd1
        fld st //0068dbd5
        mov eax, dword ptr [esp + 0x118] //0068dbd7
        fld dword ptr [esp + 0x7c] //0068dbde
        fmul st(1), st //0068dbe2
        fchs //0068dbe4
        fld dword ptr [esp + 0x74] //0068dbe6
        fld st //0068dbea
        fchs //0068dbec
        fld dword ptr [esp + 0x60] //0068dbee
        fmul st(1), st //0068dbf2
        fxch st(1) //0068dbf4
        faddp st(4), st //0068dbf6
        fxch st(3) //0068dbf8
        fst dword ptr [esp + 0x54] //0068dbfa
        fld dword ptr [esp + 0x64] //0068dbfe
        fmul st(3), st //0068dc02
        fmulp st(2), st //0068dc04
        fld dword ptr [esp + 0x78] //0068dc06
        fmul st(4), st //0068dc0a
        fxch st(4) //0068dc0c
        faddp st(3), st //0068dc0e
        fxch st(2) //0068dc10
        fst dword ptr [esp + 0x7c] //0068dc12
        fxch st(3) //0068dc16
        fchs //0068dc18
        fmulp st(4), st //0068dc1a
        faddp st(3), st //0068dc1c
        fxch st(2) //0068dc1e
        fst dword ptr [esp + 0x64] //0068dc20
        fld dword ptr [eax] //0068dc24
        fmulp st(3), st //0068dc26
        fld dword ptr [eax + 4] //0068dc28
        fmulp st(2), st //0068dc2b
        fxch st(1) //0068dc2d
        faddp st(2), st //0068dc2f
        fld dword ptr [eax + 8] //0068dc31
        fmulp st(1), st //0068dc34
        faddp st(1), st //0068dc36
        fst dword ptr [esp + 0x58] //0068dc38
        fstp dword ptr [esp] //0068dc3c
        call raceFloatSign //0068dc3f
        test eax, eax //0068dc44
        jne L_0068dc5e //0068dc46
        fld dword ptr [esp + 0x80] //0068dc48
        fadd dword ptr [esp + 0x58] //0068dc4f
        fld dword ptr [esp + 0x68] //0068dc53
        fcompp //0068dc57
        fnstsw ax //0068dc59
        sahf //0068dc5b
        jae L_0068dc62 //0068dc5c
L_0068dc5e:
        xor eax, eax //0068dc5e
        jmp L_0068dcc9 //0068dc60
L_0068dc62:
        fld dword ptr [esp + 0x84] //0068dc62
        fmul dword ptr [esp + 0x54] //0068dc69
        fld dword ptr [esp + 0x70] //0068dc6d
        fmul dword ptr [esp + 0x7c] //0068dc71
        faddp st(1), st //0068dc75
        fld dword ptr [esp + 0x6c] //0068dc77
        fmul dword ptr [esp + 0x64] //0068dc7b
        faddp st(1), st //0068dc7f
        fdiv dword ptr [esp + 0x68] //0068dc81
        fst dword ptr [esp + 0x84] //0068dc85
        fcomp dword ptr [raceFactor_0_0f] //0068dc8c
        fnstsw ax //0068dc92
        sahf //0068dc94
        jbe L_0068dcc7 //0068dc95
        mov edx, dword ptr [esp + 0x11c] //0068dc97
        fld dword ptr [esp + 0x84] //0068dc9e
        fcomp dword ptr [edx] //0068dca5
        fnstsw ax //0068dca7
        sahf //0068dca9
        jb L_0068dcb0 //0068dcaa
        xor eax, eax //0068dcac
        jmp L_0068dcc9 //0068dcae
L_0068dcb0:
        mov eax, dword ptr [esp + 0x11c] //0068dcb0
        fld dword ptr [esp + 0x84] //0068dcb7
        fstp dword ptr [eax] //0068dcbe
        mov eax, 1 //0068dcc0
        jmp L_0068dcc9 //0068dcc5
L_0068dcc7:
        xor eax, eax //0068dcc7
L_0068dcc9:
        test eax, eax //0068dcc9
        je L_0068dd76 //0068dccb
        mov eax, 1 //0068dcd1
        mov edx, dword ptr [esp + 0x18] //0068dcd6
        cmp edx, 0x20000 //0068dcda
        mov dword ptr [esp + 0x1c], eax //0068dce0
        je L_0068dea0 //0068dce4
        mov eax, edx //0068dcea
        cmp eax, 0x40000 //0068dcec
        je L_0068de02 //0068dcf1
L_0068dcf7:
        mov eax, dword ptr [esp + 0x24] //0068dcf7
        mov ebp, dword ptr [esp + 0x120] //0068dcfb
        fld dword ptr [eax] //0068dd02
        fmul dword ptr [ebp] //0068dd04
        fld dword ptr [eax + 0xc] //0068dd07
        fmul dword ptr [ebp + 4] //0068dd0a
        faddp st(1), st //0068dd0d
        fld dword ptr [eax + 0x18] //0068dd0f
        fmul dword ptr [ebp + 8] //0068dd12
        faddp st(1), st //0068dd15
        fstp dword ptr [esp + 0x98] //0068dd17
        fld dword ptr [eax + 4] //0068dd1e
        fmul dword ptr [ebp] //0068dd21
        fld dword ptr [eax + 0x10] //0068dd24
        fmul dword ptr [ebp + 4] //0068dd27
        faddp st(1), st //0068dd2a
        fld dword ptr [eax + 0x1c] //0068dd2c
        fmul dword ptr [ebp + 8] //0068dd2f
        faddp st(1), st //0068dd32
        fstp dword ptr [esp + 0x9c] //0068dd34
        fld dword ptr [eax + 8] //0068dd3b
        fmul dword ptr [ebp] //0068dd3e
        fld dword ptr [eax + 0x14] //0068dd41
        fmul dword ptr [ebp + 4] //0068dd44
        faddp st(1), st //0068dd47
        fld dword ptr [eax + 0x20] //0068dd49
        fmul dword ptr [ebp + 8] //0068dd4c
        faddp st(1), st //0068dd4f
        fstp dword ptr [esp + 0xa0] //0068dd51
        mov edx, dword ptr [esp + 0x98] //0068dd58
        mov dword ptr [ebp], edx //0068dd5f
        mov ecx, dword ptr [esp + 0x9c] //0068dd62
        mov dword ptr [ebp + 4], ecx //0068dd69
        mov ebx, dword ptr [esp + 0xa0] //0068dd6c
        mov dword ptr [ebp + 8], ebx //0068dd73
L_0068dd76:
        add edi, 6 //0068dd76
        mov eax, dword ptr [esp + 0x4c] //0068dd79
        inc eax //0068dd7d
        mov dword ptr [esp + 0x4c], eax //0068dd7e
        mov edx, dword ptr [esp + 0x40] //0068dd82
        mov ecx, dword ptr [esp + 0x44] //0068dd86
        cmp eax, dword ptr [edx + ecx*8 + 0x1c] //0068dd8a
        jb L_0068d7ed //0068dd8e
        mov esi, ecx //0068dd94
L_0068dd96:
        mov eax, edx //0068dd96
        mov edx, dword ptr [eax + esi*8 + 8] //0068dd98
        mov ecx, dword ptr [edx + 0x10] //0068dd9c
        mov ebx, dword ptr [ecx] //0068dd9f
        call dword ptr [ebx + 0x1c] //0068dda1
        mov eax, dword ptr [esp + 0x40] //0068dda4
        mov edx, dword ptr [eax + esi*8 + 8] //0068dda8
        mov ecx, dword ptr [edx + 0xc] //0068ddac
        mov ebx, dword ptr [ecx] //0068ddaf
        call dword ptr [ebx + 0x18] //0068ddb1
        mov eax, dword ptr [esp + 0x34] //0068ddb4
        mov edx, dword ptr [esp + eax*4 + 0xf4] //0068ddb8
        mov edi, dword ptr [edx + 4] //0068ddbf
        mov dword ptr [esp + 0x38], edx //0068ddc2
L_0068ddc6:
        inc dword ptr [esp + 0x3c] //0068ddc6
        jmp L_0068d632 //0068ddca
L_0068ddcf:
        mov eax, dword ptr [esp + 0x34] //0068ddcf
        inc eax //0068ddd3
        cmp eax, 2 //0068ddd4
        jb L_0068d61a //0068ddd7
        mov esi, dword ptr [esp + 0x30] //0068dddd
        mov ebp, dword ptr [esp + 0x110] //0068dde1
        mov eax, dword ptr [esp + 0x14] //0068dde8
        mov ecx, dword ptr [eax + 0x20] //0068ddec
        mov edx, dword ptr [esp + 0x28] //0068ddef
        lea edi, [edx + ecx] //0068ddf3
        mov edx, dword ptr [edi + 4] //0068ddf6
L_0068ddf9:
        inc dword ptr [esp + 0x2c] //0068ddf9
        jmp L_0068d5a4 //0068ddfd
L_0068de02:
        mov eax, dword ptr [esp + 0x50] //0068de02
        add eax, dword ptr [esp + 0xcc] //0068de06
        mov ebp, dword ptr [ebx + eax] //0068de0d
        mov edx, ebp //0068de10
        fld dword ptr [raceFactor_255_0f] //0068de12
        shr edx, 0x10 //0068de18
        movzx edx, dl //0068de1b
        mov dword ptr [esp + 4], edx //0068de1e
        mov ecx, ebp //0068de22
        shr ecx, 8 //0068de24
        fild dword ptr [esp + 4] //0068de27
        fdiv st, st(1) //0068de2b
        movzx ecx, cl //0068de2d
        mov dword ptr [esp + 0xc], ecx //0068de30
        mov ebx, ebp //0068de34
        and ebx, 0xff //0068de36
        shr ebp, 0x18 //0068de3c
        fild dword ptr [esp + 0xc] //0068de3f
        fdiv st, st(2) //0068de43
        mov edx, dword ptr [esp + 0x120] //0068de45
        mov dword ptr [esp + 0xc], ebx //0068de4c
        fild dword ptr [esp + 0xc] //0068de50
        fdiv st, st(3) //0068de54
        mov dword ptr [esp + 0xc], ebp //0068de56
        fild dword ptr [esp + 0xc] //0068de5a
        fdivrp st(4), st //0068de5e
        fxch st(2) //0068de60
        fstp dword ptr [esp + 0x88] //0068de62
        mov esi, dword ptr [esp + 0x88] //0068de69
        fstp dword ptr [esp + 0x8c] //0068de70
        fstp dword ptr [esp + 0x90] //0068de77
        fstp dword ptr [esp + 0x94] //0068de7e
        mov dword ptr [edx], esi //0068de85
        mov eax, dword ptr [esp + 0x8c] //0068de87
        mov dword ptr [edx + 4], eax //0068de8e
        mov eax, dword ptr [esp + 0x90] //0068de91
        mov dword ptr [edx + 8], eax //0068de98
        jmp L_0068dcf7 //0068de9b
L_0068dea0:
        mov eax, dword ptr [esp + 0x50] //0068dea0
        mov ebp, dword ptr [esp + 0x120] //0068dea4
        add eax, dword ptr [esp + 0xcc] //0068deab
        mov edx, dword ptr [ebx + eax] //0068deb2
        mov dword ptr [ebp], edx //0068deb5
        mov ecx, dword ptr [ebx + eax + 4] //0068deb8
        mov dword ptr [ebp + 4], ecx //0068debc
        mov ebx, dword ptr [ebx + eax + 8] //0068debf
        mov dword ptr [ebp + 8], ebx //0068dec3
        jmp L_0068dcf7 //0068dec6
L_0068decb:
        mov esi, 4 //0068decb
        jmp L_0068d71d //0068ded0
L_0068ded5:
        mov esi, 0x10 //0068ded5
        jmp L_0068d71d //0068deda
L_0068dedf:
        mov esi, 0xc //0068dedf
        jmp L_0068d71d //0068dee4
L_0068dee9:
        mov esi, 8 //0068dee9
        jmp L_0068d71d //0068deee
L_0068def3:
        mov esi, 4 //0068def3
        jmp L_0068d71d //0068def8
L_0068defd:
        cmp dword ptr [edi + esi + 4], 0 //0068defd
        jne L_0068df3f //0068df02
        mov eax, dword ptr [edi + esi + 8] //0068df04
        cmp eax, 0x20000 //0068df08
        je L_0068df34 //0068df0d
        cmp eax, 0x40000 //0068df0f
        je L_0068df34 //0068df14
        mov ecx, offset raceText_prog_engine_core_DynSceneRes_cpp //0068df16
        mov edx, 0x30a //0068df1b
        call lrcTarget_0079455c //0068df20
        push offset raceText_Invalid_normal_channel_type //0068df25
        call lrcTarget_0079429c //0068df2a
        pop ecx //0068df2f
        mov eax, dword ptr [edi + esi + 8] //0068df30
L_0068df34:
        mov dword ptr [esp + 0x18], eax //0068df34
        mov ebx, ebp //0068df38
        jmp L_0068d6a3 //0068df3a
L_0068df3f:
        mov eax, dword ptr [edi + esi + 8] //0068df3f
        jmp L_0068d6a3 //0068df43
L_0068df48:
        mov ecx, dword ptr [esp + 0x1c] //0068df48
        mov eax, ecx //0068df4c
        add esp, 0xfc //0068df4e
        pop ebx //0068df54
        pop ebp //0068df55
        pop esi //0068df56
        pop edi //0068df57
        ret 0x14 //0068df58
    }
}

extern "C" __declspec(naked) void raceMethod_0069bfe8() {
    __asm {
        push ebp //0069bfe8
        mov ebp, esp //0069bfe9
        push -1 //0069bfeb
        push 0 //0069bfed
        xor eax, eax //0069bff2
        push eax //0069bff8
        sub esp, 0x58 //0069c000
        mov dword ptr [ebp - 0x10], esp //0069c003
        mov dword ptr [ebp - 0x34], edi //0069c006
        mov dword ptr [ebp - 0x30], esi //0069c009
        mov dword ptr [ebp - 0x2c], ebx //0069c00c
        mov dword ptr [ebp - 0x1c], ecx //0069c00f
        mov edx, dword ptr [raceEditor + 0x4428] //0069c012
        xor eax, eax //0069c018
        mov dword ptr [ebp - 0x40], eax //0069c01a
        mov dword ptr [ebp - 0x44], eax //0069c01d
        mov dword ptr [ebp - 0x48], eax //0069c020
        mov dword ptr [ebp - 0x3c], edx //0069c023
        mov dword ptr [ebp - 0x60], 1 //0069c026
        mov dword ptr [ebp - 4], 0 //0069c02d
        mov edx, dword ptr [raceEditor + 0x4428] //0069c034
        xor eax, eax //0069c03a
        mov dword ptr [ebp - 0x54], eax //0069c03c
        mov dword ptr [ebp - 0x58], eax //0069c03f
        mov dword ptr [ebp - 0x5c], eax //0069c042
        mov dword ptr [ebp - 0x50], edx //0069c045
        mov dword ptr [ebp - 0x64], 1 //0069c048
        mov dword ptr [ebp - 4], 1 //0069c04f
        xor eax, eax //0069c056
        mov dword ptr [ebp - 0x28], eax //0069c058
L_0069c05b:
        mov eax, dword ptr [ebp - 0x28] //0069c05b
        lea ecx, [eax + eax] //0069c05e
        mov edx, dword ptr [ebp - 0x1c] //0069c061
        mov dword ptr [ebp - 0x18], ecx //0069c064
        mov esi, dword ptr [edx + ecx*8 + 0x24] //0069c067
        mov eax, dword ptr [ebp - 0x48] //0069c06b
        cmp eax, esi //0069c06e
        jl L_0069c077 //0069c070
        mov dword ptr [ebp - 0x44], esi //0069c072
        jmp L_0069c0aa //0069c075
L_0069c077:
        mov ecx, dword ptr [ebp - 0x3c] //0069c077
        lea eax, [esi + esi] //0069c07a
        add eax, eax //0069c07d
        mov dword ptr [ebp - 0x20], ecx //0069c07f
        mov edx, dword ptr [ecx] //0069c082
        push eax //0069c084
        push dword ptr [ebp - 0x40] //0069c085
        call dword ptr [edx + 0x20] //0069c088
        mov ebx, eax //0069c08b
        mov ecx, dword ptr [ebp - 0x20] //0069c08d
        mov edx, dword ptr [ecx] //0069c090
        push ebx //0069c092
        call dword ptr [edx + 8] //0069c093
        test ebx, ebx //0069c096
        je L_0069ce60 //0069c098
        mov dword ptr [ebp - 0x44], esi //0069c09e
        shr eax, 2 //0069c0a1
        mov dword ptr [ebp - 0x48], eax //0069c0a4
        mov dword ptr [ebp - 0x40], ebx //0069c0a7
L_0069c0aa:
        test eax, eax //0069c0aa
        jl L_0069c0b7 //0069c0ac
        mov dword ptr [ebp - 0x44], 0 //0069c0ae
        jmp L_0069c0e4 //0069c0b5
L_0069c0b7:
        mov esi, dword ptr [ebp - 0x3c] //0069c0b7
        mov eax, dword ptr [esi] //0069c0ba
        mov ecx, esi //0069c0bc
        push 0 //0069c0be
        push dword ptr [ebp - 0x40] //0069c0c0
        call dword ptr [eax + 0x20] //0069c0c3
        mov ebx, eax //0069c0c6
        mov edx, dword ptr [esi] //0069c0c8
        mov ecx, esi //0069c0ca
        push ebx //0069c0cc
        call dword ptr [edx + 8] //0069c0cd
        test ebx, ebx //0069c0d0
        je L_0069c0e4 //0069c0d2
        mov dword ptr [ebp - 0x44], 0 //0069c0d4
        shr eax, 2 //0069c0db
        mov dword ptr [ebp - 0x48], eax //0069c0de
        mov dword ptr [ebp - 0x40], ebx //0069c0e1
L_0069c0e4:
        mov eax, dword ptr [ebp - 0x1c] //0069c0e4
        mov edx, dword ptr [ebp - 0x18] //0069c0e7
        mov esi, dword ptr [eax + edx*8 + 0x24] //0069c0ea
        cmp esi, dword ptr [ebp - 0x5c] //0069c0ee
        jg L_0069c0f8 //0069c0f1
        mov dword ptr [ebp - 0x58], esi //0069c0f3
        jmp L_0069c135 //0069c0f6
L_0069c0f8:
        mov ecx, dword ptr [ebp - 0x50] //0069c0f8
        lea eax, [esi + esi] //0069c0fb
        add eax, eax //0069c0fe
        mov dword ptr [ebp - 0x20], ecx //0069c100
        mov edx, dword ptr [ecx] //0069c103
        push eax //0069c105
        push dword ptr [ebp - 0x54] //0069c106
        call dword ptr [edx + 0x20] //0069c109
        mov ebx, eax //0069c10c
        mov ecx, dword ptr [ebp - 0x20] //0069c10e
        mov edx, dword ptr [ecx] //0069c111
        push ebx //0069c113
        call dword ptr [edx + 8] //0069c114
        test ebx, ebx //0069c117
        je L_0069ce19 //0069c119
        mov dword ptr [ebp - 0x58], esi //0069c11f
        shr eax, 2 //0069c122
        mov edx, dword ptr [ebp - 0x18] //0069c125
        mov dword ptr [ebp - 0x5c], eax //0069c128
        mov eax, dword ptr [ebp - 0x1c] //0069c12b
        mov esi, dword ptr [eax + edx*8 + 0x24] //0069c12e
        mov dword ptr [ebp - 0x54], ebx //0069c132
L_0069c135:
        xor eax, eax //0069c135
        xor edx, edx //0069c137
        xor ecx, ecx //0069c139
        mov dword ptr [ebp - 0x24], eax //0069c13b
        test esi, esi //0069c13e
        jle L_0069c2ec //0069c140
        mov dword ptr [ebp - 0x38], 0 //0069c146
L_0069c14d:
        xor ecx, ecx //0069c14d
        mov eax, dword ptr [ebp - 0x1c] //0069c14f
        mov ebx, dword ptr [ebp - 0x18] //0069c152
        mov eax, dword ptr [eax + ebx*8 + 0xc4] //0069c155
        test eax, eax //0069c15c
        jle L_0069c193 //0069c15e
        mov ebx, dword ptr [ebp - 0x1c] //0069c160
        mov esi, dword ptr [ebp - 0x18] //0069c163
        mov edi, dword ptr [ebx + esi*8 + 0xc8] //0069c166
        cmp edx, dword ptr [edi] //0069c16d
        je L_0069c193 //0069c16f
        xor esi, esi //0069c171
L_0069c173:
        cmp edx, dword ptr [esi + edi + 4] //0069c173
        je L_0069c193 //0069c177
        cmp edx, dword ptr [esi + edi + 8] //0069c179
        je L_0069c193 //0069c17d
        inc ecx //0069c17f
        cmp ecx, eax //0069c180
        jge L_0069c193 //0069c182
        lea ebx, [ecx + ecx] //0069c184
        add ebx, ebx //0069c187
        lea esi, [ebx + ebx] //0069c189
        add esi, ebx //0069c18c
        cmp edx, dword ptr [esi + edi] //0069c18e
        jne L_0069c173 //0069c191
L_0069c193:
        cmp ecx, eax //0069c193
        jge L_0069ce02 //0069c195
        xor ecx, ecx //0069c19b
        mov eax, dword ptr [ebp - 0x44] //0069c19d
        test eax, eax //0069c1a0
        mov dword ptr [ebp - 0x14], eax //0069c1a2
        jle L_0069c1e9 //0069c1a5
        mov esi, dword ptr [ebp - 0x40] //0069c1a7
        mov ebx, dword ptr [ebp - 0x1c] //0069c1aa
        mov eax, dword ptr [ebp - 0x18] //0069c1ad
        mov ebx, dword ptr [ebx + eax*8 + 0x28] //0069c1b0
        lea edi, [edx + edx] //0069c1b4
        mov dword ptr [ebp - 0x20], edi //0069c1b7
        fld dword ptr [ebx + edx*8] //0069c1ba
L_0069c1bd:
        mov edi, dword ptr [esi + ecx*4] //0069c1bd
        fcom dword ptr [ebx + edi*8] //0069c1c0
        fnstsw ax //0069c1c3
        sahf //0069c1c5
        je L_0069c2cc //0069c1c6
L_0069c1cc:
        xor edi, edi //0069c1cc
L_0069c1ce:
        test edi, edi //0069c1ce
        jne L_0069c1df //0069c1d0
        inc ecx //0069c1d2
        mov eax, dword ptr [ebp - 0x14] //0069c1d3
        cmp ecx, eax //0069c1d6
        jl L_0069c1bd //0069c1d8
        jmp L_0069c29f //0069c1da
L_0069c1df:
        fstp st //0069c1df
        mov eax, 1 //0069c1e1
        mov dword ptr [ebp - 0x24], eax //0069c1e6
L_0069c1e9:
        mov eax, dword ptr [ebp - 0x14] //0069c1e9
        cmp ecx, eax //0069c1ec
        jl L_0069c281 //0069c1ee
        lea eax, [eax + 1] //0069c1f4
        mov ecx, dword ptr [ebp - 0x48] //0069c1f7
        cmp eax, ecx //0069c1fa
        jg L_0069c21b //0069c1fc
        mov ecx, dword ptr [ebp - 0x14] //0069c1fe
        mov edx, ecx //0069c201
        add edx, edx //0069c203
        add edx, edx //0069c205
        add edx, dword ptr [ebp - 0x40] //0069c207
        mov eax, dword ptr [ebp - 0x38] //0069c20a
        mov dword ptr [edx], eax //0069c20d
        mov eax, dword ptr [ebp - 0x44] //0069c20f
        inc eax //0069c212
        mov edx, dword ptr [ebp - 0x38] //0069c213
        mov dword ptr [ebp - 0x44], eax //0069c216
        jmp L_0069c281 //0069c219
L_0069c21b:
        jle L_0069c23c //0069c21b
        mov ecx, dword ptr [ebp - 0x14] //0069c21d
        add ecx, 8 //0069c220
        mov eax, 0x80000001 //0069c223
        imul ecx //0069c228
        mov eax, edx //0069c22a
        add eax, ecx //0069c22c
        sar eax, 2 //0069c22e
        sar ecx, 0x1f //0069c231
        sub eax, ecx //0069c234
        add eax, eax //0069c236
        add eax, eax //0069c238
        add eax, eax //0069c23a
L_0069c23c:
        mov ecx, dword ptr [ebp - 0x3c] //0069c23c
        add eax, eax //0069c23f
        add eax, eax //0069c241
        mov dword ptr [ebp - 0x20], ecx //0069c243
        mov ebx, dword ptr [ecx] //0069c246
        push eax //0069c248
        push dword ptr [ebp - 0x40] //0069c249
        call dword ptr [ebx + 0x20] //0069c24c
        mov ebx, eax //0069c24f
        mov ecx, dword ptr [ebp - 0x20] //0069c251
        mov edx, dword ptr [ecx] //0069c254
        push ebx //0069c256
        call dword ptr [edx + 8] //0069c257
        test ebx, ebx //0069c25a
        je L_0069c2a6 //0069c25c
        shr eax, 2 //0069c25e
        mov edx, dword ptr [ebp - 0x44] //0069c261
        mov ecx, edx //0069c264
        mov dword ptr [ebp - 0x48], eax //0069c266
        mov dword ptr [ebp - 0x40], ebx //0069c269
        add edx, edx //0069c26c
        add edx, edx //0069c26e
        add ebx, edx //0069c270
        mov edx, dword ptr [ebp - 0x38] //0069c272
        mov dword ptr [ebx], edx //0069c275
        mov edx, dword ptr [ebp - 0x44] //0069c277
        inc edx //0069c27a
        mov dword ptr [ebp - 0x44], edx //0069c27b
        mov edx, dword ptr [ebp - 0x38] //0069c27e
L_0069c281:
        mov eax, dword ptr [ebp - 0x54] //0069c281
        mov dword ptr [eax + edx*4], ecx //0069c284
L_0069c287:
        mov edx, dword ptr [ebp - 0x38] //0069c287
        inc edx //0069c28a
        mov eax, dword ptr [ebp - 0x1c] //0069c28b
        mov ecx, dword ptr [ebp - 0x18] //0069c28e
        cmp edx, dword ptr [eax + ecx*8 + 0x24] //0069c291
        jge L_0069c2ea //0069c295
        mov dword ptr [ebp - 0x38], edx //0069c297
        jmp L_0069c14d //0069c29a
L_0069c29f:
        fstp st //0069c29f
        jmp L_0069c1e9 //0069c2a1
L_0069c2a6:
        lea ebx, [ebp - 0x44] //0069c2a6
        lea eax, [ebp - 0x38] //0069c2a9
        lea ecx, [ebp - 0x40] //0069c2ac
        push 8 //0069c2af
        lea edx, [ebp - 0x48] //0069c2b1
        push eax //0069c2b4
        push 4 //0069c2b5
        push 1 //0069c2b7
        push dword ptr [ebp - 0x44] //0069c2b9
        push dword ptr [ebp - 0x3c] //0069c2bc
        push ebx //0069c2bf
        call lrcTarget_00796d70 //0069c2c0
        mov ecx, eax //0069c2c5
        mov edx, dword ptr [ebp - 0x38] //0069c2c7
        jmp L_0069c281 //0069c2ca
L_0069c2cc:
        fld dword ptr [ebx + edi*8 + 4] //0069c2cc
        mov edi, dword ptr [ebp - 0x20] //0069c2d0
        fcomp dword ptr [ebx + edi*4 + 4] //0069c2d3
        fnstsw ax //0069c2d7
        sahf //0069c2d9
        jne L_0069c1cc //0069c2da
        mov edi, 1 //0069c2e0
        jmp L_0069c1ce //0069c2e5
L_0069c2ea:
        mov ecx, edx //0069c2ea
L_0069c2ec:
        mov eax, dword ptr [ebp - 0x24] //0069c2ec
        test eax, eax //0069c2ef
        jne L_0069c30b //0069c2f1
        mov dword ptr [ebp - 0x38], ecx //0069c2f3
L_0069c2f6:
        mov eax, dword ptr [ebp - 0x28] //0069c2f6
        inc eax //0069c2f9
        cmp eax, 0xa //0069c2fa
        mov dword ptr [ebp - 0x28], eax //0069c2fd
        jl L_0069c05b //0069c300
        jmp L_0069c475 //0069c306
L_0069c30b:
        xor edx, edx //0069c30b
        mov ebx, dword ptr [ebp - 0x44] //0069c30d
        test ebx, ebx //0069c310
        mov dword ptr [ebp - 0x38], 0 //0069c312
        jle L_0069c34b //0069c319
L_0069c31b:
        mov eax, dword ptr [ebp - 0x40] //0069c31b
        mov eax, dword ptr [eax + edx*4] //0069c31e
        cmp eax, edx //0069c321
        je L_0069c343 //0069c323
        mov ecx, dword ptr [ebp - 0x1c] //0069c325
        mov ebx, dword ptr [ebp - 0x18] //0069c328
        mov edi, dword ptr [ecx + ebx*8 + 0x28] //0069c32b
        mov esi, dword ptr [edi + eax*8] //0069c32f
        mov dword ptr [edi + edx*8], esi //0069c332
        mov eax, dword ptr [edi + eax*8 + 4] //0069c335
        mov dword ptr [edi + edx*8 + 4], eax //0069c339
        mov ebx, dword ptr [ebp - 0x44] //0069c33d
        mov edx, dword ptr [ebp - 0x38] //0069c340
L_0069c343:
        inc edx //0069c343
        cmp edx, ebx //0069c344
        mov dword ptr [ebp - 0x38], edx //0069c346
        jl L_0069c31b //0069c349
L_0069c34b:
        mov eax, dword ptr [ebp - 0x1c] //0069c34b
        mov edx, dword ptr [ebp - 0x18] //0069c34e
        cmp ebx, dword ptr [eax + edx*8 + 0x20] //0069c351
        jg L_0069c361 //0069c355
        mov esi, dword ptr [eax + edx*8 + 0x28] //0069c357
        mov dword ptr [eax + edx*8 + 0x24], ebx //0069c35b
        jmp L_0069c3a4 //0069c35f
L_0069c361:
        mov esi, eax //0069c361
        mov edi, edx //0069c363
        mov ecx, dword ptr [esi + edi*8 + 0x2c] //0069c365
        mov dword ptr [ebp - 0x24], ecx //0069c369
        lea edx, [ebx + ebx] //0069c36c
        add edx, edx //0069c36f
        add edx, edx //0069c371
        mov eax, dword ptr [ecx] //0069c373
        push edx //0069c375
        push dword ptr [esi + edi*8 + 0x28] //0069c376
        call dword ptr [eax + 0x20] //0069c37a
        mov esi, eax //0069c37d
        mov ecx, dword ptr [ebp - 0x24] //0069c37f
        mov edx, dword ptr [ecx] //0069c382
        push esi //0069c384
        call dword ptr [edx + 8] //0069c385
        test esi, esi //0069c388
        je L_0069c463 //0069c38a
        mov edx, dword ptr [ebp - 0x1c] //0069c390
        mov ecx, edi //0069c393
        shr eax, 3 //0069c395
        mov dword ptr [edx + ecx*8 + 0x24], ebx //0069c398
        mov dword ptr [edx + ecx*8 + 0x20], eax //0069c39c
        mov dword ptr [edx + ecx*8 + 0x28], esi //0069c3a0
L_0069c3a4:
        mov edx, dword ptr [ebp - 0x1c] //0069c3a4
        mov edi, dword ptr [ebp - 0x18] //0069c3a7
        mov ecx, dword ptr [edx + edi*8 + 0x2c] //0069c3aa
        mov dword ptr [ebp - 0x20], ecx //0069c3ae
        add ebx, ebx //0069c3b1
        add ebx, ebx //0069c3b3
        add ebx, ebx //0069c3b5
        mov edx, dword ptr [ecx] //0069c3b7
        push ebx //0069c3b9
        push esi //0069c3ba
        call dword ptr [edx + 0x18] //0069c3bb
        mov ecx, dword ptr [ebp - 0x20] //0069c3be
        mov edx, dword ptr [ecx] //0069c3c1
        push esi //0069c3c3
        call dword ptr [edx + 8] //0069c3c4
        shr eax, 3 //0069c3c7
        mov edx, dword ptr [ebp - 0x1c] //0069c3ca
        mov ecx, edi //0069c3cd
        mov dword ptr [edx + ecx*8 + 0x20], eax //0069c3cf
        xor esi, esi //0069c3d3
        cmp dword ptr [edx + ecx*8 + 0xc4], 0 //0069c3d5
        mov dword ptr [ebp - 0x38], 0 //0069c3dd
        jle L_0069c2f6 //0069c3e4
L_0069c3ea:
        mov edx, dword ptr [ebp - 0x1c] //0069c3ea
        mov eax, dword ptr [ebp - 0x18] //0069c3ed
        mov ebx, dword ptr [edx + eax*8 + 0xc8] //0069c3f0
        add esi, esi //0069c3f7
        add esi, esi //0069c3f9
        lea ecx, [esi + esi] //0069c3fb
        add ecx, esi //0069c3fe
        mov edi, dword ptr [ecx + ebx] //0069c400
        mov esi, dword ptr [ebp - 0x54] //0069c403
        mov esi, dword ptr [esi + edi*4] //0069c406
        mov dword ptr [ecx + ebx], esi //0069c409
        mov ecx, dword ptr [ebp - 0x38] //0069c40c
        mov edi, dword ptr [edx + eax*8 + 0xc8] //0069c40f
        add ecx, ecx //0069c416
        add ecx, ecx //0069c418
        lea esi, [ecx + ecx] //0069c41a
        add esi, ecx //0069c41d
        mov ebx, dword ptr [esi + edi + 4] //0069c41f
        mov ecx, dword ptr [ebp - 0x54] //0069c423
        mov ecx, dword ptr [ecx + ebx*4] //0069c426
        mov dword ptr [esi + edi + 4], ecx //0069c429
        mov esi, dword ptr [ebp - 0x38] //0069c42d
        mov ebx, dword ptr [edx + eax*8 + 0xc8] //0069c430
        add esi, esi //0069c437
        add esi, esi //0069c439
        lea ecx, [esi + esi] //0069c43b
        add ecx, esi //0069c43e
        mov edi, dword ptr [ecx + ebx + 8] //0069c440
        mov esi, dword ptr [ebp - 0x54] //0069c444
        mov esi, dword ptr [esi + edi*4] //0069c447
        mov dword ptr [ecx + ebx + 8], esi //0069c44a
        mov esi, dword ptr [ebp - 0x38] //0069c44e
        inc esi //0069c451
        cmp esi, dword ptr [edx + eax*8 + 0xc4] //0069c452
        mov dword ptr [ebp - 0x38], esi //0069c459
        jl L_0069c3ea //0069c45c
        jmp L_0069c2f6 //0069c45e
L_0069c463:
        mov eax, dword ptr [ebp - 0x1c] //0069c463
        mov edx, edi //0069c466
        mov ebx, dword ptr [eax + edx*8 + 0x24] //0069c468
        mov esi, dword ptr [eax + edx*8 + 0x28] //0069c46c
        jmp L_0069c3a4 //0069c470
L_0069c475:
        mov eax, dword ptr [ebp - 0x1c] //0069c475
        mov edi, dword ptr [eax + 0x164] //0069c478
        mov eax, dword ptr [ebp - 0x48] //0069c47e
        cmp eax, edi //0069c481
        jl L_0069c48a //0069c483
        mov dword ptr [ebp - 0x44], edi //0069c485
        jmp L_0069c4bb //0069c488
L_0069c48a:
        mov esi, dword ptr [ebp - 0x3c] //0069c48a
        lea eax, [edi + edi] //0069c48d
        add eax, eax //0069c490
        mov edx, dword ptr [esi] //0069c492
        mov ecx, esi //0069c494
        push eax //0069c496
        push dword ptr [ebp - 0x40] //0069c497
        call dword ptr [edx + 0x20] //0069c49a
        mov ebx, eax //0069c49d
        mov edx, dword ptr [esi] //0069c49f
        mov ecx, esi //0069c4a1
        push ebx //0069c4a3
        call dword ptr [edx + 8] //0069c4a4
        test ebx, ebx //0069c4a7
        je L_0069cdbb //0069c4a9
        mov dword ptr [ebp - 0x44], edi //0069c4af
        shr eax, 2 //0069c4b2
        mov dword ptr [ebp - 0x48], eax //0069c4b5
        mov dword ptr [ebp - 0x40], ebx //0069c4b8
L_0069c4bb:
        test eax, eax //0069c4bb
        jl L_0069c4c8 //0069c4bd
        mov dword ptr [ebp - 0x44], 0 //0069c4bf
        jmp L_0069c4f5 //0069c4c6
L_0069c4c8:
        mov esi, dword ptr [ebp - 0x3c] //0069c4c8
        mov eax, dword ptr [esi] //0069c4cb
        mov ecx, esi //0069c4cd
        push 0 //0069c4cf
        push dword ptr [ebp - 0x40] //0069c4d1
        call dword ptr [eax + 0x20] //0069c4d4
        mov ebx, eax //0069c4d7
        mov edx, dword ptr [esi] //0069c4d9
        mov ecx, esi //0069c4db
        push ebx //0069c4dd
        call dword ptr [edx + 8] //0069c4de
        test ebx, ebx //0069c4e1
        je L_0069c4f5 //0069c4e3
        mov dword ptr [ebp - 0x44], 0 //0069c4e5
        shr eax, 2 //0069c4ec
        mov dword ptr [ebp - 0x48], eax //0069c4ef
        mov dword ptr [ebp - 0x40], ebx //0069c4f2
L_0069c4f5:
        mov eax, dword ptr [ebp - 0x1c] //0069c4f5
        mov edi, dword ptr [eax + 0x164] //0069c4f8
        cmp edi, dword ptr [ebp - 0x5c] //0069c4fe
        jg L_0069c508 //0069c501
        mov dword ptr [ebp - 0x58], edi //0069c503
        jmp L_0069c542 //0069c506
L_0069c508:
        mov esi, dword ptr [ebp - 0x50] //0069c508
        lea eax, [edi + edi] //0069c50b
        add eax, eax //0069c50e
        mov edx, dword ptr [esi] //0069c510
        mov ecx, esi //0069c512
        push eax //0069c514
        push dword ptr [ebp - 0x54] //0069c515
        call dword ptr [edx + 0x20] //0069c518
        mov ebx, eax //0069c51b
        mov edx, dword ptr [esi] //0069c51d
        mov ecx, esi //0069c51f
        push ebx //0069c521
        call dword ptr [edx + 8] //0069c522
        test ebx, ebx //0069c525
        je L_0069cd74 //0069c527
        mov dword ptr [ebp - 0x58], edi //0069c52d
        shr eax, 2 //0069c530
        mov dword ptr [ebp - 0x5c], eax //0069c533
        mov eax, dword ptr [ebp - 0x1c] //0069c536
        mov edi, dword ptr [eax + 0x164] //0069c539
        mov dword ptr [ebp - 0x54], ebx //0069c53f
L_0069c542:
        xor eax, eax //0069c542
        xor edx, edx //0069c544
        test edi, edi //0069c546
        mov dword ptr [ebp - 0x28], eax //0069c548
        mov eax, 0 //0069c54b
        mov dword ptr [ebp - 0x14], edx //0069c550
        jle L_0069c74f //0069c553
        mov dword ptr [ebp - 0x4c], 0 //0069c559
L_0069c560:
        xor ebx, ebx //0069c560
        mov eax, dword ptr [ebp - 0x1c] //0069c562
        mov ecx, dword ptr [eax + 0x174] //0069c565
        test ecx, ecx //0069c56b
        jle L_0069c5a6 //0069c56d
        mov edx, eax //0069c56f
        mov edx, dword ptr [edx + 0x178] //0069c571
        mov eax, dword ptr [ebp - 0x14] //0069c577
        cmp eax, dword ptr [edx] //0069c57a
        je L_0069c5a6 //0069c57c
        xor eax, eax //0069c57e
L_0069c580:
        mov esi, dword ptr [ebp - 0x14] //0069c580
        cmp esi, dword ptr [edx + eax + 4] //0069c583
        je L_0069c5a6 //0069c587
        cmp esi, dword ptr [edx + eax + 8] //0069c589
        je L_0069c5a6 //0069c58d
        inc ebx //0069c58f
        cmp ebx, ecx //0069c590
        jge L_0069c5a6 //0069c592
        lea esi, [ebx + ebx] //0069c594
        add esi, esi //0069c597
        lea eax, [esi + esi] //0069c599
        add eax, esi //0069c59c
        mov edi, dword ptr [ebp - 0x14] //0069c59e
        cmp edi, dword ptr [edx + eax] //0069c5a1
        jne L_0069c580 //0069c5a4
L_0069c5a6:
        cmp ebx, ecx //0069c5a6
        jge L_0069c72e //0069c5a8
        xor edx, edx //0069c5ae
        mov eax, dword ptr [ebp - 0x44] //0069c5b0
        test eax, eax //0069c5b3
        mov dword ptr [ebp - 0x20], eax //0069c5b5
        jle L_0069c600 //0069c5b8
        mov esi, dword ptr [ebp - 0x40] //0069c5ba
        mov ebx, dword ptr [ebp - 0x1c] //0069c5bd
        mov ebx, dword ptr [ebx + 0x168] //0069c5c0
        mov eax, dword ptr [ebp - 0x14] //0069c5c6
        lea ecx, [eax + eax] //0069c5c9
        mov dword ptr [ebp - 0x24], ecx //0069c5cc
        fld dword ptr [ebx + ecx*8] //0069c5cf
L_0069c5d2:
        mov ecx, dword ptr [esi + edx*4] //0069c5d2
        add ecx, ecx //0069c5d5
        fcom dword ptr [ebx + ecx*8] //0069c5d7
        fnstsw ax //0069c5da
        sahf //0069c5dc
        je L_0069c6ec //0069c5dd
L_0069c5e3:
        xor ecx, ecx //0069c5e3
L_0069c5e5:
        test ecx, ecx //0069c5e5
        jne L_0069c5f6 //0069c5e7
        inc edx //0069c5e9
        mov eax, dword ptr [ebp - 0x20] //0069c5ea
        cmp edx, eax //0069c5ed
        jl L_0069c5d2 //0069c5ef
        jmp L_0069c748 //0069c5f1
L_0069c5f6:
        fstp st //0069c5f6
        mov eax, 1 //0069c5f8
        mov dword ptr [ebp - 0x28], eax //0069c5fd
L_0069c600:
        mov eax, dword ptr [ebp - 0x20] //0069c600
        cmp edx, eax //0069c603
        jl L_0069c69c //0069c605
        lea eax, [eax + 1] //0069c60b
        mov ecx, dword ptr [ebp - 0x48] //0069c60e
        cmp eax, ecx //0069c611
        jg L_0069c635 //0069c613
        mov edx, dword ptr [ebp - 0x20] //0069c615
        mov ecx, edx //0069c618
        add ecx, ecx //0069c61a
        add ecx, ecx //0069c61c
        add ecx, dword ptr [ebp - 0x40] //0069c61e
        mov eax, dword ptr [ebp - 0x4c] //0069c621
        mov dword ptr [ecx], eax //0069c624
        mov eax, dword ptr [ebp - 0x44] //0069c626
        inc eax //0069c629
        mov ecx, dword ptr [ebp - 0x4c] //0069c62a
        mov dword ptr [ebp - 0x14], ecx //0069c62d
        mov dword ptr [ebp - 0x44], eax //0069c630
        jmp L_0069c69c //0069c633
L_0069c635:
        jle L_0069c656 //0069c635
        mov ecx, dword ptr [ebp - 0x20] //0069c637
        add ecx, 8 //0069c63a
        mov eax, 0x80000001 //0069c63d
        imul ecx //0069c642
        mov eax, edx //0069c644
        add eax, ecx //0069c646
        sar eax, 2 //0069c648
        sar ecx, 0x1f //0069c64b
        sub eax, ecx //0069c64e
        add eax, eax //0069c650
        add eax, eax //0069c652
        add eax, eax //0069c654
L_0069c656:
        mov esi, dword ptr [ebp - 0x3c] //0069c656
        add eax, eax //0069c659
        add eax, eax //0069c65b
        mov ebx, dword ptr [esi] //0069c65d
        mov ecx, esi //0069c65f
        push eax //0069c661
        push dword ptr [ebp - 0x40] //0069c662
        call dword ptr [ebx + 0x20] //0069c665
        mov ebx, eax //0069c668
        mov edx, dword ptr [esi] //0069c66a
        mov ecx, esi //0069c66c
        push ebx //0069c66e
        call dword ptr [edx + 8] //0069c66f
        test ebx, ebx //0069c672
        je L_0069c6c3 //0069c674
        shr eax, 2 //0069c676
        mov ecx, dword ptr [ebp - 0x44] //0069c679
        mov edx, ecx //0069c67c
        mov dword ptr [ebp - 0x48], eax //0069c67e
        mov dword ptr [ebp - 0x40], ebx //0069c681
        add ecx, ecx //0069c684
        add ecx, ecx //0069c686
        add ebx, ecx //0069c688
        mov ecx, dword ptr [ebp - 0x4c] //0069c68a
        mov dword ptr [ebx], ecx //0069c68d
        mov ecx, dword ptr [ebp - 0x44] //0069c68f
        inc ecx //0069c692
        mov eax, dword ptr [ebp - 0x4c] //0069c693
        mov dword ptr [ebp - 0x44], ecx //0069c696
        mov dword ptr [ebp - 0x14], eax //0069c699
L_0069c69c:
        mov eax, dword ptr [ebp - 0x54] //0069c69c
        mov ecx, dword ptr [ebp - 0x14] //0069c69f
        mov dword ptr [eax + ecx*4], edx //0069c6a2
L_0069c6a5:
        mov eax, dword ptr [ebp - 0x4c] //0069c6a5
        inc eax //0069c6a8
        mov edx, dword ptr [ebp - 0x1c] //0069c6a9
        mov dword ptr [ebp - 0x14], eax //0069c6ac
        cmp eax, dword ptr [edx + 0x164] //0069c6af
        jge L_0069c74f //0069c6b5
        mov dword ptr [ebp - 0x4c], eax //0069c6bb
        jmp L_0069c560 //0069c6be
L_0069c6c3:
        lea ebx, [ebp - 0x44] //0069c6c3
        lea eax, [ebp - 0x4c] //0069c6c6
        lea ecx, [ebp - 0x40] //0069c6c9
        push 8 //0069c6cc
        lea edx, [ebp - 0x48] //0069c6ce
        push eax //0069c6d1
        push 4 //0069c6d2
        push 1 //0069c6d4
        push dword ptr [ebp - 0x44] //0069c6d6
        push dword ptr [ebp - 0x3c] //0069c6d9
        push ebx //0069c6dc
        call lrcTarget_00796d70 //0069c6dd
        mov edx, eax //0069c6e2
        mov ecx, dword ptr [ebp - 0x4c] //0069c6e4
        mov dword ptr [ebp - 0x14], ecx //0069c6e7
        jmp L_0069c69c //0069c6ea
L_0069c6ec:
        fld dword ptr [ebx + ecx*8 + 4] //0069c6ec
        mov edi, dword ptr [ebp - 0x24] //0069c6f0
        fcomp dword ptr [ebx + edi*8 + 4] //0069c6f3
        fnstsw ax //0069c6f7
        sahf //0069c6f9
        jne L_0069c5e3 //0069c6fa
        fld dword ptr [ebx + ecx*8 + 8] //0069c700
        fcomp dword ptr [ebx + edi*8 + 8] //0069c704
        fnstsw ax //0069c708
        sahf //0069c70a
        jne L_0069c5e3 //0069c70b
        fld dword ptr [ebx + ecx*8 + 0xc] //0069c711
        mov ecx, edi //0069c715
        fcomp dword ptr [ebx + ecx*8 + 0xc] //0069c717
        fnstsw ax //0069c71b
        sahf //0069c71d
        jne L_0069c5e3 //0069c71e
        mov ecx, 1 //0069c724
        jmp L_0069c5e5 //0069c729
L_0069c72e:
        mov eax, dword ptr [ebp - 0x54] //0069c72e
        mov edx, dword ptr [ebp - 0x14] //0069c731
        mov ecx, 1 //0069c734
        mov dword ptr [eax + edx*4], 0 //0069c739
        mov dword ptr [ebp - 0x28], ecx //0069c740
        jmp L_0069c6a5 //0069c743
L_0069c748:
        fstp st //0069c748
        jmp L_0069c600 //0069c74a
L_0069c74f:
        mov edx, dword ptr [ebp - 0x28] //0069c74f
        test edx, edx //0069c752
        je L_0069c7b2 //0069c754
        xor ecx, ecx //0069c756
        mov ebx, dword ptr [ebp - 0x44] //0069c758
        test ebx, ebx //0069c75b
        mov dword ptr [ebp - 0x4c], 0 //0069c75d
        jle L_0069c99e //0069c764
L_0069c76a:
        mov eax, dword ptr [ebp - 0x40] //0069c76a
        mov edx, dword ptr [eax + ecx*4] //0069c76d
        cmp edx, ecx //0069c770
        je L_0069c7a5 //0069c772
        mov ebx, dword ptr [ebp - 0x1c] //0069c774
        mov eax, dword ptr [ebx + 0x168] //0069c777
        add edx, edx //0069c77d
        add ecx, ecx //0069c77f
        mov esi, dword ptr [eax + edx*8] //0069c781
        mov dword ptr [eax + ecx*8], esi //0069c784
        mov edi, dword ptr [eax + edx*8 + 4] //0069c787
        mov dword ptr [eax + ecx*8 + 4], edi //0069c78b
        mov ebx, dword ptr [eax + edx*8 + 8] //0069c78f
        mov dword ptr [eax + ecx*8 + 8], ebx //0069c793
        mov edx, dword ptr [eax + edx*8 + 0xc] //0069c797
        mov dword ptr [eax + ecx*8 + 0xc], edx //0069c79b
        mov ebx, dword ptr [ebp - 0x44] //0069c79f
        mov ecx, dword ptr [ebp - 0x4c] //0069c7a2
L_0069c7a5:
        inc ecx //0069c7a5
        cmp ecx, ebx //0069c7a6
        mov dword ptr [ebp - 0x4c], ecx //0069c7a8
        jl L_0069c76a //0069c7ab
        jmp L_0069c99e //0069c7ad
L_0069c7b2:
        mov dword ptr [ebp - 0x4c], eax //0069c7b2
L_0069c7b5:
        mov eax, dword ptr [ebp - 0x1c] //0069c7b5
        mov edi, dword ptr [eax + 0x1c4] //0069c7b8
        mov eax, dword ptr [ebp - 0x48] //0069c7be
        cmp eax, edi //0069c7c1
        jl L_0069c7ca //0069c7c3
        mov dword ptr [ebp - 0x44], edi //0069c7c5
        jmp L_0069c7fb //0069c7c8
L_0069c7ca:
        mov esi, dword ptr [ebp - 0x3c] //0069c7ca
        lea eax, [edi + edi] //0069c7cd
        add eax, eax //0069c7d0
        mov edx, dword ptr [esi] //0069c7d2
        mov ecx, esi //0069c7d4
        push eax //0069c7d6
        push dword ptr [ebp - 0x40] //0069c7d7
        call dword ptr [edx + 0x20] //0069c7da
        mov ebx, eax //0069c7dd
        mov edx, dword ptr [esi] //0069c7df
        mov ecx, esi //0069c7e1
        push ebx //0069c7e3
        call dword ptr [edx + 8] //0069c7e4
        test ebx, ebx //0069c7e7
        je L_0069cd2d //0069c7e9
        mov dword ptr [ebp - 0x44], edi //0069c7ef
        shr eax, 2 //0069c7f2
        mov dword ptr [ebp - 0x48], eax //0069c7f5
        mov dword ptr [ebp - 0x40], ebx //0069c7f8
L_0069c7fb:
        test eax, eax //0069c7fb
        jl L_0069c808 //0069c7fd
        mov dword ptr [ebp - 0x44], 0 //0069c7ff
        jmp L_0069c835 //0069c806
L_0069c808:
        mov esi, dword ptr [ebp - 0x3c] //0069c808
        mov eax, dword ptr [esi] //0069c80b
        mov ecx, esi //0069c80d
        push 0 //0069c80f
        push dword ptr [ebp - 0x40] //0069c811
        call dword ptr [eax + 0x20] //0069c814
        mov ebx, eax //0069c817
        mov edx, dword ptr [esi] //0069c819
        mov ecx, esi //0069c81b
        push ebx //0069c81d
        call dword ptr [edx + 8] //0069c81e
        test ebx, ebx //0069c821
        je L_0069c835 //0069c823
        mov dword ptr [ebp - 0x44], 0 //0069c825
        shr eax, 2 //0069c82c
        mov dword ptr [ebp - 0x48], eax //0069c82f
        mov dword ptr [ebp - 0x40], ebx //0069c832
L_0069c835:
        mov eax, dword ptr [ebp - 0x1c] //0069c835
        mov ebx, dword ptr [eax + 0x1c4] //0069c838
        cmp ebx, dword ptr [ebp - 0x5c] //0069c83e
        jg L_0069c848 //0069c841
        mov dword ptr [ebp - 0x58], ebx //0069c843
        jmp L_0069c882 //0069c846
L_0069c848:
        mov edi, dword ptr [ebp - 0x50] //0069c848
        lea eax, [ebx + ebx] //0069c84b
        add eax, eax //0069c84e
        mov edx, dword ptr [edi] //0069c850
        mov ecx, edi //0069c852
        push eax //0069c854
        push dword ptr [ebp - 0x54] //0069c855
        call dword ptr [edx + 0x20] //0069c858
        mov esi, eax //0069c85b
        mov edx, dword ptr [edi] //0069c85d
        mov ecx, edi //0069c85f
        push esi //0069c861
        call dword ptr [edx + 8] //0069c862
        test esi, esi //0069c865
        je L_0069cce6 //0069c867
        mov dword ptr [ebp - 0x58], ebx //0069c86d
        shr eax, 2 //0069c870
        mov dword ptr [ebp - 0x5c], eax //0069c873
        mov eax, dword ptr [ebp - 0x1c] //0069c876
        mov ebx, dword ptr [eax + 0x1c4] //0069c879
        mov dword ptr [ebp - 0x54], esi //0069c87f
L_0069c882:
        xor eax, eax //0069c882
        xor ecx, ecx //0069c884
        xor edx, edx //0069c886
        mov dword ptr [ebp - 0x28], eax //0069c888
        test ebx, ebx //0069c88b
        jle L_0069cacc //0069c88d
        mov dword ptr [ebp - 0x4c], 0 //0069c893
L_0069c89a:
        xor edx, edx //0069c89a
        mov eax, dword ptr [ebp - 0x1c] //0069c89c
        mov eax, dword ptr [eax + 0x1a4] //0069c89f
        test eax, eax //0069c8a5
        jle L_0069c8d8 //0069c8a7
        mov ebx, dword ptr [ebp - 0x1c] //0069c8a9
        mov edi, dword ptr [ebx + 0x1a8] //0069c8ac
        cmp ecx, dword ptr [edi] //0069c8b2
        je L_0069c8d8 //0069c8b4
        xor esi, esi //0069c8b6
L_0069c8b8:
        cmp ecx, dword ptr [esi + edi + 4] //0069c8b8
        je L_0069c8d8 //0069c8bc
        cmp ecx, dword ptr [esi + edi + 8] //0069c8be
        je L_0069c8d8 //0069c8c2
        inc edx //0069c8c4
        cmp edx, eax //0069c8c5
        jge L_0069c8d8 //0069c8c7
        lea ebx, [edx + edx] //0069c8c9
        add ebx, ebx //0069c8cc
        lea esi, [ebx + ebx] //0069c8ce
        add esi, ebx //0069c8d1
        cmp ecx, dword ptr [esi + edi] //0069c8d3
        jne L_0069c8b8 //0069c8d6
L_0069c8d8:
        cmp edx, eax //0069c8d8
        jl L_0069c8f3 //0069c8da
        mov eax, dword ptr [ebp - 0x54] //0069c8dc
        mov edx, 1 //0069c8df
        mov dword ptr [eax + ecx*4], 0 //0069c8e4
        mov dword ptr [ebp - 0x28], edx //0069c8eb
        jmp L_0069c983 //0069c8ee
L_0069c8f3:
        mov eax, dword ptr [ebp - 0x44] //0069c8f3
        lea ebx, [eax + 1] //0069c8f6
        mov edx, dword ptr [ebp - 0x48] //0069c8f9
        cmp ebx, edx //0069c8fc
        jg L_0069c919 //0069c8fe
        lea ecx, [eax + eax] //0069c900
        add ecx, ecx //0069c903
        add ecx, dword ptr [ebp - 0x40] //0069c905
        mov edx, dword ptr [ebp - 0x4c] //0069c908
        mov dword ptr [ecx], edx //0069c90b
        mov ebx, dword ptr [ebp - 0x44] //0069c90d
        inc ebx //0069c910
        mov ecx, dword ptr [ebp - 0x4c] //0069c911
        mov dword ptr [ebp - 0x44], ebx //0069c914
        jmp L_0069c97d //0069c917
L_0069c919:
        jle L_0069c936 //0069c919
        add ebx, 7 //0069c91b
        mov eax, 0x80000001 //0069c91e
        imul ebx //0069c923
        add edx, ebx //0069c925
        sar edx, 2 //0069c927
        sar ebx, 0x1f //0069c92a
        sub edx, ebx //0069c92d
        add edx, edx //0069c92f
        add edx, edx //0069c931
        lea ebx, [edx + edx] //0069c933
L_0069c936:
        mov esi, dword ptr [ebp - 0x3c] //0069c936
        add ebx, ebx //0069c939
        add ebx, ebx //0069c93b
        mov eax, dword ptr [esi] //0069c93d
        mov ecx, esi //0069c93f
        push ebx //0069c941
        push dword ptr [ebp - 0x40] //0069c942
        call dword ptr [eax + 0x20] //0069c945
        mov ebx, eax //0069c948
        mov edx, dword ptr [esi] //0069c94a
        mov ecx, esi //0069c94c
        push ebx //0069c94e
        call dword ptr [edx + 8] //0069c94f
        test ebx, ebx //0069c952
        je L_0069ccbf //0069c954
        shr eax, 2 //0069c95a
        mov edx, dword ptr [ebp - 0x44] //0069c95d
        mov dword ptr [ebp - 0x48], eax //0069c960
        mov eax, edx //0069c963
        mov dword ptr [ebp - 0x40], ebx //0069c965
        add edx, edx //0069c968
        add edx, edx //0069c96a
        add ebx, edx //0069c96c
        mov edx, dword ptr [ebp - 0x4c] //0069c96e
        mov dword ptr [ebx], edx //0069c971
        mov edx, dword ptr [ebp - 0x44] //0069c973
        inc edx //0069c976
        mov ecx, dword ptr [ebp - 0x4c] //0069c977
        mov dword ptr [ebp - 0x44], edx //0069c97a
L_0069c97d:
        mov edx, dword ptr [ebp - 0x54] //0069c97d
        mov dword ptr [edx + ecx*4], eax //0069c980
L_0069c983:
        mov ecx, dword ptr [ebp - 0x4c] //0069c983
        inc ecx //0069c986
        mov eax, dword ptr [ebp - 0x1c] //0069c987
        cmp ecx, dword ptr [eax + 0x1c4] //0069c98a
        jge L_0069caca //0069c990
        mov dword ptr [ebp - 0x4c], ecx //0069c996
        jmp L_0069c89a //0069c999
L_0069c99e:
        mov eax, dword ptr [ebp - 0x1c] //0069c99e
        cmp ebx, dword ptr [eax + 0x160] //0069c9a1
        jg L_0069c9b7 //0069c9a7
        mov esi, dword ptr [eax + 0x168] //0069c9a9
        mov dword ptr [eax + 0x164], ebx //0069c9af
        jmp L_0069ca00 //0069c9b5
L_0069c9b7:
        mov edx, eax //0069c9b7
        mov edi, dword ptr [edx + 0x16c] //0069c9b9
        lea eax, [ebx + ebx] //0069c9bf
        add eax, eax //0069c9c2
        add eax, eax //0069c9c4
        add eax, eax //0069c9c6
        mov esi, dword ptr [edi] //0069c9c8
        mov ecx, edi //0069c9ca
        push eax //0069c9cc
        push dword ptr [edx + 0x168] //0069c9cd
        call dword ptr [esi + 0x20] //0069c9d3
        mov esi, eax //0069c9d6
        mov edx, dword ptr [edi] //0069c9d8
        mov ecx, edi //0069c9da
        push esi //0069c9dc
        call dword ptr [edx + 8] //0069c9dd
        test esi, esi //0069c9e0
        je L_0069cab6 //0069c9e2
        mov edx, dword ptr [ebp - 0x1c] //0069c9e8
        shr eax, 4 //0069c9eb
        mov dword ptr [edx + 0x164], ebx //0069c9ee
        mov dword ptr [edx + 0x160], eax //0069c9f4
        mov dword ptr [edx + 0x168], esi //0069c9fa
L_0069ca00:
        mov edi, dword ptr [ebp - 0x1c] //0069ca00
        mov edi, dword ptr [edi + 0x16c] //0069ca03
        add ebx, ebx //0069ca09
        add ebx, ebx //0069ca0b
        add ebx, ebx //0069ca0d
        add ebx, ebx //0069ca0f
        mov edx, dword ptr [edi] //0069ca11
        mov ecx, edi //0069ca13
        push ebx //0069ca15
        push esi //0069ca16
        call dword ptr [edx + 0x18] //0069ca17
        mov edx, dword ptr [edi] //0069ca1a
        mov ecx, edi //0069ca1c
        push esi //0069ca1e
        call dword ptr [edx + 8] //0069ca1f
        shr eax, 4 //0069ca22
        mov edx, dword ptr [ebp - 0x1c] //0069ca25
        xor ecx, ecx //0069ca28
        mov dword ptr [edx + 0x160], eax //0069ca2a
        cmp dword ptr [edx + 0x174], 0 //0069ca30
        mov dword ptr [ebp - 0x4c], 0 //0069ca37
        jle L_0069c7b5 //0069ca3e
L_0069ca44:
        add ecx, ecx //0069ca44
        add ecx, ecx //0069ca46
        lea eax, [ecx + ecx] //0069ca48
        add eax, ecx //0069ca4b
        mov ebx, dword ptr [ebp - 0x1c] //0069ca4d
        mov ecx, dword ptr [ebx + 0x178] //0069ca50
        mov edi, dword ptr [ecx + eax] //0069ca56
        mov esi, dword ptr [ebp - 0x54] //0069ca59
        mov edx, dword ptr [esi + edi*4] //0069ca5c
        mov dword ptr [ecx + eax], edx //0069ca5f
        mov eax, dword ptr [ebp - 0x4c] //0069ca62
        add eax, eax //0069ca65
        add eax, eax //0069ca67
        lea ecx, [eax + eax] //0069ca69
        add ecx, eax //0069ca6c
        mov esi, dword ptr [ebx + 0x178] //0069ca6e
        mov edx, dword ptr [esi + ecx + 4] //0069ca74
        mov eax, dword ptr [ebp - 0x54] //0069ca78
        mov eax, dword ptr [eax + edx*4] //0069ca7b
        mov dword ptr [esi + ecx + 4], eax //0069ca7e
        mov eax, dword ptr [ebp - 0x4c] //0069ca82
        add eax, eax //0069ca85
        add eax, eax //0069ca87
        lea edx, [eax + eax] //0069ca89
        add edx, eax //0069ca8c
        mov esi, dword ptr [ebx + 0x178] //0069ca8e
        mov ecx, dword ptr [esi + edx + 8] //0069ca94
        mov eax, dword ptr [ebp - 0x54] //0069ca98
        mov eax, dword ptr [eax + ecx*4] //0069ca9b
        mov dword ptr [esi + edx + 8], eax //0069ca9e
        mov ecx, dword ptr [ebp - 0x4c] //0069caa2
        inc ecx //0069caa5
        mov dword ptr [ebp - 0x4c], ecx //0069caa6
        cmp ecx, dword ptr [ebx + 0x174] //0069caa9
        jl L_0069ca44 //0069caaf
        jmp L_0069c7b5 //0069cab1
L_0069cab6:
        mov eax, dword ptr [ebp - 0x1c] //0069cab6
        mov ebx, dword ptr [eax + 0x164] //0069cab9
        mov esi, dword ptr [eax + 0x168] //0069cabf
        jmp L_0069ca00 //0069cac5
L_0069caca:
        mov edx, ecx //0069caca
L_0069cacc:
        mov eax, dword ptr [ebp - 0x28] //0069cacc
        test eax, eax //0069cacf
        je L_0069cb32 //0069cad1
        xor ebx, ebx //0069cad3
        mov esi, dword ptr [ebp - 0x44] //0069cad5
        test esi, esi //0069cad8
        mov dword ptr [ebp - 0x4c], 0 //0069cada
        jle L_0069cb7f //0069cae1
L_0069cae7:
        mov eax, dword ptr [ebp - 0x40] //0069cae7
        mov eax, dword ptr [eax + ebx*4] //0069caea
        cmp eax, ebx //0069caed
        je L_0069cb28 //0069caef
        mov esi, dword ptr [ebp - 0x1c] //0069caf1
        mov ecx, dword ptr [esi + 0x1c8] //0069caf4
        add eax, eax //0069cafa
        add eax, eax //0069cafc
        lea edx, [eax + eax] //0069cafe
        add edx, eax //0069cb01
        add ebx, ebx //0069cb03
        add ebx, ebx //0069cb05
        lea eax, [ebx + ebx] //0069cb07
        add eax, ebx //0069cb0a
        mov ebx, dword ptr [edx + ecx] //0069cb0c
        mov dword ptr [eax + ecx], ebx //0069cb0f
        mov edi, dword ptr [edx + ecx + 4] //0069cb12
        mov dword ptr [eax + ecx + 4], edi //0069cb16
        mov edx, dword ptr [edx + ecx + 8] //0069cb1a
        mov dword ptr [eax + ecx + 8], edx //0069cb1e
        mov esi, dword ptr [ebp - 0x44] //0069cb22
        mov ebx, dword ptr [ebp - 0x4c] //0069cb25
L_0069cb28:
        inc ebx //0069cb28
        cmp ebx, esi //0069cb29
        mov dword ptr [ebp - 0x4c], ebx //0069cb2b
        jl L_0069cae7 //0069cb2e
        jmp L_0069cb7f //0069cb30
L_0069cb32:
        mov dword ptr [ebp - 0x4c], edx //0069cb32
L_0069cb35:
        mov dword ptr [ebp - 4], 0 //0069cb35
        mov eax, dword ptr [ebp - 0x54] //0069cb3c
        test eax, eax //0069cb3f
        je L_0069cb4c //0069cb41
        mov ecx, dword ptr [ebp - 0x50] //0069cb43
        mov edx, dword ptr [ecx] //0069cb46
        push eax //0069cb48
        call dword ptr [edx + 0x24] //0069cb49
L_0069cb4c:
        mov dword ptr [ebp - 4], 0xffffffff //0069cb4c
        mov eax, dword ptr [ebp - 0x40] //0069cb53
        test eax, eax //0069cb56
        je L_0069cb63 //0069cb58
        mov ecx, dword ptr [ebp - 0x3c] //0069cb5a
        mov edx, dword ptr [ecx] //0069cb5d
        push eax //0069cb5f
        call dword ptr [edx + 0x24] //0069cb60
L_0069cb63:
        mov eax, 1 //0069cb63
        mov edi, dword ptr [ebp - 0x34] //0069cb68
        mov esi, dword ptr [ebp - 0x30] //0069cb6b
        mov ebx, dword ptr [ebp - 0x2c] //0069cb6e
        mov ecx, dword ptr [ebp - 0xc] //0069cb71
        mov esp, ebp //0069cb7b
        pop ebp //0069cb7d
        ret //0069cb7e
L_0069cb7f:
        mov eax, dword ptr [ebp - 0x1c] //0069cb7f
        cmp esi, dword ptr [eax + 0x1c0] //0069cb82
        jg L_0069cb98 //0069cb88
        mov ebx, dword ptr [eax + 0x1c8] //0069cb8a
        mov dword ptr [eax + 0x1c4], esi //0069cb90
        jmp L_0069cbeb //0069cb96
L_0069cb98:
        mov ebx, eax //0069cb98
        mov edi, dword ptr [ebx + 0x1cc] //0069cb9a
        lea eax, [esi + esi] //0069cba0
        add eax, eax //0069cba3
        lea edx, [eax + eax] //0069cba5
        add edx, eax //0069cba8
        mov eax, dword ptr [edi] //0069cbaa
        mov ecx, edi //0069cbac
        push edx //0069cbae
        push dword ptr [ebx + 0x1c8] //0069cbaf
        call dword ptr [eax + 0x20] //0069cbb5
        mov ebx, eax //0069cbb8
        mov edx, dword ptr [edi] //0069cbba
        mov ecx, edi //0069cbbc
        push ebx //0069cbbe
        call dword ptr [edx + 8] //0069cbbf
        mov edx, eax //0069cbc2
        test ebx, ebx //0069cbc4
        je L_0069ccab //0069cbc6
        mov ecx, dword ptr [ebp - 0x1c] //0069cbcc
        mov eax, 0xaaaaaaab //0069cbcf
        mov dword ptr [ecx + 0x1c4], esi //0069cbd4
        mul edx //0069cbda
        shr edx, 3 //0069cbdc
        mov dword ptr [ecx + 0x1c0], edx //0069cbdf
        mov dword ptr [ecx + 0x1c8], ebx //0069cbe5
L_0069cbeb:
        mov edi, dword ptr [ebp - 0x1c] //0069cbeb
        mov edi, dword ptr [edi + 0x1cc] //0069cbee
        add esi, esi //0069cbf4
        add esi, esi //0069cbf6
        lea edx, [esi + esi] //0069cbf8
        add edx, esi //0069cbfb
        mov esi, dword ptr [edi] //0069cbfd
        mov ecx, edi //0069cbff
        push edx //0069cc01
        push ebx //0069cc02
        call dword ptr [esi + 0x18] //0069cc03
        mov edx, dword ptr [edi] //0069cc06
        mov ecx, edi //0069cc08
        push ebx //0069cc0a
        call dword ptr [edx + 8] //0069cc0b
        mov edx, eax //0069cc0e
        mov eax, 0xaaaaaaab //0069cc10
        mov ecx, dword ptr [ebp - 0x1c] //0069cc15
        xor ebx, ebx //0069cc18
        mul edx //0069cc1a
        shr edx, 3 //0069cc1c
        mov dword ptr [ecx + 0x1c0], edx //0069cc1f
        cmp dword ptr [ecx + 0x1a4], 0 //0069cc25
        mov dword ptr [ebp - 0x4c], 0 //0069cc2c
        jle L_0069cb35 //0069cc33
L_0069cc39:
        mov eax, dword ptr [ebp - 0x1c] //0069cc39
        mov edx, dword ptr [eax + 0x1a8] //0069cc3c
        add ebx, ebx //0069cc42
        add ebx, ebx //0069cc44
        lea ecx, [ebx + ebx] //0069cc46
        add ecx, ebx //0069cc49
        mov esi, dword ptr [ecx + edx] //0069cc4b
        mov ebx, dword ptr [ebp - 0x54] //0069cc4e
        mov ebx, dword ptr [ebx + esi*4] //0069cc51
        mov dword ptr [ecx + edx], ebx //0069cc54
        mov ecx, dword ptr [ebp - 0x4c] //0069cc57
        mov edx, dword ptr [eax + 0x1a8] //0069cc5a
        add ecx, ecx //0069cc60
        add ecx, ecx //0069cc62
        lea edi, [ecx + ecx] //0069cc64
        add edi, ecx //0069cc67
        mov ebx, dword ptr [edi + edx + 4] //0069cc69
        mov ecx, dword ptr [ebp - 0x54] //0069cc6d
        mov ecx, dword ptr [ecx + ebx*4] //0069cc70
        mov dword ptr [edi + edx + 4], ecx //0069cc73
        mov edx, dword ptr [ebp - 0x4c] //0069cc77
        mov esi, dword ptr [eax + 0x1a8] //0069cc7a
        add edx, edx //0069cc80
        add edx, edx //0069cc82
        lea ebx, [edx + edx] //0069cc84
        add ebx, edx //0069cc87
        mov ecx, dword ptr [ebx + esi + 8] //0069cc89
        mov edx, dword ptr [ebp - 0x54] //0069cc8d
        mov edx, dword ptr [edx + ecx*4] //0069cc90
        mov dword ptr [ebx + esi + 8], edx //0069cc93
        mov ebx, dword ptr [ebp - 0x4c] //0069cc97
        inc ebx //0069cc9a
        mov dword ptr [ebp - 0x4c], ebx //0069cc9b
        cmp ebx, dword ptr [eax + 0x1a4] //0069cc9e
        jl L_0069cc39 //0069cca4
        jmp L_0069cb35 //0069cca6
L_0069ccab:
        mov eax, dword ptr [ebp - 0x1c] //0069ccab
        mov esi, dword ptr [eax + 0x1c4] //0069ccae
        mov ebx, dword ptr [eax + 0x1c8] //0069ccb4
        jmp L_0069cbeb //0069ccba
L_0069ccbf:
        lea ebx, [ebp - 0x44] //0069ccbf
        lea eax, [ebp - 0x4c] //0069ccc2
        lea ecx, [ebp - 0x40] //0069ccc5
        push 8 //0069ccc8
        lea edx, [ebp - 0x48] //0069ccca
        push eax //0069cccd
        push 4 //0069ccce
        push 1 //0069ccd0
        push dword ptr [ebp - 0x44] //0069ccd2
        push dword ptr [ebp - 0x3c] //0069ccd5
        push ebx //0069ccd8
        call lrcTarget_00796d70 //0069ccd9
        mov ecx, dword ptr [ebp - 0x4c] //0069ccde
        jmp L_0069c97d //0069cce1
L_0069cce6:
        mov dword ptr [ebp - 0x64], 0 //0069cce6
        mov eax, dword ptr [ebp - 0x54] //0069cced
        test eax, eax //0069ccf0
        je L_0069ccfd //0069ccf2
        mov ecx, dword ptr [ebp - 0x50] //0069ccf4
        mov edx, dword ptr [ecx] //0069ccf7
        push eax //0069ccf9
        call dword ptr [edx + 0x24] //0069ccfa
L_0069ccfd:
        mov dword ptr [ebp - 0x60], 0 //0069ccfd
        mov eax, dword ptr [ebp - 0x40] //0069cd04
        test eax, eax //0069cd07
        je L_0069cd14 //0069cd09
        mov ecx, dword ptr [ebp - 0x3c] //0069cd0b
        mov edx, dword ptr [ecx] //0069cd0e
        push eax //0069cd10
        call dword ptr [edx + 0x24] //0069cd11
L_0069cd14:
        xor eax, eax //0069cd14
        mov edi, dword ptr [ebp - 0x34] //0069cd16
        mov esi, dword ptr [ebp - 0x30] //0069cd19
        mov ebx, dword ptr [ebp - 0x2c] //0069cd1c
        mov ecx, dword ptr [ebp - 0xc] //0069cd1f
        mov esp, ebp //0069cd29
        pop ebp //0069cd2b
        ret //0069cd2c
L_0069cd2d:
        mov dword ptr [ebp - 0x64], 0 //0069cd2d
        mov eax, dword ptr [ebp - 0x54] //0069cd34
        test eax, eax //0069cd37
        je L_0069cd44 //0069cd39
        mov ecx, dword ptr [ebp - 0x50] //0069cd3b
        mov edx, dword ptr [ecx] //0069cd3e
        push eax //0069cd40
        call dword ptr [edx + 0x24] //0069cd41
L_0069cd44:
        mov dword ptr [ebp - 0x60], 0 //0069cd44
        mov eax, dword ptr [ebp - 0x40] //0069cd4b
        test eax, eax //0069cd4e
        je L_0069cd5b //0069cd50
        mov ecx, dword ptr [ebp - 0x3c] //0069cd52
        mov edx, dword ptr [ecx] //0069cd55
        push eax //0069cd57
        call dword ptr [edx + 0x24] //0069cd58
L_0069cd5b:
        xor eax, eax //0069cd5b
        mov edi, dword ptr [ebp - 0x34] //0069cd5d
        mov esi, dword ptr [ebp - 0x30] //0069cd60
        mov ebx, dword ptr [ebp - 0x2c] //0069cd63
        mov ecx, dword ptr [ebp - 0xc] //0069cd66
        mov esp, ebp //0069cd70
        pop ebp //0069cd72
        ret //0069cd73
L_0069cd74:
        mov dword ptr [ebp - 0x64], 0 //0069cd74
        mov eax, dword ptr [ebp - 0x54] //0069cd7b
        test eax, eax //0069cd7e
        je L_0069cd8b //0069cd80
        mov ecx, dword ptr [ebp - 0x50] //0069cd82
        mov edx, dword ptr [ecx] //0069cd85
        push eax //0069cd87
        call dword ptr [edx + 0x24] //0069cd88
L_0069cd8b:
        mov dword ptr [ebp - 0x60], 0 //0069cd8b
        mov eax, dword ptr [ebp - 0x40] //0069cd92
        test eax, eax //0069cd95
        je L_0069cda2 //0069cd97
        mov ecx, dword ptr [ebp - 0x3c] //0069cd99
        mov edx, dword ptr [ecx] //0069cd9c
        push eax //0069cd9e
        call dword ptr [edx + 0x24] //0069cd9f
L_0069cda2:
        xor eax, eax //0069cda2
        mov edi, dword ptr [ebp - 0x34] //0069cda4
        mov esi, dword ptr [ebp - 0x30] //0069cda7
        mov ebx, dword ptr [ebp - 0x2c] //0069cdaa
        mov ecx, dword ptr [ebp - 0xc] //0069cdad
        mov esp, ebp //0069cdb7
        pop ebp //0069cdb9
        ret //0069cdba
L_0069cdbb:
        mov dword ptr [ebp - 0x64], 0 //0069cdbb
        mov eax, dword ptr [ebp - 0x54] //0069cdc2
        test eax, eax //0069cdc5
        je L_0069cdd2 //0069cdc7
        mov ecx, dword ptr [ebp - 0x50] //0069cdc9
        mov edx, dword ptr [ecx] //0069cdcc
        push eax //0069cdce
        call dword ptr [edx + 0x24] //0069cdcf
L_0069cdd2:
        mov dword ptr [ebp - 0x60], 0 //0069cdd2
        mov eax, dword ptr [ebp - 0x40] //0069cdd9
        test eax, eax //0069cddc
        je L_0069cde9 //0069cdde
        mov ecx, dword ptr [ebp - 0x3c] //0069cde0
        mov edx, dword ptr [ecx] //0069cde3
        push eax //0069cde5
        call dword ptr [edx + 0x24] //0069cde6
L_0069cde9:
        xor eax, eax //0069cde9
        mov edi, dword ptr [ebp - 0x34] //0069cdeb
        mov esi, dword ptr [ebp - 0x30] //0069cdee
        mov ebx, dword ptr [ebp - 0x2c] //0069cdf1
        mov ecx, dword ptr [ebp - 0xc] //0069cdf4
        mov esp, ebp //0069cdfe
        pop ebp //0069ce00
        ret //0069ce01
L_0069ce02:
        mov eax, dword ptr [ebp - 0x54] //0069ce02
        mov dword ptr [eax + edx*4], 0 //0069ce05
        mov edx, 1 //0069ce0c
        mov dword ptr [ebp - 0x24], edx //0069ce11
        jmp L_0069c287 //0069ce14
L_0069ce19:
        mov dword ptr [ebp - 0x64], 0 //0069ce19
        mov eax, dword ptr [ebp - 0x54] //0069ce20
        test eax, eax //0069ce23
        je L_0069ce30 //0069ce25
        mov ecx, dword ptr [ebp - 0x50] //0069ce27
        mov edx, dword ptr [ecx] //0069ce2a
        push eax //0069ce2c
        call dword ptr [edx + 0x24] //0069ce2d
L_0069ce30:
        mov dword ptr [ebp - 0x60], 0 //0069ce30
        mov eax, dword ptr [ebp - 0x40] //0069ce37
        test eax, eax //0069ce3a
        je L_0069ce47 //0069ce3c
        mov ecx, dword ptr [ebp - 0x3c] //0069ce3e
        mov edx, dword ptr [ecx] //0069ce41
        push eax //0069ce43
        call dword ptr [edx + 0x24] //0069ce44
L_0069ce47:
        xor eax, eax //0069ce47
        mov edi, dword ptr [ebp - 0x34] //0069ce49
        mov esi, dword ptr [ebp - 0x30] //0069ce4c
        mov ebx, dword ptr [ebp - 0x2c] //0069ce4f
        mov ecx, dword ptr [ebp - 0xc] //0069ce52
        mov esp, ebp //0069ce5c
        pop ebp //0069ce5e
        ret //0069ce5f
L_0069ce60:
        mov dword ptr [ebp - 0x64], 0 //0069ce60
        mov eax, dword ptr [ebp - 0x54] //0069ce67
        test eax, eax //0069ce6a
        je L_0069ce77 //0069ce6c
        mov ecx, dword ptr [ebp - 0x50] //0069ce6e
        mov edx, dword ptr [ecx] //0069ce71
        push eax //0069ce73
        call dword ptr [edx + 0x24] //0069ce74
L_0069ce77:
        mov dword ptr [ebp - 0x60], 0 //0069ce77
        mov eax, dword ptr [ebp - 0x40] //0069ce7e
        test eax, eax //0069ce81
        je L_0069ce8e //0069ce83
        mov ecx, dword ptr [ebp - 0x3c] //0069ce85
        mov edx, dword ptr [ecx] //0069ce88
        push eax //0069ce8a
        call dword ptr [edx + 0x24] //0069ce8b
L_0069ce8e:
        xor eax, eax //0069ce8e
        mov edi, dword ptr [ebp - 0x34] //0069ce90
        mov esi, dword ptr [ebp - 0x30] //0069ce93
        mov ebx, dword ptr [ebp - 0x2c] //0069ce96
        mov ecx, dword ptr [ebp - 0xc] //0069ce99
        mov esp, ebp //0069cea3
        pop ebp //0069cea5
        ret //0069cea6
    }
}

extern "C" __declspec(naked) void raceMethod_0069d14c() {
    __asm {
        push edi //0069d14c
        push esi //0069d14d
        push ebp //0069d14e
        push ebx //0069d14f
        sub esp, 0x68 //0069d150
        mov esi, ecx //0069d153
        mov edi, dword ptr [esp + 0x7c] //0069d155
        mov ebp, dword ptr [esp + 0x80] //0069d159
        xor ebx, ebx //0069d160
        mov ecx, dword ptr [esi + 0x1e4] //0069d162
        test ecx, ecx //0069d168
        jle L_0069d19c //0069d16a
        mov edx, dword ptr [esi + 0x1e8] //0069d16c
        lea eax, [ebx + ebx] //0069d172
        add eax, eax //0069d175
        lea eax, [eax + eax*8] //0069d177
        mov dword ptr [esp + 4], esi //0069d17a
L_0069d17e:
        movzx esi, byte ptr [eax + edx + 0x22] //0069d17e
        cmp esi, edi //0069d183
        jne L_0069d190 //0069d185
        movzx esi, byte ptr [eax + edx + 0x23] //0069d187
        cmp esi, ebp //0069d18c
        je L_0069d1b1 //0069d18e
L_0069d190:
        add eax, 0x24 //0069d190
        inc ebx //0069d193
        cmp ebx, ecx //0069d194
        jl L_0069d17e //0069d196
        mov esi, dword ptr [esp + 4] //0069d198
L_0069d19c:
        mov ebx, 0xffffffff //0069d19c
L_0069d1a1:
        test ebx, ebx //0069d1a1
        jl L_0069d1b7 //0069d1a3
L_0069d1a5:
        xor eax, eax //0069d1a5
        add esp, 0x68 //0069d1a7
        pop ebx //0069d1aa
        pop ebp //0069d1ab
        pop esi //0069d1ac
        pop edi //0069d1ad
        ret 8 //0069d1ae
L_0069d1b1:
        mov esi, dword ptr [esp + 4] //0069d1b1
        jmp L_0069d1a1 //0069d1b5
L_0069d1b7:
        push ebp //0069d1b7
        mov ecx, esi //0069d1b8
        push edi //0069d1ba
        push 3 //0069d1bb
        call lrcTarget_0069e288 //0069d1bd
        test eax, eax //0069d1c2
        jl L_0069d1a5 //0069d1c4
        add eax, eax //0069d1c6
        add eax, eax //0069d1c8
        lea ebp, [eax + eax*8] //0069d1ca
        mov edi, dword ptr [esi + 0x1e8] //0069d1cd
        lea ecx, [edi + ebp] //0069d1d3
        mov ebx, dword ptr [esi + 0x14] //0069d1d6
        mov dword ptr [esp + 0x18], ebx //0069d1d9
        lea eax, [ebx + ebx] //0069d1dd
        lea ebx, [ebx + eax] //0069d1e0
        mov dword ptr [esp + 0x14], eax //0069d1e3
        movzx edx, byte ptr [ecx + 0x20] //0069d1e7
        push edx //0069d1eb
        push ebx //0069d1ec
        call lrcTarget_0069e714 //0069d1ed
        mov eax, dword ptr [esi + 0x14] //0069d1f2
        cmp eax, dword ptr [ebp + edi] //0069d1f5
        mov dword ptr [esp + 0x1c], eax //0069d1f9
        jg L_0069d205 //0069d1fd
        mov dword ptr [ebp + edi + 4], eax //0069d1ff
        jmp L_0069d25b //0069d203
L_0069d205:
        mov ecx, dword ptr [ebp + edi + 0xc] //0069d205
        lea eax, [eax + eax] //0069d209
        mov dword ptr [esp + 0x10], ecx //0069d20c
        add eax, eax //0069d210
        lea edx, [eax + eax] //0069d212
        add edx, eax //0069d215
        mov eax, dword ptr [ecx] //0069d217
        push edx //0069d219
        push dword ptr [ebp + edi + 8] //0069d21a
        call dword ptr [eax + 0x20] //0069d21e
        mov dword ptr [esp + 0xc], eax //0069d221
        mov ecx, dword ptr [esp + 0x10] //0069d225
        mov eax, dword ptr [ecx] //0069d229
        mov edx, dword ptr [esp + 0xc] //0069d22b
        push edx //0069d22f
        call dword ptr [eax + 8] //0069d230
        mov edx, eax //0069d233
        mov eax, dword ptr [esp + 0xc] //0069d235
        test eax, eax //0069d239
        je L_0069d25b //0069d23b
        mov eax, dword ptr [esp + 0x1c] //0069d23d
        mov dword ptr [ebp + edi + 4], eax //0069d241
        mov eax, 0xaaaaaaab //0069d245
        mul edx //0069d24a
        shr edx, 3 //0069d24c
        mov eax, dword ptr [esp + 0xc] //0069d24f
        mov dword ptr [ebp + edi], edx //0069d253
        mov dword ptr [ebp + edi + 8], eax //0069d257
L_0069d25b:
        mov eax, dword ptr [ebp + edi + 0x18] //0069d25b
        xor edx, edx //0069d25f
        test ebx, ebx //0069d261
        mov dword ptr [esp + 0x10], eax //0069d263
        jle L_0069d30e //0069d267
        mov eax, dword ptr [esp + 0x14] //0069d26d
        mov ecx, dword ptr [esp + 0x18] //0069d271
        lea eax, [eax + ecx] //0069d275
        cmp eax, 5 //0069d278
        jl L_0069d52d //0069d27b
        fld dword ptr [raceFactor_0_0f] //0069d281
        mov eax, dword ptr [esp + 0x14] //0069d287
        lea eax, [eax + ecx - 5] //0069d28b
        lea ecx, [edx + edx] //0069d28f
        add ecx, ecx //0069d292
        mov dword ptr [esp + 0xc], eax //0069d294
        lea eax, [ecx + ecx] //0069d298
        add eax, ecx //0069d29b
        mov dword ptr [esp], ebp //0069d29d
        xor ecx, ecx //0069d2a0
        mov ebp, dword ptr [esp + 0x10] //0069d2a2
        mov dword ptr [esp + 4], esi //0069d2a6
        mov esi, dword ptr [esp + 0xc] //0069d2aa
L_0069d2ae:
        mov dword ptr [eax + ebp], ecx //0069d2ae
        add edx, 4 //0069d2b1
        mov dword ptr [eax + ebp + 4], ecx //0069d2b4
        mov dword ptr [eax + ebp + 8], ecx //0069d2b8
        mov dword ptr [eax + ebp + 0xc], ecx //0069d2bc
        mov dword ptr [eax + ebp + 0x10], ecx //0069d2c0
        mov dword ptr [eax + ebp + 0x14], ecx //0069d2c4
        mov dword ptr [eax + ebp + 0x18], ecx //0069d2c8
        mov dword ptr [eax + ebp + 0x1c], ecx //0069d2cc
        mov dword ptr [eax + ebp + 0x20], ecx //0069d2d0
        mov dword ptr [eax + ebp + 0x24], ecx //0069d2d4
        mov dword ptr [eax + ebp + 0x28], ecx //0069d2d8
        mov dword ptr [eax + ebp + 0x2c], ecx //0069d2dc
        add eax, 0x30 //0069d2e0
        cmp edx, esi //0069d2e3
        jle L_0069d2ae //0069d2e5
        mov ebp, dword ptr [esp] //0069d2e7
        mov esi, dword ptr [esp + 4] //0069d2ea
L_0069d2ee:
        lea ecx, [edx + edx] //0069d2ee
        add ecx, ecx //0069d2f1
        lea eax, [ecx + ecx] //0069d2f3
        add eax, ecx //0069d2f6
        add eax, dword ptr [esp + 0x10] //0069d2f8
L_0069d2fc:
        fst dword ptr [eax] //0069d2fc
        inc edx //0069d2fe
        fst dword ptr [eax + 4] //0069d2ff
        fst dword ptr [eax + 8] //0069d302
        add eax, 0xc //0069d305
        cmp edx, ebx //0069d308
        jl L_0069d2fc //0069d30a
        fstp st //0069d30c
L_0069d30e:
        mov edx, dword ptr [esi + 0x14] //0069d30e
        cmp edx, dword ptr [esi + 0xc4] //0069d311
        jne L_0069d50b //0069d317
L_0069d31d:
        xor eax, eax //0069d31d
        xor ebx, ebx //0069d31f
        test edx, edx //0069d321
        jle L_0069d4fc //0069d323
        lea edx, [eax + eax*4] //0069d329
        add edx, edx //0069d32c
        add edx, edx //0069d32e
        mov dword ptr [esp + 0x1c], edx //0069d330
        lea edx, [eax + eax] //0069d334
        add edx, edx //0069d337
        lea ecx, [edx + edx] //0069d339
        add ecx, edx //0069d33c
        mov dword ptr [esp + 0x14], ecx //0069d33e
        mov dword ptr [esp + 0xc], eax //0069d342
        mov dword ptr [esp + 8], edi //0069d346
        mov edi, dword ptr [esp + 0x1c] //0069d34a
        mov dword ptr [esp], ebp //0069d34e
        mov ebp, ecx //0069d351
L_0069d353:
        mov eax, dword ptr [esi + 0x18] //0069d353
        mov eax, dword ptr [edi + eax] //0069d356
        add eax, eax //0069d359
        add eax, eax //0069d35b
        lea edx, [eax + eax] //0069d35d
        add edx, eax //0069d360
        mov eax, dword ptr [esi + 8] //0069d362
        mov ecx, dword ptr [edx + eax] //0069d365
        mov dword ptr [esp + 0x38], ecx //0069d368
        mov ecx, dword ptr [edx + eax + 4] //0069d36c
        mov dword ptr [esp + 0x3c], ecx //0069d370
        mov eax, dword ptr [edx + eax + 8] //0069d374
        mov dword ptr [esp + 0x40], eax //0069d378
        mov eax, dword ptr [esi + 0x18] //0069d37c
        mov eax, dword ptr [edi + eax + 4] //0069d37f
        add eax, eax //0069d383
        add eax, eax //0069d385
        lea edx, [eax + eax] //0069d387
        add edx, eax //0069d38a
        mov eax, dword ptr [esi + 8] //0069d38c
        mov ecx, dword ptr [edx + eax] //0069d38f
        mov dword ptr [esp + 0x2c], ecx //0069d392
        mov ecx, dword ptr [edx + eax + 4] //0069d396
        mov dword ptr [esp + 0x30], ecx //0069d39a
        mov eax, dword ptr [edx + eax + 8] //0069d39e
        mov dword ptr [esp + 0x34], eax //0069d3a2
        mov eax, dword ptr [esi + 0x18] //0069d3a6
        mov eax, dword ptr [edi + eax + 8] //0069d3a9
        add eax, eax //0069d3ad
        add eax, eax //0069d3af
        lea edx, [eax + eax] //0069d3b1
        add edx, eax //0069d3b4
        mov eax, dword ptr [esi + 8] //0069d3b6
        mov ecx, dword ptr [edx + eax] //0069d3b9
        mov dword ptr [esp + 0x20], ecx //0069d3bc
        mov ecx, dword ptr [edx + eax + 4] //0069d3c0
        mov dword ptr [esp + 0x24], ecx //0069d3c4
        mov eax, dword ptr [edx + eax + 8] //0069d3c8
        mov dword ptr [esp + 0x28], eax //0069d3cc
        mov eax, dword ptr [esi + 0xc8] //0069d3d0
        mov ecx, dword ptr [ebp + eax] //0069d3d6
        mov edx, dword ptr [esi + 0x28] //0069d3da
        mov eax, dword ptr [edx + ecx*8] //0069d3dd
        mov dword ptr [esp + 0x54], eax //0069d3e0
        mov eax, dword ptr [edx + ecx*8 + 4] //0069d3e4
        mov dword ptr [esp + 0x58], eax //0069d3e8
        mov eax, dword ptr [esi + 0xc8] //0069d3ec
        mov ecx, dword ptr [ebp + eax + 4] //0069d3f2
        mov edx, dword ptr [esi + 0x28] //0069d3f6
        mov eax, dword ptr [edx + ecx*8] //0069d3f9
        mov dword ptr [esp + 0x4c], eax //0069d3fc
        mov eax, dword ptr [edx + ecx*8 + 4] //0069d400
        mov dword ptr [esp + 0x50], eax //0069d404
        mov eax, dword ptr [esi + 0xc8] //0069d408
        mov ecx, dword ptr [ebp + eax + 8] //0069d40e
        mov edx, dword ptr [esi + 0x28] //0069d412
        mov eax, dword ptr [edx + ecx*8] //0069d415
        mov dword ptr [esp + 0x44], eax //0069d418
        mov eax, dword ptr [edx + ecx*8 + 4] //0069d41c
        lea ecx, [esp + 0x4c] //0069d420
        mov dword ptr [esp + 0x48], eax //0069d424
        mov edx, dword ptr [esi + 0x1b8] //0069d428
        add edx, ebp //0069d42e
        lea eax, [esp + 0x44] //0069d430
        push eax //0069d434
        push ecx //0069d435
        lea eax, [esp + 0x5c] //0069d436
        push eax //0069d43a
        lea eax, [esp + 0x2c] //0069d43b
        push eax //0069d43f
        lea eax, [esp + 0x3c] //0069d440
        push eax //0069d444
        lea eax, [esp + 0x4c] //0069d445
        push eax //0069d449
        lea ecx, [esp + 0x74] //0069d44a
        call raceMethod_0069d538 //0069d44e
        mov dword ptr [esp + 0x1c], edi //0069d453
        mov edx, dword ptr [esp + 8] //0069d457
        mov dword ptr [esp + 4], esi //0069d45b
        mov esi, dword ptr [esp] //0069d45f
        mov eax, dword ptr [esi + edx + 8] //0069d462
        mov dword ptr [ebp + eax], ebx //0069d466
        lea eax, [ebx + ebx] //0069d46a
        add eax, eax //0069d46d
        lea edi, [eax + eax] //0069d46f
        add edi, eax //0069d472
        mov eax, dword ptr [esp + 0x10] //0069d474
        mov ecx, dword ptr [esp + 0x5c] //0069d478
        mov dword ptr [edi + eax], ecx //0069d47c
        mov ecx, dword ptr [esp + 0x60] //0069d47f
        mov dword ptr [edi + eax + 4], ecx //0069d483
        mov ecx, dword ptr [esp + 0x64] //0069d487
        mov dword ptr [edi + eax + 8], ecx //0069d48b
        lea ecx, [ebx + 1] //0069d48f
        mov edx, dword ptr [esi + edx + 8] //0069d492
        mov dword ptr [ebp + edx + 4], ecx //0069d496
        mov edx, dword ptr [esp + 0x5c] //0069d49a
        mov ecx, dword ptr [esp + 8] //0069d49e
        mov dword ptr [edi + eax + 0xc], edx //0069d4a2
        mov edx, dword ptr [esp + 0x60] //0069d4a6
        mov dword ptr [edi + eax + 0x10], edx //0069d4aa
        mov edx, dword ptr [esp + 0x64] //0069d4ae
        mov dword ptr [edi + eax + 0x14], edx //0069d4b2
        lea edx, [ebx + 2] //0069d4b6
        mov ecx, dword ptr [esi + ecx + 8] //0069d4b9
        mov dword ptr [ebp + ecx + 8], edx //0069d4bd
        mov edx, dword ptr [esp + 0x5c] //0069d4c1
        add ebx, 3 //0069d4c5
        mov dword ptr [edi + eax + 0x18], edx //0069d4c8
        mov edx, dword ptr [esp + 0x60] //0069d4cc
        add ebp, 0xc //0069d4d0
        mov dword ptr [edi + eax + 0x1c], edx //0069d4d3
        mov edx, dword ptr [esp + 0x64] //0069d4d7
        mov esi, dword ptr [esp + 4] //0069d4db
        mov dword ptr [edi + eax + 0x20], edx //0069d4df
        mov edi, dword ptr [esp + 0x1c] //0069d4e3
        add edi, 0x14 //0069d4e7
        mov eax, dword ptr [esp + 0xc] //0069d4ea
        inc eax //0069d4ee
        cmp eax, dword ptr [esi + 0x14] //0069d4ef
        mov dword ptr [esp + 0xc], eax //0069d4f2
        jl L_0069d353 //0069d4f6
L_0069d4fc:
        mov eax, 1 //0069d4fc
        add esp, 0x68 //0069d501
        pop ebx //0069d504
        pop ebp //0069d505
        pop esi //0069d506
        pop edi //0069d507
        ret 8 //0069d508
L_0069d50b:
        mov ecx, offset raceText_prog_engine_core_mesh_cpp //0069d50b
        mov edx, 0x415 //0069d510
        call lrcTarget_0079455c //0069d515
        push offset raceText_No_texture_channel_or_not_enough_face_in_texture_c //0069d51a
        call lrcTarget_0079429c //0069d51f
        pop ecx //0069d524
        mov edx, dword ptr [esi + 0x14] //0069d525
        jmp L_0069d31d //0069d528
L_0069d52d:
        fld dword ptr [raceFactor_0_0f] //0069d52d
        jmp L_0069d2ee //0069d533
    }
}

extern "C" __declspec(naked) void raceMethod_0069d538() {
    __asm {
        push edi //0069d538
        push esi //0069d539
        push ebp //0069d53a
        push ebx //0069d53b
        sub esp, 0x14 //0069d53c
        mov dword ptr [esp], edx //0069d53f
        mov edx, ecx //0069d542
        mov esi, dword ptr [esp + 0x28] //0069d544
        mov eax, dword ptr [esp + 0x2c] //0069d548
        mov ecx, dword ptr [esp + 0x34] //0069d54c
        mov ebx, dword ptr [esp + 0x38] //0069d550
        fld dword ptr [eax] //0069d554
        mov ebp, dword ptr [esp + 0x30] //0069d556
        mov edi, dword ptr [esp + 0x3c] //0069d55a
        fsub dword ptr [esi] //0069d55e
        fld dword ptr [ebx] //0069d560
        fsub dword ptr [ecx] //0069d562
        fld st //0069d564
        fld dword ptr [ebx + 4] //0069d566
        fsub dword ptr [ecx + 4] //0069d569
        fld dword ptr [ebp] //0069d56c
        fld st(1) //0069d56f
        fxch st(1) //0069d571
        fsub dword ptr [esi] //0069d573
        fmul st(2), st //0069d575
        fmulp st(4), st //0069d577
        fld dword ptr [edi] //0069d579
        fsub dword ptr [ecx] //0069d57b
        fld dword ptr [edi + 4] //0069d57d
        fxch st(1) //0069d580
        fmul st(2), st //0069d582
        fxch st(1) //0069d584
        fsub dword ptr [ecx + 4] //0069d586
        fmul st(4), st //0069d589
        fxch st(2) //0069d58b
        fsubp st(4), st //0069d58d
        fxch st(1) //0069d58f
        fmul st, st(5) //0069d591
        fsubp st(2), st //0069d593
        fmulp st(4), st //0069d595
        fxch st(2) //0069d597
        fsubp st(3), st //0069d599
        fxch st(1) //0069d59b
        fchs //0069d59d
        fdiv st, st(1) //0069d59f
        fst dword ptr [esp + 4] //0069d5a1
        fxch st(2) //0069d5a5
        fchs //0069d5a7
        fdivrp st(1), st //0069d5a9
        fxch st(1) //0069d5ab
        fstp dword ptr [edx] //0069d5ad
        fstp dword ptr [esp + 8] //0069d5af
        fld dword ptr [eax + 4] //0069d5b3
        fsub dword ptr [esi + 4] //0069d5b6
        fld dword ptr [ebx] //0069d5b9
        fsub dword ptr [ecx] //0069d5bb
        fld dword ptr [ebx + 4] //0069d5bd
        fld st(1) //0069d5c0
        fxch st(1) //0069d5c2
        fsub dword ptr [ecx + 4] //0069d5c4
        fld st //0069d5c7
        fld dword ptr [ebp + 4] //0069d5c9
        fsub dword ptr [esi + 4] //0069d5cc
        fld dword ptr [edi] //0069d5cf
        fxch st(1) //0069d5d1
        fmul st(3), st //0069d5d3
        fmulp st(5), st //0069d5d5
        fsub dword ptr [ecx] //0069d5d7
        fmul st(1), st //0069d5d9
        fld dword ptr [edi + 4] //0069d5db
        fsub dword ptr [ecx + 4] //0069d5de
        fmul st(4), st //0069d5e1
        fxch st(2) //0069d5e3
        fsubp st(4), st //0069d5e5
        fxch st(1) //0069d5e7
        fmul st, st(5) //0069d5e9
        fsubp st(2), st //0069d5eb
        fmulp st(4), st //0069d5ed
        fxch st(2) //0069d5ef
        fsubp st(3), st //0069d5f1
        fxch st(1) //0069d5f3
        fchs //0069d5f5
        fdiv st, st(1) //0069d5f7
        fxch st(2) //0069d5f9
        fchs //0069d5fb
        fxch st(2) //0069d5fd
        fst dword ptr [esp + 0xc] //0069d5ff
        fxch st(1) //0069d603
        fdivp st(2), st //0069d605
        fstp dword ptr [edx + 4] //0069d607
        fstp dword ptr [esp + 0x10] //0069d60a
        fld dword ptr [eax + 8] //0069d60e
        fsub dword ptr [esi + 8] //0069d611
        fld dword ptr [ebx] //0069d614
        fsub dword ptr [ecx] //0069d616
        fld dword ptr [ebx + 4] //0069d618
        fld st(1) //0069d61b
        fxch st(1) //0069d61d
        fsub dword ptr [ecx + 4] //0069d61f
        fld st //0069d622
        fld dword ptr [ebp + 8] //0069d624
        fsub dword ptr [esi + 8] //0069d627
        fld dword ptr [edi] //0069d62a
        fxch st(1) //0069d62c
        fmul st(3), st //0069d62e
        fmulp st(5), st //0069d630
        fsub dword ptr [ecx] //0069d632
        fmul st(1), st //0069d634
        mov esi, dword ptr [esp] //0069d636
        fld dword ptr [edi + 4] //0069d639
        fsub dword ptr [ecx + 4] //0069d63c
        fmul st(4), st //0069d63f
        fxch st(2) //0069d641
        fsubp st(4), st //0069d643
        fxch st(1) //0069d645
        fmul st, st(5) //0069d647
        fsubp st(2), st //0069d649
        fmulp st(4), st //0069d64b
        fxch st(2) //0069d64d
        fsubp st(3), st //0069d64f
        fxch st(1) //0069d651
        fchs //0069d653
        fdiv st, st(1) //0069d655
        fxch st(2) //0069d657
        fchs //0069d659
        fdivrp st(1), st //0069d65b
        fld dword ptr [esp + 4] //0069d65d
        fld st //0069d661
        fmul st, st //0069d663
        fld dword ptr [esp + 0xc] //0069d665
        fld st //0069d669
        fmul st, st //0069d66b
        faddp st(2), st //0069d66d
        fld st(4) //0069d66f
        fmul st, st //0069d671
        faddp st(2), st //0069d673
        fxch st(1) //0069d675
        fsqrt //0069d677
        fcom dword ptr [raceFactor_0_0f] //0069d679
        fnstsw ax //0069d67f
        sahf //0069d681
        fld dword ptr [esp + 8] //0069d682
        fld dword ptr [esp + 0x10] //0069d686
        je L_0069d75f //0069d68a
        fxch st(2) //0069d690
        fdiv st(4), st //0069d692
        fdiv st(3), st //0069d694
        fdivp st(6), st //0069d696
        fxch st(3) //0069d698
        fst dword ptr [edx] //0069d69a
        fxch st(2) //0069d69c
        fst dword ptr [edx + 4] //0069d69e
        fxch st(5) //0069d6a1
        fst dword ptr [edx + 8] //0069d6a3
L_0069d6a6:
        fld st(3) //0069d6a6
        fmul st, st //0069d6a8
        fld st(2) //0069d6aa
        fmul st, st //0069d6ac
        faddp st(1), st //0069d6ae
        fld st(5) //0069d6b0
        fmul st, st //0069d6b2
        faddp st(1), st //0069d6b4
        fsqrt //0069d6b6
        fcom dword ptr [raceFactor_0_0f] //0069d6b8
        fnstsw ax //0069d6be
        sahf //0069d6c0
        je L_0069d738 //0069d6c1
        fdiv st(4), st //0069d6c3
        fdiv st(2), st //0069d6c5
        fdivp st(5), st //0069d6c7
L_0069d6c9:
        fld st(5) //0069d6c9
        fmul st, st(5) //0069d6cb
        fld st(2) //0069d6cd
        fchs //0069d6cf
        fmul st, st(2) //0069d6d1
        faddp st(1), st //0069d6d3
        fld st(1) //0069d6d5
        fmul st, st(5) //0069d6d7
        fxch st(6) //0069d6d9
        fchs //0069d6db
        fmul st, st(4) //0069d6dd
        faddp st(6), st //0069d6df
        fxch st(2) //0069d6e1
        fmul st, st(3) //0069d6e3
        fxch st(4) //0069d6e5
        fchs //0069d6e7
        fmul st, st(6) //0069d6e9
        faddp st(4), st //0069d6eb
        fxch st(1) //0069d6ed
        fmul dword ptr [esi] //0069d6ef
        fxch st(4) //0069d6f1
        fmul dword ptr [esi + 4] //0069d6f3
        faddp st(4), st //0069d6f6
        fxch st(2) //0069d6f8
        fmul dword ptr [esi + 8] //0069d6fa
        faddp st(3), st //0069d6fd
        fxch st(2) //0069d6ff
        fcomp dword ptr [raceFactor_0_0f] //0069d701
        fnstsw ax //0069d707
        sahf //0069d709
        jae L_0069d726 //0069d70a
        fxch st(1) //0069d70c
        fchs //0069d70e
        fxch st(2) //0069d710
        fchs //0069d712
        fxch st(1) //0069d714
        fchs //0069d716
        fxch st(2) //0069d718
        fst dword ptr [edx] //0069d71a
        fxch st(1) //0069d71c
        fst dword ptr [edx + 4] //0069d71e
        fxch st(2) //0069d721
        fst dword ptr [edx + 8] //0069d723
L_0069d726:
        fstp st(2) //0069d726
        fstp st //0069d728
        fstp st //0069d72a
        mov eax, edx //0069d72c
        add esp, 0x14 //0069d72e
        pop ebx //0069d731
        pop ebp //0069d732
        pop esi //0069d733
        pop edi //0069d734
        ret 0x18 //0069d735
L_0069d738:
        fstp st(5) //0069d738
        fstp st(3) //0069d73a
        fstp st //0069d73c
        fstp st(2) //0069d73e
        fld dword ptr [raceFactor_0_0f] //0069d740
        fld dword ptr [raceFactor_0_0f] //0069d746
        fld dword ptr [raceFactor_0_0f] //0069d74c
        fxch st(3) //0069d752
        fxch st(2) //0069d754
        fxch st(4) //0069d756
        fxch st(2) //0069d758
        jmp L_0069d6c9 //0069d75a
L_0069d75f:
        fstp st(6) //0069d75f
        fstp st(3) //0069d761
        fstp st(1) //0069d763
        fstp st //0069d765
        fld dword ptr [raceFactor_0_0f] //0069d767
        xor ebx, ebx //0069d76d
        xor ebp, ebp //0069d76f
        mov dword ptr [edx + 8], ebx //0069d771
        xor edi, edi //0069d774
        fld dword ptr [raceFactor_0_0f] //0069d776
        mov dword ptr [edx + 4], ebp //0069d77c
        fld dword ptr [raceFactor_0_0f] //0069d77f
        mov dword ptr [edx], edi //0069d785
        fxch st(2) //0069d787
        fxch st(5) //0069d789
        fxch st(1) //0069d78b
        fxch st(5) //0069d78d
        jmp L_0069d6a6 //0069d78f
    }
}

extern "C" __declspec(naked) void raceMethod_0089a308() {
    __asm {
        push ebp //0089a308
        mov ebp, esp //0089a309
        push -1 //0089a30b
        push 0 //0089a30d
        xor eax, eax //0089a312
        push eax //0089a318
        sub esp, 0x1d4 //0089a320
        mov dword ptr [ebp - 0x10], esp //0089a326
        mov dword ptr [ebp - 0x50], edi //0089a329
        mov dword ptr [ebp - 0x4c], esi //0089a32c
        mov dword ptr [ebp - 0x48], ebx //0089a32f
        mov dword ptr [ebp - 0x18], ecx //0089a332
        mov eax, dword ptr [ebp + 0x1c] //0089a335
        test eax, eax //0089a338
        je L_0089c3dd //0089a33a
        mov eax, dword ptr [ebp + 0x10] //0089a340
        test eax, eax //0089a343
        je L_0089c3dd //0089a345
        mov eax, dword ptr [ebp + 0x14] //0089a34b
        test eax, eax //0089a34e
        je L_0089c3dd //0089a350
        xor esi, esi //0089a356
        mov eax, dword ptr [ebp + 8] //0089a358
        mov edx, dword ptr [eax + 0x14] //0089a35b
        test edx, edx //0089a35e
        jle L_0089a38e //0089a360
L_0089a362:
        lea ebx, [esi + esi*4] //0089a362
        mov ecx, dword ptr [ebp + 8] //0089a365
        mov ecx, dword ptr [ecx + 0x18] //0089a368
        movzx eax, word ptr [ecx + ebx*4 + 0x10] //0089a36b
        mov edi, dword ptr [ebp + 0x14] //0089a370
        cmp eax, edi //0089a373
        jl L_0089a389 //0089a375
        xor edx, edx //0089a377
        mov edi, dword ptr [ebp + 0x14] //0089a379
        idiv edi //0089a37c
        mov word ptr [ecx + ebx*4 + 0x10], dx //0089a37e
        mov ecx, dword ptr [ebp + 8] //0089a383
        mov edx, dword ptr [ecx + 0x14] //0089a386
L_0089a389:
        inc esi //0089a389
        cmp esi, edx //0089a38a
        jl L_0089a362 //0089a38c
L_0089a38e:
        mov ecx, dword ptr [ebp + 8] //0089a38e
        call lrcTarget_0069b148 //0089a391
        test eax, eax //0089a396
        je L_0089c4cc //0089a398
L_0089a39e:
        mov ecx, dword ptr [ebp + 8] //0089a39e
        call raceMethod_0069bfe8 //0089a3a1
        mov ecx, dword ptr [ebp + 8] //0089a3a6
        call lrcTarget_0069e7f8 //0089a3a9
        test eax, eax //0089a3ae
        je L_0089c497 //0089a3b0
L_0089a3b6:
        mov ecx, dword ptr [ebp + 8] //0089a3b6
        call lrcTarget_0069ae14 //0089a3b9
        test eax, eax //0089a3be
        je L_0089c462 //0089a3c0
L_0089a3c6:
        push 0x64 //0089a3c6
        mov ecx, dword ptr [ebp + 8] //0089a3c8
        push 5 //0089a3cb
        call raceMethod_0069d14c //0089a3cd
        movzx eax, al //0089a3d2
        test eax, eax //0089a3d5
        je L_0089c42d //0089a3d7
L_0089a3dd:
        push 0x33 //0089a3dd
        mov ecx, dword ptr [ebp + 8] //0089a3df
        push 0x32 //0089a3e2
        push 5 //0089a3e4
        call lrcTarget_0069d794 //0089a3e6
        movzx eax, al //0089a3eb
        test eax, eax //0089a3ee
        je L_0089c3f8 //0089a3f0
L_0089a3f6:
        xor ebx, ebx //0089a3f6
        mov eax, dword ptr [ebp + 8] //0089a3f8
        cmp dword ptr [eax + 0x1c4], 0 //0089a3fb
        jle L_0089a43e //0089a402
L_0089a404:
        lea eax, [ebx + ebx] //0089a404
        add eax, eax //0089a407
        lea edx, [eax + eax] //0089a409
        add edx, eax //0089a40c
        mov esi, dword ptr [ebp + 8] //0089a40e
        mov ecx, dword ptr [esi + 0x1c8] //0089a411
        fld dword ptr [edx + ecx] //0089a417
        fchs //0089a41a
        inc ebx //0089a41c
        fld dword ptr [edx + ecx + 4] //0089a41d
        fchs //0089a421
        fld dword ptr [edx + ecx + 8] //0089a423
        fchs //0089a427
        fxch st(2) //0089a429
        fstp dword ptr [edx + ecx] //0089a42b
        fstp dword ptr [edx + ecx + 4] //0089a42e
        fstp dword ptr [edx + ecx + 8] //0089a432
        cmp ebx, dword ptr [esi + 0x1c4] //0089a436
        jl L_0089a404 //0089a43c
L_0089a43e:
        mov eax, dword ptr [ebp + 0xc] //0089a43e
        mov edx, dword ptr [eax + 4] //0089a441
        cmp edx, 0xff //0089a444
        mov dword ptr [ebp - 0x28], edx //0089a44a
        jge L_0089c3c3 //0089a44d
        mov eax, edx //0089a453
        mov edx, dword ptr [ebp - 0x18] //0089a455
        cmp eax, dword ptr [edx + 0x24] //0089a458
        jg L_0089a4a3 //0089a45b
        mov eax, edx //0089a45d
        mov eax, dword ptr [eax + 0x28] //0089a45f
        mov edx, dword ptr [ebp - 0x28] //0089a462
        cmp eax, edx //0089a465
        jge L_0089a499 //0089a467
        cmp eax, edx //0089a469
        jge L_0089a499 //0089a46b
L_0089a46d:
        lea edx, [eax + eax] //0089a46d
        add edx, edx //0089a470
        sub edx, eax //0089a472
        lea ebx, [eax + edx*4] //0089a474
        add ebx, ebx //0089a477
        add ebx, ebx //0089a479
        mov ecx, dword ptr [ebp - 0x18] //0089a47b
        add ebx, dword ptr [ecx + 0x2c] //0089a47e
        je L_0089a491 //0089a481
        mov dword ptr [ebp - 4], 0 //0089a483
        mov dword ptr [ebp - 4], 0xffffffff //0089a48a
L_0089a491:
        inc eax //0089a491
        mov edx, dword ptr [ebp - 0x28] //0089a492
        cmp eax, edx //0089a495
        jl L_0089a46d //0089a497
L_0089a499:
        mov eax, edx //0089a499
        mov edx, dword ptr [ebp - 0x18] //0089a49b
        mov dword ptr [edx + 0x28], eax //0089a49e
        jmp L_0089a4ef //0089a4a1
L_0089a4a3:
        mov esi, edx //0089a4a3
        mov ecx, dword ptr [esi + 0x30] //0089a4a5
        mov dword ptr [ebp - 0x3c], ecx //0089a4a8
        lea edx, [eax + eax] //0089a4ab
        add edx, edx //0089a4ae
        sub edx, eax //0089a4b0
        lea ebx, [eax + edx*4] //0089a4b2
        add ebx, ebx //0089a4b5
        add ebx, ebx //0089a4b7
        mov edi, dword ptr [ecx] //0089a4b9
        push ebx //0089a4bb
        push dword ptr [esi + 0x2c] //0089a4bc
        call dword ptr [edi + 0x20] //0089a4bf
        mov ebx, eax //0089a4c2
        mov ecx, dword ptr [ebp - 0x3c] //0089a4c4
        mov edx, dword ptr [ecx] //0089a4c7
        push ebx //0089a4c9
        call dword ptr [edx + 8] //0089a4ca
        mov edx, eax //0089a4cd
        test ebx, ebx //0089a4cf
        je L_0089c3b6 //0089a4d1
        mov eax, 0x4ec4ec4f //0089a4d7
        mov ecx, esi //0089a4dc
        mul edx //0089a4de
        shr edx, 4 //0089a4e0
        mov dword ptr [ecx + 0x24], edx //0089a4e3
        mov dword ptr [ecx + 0x2c], ebx //0089a4e6
        mov ebx, dword ptr [ebp - 0x28] //0089a4e9
        mov dword ptr [ecx + 0x28], ebx //0089a4ec
L_0089a4ef:
        xor ebx, ebx //0089a4ef
        mov eax, dword ptr [ebp - 0x28] //0089a4f1
        test eax, eax //0089a4f4
        jle L_0089a5c2 //0089a4f6
L_0089a4fc:
        mov dword ptr [ebp - 0x14], ebx //0089a4fc
        lea esi, [ebx + ebx] //0089a4ff
        add esi, esi //0089a502
        sub esi, ebx //0089a504
        lea esi, [ebx + esi*4] //0089a506
        mov edi, dword ptr [ebp - 0x18] //0089a509
        mov ecx, dword ptr [edi + 0x2c] //0089a50c
        lea edx, [ebx + ebx] //0089a50f
        add edx, edx //0089a512
        mov dword ptr [ebp - 0x28], ecx //0089a514
        sub edx, ebx //0089a517
        add edx, edx //0089a519
        mov eax, dword ptr [ebp + 0xc] //0089a51b
        mov ebx, dword ptr [eax + 0x18] //0089a51e
        mov edi, dword ptr [ebx + edx*8] //0089a521
        mov dword ptr [ecx + esi*4], edi //0089a524
        mov edi, dword ptr [ebx + edx*8 + 4] //0089a527
        mov dword ptr [ecx + esi*4 + 4], edi //0089a52b
        mov edi, dword ptr [ebx + edx*8 + 8] //0089a52f
        mov dword ptr [ecx + esi*4 + 8], edi //0089a533
        mov edi, dword ptr [ebx + edx*8 + 0xc] //0089a537
        mov dword ptr [ecx + esi*4 + 0xc], edi //0089a53b
        mov edi, dword ptr [ebx + edx*8 + 0x10] //0089a53f
        mov dword ptr [ecx + esi*4 + 0x10], edi //0089a543
        mov edi, dword ptr [ebx + edx*8 + 0x14] //0089a547
        mov dword ptr [ecx + esi*4 + 0x14], edi //0089a54b
        mov edi, dword ptr [ebx + edx*8 + 0x18] //0089a54f
        mov dword ptr [ecx + esi*4 + 0x18], edi //0089a553
        mov edi, dword ptr [ebx + edx*8 + 0x1c] //0089a557
        mov dword ptr [ecx + esi*4 + 0x1c], edi //0089a55b
        mov edi, dword ptr [ebx + edx*8 + 0x20] //0089a55f
        mov dword ptr [ecx + esi*4 + 0x20], edi //0089a563
        mov edi, dword ptr [ebx + edx*8 + 0x24] //0089a567
        mov dword ptr [ecx + esi*4 + 0x24], edi //0089a56b
        mov edi, dword ptr [ebx + edx*8 + 0x28] //0089a56f
        mov dword ptr [ecx + esi*4 + 0x28], edi //0089a573
        mov edx, dword ptr [ebx + edx*8 + 0x2c] //0089a577
        mov ebx, dword ptr [ebp - 0x14] //0089a57b
        mov dword ptr [ecx + esi*4 + 0x2c], edx //0089a57e
        mov eax, dword ptr [eax + 8] //0089a582
        mov edi, dword ptr [eax + ebx*4] //0089a585
        test edi, edi //0089a588
        je L_0089a5ab //0089a58a
        push dword ptr [edi + 0x88] //0089a58c
        mov ecx, dword ptr [ebp + 0x1c] //0089a592
        call lrcTarget_00698c88 //0089a595
        mov edx, dword ptr [ebp - 0x28] //0089a59a
        test eax, eax //0089a59d
        mov dword ptr [edx + esi*4 + 0x30], eax //0089a59f
        jl L_0089c39c //0089a5a3
        jmp L_0089a5b5 //0089a5a9
L_0089a5ab:
        mov eax, ecx //0089a5ab
        mov dword ptr [eax + esi*4 + 0x30], 0xffffffff //0089a5ad
L_0089a5b5:
        inc ebx //0089a5b5
        mov eax, dword ptr [ebp - 0x18] //0089a5b6
        cmp ebx, dword ptr [eax + 0x28] //0089a5b9
        jl L_0089a4fc //0089a5bc
L_0089a5c2:
        push dword ptr [raceEditor + 0x4428] //0089a5c2
        lea ecx, [ebp - 0x68] //0089a5c8
        call lrcTarget_006b0594 //0089a5cb
        mov dword ptr [ebp - 4], 1 //0089a5d0
        mov eax, dword ptr [ebp + 8] //0089a5d7
        mov esi, dword ptr [eax + 4] //0089a5da
        cmp esi, dword ptr [ebp - 0x68] //0089a5dd
        jg L_0089a5e7 //0089a5e0
        mov dword ptr [ebp - 0x64], esi //0089a5e2
        jmp L_0089a628 //0089a5e5
L_0089a5e7:
        mov ecx, dword ptr [ebp - 0x5c] //0089a5e7
        lea eax, [esi + esi] //0089a5ea
        add eax, eax //0089a5ed
        mov dword ptr [ebp - 0x38], ecx //0089a5ef
        lea edx, [eax + eax] //0089a5f2
        add edx, edx //0089a5f5
        add edx, edx //0089a5f7
        sub edx, eax //0089a5f9
        mov ebx, dword ptr [ecx] //0089a5fb
        push edx //0089a5fd
        push dword ptr [ebp - 0x60] //0089a5fe
        call dword ptr [ebx + 0x20] //0089a601
        mov ebx, eax //0089a604
        mov ecx, dword ptr [ebp - 0x38] //0089a606
        mov edx, dword ptr [ecx] //0089a609
        push ebx //0089a60b
        call dword ptr [edx + 8] //0089a60c
        mov edx, eax //0089a60f
        test ebx, ebx //0089a611
        je L_0089a628 //0089a613
        mov dword ptr [ebp - 0x64], esi //0089a615
        shr edx, 2 //0089a618
        mov eax, 0x24924925 //0089a61b
        mul edx //0089a620
        mov dword ptr [ebp - 0x68], edx //0089a622
        mov dword ptr [ebp - 0x60], ebx //0089a625
L_0089a628:
        push dword ptr [raceEditor + 0x4428] //0089a628
        lea ecx, [ebp - 0x78] //0089a62e
        call lrcTarget_006b0594 //0089a631
        mov dword ptr [ebp - 4], 2 //0089a636
        mov eax, dword ptr [ebp + 0xc] //0089a63d
        mov eax, dword ptr [eax + 0x34] //0089a640
        cmp eax, dword ptr [ebp - 0x78] //0089a643
        jg L_0089a650 //0089a646
        mov dword ptr [ebp - 0x74], eax //0089a648
        mov ebx, dword ptr [ebp - 0x70] //0089a64b
        jmp L_0089a6c7 //0089a64e
L_0089a650:
        mov ecx, dword ptr [ebp - 0x6c] //0089a650
        mov edx, dword ptr [ebp - 0x70] //0089a653
        add eax, eax //0089a656
        mov dword ptr [ebp - 0x40], ecx //0089a658
        add eax, eax //0089a65b
        mov ebx, dword ptr [ecx] //0089a65d
        mov dword ptr [ebp - 0x3c], edx //0089a65f
        push eax //0089a662
        push edx //0089a663
        call dword ptr [ebx + 0x1c] //0089a664
        mov ebx, eax //0089a667
        mov ecx, dword ptr [ebp - 0x40] //0089a669
        mov esi, dword ptr [ecx] //0089a66c
        mov edx, dword ptr [ebp - 0x3c] //0089a66e
        push edx //0089a671
        call dword ptr [esi + 8] //0089a672
        mov esi, eax //0089a675
        movzx ebx, bl //0089a677
        test ebx, ebx //0089a67a
        je L_0089a683 //0089a67c
        mov ebx, dword ptr [ebp - 0x70] //0089a67e
        jmp L_0089a6b8 //0089a681
L_0089a683:
        mov ecx, dword ptr [ebp - 0x6c] //0089a683
        mov eax, dword ptr [ebp + 0xc] //0089a686
        mov edx, dword ptr [eax + 0x34] //0089a689
        mov dword ptr [ebp - 0x44], ecx //0089a68c
        add edx, edx //0089a68f
        add edx, edx //0089a691
        mov ebx, dword ptr [ecx] //0089a693
        push edx //0089a695
        call dword ptr [ebx + 0x10] //0089a696
        mov ebx, eax //0089a699
        mov ecx, dword ptr [ebp - 0x44] //0089a69b
        mov edx, dword ptr [ecx] //0089a69e
        push ebx //0089a6a0
        call dword ptr [edx + 8] //0089a6a1
        mov esi, eax //0089a6a4
        test ebx, ebx //0089a6a6
        je L_0089a6de //0089a6a8
        mov ecx, dword ptr [ebp - 0x6c] //0089a6aa
        mov edx, dword ptr [ecx] //0089a6ad
        push dword ptr [ebp - 0x70] //0089a6af
        call dword ptr [edx + 0x24] //0089a6b2
        mov dword ptr [ebp - 0x70], ebx //0089a6b5
L_0089a6b8:
        shr esi, 2 //0089a6b8
        mov edx, dword ptr [ebp + 0xc] //0089a6bb
        mov dword ptr [ebp - 0x78], esi //0089a6be
        mov ecx, dword ptr [edx + 0x34] //0089a6c1
        mov dword ptr [ebp - 0x74], ecx //0089a6c4
L_0089a6c7:
        mov edx, dword ptr [ebp - 0x74] //0089a6c7
        add edx, edx //0089a6ca
        add edx, edx //0089a6cc
        push edx //0089a6ce
        mov ecx, dword ptr [ebp + 0xc] //0089a6cf
        push dword ptr [ecx + 0x38] //0089a6d2
        push ebx //0089a6d5
        call lrcTarget_007bde60 //0089a6d6
        add esp, 0xc //0089a6db
L_0089a6de:
        xor eax, eax //0089a6de
        mov dword ptr [ebp - 0x118], eax //0089a6e0
        mov dword ptr [ebp - 0x114], eax //0089a6e6
        mov dword ptr [ebp - 0x110], eax //0089a6ec
        mov dword ptr [ebp - 0x10c], eax //0089a6f2
        mov dword ptr [ebp - 0x108], eax //0089a6f8
        xor eax, eax //0089a6fe
        cmp dword ptr [ebp - 0x64], 0 //0089a700
        mov dword ptr [ebp - 0x28], eax //0089a704
        jle L_0089a8b1 //0089a707
        fld dword ptr [raceFactor_0_0f] //0089a70d
        fld dword ptr [raceFactor_1_0f] //0089a713
L_0089a719:
        mov eax, dword ptr [ebp - 0x28] //0089a719
        lea edx, [eax + eax] //0089a71c
        add edx, edx //0089a71f
        lea ebx, [edx + edx] //0089a721
        add ebx, ebx //0089a724
        add ebx, ebx //0089a726
        sub ebx, edx //0089a728
        mov ecx, dword ptr [ebp - 0x60] //0089a72a
        lea esi, [ecx + ebx] //0089a72d
        mov dword ptr [ebp - 0x20], ebx //0089a730
        xor edi, edi //0089a733
        mov dword ptr [ebp - 0x1c], ecx //0089a735
        mov dword ptr [ebp - 0x2c], esi //0089a738
        fld dword ptr [raceFactor_0_0f] //0089a73b
L_0089a741:
        fld dword ptr [raceFactor_0_0f] //0089a741
        mov edx, 0xffffffff //0089a747
        xor esi, esi //0089a74c
        mov eax, dword ptr [ebp - 0x18] //0089a74e
        mov ebx, dword ptr [eax + 0x28] //0089a751
        test ebx, ebx //0089a754
        jle L_0089c38d //0089a756
        mov eax, dword ptr [ebp - 0x64] //0089a75c
        mov ecx, dword ptr [ebp - 0x70] //0089a75f
        mov dword ptr [ebp - 0x24], eax //0089a762
L_0089a765:
        mov eax, dword ptr [ebp - 0x24] //0089a765
        imul eax, esi //0089a768
        add eax, dword ptr [ebp - 0x28] //0089a76b
        fld dword ptr [ecx + eax*4] //0089a76e
        fcom st(1) //0089a771
        fnstsw ax //0089a773
        sahf //0089a775
        jbe L_0089a77c //0089a776
        fst st(1) //0089a778
        mov edx, esi //0089a77a
L_0089a77c:
        fstp st //0089a77c
        inc esi //0089a77e
        cmp esi, ebx //0089a77f
        jl L_0089a765 //0089a781
        mov eax, dword ptr [ebp - 0x18] //0089a783
        mov eax, dword ptr [eax + 0x44] //0089a786
        test eax, eax //0089a789
        jle L_0089a795 //0089a78b
L_0089a78d:
        cmp eax, edi //0089a78d
        je L_0089c389 //0089a78f
L_0089a795:
        test edx, edx //0089a795
        jl L_0089c374 //0089a797
        mov eax, dword ptr [ebp - 0x2c] //0089a79d
        fadd st(1), st //0089a7a0
        xor ecx, ecx //0089a7a2
        fstp dword ptr [eax + edi*4] //0089a7a4
        mov byte ptr [edi + eax + 0x10], dl //0089a7a7
        imul edx, dword ptr [ebp - 0x64] //0089a7ab
        mov ebx, dword ptr [ebp - 0x70] //0089a7af
        inc edi //0089a7b2
        add edx, dword ptr [ebp - 0x28] //0089a7b3
        cmp edi, 4 //0089a7b6
        mov dword ptr [ebx + edx*4], ecx //0089a7b9
        jl L_0089a741 //0089a7bc
        mov eax, dword ptr [ebp - 0x18] //0089a7be
        mov ecx, dword ptr [eax + 0x48] //0089a7c1
        test ecx, ecx //0089a7c4
        jle L_0089a808 //0089a7c6
L_0089a7c8:
        fstp st //0089a7c8
        mov eax, 1 //0089a7ca
        cmp ecx, 1 //0089a7cf
        jle L_0089a7f7 //0089a7d2
L_0089a7d4:
        mov edx, dword ptr [ebp - 0x1c] //0089a7d4
        mov edi, dword ptr [ebp - 0x20] //0089a7d7
        mov esi, dword ptr [edi + edx] //0089a7da
        mov ebx, dword ptr [ebp - 0x2c] //0089a7dd
        mov dword ptr [ebx + eax*4], esi //0089a7e0
        movzx ecx, byte ptr [edi + edx + 0x10] //0089a7e3
        mov edx, dword ptr [ebp - 0x18] //0089a7e8
        mov byte ptr [eax + ebx + 0x10], cl //0089a7eb
        inc eax //0089a7ef
        mov ecx, dword ptr [edx + 0x48] //0089a7f0
        cmp eax, ecx //0089a7f3
        jl L_0089a7d4 //0089a7f5
L_0089a7f7:
        mov dword ptr [ebp - 0x58], ecx //0089a7f7
        mov edx, dword ptr [ebp - 0x1c] //0089a7fa
        mov eax, dword ptr [ebp - 0x20] //0089a7fd
        fild dword ptr [ebp - 0x58] //0089a800
        mov edi, ecx //0089a803
        fmul dword ptr [eax + edx] //0089a805
L_0089a808:
        lea ecx, [edi + edi] //0089a808
        add ecx, ecx //0089a80b
        mov edx, dword ptr [ebp - 0x1c] //0089a80d
        inc dword ptr [ebp + ecx - 0x118] //0089a810
        mov eax, dword ptr [ebp - 0x20] //0089a817
        test edi, edi //0089a81a
        mov dword ptr [eax + edx + 0x14], edi //0089a81c
        jne L_0089a849 //0089a820
        fstp st //0089a822
        mov eax, 0x3f800000 //0089a824
        mov ecx, edx //0089a829
        mov edx, dword ptr [ebp - 0x20] //0089a82b
        mov dword ptr [edx + ecx], eax //0089a82e
        inc edi //0089a831
        cmp edi, 4 //0089a832
        mov byte ptr [edx + ecx + 0x10], 0 //0089a835
        fld dword ptr [raceFactor_1_0f] //0089a83a
        jge L_0089a870 //0089a840
        lea ecx, [edi + edi] //0089a842
        add ecx, ecx //0089a845
        jmp L_0089a852 //0089a847
L_0089a849:
        cmp edi, 4 //0089a849
        jge L_0089c364 //0089a84c
L_0089a852:
        xor eax, eax //0089a852
        mov edx, dword ptr [ebp - 0x2c] //0089a854
        mov dword ptr [ecx + edx], eax //0089a857
        mov byte ptr [edi + edx + 0x10], 0xff //0089a85a
        inc edi //0089a85f
        cmp edi, 4 //0089a860
        jge L_0089c364 //0089a863
        lea ecx, [edi + edi] //0089a869
        add ecx, ecx //0089a86c
        jmp L_0089a852 //0089a86e
L_0089a870:
        fdivr st, st(1) //0089a870
L_0089a872:
        xor ecx, ecx //0089a872
L_0089a874:
        mov eax, dword ptr [ebp - 0x2c] //0089a874
        lea eax, [eax + ecx] //0089a877
        movzx edx, byte ptr [eax + 0x10] //0089a87a
        cmp edx, 0xff //0089a87e
        je L_0089c35b //0089a884
        fld st //0089a88a
        mov eax, dword ptr [ebp - 0x2c] //0089a88c
        fmul dword ptr [eax + ecx*4] //0089a88f
        fstp dword ptr [eax + ecx*4] //0089a892
L_0089a895:
        inc ecx //0089a895
        cmp ecx, 4 //0089a896
        jl L_0089a874 //0089a899
        fstp st //0089a89b
        mov eax, dword ptr [ebp - 0x28] //0089a89d
        inc eax //0089a8a0
        cmp eax, dword ptr [ebp - 0x64] //0089a8a1
        mov dword ptr [ebp - 0x28], eax //0089a8a4
        jl L_0089a719 //0089a8a7
        fstp st //0089a8ad
        fstp st //0089a8af
L_0089a8b1:
        push dword ptr [raceEditor + 0x4428] //0089a8b1
        lea ecx, [ebp - 0x144] //0089a8b7
        call lrcTarget_006b0594 //0089a8bd
        mov dword ptr [ebp - 4], 3 //0089a8c2
        mov esi, dword ptr [ebp - 0x64] //0089a8c9
        cmp esi, dword ptr [ebp - 0x144] //0089a8cc
        jg L_0089a8e2 //0089a8d2
        mov dword ptr [ebp - 0x140], esi //0089a8d4
        mov ebx, dword ptr [ebp - 0x13c] //0089a8da
        jmp L_0089a924 //0089a8e0
L_0089a8e2:
        mov ecx, dword ptr [ebp - 0x138] //0089a8e2
        lea eax, [esi + esi] //0089a8e8
        add eax, eax //0089a8eb
        mov dword ptr [ebp - 0x34], ecx //0089a8ed
        mov edx, dword ptr [ecx] //0089a8f0
        push eax //0089a8f2
        push dword ptr [ebp - 0x13c] //0089a8f3
        call dword ptr [edx + 0x20] //0089a8f9
        mov ebx, eax //0089a8fc
        mov ecx, dword ptr [ebp - 0x34] //0089a8fe
        mov edx, dword ptr [ecx] //0089a901
        push ebx //0089a903
        call dword ptr [edx + 8] //0089a904
        test ebx, ebx //0089a907
        je L_0089c350 //0089a909
        mov dword ptr [ebp - 0x140], esi //0089a90f
        shr eax, 2 //0089a915
        mov dword ptr [ebp - 0x144], eax //0089a918
        mov dword ptr [ebp - 0x13c], ebx //0089a91e
L_0089a924:
        mov edx, dword ptr [ebp - 0x140] //0089a924
        add edx, edx //0089a92a
        add edx, edx //0089a92c
        push edx //0089a92e
        push 0 //0089a92f
        push ebx //0089a931
        call lrcTarget_007be020 //0089a932
        add esp, 0xc //0089a937
        xor ebx, ebx //0089a93a
        mov eax, dword ptr [ebp + 8] //0089a93c
        cmp dword ptr [eax + 0x1a4], 0 //0089a93f
        jle L_0089a990 //0089a946
L_0089a948:
        xor edx, edx //0089a948
        lea ecx, [ebx + ebx*4] //0089a94a
        add ecx, ecx //0089a94d
        add ecx, ecx //0089a94f
        lea eax, [ebx + ebx] //0089a951
        add eax, eax //0089a954
        lea esi, [eax + eax] //0089a956
        add esi, eax //0089a959
        mov dword ptr [ebp - 0x24], esi //0089a95b
L_0089a95e:
        mov edi, dword ptr [ebp + 8] //0089a95e
        mov esi, dword ptr [edi + 0x1a8] //0089a961
        add esi, dword ptr [ebp - 0x24] //0089a967
        mov eax, dword ptr [esi + edx*4] //0089a96a
        mov esi, dword ptr [edi + 0x18] //0089a96d
        add esi, ecx //0089a970
        mov edi, dword ptr [esi + edx*4] //0089a972
        mov esi, dword ptr [ebp - 0x13c] //0089a975
        mov dword ptr [esi + edi*4], eax //0089a97b
        inc edx //0089a97e
        cmp edx, 3 //0089a97f
        jl L_0089a95e //0089a982
        inc ebx //0089a984
        mov eax, dword ptr [ebp + 8] //0089a985
        cmp ebx, dword ptr [eax + 0x1a4] //0089a988
        jl L_0089a948 //0089a98e
L_0089a990:
        mov edx, dword ptr [raceEditor + 0x4428] //0089a990
        mov eax, 0 //0089a996
        mov dword ptr [ebp - 0xfc], eax //0089a99b
        mov dword ptr [ebp - 0x100], eax //0089a9a1
        mov dword ptr [ebp - 0x104], eax //0089a9a7
        mov dword ptr [ebp - 0xf8], edx //0089a9ad
        mov dword ptr [ebp - 4], 4 //0089a9b3
        mov ecx, offset raceText_num_bones //0089a9ba
        call lrcTarget_00646b18 //0089a9bf
        mov dword ptr [ebp - 0x3c], eax //0089a9c4
        lea edx, [ebp - 0x12c] //0089a9c7
        mov eax, 4 //0089a9cd
        push dword ptr [raceCallback_00899a80] //0089a9d2
        push dword ptr [raceCallback_00899a74] //0089a9d7
        push eax //0089a9dc
        push eax //0089a9dd
        push edx //0089a9de
        call lrcTarget_007bebc9 //0089a9df
        mov dword ptr [ebp - 4], 5 //0089a9e4
        xor eax, eax //0089a9eb
        mov dword ptr [ebp - 0x28], eax //0089a9ed
L_0089a9f0:
        mov dword ptr [ebp - 0xf4], 0 //0089a9f0
        push 0x10 //0089a9fa
        call allocateSceneData //0089a9fc
        mov dword ptr [ebp - 0x2c], eax //0089aa01
        add esp, 4 //0089aa04
        mov dword ptr [ebp - 0x150], eax //0089aa07
        mov dword ptr [ebp - 0x11c], 0 //0089aa0d
        mov dword ptr [ebp - 4], 6 //0089aa17
        test eax, eax //0089aa1e
        je L_0089aa4d //0089aa20
        mov eax, 1 //0089aa22
        mov ecx, dword ptr [ebp - 0x2c] //0089aa27
        mov dword ptr [ebp - 0xf4], eax //0089aa2a
        mov dword ptr [ebp - 0x11c], eax //0089aa30
        push dword ptr [raceEditor + 0x4428] //0089aa36
        call lrcTarget_006b0594 //0089aa3c
        mov dword ptr [ebp - 0xf4], 0 //0089aa41
        jmp L_0089aa52 //0089aa4b
L_0089aa4d:
        xor eax, eax //0089aa4d
        mov dword ptr [ebp - 0x2c], eax //0089aa4f
L_0089aa52:
        mov eax, dword ptr [ebp - 0x28] //0089aa52
        lea ecx, [eax + eax] //0089aa55
        add ecx, ecx //0089aa58
        lea edx, [ebp - 0x12c] //0089aa5a
        add ecx, edx //0089aa60
        mov ebx, dword ptr [ebp - 0x2c] //0089aa62
        push ebx //0089aa65
        call assignBoneTable //0089aa66
        mov dword ptr [ebp - 4], 5 //0089aa6b
        mov eax, dword ptr [ebp - 0x28] //0089aa72
        inc eax //0089aa75
        cmp eax, 4 //0089aa76
        mov dword ptr [ebp - 0x28], eax //0089aa79
        jl L_0089a9f0 //0089aa7c
        xor eax, eax //0089aa82
        mov edx, dword ptr [ebp + 0x14] //0089aa84
        test edx, edx //0089aa87
        mov dword ptr [ebp - 0x2c], eax //0089aa89
        jle L_0089ad57 //0089aa8c
L_0089aa92:
        xor eax, eax //0089aa92
        mov dword ptr [ebp - 0x7c], 0 //0089aa94
L_0089aa9b:
        mov ebx, dword ptr [ebp + eax*4 - 0x12c] //0089aa9b
        mov eax, dword ptr [ebx + 8] //0089aaa2
        test eax, eax //0089aaa5
        je L_0089aab2 //0089aaa7
        mov ecx, dword ptr [ebx + 0xc] //0089aaa9
        mov edx, dword ptr [ecx] //0089aaac
        push eax //0089aaae
        call dword ptr [edx + 0x24] //0089aaaf
L_0089aab2:
        xor eax, eax //0089aab2
        mov dword ptr [ebx + 8], eax //0089aab4
        mov dword ptr [ebx + 4], eax //0089aab7
        mov dword ptr [ebx], eax //0089aaba
        mov eax, dword ptr [ebp - 0x7c] //0089aabc
        inc eax //0089aabf
        cmp eax, 4 //0089aac0
        jge L_0089aaca //0089aac3
        mov dword ptr [ebp - 0x7c], eax //0089aac5
        jmp L_0089aa9b //0089aac8
L_0089aaca:
        xor ecx, ecx //0089aaca
        mov eax, dword ptr [ebp + 8] //0089aacc
        mov eax, dword ptr [eax + 0x14] //0089aacf
        test eax, eax //0089aad2
        jle L_0089abfb //0089aad4
        mov dword ptr [ebp - 0x7c], 0 //0089aada
L_0089aae1:
        lea esi, [ecx + ecx*4] //0089aae1
        mov ebx, dword ptr [ebp + 8] //0089aae4
        mov ebx, dword ptr [ebx + 0x18] //0089aae7
        movzx edx, word ptr [ebx + esi*4 + 0x10] //0089aaea
        mov edi, dword ptr [ebp - 0x2c] //0089aaef
        cmp edx, edi //0089aaf2
        jne L_0089abee //0089aaf4
        mov dword ptr [ebp - 0x14], eax //0089aafa
        mov edi, dword ptr [ebx + esi*4] //0089aafd
        add edi, edi //0089ab00
        add edi, edi //0089ab02
        lea eax, [edi + edi] //0089ab04
        add eax, eax //0089ab07
        add eax, eax //0089ab09
        sub eax, edi //0089ab0b
        mov edi, dword ptr [ebx + esi*4 + 4] //0089ab0d
        add edi, edi //0089ab11
        add edi, edi //0089ab13
        lea edx, [edi + edi] //0089ab15
        add edx, edx //0089ab18
        add edx, edx //0089ab1a
        sub edx, edi //0089ab1c
        mov ebx, dword ptr [ebx + esi*4 + 8] //0089ab1e
        add ebx, ebx //0089ab22
        add ebx, ebx //0089ab24
        lea esi, [ebx + ebx] //0089ab26
        add esi, esi //0089ab29
        add esi, esi //0089ab2b
        sub esi, ebx //0089ab2d
        mov ebx, dword ptr [ebp - 0x60] //0089ab2f
        mov eax, dword ptr [eax + ebx + 0x14] //0089ab32
        mov edx, dword ptr [edx + ebx + 0x14] //0089ab36
        cmp edx, eax //0089ab3a
        mov ebx, dword ptr [esi + ebx + 0x14] //0089ab3c
        jg L_0089ab44 //0089ab40
        mov edx, eax //0089ab42
L_0089ab44:
        cmp ebx, edx //0089ab44
        mov eax, dword ptr [ebp - 0x14] //0089ab46
        jg L_0089ab4d //0089ab49
        mov ebx, edx //0089ab4b
L_0089ab4d:
        test ebx, ebx //0089ab4d
        je L_0089abee //0089ab4f
        mov esi, dword ptr [ebp + ebx*4 - 0x130] //0089ab55
        mov ecx, dword ptr [esi + 4] //0089ab5c
        lea edx, [ecx + 1] //0089ab5f
        mov eax, dword ptr [esi] //0089ab62
        cmp edx, eax //0089ab64
        jg L_0089ab86 //0089ab66
        add ecx, ecx //0089ab68
        add ecx, ecx //0089ab6a
        add ecx, dword ptr [esi + 8] //0089ab6c
        mov eax, dword ptr [ebp - 0x7c] //0089ab6f
        mov dword ptr [ecx], eax //0089ab72
        mov edx, dword ptr [esi + 4] //0089ab74
        inc edx //0089ab77
        mov dword ptr [esi + 4], edx //0089ab78
        mov eax, dword ptr [ebp + 8] //0089ab7b
        mov eax, dword ptr [eax + 0x14] //0089ab7e
        mov ecx, dword ptr [ebp - 0x7c] //0089ab81
        jmp L_0089abee //0089ab84
L_0089ab86:
        jle L_0089aba2 //0089ab86
        add ecx, 8 //0089ab88
        mov eax, 0x80000001 //0089ab8b
        imul ecx //0089ab90
        add edx, ecx //0089ab92
        sar edx, 2 //0089ab94
        sar ecx, 0x1f //0089ab97
        sub edx, ecx //0089ab9a
        add edx, edx //0089ab9c
        add edx, edx //0089ab9e
        add edx, edx //0089aba0
L_0089aba2:
        mov ecx, dword ptr [esi + 0xc] //0089aba2
        add edx, edx //0089aba5
        add edx, edx //0089aba7
        mov dword ptr [ebp - 0x28], ecx //0089aba9
        mov eax, dword ptr [ecx] //0089abac
        push edx //0089abae
        push dword ptr [esi + 8] //0089abaf
        call dword ptr [eax + 0x20] //0089abb2
        mov ebx, eax //0089abb5
        mov ecx, dword ptr [ebp - 0x28] //0089abb7
        mov edx, dword ptr [ecx] //0089abba
        push ebx //0089abbc
        call dword ptr [edx + 8] //0089abbd
        test ebx, ebx //0089abc0
        je L_0089c324 //0089abc2
        shr eax, 2 //0089abc8
        mov edx, dword ptr [esi + 4] //0089abcb
        mov dword ptr [esi], eax //0089abce
        mov dword ptr [esi + 8], ebx //0089abd0
        add edx, edx //0089abd3
        add edx, edx //0089abd5
        add edx, ebx //0089abd7
        mov eax, dword ptr [ebp - 0x7c] //0089abd9
        mov dword ptr [edx], eax //0089abdc
        mov edx, dword ptr [esi + 4] //0089abde
        inc edx //0089abe1
        mov eax, dword ptr [ebp + 8] //0089abe2
        mov dword ptr [esi + 4], edx //0089abe5
        mov eax, dword ptr [eax + 0x14] //0089abe8
        mov ecx, dword ptr [ebp - 0x7c] //0089abeb
L_0089abee:
        inc ecx //0089abee
        cmp ecx, eax //0089abef
        jge L_0089abfb //0089abf1
        mov dword ptr [ebp - 0x7c], ecx //0089abf3
        jmp L_0089aae1 //0089abf6
L_0089abfb:
        xor ecx, ecx //0089abfb
        mov dword ptr [ebp - 0x7c], 0 //0089abfd
L_0089ac04:
        mov edi, dword ptr [ebp + ecx*4 - 0x12c] //0089ac04
        cmp dword ptr [edi + 4], 0 //0089ac0b
        je L_0089ad34 //0089ac0f
        mov eax, dword ptr [ebp + 0x10] //0089ac15
        mov edx, dword ptr [ebp - 0x2c] //0089ac18
        mov ecx, dword ptr [eax + edx*4] //0089ac1b
        mov ebx, dword ptr [ecx] //0089ac1e
        call dword ptr [ebx + 0x1c] //0089ac20
        mov dword ptr [ebp - 0xec], eax //0089ac23
        mov ecx, dword ptr [ebp - 0x100] //0089ac29
        lea edx, [ecx + 1] //0089ac2f
        mov eax, dword ptr [ebp - 0x104] //0089ac32
        cmp edx, eax //0089ac38
        jg L_0089ac66 //0089ac3a
        add ecx, ecx //0089ac3c
        add ecx, ecx //0089ac3e
        add ecx, dword ptr [ebp - 0xfc] //0089ac40
        mov eax, dword ptr [ebp - 0xec] //0089ac46
        mov dword ptr [ecx], eax //0089ac4c
        mov edx, dword ptr [ebp - 0x100] //0089ac4e
        inc edx //0089ac54
        mov dword ptr [ebp - 0x100], edx //0089ac55
        mov ebx, dword ptr [ebp - 0xfc] //0089ac5b
        jmp L_0089ace4 //0089ac61
L_0089ac66:
        jle L_0089ac82 //0089ac66
        add ecx, 8 //0089ac68
        mov eax, 0x80000001 //0089ac6b
        imul ecx //0089ac70
        add edx, ecx //0089ac72
        sar edx, 2 //0089ac74
        sar ecx, 0x1f //0089ac77
        sub edx, ecx //0089ac7a
        add edx, edx //0089ac7c
        add edx, edx //0089ac7e
        add edx, edx //0089ac80
L_0089ac82:
        mov ecx, dword ptr [ebp - 0xf8] //0089ac82
        add edx, edx //0089ac88
        add edx, edx //0089ac8a
        mov dword ptr [ebp - 0x28], ecx //0089ac8c
        mov eax, dword ptr [ecx] //0089ac8f
        push edx //0089ac91
        push dword ptr [ebp - 0xfc] //0089ac92
        call dword ptr [eax + 0x20] //0089ac98
        mov ebx, eax //0089ac9b
        mov ecx, dword ptr [ebp - 0x28] //0089ac9d
        mov edx, dword ptr [ecx] //0089aca0
        push ebx //0089aca2
        call dword ptr [edx + 8] //0089aca3
        test ebx, ebx //0089aca6
        je L_0089c2e2 //0089aca8
        shr eax, 2 //0089acae
        mov edx, dword ptr [ebp - 0x100] //0089acb1
        mov dword ptr [ebp - 0x104], eax //0089acb7
        mov dword ptr [ebp - 0xfc], ebx //0089acbd
        add edx, edx //0089acc3
        add edx, edx //0089acc5
        add ebx, edx //0089acc7
        mov edx, dword ptr [ebp - 0xec] //0089acc9
        mov dword ptr [ebx], edx //0089accf
        mov ebx, dword ptr [ebp - 0xfc] //0089acd1
        mov edx, dword ptr [ebp - 0x100] //0089acd7
        inc edx //0089acdd
        mov dword ptr [ebp - 0x100], edx //0089acde
L_0089ace4:
        lea esi, [edx - 1] //0089ace4
        mov ecx, dword ptr [ebx + edx*4 - 4] //0089ace7
        mov eax, dword ptr [ecx] //0089aceb
        mov edx, dword ptr [ebp - 0x7c] //0089aced
        inc edx //0089acf0
        mov ebx, dword ptr [ebp - 0x3c] //0089acf1
        push edx //0089acf4
        push ebx //0089acf5
        call dword ptr [eax + 0x34] //0089acf6
        mov eax, dword ptr [ebp - 0x2c] //0089acf9
        cmp esi, eax //0089acfc
        je L_0089ad31 //0089acfe
        xor eax, eax //0089ad00
        cmp dword ptr [edi + 4], 0 //0089ad02
        jle L_0089c2d2 //0089ad06
        add esi, 0x3e8 //0089ad0c
L_0089ad12:
        mov edx, dword ptr [edi + 8] //0089ad12
        mov ecx, dword ptr [edx + eax*4] //0089ad15
        lea ecx, [ecx + ecx*4] //0089ad18
        mov ebx, dword ptr [ebp + 8] //0089ad1b
        mov edx, dword ptr [ebx + 0x18] //0089ad1e
        inc eax //0089ad21
        mov word ptr [edx + ecx*4 + 0x10], si //0089ad22
        cmp eax, dword ptr [edi + 4] //0089ad27
        jl L_0089ad12 //0089ad2a
        jmp L_0089c2da //0089ad2c
L_0089ad31:
        mov ecx, dword ptr [ebp - 0x7c] //0089ad31
L_0089ad34:
        inc ecx //0089ad34
        cmp ecx, 4 //0089ad35
        jge L_0089ad42 //0089ad38
        mov dword ptr [ebp - 0x7c], ecx //0089ad3a
        jmp L_0089ac04 //0089ad3d
L_0089ad42:
        mov eax, dword ptr [ebp - 0x2c] //0089ad42
        inc eax //0089ad45
        mov edx, dword ptr [ebp + 0x14] //0089ad46
        mov dword ptr [ebp - 0x2c], eax //0089ad49
        cmp eax, edx //0089ad4c
        jl L_0089aa92 //0089ad4e
        mov dword ptr [ebp - 0x7c], ecx //0089ad54
L_0089ad57:
        xor eax, eax //0089ad57
        mov edx, dword ptr [ebp + 8] //0089ad59
        mov esi, dword ptr [edx + 0x14] //0089ad5c
        test esi, esi //0089ad5f
        jle L_0089ad8f //0089ad61
L_0089ad63:
        lea ebx, [eax + eax*4] //0089ad63
        mov edx, dword ptr [ebp + 8] //0089ad66
        mov ecx, dword ptr [edx + 0x18] //0089ad69
        movzx edx, word ptr [ecx + ebx*4 + 0x10] //0089ad6c
        cmp edx, 0x3e8 //0089ad71
        jl L_0089ad8a //0089ad77
        add edx, 0xfffffc18 //0089ad79
        mov word ptr [ecx + ebx*4 + 0x10], dx //0089ad7f
        mov edx, dword ptr [ebp + 8] //0089ad84
        mov esi, dword ptr [edx + 0x14] //0089ad87
L_0089ad8a:
        inc eax //0089ad8a
        cmp eax, esi //0089ad8b
        jl L_0089ad63 //0089ad8d
L_0089ad8f:
        mov eax, dword ptr [ebp + 0x18] //0089ad8f
        mov edx, dword ptr [ebp - 0x18] //0089ad92
        mov ecx, dword ptr [ebp + 0x18] //0089ad95
        mov dword ptr [edx + 0x4c], eax //0089ad98
        cmp ecx, -1 //0089ad9b
        je L_0089c2b9 //0089ad9e
L_0089ada4:
        xor esi, esi //0089ada4
        xor ebx, ebx //0089ada6
        cmp dword ptr [ebp - 0x100], 0 //0089ada8
        jle L_0089ade1 //0089adaf
L_0089adb1:
        mov eax, dword ptr [ebp - 0xfc] //0089adb1
        mov ecx, dword ptr [eax + ebx*4] //0089adb7
        mov edx, dword ptr [ecx] //0089adba
        call dword ptr [edx + 0x80] //0089adbc
        test eax, eax //0089adc2
        jl L_0089c2b2 //0089adc4
        mov edx, dword ptr [ebp - 0x18] //0089adca
        mov edx, dword ptr [edx + 0x4c] //0089adcd
        sub edx, eax //0089add0
L_0089add2:
        cmp edx, esi //0089add2
        jle L_0089add8 //0089add4
        mov esi, edx //0089add6
L_0089add8:
        inc ebx //0089add8
        cmp ebx, dword ptr [ebp - 0x100] //0089add9
        jl L_0089adb1 //0089addf
L_0089ade1:
        mov eax, 0x55555556 //0089ade1
        lea ecx, [ebp - 0xe8] //0089ade6
        imul esi //0089adec
        sar esi, 0x1f //0089adee
        sub edx, esi //0089adf1
        xor esi, esi //0089adf3
        test edx, edx //0089adf5
        jge L_0089adfb //0089adf7
        mov edx, esi //0089adf9
L_0089adfb:
        mov dword ptr [ebp - 0x3c], edx //0089adfb
        push dword ptr [raceEditor + 0x4428] //0089adfe
        call lrcTarget_006b0594 //0089ae04
        mov dword ptr [ebp - 4], 7 //0089ae09
        xor eax, eax //0089ae10
        mov dword ptr [ebp - 0x28], eax //0089ae12
        mov eax, dword ptr [ebp - 0x100] //0089ae15
        test eax, eax //0089ae1b
        jle L_0089c2a7 //0089ae1d
L_0089ae23:
        lea ecx, [ebp - 0x184] //0089ae23
        call initBonePalette //0089ae29
        mov dword ptr [ebp - 4], 8 //0089ae2e
        mov ecx, dword ptr [ebp - 0xe4] //0089ae35
        lea edx, [ecx + 1] //0089ae3b
        mov eax, dword ptr [ebp - 0xe8] //0089ae3e
        cmp edx, eax //0089ae44
        jg L_0089aeb7 //0089ae46
        add ecx, ecx //0089ae48
        add ecx, ecx //0089ae4a
        lea eax, [ecx + ecx*8] //0089ae4c
        add eax, dword ptr [ebp - 0xe0] //0089ae4f
        mov edx, dword ptr [ebp - 0x184] //0089ae55
        mov ecx, dword ptr [ebp - 0x180] //0089ae5b
        mov dword ptr [eax], edx //0089ae61
        mov ebx, dword ptr [ebp - 0x17c] //0089ae63
        mov esi, dword ptr [ebp - 0x178] //0089ae69
        mov dword ptr [eax + 4], ecx //0089ae6f
        mov edi, dword ptr [ebp - 0x174] //0089ae72
        mov edx, dword ptr [ebp - 0x170] //0089ae78
        mov dword ptr [eax + 8], ebx //0089ae7e
        mov dword ptr [eax + 0xc], esi //0089ae81
        mov dword ptr [eax + 0x10], edi //0089ae84
        mov dword ptr [eax + 0x14], edx //0089ae87
        mov edx, dword ptr [ebp - 0x16c] //0089ae8a
        mov dword ptr [eax + 0x18], edx //0089ae90
        mov edx, dword ptr [ebp - 0x168] //0089ae93
        mov dword ptr [eax + 0x1c], edx //0089ae99
        mov edx, dword ptr [ebp - 0x164] //0089ae9c
        mov dword ptr [eax + 0x20], edx //0089aea2
        mov edx, dword ptr [ebp - 0xe4] //0089aea5
        inc edx //0089aeab
        mov dword ptr [ebp - 0xe4], edx //0089aeac
        jmp L_0089af84 //0089aeb2
L_0089aeb7:
        jle L_0089aed3 //0089aeb7
        add ecx, 8 //0089aeb9
        mov eax, 0x80000001 //0089aebc
        imul ecx //0089aec1
        add edx, ecx //0089aec3
        sar edx, 2 //0089aec5
        sar ecx, 0x1f //0089aec8
        sub edx, ecx //0089aecb
        add edx, edx //0089aecd
        add edx, edx //0089aecf
        add edx, edx //0089aed1
L_0089aed3:
        mov esi, dword ptr [ebp - 0xdc] //0089aed3
        add edx, edx //0089aed9
        add edx, edx //0089aedb
        lea eax, [edx + edx*8] //0089aedd
        mov edx, dword ptr [esi] //0089aee0
        mov ecx, esi //0089aee2
        push eax //0089aee4
        push dword ptr [ebp - 0xe0] //0089aee5
        call dword ptr [edx + 0x20] //0089aeeb
        mov ebx, eax //0089aeee
        mov edx, dword ptr [esi] //0089aef0
        mov ecx, esi //0089aef2
        push ebx //0089aef4
        call dword ptr [edx + 8] //0089aef5
        mov edx, eax //0089aef8
        test ebx, ebx //0089aefa
        je L_0089c271 //0089aefc
        mov eax, 0x38e38e39 //0089af02
        mul edx //0089af07
        shr edx, 3 //0089af09
        mov dword ptr [ebp - 0xe8], edx //0089af0c
        mov edx, dword ptr [ebp - 0xe4] //0089af12
        mov dword ptr [ebp - 0xe0], ebx //0089af18
        add edx, edx //0089af1e
        add edx, edx //0089af20
        lea edx, [edx + edx*8] //0089af22
        add ebx, edx //0089af25
        mov ecx, dword ptr [ebp - 0x184] //0089af27
        mov esi, dword ptr [ebp - 0x180] //0089af2d
        mov dword ptr [ebx], ecx //0089af33
        mov edi, dword ptr [ebp - 0x17c] //0089af35
        mov edx, dword ptr [ebp - 0x178] //0089af3b
        mov dword ptr [ebx + 4], esi //0089af41
        mov dword ptr [ebx + 8], edi //0089af44
        mov dword ptr [ebx + 0xc], edx //0089af47
        mov edx, dword ptr [ebp - 0x174] //0089af4a
        mov dword ptr [ebx + 0x10], edx //0089af50
        mov edx, dword ptr [ebp - 0x170] //0089af53
        mov dword ptr [ebx + 0x14], edx //0089af59
        mov edx, dword ptr [ebp - 0x16c] //0089af5c
        mov dword ptr [ebx + 0x18], edx //0089af62
        mov edx, dword ptr [ebp - 0x168] //0089af65
        mov dword ptr [ebx + 0x1c], edx //0089af6b
        mov edx, dword ptr [ebp - 0x164] //0089af6e
        mov dword ptr [ebx + 0x20], edx //0089af74
        mov edx, dword ptr [ebp - 0xe4] //0089af77
        inc edx //0089af7d
        mov dword ptr [ebp - 0xe4], edx //0089af7e
L_0089af84:
        lea eax, [ebp - 0x184] //0089af84
        mov dword ptr [ebp - 0xd0], eax //0089af8a
        mov dword ptr [ebp - 4], 9 //0089af90
        mov dword ptr [ebp - 4], 0xa //0089af97
        mov dword ptr [ebp - 4], 0xb //0089af9e
        mov dword ptr [ebp - 0xc8], 0 //0089afa5
        mov dword ptr [ebp - 4], 0xc //0089afaf
        mov ebx, dword ptr [ebp - 0x184] //0089afb6
        mov ecx, dword ptr [ebp - 0xc8] //0089afbc
        test ecx, ecx //0089afc2
        mov dword ptr [ebp - 0x184], ecx //0089afc4
        je L_0089afd1 //0089afca
        call retainObject //0089afcc
L_0089afd1:
        test ebx, ebx //0089afd1
        je L_0089afdc //0089afd3
        mov ecx, ebx //0089afd5
        call releaseObject //0089afd7
L_0089afdc:
        mov dword ptr [ebp - 4], 0xb //0089afdc
        mov ecx, dword ptr [ebp - 0xc8] //0089afe3
        test ecx, ecx //0089afe9
        mov dword ptr [ebp - 0xc8], 0 //0089afeb
        je L_0089affc //0089aff5
        call releaseObject //0089aff7
L_0089affc:
        mov dword ptr [ebp - 4], 0xa //0089affc
        mov eax, dword ptr [ebp - 0x168] //0089b003
        test eax, eax //0089b009
        je L_0089b019 //0089b00b
        mov ecx, dword ptr [ebp - 0x164] //0089b00d
        mov edx, dword ptr [ecx] //0089b013
        push eax //0089b015
        call dword ptr [edx + 0x24] //0089b016
L_0089b019:
        mov dword ptr [ebp - 4], 9 //0089b019
        mov eax, dword ptr [ebp - 0x178] //0089b020
        test eax, eax //0089b026
        je L_0089b036 //0089b028
        mov ecx, dword ptr [ebp - 0x174] //0089b02a
        mov edx, dword ptr [ecx] //0089b030
        push eax //0089b032
        call dword ptr [edx + 0x24] //0089b033
L_0089b036:
        mov dword ptr [ebp - 4], 7 //0089b036
        mov ecx, dword ptr [ebp - 0x184] //0089b03d
        test ecx, ecx //0089b043
        mov dword ptr [ebp - 0x184], 0 //0089b045
        je L_0089b056 //0089b04f
        call releaseObject //0089b051
L_0089b056:
        mov eax, dword ptr [ebp - 0xe4] //0089b056
        lea edx, [eax + eax - 2] //0089b05c
        add edx, edx //0089b060
        lea ebx, [edx + edx*8] //0089b062
        mov eax, dword ptr [ebp - 0x28] //0089b065
        lea esi, [eax + eax] //0089b068
        add ebx, dword ptr [ebp - 0xe0] //0089b06b
        mov edi, dword ptr [ebp - 0xfc] //0089b071
        mov ecx, dword ptr [edi + eax*4] //0089b077
        mov dword ptr [ebp - 0x24], ebx //0089b07a
        mov eax, dword ptr [ecx] //0089b07d
        mov dword ptr [ebp - 0x38], esi //0089b07f
        call dword ptr [eax + 0x1c] //0089b082
        mov dword ptr [ebp - 0xcc], eax //0089b085
        test eax, eax //0089b08b
        je L_0089b09a //0089b08d
        mov ecx, eax //0089b093
        call retainObject //0089b095
L_0089b09a:
        mov dword ptr [ebp - 4], 0xd //0089b09a
        mov eax, ebx //0089b0a1
        mov ebx, dword ptr [eax] //0089b0a3
        mov ecx, dword ptr [ebp - 0xcc] //0089b0a5
        mov dword ptr [eax], ecx //0089b0ab
        test ecx, ecx //0089b0ad
        je L_0089b0b6 //0089b0af
        call retainObject //0089b0b1
L_0089b0b6:
        test ebx, ebx //0089b0b6
        je L_0089b0c1 //0089b0b8
        mov ecx, ebx //0089b0ba
        call releaseObject //0089b0bc
L_0089b0c1:
        mov dword ptr [ebp - 4], 7 //0089b0c1
        mov ecx, dword ptr [ebp - 0xcc] //0089b0c8
        test ecx, ecx //0089b0ce
        mov dword ptr [ebp - 0xcc], 0 //0089b0d0
        je L_0089b0e1 //0089b0da
        call releaseObject //0089b0dc
L_0089b0e1:
        xor ebx, ebx //0089b0e1
        xor eax, eax //0089b0e3
        mov edx, dword ptr [ebp + 8] //0089b0e5
        mov dword ptr [ebp - 0x40], eax //0089b0e8
        mov ecx, dword ptr [edx + 0x14] //0089b0eb
        test ecx, ecx //0089b0ee
        jle L_0089b4cc //0089b0f0
L_0089b0f6:
        mov eax, dword ptr [ebp - 0x40] //0089b0f6
        lea edx, [eax + eax*4] //0089b0f9
        lea eax, [edx + edx] //0089b0fc
        mov dword ptr [ebp - 0x30], edx //0089b0ff
        add eax, eax //0089b102
        mov esi, dword ptr [ebp + 8] //0089b104
        mov edi, dword ptr [esi + 0x18] //0089b107
        add eax, edi //0089b10a
        mov edx, dword ptr [ebp - 0x28] //0089b10c
        mov dword ptr [ebp - 0x2c], edi //0089b10f
        mov dword ptr [ebp - 0x44], eax //0089b112
        movzx eax, word ptr [eax + 0x10] //0089b115
        cmp eax, edx //0089b119
        jne L_0089b4bd //0089b11b
        mov edi, ebx //0089b121
        xor esi, esi //0089b123
L_0089b125:
        mov eax, dword ptr [ebp - 0x44] //0089b125
        mov edx, dword ptr [eax + esi*4] //0089b128
        add edx, edx //0089b12b
        add edx, edx //0089b12d
        lea eax, [edx + edx] //0089b12f
        add eax, eax //0089b132
        add eax, eax //0089b134
        sub eax, edx //0089b136
        mov ecx, dword ptr [ebp - 0x24] //0089b138
        add eax, dword ptr [ebp - 0x60] //0089b13b
        push 0 //0089b13e
        push eax //0089b140
        call raceMethod_0089c56c //0089b141
        add edi, eax //0089b146
        inc esi //0089b148
        cmp esi, 3 //0089b149
        jl L_0089b125 //0089b14c
        mov eax, dword ptr [ebp - 0x3c] //0089b14e
        test eax, eax //0089b151
        je L_0089b476 //0089b153
        cmp edi, eax //0089b159
        jl L_0089b476 //0089b15b
        mov eax, dword ptr [ebp - 0xfc] //0089b161
        mov edx, dword ptr [ebp - 0x38] //0089b167
        mov ecx, dword ptr [eax + edx*2] //0089b16a
        mov esi, dword ptr [ecx] //0089b16d
        lea ebx, [ebp - 0x160] //0089b16f
        push ebx //0089b175
        call dword ptr [esi + 0x84] //0089b176
        mov dword ptr [ebp - 4], 0xe //0089b17c
        lea eax, [ebp - 0x160] //0089b183
        mov dword ptr [ebp - 0x130], eax //0089b189
        mov dword ptr [ebp - 4], 0xf //0089b18f
        mov dword ptr [ebp - 4], 7 //0089b196
        mov eax, dword ptr [ebp - 0x158] //0089b19d
        test eax, eax //0089b1a3
        je L_0089b1b3 //0089b1a5
        mov ecx, dword ptr [ebp - 0x154] //0089b1a7
        mov edx, dword ptr [ecx] //0089b1ad
        push eax //0089b1af
        call dword ptr [edx + 0x24] //0089b1b0
L_0089b1b3:
        lea ecx, [ebp - 0x1ac] //0089b1b3
        call initBonePalette //0089b1b9
        mov dword ptr [ebp - 4], 0x10 //0089b1be
        mov ecx, dword ptr [ebp - 0xe4] //0089b1c5
        lea edx, [ecx + 1] //0089b1cb
        mov eax, dword ptr [ebp - 0xe8] //0089b1ce
        cmp edx, eax //0089b1d4
        jg L_0089b247 //0089b1d6
        add ecx, ecx //0089b1d8
        add ecx, ecx //0089b1da
        lea eax, [ecx + ecx*8] //0089b1dc
        add eax, dword ptr [ebp - 0xe0] //0089b1df
        mov edx, dword ptr [ebp - 0x1ac] //0089b1e5
        mov ecx, dword ptr [ebp - 0x1a8] //0089b1eb
        mov dword ptr [eax], edx //0089b1f1
        mov ebx, dword ptr [ebp - 0x1a4] //0089b1f3
        mov esi, dword ptr [ebp - 0x1a0] //0089b1f9
        mov dword ptr [eax + 4], ecx //0089b1ff
        mov edi, dword ptr [ebp - 0x19c] //0089b202
        mov edx, dword ptr [ebp - 0x198] //0089b208
        mov dword ptr [eax + 8], ebx //0089b20e
        mov dword ptr [eax + 0xc], esi //0089b211
        mov dword ptr [eax + 0x10], edi //0089b214
        mov dword ptr [eax + 0x14], edx //0089b217
        mov edx, dword ptr [ebp - 0x194] //0089b21a
        mov dword ptr [eax + 0x18], edx //0089b220
        mov edx, dword ptr [ebp - 0x190] //0089b223
        mov dword ptr [eax + 0x1c], edx //0089b229
        mov edx, dword ptr [ebp - 0x18c] //0089b22c
        mov dword ptr [eax + 0x20], edx //0089b232
        mov edx, dword ptr [ebp - 0xe4] //0089b235
        inc edx //0089b23b
        mov dword ptr [ebp - 0xe4], edx //0089b23c
        jmp L_0089b31d //0089b242
L_0089b247:
        jle L_0089b263 //0089b247
        add ecx, 8 //0089b249
        mov eax, 0x80000001 //0089b24c
        imul ecx //0089b251
        add edx, ecx //0089b253
        sar edx, 2 //0089b255
        sar ecx, 0x1f //0089b258
        sub edx, ecx //0089b25b
        add edx, edx //0089b25d
        add edx, edx //0089b25f
        add edx, edx //0089b261
L_0089b263:
        mov ebx, dword ptr [ebp - 0xdc] //0089b263
        add edx, edx //0089b269
        add edx, edx //0089b26b
        lea eax, [edx + edx*8] //0089b26d
        mov edx, dword ptr [ebx] //0089b270
        mov ecx, ebx //0089b272
        push eax //0089b274
        push dword ptr [ebp - 0xe0] //0089b275
        call dword ptr [edx + 0x20] //0089b27b
        mov dword ptr [ebp - 0x34], eax //0089b27e
        mov edx, dword ptr [ebx] //0089b281
        mov ecx, ebx //0089b283
        push eax //0089b285
        call dword ptr [edx + 8] //0089b286
        mov ecx, eax //0089b289
        mov edx, dword ptr [ebp - 0x34] //0089b28b
        test edx, edx //0089b28e
        je L_0089c23b //0089b290
        mov eax, 0x38e38e39 //0089b296
        mul ecx //0089b29b
        shr edx, 3 //0089b29d
        mov ecx, dword ptr [ebp - 0x34] //0089b2a0
        mov dword ptr [ebp - 0xe8], edx //0089b2a3
        mov eax, dword ptr [ebp - 0xe4] //0089b2a9
        mov dword ptr [ebp - 0xe0], ecx //0089b2af
        add eax, eax //0089b2b5
        add eax, eax //0089b2b7
        lea edx, [eax + eax*8] //0089b2b9
        mov eax, ecx //0089b2bc
        add eax, edx //0089b2be
        mov ecx, dword ptr [ebp - 0x1ac] //0089b2c0
        mov dword ptr [eax], ecx //0089b2c6
        mov ebx, dword ptr [ebp - 0x1a8] //0089b2c8
        mov esi, dword ptr [ebp - 0x1a4] //0089b2ce
        mov dword ptr [eax + 4], ebx //0089b2d4
        mov edi, dword ptr [ebp - 0x1a0] //0089b2d7
        mov edx, dword ptr [ebp - 0x19c] //0089b2dd
        mov dword ptr [eax + 8], esi //0089b2e3
        mov dword ptr [eax + 0xc], edi //0089b2e6
        mov dword ptr [eax + 0x10], edx //0089b2e9
        mov edx, dword ptr [ebp - 0x198] //0089b2ec
        mov dword ptr [eax + 0x14], edx //0089b2f2
        mov edx, dword ptr [ebp - 0x194] //0089b2f5
        mov dword ptr [eax + 0x18], edx //0089b2fb
        mov edx, dword ptr [ebp - 0x190] //0089b2fe
        mov dword ptr [eax + 0x1c], edx //0089b304
        mov edx, dword ptr [ebp - 0x18c] //0089b307
        mov dword ptr [eax + 0x20], edx //0089b30d
        mov eax, dword ptr [ebp - 0xe4] //0089b310
        inc eax //0089b316
        mov dword ptr [ebp - 0xe4], eax //0089b317
L_0089b31d:
        lea eax, [ebp - 0x1ac] //0089b31d
        mov dword ptr [ebp - 0xf0], eax //0089b323
        mov dword ptr [ebp - 4], 0x11 //0089b329
        mov dword ptr [ebp - 4], 0x12 //0089b330
        mov dword ptr [ebp - 4], 0x13 //0089b337
        mov dword ptr [ebp - 0xd4], 0 //0089b33e
        mov dword ptr [ebp - 4], 0x14 //0089b348
        mov ebx, dword ptr [ebp - 0x1ac] //0089b34f
        mov ecx, dword ptr [ebp - 0xd4] //0089b355
        test ecx, ecx //0089b35b
        mov dword ptr [ebp - 0x1ac], ecx //0089b35d
        je L_0089b36a //0089b363
        call retainObject //0089b365
L_0089b36a:
        test ebx, ebx //0089b36a
        je L_0089b375 //0089b36c
        mov ecx, ebx //0089b36e
        call releaseObject //0089b370
L_0089b375:
        mov dword ptr [ebp - 4], 0x13 //0089b375
        mov ecx, dword ptr [ebp - 0xd4] //0089b37c
        test ecx, ecx //0089b382
        mov dword ptr [ebp - 0xd4], 0 //0089b384
        je L_0089b395 //0089b38e
        call releaseObject //0089b390
L_0089b395:
        mov dword ptr [ebp - 4], 0x12 //0089b395
        mov eax, dword ptr [ebp - 0x190] //0089b39c
        test eax, eax //0089b3a2
        je L_0089b3b2 //0089b3a4
        mov ecx, dword ptr [ebp - 0x18c] //0089b3a6
        mov edx, dword ptr [ecx] //0089b3ac
        push eax //0089b3ae
        call dword ptr [edx + 0x24] //0089b3af
L_0089b3b2:
        mov dword ptr [ebp - 4], 0x11 //0089b3b2
        mov eax, dword ptr [ebp - 0x1a0] //0089b3b9
        test eax, eax //0089b3bf
        je L_0089b3cf //0089b3c1
        mov ecx, dword ptr [ebp - 0x19c] //0089b3c3
        mov edx, dword ptr [ecx] //0089b3c9
        push eax //0089b3cb
        call dword ptr [edx + 0x24] //0089b3cc
L_0089b3cf:
        mov dword ptr [ebp - 4], 7 //0089b3cf
        mov ecx, dword ptr [ebp - 0x1ac] //0089b3d6
        test ecx, ecx //0089b3dc
        mov dword ptr [ebp - 0x1ac], 0 //0089b3de
        je L_0089b3ef //0089b3e8
        call releaseObject //0089b3ea
L_0089b3ef:
        mov eax, dword ptr [ebp - 0xe4] //0089b3ef
        lea edx, [eax + eax - 2] //0089b3f5
        add edx, edx //0089b3f9
        lea ebx, [edx + edx*8] //0089b3fb
        mov esi, dword ptr [ebp - 0xfc] //0089b3fe
        mov edi, dword ptr [ebp - 0x38] //0089b404
        add ebx, dword ptr [ebp - 0xe0] //0089b407
        mov ecx, dword ptr [esi + edi*2] //0089b40d
        mov eax, dword ptr [ecx] //0089b410
        mov dword ptr [ebp - 0x24], ebx //0089b412
        call dword ptr [eax + 0x1c] //0089b415
        mov dword ptr [ebp - 0xd8], eax //0089b418
        test eax, eax //0089b41e
        je L_0089b42d //0089b420
        mov ecx, eax //0089b426
        call retainObject //0089b428
L_0089b42d:
        mov dword ptr [ebp - 4], 0x15 //0089b42d
        mov eax, ebx //0089b434
        mov ebx, dword ptr [eax] //0089b436
        mov ecx, dword ptr [ebp - 0xd8] //0089b438
        mov dword ptr [eax], ecx //0089b43e
        test ecx, ecx //0089b440
        je L_0089b449 //0089b442
        call retainObject //0089b444
L_0089b449:
        test ebx, ebx //0089b449
        je L_0089b454 //0089b44b
        mov ecx, ebx //0089b44d
        call releaseObject //0089b44f
L_0089b454:
        mov dword ptr [ebp - 4], 7 //0089b454
        mov ecx, dword ptr [ebp - 0xd8] //0089b45b
        test ecx, ecx //0089b461
        mov dword ptr [ebp - 0xd8], 0 //0089b463
        je L_0089b474 //0089b46d
        call releaseObject //0089b46f
L_0089b474:
        xor ebx, ebx //0089b474
L_0089b476:
        xor esi, esi //0089b476
L_0089b478:
        mov eax, dword ptr [ebp - 0x44] //0089b478
        mov edx, dword ptr [eax + esi*4] //0089b47b
        add edx, edx //0089b47e
        add edx, edx //0089b480
        lea edi, [edx + edx] //0089b482
        add edi, edi //0089b485
        add edi, edi //0089b487
        sub edi, edx //0089b489
        mov ecx, dword ptr [ebp - 0x24] //0089b48b
        add edi, dword ptr [ebp - 0x60] //0089b48e
        push 1 //0089b491
        push edi //0089b493
        call raceMethod_0089c56c //0089b494
        add ebx, eax //0089b499
        inc esi //0089b49b
        cmp esi, 3 //0089b49c
        jl L_0089b478 //0089b49f
        mov eax, dword ptr [ebp - 0xe4] //0089b4a1
        add eax, 0x3e7 //0089b4a7
        mov edx, dword ptr [ebp - 0x2c] //0089b4ac
        mov ecx, dword ptr [ebp - 0x30] //0089b4af
        mov esi, dword ptr [ebp + 8] //0089b4b2
        mov word ptr [edx + ecx*4 + 0x10], ax //0089b4b5
        mov ecx, dword ptr [esi + 0x14] //0089b4ba
L_0089b4bd:
        mov eax, dword ptr [ebp - 0x40] //0089b4bd
        inc eax //0089b4c0
        cmp eax, ecx //0089b4c1
        mov dword ptr [ebp - 0x40], eax //0089b4c3
        jl L_0089b0f6 //0089b4c6
L_0089b4cc:
        mov edx, dword ptr [ebp - 0x28] //0089b4cc
        inc edx //0089b4cf
        mov eax, dword ptr [ebp - 0x100] //0089b4d0
        mov dword ptr [ebp - 0x28], edx //0089b4d6
        cmp edx, eax //0089b4d9
        jl L_0089ae23 //0089b4db
L_0089b4e1:
        xor edx, edx //0089b4e1
        test ecx, ecx //0089b4e3
        jle L_0089b517 //0089b4e5
L_0089b4e7:
        lea esi, [edx + edx*4] //0089b4e7
        mov eax, dword ptr [ebp + 8] //0089b4ea
        mov ebx, dword ptr [eax + 0x18] //0089b4ed
        movzx eax, word ptr [ebx + esi*4 + 0x10] //0089b4f0
        cmp eax, 0x3e8 //0089b4f5
        jl L_0089b50c //0089b4fa
        add eax, 0xfffffc18 //0089b4fc
        mov word ptr [ebx + esi*4 + 0x10], ax //0089b501
        mov eax, dword ptr [ebp + 8] //0089b506
        mov ecx, dword ptr [eax + 0x14] //0089b509
L_0089b50c:
        inc edx //0089b50c
        cmp edx, ecx //0089b50d
        jl L_0089b4e7 //0089b50f
        mov eax, dword ptr [ebp - 0x100] //0089b511
L_0089b517:
        xor ebx, ebx //0089b517
        test eax, eax //0089b519
        jle L_0089c230 //0089b51b
        mov edx, dword ptr [ebp - 0xfc] //0089b521
L_0089b527:
        mov ecx, dword ptr [edx + ebx*4] //0089b527
        cmp dword ptr [ecx + 4], 0 //0089b52a
        je L_0089b543 //0089b52e
        call releaseObject //0089b530
        mov edx, dword ptr [ebp - 0xfc] //0089b535
        mov eax, dword ptr [ebp - 0x100] //0089b53b
        jmp L_0089b559 //0089b541
L_0089b543:
        test ecx, ecx //0089b543
        je L_0089b559 //0089b545
        mov eax, dword ptr [ecx] //0089b547
        push 1 //0089b549
        call dword ptr [eax] //0089b54b
        mov edx, dword ptr [ebp - 0xfc] //0089b54d
        mov eax, dword ptr [ebp - 0x100] //0089b553
L_0089b559:
        inc ebx //0089b559
        cmp ebx, eax //0089b55a
        jl L_0089b527 //0089b55c
L_0089b55e:
        test edx, edx //0089b55e
        je L_0089b56e //0089b560
        mov ecx, dword ptr [ebp - 0xf8] //0089b562
        mov eax, dword ptr [ecx] //0089b568
        push edx //0089b56a
        call dword ptr [eax + 0x24] //0089b56b
L_0089b56e:
        xor esi, esi //0089b56e
        mov eax, dword ptr [ebp - 0xe4] //0089b570
        mov edx, dword ptr [ebp + 8] //0089b576
        mov dword ptr [ebp - 0xfc], esi //0089b579
        mov edx, dword ptr [edx + 0x14] //0089b57f
        test edx, edx //0089b582
        mov dword ptr [ebp - 0x100], esi //0089b584
        mov dword ptr [ebp - 0x104], esi //0089b58a
        mov dword ptr [ebp - 0x44], eax //0089b590
        mov esi, 0 //0089b593
        jle L_0089b5c3 //0089b598
L_0089b59a:
        lea ebx, [esi + esi*4] //0089b59a
        mov ecx, dword ptr [ebp + 8] //0089b59d
        mov ecx, dword ptr [ecx + 0x18] //0089b5a0
        movzx eax, word ptr [ecx + ebx*4 + 0x10] //0089b5a3
        mov edi, dword ptr [ebp - 0x44] //0089b5a8
        cmp eax, edi //0089b5ab
        jl L_0089b5be //0089b5ad
        xor edx, edx //0089b5af
        idiv edi //0089b5b1
        mov word ptr [ecx + ebx*4 + 0x10], dx //0089b5b3
        mov ecx, dword ptr [ebp + 8] //0089b5b8
        mov edx, dword ptr [ecx + 0x14] //0089b5bb
L_0089b5be:
        inc esi //0089b5be
        cmp esi, edx //0089b5bf
        jl L_0089b59a //0089b5c1
L_0089b5c3:
        mov edx, dword ptr [raceEditor + 0x4428] //0089b5c3
        mov eax, 0 //0089b5c9
        mov dword ptr [ebp - 0xbc], eax //0089b5ce
        mov dword ptr [ebp - 0xc0], eax //0089b5d4
        mov dword ptr [ebp - 0xc4], eax //0089b5da
        mov dword ptr [ebp - 0xb8], edx //0089b5e0
        mov dword ptr [ebp - 4], 0x16 //0089b5e6
        xor eax, eax //0089b5ed
        cmp dword ptr [ebp - 0xe4], 0 //0089b5ef
        mov dword ptr [ebp - 0x34], eax //0089b5f6
        jle L_0089ba3c //0089b5f9
L_0089b5ff:
        mov esi, dword ptr [ebp - 0x34] //0089b5ff
        lea eax, [esi + esi] //0089b602
        add eax, eax //0089b605
        lea edx, [eax + eax*8] //0089b607
        mov ecx, dword ptr [ebp - 0xe0] //0089b60a
        mov esi, dword ptr [ebp - 0x64] //0089b610
        mov dword ptr [ebp - 0x24], edx //0089b613
        cmp esi, dword ptr [edx + ecx + 0x14] //0089b616
        mov dword ptr [ebp - 0x38], ecx //0089b61a
        jg L_0089b62a //0089b61d
        mov edx, ecx //0089b61f
        mov eax, dword ptr [ebp - 0x24] //0089b621
        mov dword ptr [eax + edx + 0x18], esi //0089b624
        jmp L_0089b667 //0089b628
L_0089b62a:
        mov edi, ecx //0089b62a
        mov ebx, edx //0089b62c
        mov ecx, dword ptr [ebx + edi + 0x20] //0089b62e
        mov dword ptr [ebp - 0x3c], ecx //0089b632
        lea edx, [esi + esi] //0089b635
        add edx, edx //0089b638
        mov eax, dword ptr [ecx] //0089b63a
        push edx //0089b63c
        push dword ptr [ebx + edi + 0x1c] //0089b63d
        call dword ptr [eax + 0x20] //0089b641
        mov ebx, eax //0089b644
        mov ecx, dword ptr [ebp - 0x3c] //0089b646
        mov edx, dword ptr [ecx] //0089b649
        push ebx //0089b64b
        call dword ptr [edx + 8] //0089b64c
        test ebx, ebx //0089b64f
        je L_0089b667 //0089b651
        mov ecx, edi //0089b653
        mov edx, dword ptr [ebp - 0x24] //0089b655
        shr eax, 2 //0089b658
        mov dword ptr [edx + ecx + 0x18], esi //0089b65b
        mov dword ptr [edx + ecx + 0x14], eax //0089b65f
        mov dword ptr [edx + ecx + 0x1c], ebx //0089b663
L_0089b667:
        xor eax, eax //0089b667
        mov edx, dword ptr [ebp + 8] //0089b669
        mov dword ptr [ebp - 0x28], eax //0089b66c
        mov eax, dword ptr [edx + 0x14] //0089b66f
        test eax, eax //0089b672
        jle L_0089ba29 //0089b674
L_0089b67a:
        mov edx, dword ptr [ebp - 0x28] //0089b67a
        lea ebx, [edx + edx*4] //0089b67d
        add ebx, ebx //0089b680
        add ebx, ebx //0089b682
        mov ecx, dword ptr [ebp + 8] //0089b684
        mov edi, dword ptr [ebp - 0x34] //0089b687
        add ebx, dword ptr [ecx + 0x18] //0089b68a
        movzx esi, word ptr [ebx + 0x10] //0089b68d
        cmp esi, edi //0089b691
        mov dword ptr [ebp - 0x2c], ebx //0089b693
        je L_0089b6a8 //0089b696
L_0089b698:
        mov edx, dword ptr [ebp - 0x28] //0089b698
        inc edx //0089b69b
        cmp edx, eax //0089b69c
        mov dword ptr [ebp - 0x28], edx //0089b69e
        jl L_0089b67a //0089b6a1
        jmp L_0089ba29 //0089b6a3
L_0089b6a8:
        xor eax, eax //0089b6a8
        mov dword ptr [ebp - 0x30], eax //0089b6aa
L_0089b6ad:
        mov eax, dword ptr [ebp - 0x2c] //0089b6ad
        mov edx, dword ptr [ebp - 0x30] //0089b6b0
        mov ecx, dword ptr [eax + edx*4] //0089b6b3
        add ecx, ecx //0089b6b6
        add ecx, ecx //0089b6b8
        lea ebx, [ecx + ecx] //0089b6ba
        add ebx, ebx //0089b6bd
        add ebx, ebx //0089b6bf
        sub ebx, ecx //0089b6c1
        mov dword ptr [ebp - 0x40], ebx //0089b6c3
        mov esi, dword ptr [ebp - 0x60] //0089b6c6
        movzx edx, byte ptr [ebx + esi + 0x10] //0089b6c9
        mov dword ptr [ebp - 0x3c], esi //0089b6ce
        xor eax, eax //0089b6d1
        mov ecx, dword ptr [ebp - 0x38] //0089b6d3
        mov edi, dword ptr [ebp - 0x24] //0089b6d6
        mov ecx, dword ptr [edi + ecx + 8] //0089b6d9
        test ecx, ecx //0089b6dd
        mov dword ptr [ebp - 0x14], ecx //0089b6df
        jle L_0089b6fd //0089b6e2
        mov ebx, dword ptr [ebp - 0x38] //0089b6e4
        mov ecx, edi //0089b6e7
        mov ebx, dword ptr [ecx + ebx + 0xc] //0089b6e9
L_0089b6ed:
        movzx ecx, byte ptr [ebx + eax] //0089b6ed
        cmp ecx, edx //0089b6f1
        je L_0089b702 //0089b6f3
        inc eax //0089b6f5
        mov ecx, dword ptr [ebp - 0x14] //0089b6f6
        cmp eax, ecx //0089b6f9
        jl L_0089b6ed //0089b6fb
L_0089b6fd:
        mov eax, 0xffffffff //0089b6fd
L_0089b702:
        mov ebx, dword ptr [ebp - 0x3c] //0089b702
        mov edx, dword ptr [ebp - 0x40] //0089b705
        movzx edx, byte ptr [edx + ebx + 0x11] //0089b708
        xor ebx, ebx //0089b70d
        mov ecx, dword ptr [ebp - 0x14] //0089b70f
        test ecx, ecx //0089b712
        jle L_0089b730 //0089b714
        mov esi, dword ptr [ebp - 0x38] //0089b716
        mov ecx, dword ptr [ebp - 0x24] //0089b719
        mov esi, dword ptr [ecx + esi + 0xc] //0089b71c
L_0089b720:
        movzx ecx, byte ptr [esi + ebx] //0089b720
        cmp ecx, edx //0089b724
        je L_0089b735 //0089b726
        inc ebx //0089b728
        mov ecx, dword ptr [ebp - 0x14] //0089b729
        cmp ebx, ecx //0089b72c
        jl L_0089b720 //0089b72e
L_0089b730:
        mov ebx, 0xffffffff //0089b730
L_0089b735:
        mov edx, dword ptr [ebp - 0x3c] //0089b735
        mov ecx, dword ptr [ebp - 0x40] //0089b738
        movzx esi, byte ptr [ecx + edx + 0x12] //0089b73b
        mov dword ptr [ebp - 0x20], esi //0089b740
        xor ecx, ecx //0089b743
        mov edi, dword ptr [ebp - 0x14] //0089b745
        test edi, edi //0089b748
        jle L_0089b769 //0089b74a
        mov esi, dword ptr [ebp - 0x38] //0089b74c
        mov edx, dword ptr [ebp - 0x24] //0089b74f
        mov edx, dword ptr [edx + esi + 0xc] //0089b752
L_0089b756:
        movzx esi, byte ptr [edx + ecx] //0089b756
        mov edi, dword ptr [ebp - 0x20] //0089b75a
        cmp esi, edi //0089b75d
        je L_0089b76e //0089b75f
        inc ecx //0089b761
        mov esi, dword ptr [ebp - 0x14] //0089b762
        cmp ecx, esi //0089b765
        jl L_0089b756 //0089b767
L_0089b769:
        mov ecx, 0xffffffff //0089b769
L_0089b76e:
        mov esi, dword ptr [ebp - 0x3c] //0089b76e
        mov edx, dword ptr [ebp - 0x40] //0089b771
        movzx edi, byte ptr [edx + esi + 0x13] //0089b774
        mov dword ptr [ebp - 0x20], edi //0089b779
        xor edx, edx //0089b77c
        mov esi, dword ptr [ebp - 0x14] //0089b77e
        test esi, esi //0089b781
        jle L_0089b7a8 //0089b783
        mov edi, dword ptr [ebp - 0x38] //0089b785
        mov esi, dword ptr [ebp - 0x24] //0089b788
        mov esi, dword ptr [esi + edi + 0xc] //0089b78b
        mov dword ptr [ebp - 0x1c], esi //0089b78f
L_0089b792:
        mov esi, dword ptr [ebp - 0x1c] //0089b792
        movzx edi, byte ptr [esi + edx] //0089b795
        mov esi, dword ptr [ebp - 0x20] //0089b799
        cmp edi, esi //0089b79c
        je L_0089b7ad //0089b79e
        inc edx //0089b7a0
        mov esi, dword ptr [ebp - 0x14] //0089b7a1
        cmp edx, esi //0089b7a4
        jl L_0089b792 //0089b7a6
L_0089b7a8:
        mov edx, 0xffffffff //0089b7a8
L_0089b7ad:
        movzx ecx, cl //0089b7ad
        shl ebx, 8 //0089b7b0
        and ebx, 0xff00 //0089b7b3
        or ecx, ebx //0089b7b9
        movzx ebx, cx //0089b7bb
        shl eax, 0x10 //0089b7be
        and eax, 0xff0000 //0089b7c1
        or ebx, eax //0089b7c6
        and ebx, 0xffffff //0089b7c8
        shl edx, 0x18 //0089b7ce
        or ebx, edx //0089b7d1
        mov edx, dword ptr [ebp - 0x3c] //0089b7d3
        mov dword ptr [ebp - 0x84], ebx //0089b7d6
        mov eax, dword ptr [ebp - 0x40] //0089b7dc
        fld dword ptr [eax + edx] //0089b7df
        fmul dword ptr [raceFactor_255_0f] //0089b7e2
        fstp dword ptr [ebp - 0x88] //0089b7e8
        fld dword ptr [ebp - 0x88] //0089b7ee
        fistp dword ptr [ebp - 0xa8] //0089b7f4
        mov eax, dword ptr [ebp - 0xa8] //0089b7fa
        mov ecx, dword ptr [ebp - 0x3c] //0089b800
        mov edx, dword ptr [ebp - 0x40] //0089b803
        mov byte ptr [ebp - 0x7e], al //0089b806
        fld dword ptr [edx + ecx] //0089b809
        fadd dword ptr [edx + ecx + 4] //0089b80c
        fmul dword ptr [raceFactor_255_0f] //0089b810
        fstp dword ptr [ebp - 0x90] //0089b816
        fld dword ptr [ebp - 0x90] //0089b81c
        fistp dword ptr [ebp - 0xac] //0089b822
        mov eax, dword ptr [ebp - 0xac] //0089b828
        mov ecx, dword ptr [ebp - 0x3c] //0089b82e
        mov edx, dword ptr [ebp - 0x40] //0089b831
        mov byte ptr [ebp - 0x7f], al //0089b834
        fld dword ptr [edx + ecx] //0089b837
        fadd dword ptr [edx + ecx + 4] //0089b83a
        fadd dword ptr [edx + ecx + 8] //0089b83e
        fmul dword ptr [raceFactor_255_0f] //0089b842
        fstp dword ptr [ebp - 0x98] //0089b848
        fld dword ptr [ebp - 0x98] //0089b84e
        fistp dword ptr [ebp - 0xb0] //0089b854
        mov eax, dword ptr [ebp - 0xb0] //0089b85a
        mov ecx, dword ptr [ebp - 0x3c] //0089b860
        mov edx, dword ptr [ebp - 0x40] //0089b863
        mov byte ptr [ebp - 0x80], al //0089b866
        fld dword ptr [edx + ecx] //0089b869
        fadd dword ptr [edx + ecx + 4] //0089b86c
        fadd dword ptr [edx + ecx + 8] //0089b870
        fadd dword ptr [edx + ecx + 0xc] //0089b874
        fmul dword ptr [raceFactor_255_0f] //0089b878
        fstp dword ptr [ebp - 0xa0] //0089b87e
        fld dword ptr [ebp - 0xa0] //0089b884
        fistp dword ptr [ebp - 0xb4] //0089b88a
        mov eax, dword ptr [ebp - 0xb4] //0089b890
        movzx edx, byte ptr [ebp - 0x80] //0089b896
        sub eax, edx //0089b89a
        mov byte ptr [ebp - 0x7d], al //0089b89c
        movzx ecx, byte ptr [ebp - 0x7f] //0089b89f
        sub edx, ecx //0089b8a3
        mov byte ptr [ebp - 0x80], dl //0089b8a5
        movzx esi, byte ptr [ebp - 0x7e] //0089b8a8
        sub ecx, esi //0089b8ac
        mov byte ptr [ebp - 0x7f], cl //0089b8ae
        xor ebx, ebx //0089b8b1
        mov ecx, dword ptr [ebp - 0xc0] //0089b8b3
        test ecx, ecx //0089b8b9
        jle L_0089b8f6 //0089b8bb
        mov edx, dword ptr [ebp - 0xbc] //0089b8bd
        mov eax, dword ptr [ebp - 0x84] //0089b8c3
        mov esi, dword ptr [ebp - 0x80] //0089b8c9
        mov dword ptr [ebp - 0x3c], esi //0089b8cc
L_0089b8cf:
        lea edi, [ebx + ebx] //0089b8cf
        cmp eax, dword ptr [edx + ebx*8] //0089b8d2
        je L_0089b8db //0089b8d5
        xor esi, esi //0089b8d7
        jmp L_0089b8ed //0089b8d9
L_0089b8db:
        mov esi, dword ptr [ebp - 0x3c] //0089b8db
        cmp esi, dword ptr [edx + edi*4 + 4] //0089b8de
        jne L_0089b8eb //0089b8e2
        mov esi, 1 //0089b8e4
        jmp L_0089b8ed //0089b8e9
L_0089b8eb:
        xor esi, esi //0089b8eb
L_0089b8ed:
        test esi, esi //0089b8ed
        jne L_0089b8fb //0089b8ef
        inc ebx //0089b8f1
        cmp ebx, ecx //0089b8f2
        jl L_0089b8cf //0089b8f4
L_0089b8f6:
        mov ebx, 0xffffffff //0089b8f6
L_0089b8fb:
        test ebx, ebx //0089b8fb
        jl L_0089b92d //0089b8fd
L_0089b8ff:
        mov edx, dword ptr [ebp - 0x2c] //0089b8ff
        mov eax, dword ptr [ebp - 0x30] //0089b902
        mov edx, dword ptr [edx + eax*4] //0089b905
        mov esi, dword ptr [ebp - 0x38] //0089b908
        mov ecx, dword ptr [ebp - 0x24] //0089b90b
        mov edi, dword ptr [ecx + esi + 0x1c] //0089b90e
        mov dword ptr [edi + edx*4], ebx //0089b912
        inc eax //0089b915
        cmp eax, 3 //0089b916
        mov dword ptr [ebp - 0x30], eax //0089b919
        jl L_0089b6ad //0089b91c
        mov eax, dword ptr [ebp + 8] //0089b922
        mov eax, dword ptr [eax + 0x14] //0089b925
        jmp L_0089b698 //0089b928
L_0089b92d:
        mov ebx, ecx //0089b92d
        lea edx, [ecx + 1] //0089b92f
        mov eax, dword ptr [ebp - 0xc4] //0089b932
        cmp edx, eax //0089b938
        jg L_0089b965 //0089b93a
        add ecx, ecx //0089b93c
        add ecx, ecx //0089b93e
        add ecx, ecx //0089b940
        add ecx, dword ptr [ebp - 0xbc] //0089b942
        mov eax, dword ptr [ebp - 0x84] //0089b948
        mov edx, dword ptr [ebp - 0x80] //0089b94e
        mov dword ptr [ecx], eax //0089b951
        mov dword ptr [ecx + 4], edx //0089b953
        mov edx, dword ptr [ebp - 0xc0] //0089b956
        inc edx //0089b95c
        mov dword ptr [ebp - 0xc0], edx //0089b95d
        jmp L_0089b8ff //0089b963
L_0089b965:
        jle L_0089b981 //0089b965
        add ecx, 8 //0089b967
        mov eax, 0x80000001 //0089b96a
        imul ecx //0089b96f
        add edx, ecx //0089b971
        sar edx, 2 //0089b973
        sar ecx, 0x1f //0089b976
        sub edx, ecx //0089b979
        add edx, edx //0089b97b
        add edx, edx //0089b97d
        add edx, edx //0089b97f
L_0089b981:
        mov ecx, dword ptr [ebp - 0xb8] //0089b981
        add edx, edx //0089b987
        add edx, edx //0089b989
        mov dword ptr [ebp - 0x40], ecx //0089b98b
        add edx, edx //0089b98e
        mov eax, dword ptr [ecx] //0089b990
        push edx //0089b992
        push dword ptr [ebp - 0xbc] //0089b993
        call dword ptr [eax + 0x20] //0089b999
        mov dword ptr [ebp - 0x3c], eax //0089b99c
        mov ecx, dword ptr [ebp - 0x40] //0089b99f
        mov edx, dword ptr [ecx] //0089b9a2
        push eax //0089b9a4
        call dword ptr [edx + 8] //0089b9a5
        mov edx, dword ptr [ebp - 0x3c] //0089b9a8
        test edx, edx //0089b9ab
        je L_0089b9f0 //0089b9ad
        shr eax, 3 //0089b9af
        mov dword ptr [ebp - 0xc4], eax //0089b9b2
        mov eax, edx //0089b9b8
        mov dword ptr [ebp - 0xbc], eax //0089b9ba
        mov eax, dword ptr [ebp - 0xc0] //0089b9c0
        add eax, eax //0089b9c6
        add eax, eax //0089b9c8
        add eax, eax //0089b9ca
        mov ecx, edx //0089b9cc
        add ecx, eax //0089b9ce
        mov eax, dword ptr [ebp - 0x84] //0089b9d0
        mov dword ptr [ecx], eax //0089b9d6
        mov edx, dword ptr [ebp - 0x80] //0089b9d8
        mov dword ptr [ecx + 4], edx //0089b9db
        mov eax, dword ptr [ebp - 0xc0] //0089b9de
        inc eax //0089b9e4
        mov dword ptr [ebp - 0xc0], eax //0089b9e5
        jmp L_0089b8ff //0089b9eb
L_0089b9f0:
        lea edi, [ebp - 0xc0] //0089b9f0
        mov esi, 8 //0089b9f6
        lea eax, [ebp - 0x84] //0089b9fb
        push esi //0089ba01
        lea ecx, [ebp - 0xbc] //0089ba02
        lea edx, [ebp - 0xc4] //0089ba08
        push eax //0089ba0e
        push esi //0089ba0f
        push 1 //0089ba10
        push dword ptr [ebp - 0xc0] //0089ba12
        push dword ptr [ebp - 0xb8] //0089ba18
        push edi //0089ba1e
        call lrcTarget_00796d70 //0089ba1f
        jmp L_0089b8ff //0089ba24
L_0089ba29:
        mov eax, dword ptr [ebp - 0x34] //0089ba29
        inc eax //0089ba2c
        cmp eax, dword ptr [ebp - 0xe4] //0089ba2d
        mov dword ptr [ebp - 0x34], eax //0089ba33
        jl L_0089b5ff //0089ba36
L_0089ba3c:
        mov eax, 5 //0089ba3c
        mov ecx, dword ptr [ebp + 8] //0089ba41
        push 0 //0089ba44
        push eax //0089ba46
        push eax //0089ba47
        call lrcTarget_0069e288 //0089ba48
        mov esi, eax //0089ba4d
        mov edx, 5 //0089ba4f
        mov ecx, dword ptr [ebp + 8] //0089ba54
        push 1 //0089ba57
        push edx //0089ba59
        push edx //0089ba5a
        call lrcTarget_0069e288 //0089ba5b
        mov ebx, dword ptr [ebp + 8] //0089ba60
        mov ebx, dword ptr [ebx + 0x1e8] //0089ba63
        add esi, esi //0089ba69
        add esi, esi //0089ba6b
        lea edx, [esi + esi*8] //0089ba6d
        lea ecx, [ebx + edx] //0089ba70
        mov dword ptr [ebp - 0x34], edx //0089ba73
        add eax, eax //0089ba76
        add eax, eax //0089ba78
        lea eax, [eax + eax*8] //0089ba7a
        lea esi, [ebx + eax] //0089ba7d
        movzx edi, byte ptr [ecx + 0x20] //0089ba80
        mov dword ptr [ebp - 0x38], eax //0089ba84
        mov dword ptr [ebp - 0x40], esi //0089ba87
        push edi //0089ba8a
        push dword ptr [ebp - 0xc0] //0089ba8b
        call lrcTarget_0069e714 //0089ba91
        mov eax, dword ptr [ebp - 0x38] //0089ba96
        movzx edx, byte ptr [eax + ebx + 0x20] //0089ba99
        mov ecx, esi //0089ba9e
        push edx //0089baa0
        push dword ptr [ebp - 0xc0] //0089baa1
        call lrcTarget_0069e714 //0089baa7
        mov edx, dword ptr [ebp - 0x34] //0089baac
        mov edx, dword ptr [edx + ebx + 0x18] //0089baaf
        mov eax, dword ptr [ebp - 0x38] //0089bab3
        mov ecx, dword ptr [eax + ebx + 0x18] //0089bab6
        xor eax, eax //0089baba
        cmp dword ptr [ebp - 0xc0], 0 //0089babc
        mov dword ptr [ebp - 0x3c], ecx //0089bac3
        jle L_0089bae7 //0089bac6
L_0089bac8:
        mov esi, dword ptr [ebp - 0xbc] //0089bac8
        mov ecx, dword ptr [esi + eax*8] //0089bace
        mov dword ptr [edx + eax*4], ecx //0089bad1
        mov edi, dword ptr [esi + eax*8 + 4] //0089bad4
        mov ecx, dword ptr [ebp - 0x3c] //0089bad8
        mov dword ptr [ecx + eax*4], edi //0089badb
        inc eax //0089bade
        cmp eax, dword ptr [ebp - 0xc0] //0089badf
        jl L_0089bac8 //0089bae5
L_0089bae7:
        xor eax, eax //0089bae7
        mov edx, dword ptr [ebp - 0x34] //0089bae9
        cmp dword ptr [edx + ebx + 4], 0 //0089baec
        mov dword ptr [ebp - 0x28], eax //0089baf1
        jle L_0089bb73 //0089baf4
L_0089baf6:
        mov eax, dword ptr [ebp - 0x28] //0089baf6
        lea edx, [eax + eax*4] //0089baf9
        add edx, edx //0089bafc
        add edx, edx //0089bafe
        mov ecx, dword ptr [ebp + 8] //0089bb00
        lea eax, [eax + eax] //0089bb03
        add edx, dword ptr [ecx + 0x18] //0089bb06
        movzx esi, word ptr [edx + 0x10] //0089bb09
        add esi, esi //0089bb0d
        mov dword ptr [ebp - 0x2c], edx //0089bb0f
        add esi, esi //0089bb12
        lea edi, [esi + esi*8] //0089bb14
        mov dword ptr [ebp - 0x40], edi //0089bb17
        mov edx, dword ptr [ebp - 0xe0] //0089bb1a
        xor ecx, ecx //0089bb20
        mov dword ptr [ebp - 0x3c], edx //0089bb22
        add eax, eax //0089bb25
        lea edx, [eax + eax] //0089bb27
        add edx, eax //0089bb2a
        mov dword ptr [ebp - 0x30], edx //0089bb2c
L_0089bb2f:
        mov esi, dword ptr [ebp - 0x2c] //0089bb2f
        mov edx, dword ptr [esi + ecx*4] //0089bb32
        mov eax, dword ptr [ebp - 0x3c] //0089bb35
        mov edi, dword ptr [ebp - 0x40] //0089bb38
        mov eax, dword ptr [edi + eax + 0x1c] //0089bb3b
        mov edx, dword ptr [eax + edx*4] //0089bb3f
        mov eax, dword ptr [ebp - 0x34] //0089bb42
        mov esi, dword ptr [eax + ebx + 8] //0089bb45
        mov eax, dword ptr [ebp - 0x30] //0089bb49
        add esi, eax //0089bb4c
        mov dword ptr [esi + ecx*4], edx //0089bb4e
        mov esi, dword ptr [ebp - 0x38] //0089bb51
        mov esi, dword ptr [esi + ebx + 8] //0089bb54
        add esi, eax //0089bb58
        mov dword ptr [esi + ecx*4], edx //0089bb5a
        inc ecx //0089bb5d
        cmp ecx, 3 //0089bb5e
        jl L_0089bb2f //0089bb61
        mov eax, dword ptr [ebp - 0x28] //0089bb63
        inc eax //0089bb66
        mov edx, dword ptr [ebp - 0x34] //0089bb67
        mov dword ptr [ebp - 0x28], eax //0089bb6a
        cmp eax, dword ptr [edx + ebx + 4] //0089bb6d
        jl L_0089baf6 //0089bb71
L_0089bb73:
        mov edx, dword ptr [raceEditor + 0x4428] //0089bb73
        mov eax, 0 //0089bb79
        mov dword ptr [ebp - 0x1c4], eax //0089bb7e
        mov dword ptr [ebp - 0x1c8], eax //0089bb84
        mov dword ptr [ebp - 0x1cc], eax //0089bb8a
        mov dword ptr [ebp - 0x1c0], edx //0089bb90
        mov dword ptr [ebp - 4], 0x17 //0089bb96
        xor esi, esi //0089bb9d
        mov ecx, dword ptr [ebp - 0xe4] //0089bb9f
        test ecx, ecx //0089bba5
        jle L_0089c225 //0089bba7
        mov ebx, dword ptr [ebp - 0x1c4] //0089bbad
L_0089bbb3:
        lea edx, [esi + esi] //0089bbb3
        add edx, edx //0089bbb6
        lea ecx, [edx + edx*8] //0089bbb8
        mov edi, dword ptr [ebp - 0xe0] //0089bbbb
        mov edx, dword ptr [ecx + edi] //0089bbc1
        mov ecx, dword ptr [ebp - 0x1c8] //0089bbc4
        mov dword ptr [ebp - 0x188], edx //0089bbca
        lea edx, [ecx + 1] //0089bbd0
        mov edi, dword ptr [ebp - 0x1cc] //0089bbd3
        cmp edx, edi //0089bbd9
        jg L_0089bc09 //0089bbdb
        add ecx, ecx //0089bbdd
        add ecx, ecx //0089bbdf
        add ebx, ecx //0089bbe1
        mov edx, dword ptr [ebp - 0x188] //0089bbe3
        mov dword ptr [ebx], edx //0089bbe9
        mov ecx, dword ptr [ebp - 0xe4] //0089bbeb
        mov ebx, dword ptr [ebp - 0x1c4] //0089bbf1
        mov edx, dword ptr [ebp - 0x1c8] //0089bbf7
        inc edx //0089bbfd
        mov dword ptr [ebp - 0x1c8], edx //0089bbfe
        jmp L_0089bc88 //0089bc04
L_0089bc09:
        jle L_0089bc25 //0089bc09
        add ecx, 8 //0089bc0b
        mov eax, 0x80000001 //0089bc0e
        imul ecx //0089bc13
        add edx, ecx //0089bc15
        sar edx, 2 //0089bc17
        sar ecx, 0x1f //0089bc1a
        sub edx, ecx //0089bc1d
        add edx, edx //0089bc1f
        add edx, edx //0089bc21
        add edx, edx //0089bc23
L_0089bc25:
        mov ecx, dword ptr [ebp - 0x1c0] //0089bc25
        add edx, edx //0089bc2b
        add edx, edx //0089bc2d
        mov dword ptr [ebp - 0x38], ecx //0089bc2f
        mov edi, dword ptr [ecx] //0089bc32
        push edx //0089bc34
        push ebx //0089bc35
        call dword ptr [edi + 0x20] //0089bc36
        mov ebx, eax //0089bc39
        mov ecx, dword ptr [ebp - 0x38] //0089bc3b
        mov edx, dword ptr [ecx] //0089bc3e
        push ebx //0089bc40
        call dword ptr [edx + 8] //0089bc41
        test ebx, ebx //0089bc44
        je L_0089c1e3 //0089bc46
        shr eax, 2 //0089bc4c
        mov edx, dword ptr [ebp - 0x1c8] //0089bc4f
        mov dword ptr [ebp - 0x1cc], eax //0089bc55
        mov dword ptr [ebp - 0x1c4], ebx //0089bc5b
        add edx, edx //0089bc61
        add edx, edx //0089bc63
        add ebx, edx //0089bc65
        mov edx, dword ptr [ebp - 0x188] //0089bc67
        mov dword ptr [ebx], edx //0089bc6d
        mov ebx, dword ptr [ebp - 0x1c4] //0089bc6f
        mov edx, dword ptr [ebp - 0x1c8] //0089bc75
        inc edx //0089bc7b
        mov ecx, dword ptr [ebp - 0xe4] //0089bc7c
        mov dword ptr [ebp - 0x1c8], edx //0089bc82
L_0089bc88:
        inc esi //0089bc88
        cmp esi, ecx //0089bc89
        jl L_0089bbb3 //0089bc8b
L_0089bc91:
        mov edx, dword ptr [ebp - 0x18] //0089bc91
        lea ecx, [edx + 4] //0089bc94
        xor esi, esi //0089bc97
        push esi //0089bc99
        mov edi, dword ptr [ebp - 0x44] //0089bc9a
        push offset raceDialogs + 0x1688 //0089bc9d
        push esi //0089bca2
        push edi //0089bca3
        push ebx //0089bca4
        mov ebx, dword ptr [ebp + 8] //0089bca5
        push ebx //0089bca8
        call lrcTarget_00647fe0 //0089bca9
        xor eax, eax //0089bcae
        mov edx, dword ptr [ebp - 0x18] //0089bcb0
        cmp dword ptr [edx + 0x38], 0 //0089bcb3
        mov dword ptr [ebp - 0x28], eax //0089bcb7
        jle L_0089bd2f //0089bcba
L_0089bcbc:
        mov eax, dword ptr [ebp - 0x28] //0089bcbc
        lea ecx, [eax + eax*4] //0089bcbf
        add ecx, ecx //0089bcc2
        add ecx, ecx //0089bcc4
        mov edx, dword ptr [ebp - 0x18] //0089bcc6
        add ecx, dword ptr [edx + 0x3c] //0089bcc9
        mov dword ptr [ebp - 0x148], ecx //0089bccc
        mov dword ptr [ebp - 4], 0x18 //0089bcd2
        mov dword ptr [ebp - 4], 0x19 //0089bcd9
        mov dword ptr [ebp - 4], 0x18 //0089bce0
        mov ecx, dword ptr [ebp - 0x148] //0089bce7
        lea eax, [ecx + 4] //0089bced
        mov edx, dword ptr [ecx + 0xc] //0089bcf0
        test edx, edx //0089bcf3
        je L_0089bd06 //0089bcf5
        mov ecx, dword ptr [eax + 0xc] //0089bcf7
        mov eax, dword ptr [ecx] //0089bcfa
        push edx //0089bcfc
        call dword ptr [eax + 0x24] //0089bcfd
        mov ecx, dword ptr [ebp - 0x148] //0089bd00
L_0089bd06:
        mov dword ptr [ebp - 4], 0x17 //0089bd06
        mov eax, dword ptr [ecx] //0089bd0d
        test eax, eax //0089bd0f
        mov dword ptr [ecx], 0 //0089bd11
        je L_0089bd20 //0089bd17
        mov ecx, eax //0089bd19
        call releaseObject //0089bd1b
L_0089bd20:
        mov eax, dword ptr [ebp - 0x28] //0089bd20
        inc eax //0089bd23
        mov edx, dword ptr [ebp - 0x18] //0089bd24
        mov dword ptr [ebp - 0x28], eax //0089bd27
        cmp eax, dword ptr [edx + 0x38] //0089bd2a
        jl L_0089bcbc //0089bd2d
L_0089bd2f:
        mov eax, edx //0089bd2f
        mov edx, dword ptr [eax + 0x3c] //0089bd31
        test edx, edx //0089bd34
        je L_0089bd41 //0089bd36
        mov ecx, dword ptr [eax + 0x40] //0089bd38
        mov ebx, dword ptr [ecx] //0089bd3b
        push edx //0089bd3d
        call dword ptr [ebx + 0x24] //0089bd3e
L_0089bd41:
        xor eax, eax //0089bd41
        mov edx, dword ptr [ebp - 0x18] //0089bd43
        mov dword ptr [edx + 0x3c], eax //0089bd46
        mov dword ptr [edx + 0x38], eax //0089bd49
        mov dword ptr [edx + 0x34], eax //0089bd4c
        mov ecx, dword ptr [ebp - 0xe4] //0089bd4f
        test ecx, ecx //0089bd55
        mov dword ptr [ebp - 0x44], ecx //0089bd57
        jg L_0089be3b //0089bd5a
        mov eax, ecx //0089bd60
        test eax, eax //0089bd62
        jle L_0089bdb8 //0089bd64
        xor ecx, ecx //0089bd66
        test eax, eax //0089bd68
        jle L_0089bf59 //0089bd6a
L_0089bd70:
        lea edx, [ecx + ecx*4] //0089bd70
        lea ebx, [edx + edx] //0089bd73
        add ebx, ebx //0089bd76
        mov eax, dword ptr [ebp - 0x18] //0089bd78
        mov eax, dword ptr [eax + 0x3c] //0089bd7b
        add ebx, eax //0089bd7e
        je L_0089bdab //0089bd80
        mov dword ptr [ebp - 4], 0x1c //0089bd82
        xor ebx, ebx //0089bd89
        mov dword ptr [eax + edx*4], ebx //0089bd8b
        mov esi, dword ptr [raceEditor + 0x4430] //0089bd8e
        mov dword ptr [eax + edx*4 + 0xc], ebx //0089bd94
        mov dword ptr [eax + edx*4 + 8], ebx //0089bd98
        mov dword ptr [eax + edx*4 + 4], ebx //0089bd9c
        mov dword ptr [eax + edx*4 + 0x10], esi //0089bda0
        mov dword ptr [ebp - 4], 0x17 //0089bda4
L_0089bdab:
        inc ecx //0089bdab
        mov eax, dword ptr [ebp - 0x44] //0089bdac
        cmp ecx, eax //0089bdaf
        jl L_0089bd70 //0089bdb1
        jmp L_0089bf59 //0089bdb3
L_0089bdb8:
        test eax, eax //0089bdb8
        mov dword ptr [ebp - 0x34], eax //0089bdba
        jge L_0089bf59 //0089bdbd
L_0089bdc3:
        mov eax, dword ptr [ebp - 0x34] //0089bdc3
        lea ecx, [eax + eax*4] //0089bdc6
        add ecx, ecx //0089bdc9
        add ecx, ecx //0089bdcb
        mov edx, dword ptr [ebp - 0x18] //0089bdcd
        add ecx, dword ptr [edx + 0x3c] //0089bdd0
        mov dword ptr [ebp - 0x1b8], ecx //0089bdd3
        mov dword ptr [ebp - 4], 0x1a //0089bdd9
        mov dword ptr [ebp - 4], 0x1b //0089bde0
        mov dword ptr [ebp - 4], 0x1a //0089bde7
        mov ecx, dword ptr [ebp - 0x1b8] //0089bdee
        lea eax, [ecx + 4] //0089bdf4
        mov edx, dword ptr [ecx + 0xc] //0089bdf7
        test edx, edx //0089bdfa
        je L_0089be0d //0089bdfc
        mov ecx, dword ptr [eax + 0xc] //0089bdfe
        mov eax, dword ptr [ecx] //0089be01
        push edx //0089be03
        call dword ptr [eax + 0x24] //0089be04
        mov ecx, dword ptr [ebp - 0x1b8] //0089be07
L_0089be0d:
        mov dword ptr [ebp - 4], 0x17 //0089be0d
        mov eax, dword ptr [ecx] //0089be14
        test eax, eax //0089be16
        mov dword ptr [ecx], 0 //0089be18
        je L_0089be27 //0089be1e
        mov ecx, eax //0089be20
        call releaseObject //0089be22
L_0089be27:
        mov eax, dword ptr [ebp - 0x34] //0089be27
        inc eax //0089be2a
        mov edx, dword ptr [ebp - 0x18] //0089be2b
        mov dword ptr [ebp - 0x34], eax //0089be2e
        cmp eax, dword ptr [edx + 0x38] //0089be31
        jl L_0089bdc3 //0089be34
        jmp L_0089bf59 //0089be36
L_0089be3b:
        mov ebx, edx //0089be3b
        mov esi, dword ptr [ebx + 0x40] //0089be3d
        mov eax, ecx //0089be40
        lea edx, [eax + eax*4] //0089be42
        add edx, edx //0089be45
        add edx, edx //0089be47
        mov edi, dword ptr [esi] //0089be49
        mov ecx, esi //0089be4b
        push edx //0089be4d
        push dword ptr [ebx + 0x3c] //0089be4e
        call dword ptr [edi + 0x20] //0089be51
        mov ebx, eax //0089be54
        mov edx, dword ptr [esi] //0089be56
        mov ecx, esi //0089be58
        push ebx //0089be5a
        call dword ptr [edx + 8] //0089be5b
        mov edx, eax //0089be5e
        test ebx, ebx //0089be60
        je L_0089bf62 //0089be62
        mov eax, 0xcccccccd //0089be68
        mov ecx, dword ptr [ebp - 0x18] //0089be6d
        mov esi, dword ptr [ebp - 0x44] //0089be70
        mul edx //0089be73
        shr edx, 4 //0089be75
        mov dword ptr [ecx + 0x34], edx //0089be78
        mov dword ptr [ecx + 0x3c], ebx //0089be7b
        mov ecx, dword ptr [ecx + 0x38] //0089be7e
        cmp ecx, esi //0089be81
        jge L_0089bed2 //0089be83
        mov edx, esi //0089be85
        cmp ecx, edx //0089be87
        jge L_0089c1d5 //0089be89
L_0089be8f:
        lea edx, [ecx + ecx*4] //0089be8f
        add edx, edx //0089be92
        add edx, edx //0089be94
        add edx, ebx //0089be96
        je L_0089bebe //0089be98
        mov dword ptr [ebp - 4], 0x1f //0089be9a
        xor eax, eax //0089bea1
        mov dword ptr [edx], eax //0089bea3
        mov ebx, dword ptr [raceEditor + 0x4430] //0089bea5
        mov dword ptr [edx + 0xc], eax //0089beab
        mov dword ptr [edx + 8], eax //0089beae
        mov dword ptr [edx + 4], eax //0089beb1
        mov dword ptr [edx + 0x10], ebx //0089beb4
        mov dword ptr [ebp - 4], 0x17 //0089beb7
L_0089bebe:
        inc ecx //0089bebe
        mov eax, dword ptr [ebp - 0x44] //0089bebf
        cmp ecx, eax //0089bec2
        jge L_0089c1d5 //0089bec4
        mov eax, dword ptr [ebp - 0x18] //0089beca
        mov ebx, dword ptr [eax + 0x3c] //0089becd
        jmp L_0089be8f //0089bed0
L_0089bed2:
        mov edx, esi //0089bed2
        cmp edx, ecx //0089bed4
        mov dword ptr [ebp - 0x40], edx //0089bed6
        jge L_0089c1d5 //0089bed9
L_0089bedf:
        mov edx, dword ptr [ebp - 0x40] //0089bedf
        lea ecx, [edx + edx*4] //0089bee2
        add ecx, ecx //0089bee5
        add ecx, ecx //0089bee7
        add ecx, ebx //0089bee9
        mov dword ptr [ebp - 0x1e0], ecx //0089beeb
        mov dword ptr [ebp - 4], 0x1d //0089bef1
        mov dword ptr [ebp - 4], 0x1e //0089bef8
        mov dword ptr [ebp - 4], 0x1d //0089beff
        mov ecx, dword ptr [ebp - 0x1e0] //0089bf06
        lea eax, [ecx + 4] //0089bf0c
        mov edx, dword ptr [ecx + 0xc] //0089bf0f
        test edx, edx //0089bf12
        je L_0089bf25 //0089bf14
        mov ecx, dword ptr [eax + 0xc] //0089bf16
        mov eax, dword ptr [ecx] //0089bf19
        push edx //0089bf1b
        call dword ptr [eax + 0x24] //0089bf1c
        mov ecx, dword ptr [ebp - 0x1e0] //0089bf1f
L_0089bf25:
        mov dword ptr [ebp - 4], 0x17 //0089bf25
        mov eax, dword ptr [ecx] //0089bf2c
        test eax, eax //0089bf2e
        mov dword ptr [ecx], 0 //0089bf30
        je L_0089bf3f //0089bf36
        mov ecx, eax //0089bf38
        call releaseObject //0089bf3a
L_0089bf3f:
        mov eax, dword ptr [ebp - 0x40] //0089bf3f
        inc eax //0089bf42
        mov edx, dword ptr [ebp - 0x18] //0089bf43
        mov dword ptr [ebp - 0x40], eax //0089bf46
        cmp eax, dword ptr [edx + 0x38] //0089bf49
        jge L_0089c1d5 //0089bf4c
        mov eax, edx //0089bf52
        mov ebx, dword ptr [eax + 0x3c] //0089bf54
        jmp L_0089bedf //0089bf57
L_0089bf59:
        mov eax, dword ptr [ebp - 0x44] //0089bf59
        mov edx, dword ptr [ebp - 0x18] //0089bf5c
        mov dword ptr [edx + 0x38], eax //0089bf5f
L_0089bf62:
        xor eax, eax //0089bf62
        cmp dword ptr [ebp - 0xe4], 0 //0089bf64
        mov dword ptr [ebp - 0x34], eax //0089bf6b
        jle L_0089c0d9 //0089bf6e
L_0089bf74:
        mov ebx, dword ptr [ebp - 0x34] //0089bf74
        lea esi, [ebx + ebx] //0089bf77
        add esi, esi //0089bf7a
        lea esi, [esi + esi*8] //0089bf7c
        mov eax, dword ptr [ebp - 0xe0] //0089bf7f
        lea ebx, [ebx + ebx*4] //0089bf85
        mov dword ptr [ebp - 0x2c], eax //0089bf88
        mov edi, dword ptr [ebp - 0x18] //0089bf8b
        mov edi, dword ptr [edi + 0x3c] //0089bf8e
        mov edx, dword ptr [esi + eax + 8] //0089bf91
        cmp edx, dword ptr [edi + ebx*4 + 4] //0089bf95
        jg L_0089bfab //0089bf99
        mov dword ptr [edi + ebx*4 + 8], edx //0089bf9b
        mov eax, dword ptr [edi + ebx*4 + 0xc] //0089bf9f
        mov dword ptr [ebp - 0x38], eax //0089bfa3
        jmp L_0089c03d //0089bfa6
L_0089bfab:
        mov dword ptr [ebp - 0x14], edi //0089bfab
        mov ecx, dword ptr [edi + ebx*4 + 0x10] //0089bfae
        mov edi, dword ptr [edi + ebx*4 + 0xc] //0089bfb2
        mov dword ptr [ebp - 0x3c], ecx //0089bfb6
        mov eax, dword ptr [ecx] //0089bfb9
        mov dword ptr [ebp - 0x44], edi //0089bfbb
        push edx //0089bfbe
        push edi //0089bfbf
        mov edi, dword ptr [ebp - 0x14] //0089bfc0
        call dword ptr [eax + 0x1c] //0089bfc3
        mov dword ptr [ebp - 0x40], eax //0089bfc6
        mov ecx, dword ptr [ebp - 0x3c] //0089bfc9
        mov eax, dword ptr [ecx] //0089bfcc
        mov edx, dword ptr [ebp - 0x44] //0089bfce
        push edx //0089bfd1
        call dword ptr [eax + 8] //0089bfd2
        mov dword ptr [ebp - 0x44], eax //0089bfd5
        mov eax, dword ptr [ebp - 0x40] //0089bfd8
        movzx eax, al //0089bfdb
        test eax, eax //0089bfde
        je L_0089bfeb //0089bfe0
        mov eax, dword ptr [edi + ebx*4 + 0xc] //0089bfe2
        mov dword ptr [ebp - 0x38], eax //0089bfe6
        jmp L_0089c02b //0089bfe9
L_0089bfeb:
        mov ecx, dword ptr [edi + ebx*4 + 0x10] //0089bfeb
        mov eax, dword ptr [ecx] //0089bfef
        mov edx, dword ptr [ebp - 0x2c] //0089bff1
        mov dword ptr [ebp - 0x44], ecx //0089bff4
        push dword ptr [esi + edx + 8] //0089bff7
        call dword ptr [eax + 0x10] //0089bffb
        mov dword ptr [ebp - 0x38], eax //0089bffe
        mov ecx, dword ptr [ebp - 0x44] //0089c001
        mov eax, dword ptr [ecx] //0089c004
        mov edx, dword ptr [ebp - 0x38] //0089c006
        push edx //0089c009
        call dword ptr [eax + 8] //0089c00a
        mov dword ptr [ebp - 0x44], eax //0089c00d
        mov eax, dword ptr [ebp - 0x38] //0089c010
        test eax, eax //0089c013
        je L_0089c051 //0089c015
        mov ecx, dword ptr [edi + ebx*4 + 0x10] //0089c017
        mov eax, dword ptr [ecx] //0089c01b
        push dword ptr [edi + ebx*4 + 0xc] //0089c01d
        call dword ptr [eax + 0x24] //0089c021
        mov eax, dword ptr [ebp - 0x38] //0089c024
        mov dword ptr [edi + ebx*4 + 0xc], eax //0089c027
L_0089c02b:
        mov eax, dword ptr [ebp - 0x44] //0089c02b
        mov edx, dword ptr [ebp - 0x2c] //0089c02e
        mov dword ptr [edi + ebx*4 + 4], eax //0089c031
        mov edx, dword ptr [esi + edx + 8] //0089c035
        mov dword ptr [edi + ebx*4 + 8], edx //0089c039
L_0089c03d:
        push edx //0089c03d
        mov eax, dword ptr [ebp - 0x2c] //0089c03e
        mov edx, dword ptr [ebp - 0x38] //0089c041
        push dword ptr [esi + eax + 0xc] //0089c044
        push edx //0089c048
        call lrcTarget_007bde60 //0089c049
        add esp, 0xc //0089c04e
L_0089c051:
        mov eax, dword ptr [edi + ebx*4] //0089c051
        mov edx, dword ptr [ebp - 0x2c] //0089c054
        mov ecx, dword ptr [esi + edx] //0089c057
        mov dword ptr [ebp - 0x30], eax //0089c05a
        test ecx, ecx //0089c05d
        mov dword ptr [edi + ebx*4], ecx //0089c05f
        je L_0089c069 //0089c062
        call retainObject //0089c064
L_0089c069:
        mov eax, dword ptr [ebp - 0x30] //0089c069
        test eax, eax //0089c06c
        je L_0089c077 //0089c06e
        mov ecx, eax //0089c070
        call releaseObject //0089c072
L_0089c077:
        mov eax, dword ptr [ebp - 0xe0] //0089c077
        mov ecx, dword ptr [esi + eax] //0089c07d
        mov ebx, dword ptr [ecx] //0089c080
        lea edx, [ebp - 0x1dc] //0089c082
        push edx //0089c088
        call dword ptr [ebx + 0x84] //0089c089
        mov dword ptr [ebp - 4], 0x20 //0089c08f
        lea eax, [ebp - 0x1dc] //0089c096
        mov dword ptr [ebp - 0x1b0], eax //0089c09c
        mov dword ptr [ebp - 4], 0x21 //0089c0a2
        mov dword ptr [ebp - 4], 0x17 //0089c0a9
        mov eax, dword ptr [ebp - 0x1d4] //0089c0b0
        test eax, eax //0089c0b6
        je L_0089c0c6 //0089c0b8
        mov ecx, dword ptr [ebp - 0x1d0] //0089c0ba
        mov edx, dword ptr [ecx] //0089c0c0
        push eax //0089c0c2
        call dword ptr [edx + 0x24] //0089c0c3
L_0089c0c6:
        mov eax, dword ptr [ebp - 0x34] //0089c0c6
        inc eax //0089c0c9
        cmp eax, dword ptr [ebp - 0xe4] //0089c0ca
        mov dword ptr [ebp - 0x34], eax //0089c0d0
        jl L_0089bf74 //0089c0d3
L_0089c0d9:
        mov dword ptr [ebp - 4], 0x16 //0089c0d9
        mov eax, dword ptr [ebp - 0x1c4] //0089c0e0
        test eax, eax //0089c0e6
        je L_0089c0f6 //0089c0e8
        mov ecx, dword ptr [ebp - 0x1c0] //0089c0ea
        mov edx, dword ptr [ecx] //0089c0f0
        push eax //0089c0f2
        call dword ptr [edx + 0x24] //0089c0f3
L_0089c0f6:
        mov dword ptr [ebp - 4], 7 //0089c0f6
        mov eax, dword ptr [ebp - 0xbc] //0089c0fd
        test eax, eax //0089c103
        je L_0089c113 //0089c105
        mov ecx, dword ptr [ebp - 0xb8] //0089c107
        mov edx, dword ptr [ecx] //0089c10d
        push eax //0089c10f
        call dword ptr [edx + 0x24] //0089c110
L_0089c113:
        mov dword ptr [ebp - 4], 5 //0089c113
        mov eax, dword ptr [ebp - 0xe0] //0089c11a
        test eax, eax //0089c120
        je L_0089c130 //0089c122
        mov ecx, dword ptr [ebp - 0xdc] //0089c124
        mov edx, dword ptr [ecx] //0089c12a
        push eax //0089c12c
        call dword ptr [edx + 0x24] //0089c12d
L_0089c130:
        mov dword ptr [ebp - 4], 4 //0089c130
        lea edx, [ebp - 0x12c] //0089c137
        mov eax, 4 //0089c13d
        push dword ptr [raceCallback_00899a80] //0089c142
        push eax //0089c147
        push eax //0089c148
        push edx //0089c149
        call raceDestroyArray //0089c14a
        mov dword ptr [ebp - 4], 3 //0089c14f
        mov eax, dword ptr [ebp - 0xfc] //0089c156
        test eax, eax //0089c15c
        je L_0089c16c //0089c15e
        mov ecx, dword ptr [ebp - 0xf8] //0089c160
        mov edx, dword ptr [ecx] //0089c166
        push eax //0089c168
        call dword ptr [edx + 0x24] //0089c169
L_0089c16c:
        mov dword ptr [ebp - 4], 2 //0089c16c
        mov eax, dword ptr [ebp - 0x13c] //0089c173
        test eax, eax //0089c179
        je L_0089c189 //0089c17b
        mov ecx, dword ptr [ebp - 0x138] //0089c17d
        mov edx, dword ptr [ecx] //0089c183
        push eax //0089c185
        call dword ptr [edx + 0x24] //0089c186
L_0089c189:
        mov dword ptr [ebp - 4], 1 //0089c189
        mov eax, dword ptr [ebp - 0x70] //0089c190
        test eax, eax //0089c193
        je L_0089c1a0 //0089c195
        mov ecx, dword ptr [ebp - 0x6c] //0089c197
        mov edx, dword ptr [ecx] //0089c19a
        push eax //0089c19c
        call dword ptr [edx + 0x24] //0089c19d
L_0089c1a0:
        mov dword ptr [ebp - 4], 0xffffffff //0089c1a0
        mov eax, dword ptr [ebp - 0x60] //0089c1a7
        test eax, eax //0089c1aa
        je L_0089c1b7 //0089c1ac
        mov ecx, dword ptr [ebp - 0x5c] //0089c1ae
        mov edx, dword ptr [ecx] //0089c1b1
        push eax //0089c1b3
        call dword ptr [edx + 0x24] //0089c1b4
L_0089c1b7:
        mov eax, 1 //0089c1b7
        mov edi, dword ptr [ebp - 0x50] //0089c1bc
        mov esi, dword ptr [ebp - 0x4c] //0089c1bf
        mov ebx, dword ptr [ebp - 0x48] //0089c1c2
        mov ecx, dword ptr [ebp - 0xc] //0089c1c5
        mov esp, ebp //0089c1cf
        pop ebp //0089c1d1
        ret 0x18 //0089c1d2
L_0089c1d5:
        mov eax, dword ptr [ebp - 0x44] //0089c1d5
        mov edx, dword ptr [ebp - 0x18] //0089c1d8
        mov dword ptr [edx + 0x38], eax //0089c1db
        jmp L_0089bf62 //0089c1de
L_0089c1e3:
        lea ebx, [ebp - 0x1c8] //0089c1e3
        lea eax, [ebp - 0x188] //0089c1e9
        lea ecx, [ebp - 0x1c4] //0089c1ef
        push 8 //0089c1f5
        lea edx, [ebp - 0x1cc] //0089c1f7
        push eax //0089c1fd
        push 4 //0089c1fe
        push 1 //0089c200
        push dword ptr [ebp - 0x1c8] //0089c202
        push dword ptr [ebp - 0x1c0] //0089c208
        push ebx //0089c20e
        call lrcTarget_00796d70 //0089c20f
        mov ecx, dword ptr [ebp - 0xe4] //0089c214
        mov ebx, dword ptr [ebp - 0x1c4] //0089c21a
        jmp L_0089bc88 //0089c220
L_0089c225:
        mov ebx, dword ptr [ebp - 0x1c4] //0089c225
        jmp L_0089bc91 //0089c22b
L_0089c230:
        mov edx, dword ptr [ebp - 0xfc] //0089c230
        jmp L_0089b55e //0089c236
L_0089c23b:
        lea ebx, [ebp - 0xe4] //0089c23b
        lea eax, [ebp - 0x1ac] //0089c241
        lea ecx, [ebp - 0xe0] //0089c247
        push 8 //0089c24d
        lea edx, [ebp - 0xe8] //0089c24f
        push eax //0089c255
        push 0x24 //0089c256
        push 1 //0089c258
        push dword ptr [ebp - 0xe4] //0089c25a
        push dword ptr [ebp - 0xdc] //0089c260
        push ebx //0089c266
        call lrcTarget_00796d70 //0089c267
        jmp L_0089b31d //0089c26c
L_0089c271:
        lea ebx, [ebp - 0xe4] //0089c271
        lea eax, [ebp - 0x184] //0089c277
        lea ecx, [ebp - 0xe0] //0089c27d
        push 8 //0089c283
        lea edx, [ebp - 0xe8] //0089c285
        push eax //0089c28b
        push 0x24 //0089c28c
        push 1 //0089c28e
        push dword ptr [ebp - 0xe4] //0089c290
        push dword ptr [ebp - 0xdc] //0089c296
        push ebx //0089c29c
        call lrcTarget_00796d70 //0089c29d
        jmp L_0089af84 //0089c2a2
L_0089c2a7:
        mov edx, dword ptr [ebp + 8] //0089c2a7
        mov ecx, dword ptr [edx + 0x14] //0089c2aa
        jmp L_0089b4e1 //0089c2ad
L_0089c2b2:
        xor edx, edx //0089c2b2
        jmp L_0089add2 //0089c2b4
L_0089c2b9:
        mov ecx, dword ptr [raceEditor + 0x300c] //0089c2b9
        mov eax, dword ptr [ecx] //0089c2bf
        call dword ptr [eax + 0x20] //0089c2c1
        mov eax, dword ptr [eax + 0x5c] //0089c2c4
        mov edx, dword ptr [ebp - 0x18] //0089c2c7
        mov dword ptr [edx + 0x4c], eax //0089c2ca
        jmp L_0089ada4 //0089c2cd
L_0089c2d2:
        mov ecx, dword ptr [ebp - 0x7c] //0089c2d2
        jmp L_0089ad34 //0089c2d5
L_0089c2da:
        mov ecx, dword ptr [ebp - 0x7c] //0089c2da
        jmp L_0089ad34 //0089c2dd
L_0089c2e2:
        lea ebx, [ebp - 0x100] //0089c2e2
        lea eax, [ebp - 0xec] //0089c2e8
        lea ecx, [ebp - 0xfc] //0089c2ee
        push 8 //0089c2f4
        lea edx, [ebp - 0x104] //0089c2f6
        push eax //0089c2fc
        push 4 //0089c2fd
        push 1 //0089c2ff
        push dword ptr [ebp - 0x100] //0089c301
        push dword ptr [ebp - 0xf8] //0089c307
        push ebx //0089c30d
        call lrcTarget_00796d70 //0089c30e
        mov ebx, dword ptr [ebp - 0xfc] //0089c313
        mov edx, dword ptr [ebp - 0x100] //0089c319
        jmp L_0089ace4 //0089c31f
L_0089c324:
        lea ecx, [esi + 8] //0089c324
        lea ebx, [esi + 4] //0089c327
        lea eax, [ebp - 0x7c] //0089c32a
        push 8 //0089c32d
        mov edx, esi //0089c32f
        push eax //0089c331
        push 4 //0089c332
        push 1 //0089c334
        push dword ptr [esi + 4] //0089c336
        push dword ptr [esi + 0xc] //0089c339
        push ebx //0089c33c
        call lrcTarget_00796d70 //0089c33d
        mov eax, dword ptr [ebp + 8] //0089c342
        mov eax, dword ptr [eax + 0x14] //0089c345
        mov ecx, dword ptr [ebp - 0x7c] //0089c348
        jmp L_0089abee //0089c34b
L_0089c350:
        mov ebx, dword ptr [ebp - 0x13c] //0089c350
        jmp L_0089a924 //0089c356
L_0089c35b:
        mov byte ptr [eax + 0x10], 0 //0089c35b
        jmp L_0089a895 //0089c35f
L_0089c364:
        fcom st(2) //0089c364
        fnstsw ax //0089c366
        sahf //0089c368
        jne L_0089a870 //0089c369
        jmp L_0089a872 //0089c36f
L_0089c374:
        fstp st //0089c374
L_0089c376:
        mov eax, dword ptr [ebp - 0x18] //0089c376
        mov ecx, dword ptr [eax + 0x48] //0089c379
        test ecx, ecx //0089c37c
        jg L_0089a7c8 //0089c37e
        jmp L_0089a808 //0089c384
L_0089c389:
        fstp st //0089c389
        jmp L_0089c376 //0089c38b
L_0089c38d:
        mov eax, dword ptr [eax + 0x44] //0089c38d
        test eax, eax //0089c390
        jg L_0089a78d //0089c392
        fstp st //0089c398
        jmp L_0089c376 //0089c39a
L_0089c39c:
        push dword ptr [edi + 0x88] //0089c39c
        mov ecx, dword ptr [ebp + 0x1c] //0089c3a2
        call internSceneName //0089c3a5
        mov edx, dword ptr [ebp - 0x28] //0089c3aa
        mov dword ptr [edx + esi*4 + 0x30], eax //0089c3ad
        jmp L_0089a5b5 //0089c3b1
L_0089c3b6:
        mov eax, esi //0089c3b6
        mov edx, dword ptr [eax + 0x28] //0089c3b8
        mov dword ptr [ebp - 0x28], edx //0089c3bb
        jmp L_0089a4ef //0089c3be
L_0089c3c3:
        mov ecx, offset raceText_prog_engine_Shaders_ShSkinnedMeshData_cpp //0089c3c3
        mov edx, 0x144 //0089c3c8
        call lrcTarget_0079455c //0089c3cd
        push offset raceText_Too_many_bones //0089c3d2
        call lrcTarget_0079429c //0089c3d7
        pop ecx //0089c3dc
L_0089c3dd:
        xor eax, eax //0089c3dd
        mov edi, dword ptr [ebp - 0x50] //0089c3df
        mov esi, dword ptr [ebp - 0x4c] //0089c3e2
        mov ebx, dword ptr [ebp - 0x48] //0089c3e5
        mov ecx, dword ptr [ebp - 0xc] //0089c3e8
        mov esp, ebp //0089c3f2
        pop ebp //0089c3f4
        ret 0x18 //0089c3f5
L_0089c3f8:
        mov ecx, offset raceText_prog_engine_Shaders_ShSkinnedMeshData_cpp //0089c3f8
        mov edx, 0x13d //0089c3fd
        call lrcTarget_0079455c //0089c402
        push offset raceText_mesh_createTextureSpaceData_SCUSAGE_EXTRA_50_51 //0089c407
        push offset raceText_SkinnedMeshDataImpl_build //0089c40c
        push 0x13d //0089c411
        push offset raceText_prog_engine_Shaders_ShSkinnedMeshData_cpp //0089c416
        push offset raceText_verify_failed_in_s_i_s_s //0089c41b
        call lrcTarget_0079429c //0089c420
        add esp, 0x14 //0089c425
        jmp L_0089a3f6 //0089c428
L_0089c42d:
        mov ecx, offset raceText_prog_engine_Shaders_ShSkinnedMeshData_cpp //0089c42d
        mov edx, 0x13c //0089c432
        call lrcTarget_0079455c //0089c437
        push offset raceText_mesh_createTangentsData_SCUSAGE_EXTRA_100 //0089c43c
        push offset raceText_SkinnedMeshDataImpl_build //0089c441
        push 0x13c //0089c446
        push offset raceText_prog_engine_Shaders_ShSkinnedMeshData_cpp //0089c44b
        push offset raceText_verify_failed_in_s_i_s_s //0089c450
        call lrcTarget_0079429c //0089c455
        add esp, 0x14 //0089c45a
        jmp L_0089a3dd //0089c45d
L_0089c462:
        mov ecx, offset raceText_prog_engine_Shaders_ShSkinnedMeshData_cpp //0089c462
        mov edx, 0x13b //0089c467
        call lrcTarget_0079455c //0089c46c
        push offset raceText_mesh_calc_vertnorms //0089c471
        push offset raceText_SkinnedMeshDataImpl_build //0089c476
        push 0x13b //0089c47b
        push offset raceText_prog_engine_Shaders_ShSkinnedMeshData_cpp //0089c480
        push offset raceText_verify_failed_in_s_i_s_s //0089c485
        call lrcTarget_0079429c //0089c48a
        add esp, 0x14 //0089c48f
        jmp L_0089a3c6 //0089c492
L_0089c497:
        mov ecx, offset raceText_prog_engine_Shaders_ShSkinnedMeshData_cpp //0089c497
        mov edx, 0x13a //0089c49c
        call lrcTarget_0079455c //0089c4a1
        push offset raceText_mesh_calc_ngr //0089c4a6
        push offset raceText_SkinnedMeshDataImpl_build //0089c4ab
        push 0x13a //0089c4b0
        push offset raceText_prog_engine_Shaders_ShSkinnedMeshData_cpp //0089c4b5
        push offset raceText_verify_failed_in_s_i_s_s //0089c4ba
        call lrcTarget_0079429c //0089c4bf
        add esp, 0x14 //0089c4c4
        jmp L_0089a3b6 //0089c4c7
L_0089c4cc:
        mov ecx, offset raceText_prog_engine_Shaders_ShSkinnedMeshData_cpp //0089c4cc
        mov edx, 0x137 //0089c4d1
        call lrcTarget_0079455c //0089c4d6
        push offset raceText_mesh_sort_faces_by_mat //0089c4db
        push offset raceText_SkinnedMeshDataImpl_build //0089c4e0
        push 0x137 //0089c4e5
        push offset raceText_prog_engine_Shaders_ShSkinnedMeshData_cpp //0089c4ea
        push offset raceText_verify_failed_in_s_i_s_s //0089c4ef
        call lrcTarget_0079429c //0089c4f4
        add esp, 0x14 //0089c4f9
        jmp L_0089a39e //0089c4fc
    }
}

extern "C" __declspec(naked) void raceMethod_0089c56c() {
    __asm {
        push edi //0089c56c
        push esi //0089c56d
        push ebp //0089c56e
        sub esp, 0x1c //0089c56f
        mov ebp, ecx //0089c572
        movzx eax, byte ptr [esp + 0x30] //0089c574
        test eax, eax //0089c579
        je L_0089c675 //0089c57b
        xor ecx, ecx //0089c581
        xor esi, esi //0089c583
        mov eax, dword ptr [esp + 0x2c] //0089c585
        mov edx, dword ptr [eax + 0x14] //0089c589
        test edx, edx //0089c58c
        jle L_0089c66a //0089c58e
        lea eax, [ebp + 4] //0089c594
        mov dword ptr [esp + 8], eax //0089c597
        mov dword ptr [esp + 0x10], ecx //0089c59b
        mov dword ptr [esp + 4], ebx //0089c59f
L_0089c5a3:
        mov eax, dword ptr [esp + 0x2c] //0089c5a3
        movzx eax, byte ptr [esi + eax + 0x10] //0089c5a7
        xor edi, edi //0089c5ac
        mov byte ptr [esp + 0x14], al //0089c5ae
        mov ecx, dword ptr [ebp + 8] //0089c5b2
        test ecx, ecx //0089c5b5
        jle L_0089c5d3 //0089c5b7
        mov ebx, dword ptr [ebp + 0xc] //0089c5b9
        mov dword ptr [esp], ebp //0089c5bc
L_0089c5bf:
        movzx ebp, byte ptr [ebx + edi] //0089c5bf
        cmp ebp, eax //0089c5c3
        je L_0089c862 //0089c5c5
        inc edi //0089c5cb
        cmp edi, ecx //0089c5cc
        jl L_0089c5bf //0089c5ce
        mov ebp, dword ptr [esp] //0089c5d0
L_0089c5d3:
        lea edx, [ecx + 1] //0089c5d3
        mov eax, dword ptr [ebp + 4] //0089c5d6
        cmp edx, eax //0089c5d9
        jg L_0089c5f2 //0089c5db
        mov edi, dword ptr [ebp + 0xc] //0089c5dd
        add ecx, edi //0089c5e0
        movzx eax, byte ptr [esp + 0x14] //0089c5e2
        mov byte ptr [ecx], al //0089c5e7
        mov edx, dword ptr [ebp + 8] //0089c5e9
        inc edx //0089c5ec
        mov dword ptr [ebp + 8], edx //0089c5ed
        jmp L_0089c64e //0089c5f0
L_0089c5f2:
        jle L_0089c60e //0089c5f2
        add ecx, 8 //0089c5f4
        mov eax, 0x80000001 //0089c5f7
        imul ecx //0089c5fc
        add edx, ecx //0089c5fe
        sar edx, 2 //0089c600
        sar ecx, 0x1f //0089c603
        sub edx, ecx //0089c606
        add edx, edx //0089c608
        add edx, edx //0089c60a
        add edx, edx //0089c60c
L_0089c60e:
        mov ecx, dword ptr [ebp + 0x10] //0089c60e
        mov eax, dword ptr [ecx] //0089c611
        mov dword ptr [esp + 0xc], ecx //0089c613
        push edx //0089c617
        push dword ptr [ebp + 0xc] //0089c618
        call dword ptr [eax + 0x20] //0089c61b
        mov ebx, eax //0089c61e
        mov ecx, dword ptr [esp + 0xc] //0089c620
        mov edx, dword ptr [ecx] //0089c624
        push ebx //0089c626
        call dword ptr [edx + 8] //0089c627
        test ebx, ebx //0089c62a
        je L_0089c839 //0089c62c
        shr eax, 0 //0089c632
        mov edx, dword ptr [ebp + 8] //0089c635
        mov dword ptr [ebp + 4], eax //0089c638
        mov dword ptr [ebp + 0xc], ebx //0089c63b
        add edx, ebx //0089c63e
        movzx eax, byte ptr [esp + 0x14] //0089c640
        mov byte ptr [edx], al //0089c645
        mov edx, dword ptr [ebp + 8] //0089c647
        inc edx //0089c64a
        mov dword ptr [ebp + 8], edx //0089c64b
L_0089c64e:
        inc dword ptr [esp + 0x10] //0089c64e
        mov eax, dword ptr [esp + 0x2c] //0089c652
        mov edx, dword ptr [eax + 0x14] //0089c656
L_0089c659:
        inc esi //0089c659
        cmp esi, edx //0089c65a
        jl L_0089c5a3 //0089c65c
        mov ecx, dword ptr [esp + 0x10] //0089c662
        mov ebx, dword ptr [esp + 4] //0089c666
L_0089c66a:
        mov eax, ecx //0089c66a
        add esp, 0x1c //0089c66c
        pop ebp //0089c66f
        pop esi //0089c670
        pop edi //0089c671
        ret 8 //0089c672
L_0089c675:
        movzx eax, byte ptr [raceStripScratch + 0x4] //0089c675
        test al, 1 //0089c67c
        jne L_0089c6b3 //0089c67e
        or eax, 0xffffff01 //0089c680
        mov byte ptr [raceStripScratch + 0x4], al //0089c685
        call lrcTarget_007a7e44 //0089c68a
        xor edx, edx //0089c68f
        mov dword ptr [raceStripScratch + 0x18], edx //0089c691
        mov dword ptr [raceStripScratch + 0x14], edx //0089c697
        mov dword ptr [raceStripScratch + 0x10], edx //0089c69d
        mov dword ptr [raceStripScratch + 0x1c], eax //0089c6a3
        push dword ptr [raceCallback_00899aac] //0089c6a8
        call lrcTarget_007be280 //0089c6ad
        pop ecx //0089c6b2
L_0089c6b3:
        xor ecx, ecx //0089c6b3
        mov eax, dword ptr [raceStripScratch + 0x10] //0089c6b5
        cmp eax, 4 //0089c6ba
        mov dword ptr [raceStripScratch + 0x14], 0 //0089c6bd
        jge L_0089c701 //0089c6c7
        mov edi, dword ptr [raceStripScratch + 0x1c] //0089c6c9
        mov eax, dword ptr [edi] //0089c6cf
        mov ecx, edi //0089c6d1
        push 4 //0089c6d3
        push dword ptr [raceStripScratch + 0x18] //0089c6d5
        call dword ptr [eax + 0x20] //0089c6db
        mov esi, eax //0089c6de
        mov edx, dword ptr [edi] //0089c6e0
        mov ecx, edi //0089c6e2
        push esi //0089c6e4
        call dword ptr [edx + 8] //0089c6e5
        test esi, esi //0089c6e8
        je L_0089c8d4 //0089c6ea
        mov dword ptr [raceStripScratch + 0x10], eax //0089c6f0
        mov ecx, dword ptr [raceStripScratch + 0x14] //0089c6f5
        mov dword ptr [raceStripScratch + 0x18], esi //0089c6fb
L_0089c701:
        xor esi, esi //0089c701
        mov eax, dword ptr [esp + 0x2c] //0089c703
        mov edx, dword ptr [eax + 0x14] //0089c707
        test edx, edx //0089c70a
        jle L_0089c82e //0089c70c
        mov dword ptr [esp], ebp //0089c712
        mov dword ptr [esp + 4], ebx //0089c715
        mov ebx, dword ptr [esp + 0x2c] //0089c719
L_0089c71d:
        movzx eax, byte ptr [esi + ebx + 0x10] //0089c71d
        xor edi, edi //0089c722
        test ecx, ecx //0089c724
        mov byte ptr [esp + 0x18], al //0089c726
        jle L_0089c748 //0089c72a
        mov ebp, dword ptr [raceStripScratch + 0x18] //0089c72c
L_0089c732:
        movzx ebx, byte ptr [ebp + edi] //0089c732
        cmp ebx, eax //0089c737
        je L_0089c8c3 //0089c739
        inc edi //0089c73f
        cmp edi, ecx //0089c740
        jl L_0089c732 //0089c742
        mov ebx, dword ptr [esp + 0x2c] //0089c744
L_0089c748:
        xor edi, edi //0089c748
        mov ebp, dword ptr [esp] //0089c74a
        mov ebp, dword ptr [ebp + 8] //0089c74d
        mov dword ptr [esp + 0xc], ebp //0089c750
        test ebp, ebp //0089c754
        jle L_0089c780 //0089c756
        mov ebp, dword ptr [esp] //0089c758
        mov ebp, dword ptr [ebp + 0xc] //0089c75b
        mov ebx, dword ptr [esp + 0xc] //0089c75e
        mov dword ptr [esp + 0x10], ecx //0089c762
L_0089c766:
        movzx ecx, byte ptr [ebp + edi] //0089c766
        cmp ecx, eax //0089c76b
        je L_0089c8ae //0089c76d
        inc edi //0089c773
        cmp edi, ebx //0089c774
        jl L_0089c766 //0089c776
        mov ecx, dword ptr [esp + 0x10] //0089c778
        mov ebx, dword ptr [esp + 0x2c] //0089c77c
L_0089c780:
        lea ebp, [ecx + 1] //0089c780
        mov eax, dword ptr [raceStripScratch + 0x10] //0089c783
        cmp ebp, eax //0089c788
        jg L_0089c7ad //0089c78a
        add ecx, dword ptr [raceStripScratch + 0x18] //0089c78c
        movzx eax, byte ptr [esp + 0x18] //0089c792
        mov byte ptr [ecx], al //0089c797
        mov ebp, dword ptr [raceStripScratch + 0x14] //0089c799
        inc ebp //0089c79f
        mov edx, dword ptr [ebx + 0x14] //0089c7a0
        mov ecx, ebp //0089c7a3
        mov dword ptr [raceStripScratch + 0x14], ebp //0089c7a5
        jmp L_0089c821 //0089c7ab
L_0089c7ad:
        jle L_0089c7ca //0089c7ad
        add ebp, 7 //0089c7af
        mov eax, 0x80000001 //0089c7b2
        imul ebp //0089c7b7
        add edx, ebp //0089c7b9
        sar edx, 2 //0089c7bb
        sar ebp, 0x1f //0089c7be
        sub edx, ebp //0089c7c1
        add edx, edx //0089c7c3
        add edx, edx //0089c7c5
        lea ebp, [edx + edx] //0089c7c7
L_0089c7ca:
        mov ecx, dword ptr [raceStripScratch + 0x1c] //0089c7ca
        mov eax, dword ptr [ecx] //0089c7d0
        mov dword ptr [esp + 0x10], ecx //0089c7d2
        push ebp //0089c7d6
        push dword ptr [raceStripScratch + 0x18] //0089c7d7
        call dword ptr [eax + 0x20] //0089c7dd
        mov ebp, eax //0089c7e0
        mov ecx, dword ptr [esp + 0x10] //0089c7e2
        mov edx, dword ptr [ecx] //0089c7e6
        push ebp //0089c7e8
        call dword ptr [edx + 8] //0089c7e9
        test ebp, ebp //0089c7ec
        je L_0089c872 //0089c7ee
        shr eax, 0 //0089c7f4
        mov ecx, dword ptr [raceStripScratch + 0x14] //0089c7f7
        mov dword ptr [raceStripScratch + 0x10], eax //0089c7fd
        mov dword ptr [raceStripScratch + 0x18], ebp //0089c802
        add ecx, ebp //0089c808
        movzx eax, byte ptr [esp + 0x18] //0089c80a
        mov byte ptr [ecx], al //0089c80f
        mov ecx, dword ptr [raceStripScratch + 0x14] //0089c811
        inc ecx //0089c817
        mov edx, dword ptr [ebx + 0x14] //0089c818
        mov dword ptr [raceStripScratch + 0x14], ecx //0089c81b
L_0089c821:
        inc esi //0089c821
        cmp esi, edx //0089c822
        jl L_0089c71d //0089c824
        mov ebx, dword ptr [esp + 4] //0089c82a
L_0089c82e:
        mov eax, ecx //0089c82e
        add esp, 0x1c //0089c830
        pop ebp //0089c833
        pop esi //0089c834
        pop edi //0089c835
        ret 8 //0089c836
L_0089c839:
        lea ecx, [ebp + 0xc] //0089c839
        lea edi, [ebp + 8] //0089c83c
        mov ebx, 1 //0089c83f
        lea eax, [esp + 0x14] //0089c844
        push 8 //0089c848
        push eax //0089c84a
        push ebx //0089c84b
        push ebx //0089c84c
        push dword ptr [ebp + 8] //0089c84d
        push dword ptr [ebp + 0x10] //0089c850
        push edi //0089c853
        mov edx, dword ptr [esp + 0x24] //0089c854
        call lrcTarget_00796d70 //0089c858
        jmp L_0089c64e //0089c85d
L_0089c862:
        mov ebp, dword ptr [esp] //0089c862
        test edi, edi //0089c865
        jl L_0089c5d3 //0089c867
        jmp L_0089c659 //0089c86d
L_0089c872:
        mov ebp, 1 //0089c872
        lea eax, [esp + 0x18] //0089c877
        mov ecx, offset raceStripScratch + 0x18 //0089c87b
        push 8 //0089c880
        mov edx, offset raceStripScratch + 0x10 //0089c882
        push eax //0089c887
        push ebp //0089c888
        push ebp //0089c889
        push dword ptr [raceStripScratch + 0x14] //0089c88a
        push dword ptr [raceStripScratch + 0x1c] //0089c890
        push offset raceStripScratch + 0x14 //0089c896
        call lrcTarget_00796d70 //0089c89b
        mov ecx, dword ptr [raceStripScratch + 0x14] //0089c8a0
        mov edx, dword ptr [ebx + 0x14] //0089c8a6
        jmp L_0089c821 //0089c8a9
L_0089c8ae:
        mov ecx, dword ptr [esp + 0x10] //0089c8ae
        mov ebx, dword ptr [esp + 0x2c] //0089c8b2
        test edi, edi //0089c8b6
        jl L_0089c780 //0089c8b8
        jmp L_0089c821 //0089c8be
L_0089c8c3:
        mov ebx, dword ptr [esp + 0x2c] //0089c8c3
        test edi, edi //0089c8c7
        jl L_0089c748 //0089c8c9
        jmp L_0089c821 //0089c8cf
L_0089c8d4:
        mov ecx, dword ptr [raceStripScratch + 0x14] //0089c8d4
        jmp L_0089c701 //0089c8da
    }
}
