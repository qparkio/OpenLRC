//Native 00711754 from output/garage_animation_script_and_ground_distance; complete source body and original ownership.
script_00711754:
    PUSH EBP
script_00711755:
    MOV EBP,ESP
script_00711757:
    PUSH -0x1
script_00711759:
    PUSH offset lrcTextureScriptHandler00711754
script_0071175e:
    MOV EAX,FS:[0x0]
script_00711764:
    PUSH EAX
script_00711765:
    MOV dword ptr FS:[0x0],ESP
script_0071176c:
    SUB ESP,0x2c
script_0071176f:
    MOV dword ptr [EBP + -0x10],ESP
script_00711772:
    MOV dword ptr [EBP + -0x1c],EDI
script_00711775:
    MOV dword ptr [EBP + -0x18],ESI
script_00711778:
    MOV dword ptr [EBP + -0x14],EBX
script_0071177b:
    MOV dword ptr [EBP + -0x20],ECX
script_0071177e:
    PUSH 0x0
script_00711780:
    CALL scriptNative0071d388
script_00711785:
    MOV dword ptr [EBP + -0x4],0x0
script_0071178c:
    MOV ECX,dword ptr [EBP + -0x20]
script_0071178f:
    MOV dword ptr [ECX],offset scriptTextureMethods
script_00711795:
    ADD ECX,0xa8
script_0071179b:
    PUSH 0x0
script_0071179d:
    CALL scriptNative0071c008
script_007117a2:
    MOV dword ptr [EBP + -0x4],0x1
script_007117a9:
    MOV ECX,dword ptr [EBP + -0x20]
script_007117ac:
    LEA EAX,[ECX + 0xdc]
script_007117b2:
    PUSH ECX
    MOV ECX,dword ptr [scriptGlobal009b6a34]
    MOV EDX,dword ptr [ECX]
    POP ECX
script_007117b8:
    MOV dword ptr [EBP + -0x28],EAX
script_007117bb:
    MOV EDI,0x0
script_007117c0:
    MOV dword ptr [EBP + -0x24],EDX
script_007117c3:
    MOV dword ptr [ECX + 0xe4],EDI
script_007117c9:
    MOV ESI,dword ptr [EBP + -0x28]
script_007117cc:
    MOV dword ptr [ESI + 0x4],EDI
script_007117cf:
    MOV EBX,dword ptr [EBP + -0x28]
script_007117d2:
    MOV dword ptr [EBX],EDI
script_007117d4:
    MOV EDX,dword ptr [EBP + -0x28]
script_007117d7:
    MOV EAX,dword ptr [EBP + -0x24]
script_007117da:
    MOV dword ptr [EDX + 0xc],EAX
script_007117dd:
    MOV dword ptr [EBP + -0x4],0x2
script_007117e4:
    CMP dword ptr [EBP + -0x24],0x0
script_007117e8:
    JZ script_00711a10
script_007117ee:
    MOV dword ptr [EBP + -0x4],0x3
script_007117f5:
    MOV ECX,dword ptr [EBP + -0x20]
script_007117f8:
    LEA EAX,[ECX + 0xec]
script_007117fe:
    PUSH ECX
    MOV ECX,dword ptr [scriptGlobal009b6a34]
    MOV EDX,dword ptr [ECX]
    POP ECX
script_00711804:
    MOV dword ptr [EBP + -0x30],EAX
script_00711807:
    MOV EDI,0x0
script_0071180c:
    MOV dword ptr [EBP + -0x2c],EDX
script_0071180f:
    MOV dword ptr [ECX + 0xf4],EDI
script_00711815:
    MOV ESI,dword ptr [EBP + -0x30]
script_00711818:
    MOV dword ptr [ESI + 0x4],EDI
script_0071181b:
    MOV EBX,dword ptr [EBP + -0x30]
script_0071181e:
    MOV dword ptr [EBX],EDI
script_00711820:
    MOV EDX,dword ptr [EBP + -0x30]
script_00711823:
    MOV EAX,dword ptr [EBP + -0x2c]
