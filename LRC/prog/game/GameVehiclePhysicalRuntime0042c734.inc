//Complete original0042c734; recovery\native\output\garage_physical_runtime_shadow_and_startup\function_0042c734.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0042c734:
    PUSH EBX
physicalRuntime_0042c735:
    MOV EBX,ECX
physicalRuntime_0042c737:
    MOV ECX,EBX
physicalRuntime_0042c739:
    PUSH offset physicalRuntimeText009c0270
physicalRuntime_0042c73e:
    CALL physicalRuntimeDependency007990a8
physicalRuntime_0042c743:
    PUSH 0x0
physicalRuntime_0042c745:
    MOV ECX,EBX
physicalRuntime_0042c747:
    PUSH offset physicalRuntimeText009c027c
physicalRuntime_0042c74c:
    CALL physicalRuntimeDependency00799384
physicalRuntime_0042c751:
    TEST EAX,EAX
physicalRuntime_0042c753:
    MOV EAX,0x0
physicalRuntime_0042c758:
    SETNZ AL
physicalRuntime_0042c75b:
    TEST EAX,EAX
physicalRuntime_0042c75d:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930940]
    MOV [EDX],AL
    POP EDX
physicalRuntime_0042c762:
    JNZ physicalRuntime_0042c768
physicalRuntime_0042c764:
    XOR EAX,EAX
physicalRuntime_0042c766:
    POP EBX
physicalRuntime_0042c767:
    RET
physicalRuntime_0042c768:
    PUSH 0x3dcccccd
physicalRuntime_0042c76d:
    MOV ECX,EBX
physicalRuntime_0042c76f:
    PUSH offset physicalRuntimeText009c028c
physicalRuntime_0042c774:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_0042c779:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a634]
    FSTP dword ptr [EDX]
    POP EDX
physicalRuntime_0042c77f:
    MOV ECX,EBX
physicalRuntime_0042c781:
    PUSH 0x0
physicalRuntime_0042c783:
    PUSH offset physicalRuntimeText009c029c
physicalRuntime_0042c788:
    CALL physicalRuntimeDependency007991b4
physicalRuntime_0042c78d:
    TEST EAX,EAX
physicalRuntime_0042c78f:
    JZ physicalRuntime_0042c7cf
physicalRuntime_0042c791:
    PUSH EAX
physicalRuntime_0042c792:
    MOV ECX,offset physicalRuntimeText009c02ac
physicalRuntime_0042c797:
    MOV EDX,0x3d
physicalRuntime_0042c79c:
    CALL physicalRuntimeDependency0068df9c
physicalRuntime_0042c7a1:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a638]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0042c7a6:
    CMP EAX,-0x1
physicalRuntime_0042c7a9:
    JZ physicalRuntime_0042c7cf
physicalRuntime_0042c7ab:
    PUSH 0x0
physicalRuntime_0042c7ad:
    MOV ECX,offset physicalRuntimeText009c02ac
physicalRuntime_0042c7b2:
    MOV EDX,0x40
physicalRuntime_0042c7b7:
    PUSH EAX
physicalRuntime_0042c7b8:
    CALL physicalRuntimeDependency0068e138
physicalRuntime_0042c7bd:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930944]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0042c7c2:
    TEST EAX,EAX
physicalRuntime_0042c7c4:
    JZ physicalRuntime_0042c7cf
physicalRuntime_0042c7c6:
    MOV EDX,dword ptr [EAX]
physicalRuntime_0042c7c8:
    MOV ECX,EAX
physicalRuntime_0042c7ca:
    PUSH 0x3
physicalRuntime_0042c7cc:
    CALL dword ptr [EDX + 0x18]
physicalRuntime_0042c7cf:
    PUSH 0x0
physicalRuntime_0042c7d1:
    MOV ECX,EBX
physicalRuntime_0042c7d3:
    PUSH offset physicalRuntimeText009c02cc
physicalRuntime_0042c7d8:
    CALL physicalRuntimeDependency007991b4
physicalRuntime_0042c7dd:
    TEST EAX,EAX
physicalRuntime_0042c7df:
    JZ physicalRuntime_0042c81f
physicalRuntime_0042c7e1:
    PUSH EAX
physicalRuntime_0042c7e2:
    MOV ECX,offset physicalRuntimeText009c02ac
