//Native 0071e8fc from output/garage_legacy_bparser_and_texture_script; complete source body and original ownership.
script_0071e8fc:
    PUSH EBP
script_0071e8fd:
    MOV EBP,ESP
script_0071e8ff:
    PUSH -0x1
script_0071e901:
    PUSH offset lrcTextureScriptHandler0071e8fc
script_0071e906:
    MOV EAX,FS:[0x0]
script_0071e90c:
    PUSH EAX
script_0071e90d:
    MOV dword ptr FS:[0x0],ESP
script_0071e914:
    SUB ESP,0x68
script_0071e917:
    MOV dword ptr [EBP + -0x10],ESP
script_0071e91a:
    MOV dword ptr [EBP + -0x20],EDI
script_0071e91d:
    MOV dword ptr [EBP + -0x1c],ESI
script_0071e920:
    MOV dword ptr [EBP + -0x18],EBX
script_0071e923:
    MOV EAX,dword ptr [ECX + 0x4]
script_0071e926:
    MOV dword ptr [EBP + -0x14],EAX
script_0071e929:
    TEST EAX,EAX
script_0071e92b:
    JZ script_0071eb05
script_0071e931:
    LEA EAX,[EBP + -0x44]
script_0071e934:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071e93a:
    MOV EDX,0x0
script_0071e93f:
    MOV dword ptr [EBP + -0x5c],EAX
script_0071e942:
    MOV dword ptr [EBP + -0x3c],EDX
script_0071e945:
    MOV dword ptr [EBP + -0x40],EDX
script_0071e948:
    MOV dword ptr [EBP + -0x44],EDX
script_0071e94b:
    MOV dword ptr [EBP + -0x38],ECX
script_0071e94e:
    MOV dword ptr [EBP + -0x4],0x0
script_0071e955:
    MOV EAX,offset scriptText00a062d4
script_0071e95a:
    TEST EAX,EAX
script_0071e95c:
    JZ script_0071e9c8
script_0071e962:
    MOV EAX,dword ptr [EBP + -0x44]
script_0071e965:
    CMP EAX,0x14
script_0071e968:
    JL script_0071e976
script_0071e96a:
    MOV dword ptr [EBP + -0x40],0x14
script_0071e971:
    MOV EBX,dword ptr [EBP + -0x3c]
script_0071e974:
    JMP script_0071e9a7
script_0071e976:
    MOV ESI,dword ptr [EBP + -0x38]
script_0071e979:
    MOV EAX,dword ptr [ESI]
script_0071e97b:
    MOV ECX,ESI
script_0071e97d:
    PUSH 0x14
script_0071e97f:
    PUSH dword ptr [EBP + -0x3c]
script_0071e982:
    CALL dword ptr [EAX + 0x20]
script_0071e985:
    MOV EBX,EAX
script_0071e987:
    MOV EDX,dword ptr [ESI]
script_0071e989:
    MOV ECX,ESI
script_0071e98b:
    PUSH EBX
script_0071e98c:
    CALL dword ptr [EDX + 0x8]
script_0071e98f:
    TEST EBX,EBX
script_0071e991:
    JZ script_0071e9c8
script_0071e997:
    MOV dword ptr [EBP + -0x40],0x14
script_0071e99e:
    SHR EAX,0x0
script_0071e9a1:
    MOV dword ptr [EBP + -0x44],EAX
script_0071e9a4:
    MOV dword ptr [EBP + -0x3c],EBX
script_0071e9a7:
    MOV EAX,offset scriptText00a062d4
script_0071e9ac:
    MOV EDX,dword ptr [EAX]
script_0071e9ae:
    MOV ECX,dword ptr [EAX + 0x4]
script_0071e9b1:
    MOV dword ptr [EBX],EDX
script_0071e9b3:
    MOV ESI,dword ptr [EAX + 0x8]
script_0071e9b6:
    MOV EDI,dword ptr [EAX + 0xc]
script_0071e9b9:
    MOV dword ptr [EBX + 0x4],ECX
