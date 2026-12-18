//Complete native 0071382c from output/garage_legacy_material_texture_factories; source only.
texture_0071382c:
    PUSH EBP
texture_0071382d:
    MOV EBP,ESP
texture_0071382f:
    PUSH -0x1
texture_00713831:
    PUSH offset lrcLegacyTextureFactoryHandler0071382c
texture_00713836:
    MOV EAX,FS:[0x0]
texture_0071383c:
    PUSH EAX
texture_0071383d:
    MOV dword ptr FS:[0x0],ESP
texture_00713844:
    SUB ESP,0x2cc
texture_0071384a:
    MOV dword ptr [EBP + -0x10],ESP
texture_0071384d:
    MOV dword ptr [EBP + -0x38],EDI
texture_00713850:
    MOV dword ptr [EBP + -0x34],ESI
texture_00713853:
    MOV dword ptr [EBP + -0x30],EBX
texture_00713856:
    MOV dword ptr [EBP + -0x18],ECX
texture_00713859:
    LEA EAX,[EBP + -0x54]
texture_0071385c:
    MOV EDX,0x0
texture_00713861:
    MOV dword ptr [EBP + -0x70],EAX
texture_00713864:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6a34]
    MOV EAX,[EDX]
    POP EDX
texture_00713869:
    MOV dword ptr [EBP + -0x4c],EDX
texture_0071386c:
    MOV dword ptr [EBP + -0x50],EDX
texture_0071386f:
    MOV dword ptr [EBP + -0x54],EDX
texture_00713872:
    MOV dword ptr [EBP + -0x48],EAX
texture_00713875:
    MOV dword ptr [EBP + -0x4],0x0
texture_0071387c:
    MOV EAX,dword ptr [EBP + 0x8]
texture_0071387f:
    TEST EAX,EAX
texture_00713881:
    JZ texture_007138e6
texture_00713887:
    MOV EDI,dword ptr [EBP + 0x8]
texture_0071388a:
    XOR EAX,EAX
texture_0071388c:
    MOV DH,byte ptr [EDI]
texture_0071388e:
    MOV ECX,EDI
texture_00713890:
    TEST DH,DH
texture_00713892:
    JZ texture_0071389c
texture_00713894:
    INC ECX
texture_00713895:
    INC EAX
texture_00713896:
    MOV DL,byte ptr [ECX]
texture_00713898:
    TEST DL,DL
texture_0071389a:
    JNZ texture_00713894
texture_0071389c:
    MOV EDI,EAX
texture_0071389e:
    INC EDI
texture_0071389f:
    CMP EDI,dword ptr [EBP + -0x54]
texture_007138a2:
    JG texture_007138ac
texture_007138a4:
    MOV dword ptr [EBP + -0x50],EDI
texture_007138a7:
    MOV EBX,dword ptr [EBP + -0x4c]
texture_007138aa:
    JMP texture_007138d8
texture_007138ac:
    MOV ESI,dword ptr [EBP + -0x48]
texture_007138af:
    MOV EDX,dword ptr [ESI]
texture_007138b1:
    MOV ECX,ESI
texture_007138b3:
    PUSH EDI
texture_007138b4:
    PUSH dword ptr [EBP + -0x4c]
texture_007138b7:
    CALL dword ptr [EDX + 0x20]
texture_007138ba:
    MOV EBX,EAX
texture_007138bc:
    MOV EDX,dword ptr [ESI]
texture_007138be:
    MOV ECX,ESI
texture_007138c0:
    PUSH EBX
texture_007138c1:
    CALL dword ptr [EDX + 0x8]
texture_007138c4:
    TEST EBX,EBX
texture_007138c6:
    JZ texture_007138e6
texture_007138cc:
    MOV dword ptr [EBP + -0x50],EDI
texture_007138cf:
    SHR EAX,0x0
texture_007138d2:
    MOV dword ptr [EBP + -0x54],EAX
texture_007138d5:
    MOV dword ptr [EBP + -0x4c],EBX
texture_007138d8:
    PUSH EDI
texture_007138d9:
    MOV EDX,dword ptr [EBP + 0x8]
texture_007138dc:
    PUSH EDX
texture_007138dd:
    PUSH EBX
texture_007138de:
    CALL textureCopyBytes
texture_007138e3:
    ADD ESP,0xc
texture_007138e6:
    MOV dword ptr [EBP + -0x4],0x1
texture_007138ed:
    LEA ECX,[EBP + -0x68]
texture_007138f0:
    LEA EDX,[EBP + -0x54]
texture_007138f3:
    CALL textureResolveFilename
texture_007138f8:
    MOV dword ptr [EBP + -0x3c],0x1
texture_007138ff:
    MOV dword ptr [EBP + -0x4],0x2
texture_00713906:
    LEA EAX,[EBP + -0x54]
texture_00713909:
    MOV dword ptr [EBP + -0x40],EAX
texture_0071390c:
    MOV dword ptr [EBP + -0x4],0x3
texture_00713913:
    MOV dword ptr [EBP + -0x4],0x2
texture_0071391a:
    MOV EAX,dword ptr [EBP + -0x4c]
texture_0071391d:
    TEST EAX,EAX
texture_0071391f:
    JZ texture_0071392a
texture_00713921:
    MOV ECX,dword ptr [EBP + -0x48]
texture_00713924:
    MOV EDX,dword ptr [ECX]
texture_00713926:
    PUSH EAX
texture_00713927:
    CALL dword ptr [EDX + 0x24]
texture_0071392a:
    MOV ECX,dword ptr [EBP + -0x60]
texture_0071392d:
    TEST ECX,ECX
texture_0071392f:
    JZ texture_00714d43
texture_00713935:
    CMP dword ptr [EBP + -0x64],0x0
texture_00713939:
    JLE texture_00714d43
texture_0071393f:
    CALL textureFileExtension
texture_00713944:
    MOV dword ptr [EBP + -0x14],EAX
texture_00713947:
    TEST EAX,EAX
texture_00713949:
    JZ texture_007149c4
texture_0071394f:
    MOV ECX,offset textureText00a04d40
texture_00713954:
    MOV EDX,0x17a
texture_00713959:
    CALL textureLoadingSource
texture_0071395e:
    PUSH offset textureText00a022d0
texture_00713963:
    MOV EAX,dword ptr [EBP + -0x14]
texture_00713966:
    PUSH EAX
texture_00713967:
    CALL textureCompareCaseInsensitive
texture_0071396c:
    ADD ESP,0x8
texture_0071396f:
    TEST EAX,EAX
texture_00713971:
    JZ texture_00713988
texture_00713973:
    PUSH offset textureText00a022d8
texture_00713978:
    MOV EAX,dword ptr [EBP + -0x14]
texture_0071397b:
    PUSH EAX
texture_0071397c:
    CALL textureCompareCaseInsensitive
texture_00713981:
    ADD ESP,0x8
texture_00713984:
    TEST EAX,EAX
texture_00713986:
    JNZ texture_00713a03
texture_00713988:
    MOV ECX,dword ptr [EBP + -0x60]
texture_0071398b:
    TEST ECX,ECX
texture_0071398d:
    JZ texture_007143ed
texture_00713993:
    CMP dword ptr [EBP + -0x64],0x0
texture_00713997:
    JLE texture_007143ed
texture_0071399d:
    MOVZX EAX,byte ptr [EBP + 0xc]
texture_007139a1:
    MOV EDX,dword ptr [EBP + -0x18]
texture_007139a4:
    PUSH EAX
texture_007139a5:
    PUSH dword ptr [EDX + 0x10]
texture_007139a8:
    PUSH dword ptr [EDX + 0xc]
texture_007139ab:
    PUSH ECX
texture_007139ac:
    LEA ECX,[EBP - 0x1b0]
texture_007139b2:
    CALL textureLoadDtxFile
texture_007139b7:
    MOV EAX,dword ptr [EAX]
texture_007139b9:
    LEA EDX,[EBP + -0x68]
texture_007139bc:
    MOV dword ptr [EBP + -0x14],EAX
texture_007139bf:
    MOV dword ptr [EBP + -0x3c],0x0
texture_007139c6:
    MOV dword ptr [EBP + -0x58],EDX
texture_007139c9:
    MOV dword ptr [EBP + -0x4],0xd
texture_007139d0:
    MOV dword ptr [EBP + -0x4],0x2
texture_007139d7:
    MOV EAX,dword ptr [EBP + -0x60]
texture_007139da:
    TEST EAX,EAX
texture_007139dc:
    JZ texture_007139e7
texture_007139de:
    MOV ECX,dword ptr [EBP + -0x5c]
texture_007139e1:
    MOV EDX,dword ptr [ECX]
texture_007139e3:
    PUSH EAX
texture_007139e4:
    CALL dword ptr [EDX + 0x24]
texture_007139e7:
    MOV EAX,dword ptr [EBP + -0x14]
texture_007139ea:
    MOV EDI,dword ptr [EBP + -0x38]
texture_007139ed:
    MOV ESI,dword ptr [EBP + -0x34]
texture_007139f0:
    MOV EBX,dword ptr [EBP + -0x30]
texture_007139f3:
    MOV ECX,dword ptr [EBP + -0xc]
texture_007139f6:
    MOV dword ptr FS:[0x0],ECX
texture_007139fd:
    MOV ESP,EBP
texture_007139ff:
    POP EBP
texture_00713a00:
    RET 0x8
texture_00713a03:
    MOV ECX,offset textureText00a04d40
texture_00713a08:
    MOV EDX,0x17f
texture_00713a0d:
    CALL textureLoadingSource
texture_00713a12:
    PUSH offset textureText00a04f38
texture_00713a17:
    MOV EAX,dword ptr [EBP + -0x14]
texture_00713a1a:
    PUSH EAX
texture_00713a1b:
    CALL textureCompareCaseInsensitive
texture_00713a20:
    ADD ESP,0x8
texture_00713a23:
    TEST EAX,EAX
texture_00713a25:
    JNZ texture_00713b9d
texture_00713a2b:
    LEA EAX,[EBP - 0xdc]
texture_00713a31:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_00713a37:
    MOV EDX,0x0
texture_00713a3c:
    MOV dword ptr [EBP - 0xf0],EAX
texture_00713a42:
    MOV dword ptr [EBP - 0xec],ECX
texture_00713a48:
    MOV dword ptr [EBP - 0xd4],EDX
texture_00713a4e:
    MOV dword ptr [EBP - 0xd8],EDX
texture_00713a54:
    MOV dword ptr [EBP - 0xdc],EDX
texture_00713a5a:
    MOV dword ptr [EBP - 0xd0],ECX
texture_00713a60:
    MOV dword ptr [EBP + -0x4],0x1e
texture_00713a67:
    CMP dword ptr [EBP - 0xec],0x0
texture_00713a6e:
    JZ texture_00714415
texture_00713a74:
    MOV dword ptr [EBP - 0x88],0x1
texture_00713a7e:
    MOV dword ptr [EBP + -0x4],0x1f
texture_00713a85:
    MOV EDX,dword ptr [EBP + -0x60]
texture_00713a88:
    TEST EDX,EDX
texture_00713a8a:
    JZ texture_0071440b
texture_00713a90:
    CMP dword ptr [EBP + -0x64],0x0
texture_00713a94:
    JLE texture_0071440b
texture_00713a9a:
    MOV ECX,EDX
texture_00713a9c:
    TEST EDX,EDX
texture_00713a9e:
    JZ texture_00714401
texture_00713aa4:
    CMP dword ptr [EBP + -0x64],0x0
