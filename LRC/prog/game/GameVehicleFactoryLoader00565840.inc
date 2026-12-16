//Full native 00565840; source only from output/garage_vehicle_constructor_dependencies.
loader_00565840:
    PUSH EBP
loader_00565841:
    MOV EBP,ESP
loader_00565843:
    PUSH -0x1
loader_00565845:
    PUSH offset lrcVehicleLoaderHandler00565840
loader_0056584a:
    MOV EAX,FS:[0x0]
loader_00565850:
    PUSH EAX
loader_00565851:
    MOV dword ptr FS:[0x0],ESP
loader_00565858:
    SUB ESP,0x118
loader_0056585e:
    MOV dword ptr [EBP + -0x10],ESP
loader_00565861:
    MOV dword ptr [EBP + -0x58],EDI
loader_00565864:
    MOV dword ptr [EBP + -0x54],ESI
loader_00565867:
    MOV dword ptr [EBP + -0x50],EBX
loader_0056586a:
    MOV dword ptr [EBP + -0x30],ECX
loader_0056586d:
    CALL loaderDefaultAllocator
loader_00565872:
    MOV EDX,0x0
loader_00565877:
    MOV dword ptr [EBP - 0x11c],EDX
loader_0056587d:
    MOV dword ptr [EBP - 0x120],EDX
loader_00565883:
    MOV dword ptr [EBP - 0x124],EDX
loader_00565889:
    MOV dword ptr [EBP - 0x118],EAX
loader_0056588f:
    MOV dword ptr [EBP + -0x4],0x0
loader_00565896:
    MOV EDX,dword ptr [EBP + -0x30]
loader_00565899:
    LEA EAX,[EDX + 0x1bc]
loader_0056589f:
    MOV ESI,dword ptr [EDX + 0x1c0]
loader_005658a5:
    MOV dword ptr [EBP + -0x4c],EAX
loader_005658a8:
    CMP ESI,dword ptr [EBP - 0x124]
loader_005658ae:
    JG loader_005658b8
loader_005658b0:
    MOV dword ptr [EBP - 0x120],ESI
loader_005658b6:
    JMP loader_005658fa
loader_005658b8:
    MOV ECX,dword ptr [EBP - 0x118]
loader_005658be:
    LEA EAX,[ESI + ESI*0x1]
loader_005658c1:
    ADD EAX,EAX
loader_005658c3:
    MOV dword ptr [EBP + -0x48],ECX
loader_005658c6:
    MOV EDX,dword ptr [ECX]
loader_005658c8:
    PUSH EAX
loader_005658c9:
    PUSH dword ptr [EBP - 0x11c]
loader_005658cf:
    CALL dword ptr [EDX + 0x20]
loader_005658d2:
    MOV EBX,EAX
loader_005658d4:
    MOV ECX,dword ptr [EBP + -0x48]
loader_005658d7:
    MOV EDX,dword ptr [ECX]
loader_005658d9:
    PUSH EBX
loader_005658da:
    CALL dword ptr [EDX + 0x8]
loader_005658dd:
    TEST EBX,EBX
loader_005658df:
    JZ loader_005663ad
loader_005658e5:
    MOV dword ptr [EBP - 0x120],ESI
loader_005658eb:
    SHR EAX,0x2
loader_005658ee:
    MOV dword ptr [EBP - 0x124],EAX
loader_005658f4:
    MOV dword ptr [EBP - 0x11c],EBX
loader_005658fa:
    XOR EDX,EDX
loader_005658fc:
    TEST ESI,ESI
loader_005658fe:
    JLE loader_00565916
loader_00565900:
    MOV EAX,dword ptr [EBP - 0x11c]
loader_00565906:
    MOV dword ptr [EAX + EDX*0x4],0x0
loader_0056590d:
    INC EDX
loader_0056590e:
    CMP EDX,dword ptr [EBP - 0x120]
loader_00565914:
    JL loader_00565900
loader_00565916:
    PUSH offset loaderText009c9ca4
loader_0056591b:
    MOV ECX,dword ptr [EBP + 0xc]
loader_0056591e:
    CALL loaderFindName
loader_00565923:
    MOV dword ptr [EBP + -0x38],EAX
loader_00565926:
    XOR EAX,EAX
loader_00565928:
    MOV ECX,dword ptr [EBP + -0x30]
loader_0056592b:
    LEA EDX,[ECX + 0x1c4]
loader_00565931:
    MOV dword ptr [EBP + -0x1c],EAX
loader_00565934:
    LEA EBX,[ECX + 0x1c0]
loader_0056593a:
    MOV dword ptr [EBP + -0x48],EDX
loader_0056593d:
    MOV dword ptr [EBP + -0x44],EBX
loader_00565940:
    MOV EAX,dword ptr [EBP + -0x1c]
loader_00565943:
    MOV ECX,dword ptr [EBP + 0xc]
loader_00565946:
    PUSH EAX
loader_00565947:
    CALL loaderGetBlock
loader_0056594c:
    MOV dword ptr [EBP + -0x18],EAX
loader_0056594f:
    TEST EAX,EAX
loader_00565951:
    JZ loader_00566257
loader_00565957:
    MOV EAX,dword ptr [EBP + -0x38]
loader_0056595a:
    MOV EDX,dword ptr [EBP + -0x18]
loader_0056595d:
    PUSH ECX
    PUSH EDX
    PUSH EAX
    MOV ECX,EDX
    CALL loaderBlockNameId
    CMP dword ptr [ESP],EAX
    POP EAX
    POP EDX
    POP ECX
loader_00565960:
    JZ loader_00565967
loader_00565962:
    INC dword ptr [EBP + -0x1c]
loader_00565965:
    JMP loader_00565940
loader_00565967:
    PUSH offset loaderText009bc520
loader_0056596c:
    MOV ECX,EDX
loader_0056596e:
    PUSH offset loaderText009bd4a4
loader_00565973:
    CALL loaderBlockString
loader_00565978:
    MOV dword ptr [EBP + -0x28],EAX
loader_0056597b:
    LEA EAX,[EBP - 0xa0]
loader_00565981:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009b6a34]
    MOV ECX,dword ptr [EAX]
    POP EAX
loader_00565987:
    MOV EDX,0x0
loader_0056598c:
    MOV dword ptr [EBP - 0xfc],EAX
loader_00565992:
    MOV dword ptr [EBP - 0x98],EDX
loader_00565998:
    MOV dword ptr [EBP - 0x9c],EDX
loader_0056599e:
    MOV dword ptr [EBP - 0xa0],EDX
loader_005659a4:
    MOV dword ptr [EBP - 0x94],ECX
loader_005659aa:
    MOV dword ptr [EBP + -0x4],0x1
loader_005659b1:
    MOV EAX,dword ptr [EBP + -0x28]
loader_005659b4:
    TEST EAX,EAX
loader_005659b6:
    JZ loader_00565a34
loader_005659bc:
    MOV EDI,EAX
