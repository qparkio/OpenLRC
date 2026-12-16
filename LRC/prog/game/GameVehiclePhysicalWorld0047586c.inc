//Native 0047586c; complete source from output/garage_physical_world_dependencies; source analysis only.
world_0047586c:
    PUSH EDI
world_0047586d:
    PUSH ESI
world_0047586e:
    PUSH EBP
world_0047586f:
    PUSH EBX
world_00475870:
    SUB ESP,0x8c
world_00475876:
    MOV EBP,EDX
world_00475878:
    MOV EBX,ECX
world_0047587a:
    LEA EAX,[ESP + 0x80]
world_00475881:
    MOV ECX,EBX
world_00475883:
    PUSH EAX
world_00475884:
    CALL worldVehiclePosition
world_00475889:
    FLD dword ptr [EBX + 0x1b0]
world_0047588f:
    LEA EAX,[ESP + 0x74]
world_00475893:
    MOV ECX,EBP
world_00475895:
    FSTP dword ptr [ESP + 0xc]
world_00475899:
    FLD dword ptr [ESP + 0x80]
world_004758a0:
    FSTP dword ptr [ESP + 0x10]
world_004758a4:
    FLD dword ptr [ESP + 0x84]
world_004758ab:
    FSTP dword ptr [ESP + 0x18]
world_004758af:
    FLD dword ptr [ESP + 0x88]
world_004758b6:
    FSTP dword ptr [ESP + 0x14]
world_004758ba:
    PUSH EAX
world_004758bb:
    CALL worldVehiclePosition
world_004758c0:
    FLD dword ptr [EBP + 0x1b0]
world_004758c6:
    FLD dword ptr [ESP + 0x74]
world_004758ca:
    FLD dword ptr [ESP + 0x78]
world_004758ce:
    FLD dword ptr [ESP + 0x7c]
world_004758d2:
    FLD dword ptr [ESP + 0xc]
world_004758d6:
    FCOMP dword ptr [worldConstant008faa60]
world_004758dc:
    FNSTSW AX
world_004758de:
    SAHF
world_004758df:
    JC world_004758f0
world_004758e1:
    FXCH ST(3)
world_004758e3:
    FCOM dword ptr [worldConstant008faa60]
world_004758e9:
    FNSTSW AX
world_004758eb:
    SAHF
world_004758ec:
    FXCH ST(3)
world_004758ee:
    JNC world_004758fc
world_004758f0:
    FSTP ST(1)
world_004758f2:
    FSTP ST(1)
world_004758f4:
    FSTP ST(1)
world_004758f6:
    FSTP ST(0)
world_004758f8:
    XOR EDI,EDI
world_004758fa:
    JMP world_0047593e
world_004758fc:
    FLD dword ptr [ESP + 0xc]
world_00475900:
    FADDP ST(4), ST(0)
world_00475902:
    FXCH ST(3)
world_00475904:
    FMUL st(0), ST(0)
world_00475906:
    FLD dword ptr [ESP + 0x10]
world_0047590a:
    FSUBRP ST(3), ST(0)
world_0047590c:
    FXCH ST(2)
world_0047590e:
    FMUL st(0), ST(0)
world_00475910:
    FLD dword ptr [ESP + 0x18]
world_00475914:
    FSUBRP ST(2), ST(0)
world_00475916:
    FXCH ST(1)
world_00475918:
    FMUL st(0), ST(0)
world_0047591a:
    FLD dword ptr [ESP + 0x14]
world_0047591e:
    FSUBRP ST(4), ST(0)
world_00475920:
    FADDP ST(1), ST(0)
world_00475922:
    FXCH ST(2)
world_00475924:
    FMUL st(0), ST(0)
world_00475926:
    FADDP ST(2), ST(0)
world_00475928:
    XOR ESI,ESI
world_0047592a:
    FCOMPP
world_0047592c:
    FNSTSW AX
world_0047592e:
    SAHF
world_0047592f:
    MOV EDI,0x1
world_00475934:
    JA world_00475938
world_00475936:
    MOV EDI,ESI
world_00475938:
    AND EDI,0xff
world_0047593e:
    TEST EDI,EDI
world_00475940:
    JNZ world_0047594f
world_00475942:
    XOR EAX,EAX
world_00475944:
    ADD ESP,0x8c
world_0047594a:
    POP EBX
world_0047594b:
    POP EBP
world_0047594c:
    POP ESI
world_0047594d:
    POP EDI
world_0047594e:
    RET
world_0047594f:
    FLD dword ptr [EBP + 0x238]
world_00475955:
    FLD dword ptr [EBP + 0x244]
world_0047595b:
    FCOM ST(1)
world_0047595d:
    FNSTSW AX
world_0047595f:
    SAHF
world_00475960:
    JC world_00475984
world_00475962:
    FLD dword ptr [EBP + 0x23c]
world_00475968:
    FCOMP dword ptr [EBP + 0x248]
world_0047596e:
    FNSTSW AX
world_00475970:
    SAHF
world_00475971:
    JA world_00475984
world_00475973:
    FLD dword ptr [EBP + 0x240]
world_00475979:
    FCOMP dword ptr [EBP + 0x24c]
world_0047597f:
    FNSTSW AX
world_00475981:
    SAHF
world_00475982:
    JBE world_0047598b
world_00475984:
    MOV EAX,0x1
world_00475989:
    JMP world_0047598d
world_0047598b:
    XOR EAX,EAX
world_0047598d:
    TEST EAX,EAX
world_0047598f:
    JNZ world_00475a12
world_00475995:
    FXCH ST(1)
world_00475997:
    FCOMP dword ptr [EBX + 0x244]
world_0047599d:
    FNSTSW AX
world_0047599f:
    SAHF
world_004759a0:
    JA world_00475a0c
world_004759a2:
    FCOMP dword ptr [EBX + 0x238]
world_004759a8:
    FNSTSW AX
world_004759aa:
    SAHF
world_004759ab:
    JC world_00475a08
world_004759ad:
    FLD dword ptr [EBP + 0x23c]
world_004759b3:
    FCOMP dword ptr [EBX + 0x248]
world_004759b9:
    FNSTSW AX
world_004759bb:
    SAHF
world_004759bc:
    JA world_00475a04
world_004759be:
    FLD dword ptr [EBP + 0x248]
world_004759c4:
    FCOMP dword ptr [EBX + 0x23c]
world_004759ca:
    FNSTSW AX
world_004759cc:
    SAHF
world_004759cd:
    JC world_00475a00
world_004759cf:
    FLD dword ptr [EBP + 0x240]
world_004759d5:
    FCOMP dword ptr [EBX + 0x24c]
world_004759db:
    FNSTSW AX