texture_00713aa8:
    JLE texture_00714401
texture_00713aae:
    MOV EAX,dword ptr [EBP + -0x14]
texture_00713ab1:
    SUB EAX,EDX
texture_00713ab3:
    PUSH EAX
texture_00713ab4:
    PUSH ECX
texture_00713ab5:
    LEA ECX,[EBP - 0xdc]
texture_00713abb:
    CALL textureAppendBytes
texture_00713ac0:
    PUSH offset textureText00a022d0
texture_00713ac5:
    LEA ECX,[EBP - 0xdc]
texture_00713acb:
    CALL textureAppendString
texture_00713ad0:
    MOV ECX,dword ptr [EBP - 0xd4]
texture_00713ad6:
    TEST ECX,ECX
texture_00713ad8:
    JZ texture_007143f7
texture_00713ade:
    CMP dword ptr [EBP - 0xd8],0x0
texture_00713ae5:
    JLE texture_007143f7
texture_00713aeb:
    MOV ESI,dword ptr [EBP + -0x18]
texture_00713aee:
    MOV EBX,dword ptr [ESI + 0x4]
texture_00713af1:
    MOVZX EDX,byte ptr [EBP + 0xc]
texture_00713af5:
    ADD EBX,dword ptr [ESI + 0x8]
texture_00713af8:
    MOV EAX,EBX
texture_00713afa:
    SHR EAX,0x1f
texture_00713afd:
    ADD EBX,EAX
texture_00713aff:
    SAR EBX,0x1
texture_00713b01:
    PUSH EDX
texture_00713b02:
    PUSH EBX
texture_00713b03:
    PUSH 0x1
texture_00713b05:
    PUSH dword ptr [ESI + 0xc]
texture_00713b08:
    PUSH ECX
texture_00713b09:
    LEA ECX,[EBP - 0x270]
texture_00713b0f:
    CALL textureLoadDdsFile
texture_00713b14:
    MOV EAX,dword ptr [EAX]
texture_00713b16:
    LEA EDX,[EBP - 0xdc]
texture_00713b1c:
    MOV dword ptr [EBP + -0x14],EAX
texture_00713b1f:
    MOV dword ptr [EBP - 0x88],0x0
texture_00713b29:
    MOV dword ptr [EBP - 0xb0],EDX
texture_00713b2f:
    MOV dword ptr [EBP + -0x4],0x20
texture_00713b36:
    MOV dword ptr [EBP + -0x4],0x1f
texture_00713b3d:
    MOV EAX,dword ptr [EBP - 0xd4]
texture_00713b43:
    TEST EAX,EAX
texture_00713b45:
    JZ texture_00713b53
texture_00713b47:
    MOV ECX,dword ptr [EBP - 0xd0]
texture_00713b4d:
    MOV EDX,dword ptr [ECX]
texture_00713b4f:
    PUSH EAX
texture_00713b50:
    CALL dword ptr [EDX + 0x24]
texture_00713b53:
    MOV dword ptr [EBP + -0x3c],0x0
texture_00713b5a:
    LEA EAX,[EBP + -0x68]
texture_00713b5d:
    MOV dword ptr [EBP - 0xb8],EAX
texture_00713b63:
    MOV dword ptr [EBP + -0x4],0x21
texture_00713b6a:
    MOV dword ptr [EBP + -0x4],0x1f
texture_00713b71:
    MOV EAX,dword ptr [EBP + -0x60]
texture_00713b74:
    TEST EAX,EAX
texture_00713b76:
    JZ texture_00713b81
texture_00713b78:
    MOV ECX,dword ptr [EBP + -0x5c]
texture_00713b7b:
    MOV EDX,dword ptr [ECX]
texture_00713b7d:
    PUSH EAX
texture_00713b7e:
    CALL dword ptr [EDX + 0x24]
texture_00713b81:
    MOV EAX,dword ptr [EBP + -0x14]
texture_00713b84:
    MOV EDI,dword ptr [EBP + -0x38]
texture_00713b87:
    MOV ESI,dword ptr [EBP + -0x34]
texture_00713b8a:
    MOV EBX,dword ptr [EBP + -0x30]
texture_00713b8d:
    MOV ECX,dword ptr [EBP + -0xc]
texture_00713b90:
    MOV dword ptr FS:[0x0],ECX
texture_00713b97:
    MOV ESP,EBP
texture_00713b99:
    POP EBP
texture_00713b9a:
    RET 0x8
texture_00713b9d:
    PUSH 0xb
texture_00713b9f:
    MOV EAX,dword ptr [EBP + -0x14]
texture_00713ba2:
    PUSH offset textureText00a04f2c
texture_00713ba7:
    PUSH EAX
texture_00713ba8:
    CALL textureComparePrefix
texture_00713bad:
    ADD ESP,0xc
texture_00713bb0:
    TEST EAX,EAX
texture_00713bb2:
    JNZ texture_00713fec
texture_00713bb8:
    LEA EAX,[EBP - 0x14c]
texture_00713bbe:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_00713bc4:
    MOV EDX,0x0
texture_00713bc9:
    MOV dword ptr [EBP - 0x128],EAX
texture_00713bcf:
    MOV dword ptr [EBP - 0x124],ECX
texture_00713bd5:
    MOV dword ptr [EBP - 0x144],EDX
texture_00713bdb:
    MOV dword ptr [EBP - 0x148],EDX
texture_00713be1:
    MOV dword ptr [EBP - 0x14c],EDX
texture_00713be7:
    MOV dword ptr [EBP - 0x140],ECX
texture_00713bed:
    MOV dword ptr [EBP + -0x4],0x14
texture_00713bf4:
    CMP dword ptr [EBP - 0x124],0x0
texture_00713bfb:
    JZ texture_007146f5
texture_00713c01:
    MOV dword ptr [EBP - 0xe0],0x1
texture_00713c0b:
    MOV dword ptr [EBP + -0x4],0x15
texture_00713c12:
    MOV EAX,dword ptr [EBP + -0x60]
texture_00713c15:
    TEST EAX,EAX
texture_00713c17:
    JZ texture_007146eb
texture_00713c1d:
    CMP dword ptr [EBP + -0x64],0x0
texture_00713c21:
    JLE texture_007146eb
texture_00713c27:
    MOV EDX,EAX
texture_00713c29:
    TEST EAX,EAX
texture_00713c2b:
    JZ texture_007146e1
texture_00713c31:
    CMP dword ptr [EBP + -0x64],0x0
texture_00713c35:
    JLE texture_007146e1
texture_00713c3b:
    NEG EAX
texture_00713c3d:
    LEA ECX,[EBP - 0x14c]
texture_00713c43:
    ADD EAX,dword ptr [EBP + -0x14]
texture_00713c46:
    PUSH EAX
texture_00713c47:
    PUSH EDX
texture_00713c48:
    CALL textureAppendBytes
texture_00713c4d:
    LEA EAX,[EBP - 0x15c]
texture_00713c53:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_00713c59:
    MOV EDX,0x0
texture_00713c5e:
    MOV dword ptr [EBP - 0x130],EAX
texture_00713c64:
    MOV dword ptr [EBP - 0x12c],ECX
texture_00713c6a:
    MOV dword ptr [EBP - 0x154],EDX
texture_00713c70:
    MOV dword ptr [EBP - 0x158],EDX
texture_00713c76:
    MOV dword ptr [EBP - 0x15c],EDX
texture_00713c7c:
    MOV dword ptr [EBP - 0x150],ECX
texture_00713c82:
    MOV dword ptr [EBP + -0x4],0x16
texture_00713c89:
    CMP dword ptr [EBP - 0x12c],0x0
texture_00713c90:
    JZ texture_00714653
texture_00713c96:
    MOV dword ptr [EBP - 0xe4],0x1
texture_00713ca0:
    MOV dword ptr [EBP + -0x4],0x17
texture_00713ca7:
    LEA EAX,[EBP - 0x16c]
texture_00713cad:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_00713cb3:
    MOV EDX,0x0
texture_00713cb8:
    MOV dword ptr [EBP - 0x138],EAX
texture_00713cbe:
    MOV dword ptr [EBP - 0x134],ECX
texture_00713cc4:
    MOV dword ptr [EBP - 0x164],EDX
texture_00713cca:
    MOV dword ptr [EBP - 0x168],EDX
texture_00713cd0:
    MOV dword ptr [EBP - 0x16c],EDX
texture_00713cd6:
    MOV dword ptr [EBP - 0x160],ECX
texture_00713cdc:
    MOV dword ptr [EBP + -0x4],0x18
texture_00713ce3:
    CMP dword ptr [EBP - 0x134],0x0
texture_00713cea:
    JZ texture_007145c5
texture_00713cf0:
    MOV dword ptr [EBP - 0xe8],0x1
texture_00713cfa:
    MOV dword ptr [EBP + -0x4],0x19
texture_00713d01:
    MOV ECX,dword ptr [EBP - 0x144]
texture_00713d07:
    TEST ECX,ECX
texture_00713d09:
    JZ texture_007145bb
texture_00713d0f:
    CMP dword ptr [EBP - 0x148],0x0
texture_00713d16:
    JLE texture_007145bb
texture_00713d1c:
    LEA EAX,[EBP - 0x16c]
texture_00713d22:
    LEA EDX,[EBP - 0x15c]
texture_00713d28:
    PUSH EAX
texture_00713d29:
    CALL splitResourcePath
texture_00713d2e:
    PUSH offset textureText009c3dc0
texture_00713d33:
    LEA ECX,[EBP - 0x15c]
texture_00713d39:
    CALL textureAppendString
texture_00713d3e:
    MOV EDI,dword ptr [EBP + -0x14]
texture_00713d41:
    XOR EAX,EAX
texture_00713d43:
    MOV DH,byte ptr [EDI]
texture_00713d45:
    MOV ECX,EDI
texture_00713d47:
    TEST DH,DH
texture_00713d49:
    JZ texture_00713d53
texture_00713d4b:
    INC ECX
texture_00713d4c:
    INC EAX
texture_00713d4d:
    MOV DL,byte ptr [ECX]
texture_00713d4f:
    TEST DL,DL
texture_00713d51:
    JNZ texture_00713d4b
texture_00713d53:
    MOV EDX,dword ptr [EBP + -0x14]
texture_00713d56:
    ADD EDX,0xb
texture_00713d59:
    ADD EAX,-0xc
texture_00713d5c:
    LEA ECX,[EBP - 0x15c]
texture_00713d62:
    PUSH EAX
texture_00713d63:
    PUSH EDX
texture_00713d64:
    CALL textureAppendBytes
texture_00713d69:
    MOV EAX,dword ptr [EBP - 0x144]
texture_00713d6f:
    TEST EAX,EAX
texture_00713d71:
    MOV dword ptr [EBP + -0x28],EAX
texture_00713d74:
    JZ texture_007145ae
texture_00713d7a:
    CMP dword ptr [EBP - 0x148],0x0
texture_00713d81:
    JLE texture_007145ae
texture_00713d87:
    MOV EAX,dword ptr [EBP - 0x154]
texture_00713d8d:
    TEST EAX,EAX
texture_00713d8f:
    MOV dword ptr [EBP + -0x14],EAX
texture_00713d92:
    JZ texture_007145a1
texture_00713d98:
    CMP dword ptr [EBP - 0x158],0x0
texture_00713d9f:
    JLE texture_007145a1
texture_00713da5:
    MOV EDX,dword ptr [EBP + -0x18]
texture_00713da8:
    MOV EDI,dword ptr [EDX + 0x4]
