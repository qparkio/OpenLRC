//Complete native 0045d740 from output/garage_factory_string_and_sound_helpers; source only.
engine_0045d740:
    PUSH EBP
engine_0045d741:
    MOV EBP,ESP
engine_0045d743:
    PUSH -0x1
engine_0045d745:
    PUSH offset lrcVehicleEngineSoundHandler0045d740
engine_0045d74a:
    MOV EAX,FS:[0x0]
engine_0045d750:
    PUSH EAX
engine_0045d751:
    MOV dword ptr FS:[0x0],ESP
engine_0045d758:
    SUB ESP,0x48
engine_0045d75b:
    MOV dword ptr [EBP + -0x10],ESP
engine_0045d75e:
    MOV dword ptr [EBP + -0x2c],EDI
engine_0045d761:
    MOV dword ptr [EBP + -0x28],ESI
engine_0045d764:
    MOV dword ptr [EBP + -0x24],EBX
engine_0045d767:
    MOV dword ptr [EBP + -0x18],ECX
engine_0045d76a:
    MOVZX EDX,DL
engine_0045d76d:
    TEST EDX,EDX
engine_0045d76f:
    JZ engine_0045dabb
engine_0045d775:
    PUSH EDX
    MOV EDX,dword ptr [engineSoundGlobal00930b60]
    CMP dword ptr [EDX],0x0
    POP EDX
engine_0045d77c:
    JZ engine_0045dabb
engine_0045d782:
    MOV dword ptr [EBP + -0x30],0x0
engine_0045d789:
    PUSH EDX
    MOV EDX,dword ptr [engineSoundGlobal009b6a38]
    MOV ECX,dword ptr [EDX]
    POP EDX
engine_0045d78f:
    MOV EAX,dword ptr [ECX]
engine_0045d791:
    PUSH 0x34
engine_0045d793:
    CALL dword ptr [EAX + 0x10]
engine_0045d796:
    MOV dword ptr [EBP + -0x14],EAX
engine_0045d799:
    MOV dword ptr [EBP + -0x44],EAX
engine_0045d79c:
    MOV dword ptr [EBP + -0x34],0x0
engine_0045d7a3:
    MOV dword ptr [EBP + -0x4],0x0
engine_0045d7aa:
    TEST EAX,EAX
engine_0045d7ac:
    JZ engine_0045d928
engine_0045d7b2:
    MOV EAX,0x1
engine_0045d7b7:
    MOV ESI,dword ptr [EBP + -0x14]
engine_0045d7ba:
    LEA EDX,[ESI + 0x4]
engine_0045d7bd:
    MOV dword ptr [EBP + -0x30],EAX
engine_0045d7c0:
    MOV EBX,0x0
engine_0045d7c5:
    MOV dword ptr [EBP + -0x34],EAX
engine_0045d7c8:
    MOV dword ptr [EBP + -0x54],ESI
engine_0045d7cb:
    MOV dword ptr [ESI],offset engineSoundMethods
