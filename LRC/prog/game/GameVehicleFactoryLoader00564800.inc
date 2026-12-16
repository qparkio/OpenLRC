//Full native 00564800; source only from output/garage_wheel_effect_and_loader_helpers.
loader_00564800:
    PUSH EBP
loader_00564801:
    MOV EBP,ESP
loader_00564803:
    PUSH -0x1
loader_00564805:
    PUSH offset lrcVehicleLoaderHandler00564800
loader_0056480a:
    MOV EAX,FS:[0x0]
loader_00564810:
    PUSH EAX
loader_00564811:
    MOV dword ptr FS:[0x0],ESP
loader_00564818:
    SUB ESP,0x148
loader_0056481e:
    MOV dword ptr [EBP + -0x10],ESP
loader_00564821:
    MOV dword ptr [EBP + -0x74],EDI
loader_00564824:
    MOV dword ptr [EBP + -0x70],ESI
loader_00564827:
    MOV dword ptr [EBP + -0x6c],EBX
loader_0056482a:
    MOV dword ptr [EBP + -0x4c],ECX
loader_0056482d:
    MOV EBX,dword ptr [EBP + 0x10]
loader_00564830:
    MOV ECX,EBX
loader_00564832:
    PUSH offset loaderText009dd1f8
loader_00564837:
    CALL loaderFindName
loader_0056483c:
    PUSH -0x1
loader_0056483e:
    MOV ECX,EBX
loader_00564840:
    PUSH EAX
loader_00564841:
    CALL loaderFindNextBlock
loader_00564846:
    XOR EDX,EDX
loader_00564848:
    LEA EDI,[EBP - 0xac]
loader_0056484e:
    LEA ESI,[EBP - 0xa0]
loader_00564854:
    MOV dword ptr [EBP - 0xa0],EDX
loader_0056485a:
    MOV ECX,EAX
loader_0056485c:
    MOV dword ptr [EBP - 0x9c],EDX
loader_00564862:
    MOV dword ptr [EBP - 0x98],EDX
loader_00564868:
    PUSH ESI
loader_00564869:
    PUSH offset loaderText009cdc48
loader_0056486e:
    PUSH EDI
loader_0056486f:
    CALL loaderBlockPoint3
loader_00564874:
    FLD dword ptr [EBP - 0xac]
loader_0056487a:
    MOV EAX,dword ptr [EBP + -0x4c]
loader_0056487d:
    MOV ECX,EBX
loader_0056487f:
    FSUB dword ptr [EAX + 0xa40]
loader_00564885:
    FSTP dword ptr [EBP + -0x50]
loader_00564888:
    FLD dword ptr [EBP - 0xa8]
loader_0056488e:
    FSUB dword ptr [EAX + 0xa44]
loader_00564894:
    FSTP dword ptr [EBP + -0x64]
loader_00564897:
    FLD dword ptr [EBP - 0xa4]
loader_0056489d:
    FSUB dword ptr [EAX + 0xa48]
loader_005648a3:
    FSTP dword ptr [EBP + -0x60]
loader_005648a6:
    PUSH offset loaderText009dd1f0
loader_005648ab:
    CALL loaderFindName
loader_005648b0:
    PUSH -0x1
loader_005648b2:
    MOV ECX,EBX
loader_005648b4:
    PUSH EAX
loader_005648b5:
    CALL loaderFindNextBlock
loader_005648ba:
    XOR EDX,EDX
loader_005648bc:
    LEA EDI,[EBP - 0xc4]
loader_005648c2:
    LEA ESI,[EBP - 0xb8]
loader_005648c8:
    MOV dword ptr [EBP - 0xb8],EDX
loader_005648ce:
    MOV ECX,EAX
loader_005648d0:
    MOV dword ptr [EBP - 0xb4],EDX
loader_005648d6:
    MOV dword ptr [EBP - 0xb0],EDX
loader_005648dc:
    PUSH ESI
loader_005648dd:
    PUSH offset loaderText009cdc48
loader_005648e2:
    PUSH EDI
loader_005648e3:
    CALL loaderBlockPoint3
loader_005648e8:
    FLD dword ptr [EBP - 0xc4]
loader_005648ee:
    MOV EAX,dword ptr [EBP + -0x4c]
loader_005648f1:
    MOV EDX,dword ptr [EBP + 0xc]
loader_005648f4:
    FSUB dword ptr [EAX + 0xa40]
loader_005648fa:
    TEST EDX,EDX
loader_005648fc:
    FSTP dword ptr [EBP + -0x54]
loader_005648ff:
    FLD dword ptr [EBP - 0xc0]
loader_00564905:
    FSUB dword ptr [EAX + 0xa44]
loader_0056490b:
    FSTP dword ptr [EBP + -0x5c]
loader_0056490e:
    FLD dword ptr [EBP - 0xbc]
loader_00564914:
    FSUB dword ptr [EAX + 0xa48]
loader_0056491a:
    FSTP dword ptr [EBP + -0x58]
loader_0056491d:
    JZ loader_00565294
loader_00564923:
    MOV EDI,dword ptr [EBP + 0xc]
loader_00564926:
    XOR EAX,EAX
loader_00564928:
    MOV DH,byte ptr [EDI]
loader_0056492a:
    MOV ECX,EDI
loader_0056492c:
    TEST DH,DH
loader_0056492e:
    JZ loader_00564938
loader_00564930:
    INC ECX
loader_00564931:
    INC EAX
loader_00564932:
    MOV DL,byte ptr [ECX]
loader_00564934:
    TEST DL,DL
loader_00564936:
    JNZ loader_00564930
loader_00564938:
    MOV EDI,EAX
loader_0056493a:
    INC EDI
loader_0056493b:
    MOV EDX,dword ptr [EBP + 0x8]
loader_0056493e:
    CMP EDI,dword ptr [EDX + 0x4]
loader_00564941:
    JG loader_0056494e
loader_00564943:
    MOV EDX,dword ptr [EBP + 0x8]
loader_00564946:
    MOV ESI,dword ptr [EDX + 0xc]
loader_00564949:
    MOV dword ptr [EDX + 0x8],EDI
loader_0056494c:
    JMP loader_0056497e
loader_0056494e:
    MOV EDX,dword ptr [EBP + 0x8]
loader_00564951:
    MOV ECX,dword ptr [EDX + 0x10]
loader_00564954:
    MOV ESI,dword ptr [ECX]
loader_00564956:
    MOV dword ptr [EBP + -0x68],ECX
loader_00564959:
    PUSH EDI
loader_0056495a:
    PUSH dword ptr [EDX + 0xc]
loader_0056495d:
    CALL dword ptr [ESI + 0x20]
loader_00564960:
    MOV ESI,EAX
loader_00564962:
    MOV ECX,dword ptr [EBP + -0x68]
loader_00564965:
    MOV EDX,dword ptr [ECX]
loader_00564967:
    PUSH ESI
loader_00564968:
    CALL dword ptr [EDX + 0x8]
loader_0056496b:
    TEST ESI,ESI
loader_0056496d:
    JZ loader_0056498c