texture_00713dab:
    MOV ESI,dword ptr [EDX + 0x8]
texture_00713dae:
    MOV EAX,dword ptr [EDX + 0xc]
texture_00713db1:
    MOV EBX,dword ptr [EDX + 0x10]
texture_00713db4:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b560c]
    CMP dword ptr [EDX],0x0
    POP EDX
texture_00713dbb:
    MOV dword ptr [EBP + -0x20],EAX
texture_00713dbe:
    MOV dword ptr [EBP + -0x2c],EBX
texture_00713dc1:
    JNZ texture_00713ed3
texture_00713dc7:
    MOVZX EAX,byte ptr [EBP + 0xc]
texture_00713dcb:
    TEST EAX,EAX
texture_00713dcd:
    JNZ texture_007144a3
texture_00713dd3:
    MOV EAX,0x0
texture_00713dd8:
    MOV dword ptr [EBP + -0x14],EAX
texture_00713ddb:
    MOV dword ptr [EBP - 0xe8],0x0
texture_00713de5:
    LEA EAX,[EBP - 0x16c]
texture_00713deb:
    MOV dword ptr [EBP - 0x100],EAX
texture_00713df1:
    MOV dword ptr [EBP + -0x4],0x1a
texture_00713df8:
    MOV dword ptr [EBP + -0x4],0x19
texture_00713dff:
    MOV EAX,dword ptr [EBP - 0x164]
texture_00713e05:
    TEST EAX,EAX
texture_00713e07:
    JZ texture_00713e15
texture_00713e09:
    MOV ECX,dword ptr [EBP - 0x160]
texture_00713e0f:
    MOV EDX,dword ptr [ECX]
texture_00713e11:
    PUSH EAX
texture_00713e12:
    CALL dword ptr [EDX + 0x24]
texture_00713e15:
    MOV dword ptr [EBP - 0xe4],0x0
texture_00713e1f:
    LEA EAX,[EBP - 0x15c]
texture_00713e25:
    MOV dword ptr [EBP - 0x108],EAX
texture_00713e2b:
    MOV dword ptr [EBP + -0x4],0x1b
texture_00713e32:
    MOV dword ptr [EBP + -0x4],0x19
texture_00713e39:
    MOV EAX,dword ptr [EBP - 0x154]
texture_00713e3f:
    TEST EAX,EAX
texture_00713e41:
    JZ texture_00713e4f
texture_00713e43:
    MOV ECX,dword ptr [EBP - 0x150]
texture_00713e49:
    MOV EDX,dword ptr [ECX]
texture_00713e4b:
    PUSH EAX
texture_00713e4c:
    CALL dword ptr [EDX + 0x24]
texture_00713e4f:
    MOV dword ptr [EBP - 0xe0],0x0
texture_00713e59:
    LEA EAX,[EBP - 0x14c]
texture_00713e5f:
    MOV dword ptr [EBP - 0x110],EAX
texture_00713e65:
    MOV dword ptr [EBP + -0x4],0x1c
texture_00713e6c:
    MOV dword ptr [EBP + -0x4],0x19
texture_00713e73:
    MOV EAX,dword ptr [EBP - 0x144]
texture_00713e79:
    TEST EAX,EAX
texture_00713e7b:
    JZ texture_00713e89
texture_00713e7d:
    MOV ECX,dword ptr [EBP - 0x140]
texture_00713e83:
    MOV EDX,dword ptr [ECX]
texture_00713e85:
    PUSH EAX
texture_00713e86:
    CALL dword ptr [EDX + 0x24]
texture_00713e89:
    MOV dword ptr [EBP + -0x3c],0x0
texture_00713e90:
    LEA EAX,[EBP + -0x68]
texture_00713e93:
    MOV dword ptr [EBP - 0x118],EAX
texture_00713e99:
    MOV dword ptr [EBP + -0x4],0x1d
texture_00713ea0:
    MOV dword ptr [EBP + -0x4],0x19
texture_00713ea7:
    MOV EAX,dword ptr [EBP + -0x60]
texture_00713eaa:
    TEST EAX,EAX
texture_00713eac:
    JZ texture_00713eb7
texture_00713eae:
    MOV ECX,dword ptr [EBP + -0x5c]
texture_00713eb1:
    MOV EDX,dword ptr [ECX]
texture_00713eb3:
    PUSH EAX
texture_00713eb4:
    CALL dword ptr [EDX + 0x24]
texture_00713eb7:
    MOV EAX,dword ptr [EBP + -0x14]
texture_00713eba:
    MOV EDI,dword ptr [EBP + -0x38]
texture_00713ebd:
    MOV ESI,dword ptr [EBP + -0x34]
texture_00713ec0:
    MOV EBX,dword ptr [EBP + -0x30]
texture_00713ec3:
    MOV ECX,dword ptr [EBP + -0xc]
texture_00713ec6:
    MOV dword ptr FS:[0x0],ECX
texture_00713ecd:
    MOV ESP,EBP
texture_00713ecf:
    POP EBP
texture_00713ed0:
    RET 0x8
texture_00713ed3:
    MOV ECX,offset textureText00a04d40
texture_00713ed8:
    MOV EDX,0x146
texture_00713edd:
    CALL textureLoadingSource
texture_00713ee2:
    MOV ECX,dword ptr [EBP + -0x28]
texture_00713ee5:
    PUSH ECX
    MOV ECX,dword ptr [textureGlobal009b6a28]
    MOV EDX,dword ptr [ECX]
    POP ECX
texture_00713eeb:
    CALL textureLoadColorImage
texture_00713ef0:
    MOV EBX,EAX
texture_00713ef2:
    TEST EBX,EBX
texture_00713ef4:
    JZ texture_0071456a
texture_00713efa:
    XOR EDX,EDX
texture_00713efc:
    TEST EDI,EDI
texture_00713efe:
    MOVSX EAX,word ptr [EBX]
texture_00713f01:
    JGE texture_00713f05
texture_00713f03:
    MOV EDI,EDX
texture_00713f05:
    TEST ESI,ESI
texture_00713f07:
    MOV ECX,EDI
texture_00713f09:
    JGE texture_00713f0d
texture_00713f0b:
    MOV ESI,EDX
texture_00713f0d:
    MOV EDI,0x1
texture_00713f12:
    SHL EDI,CL
texture_00713f14:
    MOV ECX,ESI
texture_00713f16:
    MOV ESI,0x1
texture_00713f1b:
    CDQ
texture_00713f1c:
    IDIV EDI
texture_00713f1e:
    MOV EDI,EAX
texture_00713f20:
    MOVSX EAX,word ptr [EBX + 0x2]
texture_00713f24:
    MOV dword ptr [EBP + -0x24],EDI
texture_00713f27:
    SHL ESI,CL
texture_00713f29:
    CDQ
texture_00713f2a:
    IDIV ESI
texture_00713f2c:
    MOV dword ptr [EBP + -0x1c],EAX
texture_00713f2f:
    TEST EDI,EDI
texture_00713f31:
    JNZ texture_00713f3b
texture_00713f33:
    MOV EDX,0x1
texture_00713f38:
    MOV dword ptr [EBP + -0x24],EDX
texture_00713f3b:
    MOV EDX,EAX
texture_00713f3d:
    TEST EDX,EDX
texture_00713f3f:
    JNZ texture_00713f49
texture_00713f41:
    MOV EDX,0x1
texture_00713f46:
    MOV dword ptr [EBP + -0x1c],EDX
texture_00713f49:
    MOV ECX,dword ptr [EBP + -0x14]
texture_00713f4c:
    PUSH ECX
    MOV ECX,dword ptr [textureGlobal009b6a28]
    MOV EDX,dword ptr [ECX]
    POP ECX
texture_00713f52:
    CALL textureLoadGrayImage
texture_00713f57:
    MOV dword ptr [EBP + -0x18],EAX
texture_00713f5a:
    MOV EDX,EAX
texture_00713f5c:
    TEST EDX,EDX
texture_00713f5e:
    JZ texture_007144c8
texture_00713f64:
    MOVSX EAX,word ptr [EBX]
texture_00713f67:
    CMP AX,word ptr [EDX]
texture_00713f6a:
    JZ texture_00713fae
texture_00713f6c:
    MOV ECX,offset textureText00a04d40
texture_00713f71:
    MOV EDX,0x15a
texture_00713f76:
    CALL textureDiagnosticContext
texture_00713f7b:
    MOVSX ECX,word ptr [EBX]
texture_00713f7e:
    MOVSX EDX,word ptr [EBX + 0x2]
texture_00713f82:
    MOV ESI,dword ptr [EBP + -0x18]
texture_00713f85:
    MOVSX EAX,word ptr [ESI]
texture_00713f88:
    MOVSX EDI,word ptr [ESI + 0x2]
texture_00713f8c:
    MOV ESI,dword ptr [EBP + -0x14]
texture_00713f8f:
    PUSH EDI
texture_00713f90:
    PUSH EAX
texture_00713f91:
    PUSH ESI
texture_00713f92:
    PUSH EDX
texture_00713f93:
    PUSH ECX
texture_00713f94:
    MOV EDX,dword ptr [EBP + -0x28]
texture_00713f97:
    PUSH EDX
texture_00713f98:
    PUSH offset textureText00a04e60
texture_00713f9d:
    CALL textureDiagnosticFatal
texture_00713fa2:
    ADD ESP,0x1c
texture_00713fa5:
    MOVSX EAX,word ptr [EBX]
texture_00713fa8:
    MOVSX EDI,word ptr [EBX + 0x2]
texture_00713fac:
    JMP texture_00713fb8
texture_00713fae:
    MOVSX EDI,word ptr [EBX + 0x2]
texture_00713fb2:
    CMP DI,word ptr [EDX + 0x2]
texture_00713fb6:
    JNZ texture_00713f6c
texture_00713fb8:
    LEA ESI,[EBX + 0x4]
texture_00713fbb:
    MOV EDX,dword ptr [EBP + -0x18]
texture_00713fbe:
    LEA ECX,[EDX + 0x4]
texture_00713fc1:
    XOR EDX,EDX
texture_00713fc3:
    IMUL EAX,EDI
texture_00713fc6:
    TEST EAX,EAX
texture_00713fc8:
    JLE texture_007144c8
texture_00713fce:
    MOVZX EAX,byte ptr [ECX]
texture_00713fd1:
    INC EDX
texture_00713fd2:
    INC ECX
texture_00713fd3:
    MOV byte ptr [ESI + 0x3],AL
texture_00713fd6:
    ADD ESI,0x4
texture_00713fd9:
    MOVSX EAX,word ptr [EBX]
texture_00713fdc:
    MOVSX EDI,word ptr [EBX + 0x2]
texture_00713fe0:
    IMUL EAX,EDI
texture_00713fe3:
    CMP EDX,EAX
texture_00713fe5:
    JL texture_00713fce
texture_00713fe7:
    JMP texture_007144c8
texture_00713fec:
    PUSH offset textureText00a04f24
texture_00713ff1:
    MOV EAX,dword ptr [EBP + -0x14]
texture_00713ff4:
    PUSH EAX
texture_00713ff5:
    CALL textureCompareCaseInsensitive
texture_00713ffa:
    ADD ESP,0x8
texture_00713ffd:
    TEST EAX,EAX
texture_00713fff:
    JNZ texture_007140b9
texture_00714005:
    MOV ESI,dword ptr [EBP + -0x60]
texture_00714008:
    TEST ESI,ESI
texture_0071400a:
    JZ texture_007147a5
texture_00714010:
    CMP dword ptr [EBP + -0x64],0x0
