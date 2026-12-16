// Native helper_relative, source-only transcription from output/garage_vehicle_constructor_dependencies.
native_0055e916:
    FLD dword ptr [EBP - 0xcc]
native_0055e91c:
    MOV EAX,dword ptr [EBP + -0x40]
native_0055e91f:
    MOV EDI,dword ptr [EBP + -0x54]
native_0055e922:
    FSUB dword ptr [EAX + 0xa40]
native_0055e928:
    MOV EDX,dword ptr [EBP + -0x44]
native_0055e92b:
    FLD dword ptr [EBP - 0xc8]
native_0055e931:
    FSUB dword ptr [EAX + 0xa44]
native_0055e937:
    FLD dword ptr [EBP - 0xc4]
native_0055e93d:
    FSUB dword ptr [EAX + 0xa48]
native_0055e943:
    FXCH ST(2)
native_0055e945:
    FSTP dword ptr [EBP + -0x6c]
native_0055e948:
    FSTP dword ptr [EBP + -0x68]
native_0055e94b:
    FSTP dword ptr [EBP + -0x64]
native_0055e94e:
    MOV ECX,dword ptr [EBP + -0x6c]
native_0055e951:
    MOV dword ptr [EDI + 0x54],ECX
native_0055e954:
    MOV EBX,dword ptr [EBP + -0x68]
native_0055e957:
    MOV dword ptr [EDI + 0x58],EBX
native_0055e95a:
    MOV ESI,dword ptr [EBP + -0x64]
native_0055e95d:
    MOV dword ptr [EDI + 0x5c],ESI
native_0055e960:
    LEA ESI,[EAX + 0x48c]
native_0055e966:
    FLD dword ptr [EDX + 0x50]
native_0055e969:
    FLD dword ptr [EDX + 0x40]
native_0055e96c:
    FMUL st(0), ST(1)
native_0055e96e:
    FST dword ptr [EBP + -0x3c]
native_0055e971:
    FLD dword ptr [EDX + 0x44]
native_0055e974:
    FLD ST(0)
native_0055e976:
    FMUL dword ptr [EDX + 0x54]
native_0055e979:
    FST dword ptr [EBP + -0x38]
native_0055e97c:
    FLD dword ptr [EDX + 0x4c]
native_0055e97f:
    FLD ST(0)
native_0055e981:
    FMUL dword ptr [EDX + 0x5c]
native_0055e984:
    FST dword ptr [EBP + -0x34]
native_0055e987:
    FLD dword ptr [EDX + 0x60]
native_0055e98a:
    FMULP ST(5), ST(0)
native_0055e98c:
    FLD dword ptr [EDX + 0x58]
native_0055e98f:
    FLD ST(0)
native_0055e991:
    FMULP ST(4), ST(0)
native_0055e993:
    FXCH ST(3)
native_0055e995:
    FADDP ST(5), ST(0)
native_0055e997:
    FLD dword ptr [EDX + 0x48]
native_0055e99a:
    FLD ST(0)
native_0055e99c:
    FMULP ST(2), ST(0)
native_0055e99e:
    FXCH ST(1)
native_0055e9a0:
    FADDP ST(5), ST(0)
native_0055e9a2:
    FMUL st(0), ST(5)
native_0055e9a4:
    FMULP ST(2), ST(0)
native_0055e9a6:
    FXCH ST(1)
native_0055e9a8:
    FSUBP ST(3), ST(0)
native_0055e9aa:
    FLD ST(1)
native_0055e9ac:
    FMULP ST(1), ST(0)
native_0055e9ae:
    FLD dword ptr [EDX + 0x60]
native_0055e9b1:
    FMUL ST(1), ST(0)
native_0055e9b3:
    FXCH ST(1)
native_0055e9b5:
    FSUBP ST(3), ST(0)
native_0055e9b7:
    FLD dword ptr [EDX + 0x54]
native_0055e9ba:
    FLD ST(0)
native_0055e9bc:
    FLD ST(5)
native_0055e9be:
    FLD dword ptr [EDX + 0x5c]
native_0055e9c1:
    FMUL ST(2), ST(0)
native_0055e9c3:
    FXCH ST(1)
native_0055e9c5:
    FMUL st(0), ST(4)
native_0055e9c7:
    FXCH ST(2)
native_0055e9c9:
    FMUL dword ptr [EDX + 0x40]
native_0055e9cc:
    FSUBP ST(6), ST(0)
native_0055e9ce:
    FLD ST(0)
native_0055e9d0:
    FMUL st(0), ST(3)