physicalRuntime_0042c7e7:
    MOV EDX,0x4a
physicalRuntime_0042c7ec:
    CALL physicalRuntimeDependency0068df9c
physicalRuntime_0042c7f1:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a63c]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0042c7f6:
    CMP EAX,-0x1
physicalRuntime_0042c7f9:
    JZ physicalRuntime_0042c81f
physicalRuntime_0042c7fb:
    PUSH 0x0
physicalRuntime_0042c7fd:
    MOV ECX,offset physicalRuntimeText009c02ac
physicalRuntime_0042c802:
    MOV EDX,0x4d
physicalRuntime_0042c807:
    PUSH EAX
physicalRuntime_0042c808:
    CALL physicalRuntimeDependency0068e138
physicalRuntime_0042c80d:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930948]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0042c812:
    TEST EAX,EAX
physicalRuntime_0042c814:
    JZ physicalRuntime_0042c81f
physicalRuntime_0042c816:
    MOV EDX,dword ptr [EAX]
physicalRuntime_0042c818:
    MOV ECX,EAX
physicalRuntime_0042c81a:
    PUSH 0x3
physicalRuntime_0042c81c:
    CALL dword ptr [EDX + 0x18]
physicalRuntime_0042c81f:
    PUSH 0x0
physicalRuntime_0042c821:
    MOV ECX,EBX
physicalRuntime_0042c823:
    PUSH offset physicalRuntimeText009c02e4
physicalRuntime_0042c828:
    CALL physicalRuntimeDependency007991b4
physicalRuntime_0042c82d:
    TEST EAX,EAX
physicalRuntime_0042c82f:
    JZ physicalRuntime_0042c86f
physicalRuntime_0042c831:
    PUSH EAX
physicalRuntime_0042c832:
    MOV ECX,offset physicalRuntimeText009c02ac
physicalRuntime_0042c837:
    MOV EDX,0x56
physicalRuntime_0042c83c:
    CALL physicalRuntimeDependency0068df9c
physicalRuntime_0042c841:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a640]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0042c846:
    CMP EAX,-0x1
physicalRuntime_0042c849:
    JZ physicalRuntime_0042c86f
physicalRuntime_0042c84b:
    PUSH 0x0
physicalRuntime_0042c84d:
    MOV ECX,offset physicalRuntimeText009c02ac
physicalRuntime_0042c852:
    MOV EDX,0x59
physicalRuntime_0042c857:
    PUSH EAX
physicalRuntime_0042c858:
    CALL physicalRuntimeDependency0068e138
physicalRuntime_0042c85d:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0093094c]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0042c862:
    TEST EAX,EAX
physicalRuntime_0042c864:
    JZ physicalRuntime_0042c86f
physicalRuntime_0042c866:
    MOV EDX,dword ptr [EAX]
physicalRuntime_0042c868:
    MOV ECX,EAX
physicalRuntime_0042c86a:
    PUSH 0x3
physicalRuntime_0042c86c:
    CALL dword ptr [EDX + 0x18]
physicalRuntime_0042c86f:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009b560c]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0042c875:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0042c877:
    PUSH 0x60
physicalRuntime_0042c879:
    PUSH 0x18000
physicalRuntime_0042c87e:
    PUSH 0x342
physicalRuntime_0042c883:
    CALL dword ptr [EAX + 0xcc]
physicalRuntime_0042c889:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930950]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0042c88e:
    TEST EAX,EAX
physicalRuntime_0042c890:
    JZ physicalRuntime_0042c899
physicalRuntime_0042c892:
    MOV EAX,0x1
physicalRuntime_0042c897:
    POP EBX
physicalRuntime_0042c898:
    RET
physicalRuntime_0042c899:
    MOV ECX,offset physicalRuntimeText009c02ac
physicalRuntime_0042c89e:
    MOV EDX,0x60
physicalRuntime_0042c8a3:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_0042c8a8:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009b560c]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0042c8ae:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0042c8b0:
    CALL dword ptr [EAX + 0x10]
physicalRuntime_0042c8b3:
    PUSH EAX
physicalRuntime_0042c8b4:
    PUSH offset physicalRuntimeText009be0b8
physicalRuntime_0042c8b9:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_0042c8be:
    ADD ESP,0x8
physicalRuntime_0042c8c1:
    JMP physicalRuntime_0042c892