loader_0056496f:
    MOV EDX,dword ptr [EBP + 0x8]
loader_00564972:
    SHR EAX,0x0
loader_00564975:
    MOV dword ptr [EDX + 0x8],EDI
loader_00564978:
    MOV dword ptr [EDX + 0x4],EAX
loader_0056497b:
    MOV dword ptr [EDX + 0xc],ESI
loader_0056497e:
    PUSH EDI
loader_0056497f:
    MOV EDX,dword ptr [EBP + 0xc]
loader_00564982:
    PUSH EDX
loader_00564983:
    PUSH ESI
loader_00564984:
    CALL loaderCopyBytes
loader_00564989:
    ADD ESP,0xc
loader_0056498c:
    MOV dword ptr [EBP - 0xd0],0x3f800000
loader_00564996:
    XOR EAX,EAX
loader_00564998:
    LEA ESI,[EBP - 0xdc]
loader_0056499e:
    MOV dword ptr [EBP - 0xcc],EAX
loader_005649a4:
    LEA EDX,[EBP - 0xd0]
loader_005649aa:
    MOV ECX,EBX
loader_005649ac:
    MOV dword ptr [EBP - 0xc8],EAX
loader_005649b2:
    PUSH EDX
loader_005649b3:
    PUSH offset loaderText009d953c
loader_005649b8:
    PUSH ESI
loader_005649b9:
    CALL loaderBlockPoint3
loader_005649be:
    MOV EAX,dword ptr [EBP - 0xdc]
loader_005649c4:
    MOV EDI,dword ptr [EBP + 0x8]
loader_005649c7:
    MOV ECX,EBX
loader_005649c9:
    MOV dword ptr [EDI + 0x44],EAX
loader_005649cc:
    MOV EDX,dword ptr [EBP - 0xd8]
loader_005649d2:
    XOR EAX,EAX
loader_005649d4:
    MOV dword ptr [EDI + 0x48],EDX
loader_005649d7:
    MOV ESI,dword ptr [EBP - 0xd4]
loader_005649dd:
    LEA EDX,[EBP - 0xf4]
loader_005649e3:
    MOV dword ptr [EDI + 0x4c],ESI
loader_005649e6:
    MOV dword ptr [EBP - 0xe8],EAX
loader_005649ec:
    MOV dword ptr [EBP - 0xe4],0x3f800000
loader_005649f6:
    MOV dword ptr [EBP - 0xe0],EAX
loader_005649fc:
    LEA EAX,[EBP - 0xe8]
loader_00564a02:
    PUSH EAX
loader_00564a03:
    PUSH offset loaderText009d9544
loader_00564a08:
    PUSH EDX
loader_00564a09:
    CALL loaderBlockPoint3
loader_00564a0e:
    MOV EAX,dword ptr [EBP - 0xf4]
loader_00564a14:
    MOV EDI,dword ptr [EBP + 0x8]
loader_00564a17:
    MOV ECX,EBX
loader_00564a19:
    MOV dword ptr [EDI + 0x50],EAX
loader_00564a1c:
    MOV EDX,dword ptr [EBP - 0xf0]
loader_00564a22:
    XOR EAX,EAX
loader_00564a24:
    MOV dword ptr [EDI + 0x54],EDX
loader_00564a27:
    MOV ESI,dword ptr [EBP - 0xec]
loader_00564a2d:
    LEA EDX,[EBP - 0x10c]
loader_00564a33:
    MOV dword ptr [EDI + 0x58],ESI
loader_00564a36:
    MOV dword ptr [EBP - 0x100],EAX
loader_00564a3c:
    MOV dword ptr [EBP - 0xfc],EAX
loader_00564a42:
    LEA EAX,[EBP - 0x100]
loader_00564a48:
    MOV dword ptr [EBP - 0xf8],0x3f800000
loader_00564a52:
    PUSH EAX
loader_00564a53:
    PUSH offset loaderText009d954c
loader_00564a58:
    PUSH EDX
loader_00564a59:
    CALL loaderBlockPoint3
loader_00564a5e:
    MOV EAX,dword ptr [EBP - 0x10c]
loader_00564a64:
    MOV EDI,dword ptr [EBP + 0x8]
loader_00564a67:
    MOV ECX,EBX
loader_00564a69:
    MOV dword ptr [EDI + 0x5c],EAX
loader_00564a6c:
    MOV EDX,dword ptr [EBP - 0x108]
loader_00564a72:
    XOR EAX,EAX
loader_00564a74:
    MOV dword ptr [EDI + 0x60],EDX
loader_00564a77:
    MOV ESI,dword ptr [EBP - 0x104]
loader_00564a7d:
    LEA EDX,[EBP - 0x124]
loader_00564a83:
    MOV dword ptr [EDI + 0x64],ESI
loader_00564a86:
    MOV dword ptr [EBP - 0x118],EAX
loader_00564a8c:
    MOV dword ptr [EBP - 0x114],EAX
loader_00564a92:
    MOV dword ptr [EBP - 0x110],EAX
loader_00564a98:
    LEA EAX,[EBP - 0x118]
loader_00564a9e:
    PUSH EAX
loader_00564a9f:
    PUSH offset loaderText009d9554
loader_00564aa4:
    PUSH EDX
loader_00564aa5:
    CALL loaderBlockPoint3
loader_00564aaa:
    FLD dword ptr [EBP - 0x124]
loader_00564ab0:
    MOV ESI,dword ptr [EBP + -0x4c]
loader_00564ab3:
    MOV EDI,dword ptr [EBP + 0x8]
loader_00564ab6:
    FSUB dword ptr [ESI + 0xa40]
loader_00564abc:
    MOV ECX,EBX
loader_00564abe:
    FST dword ptr [EBP + -0x48]
loader_00564ac1:
    FLD dword ptr [EBP - 0x120]
loader_00564ac7:
    FSUB dword ptr [ESI + 0xa44]
loader_00564acd:
    FLD dword ptr [EBP - 0x11c]
loader_00564ad3:
    FSUB dword ptr [ESI + 0xa48]
loader_00564ad9:
    FXCH ST(2)
loader_00564adb:
    FSTP dword ptr [EBP - 0x94]
loader_00564ae1:
    FSTP dword ptr [EBP - 0x90]
loader_00564ae7:
    FSTP dword ptr [EBP - 0x8c]
loader_00564aed:
    MOV EAX,dword ptr [EBP - 0x94]
loader_00564af3:
    MOV dword ptr [EDI + 0x68],EAX
loader_00564af6:
    FLD dword ptr [EBP - 0x90]
loader_00564afc:
    MOV EDX,dword ptr [EBP - 0x90]
loader_00564b02:
    FSTP dword ptr [EBP + -0x44]
loader_00564b05:
    MOV dword ptr [EDI + 0x6c],EDX
loader_00564b08:
    FLD dword ptr [EBP - 0x8c]
loader_00564b0e:
    MOV EAX,dword ptr [EBP - 0x8c]
loader_00564b14:
    MOV EDX,dword ptr [EDI + 0x90]