script_0071e9bc:
    MOV EDX,dword ptr [EAX + 0x10]
script_0071e9bf:
    MOV dword ptr [EBX + 0x8],ESI
script_0071e9c2:
    MOV dword ptr [EBX + 0xc],EDI
script_0071e9c5:
    MOV dword ptr [EBX + 0x10],EDX
script_0071e9c8:
    MOV dword ptr [EBP + -0x4],0x1
script_0071e9cf:
    LEA EAX,[EBP + -0x54]
script_0071e9d2:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071e9d8:
    MOV EDX,0x0
script_0071e9dd:
    MOV dword ptr [EBP + -0x64],EAX
script_0071e9e0:
    MOV dword ptr [EBP + -0x4c],EDX
script_0071e9e3:
    MOV dword ptr [EBP + -0x50],EDX
script_0071e9e6:
    MOV dword ptr [EBP + -0x54],EDX
script_0071e9e9:
    MOV dword ptr [EBP + -0x48],ECX
script_0071e9ec:
    MOV dword ptr [EBP + -0x4],0x2
script_0071e9f3:
    MOV EAX,dword ptr [EBP + 0x8]
script_0071e9f6:
    TEST EAX,EAX
script_0071e9f8:
    JZ script_0071ea5d
script_0071e9fe:
    MOV EDI,dword ptr [EBP + 0x8]
script_0071ea01:
    XOR EAX,EAX
script_0071ea03:
    MOV DH,byte ptr [EDI]
script_0071ea05:
    MOV ECX,EDI
script_0071ea07:
    TEST DH,DH
script_0071ea09:
    JZ script_0071ea13
script_0071ea0b:
    INC ECX
script_0071ea0c:
    INC EAX
script_0071ea0d:
    MOV DL,byte ptr [ECX]
script_0071ea0f:
    TEST DL,DL
script_0071ea11:
    JNZ script_0071ea0b
script_0071ea13:
    MOV EDI,EAX
script_0071ea15:
    INC EDI
script_0071ea16:
    CMP EDI,dword ptr [EBP + -0x54]
script_0071ea19:
    JG script_0071ea23
script_0071ea1b:
    MOV dword ptr [EBP + -0x50],EDI
script_0071ea1e:
    MOV EBX,dword ptr [EBP + -0x4c]
script_0071ea21:
    JMP script_0071ea4f
script_0071ea23:
    MOV ESI,dword ptr [EBP + -0x48]
script_0071ea26:
    MOV EDX,dword ptr [ESI]
script_0071ea28:
    MOV ECX,ESI
script_0071ea2a:
    PUSH EDI
script_0071ea2b:
    PUSH dword ptr [EBP + -0x4c]
script_0071ea2e:
    CALL dword ptr [EDX + 0x20]
script_0071ea31:
    MOV EBX,EAX
script_0071ea33:
    MOV EDX,dword ptr [ESI]
script_0071ea35:
    MOV ECX,ESI
script_0071ea37:
    PUSH EBX
script_0071ea38:
    CALL dword ptr [EDX + 0x8]
script_0071ea3b:
    TEST EBX,EBX
script_0071ea3d:
    JZ script_0071ea5d
script_0071ea43:
    MOV dword ptr [EBP + -0x50],EDI
script_0071ea46:
    SHR EAX,0x0
script_0071ea49:
    MOV dword ptr [EBP + -0x54],EAX
script_0071ea4c:
    MOV dword ptr [EBP + -0x4c],EBX
script_0071ea4f:
    PUSH EDI
script_0071ea50:
    MOV EDX,dword ptr [EBP + 0x8]
script_0071ea53:
    PUSH EDX
script_0071ea54:
    PUSH EBX
script_0071ea55:
    CALL scriptCopyBytes
script_0071ea5a:
    ADD ESP,0xc
script_0071ea5d:
    MOV dword ptr [EBP + -0x4],0x3
script_0071ea64:
    LEA EDX,[EBP + -0x74]