loader_005659be:
    XOR EAX,EAX
loader_005659c0:
    MOV DH,byte ptr [EDI]
loader_005659c2:
    MOV ECX,EDI
loader_005659c4:
    TEST DH,DH
loader_005659c6:
    JZ loader_005659d0
loader_005659c8:
    INC ECX
loader_005659c9:
    INC EAX
loader_005659ca:
    MOV DL,byte ptr [ECX]
loader_005659cc:
    TEST DL,DL
loader_005659ce:
    JNZ loader_005659c8
loader_005659d0:
    MOV ESI,EAX
loader_005659d2:
    INC ESI
loader_005659d3:
    CMP ESI,dword ptr [EBP - 0xa0]
loader_005659d9:
    JG loader_005659e9
loader_005659db:
    MOV dword ptr [EBP - 0x9c],ESI
loader_005659e1:
    MOV EBX,dword ptr [EBP - 0x98]
loader_005659e7:
    JMP loader_00565a26
loader_005659e9:
    MOV ECX,dword ptr [EBP - 0x94]
loader_005659ef:
    MOV EDX,dword ptr [ECX]
loader_005659f1:
    MOV dword ptr [EBP + -0x34],ECX
loader_005659f4:
    PUSH ESI
loader_005659f5:
    PUSH dword ptr [EBP - 0x98]
loader_005659fb:
    CALL dword ptr [EDX + 0x20]
loader_005659fe:
    MOV EBX,EAX
loader_00565a00:
    MOV ECX,dword ptr [EBP + -0x34]
loader_00565a03:
    MOV EDX,dword ptr [ECX]
loader_00565a05:
    PUSH EBX
loader_00565a06:
    CALL dword ptr [EDX + 0x8]
loader_00565a09:
    TEST EBX,EBX
loader_00565a0b:
    JZ loader_00565a34
loader_00565a11:
    MOV dword ptr [EBP - 0x9c],ESI
loader_00565a17:
    SHR EAX,0x0
loader_00565a1a:
    MOV dword ptr [EBP - 0xa0],EAX
loader_00565a20:
    MOV dword ptr [EBP - 0x98],EBX
loader_00565a26:
    PUSH ESI
loader_00565a27:
    MOV EDX,dword ptr [EBP + -0x28]
loader_00565a2a:
    PUSH EDX
loader_00565a2b:
    PUSH EBX
loader_00565a2c:
    CALL loaderCopyBytes
loader_00565a31:
    ADD ESP,0xc
loader_00565a34:
    MOV dword ptr [EBP + -0x4],0x2
loader_00565a3b:
    XOR EAX,EAX
loader_00565a3d:
    MOV dword ptr [EBP + -0x14],EAX
loader_00565a40:
    MOV EAX,dword ptr [EBP + -0x14]
loader_00565a43:
    MOV ECX,dword ptr [EBP + -0x18]
loader_00565a46:
    PUSH EAX
loader_00565a47:
    CALL loaderGetBlock
loader_00565a4c:
    MOV dword ptr [EBP + -0x2c],EAX
loader_00565a4f:
    TEST EAX,EAX
loader_00565a51:
    JZ loader_0056620b
loader_00565a57:
    MOV ECX,EAX
loader_00565a59:
loader_00565a5c:
    CALL loaderBlockName
loader_00565a61:
    MOV dword ptr [EBP + -0x28],EAX
loader_00565a64:
    LEA EAX,[EBP + -0x6c]
loader_00565a67:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009b6a34]
    MOV ECX,dword ptr [EAX]
    POP EAX
loader_00565a6d:
    MOV EDX,0x0
loader_00565a72:
    MOV dword ptr [EBP + -0x74],EAX
loader_00565a75:
    MOV dword ptr [EBP + -0x64],EDX
loader_00565a78:
    MOV dword ptr [EBP + -0x68],EDX
loader_00565a7b:
    MOV dword ptr [EBP + -0x6c],EDX
loader_00565a7e:
    MOV dword ptr [EBP + -0x60],ECX
loader_00565a81:
    MOV dword ptr [EBP + -0x4],0x3
loader_00565a88:
    MOV EAX,dword ptr [EBP + -0x28]
loader_00565a8b:
    TEST EAX,EAX
loader_00565a8d:
    JZ loader_00565af3
loader_00565a93:
    MOV EDI,EAX
loader_00565a95:
    XOR EAX,EAX
loader_00565a97:
    MOV DH,byte ptr [EDI]
loader_00565a99:
    MOV ECX,EDI
loader_00565a9b:
    TEST DH,DH
loader_00565a9d:
    JZ loader_00565aa7
loader_00565a9f:
    INC ECX
loader_00565aa0:
    INC EAX
loader_00565aa1:
    MOV DL,byte ptr [ECX]
loader_00565aa3:
    TEST DL,DL
loader_00565aa5:
    JNZ loader_00565a9f
loader_00565aa7:
    MOV ESI,EAX
loader_00565aa9:
    INC ESI
loader_00565aaa:
    CMP ESI,dword ptr [EBP + -0x6c]
loader_00565aad:
    JG loader_00565ab7
loader_00565aaf:
    MOV dword ptr [EBP + -0x68],ESI
loader_00565ab2:
    MOV EBX,dword ptr [EBP + -0x64]
loader_00565ab5:
    JMP loader_00565ae5
loader_00565ab7:
    MOV ECX,dword ptr [EBP + -0x60]
loader_00565aba:
    MOV EDX,dword ptr [ECX]
loader_00565abc:
    MOV dword ptr [EBP + -0x20],ECX
loader_00565abf:
    PUSH ESI
loader_00565ac0:
    PUSH dword ptr [EBP + -0x64]
loader_00565ac3:
    CALL dword ptr [EDX + 0x20]
loader_00565ac6:
    MOV EBX,EAX
loader_00565ac8:
    MOV ECX,dword ptr [EBP + -0x20]
loader_00565acb:
    MOV EDX,dword ptr [ECX]
loader_00565acd:
    PUSH EBX
loader_00565ace:
    CALL dword ptr [EDX + 0x8]
loader_00565ad1:
    TEST EBX,EBX
loader_00565ad3:
    JZ loader_00565af3
loader_00565ad9:
    MOV dword ptr [EBP + -0x68],ESI
loader_00565adc:
    SHR EAX,0x0
loader_00565adf:
    MOV dword ptr [EBP + -0x6c],EAX
loader_00565ae2:
    MOV dword ptr [EBP + -0x64],EBX
loader_00565ae5:
    PUSH ESI
loader_00565ae6:
    MOV EDX,dword ptr [EBP + -0x28]
loader_00565ae9:
    PUSH EDX
loader_00565aea:
    PUSH EBX
loader_00565aeb:
    CALL loaderCopyBytes
loader_00565af0:
    ADD ESP,0xc
loader_00565af3:
    MOV dword ptr [EBP + -0x4],0x4
loader_00565afa:
    MOV ECX,dword ptr [EBP + -0x64]