world_004759dd:
    SAHF
world_004759de:
    JA world_004759fc
world_004759e0:
    FLD dword ptr [EBP + 0x24c]
world_004759e6:
    FCOMP dword ptr [EBX + 0x240]
world_004759ec:
    FNSTSW AX
world_004759ee:
    SAHF
world_004759ef:
    JNC world_004759f5
world_004759f1:
    XOR EAX,EAX
world_004759f3:
    JMP world_00475a18
world_004759f5:
    MOV EAX,0x1
world_004759fa:
    JMP world_00475a18
world_004759fc:
    XOR EAX,EAX
world_004759fe:
    JMP world_00475a18
world_00475a00:
    XOR EAX,EAX
world_00475a02:
    JMP world_00475a18
world_00475a04:
    XOR EAX,EAX
world_00475a06:
    JMP world_00475a18
world_00475a08:
    XOR EAX,EAX
world_00475a0a:
    JMP world_00475a18
world_00475a0c:
    FSTP ST(0)
world_00475a0e:
    XOR EAX,EAX
world_00475a10:
    JMP world_00475a18
world_00475a12:
    FSTP ST(1)
world_00475a14:
    FSTP ST(0)
world_00475a16:
    XOR EAX,EAX
world_00475a18:
    TEST EAX,EAX
world_00475a1a:
    JNZ world_00475a29
world_00475a1c:
    XOR EAX,EAX
world_00475a1e:
    ADD ESP,0x8c
world_00475a24:
    POP EBX
world_00475a25:
    POP EBP
world_00475a26:
    POP ESI
world_00475a27:
    POP EDI
world_00475a28:
    RET
world_00475a29:
    MOV ECX,EBX
world_00475a2b:
    CALL VehicleSelectedSegment
world_00475a30:
    MOV ESI,EAX
world_00475a32:
    MOV ECX,EBX
world_00475a34:
    CALL VehicleSelectedSegment
world_00475a39:
    MOV EDX,EAX
world_00475a3b:
    FLD dword ptr [EDX + 0x40]
world_00475a3e:
    FMUL dword ptr [ESI + 0x100]
world_00475a44:
    FADD dword ptr [EDX + 0x64]
world_00475a47:
    FLD dword ptr [EDX + 0x4c]
world_00475a4a:
    FMUL dword ptr [ESI + 0x104]
world_00475a50:
    FADDP ST(1), ST(0)
world_00475a52:
    FLD dword ptr [EDX + 0x58]
world_00475a55:
    FMUL dword ptr [ESI + 0x108]
world_00475a5b:
    FADDP ST(1), ST(0)
world_00475a5d:
    FSTP dword ptr [ESP + 0x50]
world_00475a61:
    FLD dword ptr [EDX + 0x44]
world_00475a64:
    FMUL dword ptr [ESI + 0x100]
world_00475a6a:
    FADD dword ptr [EDX + 0x68]
world_00475a6d:
    FLD dword ptr [EDX + 0x50]
world_00475a70:
    FMUL dword ptr [ESI + 0x104]
world_00475a76:
    FADDP ST(1), ST(0)
world_00475a78:
    FLD dword ptr [EDX + 0x5c]
world_00475a7b:
    FMUL dword ptr [ESI + 0x108]
world_00475a81:
    FADDP ST(1), ST(0)
world_00475a83:
    FSTP dword ptr [ESP + 0x54]
world_00475a87:
    FLD dword ptr [EDX + 0x48]
world_00475a8a:
    FMUL dword ptr [ESI + 0x100]
world_00475a90:
    FADD dword ptr [EDX + 0x6c]
world_00475a93:
    FLD dword ptr [EDX + 0x54]
world_00475a96:
    FMUL dword ptr [ESI + 0x104]
world_00475a9c:
    FADDP ST(1), ST(0)
world_00475a9e:
    FLD dword ptr [EDX + 0x60]
world_00475aa1:
    FMUL dword ptr [ESI + 0x108]
world_00475aa7:
    FADDP ST(1), ST(0)
world_00475aa9:
    FSTP dword ptr [ESP + 0x58]
world_00475aad:
    MOV EDI,dword ptr [ESP + 0x50]
world_00475ab1:
    MOV dword ptr [ESI + 0x124],EDI
world_00475ab7:
    MOV EAX,dword ptr [ESP + 0x54]
world_00475abb:
    MOV dword ptr [ESI + 0x128],EAX
world_00475ac1:
    MOV ECX,dword ptr [ESP + 0x58]
world_00475ac5:
    MOV dword ptr [ESI + 0x12c],ECX
world_00475acb:
    MOV dword ptr [ESI + 0x18c],EDI
world_00475ad1:
    MOV dword ptr [ESI + 0x190],EAX
world_00475ad7:
    MOV dword ptr [ESI + 0x194],ECX
world_00475add:
    MOV dword ptr [ESI + 0x180],EDI
world_00475ae3:
    MOV dword ptr [ESI + 0x184],EAX
world_00475ae9:
    MOV dword ptr [ESI + 0x188],ECX
world_00475aef:
    MOV ECX,EBP
world_00475af1:
    FLD dword ptr [EDX + 0x40]
world_00475af4:
    FMUL dword ptr [ESI + 0x10c]
world_00475afa:
    FADD dword ptr [EDX + 0x64]
world_00475afd:
    FLD dword ptr [EDX + 0x4c]
world_00475b00:
    FMUL dword ptr [ESI + 0x110]
world_00475b06:
    FADDP ST(1), ST(0)
world_00475b08:
    FLD dword ptr [EDX + 0x58]
world_00475b0b:
    FMUL dword ptr [ESI + 0x114]
world_00475b11:
    FADDP ST(1), ST(0)
world_00475b13:
    FST dword ptr [ESP + 0x68]
world_00475b17:
    FLD dword ptr [EDX + 0x44]
world_00475b1a:
    FMUL dword ptr [ESI + 0x10c]
world_00475b20:
    FADD dword ptr [EDX + 0x68]
world_00475b23:
    FLD dword ptr [EDX + 0x50]
world_00475b26:
    FMUL dword ptr [ESI + 0x110]
world_00475b2c:
    FADDP ST(1), ST(0)
world_00475b2e:
    FLD dword ptr [EDX + 0x5c]
world_00475b31:
    FMUL dword ptr [ESI + 0x114]
world_00475b37:
    FADDP ST(1), ST(0)
world_00475b39:
    FSTP dword ptr [ESP + 0x6c]
world_00475b3d:
    FLD dword ptr [EDX + 0x48]
world_00475b40:
    FMUL dword ptr [ESI + 0x10c]
world_00475b46:
    FADD dword ptr [EDX + 0x6c]