texture_00714014:
    JLE texture_007147a5
texture_0071401a:
    MOV EBX,dword ptr [EBP + -0x18]
texture_0071401d:
    MOV EBX,dword ptr [EBX + 0xc]
texture_00714020:
    LEA EAX,[EBP - 0x208]
texture_00714026:
    PUSH EAX
texture_00714027:
    MOV ECX,ESI
texture_00714029:
    PUSH ECX
    MOV ECX,dword ptr [textureGlobal009b6a28]
    MOV EDX,dword ptr [ECX]
    POP ECX
texture_0071402f:
    CALL textureLoadHdrImage
texture_00714034:
    TEST EAX,EAX
texture_00714036:
    JNZ texture_0071404e
texture_00714038:
    MOVZX EAX,byte ptr [EBP + 0xc]
texture_0071403c:
    TEST EAX,EAX
texture_0071403e:
    JNZ texture_00714783
texture_00714044:
    MOV EAX,0x0
texture_00714049:
    MOV dword ptr [EBP + -0x20],EAX
texture_0071404c:
    JMP texture_0071406f
texture_0071404e:
    MOV EDI,0x3f800000
texture_00714053:
    MOVZX EDX,byte ptr [EBP + 0xc]
texture_00714057:
    MOV ECX,EAX
texture_00714059:
    PUSH EDI
texture_0071405a:
    PUSH EDI
texture_0071405b:
    PUSH EDI
texture_0071405c:
    PUSH 0x0
texture_0071405e:
    PUSH EDX
texture_0071405f:
    LEA EDX,[EBP - 0x208]
texture_00714065:
    PUSH EBX
texture_00714066:
    PUSH ESI
texture_00714067:
    CALL textureCreateHdr
texture_0071406c:
    MOV dword ptr [EBP + -0x20],EAX
texture_0071406f:
    MOV dword ptr [EBP + -0x3c],0x0
texture_00714076:
    LEA EAX,[EBP + -0x68]
texture_00714079:
    MOV dword ptr [EBP - 0x1d0],EAX
texture_0071407f:
    MOV dword ptr [EBP + -0x4],0x13
texture_00714086:
    MOV dword ptr [EBP + -0x4],0x2
texture_0071408d:
    MOV EAX,dword ptr [EBP + -0x60]
texture_00714090:
    TEST EAX,EAX
texture_00714092:
    JZ texture_0071409d
texture_00714094:
    MOV ECX,dword ptr [EBP + -0x5c]
texture_00714097:
    MOV EDX,dword ptr [ECX]
texture_00714099:
    PUSH EAX
texture_0071409a:
    CALL dword ptr [EDX + 0x24]
texture_0071409d:
    MOV EAX,dword ptr [EBP + -0x20]
texture_007140a0:
    MOV EDI,dword ptr [EBP + -0x38]
texture_007140a3:
    MOV ESI,dword ptr [EBP + -0x34]
texture_007140a6:
    MOV EBX,dword ptr [EBP + -0x30]
texture_007140a9:
    MOV ECX,dword ptr [EBP + -0xc]
texture_007140ac:
    MOV dword ptr FS:[0x0],ECX
texture_007140b3:
    MOV ESP,EBP
texture_007140b5:
    POP EBP
texture_007140b6:
    RET 0x8
texture_007140b9:
    LEA EAX,[EBP - 0x17c]
texture_007140bf:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_007140c5:
    MOV EDX,0x0
texture_007140ca:
    MOV dword ptr [EBP - 0x1e0],EAX
texture_007140d0:
    MOV dword ptr [EBP - 0x1dc],ECX
texture_007140d6:
    MOV dword ptr [EBP - 0x174],EDX
texture_007140dc:
    MOV dword ptr [EBP - 0x178],EDX
texture_007140e2:
    MOV dword ptr [EBP - 0x17c],EDX
texture_007140e8:
    MOV dword ptr [EBP - 0x170],ECX
texture_007140ee:
    MOV dword ptr [EBP + -0x4],0xe
texture_007140f5:
    CMP dword ptr [EBP - 0x1dc],0x0
texture_007140fc:
    JZ texture_0071493a
texture_00714102:
    MOV dword ptr [EBP - 0x1b4],0x1
texture_0071410c:
    MOV dword ptr [EBP + -0x4],0xf
texture_00714113:
    MOV EDX,dword ptr [EBP + -0x60]
texture_00714116:
    TEST EDX,EDX
texture_00714118:
    JZ texture_00714930
texture_0071411e:
    CMP dword ptr [EBP + -0x64],0x0
texture_00714122:
    JLE texture_00714930
texture_00714128:
    MOV ECX,EDX
texture_0071412a:
    TEST EDX,EDX
texture_0071412c:
    JZ texture_00714926
texture_00714132:
    CMP dword ptr [EBP + -0x64],0x0
texture_00714136:
    JLE texture_00714926
texture_0071413c:
    MOV EAX,dword ptr [EBP + -0x14]
texture_0071413f:
    SUB EAX,EDX
texture_00714141:
    PUSH EAX
texture_00714142:
    PUSH ECX
texture_00714143:
    LEA ECX,[EBP - 0x17c]
texture_00714149:
    CALL textureAppendBytes
texture_0071414e:
    PUSH offset textureText00a022d0
texture_00714153:
    LEA ECX,[EBP - 0x17c]
texture_00714159:
    CALL textureAppendString
texture_0071415e:
    MOV ECX,offset textureText00a04d40
texture_00714163:
    MOV EDX,0x194
texture_00714168:
    CALL textureLoadingSource
texture_0071416d:
    MOV ECX,dword ptr [EBP - 0x174]
texture_00714173:
    TEST ECX,ECX
texture_00714175:
    JZ texture_0071491c
texture_0071417b:
    CMP dword ptr [EBP - 0x178],0x0
texture_00714182:
    JLE texture_0071491c
texture_00714188:
    XOR EDX,EDX
texture_0071418a:
    CALL textureFileExists
texture_0071418f:
    TEST EAX,EAX
texture_00714191:
    JNZ texture_0071431f
texture_00714197:
    LEA EAX,[EBP - 0x17c]
texture_0071419d:
    MOV dword ptr [EBP - 0x1d8],EAX
texture_007141a3:
    MOV dword ptr [EBP + -0x4],0x12
texture_007141aa:
    MOV dword ptr [EBP + -0x4],0x2
texture_007141b1:
    MOV EAX,dword ptr [EBP - 0x174]
texture_007141b7:
    TEST EAX,EAX
texture_007141b9:
    JZ texture_007141c7
texture_007141bb:
    MOV ECX,dword ptr [EBP - 0x170]
texture_007141c1:
    MOV EDX,dword ptr [ECX]
texture_007141c3:
    PUSH EAX
texture_007141c4:
    CALL dword ptr [EDX + 0x24]
texture_007141c7:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b560c]
    CMP dword ptr [EDX],0x0
    POP EDX
texture_007141ce:
    JNZ texture_00714225
texture_007141d0:
    MOVZX EAX,byte ptr [EBP + 0xc]
texture_007141d4:
    TEST EAX,EAX
texture_007141d6:
    JNZ texture_007147af
texture_007141dc:
    MOV dword ptr [EBP + -0x3c],0x0
texture_007141e3:
    LEA EAX,[EBP + -0x68]
texture_007141e6:
    MOV dword ptr [EBP - 0x120],EAX
texture_007141ec:
    MOV dword ptr [EBP + -0x4],0x22
texture_007141f3:
    MOV dword ptr [EBP + -0x4],0x2
texture_007141fa:
    MOV EAX,dword ptr [EBP + -0x60]
texture_007141fd:
    TEST EAX,EAX
texture_007141ff:
    JZ texture_0071420a
texture_00714201:
    MOV ECX,dword ptr [EBP + -0x5c]
texture_00714204:
    MOV EDX,dword ptr [ECX]
texture_00714206:
    PUSH EAX
texture_00714207:
    CALL dword ptr [EDX + 0x24]
texture_0071420a:
    XOR EAX,EAX
texture_0071420c:
    MOV EDI,dword ptr [EBP + -0x38]
texture_0071420f:
    MOV ESI,dword ptr [EBP + -0x34]
texture_00714212:
    MOV EBX,dword ptr [EBP + -0x30]
texture_00714215:
    MOV ECX,dword ptr [EBP + -0xc]
texture_00714218:
    MOV dword ptr FS:[0x0],ECX
texture_0071421f:
    MOV ESP,EBP
texture_00714221:
    POP EBP
texture_00714222:
    RET 0x8
texture_00714225:
    MOV ECX,offset textureText00a04d40
texture_0071422a:
    MOV EDX,0x1a7
texture_0071422f:
    CALL textureLoadingSource
texture_00714234:
    MOV ECX,dword ptr [EBP + -0x60]
texture_00714237:
    TEST ECX,ECX
texture_00714239:
    JZ texture_00714908
texture_0071423f:
    CMP dword ptr [EBP + -0x64],0x0
texture_00714243:
    JLE texture_00714908
texture_00714249:
    PUSH ECX
    MOV ECX,dword ptr [textureGlobal009b6a28]
    MOV EDX,dword ptr [ECX]
    POP ECX
texture_0071424f:
    CALL textureLoadColorImage
texture_00714254:
    MOV EDI,EAX
texture_00714256:
    TEST EDI,EDI
texture_00714258:
    JZ texture_00714884
texture_0071425e:
    XOR EDX,EDX
texture_00714260:
    MOV ESI,dword ptr [EBP + -0x18]
texture_00714263:
    MOV ECX,dword ptr [ESI + 0x4]
texture_00714266:
    TEST ECX,ECX
texture_00714268:
    MOV EBX,dword ptr [ESI + 0x8]
texture_0071426b:
    JGE texture_0071426f
texture_0071426d:
    MOV ECX,EDX
texture_0071426f:
    TEST EBX,EBX
texture_00714271:
    MOV dword ptr [ESI + 0x4],ECX
texture_00714274:
    JGE texture_00714278
texture_00714276:
    MOV EBX,EDX
texture_00714278:
    MOV dword ptr [ESI + 0x8],EBX
texture_0071427b:
    MOVSX EAX,word ptr [EDI]
texture_0071427e:
    MOV ESI,0x1
texture_00714283:
    SHL ESI,CL
texture_00714285:
    MOV ECX,EBX
texture_00714287:
    MOV EBX,0x1
texture_0071428c:
    CDQ
texture_0071428d:
    IDIV ESI
texture_0071428f:
    MOV ESI,EAX
texture_00714291:
    MOVSX EAX,word ptr [EDI + 0x2]
texture_00714295:
    SHL EBX,CL
texture_00714297:
    CDQ
texture_00714298:
    IDIV EBX
texture_0071429a:
    TEST ESI,ESI
texture_0071429c:
    JNZ texture_007142a3
texture_0071429e:
    MOV ESI,0x1
texture_007142a3:
    TEST EAX,EAX
texture_007142a5:
    JNZ texture_007142ac
texture_007142a7:
    MOV EAX,0x1
texture_007142ac:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b560c]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_007142b2:
    MOV EDX,dword ptr [ECX]
texture_007142b4:
    MOV EBX,dword ptr [EBP + -0x18]
texture_007142b7:
    PUSH dword ptr [EBX + 0x10]
texture_007142ba:
    PUSH dword ptr [EBX + 0xc]
texture_007142bd:
    PUSH EAX
texture_007142be:
    PUSH ESI
texture_007142bf:
    PUSH EDI