loader_00564b1a:
    FSTP dword ptr [EBP + -0x40]
loader_00564b1d:
    MOV dword ptr [EDI + 0x70],EAX
loader_00564b20:
    LEA EAX,[EDX + EDX*0x1]
loader_00564b23:
    ADD EAX,EAX
loader_00564b25:
    SUB EAX,EDX
loader_00564b27:
    LEA EAX,[EDX + EAX*0x4]
loader_00564b2a:
    LEA EDX,[EDX + EAX*0x4]
loader_00564b2d:
    MOV EAX,dword ptr [ESI + 0x1f4]
loader_00564b33:
    FLD dword ptr [EAX + EDX*0x8 + 0x50]
loader_00564b37:
    FLD dword ptr [EAX + EDX*0x8 + 0x40]
loader_00564b3b:
    FMUL st(0), ST(1)
loader_00564b3d:
    FST dword ptr [EBP + -0x3c]
loader_00564b40:
    FLD dword ptr [EAX + EDX*0x8 + 0x44]
loader_00564b44:
    FLD ST(0)
loader_00564b46:
    FMUL dword ptr [EAX + EDX*0x8 + 0x54]
loader_00564b4a:
    FST dword ptr [EBP + -0x38]
loader_00564b4d:
    FLD dword ptr [EAX + EDX*0x8 + 0x4c]
loader_00564b51:
    FLD ST(0)
loader_00564b53:
    FMUL dword ptr [EAX + EDX*0x8 + 0x5c]
loader_00564b57:
    FST dword ptr [EBP + -0x34]
loader_00564b5a:
    FLD dword ptr [EAX + EDX*0x8 + 0x60]
loader_00564b5e:
    FMULP ST(5), ST(0)
loader_00564b60:
    FLD dword ptr [EAX + EDX*0x8 + 0x58]
loader_00564b64:
    FLD ST(0)
loader_00564b66:
    FMULP ST(4), ST(0)
loader_00564b68:
    FXCH ST(3)
loader_00564b6a:
    FADDP ST(5), ST(0)
loader_00564b6c:
    FLD dword ptr [EAX + EDX*0x8 + 0x48]
loader_00564b70:
    FLD ST(0)
loader_00564b72:
    FMULP ST(2), ST(0)
loader_00564b74:
    FXCH ST(1)
loader_00564b76:
    FADDP ST(5), ST(0)
loader_00564b78:
    FMUL st(0), ST(5)
loader_00564b7a:
    FMULP ST(2), ST(0)
loader_00564b7c:
    FXCH ST(1)
loader_00564b7e:
    FSUBP ST(3), ST(0)
loader_00564b80:
    FLD ST(1)
loader_00564b82:
    FMULP ST(1), ST(0)
loader_00564b84:
    FLD dword ptr [EAX + EDX*0x8 + 0x60]
loader_00564b88:
    FMUL ST(1), ST(0)
loader_00564b8a:
    FXCH ST(1)
loader_00564b8c:
    FSUBP ST(3), ST(0)
loader_00564b8e:
    FLD dword ptr [EAX + EDX*0x8 + 0x54]
loader_00564b92:
    FLD ST(0)
loader_00564b94:
    FLD ST(5)
loader_00564b96:
    FLD dword ptr [EAX + EDX*0x8 + 0x5c]
loader_00564b9a:
    FMUL ST(2), ST(0)
loader_00564b9c:
    FXCH ST(1)
loader_00564b9e:
    FMUL st(0), ST(4)
loader_00564ba0:
    FXCH ST(2)
loader_00564ba2:
    FMUL dword ptr [EAX + EDX*0x8 + 0x40]
loader_00564ba6:
    FSUBP ST(6), ST(0)
loader_00564ba8:
    FLD ST(0)
loader_00564baa:
    FMUL st(0), ST(3)
loader_00564bac:
    FSUBP ST(2), ST(0)
loader_00564bae:
    FXCH ST(1)
loader_00564bb0:
    FDIV st(0), ST(5)
loader_00564bb2:
    FSTP dword ptr [EBP + -0x30]
loader_00564bb5:
    FXCH ST(3)
loader_00564bb7:
    FCHS
loader_00564bb9:
    FMUL st(0), ST(2)
loader_00564bbb:
    FLD dword ptr [EAX + EDX*0x8 + 0x48]
loader_00564bbf:
    FMUL ST(4), ST(0)
loader_00564bc1:
    FXCH ST(4)
loader_00564bc3:
    FADDP ST(1), ST(0)
loader_00564bc5:
    FDIV st(0), ST(4)
loader_00564bc7:
    FXCH ST(3)
loader_00564bc9:
    FMUL ST(5), ST(0)
loader_00564bcb:
    FXCH ST(3)
loader_00564bcd:
    FSTP dword ptr [EBP + -0x2c]
loader_00564bd0:
    FLD dword ptr [EBP + -0x38]
loader_00564bd3:
    FSUBRP ST(5), ST(0)
loader_00564bd5:
    FXCH ST(3)
loader_00564bd7:
    FDIV ST(4), ST(0)
loader_00564bd9:
    FXCH ST(4)
loader_00564bdb:
    FSTP dword ptr [EBP + -0x38]
loader_00564bde:
    FLD dword ptr [EAX + EDX*0x8 + 0x4c]
loader_00564be2:
    FLD ST(0)
loader_00564be4:
    FCHS
loader_00564be6:
    FMUL st(0), ST(2)
loader_00564be8:
    FLD dword ptr [EAX + EDX*0x8 + 0x58]
loader_00564bec:
    FLD ST(0)
loader_00564bee:
    FMUL st(0), ST(6)
loader_00564bf0:
    FADDP ST(2), ST(0)
loader_00564bf2:
    FXCH ST(1)
loader_00564bf4:
    FDIV st(0), ST(6)
loader_00564bf6:
    FLD ST(1)
loader_00564bf8:
    FXCH ST(1)
loader_00564bfa:
    FSTP dword ptr [EBP + -0x28]
loader_00564bfd:
    FMUL st(0), ST(4)
loader_00564bff:
    FXCH ST(2)
loader_00564c01:
    FMUL ST(4), ST(0)
loader_00564c03:
    FLD dword ptr [EAX + EDX*0x8 + 0x40]
loader_00564c07:
    FMUL ST(4), ST(0)
loader_00564c09:
    FXCH ST(3)
loader_00564c0b:
    FSUBP ST(4), ST(0)
loader_00564c0d:
    FXCH ST(3)
loader_00564c0f:
    FDIV st(0), ST(6)
loader_00564c11:
    FXCH ST(2)
loader_00564c13:
    FCHS
loader_00564c15:
    FMUL ST(5), ST(0)
loader_00564c17:
    FXCH ST(2)
loader_00564c19:
    FST dword ptr [EBP + -0x24]
loader_00564c1c:
    FXCH ST(4)
loader_00564c1e:
    FADDP ST(5), ST(0)
loader_00564c20:
    FXCH ST(4)
loader_00564c22:
    FDIV st(0), ST(5)
loader_00564c24:
    FSTP dword ptr [EBP + -0x20]