world_00475b49:
    FLD dword ptr [EDX + 0x54]
world_00475b4c:
    FMUL dword ptr [ESI + 0x110]
world_00475b52:
    FADDP ST(1), ST(0)
world_00475b54:
    FLD dword ptr [EDX + 0x60]
world_00475b57:
    FMUL dword ptr [ESI + 0x114]
world_00475b5d:
    FADDP ST(1), ST(0)
world_00475b5f:
    FSTP dword ptr [ESP + 0x70]
world_00475b63:
    MOV EDI,dword ptr [ESP + 0x68]
world_00475b67:
    MOV dword ptr [ESI + 0x130],EDI
world_00475b6d:
    FLD dword ptr [ESP + 0x6c]
world_00475b71:
    MOV EDI,dword ptr [ESP + 0x6c]
world_00475b75:
    MOV dword ptr [ESI + 0x134],EDI
world_00475b7b:
    MOV EDI,dword ptr [ESP + 0x70]
world_00475b7f:
    FLD dword ptr [ESP + 0x70]
world_00475b83:
    MOV dword ptr [ESI + 0x138],EDI
world_00475b89:
    FXCH ST(2)
world_00475b8b:
    FSUB dword ptr [ESI + 0x124]
world_00475b91:
    FXCH ST(1)
world_00475b93:
    FSUB dword ptr [ESI + 0x128]
world_00475b99:
    FXCH ST(2)
world_00475b9b:
    FSUB dword ptr [ESI + 0x12c]
world_00475ba1:
    FXCH ST(1)
world_00475ba3:
    FSTP dword ptr [ESI + 0x13c]
world_00475ba9:
    FXCH ST(1)
world_00475bab:
    FSTP dword ptr [ESI + 0x140]
world_00475bb1:
    FSTP dword ptr [ESI + 0x144]
world_00475bb7:
    FLD dword ptr [EDX + 0x40]
world_00475bba:
    FMUL dword ptr [ESI + 0x118]
world_00475bc0:
    FLD dword ptr [EDX + 0x4c]
world_00475bc3:
    FMUL dword ptr [ESI + 0x11c]
world_00475bc9:
    FADDP ST(1), ST(0)
world_00475bcb:
    FLD dword ptr [EDX + 0x58]
world_00475bce:
    FMUL dword ptr [ESI + 0x120]
world_00475bd4:
    FADDP ST(1), ST(0)
world_00475bd6:
    FST dword ptr [ESP + 0x44]
world_00475bda:
    FLD dword ptr [EDX + 0x44]
world_00475bdd:
    FMUL dword ptr [ESI + 0x118]
world_00475be3:
    FLD dword ptr [EDX + 0x50]
world_00475be6:
    FMUL dword ptr [ESI + 0x11c]
world_00475bec:
    FADDP ST(1), ST(0)
world_00475bee:
    FLD dword ptr [EDX + 0x5c]
world_00475bf1:
    FMUL dword ptr [ESI + 0x120]
world_00475bf7:
    FADDP ST(1), ST(0)
world_00475bf9:
    FSTP dword ptr [ESP + 0x48]
world_00475bfd:
    FLD dword ptr [EDX + 0x48]
world_00475c00:
    FMUL dword ptr [ESI + 0x118]
world_00475c06:
    FLD dword ptr [EDX + 0x54]
world_00475c09:
    FMUL dword ptr [ESI + 0x11c]
world_00475c0f:
    FADDP ST(1), ST(0)
world_00475c11:
    FLD dword ptr [EDX + 0x60]
world_00475c14:
    FMUL dword ptr [ESI + 0x120]
world_00475c1a:
    FADDP ST(1), ST(0)
world_00475c1c:
    FSTP dword ptr [ESP + 0x4c]
world_00475c20:
    MOV EDI,dword ptr [ESP + 0x44]
world_00475c24:
    MOV dword ptr [ESI + 0x148],EDI
world_00475c2a:
    MOV EDI,dword ptr [ESP + 0x48]
world_00475c2e:
    FLD dword ptr [ESP + 0x48]
world_00475c32:
    FSTP dword ptr [ESP + 0x1c]
world_00475c36:
    MOV dword ptr [ESI + 0x14c],EDI
world_00475c3c:
    MOV EDI,dword ptr [ESP + 0x4c]
world_00475c40:
    FLD dword ptr [ESP + 0x4c]
world_00475c44:
    FSTP dword ptr [ESP + 0x18]
world_00475c48:
    MOV dword ptr [ESI + 0x150],EDI
world_00475c4e:
    FLD dword ptr [ESI + 0x13c]
world_00475c54:
    FDIV dword ptr [ESI + 0x16c]
world_00475c5a:
    FLD dword ptr [ESI + 0x140]
world_00475c60:
    FDIV dword ptr [ESI + 0x16c]
world_00475c66:
    FLD dword ptr [ESI + 0x144]
world_00475c6c:
    FDIV dword ptr [ESI + 0x16c]
world_00475c72:
    FXCH ST(2)
world_00475c74:
    FSTP dword ptr [ESI + 0x154]
world_00475c7a:
    FSTP dword ptr [ESI + 0x158]
world_00475c80:
    FSTP dword ptr [ESI + 0x15c]
world_00475c86:
    FLD dword ptr [ESI + 0x130]
world_00475c8c:
    FLD dword ptr [ESI + 0x180]
world_00475c92:
    FCOM ST(1)
world_00475c94:
    FNSTSW AX
world_00475c96:
    SAHF
world_00475c97:
    JA world_00475c9b
world_00475c99:
    FST ST(1)
world_00475c9b:
    FSTP ST(0)
world_00475c9d:
    FLD dword ptr [ESI + 0x130]
world_00475ca3:
    FLD dword ptr [ESI + 0x18c]
world_00475ca9:
    FCOM ST(1)
world_00475cab:
    FNSTSW AX
world_00475cad:
    SAHF
world_00475cae:
    JC world_00475cb2
world_00475cb0:
    FST ST(1)
world_00475cb2:
    FSTP ST(0)
world_00475cb4:
    FLD dword ptr [ESI + 0x134]
world_00475cba:
    FLD dword ptr [ESI + 0x184]
world_00475cc0:
    FCOM ST(1)
world_00475cc2:
    FNSTSW AX
world_00475cc4:
    SAHF
world_00475cc5:
    JA world_00475cc9
world_00475cc7:
    FST ST(1)
world_00475cc9:
    FSTP ST(0)
world_00475ccb:
    FLD dword ptr [ESI + 0x134]
world_00475cd1:
    FLD dword ptr [ESI + 0x190]
world_00475cd7:
    FCOM ST(1)
world_00475cd9:
    FNSTSW AX
world_00475cdb:
    SAHF
