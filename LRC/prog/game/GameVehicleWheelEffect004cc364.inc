// Native 004cc364; complete source transcription from output/garage_preparation_wheel_and_windows.
native_004cc364:
    PUSH EBP
native_004cc365:
    PUSH EBX
native_004cc366:
    PUSH ESI
native_004cc367:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal009b6a30]
    MOV ECX,dword ptr [EDX]
    POP EDX
native_004cc36d:
    MOV EAX,dword ptr [ECX]
native_004cc36f:
    PUSH 0x44
native_004cc371:
    CALL dword ptr [EAX + 0x10]
native_004cc374:
    TEST EAX,EAX
native_004cc376:
    JZ native_004cc395
native_004cc378:
    MOV dword ptr [EAX],offset wheelEffectMethods
native_004cc37e:
    MOV EDX,0x437f0000
native_004cc383:
    MOV dword ptr [EAX + 0x4],0x0
native_004cc38a:
    MOV dword ptr [EAX + 0x38],EDX
native_004cc38d:
    MOV dword ptr [EAX + 0x3c],EDX
native_004cc390:
    MOV dword ptr [EAX + 0x40],EDX
native_004cc393:
    JMP native_004cc397
native_004cc395:
    XOR EAX,EAX
native_004cc397:
    MOV dword ptr [ESP],EAX
native_004cc39a:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a5c]
    MOV ECX,dword ptr [EDX]
    POP EDX
native_004cc3a0:
    LEA EDX,[ECX + 0x1]
native_004cc3a3:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a58]
    MOV EAX,[EDX]
    POP EDX
native_004cc3a8:
    CMP EDX,EAX
native_004cc3aa:
    JG native_004cc3ca
native_004cc3ac:
    ADD ECX,ECX
native_004cc3ae:
    ADD ECX,ECX
native_004cc3b0:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a60]
    ADD ECX,dword ptr [EDX]
    POP EDX
native_004cc3b6:
    MOV EAX,dword ptr [ESP]
native_004cc3b9:
    MOV dword ptr [ECX],EAX
native_004cc3bb:
    PUSH ECX
    MOV ECX,dword ptr [wheelGlobal00931a5c]
    MOV EDX,dword ptr [ECX]
    POP ECX
native_004cc3c1:
    INC EDX
native_004cc3c2:
    PUSH ECX
    MOV ECX,dword ptr [wheelGlobal00931a5c]
    MOV dword ptr [ECX],EDX
    POP ECX
native_004cc3c8:
    JMP native_004cc43a
native_004cc3ca:
    JLE native_004cc3e6
native_004cc3cc:
    ADD ECX,0x8
native_004cc3cf:
    MOV EAX,0x80000001
native_004cc3d4:
    IMUL ECX
native_004cc3d6:
    ADD EDX,ECX
native_004cc3d8:
    SAR EDX,0x2
native_004cc3db:
    SAR ECX,0x1f
native_004cc3de:
    SUB EDX,ECX
native_004cc3e0:
    ADD EDX,EDX
native_004cc3e2:
    ADD EDX,EDX
native_004cc3e4:
    ADD EDX,EDX
native_004cc3e6:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a64]
    MOV EBP,dword ptr [EDX]
    POP EDX
native_004cc3ec:
    ADD EDX,EDX
native_004cc3ee:
    ADD EDX,EDX
native_004cc3f0:
    MOV EAX,dword ptr [EBP]
native_004cc3f3:
    MOV ECX,EBP
native_004cc3f5:
    PUSH EDX
native_004cc3f6:
    PUSH EAX
    MOV EAX,dword ptr [wheelGlobal00931a60]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
native_004cc3fc:
    CALL dword ptr [EAX + 0x20]
native_004cc3ff:
    MOV EBX,EAX
native_004cc401:
    MOV EDX,dword ptr [EBP]
native_004cc404:
    MOV ECX,EBP
native_004cc406:
    PUSH EBX
native_004cc407:
    CALL dword ptr [EDX + 0x8]
native_004cc40a:
    TEST EBX,EBX
native_004cc40c:
    JZ native_004cc441
native_004cc40e:
    SHR EAX,0x2
native_004cc411:
    PUSH ECX
    MOV ECX,dword ptr [wheelGlobal00931a5c]
    MOV EDX,dword ptr [ECX]
    POP ECX
native_004cc417:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a58]
    MOV [EDX],EAX
    POP EDX
native_004cc41c:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a60]
    MOV dword ptr [EDX],EBX
    POP EDX
native_004cc422:
    ADD EDX,EDX
native_004cc424:
    ADD EDX,EDX
native_004cc426:
    ADD EBX,EDX
native_004cc428:
    MOV EDX,dword ptr [ESP]
native_004cc42b:
    MOV dword ptr [EBX],EDX
native_004cc42d:
    PUSH ECX
    MOV ECX,dword ptr [wheelGlobal00931a5c]
    MOV EDX,dword ptr [ECX]
    POP ECX
native_004cc433:
    INC EDX
native_004cc434:
    PUSH ECX
    MOV ECX,dword ptr [wheelGlobal00931a5c]
    MOV dword ptr [ECX],EDX
    POP ECX
native_004cc43a:
    MOV EAX,dword ptr [ESP]
native_004cc43d:
    POP ECX
native_004cc43e:
    POP EBX
native_004cc43f:
    POP EBP
native_004cc440:
    RET
native_004cc441:
    LEA EAX,[ESP]
native_004cc444:
    MOV ECX,dword ptr [wheelGlobal00931a60]
native_004cc449:
    MOV EDX,dword ptr [wheelGlobal00931a58]
native_004cc44e:
    PUSH 0x8
native_004cc450:
    PUSH EAX
native_004cc451:
    PUSH 0x4
native_004cc453:
    PUSH 0x1
native_004cc455:
    PUSH EAX
    MOV EAX,dword ptr [wheelGlobal00931a5c]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
native_004cc45b:
    PUSH EAX
    MOV EAX,dword ptr [wheelGlobal00931a64]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
native_004cc461:
    PUSH dword ptr [wheelGlobal00931a5c]
native_004cc466:
    CALL wheelInsertArray
native_004cc46b:
    JMP native_004cc43a