loader_00565afd:
    TEST ECX,ECX
loader_00565aff:
    JZ loader_00566201
loader_00565b05:
    CMP dword ptr [EBP + -0x68],0x0
loader_00565b09:
    JLE loader_00566201
loader_00565b0f:
    MOV EDI,ECX
loader_00565b11:
    MOV ESI,offset loaderText009dd1cc
loader_00565b16:
    MOV DL,byte ptr [EDI]
loader_00565b18:
    CMP DL,byte ptr [ESI]
loader_00565b1a:
    JNZ loader_00565b36
loader_00565b1c:
    OR DL,DL
loader_00565b1e:
    JZ loader_00565b32
loader_00565b20:
    MOV DL,byte ptr [EDI + 0x1]
loader_00565b23:
    CMP DL,byte ptr [ESI + 0x1]
loader_00565b26:
    JNZ loader_00565b36
loader_00565b28:
    ADD EDI,0x2
loader_00565b2b:
    ADD ESI,0x2
loader_00565b2e:
    OR DL,DL
loader_00565b30:
    JNZ loader_00565b16
loader_00565b32:
    XOR EAX,EAX
loader_00565b34:
    JMP loader_00565b3b
loader_00565b36:
    SBB EAX,EAX
loader_00565b38:
    OR EAX,0x1
loader_00565b3b:
    TEST EAX,EAX
loader_00565b3d:
    JZ loader_00566126
loader_00565b43:
    TEST ECX,ECX
loader_00565b45:
    JZ loader_005661f7
loader_00565b4b:
    CMP dword ptr [EBP + -0x68],0x0
loader_00565b4f:
    JLE loader_005661f7
loader_00565b55:
    MOV EDI,ECX
loader_00565b57:
    MOV ESI,offset loaderText009dd1f8
loader_00565b5c:
    MOV DL,byte ptr [EDI]
loader_00565b5e:
    CMP DL,byte ptr [ESI]
loader_00565b60:
    JNZ loader_00565b7c
loader_00565b62:
    OR DL,DL
loader_00565b64:
    JZ loader_00565b78
loader_00565b66:
    MOV DL,byte ptr [EDI + 0x1]
loader_00565b69:
    CMP DL,byte ptr [ESI + 0x1]
loader_00565b6c:
    JNZ loader_00565b7c
loader_00565b6e:
    ADD EDI,0x2
loader_00565b71:
    ADD ESI,0x2
loader_00565b74:
    OR DL,DL
loader_00565b76:
    JNZ loader_00565b5c
loader_00565b78:
    XOR EAX,EAX
loader_00565b7a:
    JMP loader_00565b81
loader_00565b7c:
    SBB EAX,EAX
loader_00565b7e:
    OR EAX,0x1
loader_00565b81:
    TEST EAX,EAX
loader_00565b83:
    JZ loader_00566126
loader_00565b89:
    TEST ECX,ECX
loader_00565b8b:
    JZ loader_005661ed
loader_00565b91:
    CMP dword ptr [EBP + -0x68],0x0
loader_00565b95:
    JLE loader_005661ed
loader_00565b9b:
    MOV EDI,ECX
loader_00565b9d:
    MOV ESI,offset loaderText009dd1f0
loader_00565ba2:
    MOV DL,byte ptr [EDI]
loader_00565ba4:
    CMP DL,byte ptr [ESI]
loader_00565ba6:
    JNZ loader_00565bc2
loader_00565ba8:
    OR DL,DL
loader_00565baa:
    JZ loader_00565bbe
loader_00565bac:
    MOV DL,byte ptr [EDI + 0x1]
loader_00565baf:
    CMP DL,byte ptr [ESI + 0x1]
loader_00565bb2:
    JNZ loader_00565bc2
loader_00565bb4:
    ADD EDI,0x2
loader_00565bb7:
    ADD ESI,0x2
loader_00565bba:
    OR DL,DL
loader_00565bbc:
    JNZ loader_00565ba2
loader_00565bbe:
    XOR EAX,EAX
loader_00565bc0:
    JMP loader_00565bc7
loader_00565bc2:
    SBB EAX,EAX
loader_00565bc4:
    OR EAX,0x1
loader_00565bc7:
    TEST EAX,EAX
loader_00565bc9:
    JZ loader_00566126
loader_00565bcf:
    LEA EDX,[EBP - 0x88]
loader_00565bd5:
    LEA EAX,[EBP - 0xa0]
loader_00565bdb:
    LEA ECX,[EBP + -0x6c]
loader_00565bde:
    PUSH EAX
loader_00565bdf:
    PUSH EDX
loader_00565be0:
    CALL loaderConcatString
loader_00565be5:
    MOV dword ptr [EBP + -0x4],0x5
loader_00565bec:
    PUSH 0x0
loader_00565bee:
    MOV ECX,dword ptr [EBP + -0x2c]
loader_00565bf1:
    PUSH offset loaderText009c7fd0
loader_00565bf6:
    CALL loaderBlockReal
loader_00565bfb:
    FSTP dword ptr [EBP + -0x24]
loader_00565bfe:
    XOR EAX,EAX
loader_00565c00:
    LEA EBX,[EBP - 0xd8]
loader_00565c06:
    LEA EDX,[EBP - 0xcc]
loader_00565c0c:
    MOV dword ptr [EBP - 0xcc],EAX
loader_00565c12:
    MOV ECX,dword ptr [EBP + -0x2c]
loader_00565c15:
    MOV dword ptr [EBP - 0xc8],EAX
loader_00565c1b:
    MOV dword ptr [EBP - 0xc4],EAX
loader_00565c21:
    PUSH EDX
loader_00565c22:
    PUSH offset loaderText009cdc48
loader_00565c27:
    PUSH EBX
loader_00565c28:
    CALL loaderBlockPoint3
loader_00565c2d:
    FLD dword ptr [EBP - 0xd8]
loader_00565c33:
    MOV EAX,dword ptr [EBP + -0x30]
loader_00565c36:
    MOV EDX,0xffffffff
loader_00565c3b:
    FSUB dword ptr [EAX + 0xa40]
loader_00565c41:
    MOV EBX,dword ptr [EBP + -0x80]
loader_00565c44:
    TEST EBX,EBX
loader_00565c46:
    FLD dword ptr [EBP - 0xd4]
loader_00565c4c:
    FSUB dword ptr [EAX + 0xa44]
loader_00565c52:
    FLD dword ptr [EBP - 0xd0]
loader_00565c58:
    FSUB dword ptr [EAX + 0xa48]
loader_00565c5e:
    FXCH ST(2)
loader_00565c60:
    FSTP dword ptr [EBP - 0xf4]
loader_00565c66:
    FSTP dword ptr [EBP - 0xf0]
loader_00565c6c:
    FSTP dword ptr [EBP - 0xec]
loader_00565c72:
    MOV dword ptr [EBP + -0x20],EDX
loader_00565c75:
    JZ loader_005661e3