loader_00564c27:
    FLD dword ptr [EAX + EDX*0x8 + 0x50]
loader_00564c2b:
    FMUL st(0), ST(4)
loader_00564c2d:
    FLD dword ptr [EBP + -0x34]
loader_00564c30:
    FSUBRP ST(1), ST(0)
loader_00564c32:
    FDIV st(0), ST(5)
loader_00564c34:
    FST dword ptr [EBP + -0x34]
loader_00564c37:
    FXCH ST(1)
loader_00564c39:
    FMUL dword ptr [EAX + EDX*0x8 + 0x5c]
loader_00564c3d:
    FLD dword ptr [EAX + EDX*0x8 + 0x44]
loader_00564c41:
    FMUL ST(5), ST(0)
loader_00564c43:
    FXCH ST(5)
loader_00564c45:
    FADDP ST(1), ST(0)
loader_00564c47:
    FDIV st(0), ST(5)
loader_00564c49:
    FXCH ST(4)
loader_00564c4b:
    FMULP ST(2), ST(0)
loader_00564c4d:
    FXCH ST(3)
loader_00564c4f:
    FST dword ptr [EBP + -0x1c]
loader_00564c52:
    FLD dword ptr [EBP + -0x3c]
loader_00564c55:
    FSUBRP ST(2), ST(0)
loader_00564c57:
    FXCH ST(4)
loader_00564c59:
    FDIVP ST(1), ST(0)
loader_00564c5b:
    FST dword ptr [EBP + -0x3c]
loader_00564c5e:
    FLD dword ptr [EAX + EDX*0x8 + 0x6c]
loader_00564c62:
    FLD dword ptr [EAX + EDX*0x8 + 0x68]
loader_00564c66:
    FLD ST(1)
loader_00564c68:
    FMULP ST(5), ST(0)
loader_00564c6a:
    FLD ST(0)
loader_00564c6c:
    FMUL dword ptr [EBP + -0x28]
loader_00564c6f:
    FADDP ST(5), ST(0)
loader_00564c71:
    FXCH ST(4)
loader_00564c73:
    FCHS
loader_00564c75:
    FLD dword ptr [EBP + -0x30]
loader_00564c78:
    FLD ST(0)
loader_00564c7a:
    FCHS
loader_00564c7c:
    FMUL dword ptr [EAX + EDX*0x8 + 0x64]
loader_00564c80:
    FADDP ST(2), ST(0)
loader_00564c82:
    FLD ST(2)
loader_00564c84:
    FMULP ST(7), ST(0)
loader_00564c86:
    FLD ST(5)
loader_00564c88:
    FMULP ST(5), ST(0)
loader_00564c8a:
    FXCH ST(4)
loader_00564c8c:
    FADDP ST(6), ST(0)
loader_00564c8e:
    FXCH ST(5)
loader_00564c90:
    FCHS
loader_00564c92:
    FXCH ST(2)
loader_00564c94:
    FMULP ST(1), ST(0)
loader_00564c96:
    FLD dword ptr [EBP + -0x2c]
loader_00564c99:
    FLD ST(0)
loader_00564c9b:
    FCHS
loader_00564c9d:
    FMUL dword ptr [EAX + EDX*0x8 + 0x64]
loader_00564ca1:
    FADDP ST(3), ST(0)
loader_00564ca3:
    FXCH ST(2)
loader_00564ca5:
    FSTP dword ptr [EBP + -0x18]
loader_00564ca8:
    FXCH ST(3)
loader_00564caa:
    FMUL dword ptr [EBP + -0x20]
loader_00564cad:
    FADDP ST(3), ST(0)
loader_00564caf:
    FXCH ST(2)
loader_00564cb1:
    FCHS
loader_00564cb3:
    FLD dword ptr [EBP + -0x38]
loader_00564cb6:
    FCHS
loader_00564cb8:
    FMUL dword ptr [EAX + EDX*0x8 + 0x64]
loader_00564cbc:
    FADDP ST(1), ST(0)
loader_00564cbe:
    FSTP dword ptr [EBP + -0x14]
loader_00564cc1:
    FLD dword ptr [EDI + 0x44]
loader_00564cc4:
    FLD ST(0)
loader_00564cc6:
    FMUL st(0), ST(2)
loader_00564cc8:
    FLD dword ptr [EDI + 0x48]
loader_00564ccb:
    FXCH ST(2)
loader_00564ccd:
    FMUL st(0), ST(4)
loader_00564ccf:
    FLD dword ptr [EBP + -0x28]
loader_00564cd2:
    FMUL ST(3), ST(0)
loader_00564cd4:
    FXCH ST(3)
loader_00564cd6:
    FADDP ST(2), ST(0)
loader_00564cd8:
    FLD dword ptr [EDI + 0x4c]
loader_00564cdb:
    FLD dword ptr [EBP + -0x34]
loader_00564cde:
    FMUL ST(1), ST(0)
loader_00564ce0:
    FXCH ST(1)
loader_00564ce2:
    FADDP ST(3), ST(0)
loader_00564ce4:
    FXCH ST(2)
loader_00564ce6:
    FSTP dword ptr [EBP - 0x154]
loader_00564cec:
    MOV EAX,dword ptr [EBP - 0x154]
loader_00564cf2:
    FLD dword ptr [EDI + 0x50]
loader_00564cf5:
    FMUL st(0), ST(4)
loader_00564cf7:
    FLD dword ptr [EDI + 0x54]
loader_00564cfa:
    FMUL st(0), ST(4)
loader_00564cfc:
    FADDP ST(1), ST(0)
loader_00564cfe:
    FLD dword ptr [EDI + 0x58]
loader_00564d01:
    FMUL st(0), ST(3)
loader_00564d03:
    FADDP ST(1), ST(0)
loader_00564d05:
    FSTP dword ptr [EBP - 0x148]
loader_00564d0b:
    FLD dword ptr [EDI + 0x5c]
loader_00564d0e:
    FMUL st(0), ST(4)
loader_00564d10:
    FLD dword ptr [EDI + 0x60]
loader_00564d13:
    FMUL st(0), ST(4)
loader_00564d15:
    FADDP ST(1), ST(0)
loader_00564d17:
    FLD dword ptr [EDI + 0x64]
loader_00564d1a:
    FMUL st(0), ST(3)
loader_00564d1c:
    FADDP ST(1), ST(0)
loader_00564d1e:
    FSTP dword ptr [EBP - 0x13c]
loader_00564d24:
    FLD dword ptr [EBP + -0x48]
loader_00564d27:
    FMUL ST(4), ST(0)
loader_00564d29:
    FXCH ST(4)
loader_00564d2b:
    FADDP ST(6), ST(0)
loader_00564d2d:
    FLD dword ptr [EBP + -0x44]
loader_00564d30:
    FMUL ST(3), ST(0)
loader_00564d32:
    FXCH ST(3)
loader_00564d34:
    FADDP ST(6), ST(0)
loader_00564d36:
    FLD dword ptr [EBP + -0x40]