native_0055e9d2:
    FSUBP ST(2), ST(0)
native_0055e9d4:
    FXCH ST(1)
native_0055e9d6:
    FDIV st(0), ST(5)
native_0055e9d8:
    FSTP dword ptr [EBP + -0x30]
native_0055e9db:
    FXCH ST(3)
native_0055e9dd:
    FCHS
native_0055e9df:
    FMUL st(0), ST(2)
native_0055e9e1:
    FLD dword ptr [EDX + 0x48]
native_0055e9e4:
    FMUL ST(4), ST(0)
native_0055e9e6:
    FXCH ST(4)
native_0055e9e8:
    FADDP ST(1), ST(0)
native_0055e9ea:
    FDIV st(0), ST(4)
native_0055e9ec:
    FXCH ST(3)
native_0055e9ee:
    FMUL ST(5), ST(0)
native_0055e9f0:
    FXCH ST(3)
native_0055e9f2:
    FSTP dword ptr [EBP + -0x2c]
native_0055e9f5:
    FLD dword ptr [EBP + -0x38]
native_0055e9f8:
    FSUBRP ST(5), ST(0)
native_0055e9fa:
    FXCH ST(3)
native_0055e9fc:
    FDIV ST(4), ST(0)
native_0055e9fe:
    FXCH ST(4)
native_0055ea00:
    FSTP dword ptr [EBP + -0x38]
native_0055ea03:
    FLD dword ptr [EDX + 0x4c]
native_0055ea06:
    FLD ST(0)
native_0055ea08:
    FCHS
native_0055ea0a:
    FMUL st(0), ST(2)
native_0055ea0c:
    FLD dword ptr [EDX + 0x58]
native_0055ea0f:
    FLD ST(0)
native_0055ea11:
    FMUL st(0), ST(6)
native_0055ea13:
    FADDP ST(2), ST(0)
native_0055ea15:
    FXCH ST(1)
native_0055ea17:
    FDIV st(0), ST(6)
native_0055ea19:
    FSTP dword ptr [EBP + -0x28]
native_0055ea1c:
    FLD ST(0)
native_0055ea1e:
    FMUL st(0), ST(4)
native_0055ea20:
    FLD dword ptr [EDX + 0x40]
native_0055ea23:
    FMUL ST(4), ST(0)
native_0055ea25:
    FXCH ST(1)
native_0055ea27:
    FSUBP ST(4), ST(0)
native_0055ea29:
    FXCH ST(3)
native_0055ea2b:
    FDIV st(0), ST(6)
native_0055ea2d:
    FXCH ST(3)
native_0055ea2f:
    FCHS
native_0055ea31:
    FMUL ST(5), ST(0)
native_0055ea33:
    FXCH ST(3)
native_0055ea35:
    FST dword ptr [EBP + -0x24]
native_0055ea38:
    FXCH ST(2)
native_0055ea3a:
    FMUL ST(4), ST(0)
native_0055ea3c:
    FXCH ST(4)
native_0055ea3e:
    FADDP ST(5), ST(0)
native_0055ea40:
    FXCH ST(4)
native_0055ea42:
    FDIV st(0), ST(5)
native_0055ea44:
    FSTP dword ptr [EBP + -0x20]
native_0055ea47:
    FLD dword ptr [EDX + 0x50]
native_0055ea4a:
    FMUL st(0), ST(4)
native_0055ea4c:
    FLD dword ptr [EBP + -0x34]
native_0055ea4f:
    FSUBRP ST(1), ST(0)
native_0055ea51:
    FDIV st(0), ST(5)
native_0055ea53:
    FST dword ptr [EBP + -0x34]
native_0055ea56:
    FXCH ST(2)
native_0055ea58:
    FMUL dword ptr [EDX + 0x5c]
native_0055ea5b:
    FLD dword ptr [EDX + 0x44]
native_0055ea5e:
    FMUL ST(5), ST(0)
native_0055ea60:
    FXCH ST(5)
native_0055ea62:
    FADDP ST(1), ST(0)
native_0055ea64:
    FDIV st(0), ST(5)
native_0055ea66:
    FXCH ST(4)
native_0055ea68:
    FMULP ST(3), ST(0)
native_0055ea6a:
    FXCH ST(3)
native_0055ea6c:
    FST dword ptr [EBP + -0x1c]
native_0055ea6f:
    FLD dword ptr [EBP + -0x3c]
native_0055ea72:
    FSUBRP ST(3), ST(0)