script_0071ea67:
    LEA EAX,[EBP + -0x54]
script_0071ea6a:
    LEA ECX,[EBP + -0x44]
script_0071ea6d:
    PUSH EAX
script_0071ea6e:
    PUSH EDX
script_0071ea6f:
    CALL scriptNative00795cc4
script_0071ea74:
    MOV dword ptr [EBP + -0x4],0x4
script_0071ea7b:
    MOV EDX,dword ptr [EBP + -0x6c]
script_0071ea7e:
    TEST EDX,EDX
script_0071ea80:
    JZ script_0071eb1e
script_0071ea86:
    CMP dword ptr [EBP + -0x70],0x0
script_0071ea8a:
    JLE script_0071eb1e
script_0071ea90:
    MOV ECX,dword ptr [EBP + -0x14]
script_0071ea93:
    MOV EAX,dword ptr [ECX]
script_0071ea95:
    PUSH EDX
script_0071ea96:
    CALL dword ptr [EAX + 0x4]
script_0071ea99:
    LEA EAX,[EBP + -0x74]
script_0071ea9c:
    MOV dword ptr [EBP + -0x24],EAX
script_0071ea9f:
    MOV dword ptr [EBP + -0x4],0x5
script_0071eaa6:
    MOV dword ptr [EBP + -0x4],0x3
script_0071eaad:
    MOV EAX,dword ptr [EBP + -0x6c]
script_0071eab0:
    TEST EAX,EAX
script_0071eab2:
    JZ script_0071eabd
script_0071eab4:
    MOV ECX,dword ptr [EBP + -0x68]
script_0071eab7:
    MOV EDX,dword ptr [ECX]
script_0071eab9:
    PUSH EAX
script_0071eaba:
    CALL dword ptr [EDX + 0x24]
script_0071eabd:
    LEA EAX,[EBP + -0x54]
script_0071eac0:
    MOV dword ptr [EBP + -0x2c],EAX
script_0071eac3:
    MOV dword ptr [EBP + -0x4],0x6
script_0071eaca:
    MOV dword ptr [EBP + -0x4],0x1
script_0071ead1:
    MOV EAX,dword ptr [EBP + -0x4c]
script_0071ead4:
    TEST EAX,EAX
script_0071ead6:
    JZ script_0071eae1
script_0071ead8:
    MOV ECX,dword ptr [EBP + -0x48]
script_0071eadb:
    MOV EDX,dword ptr [ECX]
script_0071eadd:
    PUSH EAX
script_0071eade:
    CALL dword ptr [EDX + 0x24]
script_0071eae1:
    LEA EAX,[EBP + -0x44]
script_0071eae4:
    MOV dword ptr [EBP + -0x34],EAX
script_0071eae7:
    MOV dword ptr [EBP + -0x4],0x7
script_0071eaee:
    MOV dword ptr [EBP + -0x4],0xffffffff
script_0071eaf5:
    MOV EAX,dword ptr [EBP + -0x3c]
script_0071eaf8:
    TEST EAX,EAX
script_0071eafa:
    JZ script_0071eb05
script_0071eafc:
    MOV ECX,dword ptr [EBP + -0x38]
script_0071eaff:
    MOV EDX,dword ptr [ECX]
script_0071eb01:
    PUSH EAX
script_0071eb02:
    CALL dword ptr [EDX + 0x24]
script_0071eb05:
    MOV EDI,dword ptr [EBP + -0x20]
script_0071eb08:
    MOV ESI,dword ptr [EBP + -0x1c]
script_0071eb0b:
    MOV EBX,dword ptr [EBP + -0x18]
script_0071eb0e:
    MOV ECX,dword ptr [EBP + -0xc]
script_0071eb11:
    MOV dword ptr FS:[0x0],ECX
script_0071eb18:
    MOV ESP,EBP
script_0071eb1a:
    POP EBP
script_0071eb1b:
    RET 0x4
script_0071eb1e:
    MOV EDX,offset scriptText009bc520
script_0071eb23:
    JMP script_0071ea90