texture_007142c0:
    CALL dword ptr [EDX + 0x48]
texture_007142c3:
    MOV dword ptr [EBP + -0x14],EAX
texture_007142c6:
    MOV EDX,EAX
texture_007142c8:
    TEST EDX,EDX
texture_007142ca:
    JZ texture_007147e5
texture_007142d0:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6a28]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_007142d6:
    MOV EDX,dword ptr [ECX]
texture_007142d8:
    PUSH EDI
texture_007142d9:
    CALL dword ptr [EDX + 0x24]
texture_007142dc:
    LEA EAX,[EBP + -0x68]
texture_007142df:
    MOV dword ptr [EBP - 0xf8],EAX
texture_007142e5:
    MOV dword ptr [EBP + -0x4],0x25
texture_007142ec:
    MOV dword ptr [EBP + -0x4],0xffffffff
texture_007142f3:
    MOV EAX,dword ptr [EBP + -0x60]
texture_007142f6:
    TEST EAX,EAX
texture_007142f8:
    JZ texture_00714303
texture_007142fa:
    MOV ECX,dword ptr [EBP + -0x5c]
texture_007142fd:
    MOV EDX,dword ptr [ECX]
texture_007142ff:
    PUSH EAX
texture_00714300:
    CALL dword ptr [EDX + 0x24]
texture_00714303:
    MOV EAX,dword ptr [EBP + -0x14]
texture_00714306:
    MOV EDI,dword ptr [EBP + -0x38]
texture_00714309:
    MOV ESI,dword ptr [EBP + -0x34]
texture_0071430c:
    MOV EBX,dword ptr [EBP + -0x30]
texture_0071430f:
    MOV ECX,dword ptr [EBP + -0xc]
texture_00714312:
    MOV dword ptr FS:[0x0],ECX
texture_00714319:
    MOV ESP,EBP
texture_0071431b:
    POP EBP
texture_0071431c:
    RET 0x8
texture_0071431f:
    MOV ECX,dword ptr [EBP - 0x174]
texture_00714325:
    TEST ECX,ECX
texture_00714327:
    JZ texture_00714912
texture_0071432d:
    CMP dword ptr [EBP - 0x178],0x0
texture_00714334:
    JLE texture_00714912
texture_0071433a:
    MOV ESI,dword ptr [EBP + -0x18]
texture_0071433d:
    MOV EBX,dword ptr [ESI + 0x4]
texture_00714340:
    MOVZX EDX,byte ptr [EBP + 0xc]
texture_00714344:
    ADD EBX,dword ptr [ESI + 0x8]
texture_00714347:
    MOV EAX,EBX
texture_00714349:
    SHR EAX,0x1f
texture_0071434c:
    ADD EBX,EAX
texture_0071434e:
    SAR EBX,0x1
texture_00714350:
    PUSH EDX
texture_00714351:
    PUSH EBX
texture_00714352:
    PUSH dword ptr [ESI + 0x10]
texture_00714355:
    PUSH dword ptr [ESI + 0xc]
texture_00714358:
    PUSH ECX
texture_00714359:
    LEA ECX,[EBP - 0x2d8]
texture_0071435f:
    CALL textureLoadDdsFile
texture_00714364:
    MOV EAX,dword ptr [EAX]
texture_00714366:
    LEA EDX,[EBP - 0x17c]
texture_0071436c:
    MOV dword ptr [EBP + -0x2c],EAX
texture_0071436f:
    MOV dword ptr [EBP - 0x1b4],0x0
texture_00714379:
    MOV dword ptr [EBP - 0x1f8],EDX
texture_0071437f:
    MOV dword ptr [EBP + -0x4],0x10
texture_00714386:
    MOV dword ptr [EBP + -0x4],0xf
texture_0071438d:
    MOV EAX,dword ptr [EBP - 0x174]
texture_00714393:
    TEST EAX,EAX
texture_00714395:
    JZ texture_007143a3
texture_00714397:
    MOV ECX,dword ptr [EBP - 0x170]
texture_0071439d:
    MOV EDX,dword ptr [ECX]
texture_0071439f:
    PUSH EAX
texture_007143a0:
    CALL dword ptr [EDX + 0x24]
texture_007143a3:
    MOV dword ptr [EBP + -0x3c],0x0
texture_007143aa:
    LEA EAX,[EBP + -0x68]
texture_007143ad:
    MOV dword ptr [EBP - 0x200],EAX
texture_007143b3:
    MOV dword ptr [EBP + -0x4],0x11
texture_007143ba:
    MOV dword ptr [EBP + -0x4],0xf
texture_007143c1:
    MOV EAX,dword ptr [EBP + -0x60]
texture_007143c4:
    TEST EAX,EAX
texture_007143c6:
    JZ texture_007143d1
texture_007143c8:
    MOV ECX,dword ptr [EBP + -0x5c]
texture_007143cb:
    MOV EDX,dword ptr [ECX]
texture_007143cd:
    PUSH EAX
texture_007143ce:
    CALL dword ptr [EDX + 0x24]
texture_007143d1:
    MOV EAX,dword ptr [EBP + -0x2c]
texture_007143d4:
    MOV EDI,dword ptr [EBP + -0x38]
texture_007143d7:
    MOV ESI,dword ptr [EBP + -0x34]
texture_007143da:
    MOV EBX,dword ptr [EBP + -0x30]
texture_007143dd:
    MOV ECX,dword ptr [EBP + -0xc]
texture_007143e0:
    MOV dword ptr FS:[0x0],ECX
texture_007143e7:
    MOV ESP,EBP
texture_007143e9:
    POP EBP
texture_007143ea:
    RET 0x8
texture_007143ed:
    MOV ECX,offset textureText009bc520
texture_007143f2:
    JMP texture_0071399d
texture_007143f7:
    MOV ECX,offset textureText009bc520
texture_007143fc:
    JMP texture_00713aeb
texture_00714401:
    MOV EDX,offset textureText009bc520
texture_00714406:
    JMP texture_00713aae
texture_0071440b:
    MOV ECX,offset textureText009bc520
texture_00714410:
    JMP texture_00713a9c
texture_00714415:
    CALL textureStringAllocator
texture_0071441a:
    MOV ESI,EAX
texture_0071441c:
    CMP ESI,dword ptr [EBP - 0xd0]
texture_00714422:
    JZ texture_00713a74
texture_00714428:
    CMP dword ptr [EBP - 0xd4],0x0
texture_0071442f:
    JZ texture_00714498
texture_00714431:
    MOV EDX,dword ptr [ESI]
texture_00714433:
    MOV ECX,ESI
texture_00714435:
    PUSH dword ptr [EBP - 0xd8]
texture_0071443b:
    CALL dword ptr [EDX + 0x10]
texture_0071443e:
    MOV EBX,EAX
texture_00714440:
    MOV EDX,dword ptr [ESI]
texture_00714442:
    MOV ECX,ESI
texture_00714444:
    PUSH EBX
texture_00714445:
    CALL dword ptr [EDX + 0x8]
texture_00714448:
    MOV dword ptr [EBP + -0x2c],EAX
texture_0071444b:
    TEST EBX,EBX
texture_0071444d:
    JZ texture_00713a74
texture_00714453:
    PUSH dword ptr [EBP - 0xd8]
texture_00714459:
    PUSH dword ptr [EBP - 0xd4]
texture_0071445f:
    PUSH EBX
texture_00714460:
    CALL textureCopyBytes
texture_00714465:
    ADD ESP,0xc
texture_00714468:
    MOV EDX,dword ptr [EBP - 0xd4]
texture_0071446e:
    TEST EDX,EDX
texture_00714470:
    JZ texture_0071447e
texture_00714472:
    MOV ECX,dword ptr [EBP - 0xd0]
texture_00714478:
    MOV EDI,dword ptr [ECX]
texture_0071447a:
    PUSH EDX
texture_0071447b:
    CALL dword ptr [EDI + 0x24]
texture_0071447e:
    MOV dword ptr [EBP - 0xd0],ESI
texture_00714484:
    MOV EAX,dword ptr [EBP + -0x2c]
texture_00714487:
    MOV dword ptr [EBP - 0xd4],EBX
texture_0071448d:
    MOV dword ptr [EBP - 0xdc],EAX
texture_00714493:
    JMP texture_00713a74
texture_00714498:
    MOV dword ptr [EBP - 0xd0],ESI
texture_0071449e:
    JMP texture_00713a74
texture_007144a3:
    MOV ECX,offset textureText00a04d40
texture_007144a8:
    MOV EDX,0x142
texture_007144ad:
    CALL textureDiagnosticContext
texture_007144b2:
    MOV EAX,dword ptr [EBP + -0x28]
texture_007144b5:
    PUSH EAX
texture_007144b6:
    PUSH offset textureText009fa4d0
texture_007144bb:
    CALL textureDiagnosticFatal
texture_007144c0:
    ADD ESP,0x8
texture_007144c3:
    JMP texture_00713dd3
texture_007144c8:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b560c]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_007144ce:
    MOV EDX,dword ptr [ECX]
texture_007144d0:
    MOV EDI,dword ptr [EBP + -0x20]
texture_007144d3:
    OR EDI,0xc0
texture_007144d9:
    MOV ESI,dword ptr [EBP + -0x2c]
texture_007144dc:
    PUSH ESI
texture_007144dd:
    MOV ESI,dword ptr [EBP + -0x1c]
texture_007144e0:
    PUSH EDI
texture_007144e1:
    PUSH ESI
texture_007144e2:
    MOV ESI,dword ptr [EBP + -0x24]
texture_007144e5:
    PUSH ESI
texture_007144e6:
    PUSH EBX
texture_007144e7:
    CALL dword ptr [EDX + 0x48]
texture_007144ea:
    MOV dword ptr [EBP + -0x14],EAX
texture_007144ed:
    MOV EDX,EAX
texture_007144ef:
    TEST EDX,EDX
texture_007144f1:
    JZ texture_0071451b
texture_007144f3:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6a28]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_007144f9:
    MOV EDX,dword ptr [ECX]
texture_007144fb:
    PUSH EBX
texture_007144fc:
    CALL dword ptr [EDX + 0x24]
texture_007144ff:
    MOV EAX,dword ptr [EBP + -0x18]
texture_00714502:
    TEST EAX,EAX
texture_00714504:
    JZ texture_00713ddb
texture_0071450a:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6a28]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_00714510:
    MOV EDX,dword ptr [ECX]
texture_00714512:
    PUSH EAX
texture_00714513:
    CALL dword ptr [EDX + 0x24]
texture_00714516:
    JMP texture_00713ddb
texture_0071451b:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6a28]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_00714521:
    MOV EDX,dword ptr [ECX]
texture_00714523:
    PUSH EBX
texture_00714524:
    CALL dword ptr [EDX + 0x24]
texture_00714527:
    MOVZX EAX,byte ptr [EBP + 0xc]
texture_0071452b:
    TEST EAX,EAX
texture_0071452d:
    JNZ texture_0071453c
texture_0071452f:
    MOV EAX,0x0
texture_00714534:
    MOV dword ptr [EBP + -0x14],EAX
texture_00714537:
    JMP texture_00713ddb
texture_0071453c:
    MOV ECX,offset textureText00a04d40
texture_00714541:
    MOV EDX,0x168
texture_00714546:
    CALL textureDiagnosticContext
texture_0071454b:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b560c]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_00714551:
    MOV EAX,dword ptr [ECX]
texture_00714553:
    CALL dword ptr [EAX + 0x10]
texture_00714556:
    PUSH EAX