native_0055ea74:
    FXCH ST(4)
native_0055ea76:
    FDIVP ST(2), ST(0)
native_0055ea78:
    FXCH ST(1)
native_0055ea7a:
    FST dword ptr [EBP + -0x3c]
native_0055ea7d:
    FLD dword ptr [EDX + 0x6c]
native_0055ea80:
    FCHS
native_0055ea82:
    FLD ST(0)
native_0055ea84:
    FMULP ST(3), ST(0)
native_0055ea86:
    FLD dword ptr [EDX + 0x68]
native_0055ea89:
    FCHS
native_0055ea8b:
    FLD ST(0)
native_0055ea8d:
    FMUL dword ptr [EBP + -0x28]
native_0055ea90:
    FADDP ST(4), ST(0)
native_0055ea92:
    FLD dword ptr [EBP + -0x30]
native_0055ea95:
    FLD ST(0)
native_0055ea97:
    FCHS
native_0055ea99:
    FMUL dword ptr [EDX + 0x64]
native_0055ea9c:
    FADDP ST(5), ST(0)
native_0055ea9e:
    FLD ST(2)
native_0055eaa0:
    FMULP ST(7), ST(0)
native_0055eaa2:
    FLD ST(1)
native_0055eaa4:
    FMULP ST(6), ST(0)
native_0055eaa6:
    FXCH ST(5)
native_0055eaa8:
    FADDP ST(6), ST(0)
native_0055eaaa:
    FXCH ST(2)
native_0055eaac:
    FMULP ST(1), ST(0)
native_0055eaae:
    FLD dword ptr [EBP + -0x2c]
native_0055eab1:
    FLD ST(0)
native_0055eab3:
    FCHS
native_0055eab5:
    FMUL dword ptr [EDX + 0x64]
native_0055eab8:
    FADDP ST(6), ST(0)
native_0055eaba:
    FXCH ST(5)
native_0055eabc:
    FSTP dword ptr [EBP + -0x18]
native_0055eabf:
    FXCH ST(1)
native_0055eac1:
    FMUL dword ptr [EBP + -0x20]
native_0055eac4:
    FADDP ST(1), ST(0)
native_0055eac6:
    FLD dword ptr [EBP + -0x38]
native_0055eac9:
    FCHS
native_0055eacb:
    FMUL dword ptr [EDX + 0x64]
native_0055eace:
    FADDP ST(1), ST(0)
native_0055ead0:
    MOV EDX,dword ptr [EBP + -0x54]
native_0055ead3:
    FSTP dword ptr [EBP + -0x14]
native_0055ead6:
    FLD dword ptr [EDX + 0x30]
native_0055ead9:
    FLD ST(0)
native_0055eadb:
    FMUL st(0), ST(3)
native_0055eadd:
    FLD dword ptr [EDX + 0x34]
native_0055eae0:
    FXCH ST(2)
native_0055eae2:
    FMUL st(0), ST(5)
native_0055eae4:
    FLD dword ptr [EBP + -0x28]
native_0055eae7:
    FMUL ST(3), ST(0)
native_0055eae9:
    FXCH ST(3)
native_0055eaeb:
    FADDP ST(2), ST(0)
native_0055eaed:
    FLD dword ptr [EDX + 0x38]
native_0055eaf0:
    FLD dword ptr [EBP + -0x34]
native_0055eaf3:
    FMUL ST(1), ST(0)
native_0055eaf5:
    FXCH ST(1)
native_0055eaf7:
    FADDP ST(3), ST(0)
native_0055eaf9:
    FXCH ST(2)
native_0055eafb:
    FSTP dword ptr [EBP - 0xfc]
native_0055eb01:
    MOV ECX,dword ptr [EBP - 0xfc]
native_0055eb07:
    FLD dword ptr [EDX + 0x3c]
native_0055eb0a:
    FMUL st(0), ST(5)
native_0055eb0c:
    FLD dword ptr [EDX + 0x40]
native_0055eb0f:
    FMUL st(0), ST(4)
native_0055eb11:
    FADDP ST(1), ST(0)
native_0055eb13:
    FLD dword ptr [EDX + 0x44]
native_0055eb16:
    FMUL st(0), ST(3)
native_0055eb18:
    FADDP ST(1), ST(0)
native_0055eb1a:
    FSTP dword ptr [EBP - 0xf0]
native_0055eb20:
    FLD dword ptr [EDX + 0x48]
native_0055eb23:
    FMUL st(0), ST(5)
native_0055eb25:
    FLD dword ptr [EDX + 0x4c]