loader_00564d39:
    FMUL ST(2), ST(0)
loader_00564d3b:
    FXCH ST(2)
loader_00564d3d:
    FADDP ST(6), ST(0)
loader_00564d3f:
    FXCH ST(5)
loader_00564d41:
    FSTP dword ptr [EBP - 0x130]
loader_00564d47:
    FLD dword ptr [EDI + 0x48]
loader_00564d4a:
    FLD dword ptr [EBP + -0x24]
loader_00564d4d:
    FMUL ST(1), ST(0)
loader_00564d4f:
    FXCH ST(1)
loader_00564d51:
    FADDP ST(6), ST(0)
loader_00564d53:
    FLD dword ptr [EDI + 0x4c]
loader_00564d56:
    FLD dword ptr [EBP + -0x1c]
loader_00564d59:
    FMUL ST(1), ST(0)
loader_00564d5b:
    FXCH ST(1)
loader_00564d5d:
    FADDP ST(7), ST(0)
loader_00564d5f:
    FXCH ST(6)
loader_00564d61:
    FSTP dword ptr [EBP - 0x150]
loader_00564d67:
    FLD dword ptr [EDI + 0x50]
loader_00564d6a:
    FMUL st(0), ST(5)
loader_00564d6c:
    FLD dword ptr [EDI + 0x54]
loader_00564d6f:
    FMUL st(0), ST(2)
loader_00564d71:
    FADDP ST(1), ST(0)
loader_00564d73:
    FLD dword ptr [EDI + 0x58]
loader_00564d76:
    FMUL st(0), ST(7)
loader_00564d78:
    FADDP ST(1), ST(0)
loader_00564d7a:
    FSTP dword ptr [EBP - 0x144]
loader_00564d80:
    FLD dword ptr [EDI + 0x5c]
loader_00564d83:
    FMUL st(0), ST(5)
loader_00564d85:
    FXCH ST(4)
loader_00564d87:
    FMUL ST(5), ST(0)
loader_00564d89:
    FLD dword ptr [EDI + 0x60]
loader_00564d8c:
    FMUL st(0), ST(2)
loader_00564d8e:
    FADDP ST(5), ST(0)
loader_00564d90:
    FLD dword ptr [EDI + 0x64]
loader_00564d93:
    FMUL st(0), ST(7)
loader_00564d95:
    FADDP ST(5), ST(0)
loader_00564d97:
    FXCH ST(4)
loader_00564d99:
    FSTP dword ptr [EBP - 0x138]
loader_00564d9f:
    FMUL st(0), ST(2)
loader_00564da1:
    FXCH ST(1)
loader_00564da3:
    FMUL ST(5), ST(0)
loader_00564da5:
    FLD dword ptr [EBP + -0x18]
loader_00564da8:
    FADDP ST(5), ST(0)
loader_00564daa:
    FXCH ST(1)
loader_00564dac:
    FADDP ST(4), ST(0)
loader_00564dae:
    FXCH ST(4)
loader_00564db0:
    FADDP ST(3), ST(0)
loader_00564db2:
    FXCH ST(2)
loader_00564db4:
    FSTP dword ptr [EBP - 0x12c]
loader_00564dba:
    FLD dword ptr [EDI + 0x44]
loader_00564dbd:
    FLD dword ptr [EBP + -0x38]
loader_00564dc0:
    FMUL ST(1), ST(0)
loader_00564dc2:
    FMUL ST(2), ST(0)
loader_00564dc4:
    FLD dword ptr [EDI + 0x48]
loader_00564dc7:
    FLD dword ptr [EBP + -0x20]
loader_00564dca:
    FMUL ST(1), ST(0)
loader_00564dcc:
    FXCH ST(1)
loader_00564dce:
    FADDP ST(3), ST(0)
loader_00564dd0:
    FMUL ST(4), ST(0)
loader_00564dd2:
    FLD dword ptr [EDI + 0x4c]
loader_00564dd5:
    FLD dword ptr [EBP + -0x3c]
loader_00564dd8:
    FMUL ST(1), ST(0)
loader_00564dda:
    FXCH ST(1)
loader_00564ddc:
    FADDP ST(4), ST(0)
loader_00564dde:
    FMUL ST(6), ST(0)
loader_00564de0:
    FXCH ST(3)
loader_00564de2:
    FSTP dword ptr [EBP - 0x14c]
loader_00564de8:
    FLD dword ptr [EDI + 0x50]
loader_00564deb:
    FMUL st(0), ST(2)
loader_00564ded:
    FLD dword ptr [EDI + 0x54]
loader_00564df0:
    FMUL st(0), ST(2)
loader_00564df2:
    FADDP ST(1), ST(0)
loader_00564df4:
    FLD dword ptr [EDI + 0x58]
loader_00564df7:
    FMUL st(0), ST(4)
loader_00564df9:
    FADDP ST(1), ST(0)
loader_00564dfb:
    FSTP dword ptr [EBP - 0x140]
loader_00564e01:
    FLD dword ptr [EDI + 0x5c]
loader_00564e04:
    FMULP ST(2), ST(0)
loader_00564e06:
    FLD dword ptr [EDI + 0x60]
loader_00564e09:
    FMULP ST(1), ST(0)
loader_00564e0b:
    FADDP ST(1), ST(0)
loader_00564e0d:
    FLD dword ptr [EDI + 0x64]
loader_00564e10:
    FMULP ST(2), ST(0)
loader_00564e12:
    FADDP ST(1), ST(0)
loader_00564e14:
    FSTP dword ptr [EBP - 0x134]
loader_00564e1a:
    FLD dword ptr [EBP + -0x14]
loader_00564e1d:
    FADDP ST(1), ST(0)
loader_00564e1f:
    FADDP ST(1), ST(0)
loader_00564e21:
    FADDP ST(1), ST(0)
loader_00564e23:
    FSTP dword ptr [EBP - 0x128]
loader_00564e29:
    MOV dword ptr [EDI + 0x14],EAX
loader_00564e2c:
    MOV EAX,dword ptr [EBP - 0x150]
loader_00564e32:
    MOV dword ptr [EDI + 0x18],EAX
loader_00564e35:
    MOV EAX,dword ptr [EBP - 0x14c]
loader_00564e3b:
    MOV dword ptr [EDI + 0x1c],EAX
loader_00564e3e:
    MOV EAX,dword ptr [EBP - 0x148]
loader_00564e44:
    MOV dword ptr [EDI + 0x20],EAX
loader_00564e47:
    MOV EAX,dword ptr [EBP - 0x144]
loader_00564e4d:
    MOV dword ptr [EDI + 0x24],EAX
loader_00564e50:
    MOV EAX,dword ptr [EBP - 0x140]
loader_00564e56:
    MOV dword ptr [EDI + 0x28],EAX
loader_00564e59:
    MOV EAX,dword ptr [EBP - 0x13c]
loader_00564e5f:
    MOV dword ptr [EDI + 0x2c],EAX
loader_00564e62:
    MOV EAX,dword ptr [EBP - 0x138]
loader_00564e68:
    MOV dword ptr [EDI + 0x30],EAX