world_00475cdc:
    JC world_00475ce0
world_00475cde:
    FST ST(1)
world_00475ce0:
    FSTP ST(0)
world_00475ce2:
    FLD dword ptr [ESI + 0x188]
world_00475ce8:
    FLD dword ptr [ESI + 0x138]
world_00475cee:
    FCOM ST(1)
world_00475cf0:
    FNSTSW AX
world_00475cf2:
    SAHF
world_00475cf3:
    FXCH ST(1)
world_00475cf5:
    JC world_00475cf9
world_00475cf7:
    FST ST(1)
world_00475cf9:
    FSTP ST(0)
world_00475cfb:
    FLD dword ptr [ESI + 0x194]
world_00475d01:
    FLD dword ptr [ESI + 0x138]
world_00475d07:
    FCOM ST(1)
world_00475d09:
    FNSTSW AX
world_00475d0b:
    SAHF
world_00475d0c:
    FXCH ST(1)
world_00475d0e:
    JA world_00475d12
world_00475d10:
    FST ST(1)
world_00475d12:
    FSTP ST(0)
world_00475d14:
    FXCH ST(5)
world_00475d16:
    FSUB dword ptr [ESI + 0x160]
world_00475d1c:
    FSTP dword ptr [ESI + 0x180]
world_00475d22:
    FXCH ST(2)
world_00475d24:
    FSUB dword ptr [ESI + 0x160]
world_00475d2a:
    FSTP dword ptr [ESI + 0x184]
world_00475d30:
    FXCH ST(1)
world_00475d32:
    FSUB dword ptr [ESI + 0x160]
world_00475d38:
    FSTP dword ptr [ESI + 0x188]
world_00475d3e:
    FXCH ST(1)
world_00475d40:
    FADD dword ptr [ESI + 0x160]
world_00475d46:
    FSTP dword ptr [ESI + 0x18c]
world_00475d4c:
    FADD dword ptr [ESI + 0x160]
world_00475d52:
    FSTP dword ptr [ESI + 0x190]
world_00475d58:
    FADD dword ptr [ESI + 0x160]
world_00475d5e:
    FSTP dword ptr [ESI + 0x194]
world_00475d64:
    FMUL dword ptr [EDX + 0x64]
world_00475d67:
    FLD dword ptr [ESP + 0x1c]
world_00475d6b:
    FMUL dword ptr [EDX + 0x68]
world_00475d6e:
    FADDP ST(1), ST(0)
world_00475d70:
    FLD dword ptr [ESP + 0x18]
world_00475d74:
    FMUL dword ptr [EDX + 0x6c]
world_00475d77:
    FADDP ST(1), ST(0)
world_00475d79:
    FLD dword ptr [ESI + 0x170]
world_00475d7f:
    FSUB st(0), ST(1)
world_00475d81:
    FSTP dword ptr [ESI + 0x178]
world_00475d87:
    FLD dword ptr [ESI + 0x174]
world_00475d8d:
    FADDP ST(1), ST(0)
world_00475d8f:
    FSTP dword ptr [ESI + 0x17c]
world_00475d95:
    CALL VehicleSelectedSegment
world_00475d9a:
    MOV ESI,EAX
world_00475d9c:
    MOV ECX,EBP
world_00475d9e:
    CALL VehicleSelectedSegment
world_00475da3:
    MOV EDX,EAX
world_00475da5:
    FLD dword ptr [EDX + 0x40]
world_00475da8:
    FMUL dword ptr [ESI + 0x100]
world_00475dae:
    FADD dword ptr [EDX + 0x64]
world_00475db1:
    FLD dword ptr [EDX + 0x4c]
world_00475db4:
    FMUL dword ptr [ESI + 0x104]
world_00475dba:
    FADDP ST(1), ST(0)
world_00475dbc:
    FLD dword ptr [EDX + 0x58]
world_00475dbf:
    FMUL dword ptr [ESI + 0x108]
world_00475dc5:
    FADDP ST(1), ST(0)
world_00475dc7:
    FSTP dword ptr [ESP + 0x38]
world_00475dcb:
    FLD dword ptr [EDX + 0x44]
world_00475dce:
    FMUL dword ptr [ESI + 0x100]
world_00475dd4:
    FADD dword ptr [EDX + 0x68]
world_00475dd7:
    FLD dword ptr [EDX + 0x50]
world_00475dda:
    FMUL dword ptr [ESI + 0x104]
world_00475de0:
    FADDP ST(1), ST(0)
world_00475de2:
    FLD dword ptr [EDX + 0x5c]
world_00475de5:
    FMUL dword ptr [ESI + 0x108]
world_00475deb:
    FADDP ST(1), ST(0)
world_00475ded:
    FSTP dword ptr [ESP + 0x3c]
world_00475df1:
    FLD dword ptr [EDX + 0x48]
world_00475df4:
    FMUL dword ptr [ESI + 0x100]
world_00475dfa:
    FADD dword ptr [EDX + 0x6c]
world_00475dfd:
    FLD dword ptr [EDX + 0x54]
world_00475e00:
    FMUL dword ptr [ESI + 0x104]
world_00475e06:
    FADDP ST(1), ST(0)
world_00475e08:
    FLD dword ptr [EDX + 0x60]
world_00475e0b:
    FMUL dword ptr [ESI + 0x108]
world_00475e11:
    FADDP ST(1), ST(0)
world_00475e13:
    FSTP dword ptr [ESP + 0x40]
world_00475e17:
    MOV EDI,dword ptr [ESP + 0x38]
world_00475e1b:
    MOV dword ptr [ESI + 0x124],EDI
world_00475e21:
    MOV EAX,dword ptr [ESP + 0x3c]
world_00475e25:
    MOV dword ptr [ESI + 0x128],EAX
world_00475e2b:
    MOV ECX,dword ptr [ESP + 0x40]
world_00475e2f:
    MOV dword ptr [ESI + 0x12c],ECX
world_00475e35:
    MOV dword ptr [ESI + 0x18c],EDI
world_00475e3b:
    MOV dword ptr [ESI + 0x190],EAX
world_00475e41:
    MOV dword ptr [ESI + 0x194],ECX
world_00475e47:
    MOV dword ptr [ESI + 0x180],EDI
world_00475e4d:
    MOV dword ptr [ESI + 0x184],EAX
world_00475e53:
    MOV dword ptr [ESI + 0x188],ECX
world_00475e59:
    MOV ECX,EBX
world_00475e5b:
    FLD dword ptr [EDX + 0x40]
world_00475e5e:
    FMUL dword ptr [ESI + 0x10c]
world_00475e64:
    FADD dword ptr [EDX + 0x64]