loader_00565c7b:
    CMP dword ptr [EBP - 0x84],0x0
loader_00565c82:
    JLE loader_005661e3
loader_00565c88:
    MOV EDI,EBX
loader_00565c8a:
    MOV ESI,offset loaderText009bc520
loader_00565c8f:
    MOV DL,byte ptr [EDI]
loader_00565c91:
    CMP DL,byte ptr [ESI]
loader_00565c93:
    JNZ loader_00565caf
loader_00565c95:
    OR DL,DL
loader_00565c97:
    JZ loader_00565cab
loader_00565c99:
    MOV DL,byte ptr [EDI + 0x1]
loader_00565c9c:
    CMP DL,byte ptr [ESI + 0x1]
loader_00565c9f:
    JNZ loader_00565caf
loader_00565ca1:
    ADD EDI,0x2
loader_00565ca4:
    ADD ESI,0x2
loader_00565ca7:
    OR DL,DL
loader_00565ca9:
    JNZ loader_00565c8f
loader_00565cab:
    XOR EAX,EAX
loader_00565cad:
    JMP loader_00565cb4
loader_00565caf:
    SBB EAX,EAX
loader_00565cb1:
    OR EAX,0x1
loader_00565cb4:
    TEST EAX,EAX
loader_00565cb6:
    JZ loader_00565d4a
loader_00565cbc:
    XOR ECX,ECX
loader_00565cbe:
    MOV EAX,dword ptr [EBP + -0x30]
loader_00565cc1:
    MOV EDX,dword ptr [EAX + 0x1c0]
loader_00565cc7:
    MOV dword ptr [EBP + -0x28],EDX
loader_00565cca:
    TEST EDX,EDX
loader_00565ccc:
    JLE loader_00565d4a
loader_00565cce:
    MOV EAX,dword ptr [EBP - 0x84]
loader_00565cd4:
    MOV EDX,dword ptr [EBP + -0x30]
loader_00565cd7:
    MOV ESI,dword ptr [EDX + 0x1c4]
loader_00565cdd:
    MOV dword ptr [EBP + -0x34],EAX
loader_00565ce0:
    MOV dword ptr [EBP + -0x2c],ESI
loader_00565ce3:
    LEA ESI,[ECX + ECX*0x1]
loader_00565ce6:
    ADD ESI,ESI
loader_00565ce8:
    ADD ESI,ESI
loader_00565cea:
    ADD ESI,ESI
loader_00565cec:
    ADD ESI,ESI
loader_00565cee:
    ADD ESI,ESI
loader_00565cf0:
    ADD ESI,dword ptr [EBP + -0x2c]
loader_00565cf3:
    TEST EBX,EBX
loader_00565cf5:
    JZ loader_00566152
loader_00565cfb:
    MOV EAX,dword ptr [EBP + -0x34]
loader_00565cfe:
    TEST EAX,EAX
loader_00565d00:
    JLE loader_00566152
loader_00565d06:
    MOV EDI,EBX
loader_00565d08:
    MOV DL,byte ptr [EDI]
loader_00565d0a:
    CMP DL,byte ptr [ESI]
loader_00565d0c:
    JNZ loader_00565d28
loader_00565d0e:
    OR DL,DL
loader_00565d10:
    JZ loader_00565d24
loader_00565d12:
    MOV DL,byte ptr [EDI + 0x1]
loader_00565d15:
    CMP DL,byte ptr [ESI + 0x1]
loader_00565d18:
    JNZ loader_00565d28
loader_00565d1a:
    ADD EDI,0x2
loader_00565d1d:
    ADD ESI,0x2
loader_00565d20:
    OR DL,DL
loader_00565d22:
    JNZ loader_00565d08
loader_00565d24:
    XOR EAX,EAX
loader_00565d26:
    JMP loader_00565d2d
loader_00565d28:
    SBB EAX,EAX
loader_00565d2a:
    OR EAX,0x1
loader_00565d2d:
    TEST EAX,EAX
loader_00565d2f:
    JZ loader_00565d3b
loader_00565d31:
    INC ECX
loader_00565d32:
    MOV EAX,dword ptr [EBP + -0x28]
loader_00565d35:
    CMP ECX,EAX
loader_00565d37:
    JL loader_00565ce3
loader_00565d39:
    JMP loader_00565d3e
loader_00565d3b:
    MOV dword ptr [EBP + -0x20],ECX
loader_00565d3e:
    MOV EAX,dword ptr [EBP + -0x20]
loader_00565d41:
    CMP EAX,-0x1
loader_00565d44:
    JNZ loader_00565df8
loader_00565d4a:
    FLD dword ptr [EBP + -0x24]
loader_00565d4d:
    FCOMP dword ptr [loaderConstant008fca3c]
loader_00565d53:
    FNSTSW AX
loader_00565d55:
    SAHF
loader_00565d56:
    JZ loader_005661d6
loader_00565d5c:
    MOV EAX,dword ptr [EBP + -0x30]
loader_00565d5f:
    MOV EBX,dword ptr [EAX + 0x1c0]
loader_00565d65:
    MOV EAX,dword ptr [EAX + 0x1bc]
loader_00565d6b:
    MOV dword ptr [EBP + -0x20],EBX
loader_00565d6e:
    LEA EBX,[EBX + 0x1]
loader_00565d71:
    CMP EBX,EAX
loader_00565d73:
    JG loader_00565d80
loader_00565d75:
    MOV EAX,dword ptr [EBP + -0x30]
loader_00565d78:
    MOV dword ptr [EAX + 0x1c0],EBX
loader_00565d7e:
    JMP loader_00565df8
loader_00565d80:
    JLE loader_00565d9d
loader_00565d82:
    ADD EBX,0x7
loader_00565d85:
    MOV EAX,0x80000001
loader_00565d8a:
    IMUL EBX
loader_00565d8c:
    ADD EDX,EBX
loader_00565d8e:
    SAR EDX,0x2
loader_00565d91:
    SAR EBX,0x1f
loader_00565d94:
    SUB EDX,EBX
loader_00565d96:
    ADD EDX,EDX
loader_00565d98:
    ADD EDX,EDX
loader_00565d9a:
    LEA EBX,[EDX + EDX*0x1]
loader_00565d9d:
    MOV EAX,dword ptr [EBP + -0x30]
loader_00565da0:
    MOV ECX,dword ptr [EAX + 0x1c8]
loader_00565da6:
    ADD EBX,EBX
loader_00565da8:
    MOV dword ptr [EBP + -0x3c],ECX
loader_00565dab:
    ADD EBX,EBX
loader_00565dad:
    ADD EBX,EBX
loader_00565daf:
    ADD EBX,EBX
loader_00565db1:
    ADD EBX,EBX
loader_00565db3:
    ADD EBX,EBX
loader_00565db5:
    MOV EDX,dword ptr [ECX]
loader_00565db7:
    PUSH EBX
loader_00565db8:
    PUSH dword ptr [EAX + 0x1c4]
