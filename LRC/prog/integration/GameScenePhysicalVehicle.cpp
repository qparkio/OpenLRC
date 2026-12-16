#include "GameApplicationSceneLoadingCalls.h"

namespace lrc::game {

// Complete original00486438, native ECX receiver/one stack argument/RET04.
// This entry owns neither the physical object nor its renderer/controllers.
// It restores initial body positions, then calls the object's genuine +4c,
// +00 and +20 dispatch slots in original order. SceneVehicleResource005489ec
// remains a separate, explicitly unfinished resource-construction stage.
__declspec(naked) void __fastcall SetSceneVehicleTransform00486438(
    NativeScoreVehicle*, void*, const NativeScoreTransform*) {
    __asm {
        PUSH EBX
        SUB ESP,0x3c
        MOV EBX,ECX
        XOR ECX,ECX
        CMP dword ptr [EBX + 0x1c0],0
        JLE sceneTransform_004864c3
    sceneTransform_00486449:
        LEA EAX,[ECX + ECX]
        ADD EAX,EAX
        LEA EDX,[EAX + EAX]
        ADD EDX,EAX
        LEA EAX,[ECX + ECX]
        ADD EAX,EAX
        ADD EAX,EAX
        ADD EAX,EAX
        ADD EAX,EAX
        ADD EAX,EAX
        MOV dword ptr [ESP + 8],ESI
        MOV dword ptr [ESP + 4],EDI
        MOV dword ptr [ESP],EBP
    sceneTransform_0048646b:
        MOV ESI,dword ptr [EBX + 0x54]
        MOV EDI,dword ptr [EBX + 0x1c4]
        MOV EBP,dword ptr [EDX + ESI]
        MOV dword ptr [EAX + EDI + 0x20],EBP
        MOV EBP,dword ptr [EDX + ESI + 4]
        INC ECX
        MOV dword ptr [EAX + EDI + 0x24],EBP
        MOV EBP,dword ptr [EDX + ESI + 8]
        ADD EDX,0xc
        MOV dword ptr [EAX + EDI + 0x28],EBP
        MOV EBP,dword ptr [EBX + 0x1c4]
        MOV ESI,dword ptr [EAX + EBP + 0x20]
        MOV dword ptr [EAX + EBP + 0x2c],ESI
        MOV ESI,dword ptr [EAX + EBP + 0x24]
        MOV dword ptr [EAX + EBP + 0x30],ESI
        MOV ESI,dword ptr [EAX + EBP + 0x28]
        MOV dword ptr [EAX + EBP + 0x34],ESI
        ADD EAX,0x40
        CMP ECX,dword ptr [EBX + 0x1c0]
        JL sceneTransform_0048646b
        MOV ESI,dword ptr [ESP + 8]
        MOV EDI,dword ptr [ESP + 4]
        MOV EBP,dword ptr [ESP]
    sceneTransform_004864c3:
        MOV EAX,dword ptr [EBX]
        MOV ECX,EBX
        PUSH dword ptr [ESP + 0x44]
        CALL dword ptr [EAX + 0x4c]
        MOV EDX,dword ptr [EBX]
        LEA EAX,[ESP + 0xc]
        MOV ECX,EBX
        PUSH EAX
        CALL dword ptr [EDX]
        MOV EAX,dword ptr [EBX]
        MOV ECX,EBX
        CALL dword ptr [EAX + 0x20]
        ADD ESP,0x3c
        POP EBX
        RET 4
    }
}
}