world_00475e67:
    FLD dword ptr [EDX + 0x4c]
world_00475e6a:
    FMUL dword ptr [ESI + 0x110]
world_00475e70:
    FADDP ST(1), ST(0)
world_00475e72:
    FLD dword ptr [EDX + 0x58]
world_00475e75:
    FMUL dword ptr [ESI + 0x114]
world_00475e7b:
    FADDP ST(1), ST(0)
world_00475e7d:
    FST dword ptr [ESP + 0x5c]
world_00475e81:
    FLD dword ptr [EDX + 0x44]
world_00475e84:
    FMUL dword ptr [ESI + 0x10c]
world_00475e8a:
    FADD dword ptr [EDX + 0x68]
world_00475e8d:
    FLD dword ptr [EDX + 0x50]
world_00475e90:
    FMUL dword ptr [ESI + 0x110]
world_00475e96:
    FADDP ST(1), ST(0)
world_00475e98:
    FLD dword ptr [EDX + 0x5c]
world_00475e9b:
    FMUL dword ptr [ESI + 0x114]
world_00475ea1:
    FADDP ST(1), ST(0)
world_00475ea3:
    FSTP dword ptr [ESP + 0x60]
world_00475ea7:
    FLD dword ptr [EDX + 0x48]
world_00475eaa:
    FMUL dword ptr [ESI + 0x10c]
world_00475eb0:
    FADD dword ptr [EDX + 0x6c]
world_00475eb3:
    FLD dword ptr [EDX + 0x54]
world_00475eb6:
    FMUL dword ptr [ESI + 0x110]
world_00475ebc:
    FADDP ST(1), ST(0)
world_00475ebe:
    FLD dword ptr [EDX + 0x60]
world_00475ec1:
    FMUL dword ptr [ESI + 0x114]
world_00475ec7:
    FADDP ST(1), ST(0)
world_00475ec9:
    FSTP dword ptr [ESP + 0x64]
world_00475ecd:
    MOV EDI,dword ptr [ESP + 0x5c]
world_00475ed1:
    MOV dword ptr [ESI + 0x130],EDI
world_00475ed7:
    FLD dword ptr [ESP + 0x60]
world_00475edb:
    MOV EDI,dword ptr [ESP + 0x60]
world_00475edf:
    MOV dword ptr [ESI + 0x134],EDI
world_00475ee5:
    MOV EDI,dword ptr [ESP + 0x64]
world_00475ee9:
    FLD dword ptr [ESP + 0x64]
world_00475eed:
    MOV dword ptr [ESI + 0x138],EDI
world_00475ef3:
    FXCH ST(2)
world_00475ef5:
    FSUB dword ptr [ESI + 0x124]
world_00475efb:
    FXCH ST(1)
world_00475efd:
    FSUB dword ptr [ESI + 0x128]
world_00475f03:
    FXCH ST(2)
world_00475f05:
    FSUB dword ptr [ESI + 0x12c]
world_00475f0b:
    FXCH ST(1)
world_00475f0d:
    FSTP dword ptr [ESI + 0x13c]
world_00475f13:
    FXCH ST(1)
world_00475f15:
    FSTP dword ptr [ESI + 0x140]
world_00475f1b:
    FSTP dword ptr [ESI + 0x144]
world_00475f21:
    FLD dword ptr [EDX + 0x40]
world_00475f24:
    FMUL dword ptr [ESI + 0x118]
world_00475f2a:
    FLD dword ptr [EDX + 0x4c]
world_00475f2d:
    FMUL dword ptr [ESI + 0x11c]
world_00475f33:
    FADDP ST(1), ST(0)
world_00475f35:
    FLD dword ptr [EDX + 0x58]
world_00475f38:
    FMUL dword ptr [ESI + 0x120]
world_00475f3e:
    FADDP ST(1), ST(0)
world_00475f40:
    FST dword ptr [ESP + 0x2c]
world_00475f44:
    FLD dword ptr [EDX + 0x44]
world_00475f47:
    FMUL dword ptr [ESI + 0x118]
world_00475f4d:
    FLD dword ptr [EDX + 0x50]
world_00475f50:
    FMUL dword ptr [ESI + 0x11c]
world_00475f56:
    FADDP ST(1), ST(0)
world_00475f58:
    FLD dword ptr [EDX + 0x5c]
world_00475f5b:
    FMUL dword ptr [ESI + 0x120]
world_00475f61:
    FADDP ST(1), ST(0)
world_00475f63:
    FSTP dword ptr [ESP + 0x30]
world_00475f67:
    FLD dword ptr [EDX + 0x48]
world_00475f6a:
    FMUL dword ptr [ESI + 0x118]
world_00475f70:
    FLD dword ptr [EDX + 0x54]
world_00475f73:
    FMUL dword ptr [ESI + 0x11c]
world_00475f79:
    FADDP ST(1), ST(0)
world_00475f7b:
    FLD dword ptr [EDX + 0x60]
world_00475f7e:
    FMUL dword ptr [ESI + 0x120]
world_00475f84:
    FADDP ST(1), ST(0)
world_00475f86:
    FSTP dword ptr [ESP + 0x34]
world_00475f8a:
    MOV EDI,dword ptr [ESP + 0x2c]
world_00475f8e:
    MOV dword ptr [ESI + 0x148],EDI
world_00475f94:
    MOV EDI,dword ptr [ESP + 0x30]
world_00475f98:
    FLD dword ptr [ESP + 0x30]
world_00475f9c:
    FSTP dword ptr [ESP + 0x1c]
world_00475fa0:
    MOV dword ptr [ESI + 0x14c],EDI
world_00475fa6:
    MOV EDI,dword ptr [ESP + 0x34]
world_00475faa:
    FLD dword ptr [ESP + 0x34]
world_00475fae:
    FSTP dword ptr [ESP + 0x18]
world_00475fb2:
    MOV dword ptr [ESI + 0x150],EDI
world_00475fb8:
    FLD dword ptr [ESI + 0x13c]
world_00475fbe:
    FDIV dword ptr [ESI + 0x16c]
world_00475fc4:
    FLD dword ptr [ESI + 0x140]
world_00475fca:
    FDIV dword ptr [ESI + 0x16c]
world_00475fd0:
    FLD dword ptr [ESI + 0x144]
world_00475fd6:
    FDIV dword ptr [ESI + 0x16c]
world_00475fdc:
    FXCH ST(2)
world_00475fde:
    FSTP dword ptr [ESI + 0x154]
world_00475fe4:
    FSTP dword ptr [ESI + 0x158]
world_00475fea:
    FSTP dword ptr [ESI + 0x15c]
world_00475ff0:
    FLD dword ptr [ESI + 0x130]
world_00475ff6:
    FLD dword ptr [ESI + 0x180]