engine_0045d7d1:
    PUSH EDX
    MOV EDX,dword ptr [engineSoundGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
engine_0045d7d7:
    MOV dword ptr [EBP + -0x1c],EDX
engine_0045d7da:
    MOV dword ptr [EBP + -0x3c],EDX
engine_0045d7dd:
    MOV dword ptr [EBP + -0x38],ECX
engine_0045d7e0:
    MOV dword ptr [ESI + 0xc],EBX
engine_0045d7e3:
    MOV EDI,dword ptr [EBP + -0x3c]
engine_0045d7e6:
    MOV dword ptr [EDI + 0x4],EBX
engine_0045d7e9:
    MOV EAX,dword ptr [EBP + -0x3c]
engine_0045d7ec:
    MOV dword ptr [EAX],EBX
engine_0045d7ee:
    MOV EDX,dword ptr [EBP + -0x3c]
engine_0045d7f1:
    MOV EAX,dword ptr [EBP + -0x38]
engine_0045d7f4:
    MOV dword ptr [EDX + 0xc],EAX
engine_0045d7f7:
    MOV dword ptr [EBP + -0x4],0x1
engine_0045d7fe:
    CMP dword ptr [EBP + -0x38],0x0
engine_0045d802:
    JZ engine_0045da36
engine_0045d808:
    MOV dword ptr [EBP + -0x4],0x2
engine_0045d80f:
    MOV EAX,dword ptr [EBP + -0x14]
engine_0045d812:
    LEA EBX,[EAX + 0x18]
engine_0045d815:
    MOV dword ptr [EAX + 0x14],0x14
engine_0045d81c:
    MOV dword ptr [EAX + 0x18],0x0
engine_0045d823:
    CALL engineSoundScoreAllocator
engine_0045d828:
    MOV EDX,dword ptr [EAX]
engine_0045d82a:
    MOV ECX,EAX
engine_0045d82c:
    PUSH 0x50
engine_0045d82e:
    CALL dword ptr [EDX + 0x10]
engine_0045d831:
    MOV dword ptr [EBX],EAX
engine_0045d833:
    XOR EDX,EDX
engine_0045d835:
    MOV dword ptr [EAX],EDX
engine_0045d837:
    MOV dword ptr [EAX + 0x4],EDX
engine_0045d83a:
    MOV dword ptr [EAX + 0x8],EDX
engine_0045d83d:
    MOV dword ptr [EAX + 0xc],EDX
engine_0045d840:
    MOV dword ptr [EAX + 0x10],EDX
engine_0045d843:
    MOV dword ptr [EAX + 0x14],EDX
engine_0045d846:
    MOV dword ptr [EAX + 0x18],EDX
engine_0045d849:
    MOV dword ptr [EAX + 0x1c],EDX
engine_0045d84c:
    MOV dword ptr [EAX + 0x20],EDX
engine_0045d84f:
    MOV dword ptr [EAX + 0x24],EDX
engine_0045d852:
    MOV dword ptr [EAX + 0x28],EDX
engine_0045d855:
    MOV dword ptr [EAX + 0x2c],EDX
engine_0045d858:
    MOV dword ptr [EAX + 0x30],EDX
engine_0045d85b:
    MOV dword ptr [EAX + 0x34],EDX
engine_0045d85e:
    MOV dword ptr [EAX + 0x38],EDX
engine_0045d861:
    MOV dword ptr [EAX + 0x3c],EDX
engine_0045d864:
    MOV dword ptr [EAX + 0x40],EDX
engine_0045d867:
    MOV dword ptr [EAX + 0x44],EDX
engine_0045d86a:
    MOV dword ptr [EAX + 0x48],EDX
engine_0045d86d:
    MOV dword ptr [EAX + 0x4c],EDX
engine_0045d870:
    MOV dword ptr [EBX + 0x4],0x14
engine_0045d877:
    XOR EAX,EAX
engine_0045d879:
    MOV dword ptr [EBX + 0x8],EAX
engine_0045d87c:
    ADD EBX,0xc
engine_0045d87f:
    MOV dword ptr [EBX],EAX
engine_0045d881:
    MOV dword ptr [EBP + -0x4],0x3
engine_0045d888:
    MOV EAX,dword ptr [EBP + -0x18]
engine_0045d88b:
    TEST EAX,EAX
engine_0045d88d:
    JZ engine_0045d9e7
engine_0045d893:
    MOV EDI,EAX
engine_0045d895:
    XOR EAX,EAX
engine_0045d897:
    MOV DH,byte ptr [EDI]
engine_0045d899:
    MOV ECX,EDI
engine_0045d89b:
    TEST DH,DH
engine_0045d89d:
    JZ engine_0045d8a7
engine_0045d89f:
    INC ECX
engine_0045d8a0:
    INC EAX
engine_0045d8a1:
    MOV DL,byte ptr [ECX]
engine_0045d8a3:
    TEST DL,DL
engine_0045d8a5:
    JNZ engine_0045d89f
engine_0045d8a7:
    MOV ESI,EAX
engine_0045d8a9:
    INC ESI
engine_0045d8aa:
    MOV EDX,dword ptr [EBP + -0x1c]
engine_0045d8ad:
    CMP ESI,dword ptr [EDX]
engine_0045d8af:
    JG engine_0045d8b9
engine_0045d8b1:
    MOV EBX,dword ptr [EDX + 0x8]
engine_0045d8b4:
    MOV dword ptr [EDX + 0x4],ESI
engine_0045d8b7:
    JMP engine_0045d8e5
engine_0045d8b9:
    MOV ECX,dword ptr [EDX + 0xc]
engine_0045d8bc:
    MOV EBX,dword ptr [ECX]
engine_0045d8be:
    MOV dword ptr [EBP + -0x20],ECX
engine_0045d8c1:
    PUSH ESI
engine_0045d8c2:
    PUSH dword ptr [EDX + 0x8]
engine_0045d8c5:
    CALL dword ptr [EBX + 0x20]
engine_0045d8c8:
    MOV EBX,EAX
engine_0045d8ca:
    MOV ECX,dword ptr [EBP + -0x20]
engine_0045d8cd:
    MOV EDX,dword ptr [ECX]
engine_0045d8cf:
    PUSH EBX
engine_0045d8d0:
    CALL dword ptr [EDX + 0x8]
engine_0045d8d3:
    TEST EBX,EBX
engine_0045d8d5:
    JZ engine_0045d8f3
engine_0045d8d7:
    MOV EDX,dword ptr [EBP + -0x1c]
engine_0045d8da:
    SHR EAX,0x0
engine_0045d8dd:
    MOV dword ptr [EDX + 0x4],ESI
engine_0045d8e0:
    MOV dword ptr [EDX],EAX
engine_0045d8e2:
    MOV dword ptr [EDX + 0x8],EBX
engine_0045d8e5:
    PUSH ESI
engine_0045d8e6:
    MOV EDX,dword ptr [EBP + -0x18]
engine_0045d8e9:
    PUSH EDX
engine_0045d8ea:
    PUSH EBX
engine_0045d8eb:
    CALL engineSoundCopyBytes
engine_0045d8f0:
    ADD ESP,0xc
engine_0045d8f3:
    PUSH EDX
    MOV EDX,dword ptr [engineSoundGlobal00930b60]
    MOV ECX,dword ptr [EDX]
    POP EDX
engine_0045d8f9:
    MOV EBX,dword ptr [ECX]
engine_0045d8fb:
    MOV EAX,dword ptr [EBP + -0x14]
engine_0045d8fe:
    LEA EDX,[EAX + 0x28]
engine_0045d901:
    PUSH EDX
engine_0045d902:
    PUSH 0x0
engine_0045d904:
    PUSH offset engineSoundText009c663c
engine_0045d909:
    PUSH ECX
engine_0045d90a:
    CALL dword ptr [EBX + 0x20]
engine_0045d90d:
    TEST EAX,EAX
engine_0045d90f:
    JZ engine_0045d958
engine_0045d911:
    XOR EAX,EAX
engine_0045d913:
    MOV EDX,dword ptr [EBP + -0x14]
engine_0045d916:
    MOV dword ptr [EDX + 0x28],EAX
engine_0045d919:
    MOV dword ptr [EDX + 0x2c],EAX
engine_0045d91c:
    MOV dword ptr [EDX + 0x30],EAX
engine_0045d91f:
    MOV dword ptr [EBP + -0x30],0x0
engine_0045d926:
    JMP engine_0045d92d
engine_0045d928:
    XOR EAX,EAX
engine_0045d92a:
    MOV dword ptr [EBP + -0x14],EAX
engine_0045d92d:
    MOV dword ptr [EBP + -0x4],0xffffffff
engine_0045d934:
    MOV EAX,dword ptr [EBP + -0x14]
engine_0045d937:
    CMP dword ptr [EAX + 0x2c],0x0
engine_0045d93b:
    JZ engine_0045dab4
engine_0045d941:
    MOV EDI,dword ptr [EBP + -0x2c]
engine_0045d944:
    MOV ESI,dword ptr [EBP + -0x28]
engine_0045d947:
    MOV EBX,dword ptr [EBP + -0x24]
engine_0045d94a:
    MOV ECX,dword ptr [EBP + -0xc]
engine_0045d94d:
    MOV dword ptr FS:[0x0],ECX
engine_0045d954:
    MOV ESP,EBP
engine_0045d956:
    POP EBP
engine_0045d957:
    RET
engine_0045d958:
    MOV EAX,dword ptr [EBP + -0x14]
engine_0045d95b:
    MOV EAX,dword ptr [EAX + 0x28]
engine_0045d95e:
    TEST EAX,EAX
engine_0045d960:
    JZ engine_0045d99e
engine_0045d962:
    MOV EDX,dword ptr [EBP + -0x1c]
engine_0045d965:
    MOV ESI,dword ptr [EDX + 0x8]
engine_0045d968:
    TEST ESI,ESI
engine_0045d96a:
    JZ engine_0045d9e0
engine_0045d96c:
    CMP dword ptr [EDX + 0x4],0x0
engine_0045d970:
    JLE engine_0045d9e0
engine_0045d972:
    MOV EBX,dword ptr [EAX]
engine_0045d974:
    MOV EDX,dword ptr [EBP + -0x14]
engine_0045d977:
    LEA ECX,[EDX + 0x2c]
engine_0045d97a:
    PUSH ECX
engine_0045d97b:
    PUSH ESI
engine_0045d97c:
    PUSH EAX
engine_0045d97d:
    CALL dword ptr [EBX + 0x14]
engine_0045d980:
    TEST EAX,EAX
engine_0045d982:
    JNZ engine_0045d99e
engine_0045d984:
    MOV EDX,dword ptr [EBP + -0x14]
engine_0045d987:
    LEA EAX,[EDX + 0x30]
engine_0045d98a:
    PUSH EAX
engine_0045d98b:
    PUSH offset engineSoundText009c662c
engine_0045d990:
    PUSH dword ptr [EDX + 0x2c]
engine_0045d993:
    CALL dword ptr [engineSoundGetParameter]
engine_0045d998:
    TEST EAX,EAX
engine_0045d99a:
    JZ engine_0045d91f
engine_0045d99c:
    JMP engine_0045d9ae
engine_0045d99e:
    XOR EAX,EAX
engine_0045d9a0:
    MOV EDX,dword ptr [EBP + -0x14]
engine_0045d9a3:
    MOV dword ptr [EDX + 0x2c],EAX
engine_0045d9a6:
    MOV dword ptr [EDX + 0x30],EAX
engine_0045d9a9:
    JMP engine_0045d91f
engine_0045d9ae:
    MOV ECX,offset engineSoundText009c65c0
engine_0045d9b3:
    MOV EDX,0x28
engine_0045d9b8:
    CALL engineSoundDiagnosticContext
engine_0045d9bd:
    PUSH offset engineSoundText009c65f8
engine_0045d9c2:
    PUSH offset engineSoundText009c65e4
engine_0045d9c7:
    PUSH 0x28
engine_0045d9c9:
    PUSH offset engineSoundText009c65c0
engine_0045d9ce:
    PUSH offset engineSoundText009bdd44
engine_0045d9d3:
    CALL engineSoundDiagnosticFatal
engine_0045d9d8:
    ADD ESP,0x14
engine_0045d9db:
    JMP engine_0045d91f
engine_0045d9e0:
    MOV ESI,offset engineSoundText009bc520
engine_0045d9e5:
    JMP engine_0045d972
engine_0045d9e7:
    MOV EAX,dword ptr [EBP + -0x1c]
engine_0045d9ea:
    CMP dword ptr [EAX],0x0
engine_0045d9ed:
    JLE engine_0045d9fb
engine_0045d9ef:
    MOV EBX,dword ptr [EAX + 0x8]
engine_0045d9f2:
    MOV dword ptr [EAX + 0x4],0x1
engine_0045d9f9:
    JMP engine_0045da2e
engine_0045d9fb:
    MOV ESI,dword ptr [EAX + 0xc]
engine_0045d9fe:
    MOV EDX,dword ptr [ESI]
engine_0045da00:
    PUSH 0x1
engine_0045da02:
    MOV ECX,ESI
engine_0045da04:
    PUSH dword ptr [EAX + 0x8]
engine_0045da07:
    CALL dword ptr [EDX + 0x20]
engine_0045da0a:
    MOV EBX,EAX
engine_0045da0c:
    MOV EDX,dword ptr [ESI]
engine_0045da0e:
    MOV ECX,ESI
engine_0045da10:
    PUSH EBX
engine_0045da11:
    CALL dword ptr [EDX + 0x8]
engine_0045da14:
    TEST EBX,EBX
engine_0045da16:
    JZ engine_0045d8f3
engine_0045da1c:
    MOV EDX,dword ptr [EBP + -0x1c]
engine_0045da1f:
    SHR EAX,0x0
engine_0045da22:
    MOV dword ptr [EDX + 0x4],0x1
engine_0045da29:
    MOV dword ptr [EDX],EAX
engine_0045da2b:
    MOV dword ptr [EDX + 0x8],EBX
engine_0045da2e:
    MOV byte ptr [EBX],0x0
engine_0045da31:
    JMP engine_0045d8f3
engine_0045da36:
    CALL engineSoundStringAllocator
engine_0045da3b:
    MOV ESI,EAX
engine_0045da3d:
    MOV EBX,dword ptr [EBP + -0x3c]
engine_0045da40:
    CMP ESI,dword ptr [EBX + 0xc]
engine_0045da43:
    JZ engine_0045d808
engine_0045da49:
    CMP dword ptr [EBX + 0x8],0x0
engine_0045da4d:
    JZ engine_0045daac
engine_0045da4f:
    MOV EDX,dword ptr [ESI]
engine_0045da51:
    MOV ECX,ESI
engine_0045da53:
    PUSH dword ptr [EBX + 0x4]
engine_0045da56:
    CALL dword ptr [EDX + 0x10]
engine_0045da59:
    MOV EBX,EAX
engine_0045da5b:
    MOV EDX,dword ptr [ESI]
engine_0045da5d:
    MOV ECX,ESI
engine_0045da5f:
    PUSH EBX
engine_0045da60:
    CALL dword ptr [EDX + 0x8]
engine_0045da63:
    MOV dword ptr [EBP + -0x20],EAX
engine_0045da66:
    TEST EBX,EBX
engine_0045da68:
    JZ engine_0045d808
engine_0045da6e:
    MOV EDX,dword ptr [EBP + -0x3c]
engine_0045da71:
    PUSH dword ptr [EDX + 0x4]
engine_0045da74:
    PUSH dword ptr [EDX + 0x8]
engine_0045da77:
    PUSH EBX
engine_0045da78:
    CALL engineSoundCopyBytes
engine_0045da7d:
    ADD ESP,0xc
engine_0045da80:
    MOV EDI,dword ptr [EBP + -0x3c]
engine_0045da83:
    MOV EDX,dword ptr [EDI + 0x8]
engine_0045da86:
    TEST EDX,EDX
engine_0045da88:
    JZ engine_0045da96
engine_0045da8a:
    MOV ECX,dword ptr [EDI + 0xc]
engine_0045da8d:
    MOV EDI,dword ptr [ECX]
engine_0045da8f:
    PUSH EDX
engine_0045da90:
    CALL dword ptr [EDI + 0x24]
engine_0045da93:
    MOV EDI,dword ptr [EBP + -0x3c]
engine_0045da96:
    MOV dword ptr [EDI + 0xc],ESI
engine_0045da99:
    MOV EDX,dword ptr [EBP + -0x3c]
engine_0045da9c:
    MOV EAX,dword ptr [EBP + -0x20]
engine_0045da9f:
    MOV dword ptr [EDX + 0x8],EBX
engine_0045daa2:
    MOV ECX,dword ptr [EBP + -0x3c]
engine_0045daa5:
    MOV dword ptr [ECX],EAX
engine_0045daa7:
    JMP engine_0045d808
engine_0045daac:
    MOV dword ptr [EBX + 0xc],ESI
engine_0045daaf:
    JMP engine_0045d808
engine_0045dab4:
    MOV ECX,EAX
engine_0045dab6:
    MOV EAX,dword ptr [ECX]
engine_0045dab8:
    CALL dword ptr [EAX + 0x4]
engine_0045dabb:
    XOR EAX,EAX
engine_0045dabd:
    MOV EDI,dword ptr [EBP + -0x2c]
engine_0045dac0:
    MOV ESI,dword ptr [EBP + -0x28]
engine_0045dac3:
    MOV EBX,dword ptr [EBP + -0x24]
engine_0045dac6:
    MOV ECX,dword ptr [EBP + -0xc]
engine_0045dac9:
    MOV dword ptr FS:[0x0],ECX
engine_0045dad0:
    MOV ESP,EBP
engine_0045dad2:
    POP EBP
engine_0045dad3:
    RET