loader_00564e6b:
    MOV EAX,dword ptr [EBP - 0x134]
loader_00564e71:
    MOV dword ptr [EDI + 0x34],EAX
loader_00564e74:
    MOV EAX,dword ptr [EBP - 0x130]
loader_00564e7a:
    MOV dword ptr [EDI + 0x38],EAX
loader_00564e7d:
    MOV EAX,dword ptr [EBP - 0x12c]
loader_00564e83:
    MOV dword ptr [EDI + 0x3c],EAX
loader_00564e86:
    MOV EAX,dword ptr [EBP - 0x128]
loader_00564e8c:
    MOV dword ptr [EDI + 0x40],EAX
loader_00564e8f:
    XOR EAX,EAX
loader_00564e91:
    MOV dword ptr [EDI + 0xd4],EAX
loader_00564e97:
    MOV byte ptr [EDI + 0x115],AL
loader_00564e9d:
    PUSH EAX
loader_00564e9e:
    PUSH offset loaderText009cb400
loader_00564ea3:
    CALL loaderBlockBool
loader_00564ea8:
    MOV EDX,dword ptr [EBP + 0x8]
loader_00564eab:
    MOV ECX,EBX
loader_00564ead:
    MOV byte ptr [EDX + 0x114],AL
loader_00564eb3:
    PUSH 0x0
loader_00564eb5:
    PUSH offset loaderText009dd2b0
loader_00564eba:
    CALL loaderBlockBool
loader_00564ebf:
    MOV EDX,dword ptr [EBP + 0x8]
loader_00564ec2:
    MOV ECX,EBX
loader_00564ec4:
    MOV byte ptr [EDX + 0x115],AL
loader_00564eca:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009317f4]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
loader_00564ed0:
    PUSH offset loaderText009ca984
loader_00564ed5:
    CALL loaderBlockReal
loader_00564eda:
    MOV EAX,dword ptr [EBP + 0x8]
loader_00564edd:
    MOV ECX,EBX
loader_00564edf:
    FSTP dword ptr [EAX + 0xbc]
loader_00564ee5:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal00931808]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
loader_00564eeb:
    PUSH offset loaderText009ca98c
loader_00564ef0:
    CALL loaderBlockReal
loader_00564ef5:
    MOV EAX,dword ptr [EBP + 0x8]
loader_00564ef8:
    MOV ECX,EBX
loader_00564efa:
    FSTP dword ptr [EAX + 0xdc]
loader_00564f00:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal0093180c]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
loader_00564f06:
    PUSH offset loaderText009ca998
loader_00564f0b:
    CALL loaderBlockReal
loader_00564f10:
    MOV EAX,dword ptr [EBP + 0x8]
loader_00564f13:
    MOV ECX,EBX
loader_00564f15:
    FSTP dword ptr [EAX + 0xe0]
loader_00564f1b:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009317fc]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
loader_00564f21:
    PUSH offset loaderText009ca9a4
loader_00564f26:
    CALL loaderBlockReal
loader_00564f2b:
    MOV EAX,dword ptr [EBP + 0x8]
loader_00564f2e:
    MOV ECX,EBX
loader_00564f30:
    FSTP dword ptr [EAX + 0xc4]
loader_00564f36:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal00931800]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
loader_00564f3c:
    PUSH offset loaderText009ca9ac
loader_00564f41:
    CALL loaderBlockReal
loader_00564f46:
    MOV EAX,dword ptr [EBP + 0x8]
loader_00564f49:
    MOV ECX,EBX
loader_00564f4b:
    FSTP dword ptr [EAX + 0xc8]
loader_00564f51:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal00931804]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
loader_00564f57:
    PUSH offset loaderText009ca9b4
loader_00564f5c:
    CALL loaderBlockReal
loader_00564f61:
    MOV EAX,dword ptr [EBP + 0x8]
loader_00564f64:
    ADD ESP,-0x8
loader_00564f67:
    MOV ECX,EBX
loader_00564f69:
    FSTP dword ptr [EAX + 0xd8]
loader_00564f6f:
    MOV dword ptr [ESP],offset loaderText009ca9bc
loader_00564f76:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal00931814]
    FLD dword ptr [EAX]
    POP EAX
loader_00564f7c:
    FDIV dword ptr [loaderConstant008fca18]
loader_00564f82:
    FSTP dword ptr [ESP + 0x4]
loader_00564f86:
    CALL loaderBlockReal
loader_00564f8b:
    FMUL dword ptr [loaderConstant008fca18]
loader_00564f91:
    MOV EAX,dword ptr [EBP + 0x8]
loader_00564f94:
    MOV ECX,EBX
loader_00564f96:
    FSTP dword ptr [EAX + 0xe4]
loader_00564f9c:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal00931810]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
loader_00564fa2:
    PUSH offset loaderText009ca9c8
loader_00564fa7:
    CALL loaderBlockReal
loader_00564fac:
    MOV ESI,dword ptr [EBP + 0x8]
loader_00564faf:
    MOV EDI,dword ptr [ESI + 0x88]
loader_00564fb5:
    MOV EDX,dword ptr [EBP + -0x4c]
loader_00564fb8:
    FSTP dword ptr [ESI + 0xc0]
loader_00564fbe:
    ADD EDI,EDI
loader_00564fc0:
    ADD EDI,EDI
loader_00564fc2:
    MOV dword ptr [ESI + 0x9c],0xff7fffff
loader_00564fcc:
    ADD EDI,EDI
loader_00564fce:
    MOV dword ptr [ESI + 0xa0],0x7f7fffff
loader_00564fd8:
    MOV ECX,dword ptr [EDX + 0x1c4]
loader_00564fde:
    MOV EDX,dword ptr [ESI + 0x84]
loader_00564fe4:
    ADD EDX,EDX
loader_00564fe6:
    ADD EDX,EDX
loader_00564fe8:
    ADD EDX,EDX
loader_00564fea:
    FLD dword ptr [ECX + EDI*0x8 + 0x20]
loader_00564fee:
    FSUB dword ptr [ECX + EDX*0x8 + 0x20]
loader_00564ff2:
    FLD dword ptr [ECX + EDI*0x8 + 0x24]
loader_00564ff6:
    FLD ST(1)
loader_00564ff8:
    FMUL st(0), ST(0)
loader_00564ffa:
    FXCH ST(1)
loader_00564ffc:
    FSUB dword ptr [ECX + EDX*0x8 + 0x24]
loader_00565000:
    FLD ST(0)
loader_00565002:
    FMUL st(0), ST(0)
loader_00565004:
    FLD dword ptr [ECX + EDI*0x8 + 0x28]
loader_00565008:
    FXCH ST(1)
loader_0056500a:
    FADDP ST(3), ST(0)
loader_0056500c:
    FSUB dword ptr [ECX + EDX*0x8 + 0x28]
loader_00565010:
    FLD ST(0)
loader_00565012:
    FMUL st(0), ST(0)
loader_00565014:
    FADDP ST(3), ST(0)
loader_00565016:
    FXCH ST(2)