world_00475ffc:
    FCOM ST(1)
world_00475ffe:
    FNSTSW AX
world_00476000:
    SAHF
world_00476001:
    JA world_00476005
world_00476003:
    FST ST(1)
world_00476005:
    FSTP ST(0)
world_00476007:
    FLD dword ptr [ESI + 0x130]
world_0047600d:
    FLD dword ptr [ESI + 0x18c]
world_00476013:
    FCOM ST(1)
world_00476015:
    FNSTSW AX
world_00476017:
    SAHF
world_00476018:
    JC world_0047601c
world_0047601a:
    FST ST(1)
world_0047601c:
    FSTP ST(0)
world_0047601e:
    FLD dword ptr [ESI + 0x134]
world_00476024:
    FLD dword ptr [ESI + 0x184]
world_0047602a:
    FCOM ST(1)
world_0047602c:
    FNSTSW AX
world_0047602e:
    SAHF
world_0047602f:
    JA world_00476033
world_00476031:
    FST ST(1)
world_00476033:
    FSTP ST(0)
world_00476035:
    FLD dword ptr [ESI + 0x134]
world_0047603b:
    FLD dword ptr [ESI + 0x190]
world_00476041:
    FCOM ST(1)
world_00476043:
    FNSTSW AX
world_00476045:
    SAHF
world_00476046:
    JC world_0047604a
world_00476048:
    FST ST(1)
world_0047604a:
    FSTP ST(0)
world_0047604c:
    FLD dword ptr [ESI + 0x188]
world_00476052:
    FLD dword ptr [ESI + 0x138]
world_00476058:
    FCOM ST(1)
world_0047605a:
    FNSTSW AX
world_0047605c:
    SAHF
world_0047605d:
    FXCH ST(1)
world_0047605f:
    JC world_00476063
world_00476061:
    FST ST(1)
world_00476063:
    FSTP ST(0)
world_00476065:
    FLD dword ptr [ESI + 0x194]
world_0047606b:
    FLD dword ptr [ESI + 0x138]
world_00476071:
    FCOM ST(1)
world_00476073:
    FNSTSW AX
world_00476075:
    SAHF
world_00476076:
    FXCH ST(1)
world_00476078:
    JA world_0047607c
world_0047607a:
    FST ST(1)
world_0047607c:
    FSTP ST(0)
world_0047607e:
    FXCH ST(5)
world_00476080:
    FSUB dword ptr [ESI + 0x160]
world_00476086:
    FSTP dword ptr [ESI + 0x180]
world_0047608c:
    FXCH ST(2)
world_0047608e:
    FSUB dword ptr [ESI + 0x160]
world_00476094:
    FSTP dword ptr [ESI + 0x184]
world_0047609a:
    FXCH ST(1)
world_0047609c:
    FSUB dword ptr [ESI + 0x160]
world_004760a2:
    FSTP dword ptr [ESI + 0x188]
world_004760a8:
    FXCH ST(1)
world_004760aa:
    FADD dword ptr [ESI + 0x160]
world_004760b0:
    FSTP dword ptr [ESI + 0x18c]
world_004760b6:
    FADD dword ptr [ESI + 0x160]
world_004760bc:
    FSTP dword ptr [ESI + 0x190]
world_004760c2:
    FADD dword ptr [ESI + 0x160]
world_004760c8:
    FSTP dword ptr [ESI + 0x194]
world_004760ce:
    FMUL dword ptr [EDX + 0x64]
world_004760d1:
    FLD dword ptr [ESP + 0x1c]
world_004760d5:
    FMUL dword ptr [EDX + 0x68]
world_004760d8:
    FADDP ST(1), ST(0)
world_004760da:
    FLD dword ptr [ESP + 0x18]
world_004760de:
    FMUL dword ptr [EDX + 0x6c]
world_004760e1:
    FADDP ST(1), ST(0)
world_004760e3:
    FLD dword ptr [ESI + 0x170]
world_004760e9:
    FSUB st(0), ST(1)
world_004760eb:
    FSTP dword ptr [ESI + 0x178]
world_004760f1:
    FLD dword ptr [ESI + 0x174]
world_004760f7:
    FADDP ST(1), ST(0)
world_004760f9:
    FSTP dword ptr [ESI + 0x17c]
world_004760ff:
    CALL VehicleSelectedSegment
world_00476104:
    MOV EBX,EAX
world_00476106:
    MOV ECX,EBP
world_00476108:
    CALL VehicleSelectedSegment
world_0047610d:
    MOV ECX,EAX
world_0047610f:
    FLD dword ptr [ECX + 0x180]
world_00476115:
    FLD dword ptr [ECX + 0x18c]
world_0047611b:
    FCOM ST(1)
world_0047611d:
    FNSTSW AX
world_0047611f:
    SAHF
world_00476120:
    JC world_00476144
world_00476122:
    FLD dword ptr [ECX + 0x184]
world_00476128:
    FCOMP dword ptr [ECX + 0x190]
world_0047612e:
    FNSTSW AX
world_00476130:
    SAHF
world_00476131:
    JA world_00476144
world_00476133:
    FLD dword ptr [ECX + 0x188]
world_00476139:
    FCOMP dword ptr [ECX + 0x194]
world_0047613f:
    FNSTSW AX
world_00476141:
    SAHF
world_00476142:
    JBE world_0047614b
world_00476144:
    MOV EDX,0x1
world_00476149:
    JMP world_0047614d
world_0047614b:
    XOR EDX,EDX
world_0047614d:
    TEST EDX,EDX
world_0047614f:
    JNZ world_004761d2
world_00476155:
    FXCH ST(1)
world_00476157:
    FCOMP dword ptr [EBX + 0x18c]
world_0047615d:
    FNSTSW AX
world_0047615f:
    SAHF
world_00476160:
    JA world_004761cc
world_00476162:
    FCOMP dword ptr [EBX + 0x180]
world_00476168:
    FNSTSW AX
world_0047616a:
    SAHF
world_0047616b:
    JC world_004761c8
world_0047616d:
    FLD dword ptr [ECX + 0x184]
world_00476173:
    FCOMP dword ptr [EBX + 0x190]
world_00476179:
    FNSTSW AX
world_0047617b:
    SAHF
world_0047617c:
    JA world_004761c4
world_0047617e:
    FLD dword ptr [ECX + 0x190]
world_00476184:
    FCOMP dword ptr [EBX + 0x184]
world_0047618a:
    FNSTSW AX
world_0047618c:
    SAHF
world_0047618d:
    JC world_004761c0
world_0047618f:
    FLD dword ptr [ECX + 0x188]
world_00476195:
    FCOMP dword ptr [EBX + 0x194]