texture_00714557:
    MOV EAX,dword ptr [EBP + -0x28]
texture_0071455a:
    PUSH EAX
texture_0071455b:
    PUSH offset textureText009fa314
texture_00714560:
    CALL textureDiagnosticFatal
texture_00714565:
    ADD ESP,0xc
texture_00714568:
    JMP texture_0071452f
texture_0071456a:
    MOVZX EAX,byte ptr [EBP + 0xc]
texture_0071456e:
    TEST EAX,EAX
texture_00714570:
    JNZ texture_0071457f
texture_00714572:
    MOV EAX,0x0
texture_00714577:
    MOV dword ptr [EBP + -0x14],EAX
texture_0071457a:
    JMP texture_00713ddb
texture_0071457f:
    MOV ECX,offset textureText00a04d40
texture_00714584:
    MOV EDX,0x14a
texture_00714589:
    CALL textureDiagnosticContext
texture_0071458e:
    MOV EAX,dword ptr [EBP + -0x28]
texture_00714591:
    PUSH EAX
texture_00714592:
    PUSH offset textureText009fa2f8
texture_00714597:
    CALL textureDiagnosticFatal
texture_0071459c:
    ADD ESP,0x8
texture_0071459f:
    JMP texture_00714572
texture_007145a1:
    MOV EAX,offset textureText009bc520
texture_007145a6:
    MOV dword ptr [EBP + -0x14],EAX
texture_007145a9:
    JMP texture_00713da5
texture_007145ae:
    MOV EAX,offset textureText009bc520
texture_007145b3:
    MOV dword ptr [EBP + -0x28],EAX
texture_007145b6:
    JMP texture_00713d87
texture_007145bb:
    MOV ECX,offset textureText009bc520
texture_007145c0:
    JMP texture_00713d1c
texture_007145c5:
    CALL textureStringAllocator
texture_007145ca:
    MOV ESI,EAX
texture_007145cc:
    CMP ESI,dword ptr [EBP - 0x160]
texture_007145d2:
    JZ texture_00713cf0
texture_007145d8:
    CMP dword ptr [EBP - 0x164],0x0
texture_007145df:
    JZ texture_00714648
texture_007145e1:
    MOV EDX,dword ptr [ESI]
texture_007145e3:
    MOV ECX,ESI
texture_007145e5:
    PUSH dword ptr [EBP - 0x168]
texture_007145eb:
    CALL dword ptr [EDX + 0x10]
texture_007145ee:
    MOV EBX,EAX
texture_007145f0:
    MOV EDX,dword ptr [ESI]
texture_007145f2:
    MOV ECX,ESI
texture_007145f4:
    PUSH EBX
texture_007145f5:
    CALL dword ptr [EDX + 0x8]
texture_007145f8:
    MOV dword ptr [EBP + -0x2c],EAX
texture_007145fb:
    TEST EBX,EBX
texture_007145fd:
    JZ texture_00713cf0
texture_00714603:
    PUSH dword ptr [EBP - 0x168]
texture_00714609:
    PUSH dword ptr [EBP - 0x164]
texture_0071460f:
    PUSH EBX
texture_00714610:
    CALL textureCopyBytes
texture_00714615:
    ADD ESP,0xc
texture_00714618:
    MOV EDX,dword ptr [EBP - 0x164]
texture_0071461e:
    TEST EDX,EDX
texture_00714620:
    JZ texture_0071462e
texture_00714622:
    MOV ECX,dword ptr [EBP - 0x160]
texture_00714628:
    MOV EDI,dword ptr [ECX]
texture_0071462a:
    PUSH EDX
texture_0071462b:
    CALL dword ptr [EDI + 0x24]
texture_0071462e:
    MOV dword ptr [EBP - 0x160],ESI
texture_00714634:
    MOV EAX,dword ptr [EBP + -0x2c]
texture_00714637:
    MOV dword ptr [EBP - 0x164],EBX
texture_0071463d:
    MOV dword ptr [EBP - 0x16c],EAX
texture_00714643:
    JMP texture_00713cf0
texture_00714648:
    MOV dword ptr [EBP - 0x160],ESI
texture_0071464e:
    JMP texture_00713cf0
texture_00714653:
    CALL textureStringAllocator
texture_00714658:
    MOV ESI,EAX
texture_0071465a:
    CMP ESI,dword ptr [EBP - 0x150]
texture_00714660:
    JZ texture_00713c96
texture_00714666:
    CMP dword ptr [EBP - 0x154],0x0
texture_0071466d:
    JZ texture_007146d6
texture_0071466f:
    MOV EDX,dword ptr [ESI]
texture_00714671:
    MOV ECX,ESI
texture_00714673:
    PUSH dword ptr [EBP - 0x158]
texture_00714679:
    CALL dword ptr [EDX + 0x10]
texture_0071467c:
    MOV EBX,EAX
texture_0071467e:
    MOV EDX,dword ptr [ESI]
texture_00714680:
    MOV ECX,ESI
texture_00714682:
    PUSH EBX
texture_00714683:
    CALL dword ptr [EDX + 0x8]
texture_00714686:
    MOV dword ptr [EBP + -0x2c],EAX
texture_00714689:
    TEST EBX,EBX
texture_0071468b:
    JZ texture_00713c96
texture_00714691:
    PUSH dword ptr [EBP - 0x158]
texture_00714697:
    PUSH dword ptr [EBP - 0x154]
texture_0071469d:
    PUSH EBX
texture_0071469e:
    CALL textureCopyBytes
texture_007146a3:
    ADD ESP,0xc
texture_007146a6:
    MOV EDX,dword ptr [EBP - 0x154]
texture_007146ac:
    TEST EDX,EDX
texture_007146ae:
    JZ texture_007146bc
texture_007146b0:
    MOV ECX,dword ptr [EBP - 0x150]
texture_007146b6:
    MOV EDI,dword ptr [ECX]
texture_007146b8:
    PUSH EDX
texture_007146b9:
    CALL dword ptr [EDI + 0x24]
texture_007146bc:
    MOV dword ptr [EBP - 0x150],ESI
texture_007146c2:
    MOV EAX,dword ptr [EBP + -0x2c]
texture_007146c5:
    MOV dword ptr [EBP - 0x154],EBX
texture_007146cb:
    MOV dword ptr [EBP - 0x15c],EAX
texture_007146d1:
    JMP texture_00713c96
texture_007146d6:
    MOV dword ptr [EBP - 0x150],ESI
texture_007146dc:
    JMP texture_00713c96
texture_007146e1:
    MOV EAX,offset textureText009bc520
texture_007146e6:
    JMP texture_00713c3b
texture_007146eb:
    MOV EDX,offset textureText009bc520
texture_007146f0:
    JMP texture_00713c29
texture_007146f5:
    CALL textureStringAllocator
texture_007146fa:
    MOV ESI,EAX
texture_007146fc:
    CMP ESI,dword ptr [EBP - 0x140]
texture_00714702:
    JZ texture_00713c01
texture_00714708:
    CMP dword ptr [EBP - 0x144],0x0
texture_0071470f:
    JZ texture_00714778
texture_00714711:
    MOV EDX,dword ptr [ESI]
texture_00714713:
    MOV ECX,ESI
texture_00714715:
    PUSH dword ptr [EBP - 0x148]
texture_0071471b:
    CALL dword ptr [EDX + 0x10]
texture_0071471e:
    MOV EBX,EAX
texture_00714720:
    MOV EDX,dword ptr [ESI]
texture_00714722:
    MOV ECX,ESI
texture_00714724:
    PUSH EBX
texture_00714725:
    CALL dword ptr [EDX + 0x8]
texture_00714728:
    MOV dword ptr [EBP + -0x2c],EAX
texture_0071472b:
    TEST EBX,EBX
texture_0071472d:
    JZ texture_00713c01
texture_00714733:
    PUSH dword ptr [EBP - 0x148]
texture_00714739:
    PUSH dword ptr [EBP - 0x144]
texture_0071473f:
    PUSH EBX
texture_00714740:
    CALL textureCopyBytes
texture_00714745:
    ADD ESP,0xc
texture_00714748:
    MOV EDX,dword ptr [EBP - 0x144]
texture_0071474e:
    TEST EDX,EDX
texture_00714750:
    JZ texture_0071475e
texture_00714752:
    MOV ECX,dword ptr [EBP - 0x140]
texture_00714758:
    MOV EDI,dword ptr [ECX]
texture_0071475a:
    PUSH EDX
texture_0071475b:
    CALL dword ptr [EDI + 0x24]
texture_0071475e:
    MOV dword ptr [EBP - 0x140],ESI
texture_00714764:
    MOV EAX,dword ptr [EBP + -0x2c]
texture_00714767:
    MOV dword ptr [EBP - 0x144],EBX
texture_0071476d:
    MOV dword ptr [EBP - 0x14c],EAX
texture_00714773:
    JMP texture_00713c01
texture_00714778:
    MOV dword ptr [EBP - 0x140],ESI
texture_0071477e:
    JMP texture_00713c01
texture_00714783:
    MOV ECX,offset textureText00a04d40
texture_00714788:
    MOV EDX,0xdc
texture_0071478d:
    CALL textureDiagnosticContext
texture_00714792:
    PUSH ESI
texture_00714793:
    PUSH offset textureText00a04e18
texture_00714798:
    CALL textureDiagnosticFatal
texture_0071479d:
    ADD ESP,0x8
texture_007147a0:
    JMP texture_00714044
texture_007147a5:
    MOV ESI,offset textureText009bc520
texture_007147aa:
    JMP texture_0071401a
texture_007147af:
    MOV ECX,offset textureText00a04d40
texture_007147b4:
    MOV EDX,0x1a3
texture_007147b9:
    CALL textureDiagnosticContext
texture_007147be:
    MOV EAX,dword ptr [EBP + -0x60]
texture_007147c1:
    TEST EAX,EAX
texture_007147c3:
    JZ texture_007147de
texture_007147c5:
    CMP dword ptr [EBP + -0x64],0x0
texture_007147c9:
    JLE texture_007147de
texture_007147cb:
    PUSH EAX
texture_007147cc:
    PUSH offset textureText009fa4d0
texture_007147d1:
    CALL textureDiagnosticFatal
texture_007147d6:
    ADD ESP,0x8
texture_007147d9:
    JMP texture_007141dc
texture_007147de:
    MOV EAX,offset textureText009bc520
texture_007147e3:
    JMP texture_007147cb
texture_007147e5:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6a28]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_007147eb:
    MOV EDX,dword ptr [ECX]
texture_007147ed:
    PUSH EDI
texture_007147ee:
    CALL dword ptr [EDX + 0x24]
texture_007147f1:
    MOVZX EAX,byte ptr [EBP + 0xc]
texture_007147f5:
    TEST EAX,EAX
texture_007147f7:
    JNZ texture_00714842
texture_007147f9:
    MOV dword ptr [EBP + -0x3c],0x0
texture_00714800:
    LEA EAX,[EBP + -0x68]
texture_00714803:
    MOV dword ptr [EBP - 0x1f0],EAX
texture_00714809:
    MOV dword ptr [EBP + -0x4],0x24
texture_00714810:
    MOV dword ptr [EBP + -0x4],0x2
texture_00714817:
    MOV EAX,dword ptr [EBP + -0x60]
texture_0071481a:
    TEST EAX,EAX
texture_0071481c:
    JZ texture_00714827
texture_0071481e:
    MOV ECX,dword ptr [EBP + -0x5c]
texture_00714821:
    MOV EDX,dword ptr [ECX]
texture_00714823:
    PUSH EAX