loader_00565018:
    FSQRT
loader_0056501a:
    FCOM dword ptr [loaderConstant008fca10]
loader_00565020:
    FNSTSW AX
loader_00565022:
    SAHF
loader_00565023:
    JZ loader_00565273
loader_00565029:
    FDIV ST(3), ST(0)
loader_0056502b:
    FDIV ST(1), ST(0)
loader_0056502d:
    FDIVP ST(2), ST(0)
loader_0056502f:
    FLD dword ptr [EBP + -0x50]
loader_00565032:
    MOV EAX,dword ptr [EBP + 0x8]
loader_00565035:
    MOV EDI,dword ptr [EBP + -0x4c]
loader_00565038:
    FSUB dword ptr [ECX + EDX*0x8 + 0x20]
loader_0056503c:
    FMUL st(0), ST(3)
loader_0056503e:
    FLD dword ptr [EBP + -0x64]
loader_00565041:
    FSUB dword ptr [ECX + EDX*0x8 + 0x24]
loader_00565045:
    FLD dword ptr [EBP + -0x60]
loader_00565048:
    FXCH ST(1)
loader_0056504a:
    FMUL st(0), ST(3)
loader_0056504c:
    FADDP ST(2), ST(0)
loader_0056504e:
    FSUB dword ptr [ECX + EDX*0x8 + 0x28]
loader_00565052:
    FMUL st(0), ST(3)
loader_00565054:
    FADDP ST(1), ST(0)
loader_00565056:
    FSTP dword ptr [EAX + 0x9c]
loader_0056505c:
    MOV ESI,dword ptr [EDI + 0x1c4]
loader_00565062:
    MOV ECX,EBX
loader_00565064:
    FLD dword ptr [EBP + -0x54]
loader_00565067:
    FSUB dword ptr [ESI + EDX*0x8 + 0x20]
loader_0056506b:
    FLD dword ptr [EBP + -0x5c]
loader_0056506e:
    FXCH ST(1)
loader_00565070:
    FMUL st(0), ST(4)
loader_00565072:
    FXCH ST(1)
loader_00565074:
    FSUB dword ptr [ESI + EDX*0x8 + 0x24]
loader_00565078:
    FMUL st(0), ST(2)
loader_0056507a:
    FADDP ST(1), ST(0)
loader_0056507c:
    FLD dword ptr [EBP + -0x58]
loader_0056507f:
    FSUB dword ptr [ESI + EDX*0x8 + 0x28]
loader_00565083:
    FMUL st(0), ST(3)
loader_00565085:
    FADDP ST(1), ST(0)
loader_00565087:
    MOV ESI,dword ptr [EAX + 0x7c]
loader_0056508a:
    FSTP dword ptr [EAX + 0xa0]
loader_00565090:
    MOV EDI,dword ptr [EDI + 0x1c4]
loader_00565096:
    ADD ESI,ESI
loader_00565098:
    ADD ESI,ESI
loader_0056509a:
    ADD ESI,ESI
loader_0056509c:
    FLD dword ptr [EDI + ESI*0x8 + 0x20]
loader_005650a0:
    FSUB dword ptr [EDI + EDX*0x8 + 0x20]
loader_005650a4:
    FLD dword ptr [EDI + ESI*0x8 + 0x24]
loader_005650a8:
    FXCH ST(4)
loader_005650aa:
    FMULP ST(1), ST(0)
loader_005650ac:
    FXCH ST(3)
loader_005650ae:
    FSUB dword ptr [EDI + EDX*0x8 + 0x24]
loader_005650b2:
    FMULP ST(1), ST(0)
loader_005650b4:
    FADDP ST(2), ST(0)
loader_005650b6:
    FLD dword ptr [EDI + ESI*0x8 + 0x28]
loader_005650ba:
    FSUB dword ptr [EDI + EDX*0x8 + 0x28]
loader_005650be:
    FMULP ST(1), ST(0)
loader_005650c0:
    FADDP ST(1), ST(0)
loader_005650c2:
    XOR EDX,EDX
loader_005650c4:
    FSTP dword ptr [EAX + 0x98]
loader_005650ca:
    PUSH EDX
loader_005650cb:
    PUSH offset loaderText009ca9d4
loader_005650d0:
    CALL loaderBlockReal
loader_005650d5:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009317f8]
    FLD dword ptr [EAX]
    POP EAX
loader_005650db:
    FADDP ST(1), ST(0)
loader_005650dd:
    MOV EDX,dword ptr [EBP + 0x8]
loader_005650e0:
    FADD dword ptr [EDX + 0x98]
loader_005650e6:
    MOV EDI,dword ptr [EDX + 0x9c]
loader_005650ec:
    MOV ESI,dword ptr [EDX + 0xa0]
loader_005650f2:
    FSTP dword ptr [EDX + 0x98]
loader_005650f8:
    FLD dword ptr [EDX + 0x9c]
loader_005650fe:
    FCOMP dword ptr [EDX + 0xa0]
loader_00565104:
    FNSTSW AX
loader_00565106:
    SAHF
loader_00565107:
    JBE loader_00565118
loader_00565109:
    MOV EAX,dword ptr [EBP + 0x8]
loader_0056510c:
    MOV dword ptr [EAX + 0x9c],ESI
loader_00565112:
    MOV dword ptr [EAX + 0xa0],EDI
loader_00565118:
    MOV EAX,dword ptr [EBP + 0x8]
loader_0056511b:
    MOV ECX,EBX
loader_0056511d:
    MOV dword ptr [EAX + 0xcc],0x0
loader_00565127:
    PUSH 0x3f333333
loader_0056512c:
    PUSH offset loaderText009dd218
loader_00565131:
    CALL loaderBlockReal
loader_00565136:
    FMUL dword ptr [loaderConstant008fca28]
loader_0056513c:
    MOV EAX,dword ptr [EBP + 0x8]
loader_0056513f:
    XOR EDX,EDX
loader_00565141:
    FSTP dword ptr [EAX + 0xe8]
loader_00565147:
    MOV ECX,EBX
loader_00565149:
    MOV dword ptr [EBP + -0x78],EDX
loader_0056514c:
    PUSH EDX
loader_0056514d:
    PUSH offset loaderText009dd2b8
loader_00565152:
    CALL loaderBlockInteger
loader_00565157:
    MOV dword ptr [EBP + -0x7c],0x0
loader_0056515e:
    MOV dword ptr [EBP + -0x4],0x0
loader_00565165:
    TEST EAX,EAX
loader_00565167:
    JNZ loader_00565175
loader_00565169:
    ADD dword ptr [EBP + -0x4c],0x654
loader_00565170:
    MOV ECX,dword ptr [EBP + -0x78]
loader_00565173:
    JMP loader_005651a0
loader_00565175:
    MOV EAX,dword ptr [EBP + -0x4c]
loader_00565178:
    MOV ECX,dword ptr [EAX + 0xa50]
loader_0056517e:
    TEST ECX,ECX
loader_00565180:
    MOV dword ptr [EBP + -0x80],ECX
loader_00565183:
    JZ loader_0056518a