native_0055eb28:
    FMUL st(0), ST(4)
native_0055eb2a:
    FADDP ST(1), ST(0)
native_0055eb2c:
    FLD dword ptr [EDX + 0x50]
native_0055eb2f:
    FMUL st(0), ST(3)
native_0055eb31:
    FADDP ST(1), ST(0)
native_0055eb33:
    FSTP dword ptr [EBP - 0xe4]
native_0055eb39:
    FLD dword ptr [EDX + 0x54]
native_0055eb3c:
    FLD dword ptr [EDX + 0x5c]
native_0055eb3f:
    FXCH ST(1)
native_0055eb41:
    FMUL ST(6), ST(0)
native_0055eb43:
    FXCH ST(6)
native_0055eb45:
    FADDP ST(5), ST(0)
native_0055eb47:
    FLD dword ptr [EDX + 0x58]
native_0055eb4a:
    FMUL ST(4), ST(0)
native_0055eb4c:
    FXCH ST(4)
native_0055eb4e:
    FADDP ST(5), ST(0)
native_0055eb50:
    FMUL ST(2), ST(0)
native_0055eb52:
    FXCH ST(2)
native_0055eb54:
    FADDP ST(4), ST(0)
native_0055eb56:
    FXCH ST(3)
native_0055eb58:
    FSTP dword ptr [EBP - 0xd8]
native_0055eb5e:
    FLD dword ptr [EDX + 0x34]
native_0055eb61:
    FLD dword ptr [EBP + -0x24]
native_0055eb64:
    FMUL ST(1), ST(0)
native_0055eb66:
    FXCH ST(1)
native_0055eb68:
    FADDP ST(4), ST(0)
native_0055eb6a:
    FLD dword ptr [EDX + 0x38]
native_0055eb6d:
    FLD dword ptr [EBP + -0x1c]
native_0055eb70:
    FMUL ST(1), ST(0)
native_0055eb72:
    FXCH ST(1)
native_0055eb74:
    FADDP ST(5), ST(0)
native_0055eb76:
    FXCH ST(4)
native_0055eb78:
    FSTP dword ptr [EBP - 0xf8]
native_0055eb7e:
    FLD dword ptr [EDX + 0x3c]
native_0055eb81:
    FMUL st(0), ST(6)
native_0055eb83:
    FLD dword ptr [EDX + 0x40]
native_0055eb86:
    FMUL st(0), ST(2)
native_0055eb88:
    FADDP ST(1), ST(0)
native_0055eb8a:
    FLD dword ptr [EDX + 0x44]
native_0055eb8d:
    FMUL st(0), ST(5)
native_0055eb8f:
    FADDP ST(1), ST(0)
native_0055eb91:
    FSTP dword ptr [EBP - 0xec]
native_0055eb97:
    FLD dword ptr [EDX + 0x48]
native_0055eb9a:
    FMUL st(0), ST(6)
native_0055eb9c:
    FXCH ST(5)
native_0055eb9e:
    FMUL ST(6), ST(0)
native_0055eba0:
    FLD dword ptr [EDX + 0x4c]
native_0055eba3:
    FMUL st(0), ST(2)
native_0055eba5:
    FADDP ST(6), ST(0)
native_0055eba7:
    FLD dword ptr [EDX + 0x50]
native_0055ebaa:
    FMUL st(0), ST(5)
native_0055ebac:
    FADDP ST(6), ST(0)
native_0055ebae:
    FXCH ST(5)
native_0055ebb0:
    FSTP dword ptr [EBP - 0xe0]
native_0055ebb6:
    FMUL st(0), ST(2)
native_0055ebb8:
    FXCH ST(1)
native_0055ebba:
    FMUL ST(3), ST(0)
native_0055ebbc:
    FLD dword ptr [EBP + -0x18]
native_0055ebbf:
    FADDP ST(6), ST(0)
native_0055ebc1:
    FXCH ST(1)
native_0055ebc3:
    FADDP ST(5), ST(0)
native_0055ebc5:
    FXCH ST(2)
native_0055ebc7:
    FADDP ST(4), ST(0)
native_0055ebc9:
    FXCH ST(3)
native_0055ebcb:
    FSTP dword ptr [EBP - 0xd4]
native_0055ebd1:
    FLD dword ptr [EDX + 0x30]
native_0055ebd4:
    FLD dword ptr [EBP + -0x38]
native_0055ebd7:
    FMUL ST(1), ST(0)
native_0055ebd9:
    FMUL ST(3), ST(0)