texture_00714824:
    CALL dword ptr [EDX + 0x24]
texture_00714827:
    XOR EAX,EAX
texture_00714829:
    MOV EDI,dword ptr [EBP + -0x38]
texture_0071482c:
    MOV ESI,dword ptr [EBP + -0x34]
texture_0071482f:
    MOV EBX,dword ptr [EBP + -0x30]
texture_00714832:
    MOV ECX,dword ptr [EBP + -0xc]
texture_00714835:
    MOV dword ptr FS:[0x0],ECX
texture_0071483c:
    MOV ESP,EBP
texture_0071483e:
    POP EBP
texture_0071483f:
    RET 0x8
texture_00714842:
    MOV ECX,offset textureText00a04d40
texture_00714847:
    MOV EDX,0x1b5
texture_0071484c:
    CALL textureDiagnosticContext
texture_00714851:
    MOV EBX,dword ptr [EBP + -0x60]
texture_00714854:
    TEST EBX,EBX
texture_00714856:
    JZ texture_0071487d
texture_00714858:
    CMP dword ptr [EBP + -0x64],0x0
texture_0071485c:
    JLE texture_0071487d
texture_0071485e:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b560c]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_00714864:
    MOV EAX,dword ptr [ECX]
texture_00714866:
    CALL dword ptr [EAX + 0x10]
texture_00714869:
    PUSH EAX
texture_0071486a:
    PUSH EBX
texture_0071486b:
    PUSH offset textureText009fa314
texture_00714870:
    CALL textureDiagnosticFatal
texture_00714875:
    ADD ESP,0xc
texture_00714878:
    JMP texture_007147f9
texture_0071487d:
    MOV EBX,offset textureText009bc520
texture_00714882:
    JMP texture_0071485e
texture_00714884:
    MOVZX EAX,byte ptr [EBP + 0xc]
texture_00714888:
    TEST EAX,EAX
texture_0071488a:
    JNZ texture_007148d5
texture_0071488c:
    MOV dword ptr [EBP + -0x3c],0x0
texture_00714893:
    LEA EAX,[EBP + -0x68]
texture_00714896:
    MOV dword ptr [EBP - 0x1e8],EAX
texture_0071489c:
    MOV dword ptr [EBP + -0x4],0x23
texture_007148a3:
    MOV dword ptr [EBP + -0x4],0x2
texture_007148aa:
    MOV EAX,dword ptr [EBP + -0x60]
texture_007148ad:
    TEST EAX,EAX
texture_007148af:
    JZ texture_007148ba
texture_007148b1:
    MOV ECX,dword ptr [EBP + -0x5c]
texture_007148b4:
    MOV EDX,dword ptr [ECX]
texture_007148b6:
    PUSH EAX
texture_007148b7:
    CALL dword ptr [EDX + 0x24]
texture_007148ba:
    XOR EAX,EAX
texture_007148bc:
    MOV EDI,dword ptr [EBP + -0x38]
texture_007148bf:
    MOV ESI,dword ptr [EBP + -0x34]
texture_007148c2:
    MOV EBX,dword ptr [EBP + -0x30]
texture_007148c5:
    MOV ECX,dword ptr [EBP + -0xc]
texture_007148c8:
    MOV dword ptr FS:[0x0],ECX
texture_007148cf:
    MOV ESP,EBP
texture_007148d1:
    POP EBP
texture_007148d2:
    RET 0x8
texture_007148d5:
    MOV ECX,offset textureText00a04d40
texture_007148da:
    MOV EDX,0x1aa
texture_007148df:
    CALL textureDiagnosticContext
texture_007148e4:
    MOV EAX,dword ptr [EBP + -0x60]
texture_007148e7:
    TEST EAX,EAX
texture_007148e9:
    JZ texture_00714901
texture_007148eb:
    CMP dword ptr [EBP + -0x64],0x0
texture_007148ef:
    JLE texture_00714901
texture_007148f1:
    PUSH EAX
texture_007148f2:
    PUSH offset textureText009fa2f8
texture_007148f7:
    CALL textureDiagnosticFatal
texture_007148fc:
    ADD ESP,0x8
texture_007148ff:
    JMP texture_0071488c
texture_00714901:
    MOV EAX,offset textureText009bc520
texture_00714906:
    JMP texture_007148f1
texture_00714908:
    MOV ECX,offset textureText009bc520
texture_0071490d:
    JMP texture_00714249
texture_00714912:
    MOV ECX,offset textureText009bc520
texture_00714917:
    JMP texture_0071433a
texture_0071491c:
    MOV ECX,offset textureText009bc520
texture_00714921:
    JMP texture_00714188
texture_00714926:
    MOV EDX,offset textureText009bc520
texture_0071492b:
    JMP texture_0071413c
texture_00714930:
    MOV ECX,offset textureText009bc520
texture_00714935:
    JMP texture_0071412a
texture_0071493a:
    CALL textureStringAllocator
texture_0071493f:
    MOV EDI,EAX
texture_00714941:
    CMP EDI,dword ptr [EBP - 0x170]
texture_00714947:
    JZ texture_00714102
texture_0071494d:
    CMP dword ptr [EBP - 0x174],0x0
texture_00714954:
    JZ texture_007149b9
texture_00714956:
    MOV EDX,dword ptr [EDI]
texture_00714958:
    MOV ECX,EDI
texture_0071495a:
    PUSH dword ptr [EBP - 0x178]
texture_00714960:
    CALL dword ptr [EDX + 0x10]
texture_00714963:
    MOV ESI,EAX
texture_00714965:
    MOV EDX,dword ptr [EDI]
texture_00714967:
    MOV ECX,EDI
texture_00714969:
    PUSH ESI
texture_0071496a:
    CALL dword ptr [EDX + 0x8]
texture_0071496d:
    MOV EBX,EAX
texture_0071496f:
    TEST ESI,ESI
texture_00714971:
    JZ texture_00714102
texture_00714977:
    PUSH dword ptr [EBP - 0x178]
texture_0071497d:
    PUSH dword ptr [EBP - 0x174]
texture_00714983:
    PUSH ESI
texture_00714984:
    CALL textureCopyBytes
texture_00714989:
    ADD ESP,0xc
texture_0071498c:
    MOV EAX,dword ptr [EBP - 0x174]
texture_00714992:
    TEST EAX,EAX
texture_00714994:
    JZ texture_007149a2
texture_00714996:
    MOV ECX,dword ptr [EBP - 0x170]
texture_0071499c:
    MOV EDX,dword ptr [ECX]
texture_0071499e:
    PUSH EAX
texture_0071499f:
    CALL dword ptr [EDX + 0x24]
texture_007149a2:
    MOV dword ptr [EBP - 0x170],EDI
texture_007149a8:
    MOV dword ptr [EBP - 0x174],ESI
texture_007149ae:
    MOV dword ptr [EBP - 0x17c],EBX
texture_007149b4:
    JMP texture_00714102
texture_007149b9:
    MOV dword ptr [EBP - 0x170],EDI
texture_007149bf:
    JMP texture_00714102
texture_007149c4:
    MOV ESI,dword ptr [EBP + -0x5c]
texture_007149c7:
    XOR EAX,EAX
texture_007149c9:
    MOV EDX,dword ptr [EBP + -0x64]
texture_007149cc:
    MOV dword ptr [EBP + -0x78],ESI
texture_007149cf:
    TEST EDX,EDX
texture_007149d1:
    MOV dword ptr [EBP + -0x80],EAX
texture_007149d4:
    MOV dword ptr [EBP - 0x84],EAX
texture_007149da:
    JNZ texture_007149e9
texture_007149dc:
    XOR EBX,EBX
texture_007149de:
    XOR EAX,EAX
texture_007149e0:
    MOV dword ptr [EBP + -0x7c],0x0
texture_007149e7:
    JMP texture_00714a05
texture_007149e9:
    MOV EAX,dword ptr [ESI]
texture_007149eb:
    MOV ECX,ESI
texture_007149ed:
    PUSH EDX
texture_007149ee:
    CALL dword ptr [EAX + 0x10]
texture_007149f1:
    MOV EBX,EAX
texture_007149f3:
    MOV EDX,dword ptr [ESI]
texture_007149f5:
    MOV ECX,ESI
texture_007149f7:
    PUSH EBX
texture_007149f8:
    CALL dword ptr [EDX + 0x8]
texture_007149fb:
    MOV dword ptr [EBP + -0x7c],EBX
texture_007149fe:
    TEST EBX,EBX
texture_00714a00:
    JZ texture_00714a1b
texture_00714a02:
    MOV EDX,dword ptr [EBP + -0x64]
texture_00714a05:
    MOV dword ptr [EBP + -0x80],EDX
texture_00714a08:
    MOV dword ptr [EBP - 0x84],EAX
texture_00714a0e:
    PUSH EDX
texture_00714a0f:
    PUSH dword ptr [EBP + -0x60]
texture_00714a12:
    PUSH EBX
texture_00714a13:
    CALL textureCopyBytes
texture_00714a18:
    ADD ESP,0xc
texture_00714a1b:
    MOV dword ptr [EBP + -0x74],0x1
texture_00714a22:
    MOV dword ptr [EBP + -0x4],0x4
texture_00714a29:
    PUSH offset textureText00a022d0
texture_00714a2e:
    LEA ECX,[EBP - 0x84]
texture_00714a34:
    CALL textureAppendString
texture_00714a39:
    MOV ECX,dword ptr [EBP + -0x7c]
texture_00714a3c:
    TEST ECX,ECX
texture_00714a3e:
    JZ texture_00714d39
texture_00714a44:
    CMP dword ptr [EBP + -0x80],0x0
texture_00714a48:
    JLE texture_00714d39
texture_00714a4e:
    XOR EDX,EDX
texture_00714a50:
    CALL textureFileExists
texture_00714a55:
    TEST EAX,EAX
texture_00714a57:
    JZ texture_00714b1c
texture_00714a5d:
    MOV ECX,dword ptr [EBP + -0x7c]
texture_00714a60:
    TEST ECX,ECX
texture_00714a62:
    JZ texture_00714d1b
texture_00714a68:
    CMP dword ptr [EBP + -0x80],0x0
texture_00714a6c:
    JLE texture_00714d1b
texture_00714a72:
    MOV ESI,dword ptr [EBP + -0x18]
texture_00714a75:
    MOV EBX,dword ptr [ESI + 0x4]
texture_00714a78:
    MOVZX EDX,byte ptr [EBP + 0xc]
texture_00714a7c:
    ADD EBX,dword ptr [ESI + 0x8]
texture_00714a7f:
    MOV EAX,EBX
texture_00714a81:
    SHR EAX,0x1f
texture_00714a84:
    ADD EBX,EAX
texture_00714a86:
    SAR EBX,0x1
texture_00714a88:
    PUSH EDX
texture_00714a89:
    PUSH EBX
texture_00714a8a:
    PUSH dword ptr [ESI + 0x10]
texture_00714a8d:
    PUSH dword ptr [ESI + 0xc]
texture_00714a90:
    PUSH ECX
texture_00714a91:
    LEA ECX,[EBP - 0x23c]
texture_00714a97:
    CALL textureLoadDdsFile
texture_00714a9c:
    MOV EAX,dword ptr [EAX]
texture_00714a9e:
    LEA EDX,[EBP - 0x84]
texture_00714aa4:
    MOV dword ptr [EBP + -0x14],EAX
texture_00714aa7:
    MOV dword ptr [EBP + -0x74],0x0
texture_00714aae:
    MOV dword ptr [EBP - 0xa0],EDX