loader_00565dbe:
    CALL dword ptr [EDX + 0x20]
loader_00565dc1:
    MOV EBX,EAX
loader_00565dc3:
    MOV ECX,dword ptr [EBP + -0x3c]
loader_00565dc6:
    MOV EDX,dword ptr [ECX]
loader_00565dc8:
    PUSH EBX
loader_00565dc9:
    CALL dword ptr [EDX + 0x8]
loader_00565dcc:
    TEST EBX,EBX
loader_00565dce:
    JZ loader_005661a8
loader_00565dd4:
    SHR EAX,0x6
loader_00565dd7:
    MOV EDX,dword ptr [EBP + -0x30]
loader_00565dda:
    MOV dword ptr [EDX + 0x1bc],EAX
loader_00565de0:
    MOV EAX,dword ptr [EDX + 0x1c0]
loader_00565de6:
    MOV dword ptr [EDX + 0x1c4],EBX
loader_00565dec:
    LEA EBX,[EAX + 0x1]
loader_00565def:
    MOV dword ptr [EBP + -0x20],EAX
loader_00565df2:
    MOV dword ptr [EDX + 0x1c0],EBX
loader_00565df8:
    ADD ESP,-0xc
loader_00565dfb:
    MOV EAX,dword ptr [EBP + -0x20]
loader_00565dfe:
    LEA EDX,[EBP - 0xf4]
loader_00565e04:
    MOV dword ptr [ESP],EAX
loader_00565e07:
    MOV ECX,dword ptr [EBP + -0x30]
loader_00565e0a:
    FLD dword ptr [EBP + -0x24]
loader_00565e0d:
    FSTP dword ptr [ESP + 0x4]
loader_00565e11:
    MOV dword ptr [ESP + 0x8],EDX
loader_00565e15:
    CALL SetPhysicalBodyData
loader_00565e1a:
    MOV EAX,dword ptr [EBP + -0x20]
loader_00565e1d:
    LEA ESI,[EAX + EAX*0x1]
loader_00565e20:
    ADD ESI,ESI
loader_00565e22:
    ADD ESI,ESI
loader_00565e24:
    ADD ESI,ESI
loader_00565e26:
    ADD ESI,ESI
loader_00565e28:
    ADD ESI,ESI
loader_00565e2a:
    MOV EDX,dword ptr [EBP + -0x30]
loader_00565e2d:
    MOV EDI,dword ptr [EBP + -0x80]
loader_00565e30:
    ADD ESI,dword ptr [EDX + 0x1c4]
loader_00565e36:
    TEST EDI,EDI
loader_00565e38:
    JZ loader_0056619e
loader_00565e3e:
    CMP dword ptr [EBP - 0x84],0x0
loader_00565e45:
    JLE loader_0056619e
loader_00565e4b:
    MOV DL,byte ptr [EDI]
loader_00565e4d:
    INC EDI
loader_00565e4e:
    MOV byte ptr [ESI],DL
loader_00565e50:
    INC ESI
loader_00565e51:
    TEST DL,DL
loader_00565e53:
    JNZ loader_00565e4b
loader_00565e55:
    LEA EAX,[EBP - 0x88]
loader_00565e5b:
    MOV dword ptr [EBP - 0x8c],EAX
loader_00565e61:
    MOV dword ptr [EBP + -0x4],0x6
loader_00565e68:
    MOV dword ptr [EBP + -0x4],0x4
loader_00565e6f:
    MOV EAX,dword ptr [EBP + -0x80]
loader_00565e72:
    TEST EAX,EAX
loader_00565e74:
    JZ loader_00565e7f
loader_00565e76:
    MOV ECX,dword ptr [EBP + -0x7c]
loader_00565e79:
    MOV EDX,dword ptr [ECX]
loader_00565e7b:
    PUSH EAX
loader_00565e7c:
    CALL dword ptr [EDX + 0x24]
loader_00565e7f:
    MOV EAX,dword ptr [EBP + -0x20]
loader_00565e82:
    CMP EAX,-0x1
loader_00565e85:
    JZ loader_00566126
loader_00565e8b:
    MOV ECX,dword ptr [EBP + -0x64]
loader_00565e8e:
    TEST ECX,ECX
loader_00565e90:
    JZ loader_00566194
loader_00565e96:
    CMP dword ptr [EBP + -0x68],0x0
loader_00565e9a:
    JLE loader_00566194
loader_00565ea0:
    MOV EDI,ECX
loader_00565ea2:
    MOV ESI,offset loaderText009dd1e4
loader_00565ea7:
    MOV DL,byte ptr [EDI]
loader_00565ea9:
    CMP DL,byte ptr [ESI]
loader_00565eab:
    JNZ loader_00565ec7
loader_00565ead:
    OR DL,DL
loader_00565eaf:
    JZ loader_00565ec3
loader_00565eb1:
    MOV DL,byte ptr [EDI + 0x1]
loader_00565eb4:
    CMP DL,byte ptr [ESI + 0x1]
loader_00565eb7:
    JNZ loader_00565ec7
loader_00565eb9:
    ADD EDI,0x2
loader_00565ebc:
    ADD ESI,0x2
loader_00565ebf:
    OR DL,DL
loader_00565ec1:
    JNZ loader_00565ea7
loader_00565ec3:
    XOR EAX,EAX
loader_00565ec5:
    JMP loader_00565ecc
loader_00565ec7:
    SBB EAX,EAX
loader_00565ec9:
    OR EAX,0x1
loader_00565ecc:
    TEST EAX,EAX
loader_00565ece:
    JZ loader_00566126
loader_00565ed4:
    TEST ECX,ECX
loader_00565ed6:
    JZ loader_0056618a
loader_00565edc:
    CMP dword ptr [EBP + -0x68],0x0
loader_00565ee0:
    JLE loader_0056618a
loader_00565ee6:
    MOV EDI,ECX
loader_00565ee8:
    MOV ESI,offset loaderText009dd1d8
loader_00565eed:
    MOV DL,byte ptr [EDI]
loader_00565eef:
    CMP DL,byte ptr [ESI]
loader_00565ef1:
    JNZ loader_00565f0d
loader_00565ef3:
    OR DL,DL
loader_00565ef5:
    JZ loader_00565f09
loader_00565ef7:
    MOV DL,byte ptr [EDI + 0x1]
loader_00565efa:
    CMP DL,byte ptr [ESI + 0x1]
loader_00565efd:
    JNZ loader_00565f0d
loader_00565eff:
    ADD EDI,0x2
loader_00565f02:
    ADD ESI,0x2
loader_00565f05:
    OR DL,DL
loader_00565f07:
    JNZ loader_00565eed
loader_00565f09:
    XOR EAX,EAX
loader_00565f0b:
    JMP loader_00565f12
loader_00565f0d:
    SBB EAX,EAX
loader_00565f0f:
    OR EAX,0x1
loader_00565f12:
    TEST EAX,EAX
loader_00565f14:
    JZ loader_00566126