script_00711826:
    MOV dword ptr [EDX + 0xc],EAX
script_00711829:
    MOV dword ptr [EBP + -0x4],0x4
script_00711830:
    CMP dword ptr [EBP + -0x2c],0x0
script_00711834:
    JZ script_00711996
script_0071183a:
    MOV dword ptr [EBP + -0x4],0x5
script_00711841:
    MOV ECX,dword ptr [EBP + -0x20]
script_00711844:
    LEA EAX,[ECX + 0xfc]
script_0071184a:
    PUSH ECX
    MOV ECX,dword ptr [scriptGlobal009b6a34]
    MOV EDX,dword ptr [ECX]
    POP ECX
script_00711850:
    MOV dword ptr [EBP + -0x38],EAX
script_00711853:
    MOV EDI,0x0
script_00711858:
    MOV dword ptr [EBP + -0x34],EDX
script_0071185b:
    MOV dword ptr [ECX + 0x104],EDI
script_00711861:
    MOV ESI,dword ptr [EBP + -0x38]
script_00711864:
    MOV dword ptr [ESI + 0x4],EDI
script_00711867:
    MOV EBX,dword ptr [EBP + -0x38]
script_0071186a:
    MOV dword ptr [EBX],EDI
script_0071186c:
    MOV EDX,dword ptr [EBP + -0x38]
script_0071186f:
    MOV EAX,dword ptr [EBP + -0x34]
script_00711872:
    MOV dword ptr [EDX + 0xc],EAX
script_00711875:
    MOV dword ptr [EBP + -0x4],0x6
script_0071187c:
    CMP dword ptr [EBP + -0x34],0x0
script_00711880:
    JZ script_0071191c
script_00711886:
    MOV dword ptr [EBP + -0x4],0x7
script_0071188d:
    MOV ECX,dword ptr [EBP + -0x20]
script_00711890:
    PUSH ECX
    MOV ECX,dword ptr [scriptGlobal009b6a28]
    MOV EDX,dword ptr [ECX]
    POP ECX
script_00711896:
    XOR EAX,EAX
script_00711898:
    MOV dword ptr [ECX + 0x114],EAX
script_0071189e:
    MOV dword ptr [ECX + 0x110],EAX
script_007118a4:
    MOV dword ptr [ECX + 0x10c],EAX
script_007118aa:
    MOV dword ptr [ECX + 0x118],EDX
script_007118b0:
    MOV dword ptr [EBP + -0x4],0x8
script_007118b7:
    MOV ECX,dword ptr [EBP + -0x20]
script_007118ba:
    MOV EDX,dword ptr [ECX]
script_007118bc:
    LEA EAX,[ECX + 0xa8]
script_007118c2:
    PUSH EAX
script_007118c3:
    CALL dword ptr [EDX + 0x64]
script_007118c6:
    MOV ECX,dword ptr [EBP + -0x20]
script_007118c9:
    XOR EAX,EAX
script_007118cb:
    MOV EDX,0x1
script_007118d0:
    MOV dword ptr [ECX + 0x11c],EAX
script_007118d6:
    MOV EDI,dword ptr [EBP + -0x1c]
script_007118d9:
    MOV ESI,dword ptr [EBP + -0x18]
script_007118dc:
    MOV dword ptr [ECX + 0x120],EAX
script_007118e2:
    MOV EBX,dword ptr [EBP + -0x14]
script_007118e5:
    MOV byte ptr [ECX + 0x13c],DL
script_007118eb:
    MOV dword ptr [ECX + 0x134],EDX
script_007118f1:
    MOV dword ptr [ECX + 0x130],EDX
script_007118f7:
    MOV dword ptr [ECX + 0x138],EAX
script_007118fd:
    MOV EDX,dword ptr [EBP + -0x20]
script_00711900:
    MOV dword ptr [EDX + 0x124],EAX
script_00711906:
    MOV byte ptr [EDX + 0x128],AL
script_0071190c:
    MOV EAX,EDX
script_0071190e:
    MOV ECX,dword ptr [EBP + -0xc]
