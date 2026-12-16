#include "GameCameraSelection.h"
#include "GameMultiplayerLua.h"
#include <stdexcept>

namespace lrc::game {
namespace {
GameCameraSelectionServices* cameraSelection;
// BEGIN GAME CAMERA SELECTION KERNELS
NativeReplayCameraController* __fastcall cameraGroupController(NativeReplaySceneGroup*);
NativeReplaySceneStage* __fastcall cameraGroupStage(NativeReplaySceneGroup*);
void __fastcall cameraSelect(NativeReplaySceneGate*,void*,std::int32_t,std::uint32_t);
NativeReplaySceneStage* __fastcall cameraNextStage(NativeReplaySceneGroup*,void*,std::uint32_t);
void __fastcall cameraValidateStage(NativeReplaySceneGate*,void*,std::uint32_t);
void __fastcall cameraSelectFirst(NativeReplaySceneGate*,void*,std::uint32_t);
void __fastcall cameraGroupFirst(NativeReplaySceneGroup*,void*,std::uint32_t);
NativeReplaySceneStage* __fastcall cameraCurrentStage(NativeReplaySceneGate*);
int __cdecl cameraMultiplayerSwitch(lua_State*);
__declspec(naked) NativeReplayCameraController* __fastcall cameraGroupController(NativeReplaySceneGroup*) { //006dfd80
    __asm {
    cameraGroupController_006dfd80:
        CMP dword ptr [ecx + 4], 0
    cameraGroupController_006dfd84:
        JNE cameraGroupController_006dfd89
    cameraGroupController_006dfd86:
        XOR eax, eax
    cameraGroupController_006dfd88:
        RET
    cameraGroupController_006dfd89:
        MOV eax, dword ptr [ecx + 8]
    cameraGroupController_006dfd8c:
        MOV ecx, dword ptr [eax]
    cameraGroupController_006dfd8e:
        TEST ecx, ecx
    cameraGroupController_006dfd90:
        JE cameraGroupController_006dfd86
    cameraGroupController_006dfd92:
        MOV eax, dword ptr [ecx]
    cameraGroupController_006dfd94:
        CALL dword ptr [eax + 8]
    cameraGroupController_006dfd97:
        RET
    }
}
__declspec(naked) NativeReplaySceneStage* __fastcall cameraGroupStage(NativeReplaySceneGroup*) { //006e0264
    __asm {
    cameraGroupStage_006e0264:
        MOV eax, dword ptr [ecx + 0x10]
    cameraGroupStage_006e0267:
        TEST eax, eax
    cameraGroupStage_006e0269:
        JL cameraGroupStage_006e027b
    cameraGroupStage_006e026b:
        CMP eax, dword ptr [ecx + 4]
    cameraGroupStage_006e026e:
        JGE cameraGroupStage_006e0277
    cameraGroupStage_006e0270:
        MOV edx, 1
    cameraGroupStage_006e0275:
        JMP cameraGroupStage_006e027d
    cameraGroupStage_006e0277:
        XOR edx, edx
    cameraGroupStage_006e0279:
        JMP cameraGroupStage_006e027d
    cameraGroupStage_006e027b:
        XOR edx, edx
    cameraGroupStage_006e027d:
        TEST edx, edx
    cameraGroupStage_006e027f:
        JNE cameraGroupStage_006e0284
    cameraGroupStage_006e0281:
        XOR eax, eax
    cameraGroupStage_006e0283:
        RET
    cameraGroupStage_006e0284:
        MOV edx, dword ptr [ecx + 8]
    cameraGroupStage_006e0287:
        MOV eax, dword ptr [edx + eax*4]
    cameraGroupStage_006e028a:
        RET
    }
}
__declspec(naked) void __fastcall cameraSelect(NativeReplaySceneGate*,void*,std::int32_t,std::uint32_t) { //006e053c
    __asm {
    cameraSelect_006e053c:
        PUSH edi
    cameraSelect_006e053d:
        PUSH esi
    cameraSelect_006e053e:
        PUSH ebp
    cameraSelect_006e053f:
        PUSH ebx
    cameraSelect_006e0540:
        MOV edi, ecx
    cameraSelect_006e0542:
        MOV esi, dword ptr [esp + 0x14]
    cameraSelect_006e0546:
        CMP esi, dword ptr [edi + 0x38]
    cameraSelect_006e0549:
        JNE cameraSelect_006e0553
    cameraSelect_006e054b:
        MOV eax, dword ptr [edi + 0x3c]
    cameraSelect_006e054e:
        JMP cameraSelect_006e05f9
    cameraSelect_006e0553:
        MOV dword ptr [edi + 0x38], esi
    cameraSelect_006e0556:
        MOV eax, dword ptr [edi + 0x30]
    cameraSelect_006e0559:
        MOV ebp, dword ptr [eax + esi*4]
    cameraSelect_006e055c:
        MOV ebx, dword ptr [ebp + 0x10]
    cameraSelect_006e055f:
        TEST ebx, ebx
    cameraSelect_006e0561:
        JL cameraSelect_006e0573
    cameraSelect_006e0563:
        CMP ebx, dword ptr [ebp + 4]
    cameraSelect_006e0566:
        JGE cameraSelect_006e056f
    cameraSelect_006e0568:
        MOV eax, 1
    cameraSelect_006e056d:
        JMP cameraSelect_006e0575
    cameraSelect_006e056f:
        XOR eax, eax
    cameraSelect_006e0571:
        JMP cameraSelect_006e0575
    cameraSelect_006e0573:
        XOR eax, eax
    cameraSelect_006e0575:
        TEST eax, eax
    cameraSelect_006e0577:
        JNE cameraSelect_006e057d
    cameraSelect_006e0579:
        XOR eax, eax
    cameraSelect_006e057b:
        JMP cameraSelect_006e0583
    cameraSelect_006e057d:
        MOV eax, dword ptr [ebp + 8]
    cameraSelect_006e0580:
        MOV eax, dword ptr [eax + ebx*4]
    cameraSelect_006e0583:
        TEST eax, eax
    cameraSelect_006e0585:
        JE cameraSelect_006e05b0
    cameraSelect_006e0587:
        TEST ebx, ebx
    cameraSelect_006e0589:
        JL cameraSelect_006e059b
    cameraSelect_006e058b:
        CMP ebx, dword ptr [ebp + 4]
    cameraSelect_006e058e:
        JGE cameraSelect_006e0597
    cameraSelect_006e0590:
        MOV eax, 1
    cameraSelect_006e0595:
        JMP cameraSelect_006e059d
    cameraSelect_006e0597:
        XOR eax, eax
    cameraSelect_006e0599:
        JMP cameraSelect_006e059d
    cameraSelect_006e059b:
        XOR eax, eax
    cameraSelect_006e059d:
        TEST eax, eax
    cameraSelect_006e059f:
        JNE cameraSelect_006e05a5
    cameraSelect_006e05a1:
        XOR ecx, ecx
    cameraSelect_006e05a3:
        JMP cameraSelect_006e05ab
    cameraSelect_006e05a5:
        MOV eax, dword ptr [ebp + 8]
    cameraSelect_006e05a8:
        MOV ecx, dword ptr [eax + ebx*4]
    cameraSelect_006e05ab:
        MOV eax, dword ptr [ecx]
    cameraSelect_006e05ad:
        CALL dword ptr [eax + 0x14]
    cameraSelect_006e05b0:
        MOV dword ptr [ebp + 0x10], ebx
    cameraSelect_006e05b3:
        CMP ebx, -1
    cameraSelect_006e05b6:
        JE cameraSelect_006e05eb
    cameraSelect_006e05b8:
        TEST ebx, ebx
    cameraSelect_006e05ba:
        JL cameraSelect_006e05cc
    cameraSelect_006e05bc:
        CMP ebx, dword ptr [ebp + 4]
    cameraSelect_006e05bf:
        JGE cameraSelect_006e05c8
    cameraSelect_006e05c1:
        MOV eax, 1
    cameraSelect_006e05c6:
        JMP cameraSelect_006e05ce
    cameraSelect_006e05c8:
        XOR eax, eax
    cameraSelect_006e05ca:
        JMP cameraSelect_006e05ce
    cameraSelect_006e05cc:
        XOR eax, eax
    cameraSelect_006e05ce:
        TEST eax, eax
    cameraSelect_006e05d0:
        JNE cameraSelect_006e05d6
    cameraSelect_006e05d2:
        XOR eax, eax
    cameraSelect_006e05d4:
        JMP cameraSelect_006e05dc
    cameraSelect_006e05d6:
        MOV eax, dword ptr [ebp + 8]
    cameraSelect_006e05d9:
        MOV eax, dword ptr [eax + ebx*4]
    cameraSelect_006e05dc:
        TEST eax, eax
    cameraSelect_006e05de:
        JE cameraSelect_006e05eb
    cameraSelect_006e05e0:
        MOV eax, dword ptr [ebp + 8]
    cameraSelect_006e05e3:
        MOV ecx, dword ptr [eax + ebx*4]
    cameraSelect_006e05e6:
        MOV edx, dword ptr [ecx]
    cameraSelect_006e05e8:
        CALL dword ptr [edx + 0x10]
    cameraSelect_006e05eb:
        MOV eax, dword ptr [edi + 0x30]
    cameraSelect_006e05ee:
        MOV ecx, dword ptr [eax + esi*4]
    cameraSelect_006e05f1:
        CALL cameraGroupStage
    cameraSelect_006e05f6:
        MOV dword ptr [edi + 0x3c], eax
    cameraSelect_006e05f9:
        TEST eax, eax
    cameraSelect_006e05fb:
        JE cameraSelect_006e0610
    cameraSelect_006e05fd:
        MOV eax, dword ptr [esp + 0x18]
    cameraSelect_006e0601:
        MOV ecx, edi
    cameraSelect_006e0603:
        PUSH eax
    cameraSelect_006e0604:
        CALL cameraValidateStage
    cameraSelect_006e0609:
        POP ebx
    cameraSelect_006e060a:
        POP ebp
    cameraSelect_006e060b:
        POP esi
    cameraSelect_006e060c:
        POP edi
    cameraSelect_006e060d:
        RET 8
    cameraSelect_006e0610:
        MOV edx, dword ptr [edi + 0x30]
    cameraSelect_006e0613:
        MOV eax, dword ptr [esp + 0x18]
    cameraSelect_006e0617:
        MOV ecx, dword ptr [edx + esi*4]
    cameraSelect_006e061a:
        PUSH eax
    cameraSelect_006e061b:
        CALL cameraNextStage
    cameraSelect_006e0620:
        MOV dword ptr [edi + 0x3c], eax
    cameraSelect_006e0623:
        JMP cameraSelect_006e05fd
    }
}
__declspec(naked) NativeReplaySceneStage* __fastcall cameraNextStage(NativeReplaySceneGroup*,void*,std::uint32_t) { //006e0628
    __asm {
    cameraNextStage_006e0628:
        PUSH edi
    cameraNextStage_006e0629:
        PUSH esi
    cameraNextStage_006e062a:
        PUSH ebp
    cameraNextStage_006e062b:
        PUSH ebx
    cameraNextStage_006e062c:
        MOV esi, ecx
    cameraNextStage_006e062e:
        MOV ecx, dword ptr [esp + 0x14]
    cameraNextStage_006e0632:
        MOV edx, dword ptr [esi + 0x10]
    cameraNextStage_006e0635:
        LEA ebp, [edx + 1]
    cameraNextStage_006e0638:
        MOV eax, dword ptr [esi + 4]
    cameraNextStage_006e063b:
        TEST eax, eax
    cameraNextStage_006e063d:
        JE cameraNextStage_006e0662
    cameraNextStage_006e063f:
        TEST ebp, ebp
    cameraNextStage_006e0641:
        JL cameraNextStage_006e065b
    cameraNextStage_006e0643:
        CMP ebp, eax
    cameraNextStage_006e0645:
        JGE cameraNextStage_006e065b
    cameraNextStage_006e0647:
        MOV edi, dword ptr [esi + 8]
    cameraNextStage_006e064a:
        MOV ebx, dword ptr [edi + ebp*4]
    cameraNextStage_006e064d:
        TEST dword ptr [ebx + 4], ecx
    cameraNextStage_006e0650:
        JNE cameraNextStage_006e0667
    cameraNextStage_006e0652:
        INC ebp
    cameraNextStage_006e0653:
        TEST ebp, ebp
    cameraNextStage_006e0655:
        JL cameraNextStage_006e065b
    cameraNextStage_006e0657:
        CMP ebp, eax
    cameraNextStage_006e0659:
        JL cameraNextStage_006e064a
    cameraNextStage_006e065b:
        MOV ebp, 0xffffffff
    cameraNextStage_006e0660:
        JMP cameraNextStage_006e0667
    cameraNextStage_006e0662:
        MOV ebp, 0xffffffff
    cameraNextStage_006e0667:
        CMP ebp, -1
    cameraNextStage_006e066a:
        JE cameraNextStage_006e0712
    cameraNextStage_006e0670:
        TEST edx, edx
    cameraNextStage_006e0672:
        JL cameraNextStage_006e0683
    cameraNextStage_006e0674:
        CMP edx, eax
    cameraNextStage_006e0676:
        JGE cameraNextStage_006e067f
    cameraNextStage_006e0678:
        MOV edi, 1
    cameraNextStage_006e067d:
        JMP cameraNextStage_006e0685
    cameraNextStage_006e067f:
        XOR edi, edi
    cameraNextStage_006e0681:
        JMP cameraNextStage_006e0685
    cameraNextStage_006e0683:
        XOR edi, edi
    cameraNextStage_006e0685:
        TEST edi, edi
    cameraNextStage_006e0687:
        JNE cameraNextStage_006e068d
    cameraNextStage_006e0689:
        XOR edi, edi
    cameraNextStage_006e068b:
        JMP cameraNextStage_006e0693
    cameraNextStage_006e068d:
        MOV edi, dword ptr [esi + 8]
    cameraNextStage_006e0690:
        MOV edi, dword ptr [edi + edx*4]
    cameraNextStage_006e0693:
        TEST edi, edi
    cameraNextStage_006e0695:
        JE cameraNextStage_006e06bf
    cameraNextStage_006e0697:
        TEST edx, edx
    cameraNextStage_006e0699:
        JL cameraNextStage_006e06aa
    cameraNextStage_006e069b:
        CMP edx, eax
    cameraNextStage_006e069d:
        JGE cameraNextStage_006e06a6
    cameraNextStage_006e069f:
        MOV eax, 1
    cameraNextStage_006e06a4:
        JMP cameraNextStage_006e06ac
    cameraNextStage_006e06a6:
        XOR eax, eax
    cameraNextStage_006e06a8:
        JMP cameraNextStage_006e06ac
    cameraNextStage_006e06aa:
        XOR eax, eax
    cameraNextStage_006e06ac:
        TEST eax, eax
    cameraNextStage_006e06ae:
        JNE cameraNextStage_006e06b4
    cameraNextStage_006e06b0:
        XOR ecx, ecx
    cameraNextStage_006e06b2:
        JMP cameraNextStage_006e06ba
    cameraNextStage_006e06b4:
        MOV eax, dword ptr [esi + 8]
    cameraNextStage_006e06b7:
        MOV ecx, dword ptr [eax + edx*4]
    cameraNextStage_006e06ba:
        MOV eax, dword ptr [ecx]
    cameraNextStage_006e06bc:
        CALL dword ptr [eax + 0x14]
    cameraNextStage_006e06bf:
        MOV dword ptr [esi + 0x10], ebp
    cameraNextStage_006e06c2:
        CMP ebp, -1
    cameraNextStage_006e06c5:
        JE cameraNextStage_006e0703
    cameraNextStage_006e06c7:
        TEST ebp, ebp
    cameraNextStage_006e06c9:
        JL cameraNextStage_006e06db
    cameraNextStage_006e06cb:
        CMP ebp, dword ptr [esi + 4]
    cameraNextStage_006e06ce:
        JGE cameraNextStage_006e06d7
    cameraNextStage_006e06d0:
        MOV eax, 1
    cameraNextStage_006e06d5:
        JMP cameraNextStage_006e06dd
    cameraNextStage_006e06d7:
        XOR eax, eax
    cameraNextStage_006e06d9:
        JMP cameraNextStage_006e06dd
    cameraNextStage_006e06db:
        XOR eax, eax
    cameraNextStage_006e06dd:
        MOV edx, dword ptr [esi + 8]
    cameraNextStage_006e06e0:
        ADD ebp, ebp
    cameraNextStage_006e06e2:
        TEST eax, eax
    cameraNextStage_006e06e4:
        JNE cameraNextStage_006e06ed
    cameraNextStage_006e06e6:
        XOR eax, eax
    cameraNextStage_006e06e8:
        MOV ecx, dword ptr [edx + ebp*2]
    cameraNextStage_006e06eb:
        JMP cameraNextStage_006e06f2
    cameraNextStage_006e06ed:
        MOV ecx, dword ptr [edx + ebp*2]
    cameraNextStage_006e06f0:
        MOV eax, ecx
    cameraNextStage_006e06f2:
        TEST eax, eax
    cameraNextStage_006e06f4:
        JE cameraNextStage_006e0709
    cameraNextStage_006e06f6:
        MOV eax, dword ptr [ecx]
    cameraNextStage_006e06f8:
        CALL dword ptr [eax + 0x10]
    cameraNextStage_006e06fb:
        MOV eax, dword ptr [esi + 8]
    cameraNextStage_006e06fe:
        MOV ecx, dword ptr [eax + ebp*2]
    cameraNextStage_006e0701:
        JMP cameraNextStage_006e0709
    cameraNextStage_006e0703:
        MOV eax, dword ptr [esi + 8]
    cameraNextStage_006e0706:
        MOV ecx, dword ptr [eax + ebp*4]
    cameraNextStage_006e0709:
        MOV eax, ecx
    cameraNextStage_006e070b:
        POP ebx
    cameraNextStage_006e070c:
        POP ebp
    cameraNextStage_006e070d:
        POP esi
    cameraNextStage_006e070e:
        POP edi
    cameraNextStage_006e070f:
        RET 4
    cameraNextStage_006e0712:
        XOR ebp, ebp
    cameraNextStage_006e0714:
        TEST eax, eax
    cameraNextStage_006e0716:
        JE cameraNextStage_006e0735
    cameraNextStage_006e0718:
        JLE cameraNextStage_006e072e
    cameraNextStage_006e071a:
        MOV edi, dword ptr [esi + 8]
    cameraNextStage_006e071d:
        MOV ebx, dword ptr [edi + ebp*4]
    cameraNextStage_006e0720:
        TEST dword ptr [ebx + 4], ecx
    cameraNextStage_006e0723:
        JNE cameraNextStage_006e073a
    cameraNextStage_006e0725:
        INC ebp
    cameraNextStage_006e0726:
        TEST ebp, ebp
    cameraNextStage_006e0728:
        JL cameraNextStage_006e072e
    cameraNextStage_006e072a:
        CMP ebp, eax
    cameraNextStage_006e072c:
        JL cameraNextStage_006e071d
    cameraNextStage_006e072e:
        MOV ebp, 0xffffffff
    cameraNextStage_006e0733:
        JMP cameraNextStage_006e073a
    cameraNextStage_006e0735:
        MOV ebp, 0xffffffff
    cameraNextStage_006e073a:
        CMP ebp, -1
    cameraNextStage_006e073d:
        JNE cameraNextStage_006e0670
    cameraNextStage_006e0743:
        XOR eax, eax
    cameraNextStage_006e0745:
        POP ebx
    cameraNextStage_006e0746:
        POP ebp
    cameraNextStage_006e0747:
        POP esi
    cameraNextStage_006e0748:
        POP edi
    cameraNextStage_006e0749:
        RET 4
    }
}
__declspec(naked) void __fastcall cameraValidateStage(NativeReplaySceneGate*,void*,std::uint32_t) { //006e074c
    __asm {
    cameraValidateStage_006e074c:
        MOV edx, dword ptr [esp + 4]
    cameraValidateStage_006e0750:
        MOV eax, dword ptr [ecx + 0x3c]
    cameraValidateStage_006e0753:
        TEST eax, eax
    cameraValidateStage_006e0755:
        JE cameraValidateStage_006e075c
    cameraValidateStage_006e0757:
        TEST dword ptr [eax + 4], edx
    cameraValidateStage_006e075a:
        JNE cameraValidateStage_006e0762
    cameraValidateStage_006e075c:
        PUSH edx
    cameraValidateStage_006e075d:
        CALL cameraSelectFirst
    cameraValidateStage_006e0762:
        RET 4
    }
}
__declspec(naked) void __fastcall cameraSelectFirst(NativeReplaySceneGate*,void*,std::uint32_t) { //006e0768
    __asm {
    cameraSelectFirst_006e0768:
        MOV edx, dword ptr [ecx + 0x38]
    cameraSelectFirst_006e076b:
        CMP edx, -1
    cameraSelectFirst_006e076e:
        JE cameraSelectFirst_006e077f
    cameraSelectFirst_006e0770:
        MOV eax, dword ptr [ecx + 0x30]
    cameraSelectFirst_006e0773:
        MOV ecx, dword ptr [eax + edx*4]
    cameraSelectFirst_006e0776:
        PUSH dword ptr [esp + 4]
    cameraSelectFirst_006e077a:
        CALL cameraGroupFirst
    cameraSelectFirst_006e077f:
        RET 4
    }
}
__declspec(naked) void __fastcall cameraGroupFirst(NativeReplaySceneGroup*,void*,std::uint32_t) { //006e0784
    __asm {
    cameraGroupFirst_006e0784:
        PUSH edi
    cameraGroupFirst_006e0785:
        PUSH esi
    cameraGroupFirst_006e0786:
        PUSH ebp
    cameraGroupFirst_006e0787:
        MOV esi, ecx
    cameraGroupFirst_006e0789:
        MOV ecx, dword ptr [esp + 0x10]
    cameraGroupFirst_006e078d:
        XOR ebp, ebp
    cameraGroupFirst_006e078f:
        MOV eax, dword ptr [esi + 4]
    cameraGroupFirst_006e0792:
        TEST eax, eax
    cameraGroupFirst_006e0794:
        JE cameraGroupFirst_006e07b3
    cameraGroupFirst_006e0796:
        JLE cameraGroupFirst_006e07ac
    cameraGroupFirst_006e0798:
        MOV edx, dword ptr [esi + 8]
    cameraGroupFirst_006e079b:
        MOV edi, dword ptr [edx + ebp*4]
    cameraGroupFirst_006e079e:
        TEST dword ptr [edi + 4], ecx
    cameraGroupFirst_006e07a1:
        JNE cameraGroupFirst_006e07b8
    cameraGroupFirst_006e07a3:
        INC ebp
    cameraGroupFirst_006e07a4:
        TEST ebp, ebp
    cameraGroupFirst_006e07a6:
        JL cameraGroupFirst_006e07ac
    cameraGroupFirst_006e07a8:
        CMP ebp, eax
    cameraGroupFirst_006e07aa:
        JL cameraGroupFirst_006e079b
    cameraGroupFirst_006e07ac:
        MOV ebp, 0xffffffff
    cameraGroupFirst_006e07b1:
        JMP cameraGroupFirst_006e07b8
    cameraGroupFirst_006e07b3:
        MOV ebp, 0xffffffff
    cameraGroupFirst_006e07b8:
        CMP ebp, -1
    cameraGroupFirst_006e07bb:
        JE cameraGroupFirst_006e0856
    cameraGroupFirst_006e07c1:
        MOV edx, dword ptr [esi + 0x10]
    cameraGroupFirst_006e07c4:
        CMP edx, ebp
    cameraGroupFirst_006e07c6:
        JE cameraGroupFirst_006e0856
    cameraGroupFirst_006e07cc:
        TEST edx, edx
    cameraGroupFirst_006e07ce:
        JL cameraGroupFirst_006e07df
    cameraGroupFirst_006e07d0:
        CMP edx, eax
    cameraGroupFirst_006e07d2:
        JGE cameraGroupFirst_006e07db
    cameraGroupFirst_006e07d4:
        MOV ecx, 1
    cameraGroupFirst_006e07d9:
        JMP cameraGroupFirst_006e07e1
    cameraGroupFirst_006e07db:
        XOR ecx, ecx
    cameraGroupFirst_006e07dd:
        JMP cameraGroupFirst_006e07e1
    cameraGroupFirst_006e07df:
        XOR ecx, ecx
    cameraGroupFirst_006e07e1:
        TEST ecx, ecx
    cameraGroupFirst_006e07e3:
        JNE cameraGroupFirst_006e07e9
    cameraGroupFirst_006e07e5:
        XOR ecx, ecx
    cameraGroupFirst_006e07e7:
        JMP cameraGroupFirst_006e07ef
    cameraGroupFirst_006e07e9:
        MOV ecx, dword ptr [esi + 8]
    cameraGroupFirst_006e07ec:
        MOV ecx, dword ptr [ecx + edx*4]
    cameraGroupFirst_006e07ef:
        TEST ecx, ecx
    cameraGroupFirst_006e07f1:
        JE cameraGroupFirst_006e081b
    cameraGroupFirst_006e07f3:
        TEST edx, edx
    cameraGroupFirst_006e07f5:
        JL cameraGroupFirst_006e0806
    cameraGroupFirst_006e07f7:
        CMP edx, eax
    cameraGroupFirst_006e07f9:
        JGE cameraGroupFirst_006e0802
    cameraGroupFirst_006e07fb:
        MOV eax, 1
    cameraGroupFirst_006e0800:
        JMP cameraGroupFirst_006e0808
    cameraGroupFirst_006e0802:
        XOR eax, eax
    cameraGroupFirst_006e0804:
        JMP cameraGroupFirst_006e0808
    cameraGroupFirst_006e0806:
        XOR eax, eax
    cameraGroupFirst_006e0808:
        TEST eax, eax
    cameraGroupFirst_006e080a:
        JNE cameraGroupFirst_006e0810
    cameraGroupFirst_006e080c:
        XOR ecx, ecx
    cameraGroupFirst_006e080e:
        JMP cameraGroupFirst_006e0816
    cameraGroupFirst_006e0810:
        MOV eax, dword ptr [esi + 8]
    cameraGroupFirst_006e0813:
        MOV ecx, dword ptr [eax + edx*4]
    cameraGroupFirst_006e0816:
        MOV eax, dword ptr [ecx]
    cameraGroupFirst_006e0818:
        CALL dword ptr [eax + 0x14]
    cameraGroupFirst_006e081b:
        MOV dword ptr [esi + 0x10], ebp
    cameraGroupFirst_006e081e:
        CMP ebp, -1
    cameraGroupFirst_006e0821:
        JE cameraGroupFirst_006e0856
    cameraGroupFirst_006e0823:
        TEST ebp, ebp
    cameraGroupFirst_006e0825:
        JL cameraGroupFirst_006e0837
    cameraGroupFirst_006e0827:
        CMP ebp, dword ptr [esi + 4]
    cameraGroupFirst_006e082a:
        JGE cameraGroupFirst_006e0833
    cameraGroupFirst_006e082c:
        MOV eax, 1
    cameraGroupFirst_006e0831:
        JMP cameraGroupFirst_006e0839
    cameraGroupFirst_006e0833:
        XOR eax, eax
    cameraGroupFirst_006e0835:
        JMP cameraGroupFirst_006e0839
    cameraGroupFirst_006e0837:
        XOR eax, eax
    cameraGroupFirst_006e0839:
        TEST eax, eax
    cameraGroupFirst_006e083b:
        JNE cameraGroupFirst_006e0841
    cameraGroupFirst_006e083d:
        XOR eax, eax
    cameraGroupFirst_006e083f:
        JMP cameraGroupFirst_006e0847
    cameraGroupFirst_006e0841:
        MOV eax, dword ptr [esi + 8]
    cameraGroupFirst_006e0844:
        MOV eax, dword ptr [eax + ebp*4]
    cameraGroupFirst_006e0847:
        TEST eax, eax
    cameraGroupFirst_006e0849:
        JE cameraGroupFirst_006e0856
    cameraGroupFirst_006e084b:
        MOV eax, dword ptr [esi + 8]
    cameraGroupFirst_006e084e:
        MOV ecx, dword ptr [eax + ebp*4]
    cameraGroupFirst_006e0851:
        MOV edx, dword ptr [ecx]
    cameraGroupFirst_006e0853:
        CALL dword ptr [edx + 0x10]
    cameraGroupFirst_006e0856:
        POP ebp
    cameraGroupFirst_006e0857:
        POP esi
    cameraGroupFirst_006e0858:
        POP edi
    cameraGroupFirst_006e0859:
        RET 4
    }
}
__declspec(naked) NativeReplaySceneStage* __fastcall cameraCurrentStage(NativeReplaySceneGate*) { //006e0bc4
    __asm {
    cameraCurrentStage_006e0bc4:
        PUSH edi
    cameraCurrentStage_006e0bc5:
        MOV edi, ecx
    cameraCurrentStage_006e0bc7:
        MOV edx, dword ptr [edi + 0x38]
    cameraCurrentStage_006e0bca:
        CMP edx, -1
    cameraCurrentStage_006e0bcd:
        JE cameraCurrentStage_006e0bdf
    cameraCurrentStage_006e0bcf:
        MOV eax, dword ptr [edi + 0x30]
    cameraCurrentStage_006e0bd2:
        MOV ecx, dword ptr [eax + edx*4]
    cameraCurrentStage_006e0bd5:
        CALL cameraGroupStage
    cameraCurrentStage_006e0bda:
        MOV dword ptr [edi + 0x3c], eax
    cameraCurrentStage_006e0bdd:
        POP edi
    cameraCurrentStage_006e0bde:
        RET
    cameraCurrentStage_006e0bdf:
        MOV dword ptr [edi + 0x3c], 0
    cameraCurrentStage_006e0be6:
        XOR eax, eax
    cameraCurrentStage_006e0be8:
        POP edi
    cameraCurrentStage_006e0be9:
        RET
    }
}
__declspec(naked) int __cdecl cameraMultiplayerSwitch(lua_State*) { //0052d18c
    __asm {
    cameraMultiplayerSwitch_0052d18c:
        PUSH esi
    cameraMultiplayerSwitch_0052d18d:
        PUSH ebx
    cameraMultiplayerSwitch_0052d18e:
        CALL NativeGameCameraGate
    cameraMultiplayerSwitch_0052d193:
        MOV eax, dword ptr [eax + 0x38]
    cameraMultiplayerSwitch_0052d196:
        MOV ebx, eax
    cameraMultiplayerSwitch_0052d198:
        MOV esi, eax
    cameraMultiplayerSwitch_0052d19a:
        CALL NativeGameCameraGate
    cameraMultiplayerSwitch_0052d19f:
        MOV ecx, dword ptr [eax + 0x2c]
    cameraMultiplayerSwitch_0052d1a2:
        INC ebx
    cameraMultiplayerSwitch_0052d1a3:
        MOV eax, ebx
    cameraMultiplayerSwitch_0052d1a5:
        CDQ
    cameraMultiplayerSwitch_0052d1a6:
        IDIV ecx
    cameraMultiplayerSwitch_0052d1a8:
        MOV ebx, edx
    cameraMultiplayerSwitch_0052d1aa:
        CMP ebx, esi
    cameraMultiplayerSwitch_0052d1ac:
        JE cameraMultiplayerSwitch_0052d1d0
    cameraMultiplayerSwitch_0052d1ae:
        CALL NativeGameCameraGate
    cameraMultiplayerSwitch_0052d1b3:
        MOV ecx, dword ptr [eax + 0x30]
    cameraMultiplayerSwitch_0052d1b6:
        MOV ecx, dword ptr [ecx + ebx*4]
    cameraMultiplayerSwitch_0052d1b9:
        CALL cameraGroupController
    cameraMultiplayerSwitch_0052d1be:
        TEST eax, eax
    cameraMultiplayerSwitch_0052d1c0:
        JE cameraMultiplayerSwitch_0052d19a
    cameraMultiplayerSwitch_0052d1c2:
        TEST dword ptr [eax - 0x360], 0x10000
    cameraMultiplayerSwitch_0052d1cc:
        JNE cameraMultiplayerSwitch_0052d19a
    cameraMultiplayerSwitch_0052d1ce:
        JMP cameraMultiplayerSwitch_0052d1d5
    cameraMultiplayerSwitch_0052d1d0:
        XOR eax, eax
    cameraMultiplayerSwitch_0052d1d2:
        POP ebx
    cameraMultiplayerSwitch_0052d1d3:
        POP esi
    cameraMultiplayerSwitch_0052d1d4:
        RET
    cameraMultiplayerSwitch_0052d1d5:
        CALL NativeGameCameraGate
    cameraMultiplayerSwitch_0052d1da:
        PUSH 1
    cameraMultiplayerSwitch_0052d1dc:
        MOV ecx, eax
    cameraMultiplayerSwitch_0052d1de:
        PUSH ebx
    cameraMultiplayerSwitch_0052d1df:
        CALL cameraSelect
    cameraMultiplayerSwitch_0052d1e4:
        JMP cameraMultiplayerSwitch_0052d1d0
    }
}
// END GAME CAMERA SELECTION KERNELS
}
GameCameraSelectionServices::GameCameraSelectionServices(NativeReplaySceneGate& owner) noexcept : gate(owner) {}
GameCameraSelectionServices::~GameCameraSelectionServices() { Deactivate(); }
void GameCameraSelectionServices::Activate() {
    if (cameraSelection && cameraSelection != this)
        throw std::logic_error("Game camera selection owner is already active");
    cameraSelection = this;
}
void GameCameraSelectionServices::Deactivate() noexcept {
    if (cameraSelection == this) cameraSelection = nullptr;
}
GameCameraSelectionServices& GameCameraSelectionServices::Required() {
    if (!cameraSelection) throw std::logic_error("Game camera selection owner is not active");
    return *cameraSelection;
}
NativeReplaySceneGate* NativeGameCameraGate() { return &GameCameraSelectionServices::Required().gate; }
NativeReplayCameraController* __fastcall QueryGameCameraController(NativeReplaySceneGroup* group) {
    return cameraGroupController(group); //only the first group entry is queried
}
NativeReplaySceneStage* __fastcall CurrentGameCameraStage(NativeReplaySceneGate* owner) {
    return cameraCurrentStage(owner);
}
void __fastcall SelectGameCamera(NativeReplaySceneGate* owner, void*,
    std::int32_t index, std::uint32_t mask) { cameraSelect(owner, nullptr, index, mask); }
namespace GameMultiplayerLua {
int multi_switchCam(lua_State* state) { return cameraMultiplayerSwitch(state); } //0052d18c, no Lua arguments
}
}