loader_00565f1a:
    XOR EAX,EAX
loader_00565f1c:
    MOV EDX,dword ptr [EBP + -0x30]
loader_00565f1f:
    CMP dword ptr [EDX + 0x1f0],0x0
loader_00565f26:
    MOV dword ptr [EBP + -0x34],EAX
loader_00565f29:
    JLE loader_00566126
loader_00565f2f:
    MOV EDX,dword ptr [EBP + -0x34]
loader_00565f32:
    LEA EAX,[EDX + EDX*0x1]
loader_00565f35:
    ADD EAX,EAX
loader_00565f37:
    SUB EAX,EDX
loader_00565f39:
    LEA ECX,[EDX + EAX*0x4]
loader_00565f3c:
    LEA ESI,[EDX + ECX*0x4]
loader_00565f3f:
    MOV dword ptr [EBP + -0x28],ESI
loader_00565f42:
    LEA EDI,[ESI + ESI*0x1]
loader_00565f45:
    ADD EDI,EDI
loader_00565f47:
    ADD EDI,EDI
loader_00565f49:
    MOV EBX,dword ptr [EBP + -0x30]
loader_00565f4c:
    MOV EAX,dword ptr [EBX + 0x1f4]
loader_00565f52:
    MOV dword ptr [EBP + -0x40],EDI
loader_00565f55:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009b6a34]
    MOV EDX,dword ptr [EAX]
    POP EAX
loader_00565f5b:
    MOV dword ptr [EBP + -0x2c],EAX
loader_00565f5e:
    LEA EAX,[EBP - 0xbc]
loader_00565f64:
    MOV dword ptr [EBP - 0x104],EAX
loader_00565f6a:
    MOV EAX,0x0
loader_00565f6f:
    MOV dword ptr [EBP - 0xb4],EAX
loader_00565f75:
    MOV dword ptr [EBP - 0xb8],EAX
loader_00565f7b:
    MOV dword ptr [EBP - 0xbc],EAX
loader_00565f81:
    MOV dword ptr [EBP - 0xb0],EDX
loader_00565f87:
    MOV dword ptr [EBP + -0x4],0x7
loader_00565f8e:
    MOV EAX,offset loaderText009dd1cc
loader_00565f93:
    TEST EAX,EAX
loader_00565f95:
    JZ loader_00566018
loader_00565f9b:
    MOV EAX,dword ptr [EBP - 0xbc]
loader_00565fa1:
    CMP EAX,0xb
loader_00565fa4:
    JL loader_00565fb8
loader_00565fa6:
    MOV dword ptr [EBP - 0xb8],0xb
loader_00565fb0:
    MOV EBX,dword ptr [EBP - 0xb4]
loader_00565fb6:
    JMP loader_00565ffa
loader_00565fb8:
    MOV ECX,dword ptr [EBP - 0xb0]
loader_00565fbe:
    MOV EAX,dword ptr [ECX]
loader_00565fc0:
    MOV dword ptr [EBP + -0x3c],ECX
loader_00565fc3:
    PUSH 0xb
loader_00565fc5:
    PUSH dword ptr [EBP - 0xb4]
loader_00565fcb:
    CALL dword ptr [EAX + 0x20]
loader_00565fce:
    MOV EBX,EAX
loader_00565fd0:
    MOV ECX,dword ptr [EBP + -0x3c]
loader_00565fd3:
    MOV EDX,dword ptr [ECX]
loader_00565fd5:
    PUSH EBX
loader_00565fd6:
    CALL dword ptr [EDX + 0x8]
loader_00565fd9:
    TEST EBX,EBX
loader_00565fdb:
    JZ loader_00566018
loader_00565fe1:
    MOV dword ptr [EBP - 0xb8],0xb
loader_00565feb:
    SHR EAX,0x0
loader_00565fee:
    MOV dword ptr [EBP - 0xbc],EAX
loader_00565ff4:
    MOV dword ptr [EBP - 0xb4],EBX
loader_00565ffa:
    MOV ECX,offset loaderText009dd1cc
loader_00565fff:
    MOV ESI,dword ptr [ECX]
loader_00566001:
    MOV EDI,dword ptr [ECX + 0x4]
loader_00566004:
    MOV dword ptr [EBX],ESI
loader_00566006:
    MOVZX EDX,word ptr [ECX + 0x8]
loader_0056600a:
    MOV dword ptr [EBX + 0x4],EDI
loader_0056600d:
    MOV word ptr [EBX + 0x8],DX
loader_00566011:
    MOVZX EDX,byte ptr [ECX + 0xa]
loader_00566015:
    MOV byte ptr [EBX + 0xa],DL
loader_00566018:
    MOV dword ptr [EBP + -0x4],0x8
loader_0056601f:
    LEA EDX,[EBP - 0x114]
loader_00566025:
    LEA EAX,[EBP - 0xa0]
loader_0056602b:
    LEA ECX,[EBP - 0xbc]
loader_00566031:
    PUSH EAX
loader_00566032:
    PUSH EDX
loader_00566033:
    CALL loaderConcatString
loader_00566038:
    MOV dword ptr [EBP + -0x4],0x9
loader_0056603f:
    MOV EAX,dword ptr [EBP + -0x2c]
loader_00566042:
    MOV EDX,dword ptr [EBP + -0x28]
loader_00566045:
    MOV EDI,dword ptr [EAX + EDX*0x8 + 0x8]
loader_00566049:
    TEST EDI,EDI
loader_0056604b:
    JZ loader_00566180
loader_00566051:
    CMP dword ptr [EAX + EDX*0x8 + 0x4],0x0
loader_00566056:
    JLE loader_00566180
loader_0056605c:
    MOV ESI,dword ptr [EBP - 0x10c]
loader_00566062:
    TEST ESI,ESI
loader_00566064:
    JZ loader_00566176
loader_0056606a:
    CMP dword ptr [EBP - 0x110],0x0
loader_00566071:
    JLE loader_00566176
loader_00566077:
    MOV DL,byte ptr [EDI]
loader_00566079:
    CMP DL,byte ptr [ESI]
loader_0056607b:
    JNZ loader_00566097
loader_0056607d:
    OR DL,DL
loader_0056607f:
    JZ loader_00566093
loader_00566081:
    MOV DL,byte ptr [EDI + 0x1]
loader_00566084:
    CMP DL,byte ptr [ESI + 0x1]
loader_00566087:
    JNZ loader_00566097
loader_00566089:
    ADD EDI,0x2
loader_0056608c:
    ADD ESI,0x2
loader_0056608f:
    OR DL,DL
loader_00566091:
    JNZ loader_00566077
loader_00566093:
    XOR EAX,EAX
loader_00566095:
    JMP loader_0056609c
loader_00566097:
    SBB EAX,EAX
loader_00566099:
    OR EAX,0x1
loader_0056609c:
    TEST EAX,EAX
loader_0056609e:
    MOV EDX,0x0
loader_005660a3:
    SETZ DL