native_0055ebdb:
    FLD dword ptr [EDX + 0x34]
native_0055ebde:
    FLD dword ptr [EBP + -0x20]
native_0055ebe1:
    FMUL ST(1), ST(0)
native_0055ebe3:
    FXCH ST(1)
native_0055ebe5:
    FADDP ST(3), ST(0)
native_0055ebe7:
    FMUL ST(5), ST(0)
native_0055ebe9:
    FLD dword ptr [EDX + 0x38]
native_0055ebec:
    FLD dword ptr [EBP + -0x3c]
native_0055ebef:
    FMUL ST(1), ST(0)
native_0055ebf1:
    FXCH ST(1)
native_0055ebf3:
    FADDP ST(4), ST(0)
native_0055ebf5:
    FMUL ST(4), ST(0)
native_0055ebf7:
    FXCH ST(3)
native_0055ebf9:
    FSTP dword ptr [EBP - 0xf4]
native_0055ebff:
    FLD dword ptr [EDX + 0x3c]
native_0055ec02:
    FMUL st(0), ST(2)
native_0055ec04:
    FLD dword ptr [EDX + 0x40]
native_0055ec07:
    FMUL st(0), ST(2)
native_0055ec09:
    FADDP ST(1), ST(0)
native_0055ec0b:
    FLD dword ptr [EDX + 0x44]
native_0055ec0e:
    FMUL st(0), ST(4)
native_0055ec10:
    FADDP ST(1), ST(0)
native_0055ec12:
    FSTP dword ptr [EBP - 0xe8]
native_0055ec18:
    FLD dword ptr [EDX + 0x48]
native_0055ec1b:
    FMULP ST(2), ST(0)
native_0055ec1d:
    FLD dword ptr [EDX + 0x4c]
native_0055ec20:
    FMULP ST(1), ST(0)
native_0055ec22:
    FADDP ST(1), ST(0)
native_0055ec24:
    FLD dword ptr [EDX + 0x50]
native_0055ec27:
    FMULP ST(2), ST(0)
native_0055ec29:
    FADDP ST(1), ST(0)
native_0055ec2b:
    FSTP dword ptr [EBP - 0xdc]
native_0055ec31:
    FLD dword ptr [EBP + -0x14]
native_0055ec34:
    FADDP ST(2), ST(0)
native_0055ec36:
    FXCH ST(2)
native_0055ec38:
    FADDP ST(1), ST(0)
native_0055ec3a:
    FADDP ST(1), ST(0)
native_0055ec3c:
    FSTP dword ptr [EBP - 0xd0]
native_0055ec42:
    MOV dword ptr [EDX],ECX
native_0055ec44:
    MOV ECX,dword ptr [EBP - 0xf8]
native_0055ec4a:
    MOV dword ptr [EDX + 0x4],ECX
native_0055ec4d:
    MOV ECX,dword ptr [EBP - 0xf4]
native_0055ec53:
    MOV dword ptr [EDX + 0x8],ECX
native_0055ec56:
    MOV ECX,dword ptr [EBP - 0xf0]
native_0055ec5c:
    MOV dword ptr [EDX + 0xc],ECX
native_0055ec5f:
    MOV ECX,dword ptr [EBP - 0xec]
native_0055ec65:
    MOV dword ptr [EDX + 0x10],ECX
native_0055ec68:
    MOV ECX,dword ptr [EBP - 0xe8]
native_0055ec6e:
    MOV dword ptr [EDX + 0x14],ECX
native_0055ec71:
    MOV ECX,dword ptr [EBP - 0xe4]
native_0055ec77:
    MOV dword ptr [EDX + 0x18],ECX
native_0055ec7a:
    MOV ECX,dword ptr [EBP - 0xe0]
native_0055ec80:
    MOV dword ptr [EDX + 0x1c],ECX
native_0055ec83:
    MOV ECX,dword ptr [EBP - 0xdc]
native_0055ec89:
    MOV dword ptr [EDX + 0x20],ECX
native_0055ec8c:
    MOV ECX,dword ptr [EBP - 0xd8]
native_0055ec92:
    MOV dword ptr [EDX + 0x24],ECX
native_0055ec95:
    MOV ECX,dword ptr [EBP - 0xd4]
native_0055ec9b:
    MOV dword ptr [EDX + 0x28],ECX
native_0055ec9e:
    MOV ECX,dword ptr [EBP - 0xd0]
native_0055eca4:
    MOV dword ptr [EDX + 0x2c],ECX