world_0047619b:
    FNSTSW AX
world_0047619d:
    SAHF
world_0047619e:
    JA world_004761bc
world_004761a0:
    FLD dword ptr [ECX + 0x194]
world_004761a6:
    FCOMP dword ptr [EBX + 0x188]
world_004761ac:
    FNSTSW AX
world_004761ae:
    SAHF
world_004761af:
    JNC world_004761b5
world_004761b1:
    XOR EDX,EDX
world_004761b3:
    JMP world_004761d8
world_004761b5:
    MOV EDX,0x1
world_004761ba:
    JMP world_004761d8
world_004761bc:
    XOR EDX,EDX
world_004761be:
    JMP world_004761d8
world_004761c0:
    XOR EDX,EDX
world_004761c2:
    JMP world_004761d8
world_004761c4:
    XOR EDX,EDX
world_004761c6:
    JMP world_004761d8
world_004761c8:
    XOR EDX,EDX
world_004761ca:
    JMP world_004761d8
world_004761cc:
    FSTP ST(0)
world_004761ce:
    XOR EDX,EDX
world_004761d0:
    JMP world_004761d8
world_004761d2:
    FSTP ST(1)
world_004761d4:
    FSTP ST(0)
world_004761d6:
    XOR EDX,EDX
world_004761d8:
    TEST EDX,EDX
world_004761da:
    JNZ world_004761e3
world_004761dc:
    XOR EAX,EAX
world_004761de:
    JMP world_00476430
world_004761e3:
    FLD dword ptr [EBX + 0x148]
world_004761e9:
    FLD ST(0)
world_004761eb:
    FLD dword ptr [EBX + 0x14c]
world_004761f1:
    FLD ST(0)
world_004761f3:
    FLD dword ptr [ECX + 0x148]
world_004761f9:
    FMUL ST(3), ST(0)
world_004761fb:
    FLD dword ptr [ECX + 0x14c]
world_00476201:
    FMUL ST(2), ST(0)
world_00476203:
    FXCH ST(2)
world_00476205:
    FADDP ST(4), ST(0)
world_00476207:
    FLD dword ptr [ECX + 0x150]
world_0047620d:
    FLD dword ptr [EBX + 0x150]
world_00476213:
    FMUL st(0), ST(1)
world_00476215:
    FADDP ST(5), ST(0)
world_00476217:
    FLD dword ptr [ECX + 0x124]
world_0047621d:
    FXCH ST(2)
world_0047621f:
    FMUL st(0), ST(5)
world_00476221:
    FXCH ST(3)
world_00476223:
    FMUL st(0), ST(5)
world_00476225:
    FXCH ST(2)
world_00476227:
    FST dword ptr [ESP + 0xc]
world_0047622b:
    FLD dword ptr [EBX + 0x124]
world_00476231:
    FSUB ST(1), ST(0)
world_00476233:
    FXCH ST(2)
world_00476235:
    FMUL st(0), ST(6)
world_00476237:
    FXCH ST(2)
world_00476239:
    FSTP dword ptr [ESP]
world_0047623c:
    FXCH ST(3)
world_0047623e:
    FSUBR st(0), ST(6)
world_00476240:
    FXCH ST(2)
world_00476242:
    FSUBR st(0), ST(4)
world_00476244:
    FXCH ST(3)
world_00476246:
    FSTP dword ptr [ESP + 0x20]
world_0047624a:
    FXCH ST(4)
world_0047624c:
    FMUL st(0), ST(0)
world_0047624e:
    FLD dword ptr [ECX + 0x128]
world_00476254:
    FST dword ptr [ESP + 0x14]
world_00476258:
    FLD dword ptr [EBX + 0x128]
world_0047625e:
    FSUB ST(1), ST(0)
world_00476260:
    FSTP dword ptr [ESP + 0x8]
world_00476264:
    FSTP dword ptr [ESP + 0x24]
world_00476268:
    FLD dword ptr [ECX + 0x12c]
world_0047626e:
    FST dword ptr [ESP + 0x10]
world_00476272:
    FLD dword ptr [EBX + 0x12c]
world_00476278:
    FSUB ST(1), ST(0)
world_0047627a:
    FSTP dword ptr [ESP + 0x4]
world_0047627e:
    FXCH ST(5)
world_00476280:
    FSUBR dword ptr [EBX + 0x150]
world_00476286:
    FLD dword ptr [ESP + 0x20]
world_0047628a:
    FMULP ST(3), ST(0)
world_0047628c:
    FMULP ST(5), ST(0)
world_0047628e:
    FLD dword ptr [ESP + 0x24]
world_00476292:
    FMULP ST(3), ST(0)
world_00476294:
    FXCH ST(2)
world_00476296:
    FADDP ST(1), ST(0)
world_00476298:
    FADDP ST(3), ST(0)
world_0047629a:
    FSUBR dword ptr [worldConstant008faa64]
world_004762a0:
    FST dword ptr [ESP + 0x18]
world_004762a4:
    FCOMP dword ptr [worldConstant008faa60]
world_004762aa:
    FNSTSW AX
world_004762ac:
    SAHF
world_004762ad:
    FLD dword ptr [ECX + 0x14c]
world_004762b3:
    FLD dword ptr [ECX + 0x150]
world_004762b9:
    FSTP dword ptr [ESP + 0x1c]
world_004762bd:
    FLD dword ptr [ECX + 0x148]
world_004762c3:
    FLD dword ptr [EBX + 0x150]
world_004762c9:
    JZ world_00476451
world_004762cf:
    FXCH ST(4)
world_004762d1:
    FDIV dword ptr [ESP + 0x18]
world_004762d5:
    FCOM dword ptr [worldConstant008faa60]
world_004762db:
    FNSTSW AX
world_004762dd:
    SAHF
world_004762de:
    JNC world_004762ea
world_004762e0:
    FSTP ST(0)
world_004762e2:
    FLD dword ptr [worldConstant008faa60]
world_004762e8:
    JMP world_004762fd
world_004762ea:
    FLD dword ptr [EBX + 0x168]
world_004762f0:
    FCOM ST(1)
world_004762f2:
    FNSTSW AX
world_004762f4:
    SAHF
world_004762f5:
    FXCH ST(1)
world_004762f7:
    JC world_004762fb
world_004762f9:
    FST ST(1)
world_004762fb:
    FSTP ST(0)
world_004762fd:
    FLD ST(5)
world_004762ff:
    FMUL st(0), ST(1)
world_00476301:
    FLD ST(4)
world_00476303:
    FMUL st(0), ST(2)
world_00476305:
    FXCH ST(2)
world_00476307:
    FMUL st(0), ST(6)
world_00476309:
    FXCH ST(1)