script_00711911:
    MOV dword ptr FS:[0x0],ECX
script_00711918:
    MOV ESP,EBP
script_0071191a:
    POP EBP
script_0071191b:
    RET
script_0071191c:
    CALL scriptStringAllocator
script_00711921:
    MOV EDI,EAX
script_00711923:
    MOV EBX,dword ptr [EBP + -0x38]
script_00711926:
    CMP EDI,dword ptr [EBX + 0xc]
script_00711929:
    JZ script_00711886
script_0071192f:
    CMP dword ptr [EBX + 0x8],0x0
script_00711933:
    JZ script_0071198e
script_00711935:
    MOV EDX,dword ptr [EDI]
script_00711937:
    MOV ECX,EDI
script_00711939:
    PUSH dword ptr [EBX + 0x4]
script_0071193c:
    CALL dword ptr [EDX + 0x10]
script_0071193f:
    MOV ESI,EAX
script_00711941:
    MOV EDX,dword ptr [EDI]
script_00711943:
    MOV ECX,EDI
script_00711945:
    PUSH ESI
script_00711946:
    CALL dword ptr [EDX + 0x8]
script_00711949:
    MOV EBX,EAX
script_0071194b:
    TEST ESI,ESI
script_0071194d:
    JZ script_00711886
script_00711953:
    MOV EDX,dword ptr [EBP + -0x38]
script_00711956:
    PUSH dword ptr [EDX + 0x4]
script_00711959:
    PUSH dword ptr [EDX + 0x8]
script_0071195c:
    PUSH ESI
script_0071195d:
    CALL scriptCopyBytes
script_00711962:
    ADD ESP,0xc
script_00711965:
    MOV EAX,dword ptr [EBP + -0x38]
script_00711968:
    MOV EDX,dword ptr [EAX + 0x8]
script_0071196b:
    TEST EDX,EDX
script_0071196d:
    JZ script_0071197b
script_0071196f:
    MOV ECX,dword ptr [EAX + 0xc]
script_00711972:
    MOV EAX,dword ptr [ECX]
script_00711974:
    PUSH EDX
script_00711975:
    CALL dword ptr [EAX + 0x24]
script_00711978:
    MOV EAX,dword ptr [EBP + -0x38]
script_0071197b:
    MOV dword ptr [EAX + 0xc],EDI
script_0071197e:
    MOV EDX,dword ptr [EBP + -0x38]
script_00711981:
    MOV dword ptr [EDX + 0x8],ESI
script_00711984:
    MOV ECX,dword ptr [EBP + -0x38]
script_00711987:
    MOV dword ptr [ECX],EBX
script_00711989:
    JMP script_00711886
script_0071198e:
    MOV dword ptr [EBX + 0xc],EDI
script_00711991:
    JMP script_00711886
script_00711996:
    CALL scriptStringAllocator
script_0071199b:
    MOV EDI,EAX
script_0071199d:
    MOV EBX,dword ptr [EBP + -0x30]
script_007119a0:
    CMP EDI,dword ptr [EBX + 0xc]
script_007119a3:
    JZ script_0071183a
script_007119a9:
    CMP dword ptr [EBX + 0x8],0x0
script_007119ad:
    JZ script_00711a08
script_007119af:
    MOV EDX,dword ptr [EDI]
script_007119b1:
    MOV ECX,EDI
script_007119b3:
    PUSH dword ptr [EBX + 0x4]
script_007119b6:
    CALL dword ptr [EDX + 0x10]
script_007119b9:
    MOV ESI,EAX
script_007119bb:
    MOV EDX,dword ptr [EDI]
script_007119bd:
    MOV ECX,EDI
script_007119bf:
    PUSH ESI
script_007119c0:
    CALL dword ptr [EDX + 0x8]
script_007119c3:
    MOV EBX,EAX
script_007119c5:
    TEST ESI,ESI
script_007119c7:
    JZ script_0071183a
script_007119cd:
    MOV EDX,dword ptr [EBP + -0x30]
script_007119d0:
    PUSH dword ptr [EDX + 0x4]