texture_00714ab4:
    MOV dword ptr [EBP + -0x4],0x5
texture_00714abb:
    MOV dword ptr [EBP + -0x4],0x4
texture_00714ac2:
    MOV EAX,dword ptr [EBP + -0x7c]
texture_00714ac5:
    TEST EAX,EAX
texture_00714ac7:
    JZ texture_00714ad2
texture_00714ac9:
    MOV ECX,dword ptr [EBP + -0x78]
texture_00714acc:
    MOV EDX,dword ptr [ECX]
texture_00714ace:
    PUSH EAX
texture_00714acf:
    CALL dword ptr [EDX + 0x24]
texture_00714ad2:
    MOV dword ptr [EBP + -0x3c],0x0
texture_00714ad9:
    LEA EAX,[EBP + -0x68]
texture_00714adc:
    MOV dword ptr [EBP - 0xa8],EAX
texture_00714ae2:
    MOV dword ptr [EBP + -0x4],0x6
texture_00714ae9:
    MOV dword ptr [EBP + -0x4],0x4
texture_00714af0:
    MOV EAX,dword ptr [EBP + -0x60]
texture_00714af3:
    TEST EAX,EAX
texture_00714af5:
    JZ texture_00714b00
texture_00714af7:
    MOV ECX,dword ptr [EBP + -0x5c]
texture_00714afa:
    MOV EDX,dword ptr [ECX]
texture_00714afc:
    PUSH EAX
texture_00714afd:
    CALL dword ptr [EDX + 0x24]
texture_00714b00:
    MOV EAX,dword ptr [EBP + -0x14]
texture_00714b03:
    MOV EDI,dword ptr [EBP + -0x38]
texture_00714b06:
    MOV ESI,dword ptr [EBP + -0x34]
texture_00714b09:
    MOV EBX,dword ptr [EBP + -0x30]
texture_00714b0c:
    MOV ECX,dword ptr [EBP + -0xc]
texture_00714b0f:
    MOV dword ptr FS:[0x0],ECX
texture_00714b16:
    MOV ESP,EBP
texture_00714b18:
    POP EBP
texture_00714b19:
    RET 0x8
texture_00714b1c:
    MOV ESI,dword ptr [EBP + -0x5c]
texture_00714b1f:
    XOR EAX,EAX
texture_00714b21:
    MOV EDX,dword ptr [EBP + -0x64]
texture_00714b24:
    MOV dword ptr [EBP - 0x8c],ESI
texture_00714b2a:
    TEST EDX,EDX
texture_00714b2c:
    MOV dword ptr [EBP - 0x94],EAX
texture_00714b32:
    MOV dword ptr [EBP - 0x98],EAX
texture_00714b38:
    JNZ texture_00714b4a
texture_00714b3a:
    XOR EBX,EBX
texture_00714b3c:
    XOR EAX,EAX
texture_00714b3e:
    MOV dword ptr [EBP - 0x90],0x0
texture_00714b48:
    JMP texture_00714b69
texture_00714b4a:
    MOV EAX,dword ptr [ESI]
texture_00714b4c:
    MOV ECX,ESI
texture_00714b4e:
    PUSH EDX
texture_00714b4f:
    CALL dword ptr [EAX + 0x10]
texture_00714b52:
    MOV EBX,EAX
texture_00714b54:
    MOV EDX,dword ptr [ESI]
texture_00714b56:
    MOV ECX,ESI
texture_00714b58:
    PUSH EBX
texture_00714b59:
    CALL dword ptr [EDX + 0x8]
texture_00714b5c:
    MOV dword ptr [EBP - 0x90],EBX
texture_00714b62:
    TEST EBX,EBX
texture_00714b64:
    JZ texture_00714b82
texture_00714b66:
    MOV EDX,dword ptr [EBP + -0x64]
texture_00714b69:
    MOV dword ptr [EBP - 0x94],EDX
texture_00714b6f:
    MOV dword ptr [EBP - 0x98],EAX
texture_00714b75:
    PUSH EDX
texture_00714b76:
    PUSH dword ptr [EBP + -0x60]
texture_00714b79:
    PUSH EBX
texture_00714b7a:
    CALL textureCopyBytes
texture_00714b7f:
    ADD ESP,0xc
texture_00714b82:
    MOV dword ptr [EBP - 0x9c],0x1
texture_00714b8c:
    MOV dword ptr [EBP + -0x4],0x7
texture_00714b93:
    PUSH offset textureText00a022d8
texture_00714b98:
    LEA ECX,[EBP - 0x98]
texture_00714b9e:
    CALL textureAppendString
texture_00714ba3:
    MOV ECX,dword ptr [EBP - 0x90]
texture_00714ba9:
    TEST ECX,ECX
texture_00714bab:
    JZ texture_00714d2f
texture_00714bb1:
    CMP dword ptr [EBP - 0x94],0x0
texture_00714bb8:
    JLE texture_00714d2f
texture_00714bbe:
    XOR EDX,EDX
texture_00714bc0:
    CALL textureFileExists
texture_00714bc5:
    TEST EAX,EAX
texture_00714bc7:
    JNZ texture_00714c2c
texture_00714bc9:
    LEA EAX,[EBP - 0x98]
texture_00714bcf:
    MOV dword ptr [EBP - 0xc0],EAX
texture_00714bd5:
    MOV dword ptr [EBP + -0x4],0xb
texture_00714bdc:
    MOV dword ptr [EBP + -0x4],0x4
texture_00714be3:
    MOV EAX,dword ptr [EBP - 0x90]
texture_00714be9:
    TEST EAX,EAX
texture_00714beb:
    JZ texture_00714bf9
texture_00714bed:
    MOV ECX,dword ptr [EBP - 0x8c]
texture_00714bf3:
    MOV EDX,dword ptr [ECX]
texture_00714bf5:
    PUSH EAX
texture_00714bf6:
    CALL dword ptr [EDX + 0x24]
texture_00714bf9:
    LEA EAX,[EBP - 0x84]
texture_00714bff:
    MOV dword ptr [EBP - 0xc8],EAX
texture_00714c05:
    MOV dword ptr [EBP + -0x4],0xc
texture_00714c0c:
    MOV dword ptr [EBP + -0x4],0x2
texture_00714c13:
    MOV EAX,dword ptr [EBP + -0x7c]
texture_00714c16:
    TEST EAX,EAX
texture_00714c18:
    JZ texture_007141c7
texture_00714c1e:
    MOV ECX,dword ptr [EBP + -0x78]
texture_00714c21:
    MOV EDX,dword ptr [ECX]
texture_00714c23:
    PUSH EAX
texture_00714c24:
    CALL dword ptr [EDX + 0x24]
texture_00714c27:
    JMP texture_007141c7
texture_00714c2c:
    MOV ECX,dword ptr [EBP - 0x90]
texture_00714c32:
    TEST ECX,ECX
texture_00714c34:
    JZ texture_00714d25
texture_00714c3a:
    CMP dword ptr [EBP - 0x94],0x0
texture_00714c41:
    JLE texture_00714d25
texture_00714c47:
    MOVZX EAX,byte ptr [EBP + 0xc]
texture_00714c4b:
    MOV EDX,dword ptr [EBP + -0x18]
texture_00714c4e:
    PUSH EAX
texture_00714c4f:
    PUSH dword ptr [EDX + 0x10]
texture_00714c52:
    PUSH dword ptr [EDX + 0xc]
texture_00714c55:
    PUSH ECX
texture_00714c56:
    LEA ECX,[EBP - 0x2a4]
texture_00714c5c:
    CALL textureLoadDtxFile
texture_00714c61:
    MOV EAX,dword ptr [EAX]
texture_00714c63:
    LEA EDX,[EBP - 0x98]
texture_00714c69:
    MOV dword ptr [EBP + -0x20],EAX
texture_00714c6c:
    MOV dword ptr [EBP - 0x9c],0x0
texture_00714c76:
    MOV dword ptr [EBP - 0x1b8],EDX
texture_00714c7c:
    MOV dword ptr [EBP + -0x4],0x8
texture_00714c83:
    MOV dword ptr [EBP + -0x4],0x7
texture_00714c8a:
    MOV EAX,dword ptr [EBP - 0x90]
texture_00714c90:
    TEST EAX,EAX
texture_00714c92:
    JZ texture_00714ca0
texture_00714c94:
    MOV ECX,dword ptr [EBP - 0x8c]
texture_00714c9a:
    MOV EDX,dword ptr [ECX]
texture_00714c9c:
    PUSH EAX
texture_00714c9d:
    CALL dword ptr [EDX + 0x24]
texture_00714ca0:
    MOV dword ptr [EBP + -0x74],0x0
texture_00714ca7:
    LEA EAX,[EBP - 0x84]
texture_00714cad:
    MOV dword ptr [EBP - 0x1c0],EAX
texture_00714cb3:
    MOV dword ptr [EBP + -0x4],0x9
texture_00714cba:
    MOV dword ptr [EBP + -0x4],0x7
texture_00714cc1:
    MOV EAX,dword ptr [EBP + -0x7c]
texture_00714cc4:
    TEST EAX,EAX
texture_00714cc6:
    JZ texture_00714cd1
texture_00714cc8:
    MOV ECX,dword ptr [EBP + -0x78]
texture_00714ccb:
    MOV EDX,dword ptr [ECX]
texture_00714ccd:
    PUSH EAX
texture_00714cce:
    CALL dword ptr [EDX + 0x24]
texture_00714cd1:
    MOV dword ptr [EBP + -0x3c],0x0
texture_00714cd8:
    LEA EAX,[EBP + -0x68]
texture_00714cdb:
    MOV dword ptr [EBP - 0x1c8],EAX
texture_00714ce1:
    MOV dword ptr [EBP + -0x4],0xa
texture_00714ce8:
    MOV dword ptr [EBP + -0x4],0x7
texture_00714cef:
    MOV EAX,dword ptr [EBP + -0x60]
texture_00714cf2:
    TEST EAX,EAX
texture_00714cf4:
    JZ texture_00714cff
texture_00714cf6:
    MOV ECX,dword ptr [EBP + -0x5c]
texture_00714cf9:
    MOV EDX,dword ptr [ECX]
texture_00714cfb:
    PUSH EAX
texture_00714cfc:
    CALL dword ptr [EDX + 0x24]
texture_00714cff:
    MOV EAX,dword ptr [EBP + -0x20]
texture_00714d02:
    MOV EDI,dword ptr [EBP + -0x38]
texture_00714d05:
    MOV ESI,dword ptr [EBP + -0x34]
texture_00714d08:
    MOV EBX,dword ptr [EBP + -0x30]
texture_00714d0b:
    MOV ECX,dword ptr [EBP + -0xc]
texture_00714d0e:
    MOV dword ptr FS:[0x0],ECX
texture_00714d15:
    MOV ESP,EBP
texture_00714d17:
    POP EBP
texture_00714d18:
    RET 0x8
texture_00714d1b:
    MOV ECX,offset textureText009bc520
texture_00714d20:
    JMP texture_00714a72
texture_00714d25:
    MOV ECX,offset textureText009bc520
texture_00714d2a:
    JMP texture_00714c47
texture_00714d2f:
    MOV ECX,offset textureText009bc520
texture_00714d34:
    JMP texture_00714bbe
texture_00714d39:
    MOV ECX,offset textureText009bc520
texture_00714d3e:
    JMP texture_00714a4e
texture_00714d43:
    MOV ECX,offset textureText009bc520
texture_00714d48:
    JMP texture_0071393f