loader_005660a6:
    LEA ECX,[EBP - 0x114]
loader_005660ac:
    MOV dword ptr [EBP + -0x2c],EDX
loader_005660af:
    MOV dword ptr [EBP - 0xa4],ECX
loader_005660b5:
    MOV dword ptr [EBP + -0x4],0xa
loader_005660bc:
    MOV dword ptr [EBP + -0x4],0x8
loader_005660c3:
    MOV EAX,dword ptr [EBP - 0x10c]
loader_005660c9:
    TEST EAX,EAX
loader_005660cb:
    JZ loader_005660d9
loader_005660cd:
    MOV ECX,dword ptr [EBP - 0x108]
loader_005660d3:
    MOV EDX,dword ptr [ECX]
loader_005660d5:
    PUSH EAX
loader_005660d6:
    CALL dword ptr [EDX + 0x24]
loader_005660d9:
    LEA EAX,[EBP - 0xbc]
loader_005660df:
    MOV dword ptr [EBP - 0xac],EAX
loader_005660e5:
    MOV dword ptr [EBP + -0x4],0xb
loader_005660ec:
    MOV dword ptr [EBP + -0x4],0x4
loader_005660f3:
    MOV EAX,dword ptr [EBP - 0xb4]
loader_005660f9:
    TEST EAX,EAX
loader_005660fb:
    JZ loader_00566109
loader_005660fd:
    MOV ECX,dword ptr [EBP - 0xb0]
loader_00566103:
    MOV EDX,dword ptr [ECX]
loader_00566105:
    PUSH EAX
loader_00566106:
    CALL dword ptr [EDX + 0x24]
loader_00566109:
    MOV EAX,dword ptr [EBP + -0x2c]
loader_0056610c:
    TEST EAX,EAX
loader_0056610e:
    JNZ loader_0056615c
loader_00566110:
    MOV EAX,dword ptr [EBP + -0x34]
loader_00566113:
    INC EAX
loader_00566114:
    MOV EDX,dword ptr [EBP + -0x30]
loader_00566117:
    MOV dword ptr [EBP + -0x34],EAX
loader_0056611a:
    CMP EAX,dword ptr [EDX + 0x1f0]
loader_00566120:
    JL loader_00565f2f
loader_00566126:
    LEA EAX,[EBP + -0x6c]
loader_00566129:
    MOV dword ptr [EBP + -0x5c],EAX
loader_0056612c:
    MOV dword ptr [EBP + -0x4],0xc
loader_00566133:
    MOV dword ptr [EBP + -0x4],0x2
loader_0056613a:
    MOV EAX,dword ptr [EBP + -0x64]
loader_0056613d:
    TEST EAX,EAX
loader_0056613f:
    JZ loader_0056614a
loader_00566141:
    MOV ECX,dword ptr [EBP + -0x60]
loader_00566144:
    MOV EDX,dword ptr [ECX]
loader_00566146:
    PUSH EAX
loader_00566147:
    CALL dword ptr [EDX + 0x24]
loader_0056614a:
    INC dword ptr [EBP + -0x14]
loader_0056614d:
    JMP loader_00565a40
loader_00566152:
    MOV EDI,offset loaderText009bc520
loader_00566157:
    JMP loader_00565d08
loader_0056615c:
    MOV EAX,dword ptr [EBP + -0x30]
loader_0056615f:
    MOV EDX,dword ptr [EAX + 0x1f4]
loader_00566165:
    MOV ECX,dword ptr [EBP - 0x11c]
loader_0056616b:
    ADD EDX,dword ptr [EBP + -0x40]
loader_0056616e:
    MOV EBX,dword ptr [EBP + -0x20]
loader_00566171:
    MOV dword ptr [ECX + EBX*0x4],EDX
loader_00566174:
    JMP loader_00566126
loader_00566176:
    MOV ESI,offset loaderText009bc520
loader_0056617b:
    JMP loader_00566077
loader_00566180:
    MOV EDI,offset loaderText009bc520
loader_00566185:
    JMP loader_0056605c
loader_0056618a:
    MOV ECX,offset loaderText009bc520
loader_0056618f:
    JMP loader_00565ee6
loader_00566194:
    MOV EDI,offset loaderText009bc520
loader_00566199:
    JMP loader_00565ea2
loader_0056619e:
    MOV EDI,offset loaderText009bc520
loader_005661a3:
    JMP loader_00565e4b
loader_005661a8:
    PUSH 0x8
loader_005661aa:
    MOV EAX,dword ptr [EBP + -0x30]
loader_005661ad:
    MOV EBX,dword ptr [EBP + -0x44]
loader_005661b0:
    PUSH 0x0
loader_005661b2:
    MOV ECX,dword ptr [EBP + -0x48]
loader_005661b5:
    PUSH 0x40
loader_005661b7:
    MOV EDX,dword ptr [EBP + -0x4c]
loader_005661ba:
    PUSH 0x1
loader_005661bc:
    PUSH dword ptr [EAX + 0x1c0]
loader_005661c2:
    PUSH dword ptr [EAX + 0x1c8]
loader_005661c8:
    PUSH EBX
loader_005661c9:
    CALL loaderInsertArray
loader_005661ce:
    MOV dword ptr [EBP + -0x20],EAX
loader_005661d1:
    JMP loader_00565df8
loader_005661d6:
    MOV EAX,0xffffffff
loader_005661db:
    MOV dword ptr [EBP + -0x20],EAX
loader_005661de:
    JMP loader_00565e55
loader_005661e3:
    MOV EDI,offset loaderText009bc520
loader_005661e8:
    JMP loader_00565c8a
loader_005661ed:
    MOV ECX,offset loaderText009bc520
loader_005661f2:
    JMP loader_00565b9b
loader_005661f7:
    MOV EDI,offset loaderText009bc520
loader_005661fc:
    JMP loader_00565b57
loader_00566201:
    MOV EDI,offset loaderText009bc520
loader_00566206:
    JMP loader_00565b11
loader_0056620b:
    LEA EAX,[EBP - 0xa0]
loader_00566211:
    MOV dword ptr [EBP - 0xdc],EAX
loader_00566217:
    MOV dword ptr [EBP + -0x4],0xd
loader_0056621e:
    LEA EAX,[EBP - 0xa0]
loader_00566224:
    MOV dword ptr [EBP - 0xe4],EAX
loader_0056622a:
    MOV dword ptr [EBP + -0x4],0xe
loader_00566231:
    MOV dword ptr [EBP + -0x4],0x0
loader_00566238:
    MOV EAX,dword ptr [EBP - 0x98]
loader_0056623e:
    TEST EAX,EAX
loader_00566240:
    JZ loader_00565962
loader_00566246:
    MOV ECX,dword ptr [EBP - 0x94]
loader_0056624c:
    MOV EDX,dword ptr [ECX]
loader_0056624e:
    PUSH EAX
loader_0056624f:
    CALL dword ptr [EDX + 0x24]
loader_00566252:
    JMP loader_00565962