loader_00565185:
    CALL loaderAddReference
loader_0056518a:
    MOV ECX,0x1
loader_0056518f:
    MOV EAX,0x1
loader_00565194:
    LEA EDX,[EBP + -0x80]
loader_00565197:
    MOV dword ptr [EBP + -0x78],EAX
loader_0056519a:
    MOV dword ptr [EBP + -0x7c],EAX
loader_0056519d:
    MOV dword ptr [EBP + -0x4c],EDX
loader_005651a0:
    MOV EAX,dword ptr [EBP + -0x4c]
loader_005651a3:
    MOV EDX,dword ptr [EAX]
loader_005651a5:
    MOV dword ptr [EBP + -0x68],EDX
loader_005651a8:
    MOV dword ptr [EBP + -0x4],0xffffffff
loader_005651af:
    TEST ECX,ECX
loader_005651b1:
    JZ loader_005651c6
loader_005651b3:
    MOV ECX,dword ptr [EBP + -0x80]
loader_005651b6:
    TEST ECX,ECX
loader_005651b8:
    MOV dword ptr [EBP + -0x80],0x0
loader_005651bf:
    JZ loader_005651c6
loader_005651c1:
    CALL loaderReleaseReference
loader_005651c6:
    MOV EAX,dword ptr [EBP + -0x68]
loader_005651c9:
    TEST EAX,EAX
loader_005651cb:
    JZ loader_00565218
loader_005651cd:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009b6a30]
    MOV ECX,dword ptr [EAX]
    POP EAX
loader_005651d3:
    MOV dword ptr [EBP - 0x84],ECX
loader_005651d9:
    MOV EAX,dword ptr [ECX]
loader_005651db:
    PUSH 0xa4
loader_005651e0:
    CALL dword ptr [EAX + 0x10]
loader_005651e3:
    MOV dword ptr [EBP + -0x4c],EAX
loader_005651e6:
    TEST EAX,EAX
loader_005651e8:
    MOV dword ptr [EBP - 0x88],EAX
loader_005651ee:
    JZ loader_0056526c
loader_005651f0:
    MOV dword ptr [EBP + -0x4],0x1
loader_005651f7:
    MOV EAX,dword ptr [EBP + -0x68]
loader_005651fa:
    MOV ECX,dword ptr [EBP + -0x4c]
loader_005651fd:
    PUSH EAX
loader_005651fe:
    CALL loaderConstructScene
loader_00565203:
    MOV dword ptr [EBP + -0x4],0xffffffff
loader_0056520a:
    MOV EAX,dword ptr [EBP + -0x4c]
loader_0056520d:
    MOV EDX,dword ptr [EBP + 0x8]
loader_00565210:
    MOV dword ptr [EDX + 0x128],EAX
loader_00565216:
    JMP loader_00565224
loader_00565218:
    MOV EAX,dword ptr [EBP + 0x8]
loader_0056521b:
    MOV EDX,dword ptr [EAX + 0x128]
loader_00565221:
    MOV dword ptr [EBP + -0x4c],EDX
loader_00565224:
    MOV EAX,dword ptr [EBP + -0x4c]
loader_00565227:
    TEST EAX,EAX
loader_00565229:
    JZ loader_00565253
loader_0056522b:
    PUSH offset loaderText009c9ca4
loader_00565230:
    MOV ECX,EAX
loader_00565232:
    CALL loaderFindSceneNode
loader_00565237:
    MOV EDX,dword ptr [EBP + 0x8]
loader_0056523a:
    MOV ECX,dword ptr [EDX + 0x128]
loader_00565240:
    MOV dword ptr [EDX + 0x74],EAX
loader_00565243:
    PUSH offset loaderText009dd1cc
loader_00565248:
    CALL loaderFindSceneNode
loader_0056524d:
    MOV EDX,dword ptr [EBP + 0x8]
loader_00565250:
    MOV dword ptr [EDX + 0x78],EAX
loader_00565253:
    MOV EDI,dword ptr [EBP + -0x74]
loader_00565256:
    MOV ESI,dword ptr [EBP + -0x70]
loader_00565259:
    MOV EBX,dword ptr [EBP + -0x6c]
loader_0056525c:
    MOV ECX,dword ptr [EBP + -0xc]
loader_0056525f:
    MOV dword ptr FS:[0x0],ECX
loader_00565266:
    MOV ESP,EBP
loader_00565268:
    POP EBP
loader_00565269:
    RET 0xc
loader_0056526c:
    XOR EAX,EAX
loader_0056526e:
    MOV dword ptr [EBP + -0x4c],EAX
loader_00565271:
    JMP loader_0056520a
loader_00565273:
    FSTP ST(3)
loader_00565275:
    FSTP ST(1)
loader_00565277:
    FSTP ST(0)
loader_00565279:
    FSTP ST(0)
loader_0056527b:
    FLD dword ptr [loaderConstant008fca10]
loader_00565281:
    FLD dword ptr [loaderConstant008fca10]
loader_00565287:
    FLD dword ptr [loaderConstant008fca10]
loader_0056528d:
    FXCH ST(1)
loader_0056528f:
    JMP loader_0056502f
loader_00565294:
    MOV EAX,dword ptr [EBP + 0x8]
loader_00565297:
    CMP dword ptr [EAX + 0x4],0x0
loader_0056529b:
    JLE loader_005652ac
loader_0056529d:
    MOV EAX,dword ptr [EBP + 0x8]
loader_005652a0:
    MOV ESI,dword ptr [EAX + 0xc]
loader_005652a3:
    MOV dword ptr [EAX + 0x8],0x1
loader_005652aa:
    JMP loader_005652e5
loader_005652ac:
    MOV EAX,dword ptr [EBP + 0x8]
loader_005652af:
    MOV ECX,dword ptr [EAX + 0x10]
loader_005652b2:
    MOV EDX,dword ptr [ECX]
loader_005652b4:
    MOV dword ptr [EBP + -0x68],ECX
loader_005652b7:
    PUSH 0x1
loader_005652b9:
    PUSH dword ptr [EAX + 0xc]
loader_005652bc:
    CALL dword ptr [EDX + 0x20]
loader_005652bf:
    MOV ESI,EAX
loader_005652c1:
    MOV ECX,dword ptr [EBP + -0x68]
loader_005652c4:
    MOV EDX,dword ptr [ECX]
loader_005652c6:
    PUSH ESI
loader_005652c7:
    CALL dword ptr [EDX + 0x8]
loader_005652ca:
    TEST ESI,ESI
loader_005652cc:
    JZ loader_0056498c
loader_005652d2:
    MOV EDX,dword ptr [EBP + 0x8]
loader_005652d5:
    SHR EAX,0x0
loader_005652d8:
    MOV dword ptr [EDX + 0x8],0x1
loader_005652df:
    MOV dword ptr [EDX + 0x4],EAX
loader_005652e2:
    MOV dword ptr [EDX + 0xc],ESI
loader_005652e5:
    MOV byte ptr [ESI],0x0
loader_005652e8:
    JMP loader_0056498c