world_0047630b:
    FADD dword ptr [ESP]
world_0047630e:
    FXCH ST(2)
world_00476310:
    FADD dword ptr [ESP + 0x8]
world_00476314:
    FXCH ST(1)
world_00476316:
    FADD dword ptr [ESP + 0x4]
world_0047631a:
    FXCH ST(2)
world_0047631c:
    FSUB dword ptr [ESP + 0xc]
world_00476320:
    FXCH ST(1)
world_00476322:
    FSUB dword ptr [ESP + 0x14]
world_00476326:
    FXCH ST(1)
world_00476328:
    FMUL st(0), ST(3)
world_0047632a:
    FXCH ST(1)
world_0047632c:
    FMUL st(0), ST(4)
world_0047632e:
    FXCH ST(2)
world_00476330:
    FSUB dword ptr [ESP + 0x10]
world_00476334:
    FXCH ST(2)
world_00476336:
    FADDP ST(1), ST(0)
world_00476338:
    FXCH ST(1)
world_0047633a:
    FMUL dword ptr [ESP + 0x1c]
world_0047633e:
    FADDP ST(1), ST(0)
world_00476340:
    FST dword ptr [ESP + 0x18]
world_00476344:
    FCOMP dword ptr [worldConstant008faa60]
world_0047634a:
    FNSTSW AX
world_0047634c:
    SAHF
world_0047634d:
    JNC world_00476357
world_0047634f:
    FLD dword ptr [worldConstant008faa60]
world_00476355:
    JMP world_0047636c
world_00476357:
    FLD dword ptr [ECX + 0x168]
world_0047635d:
    FLD dword ptr [ESP + 0x18]
world_00476361:
    FCOM ST(1)
world_00476363:
    FNSTSW AX
world_00476365:
    SAHF
world_00476366:
    JA world_0047636a
world_00476368:
    FST ST(1)
world_0047636a:
    FSTP ST(0)
world_0047636c:
    FMUL ST(1), ST(0)
world_0047636e:
    FMUL ST(2), ST(0)
world_00476370:
    FLD dword ptr [ESP + 0x1c]
world_00476374:
    FMULP ST(1), ST(0)
world_00476376:
    FXCH ST(1)
world_00476378:
    FADD dword ptr [ESP + 0xc]
world_0047637c:
    FXCH ST(2)
world_0047637e:
    FADD dword ptr [ESP + 0x14]
world_00476382:
    FST dword ptr [ESP + 0x28]
world_00476386:
    FXCH ST(1)
world_00476388:
    FADD dword ptr [ESP + 0x10]
world_0047638c:
    FST dword ptr [ESP + 0x1c]
world_00476390:
    FLD dword ptr [ESP]
world_00476393:
    FSUBR st(0), ST(3)
world_00476395:
    FMUL st(0), ST(6)
world_00476397:
    FLD dword ptr [ESP + 0x8]
world_0047639b:
    FSUBP ST(3), ST(0)
world_0047639d:
    FXCH ST(2)
world_0047639f:
    FMUL st(0), ST(4)
world_004763a1:
    FLD dword ptr [ESP + 0x4]
world_004763a5:
    FSUBP ST(2), ST(0)
world_004763a7:
    FADDP ST(2), ST(0)
world_004763a9:
    FMUL st(0), ST(4)
world_004763ab:
    FADDP ST(1), ST(0)
world_004763ad:
    FST dword ptr [ESP + 0x14]
world_004763b1:
    FCOMP dword ptr [worldConstant008faa60]
world_004763b7:
    FNSTSW AX
world_004763b9:
    SAHF
world_004763ba:
    FLD dword ptr [ESP + 0x28]
world_004763be:
    JNC world_004763c8
world_004763c0:
    FLD dword ptr [worldConstant008faa60]
world_004763c6:
    JMP world_004763dd
world_004763c8:
    FLD dword ptr [EBX + 0x168]
world_004763ce:
    FLD dword ptr [ESP + 0x14]
world_004763d2:
    FCOM ST(1)
world_004763d4:
    FNSTSW AX
world_004763d6:
    SAHF
world_004763d7:
    JA world_004763db
world_004763d9:
    FST ST(1)
world_004763db:
    FSTP ST(0)
world_004763dd:
    FMUL ST(5), ST(0)
world_004763df:
    FMUL ST(3), ST(0)
world_004763e1:
    FMULP ST(4), ST(0)
world_004763e3:
    FXCH ST(4)
world_004763e5:
    FADD dword ptr [ESP]
world_004763e8:
    FSUBRP ST(1), ST(0)
world_004763ea:
    FMUL st(0), ST(0)
world_004763ec:
    FXCH ST(1)
world_004763ee:
    FADD dword ptr [ESP + 0x8]
world_004763f2:
    FSUBRP ST(3), ST(0)
world_004763f4:
    FXCH ST(2)
world_004763f6:
    FMUL st(0), ST(0)
world_004763f8:
    FXCH ST(1)
world_004763fa:
    FADD dword ptr [ESP + 0x4]
world_004763fe:
    FXCH ST(1)
world_00476400:
    FADDP ST(2), ST(0)
world_00476402:
    FSUB dword ptr [ESP + 0x1c]
world_00476406:
    FMUL st(0), ST(0)
world_00476408:
    FADDP ST(1), ST(0)
world_0047640a:
    FSQRT
world_0047640c:
    FLD dword ptr [EBX + 0x160]
world_00476412:
    FADD dword ptr [ECX + 0x160]
world_00476418:
    FCHS
world_0047641a:
    FADDP ST(1), ST(0)
world_0047641c:
    FCOMP dword ptr [worldConstant008faa60]
world_00476422:
    FNSTSW AX
world_00476424:
    SAHF
world_00476425:
    JC world_0047642b
world_00476427:
    XOR EAX,EAX
world_00476429:
    JMP world_00476430
world_0047642b:
    MOV EAX,0x1
world_00476430:
    TEST EAX,EAX
world_00476432:
    JNZ world_00476441
world_00476434:
    XOR EAX,EAX
world_00476436:
    ADD ESP,0x8c
world_0047643c:
    POP EBX
world_0047643d:
    POP EBP
world_0047643e:
    POP ESI
world_0047643f:
    POP EDI
world_00476440:
    RET
world_00476441:
    MOV EAX,0x1
world_00476446:
    ADD ESP,0x8c
world_0047644c:
    POP EBX
world_0047644d:
    POP EBP
world_0047644e:
    POP ESI
world_0047644f:
    POP EDI
world_00476450:
    RET
world_00476451:
    FSTP ST(4)
world_00476453:
    FLD dword ptr [worldConstant008faa68]
world_00476459:
    JMP world_004762ea