loader_00566257:
    XOR EDX,EDX
loader_00566259:
    XOR EAX,EAX
loader_0056625b:
    CMP dword ptr [EBP - 0x120],0x0
loader_00566262:
    JLE loader_00566323
loader_00566268:
    MOV dword ptr [EBP - 0xc0],0x0
loader_00566272:
    MOV EAX,dword ptr [EBP - 0x11c]
loader_00566278:
    MOV EAX,dword ptr [EAX + EDX*0x4]
loader_0056627b:
    TEST EAX,EAX
loader_0056627d:
    JZ loader_00566382
loader_00566283:
    LEA ESI,[EAX + 0x78]
loader_00566286:
    MOV ECX,dword ptr [EAX + 0x7c]
loader_00566289:
    LEA EDX,[ECX + 0x1]
loader_0056628c:
    MOV EAX,dword ptr [EAX + 0x78]
loader_0056628f:
    CMP EDX,EAX
loader_00566291:
    JG loader_005662ab
loader_00566293:
    ADD ECX,ECX
loader_00566295:
    ADD ECX,ECX
loader_00566297:
    ADD ECX,dword ptr [ESI + 0x8]
loader_0056629a:
    MOV EAX,dword ptr [EBP - 0xc0]
loader_005662a0:
    MOV dword ptr [ECX],EAX
loader_005662a2:
    MOV EDX,dword ptr [ESI + 0x4]
loader_005662a5:
    INC EDX
loader_005662a6:
    MOV dword ptr [ESI + 0x4],EDX
loader_005662a9:
    JMP loader_00566307
loader_005662ab:
    JLE loader_005662c7
loader_005662ad:
    ADD ECX,0x8
loader_005662b0:
    MOV EAX,0x80000001
loader_005662b5:
    IMUL ECX
loader_005662b7:
    ADD EDX,ECX
loader_005662b9:
    SAR EDX,0x2
loader_005662bc:
    SAR ECX,0x1f
loader_005662bf:
    SUB EDX,ECX
loader_005662c1:
    ADD EDX,EDX
loader_005662c3:
    ADD EDX,EDX
loader_005662c5:
    ADD EDX,EDX
loader_005662c7:
    MOV EBX,dword ptr [ESI + 0xc]
loader_005662ca:
    ADD EDX,EDX
loader_005662cc:
    ADD EDX,EDX
loader_005662ce:
    MOV EAX,dword ptr [EBX]
loader_005662d0:
    MOV ECX,EBX
loader_005662d2:
    PUSH EDX
loader_005662d3:
    PUSH dword ptr [ESI + 0x8]
loader_005662d6:
    CALL dword ptr [EAX + 0x20]
loader_005662d9:
    MOV EDI,EAX
loader_005662db:
    MOV EDX,dword ptr [EBX]
loader_005662dd:
    MOV ECX,EBX
loader_005662df:
    PUSH EDI
loader_005662e0:
    CALL dword ptr [EDX + 0x8]
loader_005662e3:
    TEST EDI,EDI
loader_005662e5:
    JZ loader_0056635f
loader_005662e7:
    SHR EAX,0x2
loader_005662ea:
    MOV EDX,dword ptr [ESI + 0x4]
loader_005662ed:
    MOV dword ptr [ESI],EAX
loader_005662ef:
    MOV dword ptr [ESI + 0x8],EDI
loader_005662f2:
    ADD EDX,EDX
loader_005662f4:
    ADD EDX,EDX
loader_005662f6:
    ADD EDX,EDI
loader_005662f8:
    MOV EAX,dword ptr [EBP - 0xc0]
loader_005662fe:
    MOV dword ptr [EDX],EAX
loader_00566300:
    MOV EDX,dword ptr [ESI + 0x4]
loader_00566303:
    INC EDX
loader_00566304:
    MOV dword ptr [ESI + 0x4],EDX
loader_00566307:
    MOV EDX,dword ptr [EBP - 0xc0]
loader_0056630d:
    INC EDX
loader_0056630e:
    CMP EDX,dword ptr [EBP - 0x120]
loader_00566314:
    JGE loader_00566321
loader_00566316:
    MOV dword ptr [EBP - 0xc0],EDX
loader_0056631c:
    JMP loader_00566272
loader_00566321:
    MOV EAX,EDX
loader_00566323:
    MOV dword ptr [EBP + -0x4],0xffffffff
loader_0056632a:
    MOV EDX,dword ptr [EBP - 0x11c]
loader_00566330:
    TEST EDX,EDX
loader_00566332:
    JZ loader_00566346
loader_00566334:
    MOV dword ptr [EBP - 0xc0],EAX
loader_0056633a:
    MOV ECX,dword ptr [EBP - 0x118]
loader_00566340:
    MOV EAX,dword ptr [ECX]
loader_00566342:
    PUSH EDX
loader_00566343:
    CALL dword ptr [EAX + 0x24]
loader_00566346:
    MOV EDI,dword ptr [EBP + -0x58]
loader_00566349:
    MOV ESI,dword ptr [EBP + -0x54]
loader_0056634c:
    MOV EBX,dword ptr [EBP + -0x50]
loader_0056634f:
    MOV ECX,dword ptr [EBP + -0xc]
loader_00566352:
    MOV dword ptr FS:[0x0],ECX
loader_00566359:
    MOV ESP,EBP
loader_0056635b:
    POP EBP
loader_0056635c:
    RET 0x8
loader_0056635f:
    LEA ECX,[ESI + 0x8]
loader_00566362:
    LEA EBX,[ESI + 0x4]
loader_00566365:
    LEA EAX,[EBP - 0xc0]
loader_0056636b:
    PUSH 0x8
loader_0056636d:
    MOV EDX,ESI
loader_0056636f:
    PUSH EAX
loader_00566370:
    PUSH 0x4
loader_00566372:
    PUSH 0x1
loader_00566374:
    PUSH dword ptr [ESI + 0x4]
loader_00566377:
    PUSH dword ptr [ESI + 0xc]
loader_0056637a:
    PUSH EBX
loader_0056637b:
    CALL loaderInsertArray
loader_00566380:
    JMP loader_00566307
loader_00566382:
    MOV ECX,dword ptr [EBP + -0x30]
loader_00566385:
    CALL VehicleSelectedSegment
loader_0056638a:
    MOV ECX,dword ptr [EBP - 0xc0]
loader_00566390:
    MOV EDX,dword ptr [EBP - 0x11c]
loader_00566396:
    MOV dword ptr [EDX + ECX*0x4],EAX
loader_00566399:
    MOV EAX,dword ptr [EBP - 0x11c]
loader_0056639f:
    MOV EBX,dword ptr [EBP - 0xc0]
loader_005663a5:
    MOV EAX,dword ptr [EAX + EBX*0x4]
loader_005663a8:
    JMP loader_00566283
loader_005663ad:
    MOV ESI,dword ptr [EBP - 0x120]
loader_005663b3:
    JMP loader_005658fa