script_007119d3:
    PUSH dword ptr [EDX + 0x8]
script_007119d6:
    PUSH ESI
script_007119d7:
    CALL scriptCopyBytes
script_007119dc:
    ADD ESP,0xc
script_007119df:
    MOV EAX,dword ptr [EBP + -0x30]
script_007119e2:
    MOV EDX,dword ptr [EAX + 0x8]
script_007119e5:
    TEST EDX,EDX
script_007119e7:
    JZ script_007119f5
script_007119e9:
    MOV ECX,dword ptr [EAX + 0xc]
script_007119ec:
    MOV EAX,dword ptr [ECX]
script_007119ee:
    PUSH EDX
script_007119ef:
    CALL dword ptr [EAX + 0x24]
script_007119f2:
    MOV EAX,dword ptr [EBP + -0x30]
script_007119f5:
    MOV dword ptr [EAX + 0xc],EDI
script_007119f8:
    MOV EDX,dword ptr [EBP + -0x30]
script_007119fb:
    MOV dword ptr [EDX + 0x8],ESI
script_007119fe:
    MOV ECX,dword ptr [EBP + -0x30]
script_00711a01:
    MOV dword ptr [ECX],EBX
script_00711a03:
    JMP script_0071183a
script_00711a08:
    MOV dword ptr [EBX + 0xc],EDI
script_00711a0b:
    JMP script_0071183a
script_00711a10:
    CALL scriptStringAllocator
script_00711a15:
    MOV EDI,EAX
script_00711a17:
    MOV EBX,dword ptr [EBP + -0x28]
script_00711a1a:
    CMP EDI,dword ptr [EBX + 0xc]
script_00711a1d:
    JZ script_007117ee
script_00711a23:
    CMP dword ptr [EBX + 0x8],0x0
script_00711a27:
    JZ script_00711a82
script_00711a29:
    MOV EDX,dword ptr [EDI]
script_00711a2b:
    MOV ECX,EDI
script_00711a2d:
    PUSH dword ptr [EBX + 0x4]
script_00711a30:
    CALL dword ptr [EDX + 0x10]
script_00711a33:
    MOV ESI,EAX
script_00711a35:
    MOV EDX,dword ptr [EDI]
script_00711a37:
    MOV ECX,EDI
script_00711a39:
    PUSH ESI
script_00711a3a:
    CALL dword ptr [EDX + 0x8]
script_00711a3d:
    MOV EBX,EAX
script_00711a3f:
    TEST ESI,ESI
script_00711a41:
    JZ script_007117ee
script_00711a47:
    MOV EDX,dword ptr [EBP + -0x28]
script_00711a4a:
    PUSH dword ptr [EDX + 0x4]
script_00711a4d:
    PUSH dword ptr [EDX + 0x8]
script_00711a50:
    PUSH ESI
script_00711a51:
    CALL scriptCopyBytes
script_00711a56:
    ADD ESP,0xc
script_00711a59:
    MOV EAX,dword ptr [EBP + -0x28]
script_00711a5c:
    MOV EDX,dword ptr [EAX + 0x8]
script_00711a5f:
    TEST EDX,EDX
script_00711a61:
    JZ script_00711a6f
script_00711a63:
    MOV ECX,dword ptr [EAX + 0xc]
script_00711a66:
    MOV EAX,dword ptr [ECX]
script_00711a68:
    PUSH EDX
script_00711a69:
    CALL dword ptr [EAX + 0x24]
script_00711a6c:
    MOV EAX,dword ptr [EBP + -0x28]
script_00711a6f:
    MOV dword ptr [EAX + 0xc],EDI
script_00711a72:
    MOV EDX,dword ptr [EBP + -0x28]
script_00711a75:
    MOV dword ptr [EDX + 0x8],ESI
script_00711a78:
    MOV ECX,dword ptr [EBP + -0x28]
script_00711a7b:
    MOV dword ptr [ECX],EBX
script_00711a7d:
    JMP script_007117ee
script_00711a82:
    MOV dword ptr [EBX + 0xc],EDI
script_00711a85:
    JMP script_007117ee
