const std::uint32_t cameraConstant009049c0[2] = {0x00000000u,0x40668000u};
const std::uint32_t cameraConstant009049c8[2] = {0x00000000u,0x3fe00000u};
const std::uint32_t cameraConstant009049d0[2] = {0x00000000u,0x3ff00000u};
const std::uint32_t cameraConstant009049d8[2] = {0x00000000u,0x40668000u};
const std::uint32_t cameraConstant009049e0[2] = {0x00000000u,0x3fe00000u};
const std::uint32_t cameraConstant009049e8[2] = {0x00000000u,0x3ff00000u};
const std::uint32_t cameraConstant009049f0 = 0x00000000u;
const std::uint32_t cameraConstant009049f4 = 0x3f800000u;
const std::uint32_t cameraConstant009049f8 = 0x3f000000u;
const std::uint32_t cameraConstant009049fc = 0x7f7fffffu;
const std::uint32_t cameraConstant00904a00 = 0x40000000u;
const std::uint32_t cameraConstant00904a04 = 0xc0000000u;
const std::uint32_t cameraConstant00904a14 = 0x3f000000u;
const std::uint32_t cameraConstant00904a24 = 0x3f000000u;
const std::uint32_t cameraConstant00904a28 = 0x3f13cd3au;
const std::uint32_t cameraConstant00904ad8 = 0x00000000u;
const std::uint32_t cameraConstant00904adc = 0x3f800000u;
const std::uint32_t cameraConstant00904ae0 = 0x00000000u;
const std::uint32_t cameraConstant00904ae4 = 0x3f800000u;
const std::uint32_t cameraConstant00904ae8 = 0x40490fdbu;
const std::uint32_t cameraConstant00904aec = 0x40490fdbu;
const std::uint32_t cameraConstant00904af0 = 0x00000000u;
const std::uint32_t cameraConstant00904af4 = 0x3f800000u;
const std::uint32_t cameraConstant00904af8 = 0x3f000000u;
const std::uint32_t cameraConstant00904afc = 0x7f7fffffu;
const std::uint32_t cameraConstant00904b00 = 0x40000000u;
const std::uint32_t cameraConstant00904b04 = 0xc0000000u;
__declspec(naked) void cameraNative006edd6c() { //006edd6c
    __asm {
    cameraNative006edd6c_006edd6c:
        PUSH EBX
    cameraNative006edd6c_006edd6d:
        MOV EBX,ESP
    cameraNative006edd6c_006edd6f:
        AND ESP,0ffffffe0h
    cameraNative006edd6c_006edd72:
        PUSH EBP
    cameraNative006edd6c_006edd73:
        PUSH EBP
    cameraNative006edd6c_006edd74:
        MOV EBP,dword ptr [EBX + 04h]
    cameraNative006edd6c_006edd77:
        MOV dword ptr [ESP + 04h],EBP
    cameraNative006edd6c_006edd7b:
        MOV EBP,ESP
    cameraNative006edd6c_006edd7d:
        PUSH -01h
    cameraNative006edd6c_006edd7f:
        PUSH offset lrcTrackCameraHandler006edd6c
    cameraNative006edd6c_006edd84:
        MOV EAX,FS:[00h]
    cameraNative006edd6c_006edd8a:
        PUSH EAX
    cameraNative006edd6c_006edd8b:
        MOV dword ptr FS:[00h],ESP
    cameraNative006edd6c_006edd92:
        SUB ESP,03cch
    cameraNative006edd6c_006edd98:
        MOV dword ptr [EBP + -010h],ESP
    cameraNative006edd6c_006edd9b:
        MOV dword ptr [EBP + -014h],EBX
    cameraNative006edd6c_006edd9e:
        MOV dword ptr [EBP + 0ffffff48h],EDI
    cameraNative006edd6c_006edda4:
        MOV dword ptr [EBP + 0ffffff4ch],ESI
    cameraNative006edd6c_006eddaa:
        MOV dword ptr [EBP + -044h],ECX
    cameraNative006edd6c_006eddad:
        CALL cameraClearCatalog
    cameraNative006edd6c_006eddb2:
        MOV ECX,dword ptr [EBX + 08h]
    cameraNative006edd6c_006eddb5:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006eddb7:
        LEA EAX,[EBP + 0fffffdb0h]
    cameraNative006edd6c_006eddbd:
        PUSH 04h
    cameraNative006edd6c_006eddbf:
        PUSH EAX
    cameraNative006edd6c_006eddc0:
        CALL dword ptr [EDX + 04h]
    cameraNative006edd6c_006eddc3:
        MOV EAX,dword ptr [EBP + 0fffffdb0h]
    cameraNative006edd6c_006eddc9:
        CMP EAX,020050523h
    cameraNative006edd6c_006eddce:
        JZ cameraNative006edd6c_006edde5
    cameraNative006edd6c_006eddd0:
        XOR EAX,EAX
    cameraNative006edd6c_006eddd2:
        MOV ECX,dword ptr [EBP + -0ch]
    cameraNative006edd6c_006eddd5:
        MOV dword ptr FS:[00h],ECX
    cameraNative006edd6c_006edddc:
        MOV ESP,EBP
    cameraNative006edd6c_006eddde:
        POP EBP
    cameraNative006edd6c_006edddf:
        MOV ESP,EBX
    cameraNative006edd6c_006edde1:
        POP EBX
    cameraNative006edd6c_006edde2:
        RET 04h
    cameraNative006edd6c_006edde5:
        MOV ECX,dword ptr [EBX + 08h]
    cameraNative006edd6c_006edde8:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006eddea:
        LEA EAX,[EBP + 0fffffc6ch]
    cameraNative006edd6c_006eddf0:
        PUSH 04h
    cameraNative006edd6c_006eddf2:
        PUSH EAX
    cameraNative006edd6c_006eddf3:
        CALL dword ptr [EDX + 04h]
    cameraNative006edd6c_006eddf6:
        PUSH dword ptr [defaultAllocator]
    cameraNative006edd6c_006eddfc:
        LEA ECX,[EBP + 0fffffdc8h]
    cameraNative006edd6c_006ede02:
        CALL cameraInitializeTab
    cameraNative006edd6c_006ede07:
        MOV dword ptr [EBP + 0fffffc78h],01h
    cameraNative006edd6c_006ede11:
        MOV dword ptr [EBP + -04h],00h
    cameraNative006edd6c_006ede18:
        PUSH dword ptr [defaultAllocator]
    cameraNative006edd6c_006ede1e:
        LEA ECX,[EBP + 0fffffde8h]
    cameraNative006edd6c_006ede24:
        CALL cameraInitializeTab
    cameraNative006edd6c_006ede29:
        MOV dword ptr [EBP + 0fffffc74h],01h
    cameraNative006edd6c_006ede33:
        MOV dword ptr [EBP + -04h],01h
    cameraNative006edd6c_006ede3a:
        MOV EDI,dword ptr [EBP + 0fffffc6ch]
    cameraNative006edd6c_006ede40:
        CMP EDI,dword ptr [EBP + 0fffffdc8h]
    cameraNative006edd6c_006ede46:
        JG cameraNative006edd6c_006ede50
    cameraNative006edd6c_006ede48:
        MOV dword ptr [EBP + 0fffffdcch],EDI
    cameraNative006edd6c_006ede4e:
        JMP cameraNative006edd6c_006ede8e
    cameraNative006edd6c_006ede50:
        MOV ECX,dword ptr [EBP + 0fffffdd4h]
    cameraNative006edd6c_006ede56:
        LEA EAX,[EDI + EDI*01h]
    cameraNative006edd6c_006ede59:
        ADD EAX,EAX
    cameraNative006edd6c_006ede5b:
        MOV dword ptr [EBP + -080h],ECX
    cameraNative006edd6c_006ede5e:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ede60:
        PUSH EAX
    cameraNative006edd6c_006ede61:
        PUSH dword ptr [EBP + 0fffffdd0h]
    cameraNative006edd6c_006ede67:
        CALL dword ptr [EDX + 020h]
    cameraNative006edd6c_006ede6a:
        MOV ESI,EAX
    cameraNative006edd6c_006ede6c:
        MOV ECX,dword ptr [EBP + -080h]
    cameraNative006edd6c_006ede6f:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ede71:
        PUSH ESI
    cameraNative006edd6c_006ede72:
        CALL dword ptr [EDX + 08h]
    cameraNative006edd6c_006ede75:
        TEST ESI,ESI
    cameraNative006edd6c_006ede77:
        JZ cameraNative006edd6c_006ede8e
    cameraNative006edd6c_006ede79:
        MOV dword ptr [EBP + 0fffffdcch],EDI
    cameraNative006edd6c_006ede7f:
        SHR EAX,02h
    cameraNative006edd6c_006ede82:
        MOV dword ptr [EBP + 0fffffdc8h],EAX
    cameraNative006edd6c_006ede88:
        MOV dword ptr [EBP + 0fffffdd0h],ESI
    cameraNative006edd6c_006ede8e:
        MOV EAX,00h
    cameraNative006edd6c_006ede93:
        MOV EDX,00h
    cameraNative006edd6c_006ede98:
        MOV ECX,0ffffffffh
    cameraNative006edd6c_006ede9d:
        MOV dword ptr [EBP + 0ffffff5ch],EAX
    cameraNative006edd6c_006edea3:
        MOV ESI,00h
    cameraNative006edd6c_006edea8:
        LEA EDI,[EBP + 0fffffed8h]
    cameraNative006edd6c_006edeae:
        MOV dword ptr [EBP + -078h],EDX
    cameraNative006edd6c_006edeb1:
        MOV EDX,dword ptr [stringAllocator]
    cameraNative006edd6c_006edeb7:
        MOV EAX,00h
    cameraNative006edd6c_006edebc:
        MOV dword ptr [EBP + 0ffffff60h],ECX
    cameraNative006edd6c_006edec2:
        MOV dword ptr [EBP + 0ffffff64h],ESI
    cameraNative006edd6c_006edec8:
        MOV dword ptr [EBP + 0fffffc60h],EDI
    cameraNative006edd6c_006edece:
        MOV dword ptr [EBP + 0fffffc64h],EDX
    cameraNative006edd6c_006eded4:
        MOV dword ptr [EBP + 0fffffee0h],EAX
    cameraNative006edd6c_006ededa:
        MOV dword ptr [EBP + 0fffffedch],EAX
    cameraNative006edd6c_006edee0:
        MOV dword ptr [EBP + 0fffffed8h],EAX
    cameraNative006edd6c_006edee6:
        MOV dword ptr [EBP + 0fffffee4h],EDX
    cameraNative006edd6c_006edeec:
        MOV dword ptr [EBP + -04h],02h
    cameraNative006edd6c_006edef3:
        CMP dword ptr [EBP + 0fffffc64h],00h
    cameraNative006edd6c_006edefa:
        JZ cameraNative006edd6c_006f03bb
    cameraNative006edd6c_006edf00:
        MOV dword ptr [EBP + 0fffffc70h],01h
    cameraNative006edd6c_006edf0a:
        MOV dword ptr [EBP + -04h],03h
    cameraNative006edd6c_006edf11:
        XOR EAX,EAX
    cameraNative006edd6c_006edf13:
        CMP dword ptr [EBP + 0fffffdcch],00h
    cameraNative006edd6c_006edf1a:
        MOV dword ptr [EBP + 0ffffff54h],EAX
    cameraNative006edd6c_006edf20:
        JBE cameraNative006edd6c_006ef477
    cameraNative006edd6c_006edf26:
        FLDZ
    cameraNative006edd6c_006edf28:
        FLDZ
    cameraNative006edd6c_006edf2a:
        FLDZ
    cameraNative006edd6c_006edf2c:
        FXCH st(2)
    cameraNative006edd6c_006edf2e:
        FSTP dword ptr [EBP + -074h]
    cameraNative006edd6c_006edf31:
        FLDZ
    cameraNative006edd6c_006edf33:
        FXCH
    cameraNative006edd6c_006edf35:
        FSTP dword ptr [EBP + -068h]
    cameraNative006edd6c_006edf38:
        FXCH
    cameraNative006edd6c_006edf3a:
        FSTP dword ptr [EBP + -070h]
    cameraNative006edd6c_006edf3d:
        FSTP dword ptr [EBP + -06ch]
    cameraNative006edd6c_006edf40:
        MOV ECX,dword ptr [EBX + 08h]
    cameraNative006edd6c_006edf43:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006edf45:
        LEA EAX,[EBP + 0ffffff0ch]
    cameraNative006edd6c_006edf4b:
        PUSH 04h
    cameraNative006edd6c_006edf4d:
        PUSH EAX
    cameraNative006edd6c_006edf4e:
        CALL dword ptr [EDX + 04h]
    cameraNative006edd6c_006edf51:
        MOV EAX,dword ptr [EBP + 0ffffff0ch]
    cameraNative006edd6c_006edf57:
        TEST EAX,EAX
    cameraNative006edd6c_006edf59:
        JZ cameraNative006edd6c_006eeb4a
    cameraNative006edd6c_006edf5f:
        CMP EAX,02h
    cameraNative006edd6c_006edf62:
        JZ cameraNative006edd6c_006ee6bd
    cameraNative006edd6c_006edf68:
        CMP EAX,01h
    cameraNative006edd6c_006edf6b:
        JZ cameraNative006edd6c_006ee37d
    cameraNative006edd6c_006edf71:
        CMP EAX,04h
    cameraNative006edd6c_006edf74:
        JNZ cameraNative006edd6c_006ee35f
    cameraNative006edd6c_006edf7a:
        LEA EAX,[EBP + 0fffffdf8h]
    cameraNative006edd6c_006edf80:
        MOV ECX,dword ptr [EBX + 08h]
    cameraNative006edd6c_006edf83:
        PUSH EAX
    cameraNative006edd6c_006edf84:
        CALL ReadGameCameraString
    cameraNative006edd6c_006edf89:
        MOV dword ptr [EBP + -04h],04h
    cameraNative006edd6c_006edf90:
        MOV EDI,dword ptr [EBP + 0fffffe04h]
    cameraNative006edd6c_006edf96:
        XOR EAX,EAX
    cameraNative006edd6c_006edf98:
        MOV EDX,dword ptr [EBP + 0fffffdfch]
    cameraNative006edd6c_006edf9e:
        MOV dword ptr [EBP + 0fffffed4h],EDI
    cameraNative006edd6c_006edfa4:
        TEST EDX,EDX
    cameraNative006edd6c_006edfa6:
        MOV dword ptr [EBP + 0fffffecch],EAX
    cameraNative006edd6c_006edfac:
        MOV dword ptr [EBP + 0fffffec8h],EAX
    cameraNative006edd6c_006edfb2:
        JNZ cameraNative006edd6c_006edfc4
    cameraNative006edd6c_006edfb4:
        XOR ESI,ESI
    cameraNative006edd6c_006edfb6:
        XOR EAX,EAX
    cameraNative006edd6c_006edfb8:
        MOV dword ptr [EBP + 0fffffed0h],00h
    cameraNative006edd6c_006edfc2:
        JMP cameraNative006edd6c_006edfea
    cameraNative006edd6c_006edfc4:
        MOV EAX,dword ptr [EDI]
    cameraNative006edd6c_006edfc6:
        MOV ECX,EDI
    cameraNative006edd6c_006edfc8:
        PUSH EDX
    cameraNative006edd6c_006edfc9:
        CALL dword ptr [EAX + 010h]
    cameraNative006edd6c_006edfcc:
        MOV ESI,EAX
    cameraNative006edd6c_006edfce:
        MOV EDX,dword ptr [EDI]
    cameraNative006edd6c_006edfd0:
        MOV ECX,EDI
    cameraNative006edd6c_006edfd2:
        PUSH ESI
    cameraNative006edd6c_006edfd3:
        CALL dword ptr [EDX + 08h]
    cameraNative006edd6c_006edfd6:
        MOV dword ptr [EBP + 0fffffed0h],ESI
    cameraNative006edd6c_006edfdc:
        TEST ESI,ESI
    cameraNative006edd6c_006edfde:
        JZ cameraNative006edd6c_006ee006
    cameraNative006edd6c_006edfe4:
        MOV EDX,dword ptr [EBP + 0fffffdfch]
    cameraNative006edd6c_006edfea:
        MOV dword ptr [EBP + 0fffffecch],EDX
    cameraNative006edd6c_006edff0:
        MOV dword ptr [EBP + 0fffffec8h],EAX
    cameraNative006edd6c_006edff6:
        PUSH EDX
    cameraNative006edd6c_006edff7:
        PUSH dword ptr [EBP + 0fffffe00h]
    cameraNative006edd6c_006edffd:
        PUSH ESI
    cameraNative006edd6c_006edffe:
        CALL cameraCopyMemory
    cameraNative006edd6c_006ee003:
        ADD ESP,0ch
    cameraNative006edd6c_006ee006:
        MOV dword ptr [EBP + -04h],05h
    cameraNative006edd6c_006ee00d:
        LEA EAX,[EBP + 0fffffdf8h]
    cameraNative006edd6c_006ee013:
        MOV dword ptr [EBP + 0fffffe70h],EAX
    cameraNative006edd6c_006ee019:
        MOV dword ptr [EBP + -04h],06h
    cameraNative006edd6c_006ee020:
        MOV dword ptr [EBP + -04h],05h
    cameraNative006edd6c_006ee027:
        MOV EAX,dword ptr [EBP + 0fffffe00h]
    cameraNative006edd6c_006ee02d:
        TEST EAX,EAX
    cameraNative006edd6c_006ee02f:
        JZ cameraNative006edd6c_006ee03d
    cameraNative006edd6c_006ee031:
        MOV ECX,dword ptr [EBP + 0fffffe04h]
    cameraNative006edd6c_006ee037:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ee039:
        PUSH EAX
    cameraNative006edd6c_006ee03a:
        CALL dword ptr [EDX + 024h]
    cameraNative006edd6c_006ee03d:
        PUSH dword ptr [scoreAllocator]
    cameraNative006edd6c_006ee043:
        PUSH 028h
    cameraNative006edd6c_006ee045:
        CALL cameraAllocate
    cameraNative006edd6c_006ee04a:
        MOV ESI,EAX
    cameraNative006edd6c_006ee04c:
        ADD ESP,08h
    cameraNative006edd6c_006ee04f:
        TEST ESI,ESI
    cameraNative006edd6c_006ee051:
        JZ cameraNative006edd6c_006ee078
    cameraNative006edd6c_006ee053:
        MOV EDX,dword ptr [EBP + 0fffffed0h]
    cameraNative006edd6c_006ee059:
        TEST EDX,EDX
    cameraNative006edd6c_006ee05b:
        JZ cameraNative006edd6c_006ef2b6
    cameraNative006edd6c_006ee061:
        CMP dword ptr [EBP + 0fffffecch],00h
    cameraNative006edd6c_006ee068:
        JLE cameraNative006edd6c_006ef2b6
    cameraNative006edd6c_006ee06e:
        PUSH EDX
    cameraNative006edd6c_006ee06f:
        MOV ECX,ESI
    cameraNative006edd6c_006ee071:
        CALL cameraConstructPool
    cameraNative006edd6c_006ee076:
        JMP cameraNative006edd6c_006ee07a
    cameraNative006edd6c_006ee078:
        XOR ESI,ESI
    cameraNative006edd6c_006ee07a:
        MOV dword ptr [EBP + 0ffffff08h],ESI
    cameraNative006edd6c_006ee080:
        MOV ECX,dword ptr [EBX + 08h]
    cameraNative006edd6c_006ee083:
        CALL cameraReadFloat
    cameraNative006edd6c_006ee088:
        ADD ESP,-08h
    cameraNative006edd6c_006ee08b:
        FLD dword ptr [cameraConstant00904aec]
    cameraNative006edd6c_006ee091:
        FMULP st(1), st(0)
    cameraNative006edd6c_006ee093:
        FDIV double ptr [cameraConstant009049d8]
    cameraNative006edd6c_006ee099:
        FMUL double ptr [cameraConstant009049e0]
    cameraNative006edd6c_006ee09f:
        FSTP double ptr [ESP]
    cameraNative006edd6c_006ee0a2:
        CALL cameraTanDouble
    cameraNative006edd6c_006ee0a7:
        ADD ESP,08h
    cameraNative006edd6c_006ee0aa:
        MOV EAX,dword ptr [EBP + 0ffffff08h]
    cameraNative006edd6c_006ee0b0:
        FDIVR double ptr [cameraConstant009049e8]
    cameraNative006edd6c_006ee0b6:
        MOV ECX,dword ptr [EBX + 08h]
    cameraNative006edd6c_006ee0b9:
        FSTP dword ptr [EAX + 0ch]
    cameraNative006edd6c_006ee0bc:
        CALL cameraReadWord
    cameraNative006edd6c_006ee0c1:
        MOV EDX,dword ptr [EBP + 0ffffff08h]
    cameraNative006edd6c_006ee0c7:
        MOV ECX,dword ptr [EBX + 08h]
    cameraNative006edd6c_006ee0ca:
        MOV dword ptr [EDX + 08h],EAX
    cameraNative006edd6c_006ee0cd:
        CALL cameraReadWord
    cameraNative006edd6c_006ee0d2:
        MOV dword ptr [EBP + -080h],EAX
    cameraNative006edd6c_006ee0d5:
        XOR EAX,EAX
    cameraNative006edd6c_006ee0d7:
        MOV EDX,dword ptr [EBP + -080h]
    cameraNative006edd6c_006ee0da:
        TEST EDX,EDX
    cameraNative006edd6c_006ee0dc:
        MOV dword ptr [EBP + 0ffffff58h],EAX
    cameraNative006edd6c_006ee0e2:
        JLE cameraNative006edd6c_006ef308
    cameraNative006edd6c_006ee0e8:
        LEA EAX,[EBP + 0fffffee8h]
    cameraNative006edd6c_006ee0ee:
        MOV ECX,dword ptr [EBX + 08h]
    cameraNative006edd6c_006ee0f1:
        PUSH EAX
    cameraNative006edd6c_006ee0f2:
        CALL ReadGameCameraString
    cameraNative006edd6c_006ee0f7:
        MOV dword ptr [EBP + -04h],07h
    cameraNative006edd6c_006ee0fe:
        MOV EDI,dword ptr [EBP + 0fffffef4h]
    cameraNative006edd6c_006ee104:
        XOR EAX,EAX
    cameraNative006edd6c_006ee106:
        MOV EDX,dword ptr [EBP + 0fffffeech]
    cameraNative006edd6c_006ee10c:
        MOV dword ptr [EBP + 0ffffff30h],EDI
    cameraNative006edd6c_006ee112:
        TEST EDX,EDX
    cameraNative006edd6c_006ee114:
        MOV dword ptr [EBP + 0ffffff28h],EAX
    cameraNative006edd6c_006ee11a:
        MOV dword ptr [EBP + 0ffffff24h],EAX
    cameraNative006edd6c_006ee120:
        JNZ cameraNative006edd6c_006ee132
    cameraNative006edd6c_006ee122:
        XOR ESI,ESI
    cameraNative006edd6c_006ee124:
        XOR EAX,EAX
    cameraNative006edd6c_006ee126:
        MOV dword ptr [EBP + 0ffffff2ch],00h
    cameraNative006edd6c_006ee130:
        JMP cameraNative006edd6c_006ee158
    cameraNative006edd6c_006ee132:
        MOV EAX,dword ptr [EDI]
    cameraNative006edd6c_006ee134:
        MOV ECX,EDI
    cameraNative006edd6c_006ee136:
        PUSH EDX
    cameraNative006edd6c_006ee137:
        CALL dword ptr [EAX + 010h]
    cameraNative006edd6c_006ee13a:
        MOV ESI,EAX
    cameraNative006edd6c_006ee13c:
        MOV EDX,dword ptr [EDI]
    cameraNative006edd6c_006ee13e:
        MOV ECX,EDI
    cameraNative006edd6c_006ee140:
        PUSH ESI
    cameraNative006edd6c_006ee141:
        CALL dword ptr [EDX + 08h]
    cameraNative006edd6c_006ee144:
        MOV dword ptr [EBP + 0ffffff2ch],ESI
    cameraNative006edd6c_006ee14a:
        TEST ESI,ESI
    cameraNative006edd6c_006ee14c:
        JZ cameraNative006edd6c_006ee174
    cameraNative006edd6c_006ee152:
        MOV EDX,dword ptr [EBP + 0fffffeech]
    cameraNative006edd6c_006ee158:
        MOV dword ptr [EBP + 0ffffff28h],EDX
    cameraNative006edd6c_006ee15e:
        MOV dword ptr [EBP + 0ffffff24h],EAX
    cameraNative006edd6c_006ee164:
        PUSH EDX
    cameraNative006edd6c_006ee165:
        PUSH dword ptr [EBP + 0fffffef0h]
    cameraNative006edd6c_006ee16b:
        PUSH ESI
    cameraNative006edd6c_006ee16c:
        CALL cameraCopyMemory
    cameraNative006edd6c_006ee171:
        ADD ESP,0ch
    cameraNative006edd6c_006ee174:
        MOV dword ptr [EBP + -04h],08h
    cameraNative006edd6c_006ee17b:
        LEA EAX,[EBP + 0fffffee8h]
    cameraNative006edd6c_006ee181:
        MOV dword ptr [EBP + 0ffffff20h],EAX
    cameraNative006edd6c_006ee187:
        MOV dword ptr [EBP + -04h],09h
    cameraNative006edd6c_006ee18e:
        MOV dword ptr [EBP + -04h],08h
    cameraNative006edd6c_006ee195:
        MOV EAX,dword ptr [EBP + 0fffffef0h]
    cameraNative006edd6c_006ee19b:
        TEST EAX,EAX
    cameraNative006edd6c_006ee19d:
        JZ cameraNative006edd6c_006ee1ab
    cameraNative006edd6c_006ee19f:
        MOV ECX,dword ptr [EBP + 0fffffef4h]
    cameraNative006edd6c_006ee1a5:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ee1a7:
        PUSH EAX
    cameraNative006edd6c_006ee1a8:
        CALL dword ptr [EDX + 024h]
    cameraNative006edd6c_006ee1ab:
        MOV EAX,dword ptr [EBP + 0ffffff2ch]
    cameraNative006edd6c_006ee1b1:
        TEST EAX,EAX
    cameraNative006edd6c_006ee1b3:
        JZ cameraNative006edd6c_006ef46d
    cameraNative006edd6c_006ee1b9:
        CMP dword ptr [EBP + 0ffffff28h],00h
    cameraNative006edd6c_006ee1c0:
        JLE cameraNative006edd6c_006ef46d
    cameraNative006edd6c_006ee1c6:
        PUSH offset cameraAnywhereCapitalText
    cameraNative006edd6c_006ee1cb:
        PUSH EAX
    cameraNative006edd6c_006ee1cc:
        CALL cameraCompareStrings
    cameraNative006edd6c_006ee1d1:
        ADD ESP,08h
    cameraNative006edd6c_006ee1d4:
        TEST EAX,EAX
    cameraNative006edd6c_006ee1d6:
        JNZ cameraNative006edd6c_006ee1f5
    cameraNative006edd6c_006ee1d8:
        MOV EAX,dword ptr [EBP + -078h]
    cameraNative006edd6c_006ee1db:
        TEST EAX,EAX
    cameraNative006edd6c_006ee1dd:
        JNZ cameraNative006edd6c_006ee1f5
    cameraNative006edd6c_006ee1df:
        MOV EAX,01h
    cameraNative006edd6c_006ee1e4:
        MOV ECX,dword ptr [EBP + -044h]
    cameraNative006edd6c_006ee1e7:
        MOV dword ptr [EBP + -078h],EAX
    cameraNative006edd6c_006ee1ea:
        CALL cameraNative006f05d0
    cameraNative006edd6c_006ee1ef:
        MOV dword ptr [EBP + 0ffffff60h],EAX
    cameraNative006edd6c_006ee1f5:
        MOV EAX,dword ptr [EBP + 0ffffff2ch]
    cameraNative006edd6c_006ee1fb:
        TEST EAX,EAX
    cameraNative006edd6c_006ee1fd:
        JZ cameraNative006edd6c_006ef463
    cameraNative006edd6c_006ee203:
        CMP dword ptr [EBP + 0ffffff28h],00h
    cameraNative006edd6c_006ee20a:
        JLE cameraNative006edd6c_006ef463
    cameraNative006edd6c_006ee210:
        MOV ECX,dword ptr [EBP + -044h]
    cameraNative006edd6c_006ee213:
        MOV EDX,dword ptr [EBP + 0ffffff08h]
    cameraNative006edd6c_006ee219:
        MOV dword ptr [EBP + 0ffffff38h],ECX
    cameraNative006edd6c_006ee21f:
        MOV dword ptr [EBP + 0ffffff3ch],EAX
    cameraNative006edd6c_006ee225:
        MOV dword ptr [EBP + 0ffffff40h],EDX
    cameraNative006edd6c_006ee22b:
        MOV EDI,dword ptr [ECX + 04h]
    cameraNative006edd6c_006ee22e:
        DEC EDI
    cameraNative006edd6c_006ee22f:
        TEST EDI,EDI
    cameraNative006edd6c_006ee231:
        JL cameraNative006edd6c_006ef2c0
    cameraNative006edd6c_006ee237:
        LEA ESI,[EDI + EDI*01h]
    cameraNative006edd6c_006ee23a:
        ADD ESI,ESI
    cameraNative006edd6c_006ee23c:
        SUB ESI,EDI
    cameraNative006edd6c_006ee23e:
        ADD ESI,ESI
    cameraNative006edd6c_006ee240:
        ADD ESI,ESI
    cameraNative006edd6c_006ee242:
        LEA EDX,[ESI + ESI*01h]
    cameraNative006edd6c_006ee245:
        ADD EDX,EDX
    cameraNative006edd6c_006ee247:
        ADD EDX,EDX
    cameraNative006edd6c_006ee249:
        MOV dword ptr [EBP + -034h],EDX
    cameraNative006edd6c_006ee24c:
        MOV EDX,dword ptr [ECX + 08h]
    cameraNative006edd6c_006ee24f:
        MOV ECX,dword ptr [EDX + ESI*08h + 08h]
    cameraNative006edd6c_006ee253:
        TEST ECX,ECX
    cameraNative006edd6c_006ee255:
        JZ cameraNative006edd6c_006ef459
    cameraNative006edd6c_006ee25b:
        CMP dword ptr [EDX + ESI*08h + 04h],00h
    cameraNative006edd6c_006ee260:
        JLE cameraNative006edd6c_006ef459
    cameraNative006edd6c_006ee266:
        PUSH EAX
    cameraNative006edd6c_006ee267:
        PUSH ECX
    cameraNative006edd6c_006ee268:
        CALL cameraCompareStrings
    cameraNative006edd6c_006ee26d:
        ADD ESP,08h
    cameraNative006edd6c_006ee270:
        TEST EAX,EAX
    cameraNative006edd6c_006ee272:
        JNZ cameraNative006edd6c_006ee345
    cameraNative006edd6c_006ee278:
        MOV EDX,dword ptr [EBP + 0ffffff38h]
    cameraNative006edd6c_006ee27e:
        MOV ECX,dword ptr [EDX + 08h]
    cameraNative006edd6c_006ee281:
        MOV EAX,dword ptr [EBP + -034h]
    cameraNative006edd6c_006ee284:
        MOV dword ptr [EBP + -040h],ECX
    cameraNative006edd6c_006ee287:
        LEA EAX,[ECX + EAX*01h + 050h]
    cameraNative006edd6c_006ee28b:
        MOV ECX,dword ptr [EAX + 04h]
    cameraNative006edd6c_006ee28e:
        MOV dword ptr [EBP + -034h],EAX
    cameraNative006edd6c_006ee291:
        LEA EDX,[ECX + 01h]
    cameraNative006edd6c_006ee294:
        MOV EAX,dword ptr [EAX]
    cameraNative006edd6c_006ee296:
        CMP EDX,EAX
    cameraNative006edd6c_006ee298:
        JG cameraNative006edd6c_006ee2bb
    cameraNative006edd6c_006ee29a:
        ADD ECX,ECX
    cameraNative006edd6c_006ee29c:
        ADD ECX,ECX
    cameraNative006edd6c_006ee29e:
        MOV EAX,dword ptr [EBP + -040h]
    cameraNative006edd6c_006ee2a1:
        ADD ECX,dword ptr [EAX + ESI*08h + 058h]
    cameraNative006edd6c_006ee2a5:
        MOV EDX,dword ptr [EBP + 0ffffff40h]
    cameraNative006edd6c_006ee2ab:
        MOV dword ptr [ECX],EDX
    cameraNative006edd6c_006ee2ad:
        MOV EDX,dword ptr [EAX + ESI*08h + 054h]
    cameraNative006edd6c_006ee2b1:
        INC EDX
    cameraNative006edd6c_006ee2b2:
        MOV dword ptr [EAX + ESI*08h + 054h],EDX
    cameraNative006edd6c_006ee2b6:
        JMP cameraNative006edd6c_006ee345
    cameraNative006edd6c_006ee2bb:
        JLE cameraNative006edd6c_006ee2d7
    cameraNative006edd6c_006ee2bd:
        ADD ECX,08h
    cameraNative006edd6c_006ee2c0:
        MOV EAX,080000001h
    cameraNative006edd6c_006ee2c5:
        IMUL ECX
    cameraNative006edd6c_006ee2c7:
        ADD EDX,ECX
    cameraNative006edd6c_006ee2c9:
        SAR EDX,02h
    cameraNative006edd6c_006ee2cc:
        SAR ECX,01fh
    cameraNative006edd6c_006ee2cf:
        SUB EDX,ECX
    cameraNative006edd6c_006ee2d1:
        ADD EDX,EDX
    cameraNative006edd6c_006ee2d3:
        ADD EDX,EDX
    cameraNative006edd6c_006ee2d5:
        ADD EDX,EDX
    cameraNative006edd6c_006ee2d7:
        MOV dword ptr [EBP + 0ffffff50h],EDI
    cameraNative006edd6c_006ee2dd:
        MOV EDI,dword ptr [EBP + -040h]
    cameraNative006edd6c_006ee2e0:
        MOV ECX,dword ptr [EDI + ESI*08h + 05ch]
    cameraNative006edd6c_006ee2e4:
        MOV dword ptr [EBP + -038h],ECX
    cameraNative006edd6c_006ee2e7:
        ADD EDX,EDX
    cameraNative006edd6c_006ee2e9:
        ADD EDX,EDX
    cameraNative006edd6c_006ee2eb:
        MOV EAX,dword ptr [ECX]
    cameraNative006edd6c_006ee2ed:
        PUSH EDX
    cameraNative006edd6c_006ee2ee:
        PUSH dword ptr [EDI + ESI*08h + 058h]
    cameraNative006edd6c_006ee2f2:
        MOV EDI,dword ptr [EBP + 0ffffff50h]
    cameraNative006edd6c_006ee2f8:
        CALL dword ptr [EAX + 020h]
    cameraNative006edd6c_006ee2fb:
        MOV dword ptr [EBP + -03ch],EAX
    cameraNative006edd6c_006ee2fe:
        MOV ECX,dword ptr [EBP + -038h]
    cameraNative006edd6c_006ee301:
        MOV EAX,dword ptr [ECX]
    cameraNative006edd6c_006ee303:
        MOV EDX,dword ptr [EBP + -03ch]
    cameraNative006edd6c_006ee306:
        PUSH EDX
    cameraNative006edd6c_006ee307:
        CALL dword ptr [EAX + 08h]
    cameraNative006edd6c_006ee30a:
        MOV EDX,dword ptr [EBP + -03ch]
    cameraNative006edd6c_006ee30d:
        TEST EDX,EDX
    cameraNative006edd6c_006ee30f:
        JZ cameraNative006edd6c_006ef421
    cameraNative006edd6c_006ee315:
        SHR EAX,02h
    cameraNative006edd6c_006ee318:
        MOV EDX,dword ptr [EBP + -040h]
    cameraNative006edd6c_006ee31b:
        MOV dword ptr [EDX + ESI*08h + 050h],EAX
    cameraNative006edd6c_006ee31f:
        MOV EAX,dword ptr [EBP + -03ch]
    cameraNative006edd6c_006ee322:
        MOV dword ptr [EDX + ESI*08h + 058h],EAX
    cameraNative006edd6c_006ee326:
        MOV EDX,dword ptr [EDX + ESI*08h + 054h]
    cameraNative006edd6c_006ee32a:
        ADD EDX,EDX
    cameraNative006edd6c_006ee32c:
        ADD EDX,EDX
    cameraNative006edd6c_006ee32e:
        MOV EAX,dword ptr [EBP + 0ffffff40h]
    cameraNative006edd6c_006ee334:
        ADD EDX,dword ptr [EBP + -03ch]
    cameraNative006edd6c_006ee337:
        MOV dword ptr [EDX],EAX
    cameraNative006edd6c_006ee339:
        MOV EAX,dword ptr [EBP + -040h]
    cameraNative006edd6c_006ee33c:
        MOV EDX,dword ptr [EAX + ESI*08h + 054h]
    cameraNative006edd6c_006ee340:
        INC EDX
    cameraNative006edd6c_006ee341:
        MOV dword ptr [EAX + ESI*08h + 054h],EDX
    cameraNative006edd6c_006ee345:
        DEC EDI
    cameraNative006edd6c_006ee346:
        TEST EDI,EDI
    cameraNative006edd6c_006ee348:
        JL cameraNative006edd6c_006ef2c0
    cameraNative006edd6c_006ee34e:
        MOV ECX,dword ptr [EBP + 0ffffff38h]
    cameraNative006edd6c_006ee354:
        MOV EAX,dword ptr [EBP + 0ffffff3ch]
    cameraNative006edd6c_006ee35a:
        JMP cameraNative006edd6c_006ee237
    cameraNative006edd6c_006ee35f:
        MOV EAX,dword ptr [EBP + 0ffffff54h]
    cameraNative006edd6c_006ee365:
        INC EAX
    cameraNative006edd6c_006ee366:
        CMP EAX,dword ptr [EBP + 0fffffdcch]
    cameraNative006edd6c_006ee36c:
        MOV dword ptr [EBP + 0ffffff54h],EAX
    cameraNative006edd6c_006ee372:
        JC cameraNative006edd6c_006edf40
    cameraNative006edd6c_006ee378:
        JMP cameraNative006edd6c_006ef477
    cameraNative006edd6c_006ee37d:
        MOV ECX,dword ptr [EBX + 08h]
    cameraNative006edd6c_006ee380:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ee382:
        LEA EAX,[EBP + 0fffffe1ch]
    cameraNative006edd6c_006ee388:
        PUSH 04h
    cameraNative006edd6c_006ee38a:
        PUSH EAX
    cameraNative006edd6c_006ee38b:
        CALL dword ptr [EDX + 04h]
    cameraNative006edd6c_006ee38e:
        MOV EAX,dword ptr [EBP + 0fffffe1ch]
    cameraNative006edd6c_006ee394:
        CMP EAX,05051514h
    cameraNative006edd6c_006ee399:
        JZ cameraNative006edd6c_006ee3a2
    cameraNative006edd6c_006ee39b:
        XOR EAX,EAX
    cameraNative006edd6c_006ee39d:
        JMP cameraNative006edd6c_006ee492
    cameraNative006edd6c_006ee3a2:
        MOV ECX,dword ptr [EBX + 08h]
    cameraNative006edd6c_006ee3a5:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ee3a7:
        LEA EAX,[EBP + 0fffffe18h]
    cameraNative006edd6c_006ee3ad:
        PUSH 04h
    cameraNative006edd6c_006ee3af:
        PUSH EAX
    cameraNative006edd6c_006ee3b0:
        CALL dword ptr [EDX + 04h]
    cameraNative006edd6c_006ee3b3:
        MOV EAX,dword ptr [EBP + 0fffffe18h]
    cameraNative006edd6c_006ee3b9:
        LEA EDX,[EAX + 01h]
    cameraNative006edd6c_006ee3bc:
        CMP EDX,dword ptr [EBP + 0fffffed8h]
    cameraNative006edd6c_006ee3c2:
        MOV dword ptr [EBP + 0ffffff58h],EDX
    cameraNative006edd6c_006ee3c8:
        JG cameraNative006edd6c_006ee3d8
    cameraNative006edd6c_006ee3ca:
        MOV ESI,dword ptr [EBP + 0fffffee0h]
    cameraNative006edd6c_006ee3d0:
        MOV dword ptr [EBP + 0fffffedch],EDX
    cameraNative006edd6c_006ee3d6:
        JMP cameraNative006edd6c_006ee427
    cameraNative006edd6c_006ee3d8:
        MOV ECX,dword ptr [EBP + 0fffffee4h]
    cameraNative006edd6c_006ee3de:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ee3e0:
        MOV EAX,dword ptr [EBP + 0ffffff58h]
    cameraNative006edd6c_006ee3e6:
        MOV dword ptr [EBP + -080h],ECX
    cameraNative006edd6c_006ee3e9:
        PUSH EAX
    cameraNative006edd6c_006ee3ea:
        PUSH dword ptr [EBP + 0fffffee0h]
    cameraNative006edd6c_006ee3f0:
        CALL dword ptr [EDX + 020h]
    cameraNative006edd6c_006ee3f3:
        MOV ESI,EAX
    cameraNative006edd6c_006ee3f5:
        MOV ECX,dword ptr [EBP + -080h]
    cameraNative006edd6c_006ee3f8:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ee3fa:
        PUSH ESI
    cameraNative006edd6c_006ee3fb:
        CALL dword ptr [EDX + 08h]
    cameraNative006edd6c_006ee3fe:
        TEST ESI,ESI
    cameraNative006edd6c_006ee400:
        JZ cameraNative006edd6c_006f003a
    cameraNative006edd6c_006ee406:
        MOV EDX,dword ptr [EBP + 0ffffff58h]
    cameraNative006edd6c_006ee40c:
        SHR EAX,00h
    cameraNative006edd6c_006ee40f:
        MOV dword ptr [EBP + 0fffffedch],EDX
    cameraNative006edd6c_006ee415:
        MOV dword ptr [EBP + 0fffffed8h],EAX
    cameraNative006edd6c_006ee41b:
        MOV dword ptr [EBP + 0fffffee0h],ESI
    cameraNative006edd6c_006ee421:
        MOV EAX,dword ptr [EBP + 0fffffe18h]
    cameraNative006edd6c_006ee427:
        TEST ESI,ESI
    cameraNative006edd6c_006ee429:
        JZ cameraNative006edd6c_006f0030
    cameraNative006edd6c_006ee42f:
        CMP dword ptr [EBP + 0fffffedch],00h
    cameraNative006edd6c_006ee436:
        JLE cameraNative006edd6c_006f0030
    cameraNative006edd6c_006ee43c:
        MOV ECX,dword ptr [EBX + 08h]
    cameraNative006edd6c_006ee43f:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ee441:
        PUSH EAX
    cameraNative006edd6c_006ee442:
        PUSH ESI
    cameraNative006edd6c_006ee443:
        CALL dword ptr [EDX + 04h]
    cameraNative006edd6c_006ee446:
        MOV EDX,dword ptr [EBP + 0fffffee0h]
    cameraNative006edd6c_006ee44c:
        TEST EDX,EDX
    cameraNative006edd6c_006ee44e:
        JZ cameraNative006edd6c_006f0026
    cameraNative006edd6c_006ee454:
        CMP dword ptr [EBP + 0fffffedch],00h
    cameraNative006edd6c_006ee45b:
        JLE cameraNative006edd6c_006f0026
    cameraNative006edd6c_006ee461:
        MOV EAX,dword ptr [EBP + 0fffffe18h]
    cameraNative006edd6c_006ee467:
        MOV ECX,dword ptr [EBX + 08h]
    cameraNative006edd6c_006ee46a:
        MOV byte ptr [EDX + EAX*01h],00h
    cameraNative006edd6c_006ee46e:
        MOV ESI,dword ptr [ECX]
    cameraNative006edd6c_006ee470:
        LEA EDX,[EBP + 0fffffe98h]
    cameraNative006edd6c_006ee476:
        PUSH 030h
    cameraNative006edd6c_006ee478:
        PUSH EDX
    cameraNative006edd6c_006ee479:
        CALL dword ptr [ESI + 04h]
    cameraNative006edd6c_006ee47c:
        MOV ECX,dword ptr [EBX + 08h]
    cameraNative006edd6c_006ee47f:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ee481:
        LEA EAX,[EBP + 0fffffda4h]
    cameraNative006edd6c_006ee487:
        PUSH 0ch
    cameraNative006edd6c_006ee489:
        PUSH EAX
    cameraNative006edd6c_006ee48a:
        CALL dword ptr [EDX + 04h]
    cameraNative006edd6c_006ee48d:
        MOV EAX,01h
    cameraNative006edd6c_006ee492:
        TEST EAX,EAX
    cameraNative006edd6c_006ee494:
        JZ cameraNative006edd6c_006effa1
    cameraNative006edd6c_006ee49a:
        MOV dword ptr [EBP + 0fffffe24h],00h
    cameraNative006edd6c_006ee4a4:
        PUSH 018h
    cameraNative006edd6c_006ee4a6:
        CALL cameraAllocateKeys
    cameraNative006edd6c_006ee4ab:
        MOV dword ptr [EBP + -080h],EAX
    cameraNative006edd6c_006ee4ae:
        ADD ESP,04h
    cameraNative006edd6c_006ee4b1:
        MOV dword ptr [EBP + 0fffffdb8h],EAX
    cameraNative006edd6c_006ee4b7:
        MOV dword ptr [EBP + 0fffffde4h],00h
    cameraNative006edd6c_006ee4c1:
        MOV dword ptr [EBP + -04h],0dh
    cameraNative006edd6c_006ee4c8:
        TEST EAX,EAX
    cameraNative006edd6c_006ee4ca:
        JZ cameraNative006edd6c_006ee4f1
    cameraNative006edd6c_006ee4cc:
        MOV EAX,01h
    cameraNative006edd6c_006ee4d1:
        MOV ECX,dword ptr [EBP + -080h]
    cameraNative006edd6c_006ee4d4:
        MOV dword ptr [EBP + 0fffffe24h],EAX
    cameraNative006edd6c_006ee4da:
        MOV dword ptr [EBP + 0fffffde4h],EAX
    cameraNative006edd6c_006ee4e0:
        CALL cameraConstructCollection
    cameraNative006edd6c_006ee4e5:
        MOV dword ptr [EBP + 0fffffe24h],00h
    cameraNative006edd6c_006ee4ef:
        JMP cameraNative006edd6c_006ee4f6
    cameraNative006edd6c_006ee4f1:
        XOR EAX,EAX
    cameraNative006edd6c_006ee4f3:
        MOV dword ptr [EBP + -080h],EAX
    cameraNative006edd6c_006ee4f6:
        MOV dword ptr [EBP + -04h],03h
    cameraNative006edd6c_006ee4fd:
        MOV EAX,dword ptr [EBP + -080h]
    cameraNative006edd6c_006ee500:
        MOV dword ptr [EBP + 0ffffff10h],EAX
    cameraNative006edd6c_006ee506:
        MOV dword ptr [EBP + 0fffffe20h],00h
    cameraNative006edd6c_006ee510:
        PUSH 03ch
    cameraNative006edd6c_006ee512:
        CALL cameraAllocateKeys
    cameraNative006edd6c_006ee517:
        MOV dword ptr [EBP + -080h],EAX
    cameraNative006edd6c_006ee51a:
        ADD ESP,04h
    cameraNative006edd6c_006ee51d:
        MOV dword ptr [EBP + 0fffffdb4h],EAX
    cameraNative006edd6c_006ee523:
        MOV dword ptr [EBP + 0fffffde0h],00h
    cameraNative006edd6c_006ee52d:
        MOV dword ptr [EBP + -04h],0eh
    cameraNative006edd6c_006ee534:
        TEST EAX,EAX
    cameraNative006edd6c_006ee536:
        JZ cameraNative006edd6c_006ee55d
    cameraNative006edd6c_006ee538:
        MOV EAX,01h
    cameraNative006edd6c_006ee53d:
        MOV ECX,dword ptr [EBP + -080h]
    cameraNative006edd6c_006ee540:
        MOV dword ptr [EBP + 0fffffe20h],EAX
    cameraNative006edd6c_006ee546:
        MOV dword ptr [EBP + 0fffffde0h],EAX
    cameraNative006edd6c_006ee54c:
        CALL cameraConstructPose
    cameraNative006edd6c_006ee551:
        MOV dword ptr [EBP + 0fffffe20h],00h
    cameraNative006edd6c_006ee55b:
        JMP cameraNative006edd6c_006ee562
    cameraNative006edd6c_006ee55d:
        XOR EAX,EAX
    cameraNative006edd6c_006ee55f:
        MOV dword ptr [EBP + -080h],EAX
    cameraNative006edd6c_006ee562:
        MOV EDX,dword ptr [EBP + 0ffffff10h]
    cameraNative006edd6c_006ee568:
        MOV EAX,dword ptr [EBP + -080h]
    cameraNative006edd6c_006ee56b:
        MOV dword ptr [EDX + 010h],EAX
    cameraNative006edd6c_006ee56e:
        MOV dword ptr [EBP + -04h],03h
    cameraNative006edd6c_006ee575:
        MOV ECX,dword ptr [EBP + 0fffffdech]
    cameraNative006edd6c_006ee57b:
        LEA EDX,[ECX + 01h]
    cameraNative006edd6c_006ee57e:
        MOV EAX,dword ptr [EBP + 0fffffde8h]
    cameraNative006edd6c_006ee584:
        CMP EDX,EAX
    cameraNative006edd6c_006ee586:
        JG cameraNative006edd6c_006ee5a9
    cameraNative006edd6c_006ee588:
        ADD ECX,ECX
    cameraNative006edd6c_006ee58a:
        ADD ECX,ECX
    cameraNative006edd6c_006ee58c:
        ADD ECX,dword ptr [EBP + 0fffffdf0h]
    cameraNative006edd6c_006ee592:
        MOV EAX,dword ptr [EBP + 0ffffff10h]
    cameraNative006edd6c_006ee598:
        MOV dword ptr [ECX],EAX
    cameraNative006edd6c_006ee59a:
        MOV EDX,dword ptr [EBP + 0fffffdech]
    cameraNative006edd6c_006ee5a0:
        INC EDX
    cameraNative006edd6c_006ee5a1:
        MOV dword ptr [EBP + 0fffffdech],EDX
    cameraNative006edd6c_006ee5a7:
        JMP cameraNative006edd6c_006ee621
    cameraNative006edd6c_006ee5a9:
        JLE cameraNative006edd6c_006ee5c5
    cameraNative006edd6c_006ee5ab:
        ADD ECX,08h
    cameraNative006edd6c_006ee5ae:
        MOV EAX,080000001h
    cameraNative006edd6c_006ee5b3:
        IMUL ECX
    cameraNative006edd6c_006ee5b5:
        ADD EDX,ECX
    cameraNative006edd6c_006ee5b7:
        SAR EDX,02h
    cameraNative006edd6c_006ee5ba:
        SAR ECX,01fh
    cameraNative006edd6c_006ee5bd:
        SUB EDX,ECX
    cameraNative006edd6c_006ee5bf:
        ADD EDX,EDX
    cameraNative006edd6c_006ee5c1:
        ADD EDX,EDX
    cameraNative006edd6c_006ee5c3:
        ADD EDX,EDX
    cameraNative006edd6c_006ee5c5:
        MOV ECX,dword ptr [EBP + 0fffffdf4h]
    cameraNative006edd6c_006ee5cb:
        ADD EDX,EDX
    cameraNative006edd6c_006ee5cd:
        ADD EDX,EDX
    cameraNative006edd6c_006ee5cf:
        MOV dword ptr [EBP + -080h],ECX
    cameraNative006edd6c_006ee5d2:
        MOV EAX,dword ptr [ECX]
    cameraNative006edd6c_006ee5d4:
        PUSH EDX
    cameraNative006edd6c_006ee5d5:
        PUSH dword ptr [EBP + 0fffffdf0h]
    cameraNative006edd6c_006ee5db:
        CALL dword ptr [EAX + 020h]
    cameraNative006edd6c_006ee5de:
        MOV ESI,EAX
    cameraNative006edd6c_006ee5e0:
        MOV ECX,dword ptr [EBP + -080h]
    cameraNative006edd6c_006ee5e3:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ee5e5:
        PUSH ESI
    cameraNative006edd6c_006ee5e6:
        CALL dword ptr [EDX + 08h]
    cameraNative006edd6c_006ee5e9:
        TEST ESI,ESI
    cameraNative006edd6c_006ee5eb:
        JZ cameraNative006edd6c_006eff6b
    cameraNative006edd6c_006ee5f1:
        SHR EAX,02h
    cameraNative006edd6c_006ee5f4:
        MOV EDX,dword ptr [EBP + 0fffffdech]
    cameraNative006edd6c_006ee5fa:
        MOV dword ptr [EBP + 0fffffde8h],EAX
    cameraNative006edd6c_006ee600:
        MOV dword ptr [EBP + 0fffffdf0h],ESI
    cameraNative006edd6c_006ee606:
        ADD EDX,EDX
    cameraNative006edd6c_006ee608:
        ADD EDX,EDX
    cameraNative006edd6c_006ee60a:
        ADD ESI,EDX
    cameraNative006edd6c_006ee60c:
        MOV EDX,dword ptr [EBP + 0ffffff10h]
    cameraNative006edd6c_006ee612:
        MOV dword ptr [ESI],EDX
    cameraNative006edd6c_006ee614:
        MOV EDX,dword ptr [EBP + 0fffffdech]
    cameraNative006edd6c_006ee61a:
        INC EDX
    cameraNative006edd6c_006ee61b:
        MOV dword ptr [EBP + 0fffffdech],EDX
    cameraNative006edd6c_006ee621:
        MOV ECX,dword ptr [EBX + 08h]
    cameraNative006edd6c_006ee624:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ee626:
        LEA EAX,[EBP + 0fffffe0ch]
    cameraNative006edd6c_006ee62c:
        PUSH 04h
    cameraNative006edd6c_006ee62e:
        PUSH EAX
    cameraNative006edd6c_006ee62f:
        CALL dword ptr [EDX + 04h]
    cameraNative006edd6c_006ee632:
        MOV EDI,dword ptr [EBP + 0ffffff10h]
    cameraNative006edd6c_006ee638:
        MOV ESI,dword ptr [EBP + 0fffffe0ch]
    cameraNative006edd6c_006ee63e:
        CMP ESI,dword ptr [EDI]
    cameraNative006edd6c_006ee640:
        JG cameraNative006edd6c_006ee647
    cameraNative006edd6c_006ee642:
        MOV dword ptr [EDI + 04h],ESI
    cameraNative006edd6c_006ee645:
        JMP cameraNative006edd6c_006ee687
    cameraNative006edd6c_006ee647:
        MOV ECX,dword ptr [EDI + 0ch]
    cameraNative006edd6c_006ee64a:
        LEA EDX,[ESI + ESI*01h]
    cameraNative006edd6c_006ee64d:
        ADD EDX,EDX
    cameraNative006edd6c_006ee64f:
        MOV dword ptr [EBP + -080h],ECX
    cameraNative006edd6c_006ee652:
        MOV EAX,dword ptr [ECX]
    cameraNative006edd6c_006ee654:
        PUSH EDX
    cameraNative006edd6c_006ee655:
        PUSH dword ptr [EDI + 08h]
    cameraNative006edd6c_006ee658:
        CALL dword ptr [EAX + 020h]
    cameraNative006edd6c_006ee65b:
        MOV dword ptr [EBP + 0ffffff58h],EAX
    cameraNative006edd6c_006ee661:
        MOV ECX,dword ptr [EBP + -080h]
    cameraNative006edd6c_006ee664:
        MOV EAX,dword ptr [ECX]
    cameraNative006edd6c_006ee666:
        MOV EDX,dword ptr [EBP + 0ffffff58h]
    cameraNative006edd6c_006ee66c:
        PUSH EDX
    cameraNative006edd6c_006ee66d:
        CALL dword ptr [EAX + 08h]
    cameraNative006edd6c_006ee670:
        MOV EDX,dword ptr [EBP + 0ffffff58h]
    cameraNative006edd6c_006ee676:
        TEST EDX,EDX
    cameraNative006edd6c_006ee678:
        JZ cameraNative006edd6c_006ee687
    cameraNative006edd6c_006ee67a:
        MOV dword ptr [EDI + 04h],ESI
    cameraNative006edd6c_006ee67d:
        SHR EAX,02h
    cameraNative006edd6c_006ee680:
        MOV dword ptr [EDI],EAX
    cameraNative006edd6c_006ee682:
        MOV EAX,EDX
    cameraNative006edd6c_006ee684:
        MOV dword ptr [EDI + 08h],EAX
    cameraNative006edd6c_006ee687:
        XOR ESI,ESI
    cameraNative006edd6c_006ee689:
        MOV EDX,dword ptr [EBP + 0ffffff10h]
    cameraNative006edd6c_006ee68f:
        CMP dword ptr [EDX + 04h],00h
    cameraNative006edd6c_006ee693:
        JBE cameraNative006edd6c_006ef825
    cameraNative006edd6c_006ee699:
        LEA EAX,[ESI + ESI*01h]
    cameraNative006edd6c_006ee69c:
        ADD EAX,EAX
    cameraNative006edd6c_006ee69e:
        MOV ECX,dword ptr [EBX + 08h]
    cameraNative006edd6c_006ee6a1:
        ADD EAX,dword ptr [EDX + 08h]
    cameraNative006edd6c_006ee6a4:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ee6a6:
        PUSH 04h
    cameraNative006edd6c_006ee6a8:
        PUSH EAX
    cameraNative006edd6c_006ee6a9:
        CALL dword ptr [EDX + 04h]
    cameraNative006edd6c_006ee6ac:
        INC ESI
    cameraNative006edd6c_006ee6ad:
        MOV EDX,dword ptr [EBP + 0ffffff10h]
    cameraNative006edd6c_006ee6b3:
        CMP ESI,dword ptr [EDX + 04h]
    cameraNative006edd6c_006ee6b6:
        JC cameraNative006edd6c_006ee699
    cameraNative006edd6c_006ee6b8:
        JMP cameraNative006edd6c_006ef825
    cameraNative006edd6c_006ee6bd:
        MOV ECX,dword ptr [EBX + 08h]
    cameraNative006edd6c_006ee6c0:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ee6c2:
        LEA EAX,[EBP + 0fffffe30h]
    cameraNative006edd6c_006ee6c8:
        PUSH 04h
    cameraNative006edd6c_006ee6ca:
        PUSH EAX
    cameraNative006edd6c_006ee6cb:
        CALL dword ptr [EDX + 04h]
    cameraNative006edd6c_006ee6ce:
        MOV EAX,dword ptr [EBP + 0fffffe30h]
    cameraNative006edd6c_006ee6d4:
        CMP EAX,05051514h
    cameraNative006edd6c_006ee6d9:
        JZ cameraNative006edd6c_006ee6e2
    cameraNative006edd6c_006ee6db:
        XOR EAX,EAX
    cameraNative006edd6c_006ee6dd:
        JMP cameraNative006edd6c_006ee7d2
    cameraNative006edd6c_006ee6e2:
        MOV ECX,dword ptr [EBX + 08h]
    cameraNative006edd6c_006ee6e5:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ee6e7:
        LEA EAX,[EBP + 0fffffe2ch]
    cameraNative006edd6c_006ee6ed:
        PUSH 04h
    cameraNative006edd6c_006ee6ef:
        PUSH EAX
    cameraNative006edd6c_006ee6f0:
        CALL dword ptr [EDX + 04h]
    cameraNative006edd6c_006ee6f3:
        MOV EAX,dword ptr [EBP + 0fffffe2ch]
    cameraNative006edd6c_006ee6f9:
        LEA EDX,[EAX + 01h]
    cameraNative006edd6c_006ee6fc:
        CMP EDX,dword ptr [EBP + 0fffffed8h]
    cameraNative006edd6c_006ee702:
        MOV dword ptr [EBP + 0ffffff58h],EDX
    cameraNative006edd6c_006ee708:
        JG cameraNative006edd6c_006ee718
    cameraNative006edd6c_006ee70a:
        MOV ESI,dword ptr [EBP + 0fffffee0h]
    cameraNative006edd6c_006ee710:
        MOV dword ptr [EBP + 0fffffedch],EDX
    cameraNative006edd6c_006ee716:
        JMP cameraNative006edd6c_006ee767
    cameraNative006edd6c_006ee718:
        MOV ECX,dword ptr [EBP + 0fffffee4h]
    cameraNative006edd6c_006ee71e:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ee720:
        MOV EAX,dword ptr [EBP + 0ffffff58h]
    cameraNative006edd6c_006ee726:
        MOV dword ptr [EBP + -080h],ECX
    cameraNative006edd6c_006ee729:
        PUSH EAX
    cameraNative006edd6c_006ee72a:
        PUSH dword ptr [EBP + 0fffffee0h]
    cameraNative006edd6c_006ee730:
        CALL dword ptr [EDX + 020h]
    cameraNative006edd6c_006ee733:
        MOV ESI,EAX
    cameraNative006edd6c_006ee735:
        MOV ECX,dword ptr [EBP + -080h]
    cameraNative006edd6c_006ee738:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ee73a:
        PUSH ESI
    cameraNative006edd6c_006ee73b:
        CALL dword ptr [EDX + 08h]
    cameraNative006edd6c_006ee73e:
        TEST ESI,ESI
    cameraNative006edd6c_006ee740:
        JZ cameraNative006edd6c_006f0235
    cameraNative006edd6c_006ee746:
        MOV EDX,dword ptr [EBP + 0ffffff58h]
    cameraNative006edd6c_006ee74c:
        SHR EAX,00h
    cameraNative006edd6c_006ee74f:
        MOV dword ptr [EBP + 0fffffedch],EDX
    cameraNative006edd6c_006ee755:
        MOV dword ptr [EBP + 0fffffed8h],EAX
    cameraNative006edd6c_006ee75b:
        MOV dword ptr [EBP + 0fffffee0h],ESI
    cameraNative006edd6c_006ee761:
        MOV EAX,dword ptr [EBP + 0fffffe2ch]
    cameraNative006edd6c_006ee767:
        TEST ESI,ESI
    cameraNative006edd6c_006ee769:
        JZ cameraNative006edd6c_006f022b
    cameraNative006edd6c_006ee76f:
        CMP dword ptr [EBP + 0fffffedch],00h
    cameraNative006edd6c_006ee776:
        JLE cameraNative006edd6c_006f022b
    cameraNative006edd6c_006ee77c:
        MOV ECX,dword ptr [EBX + 08h]
    cameraNative006edd6c_006ee77f:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ee781:
        PUSH EAX
    cameraNative006edd6c_006ee782:
        PUSH ESI
    cameraNative006edd6c_006ee783:
        CALL dword ptr [EDX + 04h]
    cameraNative006edd6c_006ee786:
        MOV EDX,dword ptr [EBP + 0fffffee0h]
    cameraNative006edd6c_006ee78c:
        TEST EDX,EDX
    cameraNative006edd6c_006ee78e:
        JZ cameraNative006edd6c_006f0221
    cameraNative006edd6c_006ee794:
        CMP dword ptr [EBP + 0fffffedch],00h
    cameraNative006edd6c_006ee79b:
        JLE cameraNative006edd6c_006f0221
    cameraNative006edd6c_006ee7a1:
        MOV EAX,dword ptr [EBP + 0fffffe2ch]
    cameraNative006edd6c_006ee7a7:
        MOV ECX,dword ptr [EBX + 08h]
    cameraNative006edd6c_006ee7aa:
        MOV byte ptr [EDX + EAX*01h],00h
    cameraNative006edd6c_006ee7ae:
        MOV ESI,dword ptr [ECX]
    cameraNative006edd6c_006ee7b0:
        LEA EDX,[EBP + 0fffffe98h]
    cameraNative006edd6c_006ee7b6:
        PUSH 030h
    cameraNative006edd6c_006ee7b8:
        PUSH EDX
    cameraNative006edd6c_006ee7b9:
        CALL dword ptr [ESI + 04h]
    cameraNative006edd6c_006ee7bc:
        MOV ECX,dword ptr [EBX + 08h]
    cameraNative006edd6c_006ee7bf:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ee7c1:
        LEA EAX,[EBP + 0fffffda4h]
    cameraNative006edd6c_006ee7c7:
        PUSH 0ch
    cameraNative006edd6c_006ee7c9:
        PUSH EAX
    cameraNative006edd6c_006ee7ca:
        CALL dword ptr [EDX + 04h]
    cameraNative006edd6c_006ee7cd:
        MOV EAX,01h
    cameraNative006edd6c_006ee7d2:
        TEST EAX,EAX
    cameraNative006edd6c_006ee7d4:
        JZ cameraNative006edd6c_006f019c
    cameraNative006edd6c_006ee7da:
        LEA EAX,[EBP + 0fffffc7ch]
    cameraNative006edd6c_006ee7e0:
        MOV ECX,dword ptr [stringAllocator]
    cameraNative006edd6c_006ee7e6:
        MOV EDX,00h
    cameraNative006edd6c_006ee7eb:
        MOV dword ptr [EBP + 0fffffdd8h],EAX
    cameraNative006edd6c_006ee7f1:
        MOV dword ptr [EBP + 0fffffddch],ECX
    cameraNative006edd6c_006ee7f7:
        MOV dword ptr [EBP + 0fffffc84h],EDX
    cameraNative006edd6c_006ee7fd:
        MOV dword ptr [EBP + 0fffffc80h],EDX
    cameraNative006edd6c_006ee803:
        MOV dword ptr [EBP + 0fffffc7ch],EDX
    cameraNative006edd6c_006ee809:
        MOV dword ptr [EBP + 0fffffc88h],ECX
    cameraNative006edd6c_006ee80f:
        MOV dword ptr [EBP + -04h],011h
    cameraNative006edd6c_006ee816:
        CMP dword ptr [EBP + 0fffffddch],00h
    cameraNative006edd6c_006ee81d:
        JZ cameraNative006edd6c_006f0103
    cameraNative006edd6c_006ee823:
        MOV EAX,0bf800000h
    cameraNative006edd6c_006ee828:
        MOV ECX,dword ptr [scoreAllocator]
    cameraNative006edd6c_006ee82e:
        MOV EDX,00h
    cameraNative006edd6c_006ee833:
        MOV dword ptr [EBP + 0fffffc98h],EAX
    cameraNative006edd6c_006ee839:
        MOV dword ptr [EBP + 0fffffc9ch],EAX
    cameraNative006edd6c_006ee83f:
        MOV dword ptr [EBP + 0fffffcd4h],EDX
    cameraNative006edd6c_006ee845:
        MOV dword ptr [EBP + 0fffffcd0h],EDX
    cameraNative006edd6c_006ee84b:
        MOV dword ptr [EBP + 0fffffccch],EDX
    cameraNative006edd6c_006ee851:
        MOV dword ptr [EBP + 0fffffcd8h],ECX
    cameraNative006edd6c_006ee857:
        MOV dword ptr [EBP + -04h],012h
    cameraNative006edd6c_006ee85e:
        LEA EAX,[EBP + 0fffffed8h]
    cameraNative006edd6c_006ee864:
        LEA ECX,[EBP + 0fffffc7ch]
    cameraNative006edd6c_006ee86a:
        PUSH EAX
    cameraNative006edd6c_006ee86b:
        CALL cameraAssignSourceString
    cameraNative006edd6c_006ee870:
        MOV dword ptr [EBP + 0fffffcc8h],01h
    cameraNative006edd6c_006ee87a:
        MOV EAX,dword ptr [EBP + 0fffffebch]
    cameraNative006edd6c_006ee880:
        MOV EDX,dword ptr [EBP + 0fffffec0h]
    cameraNative006edd6c_006ee886:
        MOV ECX,dword ptr [EBP + 0fffffec4h]
    cameraNative006edd6c_006ee88c:
        MOV ESI,dword ptr [EBP + 0fffffda4h]
    cameraNative006edd6c_006ee892:
        LEA EDI,[EBP + 0fffffc7ch]
    cameraNative006edd6c_006ee898:
        FLD dword ptr [EBP + 0fffffda4h]
    cameraNative006edd6c_006ee89e:
        FMUL st(0), st(0)
    cameraNative006edd6c_006ee8a0:
        MOV dword ptr [EBP + 0fffffc8ch],EAX
    cameraNative006edd6c_006ee8a6:
        MOV dword ptr [EBP + 0fffffc90h],EDX
    cameraNative006edd6c_006ee8ac:
        MOV dword ptr [EBP + 0fffffc94h],ECX
    cameraNative006edd6c_006ee8b2:
        MOV EDX,dword ptr [EBP + -044h]
    cameraNative006edd6c_006ee8b5:
        MOV dword ptr [EBP + 0fffffc98h],ESI
    cameraNative006edd6c_006ee8bb:
        FSTP dword ptr [EBP + 0fffffc9ch]
    cameraNative006edd6c_006ee8c1:
        MOV dword ptr [EBP + -03ch],EDI
    cameraNative006edd6c_006ee8c4:
        MOV EAX,dword ptr [EDX + 04h]
    cameraNative006edd6c_006ee8c7:
        MOV EDX,dword ptr [EDX]
    cameraNative006edd6c_006ee8c9:
        MOV dword ptr [EBP + 0ffffff58h],EAX
    cameraNative006edd6c_006ee8cf:
        LEA EAX,[EAX + 01h]
    cameraNative006edd6c_006ee8d2:
        CMP EAX,EDX
    cameraNative006edd6c_006ee8d4:
        JG cameraNative006edd6c_006ee8de
    cameraNative006edd6c_006ee8d6:
        MOV EDX,dword ptr [EBP + -044h]
    cameraNative006edd6c_006ee8d9:
        MOV dword ptr [EDX + 04h],EAX
    cameraNative006edd6c_006ee8dc:
        JMP cameraNative006edd6c_006ee953
    cameraNative006edd6c_006ee8de:
        ADD EDX,08h
    cameraNative006edd6c_006ee8e1:
        CMP EAX,EDX
    cameraNative006edd6c_006ee8e3:
        JG cameraNative006edd6c_006ee8e7
    cameraNative006edd6c_006ee8e5:
        MOV EAX,EDX
    cameraNative006edd6c_006ee8e7:
        MOV EDX,dword ptr [EBP + -044h]
    cameraNative006edd6c_006ee8ea:
        MOV ECX,dword ptr [EDX + 0ch]
    cameraNative006edd6c_006ee8ed:
        MOV dword ptr [EBP + 0ffffff50h],ECX
    cameraNative006edd6c_006ee8f3:
        MOV EDI,dword ptr [EDX + 08h]
    cameraNative006edd6c_006ee8f6:
        LEA ESI,[EAX + EAX*01h]
    cameraNative006edd6c_006ee8f9:
        MOV dword ptr [EBP + 0ffffff58h],EDI
    cameraNative006edd6c_006ee8ff:
        ADD ESI,ESI
    cameraNative006edd6c_006ee901:
        SUB ESI,EAX
    cameraNative006edd6c_006ee903:
        ADD ESI,ESI
    cameraNative006edd6c_006ee905:
        ADD ESI,ESI
    cameraNative006edd6c_006ee907:
        ADD ESI,ESI
    cameraNative006edd6c_006ee909:
        ADD ESI,ESI
    cameraNative006edd6c_006ee90b:
        ADD ESI,ESI
    cameraNative006edd6c_006ee90d:
        MOV EAX,dword ptr [ECX]
    cameraNative006edd6c_006ee90f:
        PUSH ESI
    cameraNative006edd6c_006ee910:
        PUSH EDI
    cameraNative006edd6c_006ee911:
        CALL dword ptr [EAX + 01ch]
    cameraNative006edd6c_006ee914:
        MOV dword ptr [EBP + -080h],EAX
    cameraNative006edd6c_006ee917:
        MOV ECX,dword ptr [EBP + 0ffffff50h]
    cameraNative006edd6c_006ee91d:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ee91f:
        MOV EAX,EDI
    cameraNative006edd6c_006ee921:
        PUSH EAX
    cameraNative006edd6c_006ee922:
        CALL dword ptr [EDX + 08h]
    cameraNative006edd6c_006ee925:
        MOV EDX,EAX
    cameraNative006edd6c_006ee927:
        MOV ECX,dword ptr [EBP + -080h]
    cameraNative006edd6c_006ee92a:
        MOVZX ECX,CL
    cameraNative006edd6c_006ee92d:
        TEST ECX,ECX
    cameraNative006edd6c_006ee92f:
        JZ cameraNative006edd6c_006f00d1
    cameraNative006edd6c_006ee935:
        MOV ESI,dword ptr [EBP + -044h]
    cameraNative006edd6c_006ee938:
        MOV EDI,dword ptr [ESI + 04h]
    cameraNative006edd6c_006ee93b:
        MOV EAX,0aaaaaaabh
    cameraNative006edd6c_006ee940:
        MUL EDX
    cameraNative006edd6c_006ee942:
        SHR EDX,06h
    cameraNative006edd6c_006ee945:
        MOV dword ptr [EBP + 0ffffff58h],EDI
    cameraNative006edd6c_006ee94b:
        MOV dword ptr [ESI],EDX
    cameraNative006edd6c_006ee94d:
        MOV dword ptr [ESI + 08h],ECX
    cameraNative006edd6c_006ee950:
        INC dword ptr [ESI + 04h]
    cameraNative006edd6c_006ee953:
        MOV EAX,dword ptr [EBP + 0ffffff58h]
    cameraNative006edd6c_006ee959:
        LEA EDX,[EAX + 01h]
    cameraNative006edd6c_006ee95c:
        CMP EAX,EDX
    cameraNative006edd6c_006ee95e:
        MOV dword ptr [EBP + -080h],EDX
    cameraNative006edd6c_006ee961:
        JGE cameraNative006edd6c_006f004b
    cameraNative006edd6c_006ee967:
        MOV EAX,dword ptr [EBP + 0ffffff58h]
    cameraNative006edd6c_006ee96d:
        LEA EDX,[EAX + EAX*01h]
    cameraNative006edd6c_006ee970:
        ADD EDX,EDX
    cameraNative006edd6c_006ee972:
        SUB EDX,EAX
    cameraNative006edd6c_006ee974:
        ADD EDX,EDX
    cameraNative006edd6c_006ee976:
        ADD EDX,EDX
    cameraNative006edd6c_006ee978:
        MOV dword ptr [EBP + -034h],EDX
    cameraNative006edd6c_006ee97b:
        LEA EAX,[EDX + EDX*01h]
    cameraNative006edd6c_006ee97e:
        ADD EAX,EAX
    cameraNative006edd6c_006ee980:
        ADD EAX,EAX
    cameraNative006edd6c_006ee982:
        MOV ECX,dword ptr [EBP + -044h]
    cameraNative006edd6c_006ee985:
        MOV ESI,dword ptr [ECX + 08h]
    cameraNative006edd6c_006ee988:
        MOV dword ptr [EBP + -038h],ESI
    cameraNative006edd6c_006ee98b:
        ADD EAX,ESI
    cameraNative006edd6c_006ee98d:
        JZ cameraNative006edd6c_006eeb29
    cameraNative006edd6c_006ee993:
        MOV dword ptr [EBP + -04h],013h
    cameraNative006edd6c_006ee99a:
        MOV dword ptr [EBP + 0fffffef8h],EAX
    cameraNative006edd6c_006ee9a0:
        MOV ECX,dword ptr [EBP + -03ch]
    cameraNative006edd6c_006ee9a3:
        MOV EDX,ESI
    cameraNative006edd6c_006ee9a5:
        MOV dword ptr [EBP + 0fffffefch],ECX
    cameraNative006edd6c_006ee9ab:
        MOV ESI,dword ptr [ECX + 0ch]
    cameraNative006edd6c_006ee9ae:
        MOV EDI,dword ptr [EBP + -034h]
    cameraNative006edd6c_006ee9b1:
        MOV dword ptr [EDX + EDI*08h + 0ch],ESI
    cameraNative006edd6c_006ee9b5:
        XOR EAX,EAX
    cameraNative006edd6c_006ee9b7:
        MOV dword ptr [EDX + EDI*08h + 04h],EAX
    cameraNative006edd6c_006ee9bb:
        MOV dword ptr [EDX + EDI*08h],EAX
    cameraNative006edd6c_006ee9be:
        MOV EAX,dword ptr [ECX + 04h]
    cameraNative006edd6c_006ee9c1:
        TEST EAX,EAX
    cameraNative006edd6c_006ee9c3:
        JNZ cameraNative006edd6c_006ee9d8
    cameraNative006edd6c_006ee9c5:
        XOR EAX,EAX
    cameraNative006edd6c_006ee9c7:
        MOV ECX,EDI
    cameraNative006edd6c_006ee9c9:
        MOV dword ptr [EBP + -040h],EAX
    cameraNative006edd6c_006ee9cc:
        XOR EAX,EAX
    cameraNative006edd6c_006ee9ce:
        MOV dword ptr [EDX + ECX*08h + 08h],00h
    cameraNative006edd6c_006ee9d6:
        JMP cameraNative006edd6c_006ee9ff
    cameraNative006edd6c_006ee9d8:
        MOV EDX,dword ptr [ESI]
    cameraNative006edd6c_006ee9da:
        MOV ECX,ESI
    cameraNative006edd6c_006ee9dc:
        PUSH EAX
    cameraNative006edd6c_006ee9dd:
        CALL dword ptr [EDX + 010h]
    cameraNative006edd6c_006ee9e0:
        MOV dword ptr [EBP + -040h],EAX
    cameraNative006edd6c_006ee9e3:
        MOV EDX,dword ptr [ESI]
    cameraNative006edd6c_006ee9e5:
        MOV ECX,ESI
    cameraNative006edd6c_006ee9e7:
        PUSH EAX
    cameraNative006edd6c_006ee9e8:
        CALL dword ptr [EDX + 08h]
    cameraNative006edd6c_006ee9eb:
        MOV ESI,dword ptr [EBP + -040h]
    cameraNative006edd6c_006ee9ee:
        MOV EDX,dword ptr [EBP + -038h]
    cameraNative006edd6c_006ee9f1:
        MOV ECX,EDI
    cameraNative006edd6c_006ee9f3:
        MOV dword ptr [EDX + ECX*08h + 08h],ESI
    cameraNative006edd6c_006ee9f7:
        TEST ESI,ESI
    cameraNative006edd6c_006ee9f9:
        JZ cameraNative006edd6c_006eea1c
    cameraNative006edd6c_006ee9ff:
        MOV EDI,dword ptr [EBP + -03ch]
    cameraNative006edd6c_006eea02:
        MOV ESI,dword ptr [EDI + 04h]
    cameraNative006edd6c_006eea05:
        MOV dword ptr [EDX + ECX*08h + 04h],ESI
    cameraNative006edd6c_006eea09:
        MOV dword ptr [EDX + ECX*08h],EAX
    cameraNative006edd6c_006eea0c:
        MOV EAX,dword ptr [EBP + -040h]
    cameraNative006edd6c_006eea0f:
        PUSH ESI
    cameraNative006edd6c_006eea10:
        PUSH dword ptr [EDI + 08h]
    cameraNative006edd6c_006eea13:
        PUSH EAX
    cameraNative006edd6c_006eea14:
        CALL cameraCopyMemory
    cameraNative006edd6c_006eea19:
        ADD ESP,0ch
    cameraNative006edd6c_006eea1c:
        MOV dword ptr [EBP + -04h],014h
    cameraNative006edd6c_006eea23:
        MOV ESI,dword ptr [EBP + 0fffffefch]
    cameraNative006edd6c_006eea29:
        MOV ECX,dword ptr [ESI + 010h]
    cameraNative006edd6c_006eea2c:
        MOV EDX,dword ptr [EBP + -038h]
    cameraNative006edd6c_006eea2f:
        MOV EAX,dword ptr [EBP + -034h]
    cameraNative006edd6c_006eea32:
        MOV dword ptr [EDX + EAX*08h + 010h],ECX
    cameraNative006edd6c_006eea36:
        MOV EDI,dword ptr [ESI + 014h]
    cameraNative006edd6c_006eea39:
        MOV dword ptr [EDX + EAX*08h + 014h],EDI
    cameraNative006edd6c_006eea3d:
        MOV ECX,dword ptr [ESI + 018h]
    cameraNative006edd6c_006eea40:
        MOV dword ptr [EDX + EAX*08h + 018h],ECX
    cameraNative006edd6c_006eea44:
        MOV ECX,dword ptr [ESI + 01ch]
    cameraNative006edd6c_006eea47:
        MOV dword ptr [EDX + EAX*08h + 01ch],ECX
    cameraNative006edd6c_006eea4b:
        MOV ECX,dword ptr [ESI + 020h]
    cameraNative006edd6c_006eea4e:
        MOV dword ptr [EDX + EAX*08h + 020h],ECX
    cameraNative006edd6c_006eea52:
        MOV ECX,dword ptr [ESI + 024h]
    cameraNative006edd6c_006eea55:
        MOV dword ptr [EDX + EAX*08h + 024h],ECX
    cameraNative006edd6c_006eea59:
        MOV ECX,dword ptr [ESI + 028h]
    cameraNative006edd6c_006eea5c:
        MOV dword ptr [EDX + EAX*08h + 028h],ECX
    cameraNative006edd6c_006eea60:
        MOV ECX,dword ptr [ESI + 02ch]
    cameraNative006edd6c_006eea63:
        MOV dword ptr [EDX + EAX*08h + 02ch],ECX
    cameraNative006edd6c_006eea67:
        MOV ECX,dword ptr [ESI + 030h]
    cameraNative006edd6c_006eea6a:
        MOV dword ptr [EDX + EAX*08h + 030h],ECX
    cameraNative006edd6c_006eea6e:
        MOV ECX,dword ptr [ESI + 034h]
    cameraNative006edd6c_006eea71:
        MOV dword ptr [EDX + EAX*08h + 034h],ECX
    cameraNative006edd6c_006eea75:
        MOV ECX,dword ptr [ESI + 038h]
    cameraNative006edd6c_006eea78:
        MOV dword ptr [EDX + EAX*08h + 038h],ECX
    cameraNative006edd6c_006eea7c:
        MOV ECX,dword ptr [ESI + 03ch]
    cameraNative006edd6c_006eea7f:
        MOV dword ptr [EDX + EAX*08h + 03ch],ECX
    cameraNative006edd6c_006eea83:
        MOV ECX,dword ptr [ESI + 040h]
    cameraNative006edd6c_006eea86:
        MOV dword ptr [EDX + EAX*08h + 040h],ECX
    cameraNative006edd6c_006eea8a:
        MOV ECX,dword ptr [ESI + 044h]
    cameraNative006edd6c_006eea8d:
        MOV dword ptr [EDX + EAX*08h + 044h],ECX
    cameraNative006edd6c_006eea91:
        MOV ECX,dword ptr [ESI + 048h]
    cameraNative006edd6c_006eea94:
        MOV dword ptr [EDX + EAX*08h + 048h],ECX
    cameraNative006edd6c_006eea98:
        MOV ESI,dword ptr [EBP + 0fffffefch]
    cameraNative006edd6c_006eea9e:
        MOV ECX,dword ptr [ESI + 04ch]
    cameraNative006edd6c_006eeaa1:
        MOV dword ptr [EDX + EAX*08h + 04ch],ECX
    cameraNative006edd6c_006eeaa5:
        MOV ECX,dword ptr [ESI + 05ch]
    cameraNative006edd6c_006eeaa8:
        MOV dword ptr [EBP + 0ffffff50h],ECX
    cameraNative006edd6c_006eeaae:
        MOV dword ptr [EDX + EAX*08h + 05ch],ECX
    cameraNative006edd6c_006eeab2:
        XOR ECX,ECX
    cameraNative006edd6c_006eeab4:
        MOV dword ptr [EDX + EAX*08h + 054h],ECX
    cameraNative006edd6c_006eeab8:
        MOV dword ptr [EDX + EAX*08h + 050h],ECX
    cameraNative006edd6c_006eeabc:
        MOV EAX,dword ptr [ESI + 054h]
    cameraNative006edd6c_006eeabf:
        TEST EAX,EAX
    cameraNative006edd6c_006eeac1:
        JNZ cameraNative006edd6c_006eead7
    cameraNative006edd6c_006eeac3:
        XOR EAX,EAX
    cameraNative006edd6c_006eeac5:
        MOV ECX,dword ptr [EBP + -034h]
    cameraNative006edd6c_006eeac8:
        MOV dword ptr [EBP + -040h],EAX
    cameraNative006edd6c_006eeacb:
        XOR EAX,EAX
    cameraNative006edd6c_006eeacd:
        MOV dword ptr [EDX + ECX*08h + 058h],00h
    cameraNative006edd6c_006eead5:
        JMP cameraNative006edd6c_006eeb07
    cameraNative006edd6c_006eead7:
        ADD EAX,EAX
    cameraNative006edd6c_006eead9:
        ADD EAX,EAX
    cameraNative006edd6c_006eeadb:
        MOV ECX,dword ptr [EBP + 0ffffff50h]
    cameraNative006edd6c_006eeae1:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006eeae3:
        PUSH EAX
    cameraNative006edd6c_006eeae4:
        CALL dword ptr [EDX + 010h]
    cameraNative006edd6c_006eeae7:
        MOV dword ptr [EBP + -040h],EAX
    cameraNative006edd6c_006eeaea:
        MOV ECX,dword ptr [EBP + 0ffffff50h]
    cameraNative006edd6c_006eeaf0:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006eeaf2:
        PUSH EAX
    cameraNative006edd6c_006eeaf3:
        CALL dword ptr [EDX + 08h]
    cameraNative006edd6c_006eeaf6:
        MOV EDI,dword ptr [EBP + -040h]
    cameraNative006edd6c_006eeaf9:
        MOV EDX,dword ptr [EBP + -038h]
    cameraNative006edd6c_006eeafc:
        MOV ECX,dword ptr [EBP + -034h]
    cameraNative006edd6c_006eeaff:
        MOV dword ptr [EDX + ECX*08h + 058h],EDI
    cameraNative006edd6c_006eeb03:
        TEST EDI,EDI
    cameraNative006edd6c_006eeb05:
        JZ cameraNative006edd6c_006eeb29
    cameraNative006edd6c_006eeb07:
        MOV EDI,dword ptr [ESI + 054h]
    cameraNative006edd6c_006eeb0a:
        MOV dword ptr [EDX + ECX*08h + 054h],EDI
    cameraNative006edd6c_006eeb0e:
        SHR EAX,02h
    cameraNative006edd6c_006eeb11:
        ADD EDI,EDI
    cameraNative006edd6c_006eeb13:
        MOV dword ptr [EDX + ECX*08h + 050h],EAX
    cameraNative006edd6c_006eeb17:
        ADD EDI,EDI
    cameraNative006edd6c_006eeb19:
        MOV EAX,dword ptr [EBP + -040h]
    cameraNative006edd6c_006eeb1c:
        PUSH EDI
    cameraNative006edd6c_006eeb1d:
        PUSH dword ptr [ESI + 058h]
    cameraNative006edd6c_006eeb20:
        PUSH EAX
    cameraNative006edd6c_006eeb21:
        CALL cameraCopyMemory
    cameraNative006edd6c_006eeb26:
        ADD ESP,0ch
    cameraNative006edd6c_006eeb29:
        MOV EAX,dword ptr [EBP + 0ffffff58h]
    cameraNative006edd6c_006eeb2f:
        INC EAX
    cameraNative006edd6c_006eeb30:
        MOV EDX,dword ptr [EBP + -080h]
    cameraNative006edd6c_006eeb33:
        MOV dword ptr [EBP + 0ffffff58h],EAX
    cameraNative006edd6c_006eeb39:
        ADD dword ptr [EBP + -03ch],060h
    cameraNative006edd6c_006eeb3d:
        CMP EAX,EDX
    cameraNative006edd6c_006eeb3f:
        JL cameraNative006edd6c_006ee967
    cameraNative006edd6c_006eeb45:
        JMP cameraNative006edd6c_006f004b
    cameraNative006edd6c_006eeb4a:
        MOV ECX,dword ptr [EBX + 08h]
    cameraNative006edd6c_006eeb4d:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006eeb4f:
        LEA EAX,[EBP + 0fffffe68h]
    cameraNative006edd6c_006eeb55:
        PUSH 04h
    cameraNative006edd6c_006eeb57:
        PUSH EAX
    cameraNative006edd6c_006eeb58:
        CALL dword ptr [EDX + 04h]
    cameraNative006edd6c_006eeb5b:
        MOV EAX,dword ptr [EBP + 0fffffe68h]
    cameraNative006edd6c_006eeb61:
        CMP EAX,05051514h
    cameraNative006edd6c_006eeb66:
        JZ cameraNative006edd6c_006eeb6f
    cameraNative006edd6c_006eeb68:
        XOR EAX,EAX
    cameraNative006edd6c_006eeb6a:
        JMP cameraNative006edd6c_006eec5f
    cameraNative006edd6c_006eeb6f:
        MOV ECX,dword ptr [EBX + 08h]
    cameraNative006edd6c_006eeb72:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006eeb74:
        LEA EAX,[EBP + 0fffffe64h]
    cameraNative006edd6c_006eeb7a:
        PUSH 04h
    cameraNative006edd6c_006eeb7c:
        PUSH EAX
    cameraNative006edd6c_006eeb7d:
        CALL dword ptr [EDX + 04h]
    cameraNative006edd6c_006eeb80:
        MOV EAX,dword ptr [EBP + 0fffffe64h]
    cameraNative006edd6c_006eeb86:
        LEA EDX,[EAX + 01h]
    cameraNative006edd6c_006eeb89:
        CMP EDX,dword ptr [EBP + 0fffffed8h]
    cameraNative006edd6c_006eeb8f:
        MOV dword ptr [EBP + 0ffffff58h],EDX
    cameraNative006edd6c_006eeb95:
        JG cameraNative006edd6c_006eeba5
    cameraNative006edd6c_006eeb97:
        MOV ESI,dword ptr [EBP + 0fffffee0h]
    cameraNative006edd6c_006eeb9d:
        MOV dword ptr [EBP + 0fffffedch],EDX
    cameraNative006edd6c_006eeba3:
        JMP cameraNative006edd6c_006eebf4
    cameraNative006edd6c_006eeba5:
        MOV ECX,dword ptr [EBP + 0fffffee4h]
    cameraNative006edd6c_006eebab:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006eebad:
        MOV EAX,dword ptr [EBP + 0ffffff58h]
    cameraNative006edd6c_006eebb3:
        MOV dword ptr [EBP + -080h],ECX
    cameraNative006edd6c_006eebb6:
        PUSH EAX
    cameraNative006edd6c_006eebb7:
        PUSH dword ptr [EBP + 0fffffee0h]
    cameraNative006edd6c_006eebbd:
        CALL dword ptr [EDX + 020h]
    cameraNative006edd6c_006eebc0:
        MOV ESI,EAX
    cameraNative006edd6c_006eebc2:
        MOV ECX,dword ptr [EBP + -080h]
    cameraNative006edd6c_006eebc5:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006eebc7:
        PUSH ESI
    cameraNative006edd6c_006eebc8:
        CALL dword ptr [EDX + 08h]
    cameraNative006edd6c_006eebcb:
        TEST ESI,ESI
    cameraNative006edd6c_006eebcd:
        JZ cameraNative006edd6c_006f03aa
    cameraNative006edd6c_006eebd3:
        MOV EDX,dword ptr [EBP + 0ffffff58h]
    cameraNative006edd6c_006eebd9:
        SHR EAX,00h
    cameraNative006edd6c_006eebdc:
        MOV dword ptr [EBP + 0fffffedch],EDX
    cameraNative006edd6c_006eebe2:
        MOV dword ptr [EBP + 0fffffed8h],EAX
    cameraNative006edd6c_006eebe8:
        MOV dword ptr [EBP + 0fffffee0h],ESI
    cameraNative006edd6c_006eebee:
        MOV EAX,dword ptr [EBP + 0fffffe64h]
    cameraNative006edd6c_006eebf4:
        TEST ESI,ESI
    cameraNative006edd6c_006eebf6:
        JZ cameraNative006edd6c_006f03a0
    cameraNative006edd6c_006eebfc:
        CMP dword ptr [EBP + 0fffffedch],00h
    cameraNative006edd6c_006eec03:
        JLE cameraNative006edd6c_006f03a0
    cameraNative006edd6c_006eec09:
        MOV ECX,dword ptr [EBX + 08h]
    cameraNative006edd6c_006eec0c:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006eec0e:
        PUSH EAX
    cameraNative006edd6c_006eec0f:
        PUSH ESI
    cameraNative006edd6c_006eec10:
        CALL dword ptr [EDX + 04h]
    cameraNative006edd6c_006eec13:
        MOV EDX,dword ptr [EBP + 0fffffee0h]
    cameraNative006edd6c_006eec19:
        TEST EDX,EDX
    cameraNative006edd6c_006eec1b:
        JZ cameraNative006edd6c_006f0396
    cameraNative006edd6c_006eec21:
        CMP dword ptr [EBP + 0fffffedch],00h
    cameraNative006edd6c_006eec28:
        JLE cameraNative006edd6c_006f0396
    cameraNative006edd6c_006eec2e:
        MOV EAX,dword ptr [EBP + 0fffffe64h]
    cameraNative006edd6c_006eec34:
        MOV ECX,dword ptr [EBX + 08h]
    cameraNative006edd6c_006eec37:
        MOV byte ptr [EDX + EAX*01h],00h
    cameraNative006edd6c_006eec3b:
        MOV ESI,dword ptr [ECX]
    cameraNative006edd6c_006eec3d:
        LEA EDX,[EBP + 0fffffe98h]
    cameraNative006edd6c_006eec43:
        PUSH 030h
    cameraNative006edd6c_006eec45:
        PUSH EDX
    cameraNative006edd6c_006eec46:
        CALL dword ptr [ESI + 04h]
    cameraNative006edd6c_006eec49:
        MOV ECX,dword ptr [EBX + 08h]
    cameraNative006edd6c_006eec4c:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006eec4e:
        LEA EAX,[EBP + 0fffffda4h]
    cameraNative006edd6c_006eec54:
        PUSH 0ch
    cameraNative006edd6c_006eec56:
        PUSH EAX
    cameraNative006edd6c_006eec57:
        CALL dword ptr [EDX + 04h]
    cameraNative006edd6c_006eec5a:
        MOV EAX,01h
    cameraNative006edd6c_006eec5f:
        TEST EAX,EAX
    cameraNative006edd6c_006eec61:
        JZ cameraNative006edd6c_006f0311
    cameraNative006edd6c_006eec67:
        LEA EAX,[EBP + 0fffffcdch]
    cameraNative006edd6c_006eec6d:
        MOV ECX,dword ptr [stringAllocator]
    cameraNative006edd6c_006eec73:
        MOV EDX,00h
    cameraNative006edd6c_006eec78:
        MOV dword ptr [EBP + 0fffffe10h],EAX
    cameraNative006edd6c_006eec7e:
        MOV dword ptr [EBP + 0fffffe14h],ECX
    cameraNative006edd6c_006eec84:
        MOV dword ptr [EBP + 0fffffce4h],EDX
    cameraNative006edd6c_006eec8a:
        MOV dword ptr [EBP + 0fffffce0h],EDX
    cameraNative006edd6c_006eec90:
        MOV dword ptr [EBP + 0fffffcdch],EDX
    cameraNative006edd6c_006eec96:
        MOV dword ptr [EBP + 0fffffce8h],ECX
    cameraNative006edd6c_006eec9c:
        MOV dword ptr [EBP + -04h],01bh
    cameraNative006edd6c_006eeca3:
        CMP dword ptr [EBP + 0fffffe14h],00h
    cameraNative006edd6c_006eecaa:
        JZ cameraNative006edd6c_006f0278
    cameraNative006edd6c_006eecb0:
        MOV EAX,0bf800000h
    cameraNative006edd6c_006eecb5:
        MOV ECX,dword ptr [scoreAllocator]
    cameraNative006edd6c_006eecbb:
        MOV EDX,00h
    cameraNative006edd6c_006eecc0:
        MOV dword ptr [EBP + 0fffffcf8h],EAX
    cameraNative006edd6c_006eecc6:
        MOV dword ptr [EBP + 0fffffcfch],EAX
    cameraNative006edd6c_006eeccc:
        MOV dword ptr [EBP + 0fffffd34h],EDX
    cameraNative006edd6c_006eecd2:
        MOV dword ptr [EBP + 0fffffd30h],EDX
    cameraNative006edd6c_006eecd8:
        MOV dword ptr [EBP + 0fffffd2ch],EDX
    cameraNative006edd6c_006eecde:
        MOV dword ptr [EBP + 0fffffd38h],ECX
    cameraNative006edd6c_006eece4:
        MOV dword ptr [EBP + -04h],01ch
    cameraNative006edd6c_006eeceb:
        LEA EAX,[EBP + 0fffffed8h]
    cameraNative006edd6c_006eecf1:
        LEA ECX,[EBP + 0fffffcdch]
    cameraNative006edd6c_006eecf7:
        PUSH EAX
    cameraNative006edd6c_006eecf8:
        CALL cameraAssignSourceString
    cameraNative006edd6c_006eecfd:
        MOV dword ptr [EBP + 0fffffd28h],00h
    cameraNative006edd6c_006eed07:
        FLD dword ptr [EBP + 0fffffea8h]
    cameraNative006edd6c_006eed0d:
        FLD dword ptr [EBP + 0fffffe98h]
    cameraNative006edd6c_006eed13:
        FMUL st(0), st(1)
    cameraNative006edd6c_006eed15:
        FST dword ptr [EBP + -048h]
    cameraNative006edd6c_006eed18:
        FLD dword ptr [EBP + 0fffffe9ch]
    cameraNative006edd6c_006eed1e:
        FLD st(0)
    cameraNative006edd6c_006eed20:
        FMUL dword ptr [EBP + 0fffffeach]
    cameraNative006edd6c_006eed26:
        FST dword ptr [EBP + -04ch]
    cameraNative006edd6c_006eed29:
        FLD dword ptr [EBP + 0fffffea4h]
    cameraNative006edd6c_006eed2f:
        FLD st(0)
    cameraNative006edd6c_006eed31:
        FMUL dword ptr [EBP + 0fffffeb4h]
    cameraNative006edd6c_006eed37:
        FST dword ptr [EBP + -050h]
    cameraNative006edd6c_006eed3a:
        FLD dword ptr [EBP + 0fffffeb8h]
    cameraNative006edd6c_006eed40:
        FMULP st(5), st(0)
    cameraNative006edd6c_006eed42:
        FLD dword ptr [EBP + 0fffffeb0h]
    cameraNative006edd6c_006eed48:
        FLD st(0)
    cameraNative006edd6c_006eed4a:
        FMULP st(4), st(0)
    cameraNative006edd6c_006eed4c:
        FXCH st(3)
    cameraNative006edd6c_006eed4e:
        FADDP st(5),st(0)
    cameraNative006edd6c_006eed50:
        FLD dword ptr [EBP + 0fffffea0h]
    cameraNative006edd6c_006eed56:
        FLD st(0)
    cameraNative006edd6c_006eed58:
        FMULP st(2), st(0)
    cameraNative006edd6c_006eed5a:
        FXCH
    cameraNative006edd6c_006eed5c:
        FADDP st(5),st(0)
    cameraNative006edd6c_006eed5e:
        FMUL st(0), st(5)
    cameraNative006edd6c_006eed60:
        FMULP st(2), st(0)
    cameraNative006edd6c_006eed62:
        FXCH
    cameraNative006edd6c_006eed64:
        FSUBP st(3),st(0)
    cameraNative006edd6c_006eed66:
        FLD st(1)
    cameraNative006edd6c_006eed68:
        FMULP st(1), st(0)
    cameraNative006edd6c_006eed6a:
        FLD st(3)
    cameraNative006edd6c_006eed6c:
        FLD dword ptr [EBP + 0fffffeb8h]
    cameraNative006edd6c_006eed72:
        FMUL st(0), st(2)
    cameraNative006edd6c_006eed74:
        FXCH st(2)
    cameraNative006edd6c_006eed76:
        FSUBP st(4),st(0)
    cameraNative006edd6c_006eed78:
        FLD dword ptr [EBP + 0fffffeach]
    cameraNative006edd6c_006eed7e:
        FLD st(0)
    cameraNative006edd6c_006eed80:
        FXCH st(2)
    cameraNative006edd6c_006eed82:
        FMUL st(0), st(3)
    cameraNative006edd6c_006eed84:
        FLD dword ptr [EBP + 0fffffeb4h]
    cameraNative006edd6c_006eed8a:
        FMUL st(0), st(3)
    cameraNative006edd6c_006eed8c:
        FXCH st(5)
    cameraNative006edd6c_006eed8e:
        FCHS
    cameraNative006edd6c_006eed90:
        FXCH st(3)
    cameraNative006edd6c_006eed92:
        FMUL dword ptr [EBP + 0fffffe98h]
    cameraNative006edd6c_006eed98:
        FSUBP st(6),st(0)
    cameraNative006edd6c_006eed9a:
        FLD st(4)
    cameraNative006edd6c_006eed9c:
        FMUL st(0), st(2)
    cameraNative006edd6c_006eed9e:
        FSUBP st(1), st(0)
    cameraNative006edd6c_006eeda0:
        FDIV st(0),st(5)
    cameraNative006edd6c_006eeda2:
        FST dword ptr [EBP + -054h]
    cameraNative006edd6c_006eeda5:
        FXCH st(2)
    cameraNative006edd6c_006eeda7:
        FMUL st(0), st(3)
    cameraNative006edd6c_006eeda9:
        FXCH st(2)
    cameraNative006edd6c_006eedab:
        FSTP dword ptr [EBP + 0fffffd74h]
    cameraNative006edd6c_006eedb1:
        MOV EAX,dword ptr [EBP + 0fffffd74h]
    cameraNative006edd6c_006eedb7:
        FLD dword ptr [EBP + 0fffffea0h]
    cameraNative006edd6c_006eedbd:
        FMUL st(0), st(4)
    cameraNative006edd6c_006eedbf:
        FXCH st(4)
    cameraNative006edd6c_006eedc1:
        FADDP st(2),st(0)
    cameraNative006edd6c_006eedc3:
        FXCH
    cameraNative006edd6c_006eedc5:
        FDIV st(0),st(4)
    cameraNative006edd6c_006eedc7:
        FXCH st(3)
    cameraNative006edd6c_006eedc9:
        FMUL st(0), st(5)
    cameraNative006edd6c_006eedcb:
        FXCH st(3)
    cameraNative006edd6c_006eedcd:
        FST dword ptr [EBP + -058h]
    cameraNative006edd6c_006eedd0:
        FSTP dword ptr [EBP + 0fffffd78h]
    cameraNative006edd6c_006eedd6:
        FLD dword ptr [EBP + -04ch]
    cameraNative006edd6c_006eedd9:
        FSUBRP st(5),st(0)
    cameraNative006edd6c_006eeddb:
        FXCH st(3)
    cameraNative006edd6c_006eeddd:
        FDIV st(4),st(0)
    cameraNative006edd6c_006eeddf:
        FXCH st(4)
    cameraNative006edd6c_006eede1:
        FST dword ptr [EBP + -04ch]
    cameraNative006edd6c_006eede4:
        MOV EDX,dword ptr [EBP + 0fffffd78h]
    cameraNative006edd6c_006eedea:
        FSTP dword ptr [EBP + 0fffffd7ch]
    cameraNative006edd6c_006eedf0:
        MOV ECX,dword ptr [EBP + 0fffffd7ch]
    cameraNative006edd6c_006eedf6:
        FLD dword ptr [EBP + 0fffffea4h]
    cameraNative006edd6c_006eedfc:
        FLD st(0)
    cameraNative006edd6c_006eedfe:
        FCHS
    cameraNative006edd6c_006eee00:
        FMUL st(0), st(2)
    cameraNative006edd6c_006eee02:
        FLD dword ptr [EBP + 0fffffeb0h]
    cameraNative006edd6c_006eee08:
        FLD st(0)
    cameraNative006edd6c_006eee0a:
        FMUL st(0), st(6)
    cameraNative006edd6c_006eee0c:
        FADDP st(2),st(0)
    cameraNative006edd6c_006eee0e:
        FXCH
    cameraNative006edd6c_006eee10:
        FDIV st(0),st(6)
    cameraNative006edd6c_006eee12:
        FLD st(1)
    cameraNative006edd6c_006eee14:
        FMUL st(0), st(5)
    cameraNative006edd6c_006eee16:
        FXCH
    cameraNative006edd6c_006eee18:
        FST dword ptr [EBP + -05ch]
    cameraNative006edd6c_006eee1b:
        FXCH st(3)
    cameraNative006edd6c_006eee1d:
        FMUL st(0), st(5)
    cameraNative006edd6c_006eee1f:
        FXCH st(3)
    cameraNative006edd6c_006eee21:
        FSTP dword ptr [EBP + 0fffffd80h]
    cameraNative006edd6c_006eee27:
        MOV ESI,dword ptr [EBP + 0fffffd80h]
    cameraNative006edd6c_006eee2d:
        FLD dword ptr [EBP + 0fffffe98h]
    cameraNative006edd6c_006eee33:
        FMUL st(0), st(4)
    cameraNative006edd6c_006eee35:
        FXCH
    cameraNative006edd6c_006eee37:
        FSUBP st(4),st(0)
    cameraNative006edd6c_006eee39:
        FXCH st(3)
    cameraNative006edd6c_006eee3b:
        FDIV st(0),st(6)
    cameraNative006edd6c_006eee3d:
        FXCH st(3)
    cameraNative006edd6c_006eee3f:
        FCHS
    cameraNative006edd6c_006eee41:
        FMUL st(0), st(5)
    cameraNative006edd6c_006eee43:
        FXCH st(3)
    cameraNative006edd6c_006eee45:
        FST dword ptr [EBP + 0fffffd84h]
    cameraNative006edd6c_006eee4b:
        FXCH st(4)
    cameraNative006edd6c_006eee4d:
        FADDP st(5),st(0)
    cameraNative006edd6c_006eee4f:
        FXCH st(4)
    cameraNative006edd6c_006eee51:
        FDIV st(0),st(5)
    cameraNative006edd6c_006eee53:
        FST dword ptr [EBP + 0fffffd88h]
    cameraNative006edd6c_006eee59:
        MOV EDI,dword ptr [EBP + 0fffffd84h]
    cameraNative006edd6c_006eee5f:
        FLD dword ptr [EBP + 0fffffea8h]
    cameraNative006edd6c_006eee65:
        FMUL st(0), st(5)
    cameraNative006edd6c_006eee67:
        FLD dword ptr [EBP + -050h]
    cameraNative006edd6c_006eee6a:
        FSUBRP st(1), st(0)
    cameraNative006edd6c_006eee6c:
        FDIV st(0),st(6)
    cameraNative006edd6c_006eee6e:
        FST dword ptr [EBP + 0fffffd8ch]
    cameraNative006edd6c_006eee74:
        FXCH st(3)
    cameraNative006edd6c_006eee76:
        FMUL dword ptr [EBP + 0fffffeb4h]
    cameraNative006edd6c_006eee7c:
        FLD dword ptr [EBP + 0fffffe9ch]
    cameraNative006edd6c_006eee82:
        FMUL st(0), st(6)
    cameraNative006edd6c_006eee84:
        FXCH st(6)
    cameraNative006edd6c_006eee86:
        FADDP st(1), st(0)
    cameraNative006edd6c_006eee88:
        FDIV st(0),st(6)
    cameraNative006edd6c_006eee8a:
        FXCH st(5)
    cameraNative006edd6c_006eee8c:
        FMULP st(2), st(0)
    cameraNative006edd6c_006eee8e:
        FXCH st(4)
    cameraNative006edd6c_006eee90:
        FST dword ptr [EBP + 0fffffd90h]
    cameraNative006edd6c_006eee96:
        FLD dword ptr [EBP + -048h]
    cameraNative006edd6c_006eee99:
        FSUBRP st(2),st(0)
    cameraNative006edd6c_006eee9b:
        FXCH st(5)
    cameraNative006edd6c_006eee9d:
        FDIVP st(1), st(0)
    cameraNative006edd6c_006eee9f:
        FST dword ptr [EBP + 0fffffd94h]
    cameraNative006edd6c_006eeea5:
        FLD dword ptr [EBP + 0fffffec0h]
    cameraNative006edd6c_006eeeab:
        FLD dword ptr [EBP + -054h]
    cameraNative006edd6c_006eeeae:
        FCHS
    cameraNative006edd6c_006eeeb0:
        FXCH
    cameraNative006edd6c_006eeeb2:
        FMUL st(0), st(4)
    cameraNative006edd6c_006eeeb4:
        FXCH
    cameraNative006edd6c_006eeeb6:
        FMUL dword ptr [EBP + 0fffffebch]
    cameraNative006edd6c_006eeebc:
        FLD dword ptr [EBP + -05ch]
    cameraNative006edd6c_006eeebf:
        FMUL st(0), st(2)
    cameraNative006edd6c_006eeec1:
        FSUBP st(1), st(0)
    cameraNative006edd6c_006eeec3:
        FXCH st(5)
    cameraNative006edd6c_006eeec5:
        FMULP st(1), st(0)
    cameraNative006edd6c_006eeec7:
        FLD dword ptr [EBP + 0fffffec4h]
    cameraNative006edd6c_006eeecd:
        FMUL st(0), st(3)
    cameraNative006edd6c_006eeecf:
        FXCH st(3)
    cameraNative006edd6c_006eeed1:
        FSUBP st(5),st(0)
    cameraNative006edd6c_006eeed3:
        FXCH st(4)
    cameraNative006edd6c_006eeed5:
        FSTP dword ptr [EBP + 0fffffd98h]
    cameraNative006edd6c_006eeedb:
        FXCH
    cameraNative006edd6c_006eeedd:
        FMUL st(0), st(4)
    cameraNative006edd6c_006eeedf:
        FMULP st(1), st(0)
    cameraNative006edd6c_006eeee1:
        FLD dword ptr [EBP + -058h]
    cameraNative006edd6c_006eeee4:
        FCHS
    cameraNative006edd6c_006eeee6:
        FMUL dword ptr [EBP + 0fffffebch]
    cameraNative006edd6c_006eeeec:
        FSUBRP st(2),st(0)
    cameraNative006edd6c_006eeeee:
        FXCH st(3)
    cameraNative006edd6c_006eeef0:
        FSUBP st(1), st(0)
    cameraNative006edd6c_006eeef2:
        FSTP dword ptr [EBP + 0fffffd9ch]
    cameraNative006edd6c_006eeef8:
        FLD dword ptr [EBP + -04ch]
    cameraNative006edd6c_006eeefb:
        FCHS
    cameraNative006edd6c_006eeefd:
        FMUL dword ptr [EBP + 0fffffebch]
    cameraNative006edd6c_006eef03:
        FSUBRP st(1), st(0)
    cameraNative006edd6c_006eef05:
        FSUBRP st(1), st(0)
    cameraNative006edd6c_006eef07:
        FSTP dword ptr [EBP + 0fffffda0h]
    cameraNative006edd6c_006eef0d:
        MOV dword ptr [EBP + 0fffffcech],EAX
    cameraNative006edd6c_006eef13:
        MOV dword ptr [EBP + 0fffffcf0h],EDX
    cameraNative006edd6c_006eef19:
        MOV EAX,dword ptr [EBP + 0fffffd88h]
    cameraNative006edd6c_006eef1f:
        MOV EDX,dword ptr [EBP + -044h]
    cameraNative006edd6c_006eef22:
        MOV dword ptr [EBP + 0fffffcf4h],ECX
    cameraNative006edd6c_006eef28:
        MOV dword ptr [EBP + 0fffffcf8h],ESI
    cameraNative006edd6c_006eef2e:
        MOV dword ptr [EBP + 0fffffcfch],EDI
    cameraNative006edd6c_006eef34:
        MOV dword ptr [EBP + 0fffffd00h],EAX
    cameraNative006edd6c_006eef3a:
        MOV EAX,dword ptr [EBP + 0fffffd8ch]
    cameraNative006edd6c_006eef40:
        MOV dword ptr [EBP + 0fffffd04h],EAX
    cameraNative006edd6c_006eef46:
        MOV EAX,dword ptr [EBP + 0fffffd90h]
    cameraNative006edd6c_006eef4c:
        MOV dword ptr [EBP + 0fffffd08h],EAX
    cameraNative006edd6c_006eef52:
        MOV EAX,dword ptr [EBP + 0fffffd94h]
    cameraNative006edd6c_006eef58:
        MOV dword ptr [EBP + 0fffffd0ch],EAX
    cameraNative006edd6c_006eef5e:
        MOV EAX,dword ptr [EBP + 0fffffd98h]
    cameraNative006edd6c_006eef64:
        MOV dword ptr [EBP + 0fffffd10h],EAX
    cameraNative006edd6c_006eef6a:
        MOV EAX,dword ptr [EBP + 0fffffd9ch]
    cameraNative006edd6c_006eef70:
        MOV dword ptr [EBP + 0fffffd14h],EAX
    cameraNative006edd6c_006eef76:
        MOV EAX,dword ptr [EBP + 0fffffda0h]
    cameraNative006edd6c_006eef7c:
        MOV dword ptr [EBP + 0fffffd18h],EAX
    cameraNative006edd6c_006eef82:
        MOV EAX,dword ptr [EBP + 0fffffda4h]
    cameraNative006edd6c_006eef88:
        MOV dword ptr [EBP + 0fffffd1ch],EAX
    cameraNative006edd6c_006eef8e:
        MOV EAX,dword ptr [EBP + 0fffffda8h]
    cameraNative006edd6c_006eef94:
        MOV dword ptr [EBP + 0fffffd20h],EAX
    cameraNative006edd6c_006eef9a:
        MOV EAX,dword ptr [EBP + 0fffffdach]
    cameraNative006edd6c_006eefa0:
        MOV dword ptr [EBP + 0fffffd24h],EAX
    cameraNative006edd6c_006eefa6:
        LEA EAX,[EBP + 0fffffcdch]
    cameraNative006edd6c_006eefac:
        MOV dword ptr [EBP + -03ch],EAX
    cameraNative006edd6c_006eefaf:
        MOV EAX,dword ptr [EDX + 04h]
    cameraNative006edd6c_006eefb2:
        MOV EDX,dword ptr [EDX]
    cameraNative006edd6c_006eefb4:
        MOV dword ptr [EBP + 0ffffff58h],EAX
    cameraNative006edd6c_006eefba:
        LEA EAX,[EAX + 01h]
    cameraNative006edd6c_006eefbd:
        CMP EAX,EDX
    cameraNative006edd6c_006eefbf:
        JG cameraNative006edd6c_006eefc9
    cameraNative006edd6c_006eefc1:
        MOV EDX,dword ptr [EBP + -044h]
    cameraNative006edd6c_006eefc4:
        MOV dword ptr [EDX + 04h],EAX
    cameraNative006edd6c_006eefc7:
        JMP cameraNative006edd6c_006ef03e
    cameraNative006edd6c_006eefc9:
        ADD EDX,08h
    cameraNative006edd6c_006eefcc:
        CMP EAX,EDX
    cameraNative006edd6c_006eefce:
        JG cameraNative006edd6c_006eefd2
    cameraNative006edd6c_006eefd0:
        MOV EAX,EDX
    cameraNative006edd6c_006eefd2:
        MOV EDX,dword ptr [EBP + -044h]
    cameraNative006edd6c_006eefd5:
        MOV ECX,dword ptr [EDX + 0ch]
    cameraNative006edd6c_006eefd8:
        MOV dword ptr [EBP + 0ffffff50h],ECX
    cameraNative006edd6c_006eefde:
        MOV EDI,dword ptr [EDX + 08h]
    cameraNative006edd6c_006eefe1:
        LEA ESI,[EAX + EAX*01h]
    cameraNative006edd6c_006eefe4:
        MOV dword ptr [EBP + 0ffffff58h],EDI
    cameraNative006edd6c_006eefea:
        ADD ESI,ESI
    cameraNative006edd6c_006eefec:
        SUB ESI,EAX
    cameraNative006edd6c_006eefee:
        ADD ESI,ESI
    cameraNative006edd6c_006eeff0:
        ADD ESI,ESI
    cameraNative006edd6c_006eeff2:
        ADD ESI,ESI
    cameraNative006edd6c_006eeff4:
        ADD ESI,ESI
    cameraNative006edd6c_006eeff6:
        ADD ESI,ESI
    cameraNative006edd6c_006eeff8:
        MOV EAX,dword ptr [ECX]
    cameraNative006edd6c_006eeffa:
        PUSH ESI
    cameraNative006edd6c_006eeffb:
        PUSH EDI
    cameraNative006edd6c_006eeffc:
        CALL dword ptr [EAX + 01ch]
    cameraNative006edd6c_006eefff:
        MOV dword ptr [EBP + -080h],EAX
    cameraNative006edd6c_006ef002:
        MOV ECX,dword ptr [EBP + 0ffffff50h]
    cameraNative006edd6c_006ef008:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ef00a:
        MOV EAX,EDI
    cameraNative006edd6c_006ef00c:
        PUSH EAX
    cameraNative006edd6c_006ef00d:
        CALL dword ptr [EDX + 08h]
    cameraNative006edd6c_006ef010:
        MOV EDX,EAX
    cameraNative006edd6c_006ef012:
        MOV ECX,dword ptr [EBP + -080h]
    cameraNative006edd6c_006ef015:
        MOVZX ECX,CL
    cameraNative006edd6c_006ef018:
        TEST ECX,ECX
    cameraNative006edd6c_006ef01a:
        JZ cameraNative006edd6c_006f0246
    cameraNative006edd6c_006ef020:
        MOV ESI,dword ptr [EBP + -044h]
    cameraNative006edd6c_006ef023:
        MOV EDI,dword ptr [ESI + 04h]
    cameraNative006edd6c_006ef026:
        MOV EAX,0aaaaaaabh
    cameraNative006edd6c_006ef02b:
        MUL EDX
    cameraNative006edd6c_006ef02d:
        SHR EDX,06h
    cameraNative006edd6c_006ef030:
        MOV dword ptr [EBP + 0ffffff58h],EDI
    cameraNative006edd6c_006ef036:
        MOV dword ptr [ESI],EDX
    cameraNative006edd6c_006ef038:
        MOV dword ptr [ESI + 08h],ECX
    cameraNative006edd6c_006ef03b:
        INC dword ptr [ESI + 04h]
    cameraNative006edd6c_006ef03e:
        MOV EAX,dword ptr [EBP + 0ffffff58h]
    cameraNative006edd6c_006ef044:
        LEA EDX,[EAX + 01h]
    cameraNative006edd6c_006ef047:
        CMP EAX,EDX
    cameraNative006edd6c_006ef049:
        MOV dword ptr [EBP + -080h],EDX
    cameraNative006edd6c_006ef04c:
        JGE cameraNative006edd6c_006ef230
    cameraNative006edd6c_006ef052:
        MOV EAX,dword ptr [EBP + 0ffffff58h]
    cameraNative006edd6c_006ef058:
        LEA EDX,[EAX + EAX*01h]
    cameraNative006edd6c_006ef05b:
        ADD EDX,EDX
    cameraNative006edd6c_006ef05d:
        SUB EDX,EAX
    cameraNative006edd6c_006ef05f:
        ADD EDX,EDX
    cameraNative006edd6c_006ef061:
        ADD EDX,EDX
    cameraNative006edd6c_006ef063:
        MOV dword ptr [EBP + -038h],EDX
    cameraNative006edd6c_006ef066:
        LEA EAX,[EDX + EDX*01h]
    cameraNative006edd6c_006ef069:
        ADD EAX,EAX
    cameraNative006edd6c_006ef06b:
        ADD EAX,EAX
    cameraNative006edd6c_006ef06d:
        MOV ECX,dword ptr [EBP + -044h]
    cameraNative006edd6c_006ef070:
        MOV ESI,dword ptr [ECX + 08h]
    cameraNative006edd6c_006ef073:
        MOV dword ptr [EBP + -034h],ESI
    cameraNative006edd6c_006ef076:
        ADD EAX,ESI
    cameraNative006edd6c_006ef078:
        JZ cameraNative006edd6c_006ef214
    cameraNative006edd6c_006ef07e:
        MOV dword ptr [EBP + -04h],01dh
    cameraNative006edd6c_006ef085:
        MOV dword ptr [EBP + 0ffffff00h],EAX
    cameraNative006edd6c_006ef08b:
        MOV ECX,dword ptr [EBP + -03ch]
    cameraNative006edd6c_006ef08e:
        MOV EDX,ESI
    cameraNative006edd6c_006ef090:
        MOV dword ptr [EBP + 0ffffff04h],ECX
    cameraNative006edd6c_006ef096:
        MOV ESI,dword ptr [ECX + 0ch]
    cameraNative006edd6c_006ef099:
        MOV EDI,dword ptr [EBP + -038h]
    cameraNative006edd6c_006ef09c:
        MOV dword ptr [EDX + EDI*08h + 0ch],ESI
    cameraNative006edd6c_006ef0a0:
        XOR EAX,EAX
    cameraNative006edd6c_006ef0a2:
        MOV dword ptr [EDX + EDI*08h + 04h],EAX
    cameraNative006edd6c_006ef0a6:
        MOV dword ptr [EDX + EDI*08h],EAX
    cameraNative006edd6c_006ef0a9:
        MOV EAX,dword ptr [ECX + 04h]
    cameraNative006edd6c_006ef0ac:
        TEST EAX,EAX
    cameraNative006edd6c_006ef0ae:
        JNZ cameraNative006edd6c_006ef0c3
    cameraNative006edd6c_006ef0b0:
        XOR EAX,EAX
    cameraNative006edd6c_006ef0b2:
        MOV ECX,EDI
    cameraNative006edd6c_006ef0b4:
        MOV dword ptr [EBP + -040h],EAX
    cameraNative006edd6c_006ef0b7:
        XOR EAX,EAX
    cameraNative006edd6c_006ef0b9:
        MOV dword ptr [EDX + ECX*08h + 08h],00h
    cameraNative006edd6c_006ef0c1:
        JMP cameraNative006edd6c_006ef0ea
    cameraNative006edd6c_006ef0c3:
        MOV EDX,dword ptr [ESI]
    cameraNative006edd6c_006ef0c5:
        MOV ECX,ESI
    cameraNative006edd6c_006ef0c7:
        PUSH EAX
    cameraNative006edd6c_006ef0c8:
        CALL dword ptr [EDX + 010h]
    cameraNative006edd6c_006ef0cb:
        MOV dword ptr [EBP + -040h],EAX
    cameraNative006edd6c_006ef0ce:
        MOV EDX,dword ptr [ESI]
    cameraNative006edd6c_006ef0d0:
        MOV ECX,ESI
    cameraNative006edd6c_006ef0d2:
        PUSH EAX
    cameraNative006edd6c_006ef0d3:
        CALL dword ptr [EDX + 08h]
    cameraNative006edd6c_006ef0d6:
        MOV ESI,dword ptr [EBP + -040h]
    cameraNative006edd6c_006ef0d9:
        MOV EDX,dword ptr [EBP + -034h]
    cameraNative006edd6c_006ef0dc:
        MOV ECX,EDI
    cameraNative006edd6c_006ef0de:
        MOV dword ptr [EDX + ECX*08h + 08h],ESI
    cameraNative006edd6c_006ef0e2:
        TEST ESI,ESI
    cameraNative006edd6c_006ef0e4:
        JZ cameraNative006edd6c_006ef107
    cameraNative006edd6c_006ef0ea:
        MOV EDI,dword ptr [EBP + -03ch]
    cameraNative006edd6c_006ef0ed:
        MOV ESI,dword ptr [EDI + 04h]
    cameraNative006edd6c_006ef0f0:
        MOV dword ptr [EDX + ECX*08h + 04h],ESI
    cameraNative006edd6c_006ef0f4:
        MOV dword ptr [EDX + ECX*08h],EAX
    cameraNative006edd6c_006ef0f7:
        MOV EAX,dword ptr [EBP + -040h]
    cameraNative006edd6c_006ef0fa:
        PUSH ESI
    cameraNative006edd6c_006ef0fb:
        PUSH dword ptr [EDI + 08h]
    cameraNative006edd6c_006ef0fe:
        PUSH EAX
    cameraNative006edd6c_006ef0ff:
        CALL cameraCopyMemory
    cameraNative006edd6c_006ef104:
        ADD ESP,0ch
    cameraNative006edd6c_006ef107:
        MOV dword ptr [EBP + -04h],01eh
    cameraNative006edd6c_006ef10e:
        MOV ESI,dword ptr [EBP + 0ffffff04h]
    cameraNative006edd6c_006ef114:
        MOV ECX,dword ptr [ESI + 010h]
    cameraNative006edd6c_006ef117:
        MOV EDX,dword ptr [EBP + -034h]
    cameraNative006edd6c_006ef11a:
        MOV EAX,dword ptr [EBP + -038h]
    cameraNative006edd6c_006ef11d:
        MOV dword ptr [EDX + EAX*08h + 010h],ECX
    cameraNative006edd6c_006ef121:
        MOV EDI,dword ptr [ESI + 014h]
    cameraNative006edd6c_006ef124:
        MOV dword ptr [EDX + EAX*08h + 014h],EDI
    cameraNative006edd6c_006ef128:
        MOV ECX,dword ptr [ESI + 018h]
    cameraNative006edd6c_006ef12b:
        MOV dword ptr [EDX + EAX*08h + 018h],ECX
    cameraNative006edd6c_006ef12f:
        MOV ECX,dword ptr [ESI + 01ch]
    cameraNative006edd6c_006ef132:
        MOV dword ptr [EDX + EAX*08h + 01ch],ECX
    cameraNative006edd6c_006ef136:
        MOV ECX,dword ptr [ESI + 020h]
    cameraNative006edd6c_006ef139:
        MOV dword ptr [EDX + EAX*08h + 020h],ECX
    cameraNative006edd6c_006ef13d:
        MOV ECX,dword ptr [ESI + 024h]
    cameraNative006edd6c_006ef140:
        MOV dword ptr [EDX + EAX*08h + 024h],ECX
    cameraNative006edd6c_006ef144:
        MOV ECX,dword ptr [ESI + 028h]
    cameraNative006edd6c_006ef147:
        MOV dword ptr [EDX + EAX*08h + 028h],ECX
    cameraNative006edd6c_006ef14b:
        MOV ECX,dword ptr [ESI + 02ch]
    cameraNative006edd6c_006ef14e:
        MOV dword ptr [EDX + EAX*08h + 02ch],ECX
    cameraNative006edd6c_006ef152:
        MOV ECX,dword ptr [ESI + 030h]
    cameraNative006edd6c_006ef155:
        MOV dword ptr [EDX + EAX*08h + 030h],ECX
    cameraNative006edd6c_006ef159:
        MOV ECX,dword ptr [ESI + 034h]
    cameraNative006edd6c_006ef15c:
        MOV dword ptr [EDX + EAX*08h + 034h],ECX
    cameraNative006edd6c_006ef160:
        MOV ECX,dword ptr [ESI + 038h]
    cameraNative006edd6c_006ef163:
        MOV dword ptr [EDX + EAX*08h + 038h],ECX
    cameraNative006edd6c_006ef167:
        MOV ECX,dword ptr [ESI + 03ch]
    cameraNative006edd6c_006ef16a:
        MOV dword ptr [EDX + EAX*08h + 03ch],ECX
    cameraNative006edd6c_006ef16e:
        MOV ECX,dword ptr [ESI + 040h]
    cameraNative006edd6c_006ef171:
        MOV dword ptr [EDX + EAX*08h + 040h],ECX
    cameraNative006edd6c_006ef175:
        MOV ECX,dword ptr [ESI + 044h]
    cameraNative006edd6c_006ef178:
        MOV dword ptr [EDX + EAX*08h + 044h],ECX
    cameraNative006edd6c_006ef17c:
        MOV ECX,dword ptr [ESI + 048h]
    cameraNative006edd6c_006ef17f:
        MOV dword ptr [EDX + EAX*08h + 048h],ECX
    cameraNative006edd6c_006ef183:
        MOV ESI,dword ptr [EBP + 0ffffff04h]
    cameraNative006edd6c_006ef189:
        MOV ECX,dword ptr [ESI + 04ch]
    cameraNative006edd6c_006ef18c:
        MOV dword ptr [EDX + EAX*08h + 04ch],ECX
    cameraNative006edd6c_006ef190:
        MOV ECX,dword ptr [ESI + 05ch]
    cameraNative006edd6c_006ef193:
        MOV dword ptr [EBP + 0ffffff50h],ECX
    cameraNative006edd6c_006ef199:
        MOV dword ptr [EDX + EAX*08h + 05ch],ECX
    cameraNative006edd6c_006ef19d:
        XOR ECX,ECX
    cameraNative006edd6c_006ef19f:
        MOV dword ptr [EDX + EAX*08h + 054h],ECX
    cameraNative006edd6c_006ef1a3:
        MOV dword ptr [EDX + EAX*08h + 050h],ECX
    cameraNative006edd6c_006ef1a7:
        MOV EAX,dword ptr [ESI + 054h]
    cameraNative006edd6c_006ef1aa:
        TEST EAX,EAX
    cameraNative006edd6c_006ef1ac:
        JNZ cameraNative006edd6c_006ef1c2
    cameraNative006edd6c_006ef1ae:
        XOR EAX,EAX
    cameraNative006edd6c_006ef1b0:
        MOV ECX,dword ptr [EBP + -038h]
    cameraNative006edd6c_006ef1b3:
        MOV dword ptr [EBP + -040h],EAX
    cameraNative006edd6c_006ef1b6:
        XOR EAX,EAX
    cameraNative006edd6c_006ef1b8:
        MOV dword ptr [EDX + ECX*08h + 058h],00h
    cameraNative006edd6c_006ef1c0:
        JMP cameraNative006edd6c_006ef1f2
    cameraNative006edd6c_006ef1c2:
        ADD EAX,EAX
    cameraNative006edd6c_006ef1c4:
        ADD EAX,EAX
    cameraNative006edd6c_006ef1c6:
        MOV ECX,dword ptr [EBP + 0ffffff50h]
    cameraNative006edd6c_006ef1cc:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ef1ce:
        PUSH EAX
    cameraNative006edd6c_006ef1cf:
        CALL dword ptr [EDX + 010h]
    cameraNative006edd6c_006ef1d2:
        MOV dword ptr [EBP + -040h],EAX
    cameraNative006edd6c_006ef1d5:
        MOV ECX,dword ptr [EBP + 0ffffff50h]
    cameraNative006edd6c_006ef1db:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ef1dd:
        PUSH EAX
    cameraNative006edd6c_006ef1de:
        CALL dword ptr [EDX + 08h]
    cameraNative006edd6c_006ef1e1:
        MOV EDI,dword ptr [EBP + -040h]
    cameraNative006edd6c_006ef1e4:
        MOV EDX,dword ptr [EBP + -034h]
    cameraNative006edd6c_006ef1e7:
        MOV ECX,dword ptr [EBP + -038h]
    cameraNative006edd6c_006ef1ea:
        MOV dword ptr [EDX + ECX*08h + 058h],EDI
    cameraNative006edd6c_006ef1ee:
        TEST EDI,EDI
    cameraNative006edd6c_006ef1f0:
        JZ cameraNative006edd6c_006ef214
    cameraNative006edd6c_006ef1f2:
        MOV EDI,dword ptr [ESI + 054h]
    cameraNative006edd6c_006ef1f5:
        MOV dword ptr [EDX + ECX*08h + 054h],EDI
    cameraNative006edd6c_006ef1f9:
        SHR EAX,02h
    cameraNative006edd6c_006ef1fc:
        ADD EDI,EDI
    cameraNative006edd6c_006ef1fe:
        MOV dword ptr [EDX + ECX*08h + 050h],EAX
    cameraNative006edd6c_006ef202:
        ADD EDI,EDI
    cameraNative006edd6c_006ef204:
        MOV EAX,dword ptr [EBP + -040h]
    cameraNative006edd6c_006ef207:
        PUSH EDI
    cameraNative006edd6c_006ef208:
        PUSH dword ptr [ESI + 058h]
    cameraNative006edd6c_006ef20b:
        PUSH EAX
    cameraNative006edd6c_006ef20c:
        CALL cameraCopyMemory
    cameraNative006edd6c_006ef211:
        ADD ESP,0ch
    cameraNative006edd6c_006ef214:
        MOV EAX,dword ptr [EBP + 0ffffff58h]
    cameraNative006edd6c_006ef21a:
        INC EAX
    cameraNative006edd6c_006ef21b:
        MOV EDX,dword ptr [EBP + -080h]
    cameraNative006edd6c_006ef21e:
        MOV dword ptr [EBP + 0ffffff58h],EAX
    cameraNative006edd6c_006ef224:
        ADD dword ptr [EBP + -03ch],060h
    cameraNative006edd6c_006ef228:
        CMP EAX,EDX
    cameraNative006edd6c_006ef22a:
        JL cameraNative006edd6c_006ef052
    cameraNative006edd6c_006ef230:
        MOV EAX,dword ptr [EBP + -044h]
    cameraNative006edd6c_006ef233:
        MOV EDX,dword ptr [EAX + 04h]
    cameraNative006edd6c_006ef236:
        DEC EDX
    cameraNative006edd6c_006ef237:
        MOV ECX,dword ptr [EBP + 0fffffdd0h]
    cameraNative006edd6c_006ef23d:
        MOV ESI,dword ptr [EBP + 0ffffff54h]
    cameraNative006edd6c_006ef243:
        LEA EDI,[EBP + 0fffffcdch]
    cameraNative006edd6c_006ef249:
        MOV dword ptr [ECX + ESI*04h],EDX
    cameraNative006edd6c_006ef24c:
        MOV dword ptr [EBP + 0fffffe90h],EDI
    cameraNative006edd6c_006ef252:
        MOV dword ptr [EBP + -04h],021h
    cameraNative006edd6c_006ef259:
        MOV dword ptr [EBP + -04h],022h
    cameraNative006edd6c_006ef260:
        MOV dword ptr [EBP + -04h],021h
    cameraNative006edd6c_006ef267:
        MOV EAX,dword ptr [EBP + 0fffffd34h]
    cameraNative006edd6c_006ef26d:
        TEST EAX,EAX
    cameraNative006edd6c_006ef26f:
        JZ cameraNative006edd6c_006ef27d
    cameraNative006edd6c_006ef271:
        MOV ECX,dword ptr [EBP + 0fffffd38h]
    cameraNative006edd6c_006ef277:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ef279:
        PUSH EAX
    cameraNative006edd6c_006ef27a:
        CALL dword ptr [EDX + 024h]
    cameraNative006edd6c_006ef27d:
        LEA EAX,[EBP + 0fffffcdch]
    cameraNative006edd6c_006ef283:
        MOV dword ptr [EBP + 0fffffe60h],EAX
    cameraNative006edd6c_006ef289:
        MOV dword ptr [EBP + -04h],023h
    cameraNative006edd6c_006ef290:
        MOV dword ptr [EBP + -04h],03h
    cameraNative006edd6c_006ef297:
        MOV EAX,dword ptr [EBP + 0fffffce4h]
    cameraNative006edd6c_006ef29d:
        TEST EAX,EAX
    cameraNative006edd6c_006ef29f:
        JZ cameraNative006edd6c_006ee35f
    cameraNative006edd6c_006ef2a5:
        MOV ECX,dword ptr [EBP + 0fffffce8h]
    cameraNative006edd6c_006ef2ab:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ef2ad:
        PUSH EAX
    cameraNative006edd6c_006ef2ae:
        CALL dword ptr [EDX + 024h]
    cameraNative006edd6c_006ef2b1:
        JMP cameraNative006edd6c_006ee35f
    cameraNative006edd6c_006ef2b6:
        MOV EDX,offset cameraEmptyText
    cameraNative006edd6c_006ef2bb:
        JMP cameraNative006edd6c_006ee06e
    cameraNative006edd6c_006ef2c0:
        LEA EAX,[EBP + 0ffffff24h]
    cameraNative006edd6c_006ef2c6:
        MOV dword ptr [EBP + 0ffffff18h],EAX
    cameraNative006edd6c_006ef2cc:
        MOV dword ptr [EBP + -04h],0ah
    cameraNative006edd6c_006ef2d3:
        MOV dword ptr [EBP + -04h],05h
    cameraNative006edd6c_006ef2da:
        MOV EAX,dword ptr [EBP + 0ffffff2ch]
    cameraNative006edd6c_006ef2e0:
        TEST EAX,EAX
    cameraNative006edd6c_006ef2e2:
        JZ cameraNative006edd6c_006ef2f0
    cameraNative006edd6c_006ef2e4:
        MOV ECX,dword ptr [EBP + 0ffffff30h]
    cameraNative006edd6c_006ef2ea:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ef2ec:
        PUSH EAX
    cameraNative006edd6c_006ef2ed:
        CALL dword ptr [EDX + 024h]
    cameraNative006edd6c_006ef2f0:
        MOV EAX,dword ptr [EBP + 0ffffff58h]
    cameraNative006edd6c_006ef2f6:
        INC EAX
    cameraNative006edd6c_006ef2f7:
        MOV EDX,dword ptr [EBP + -080h]
    cameraNative006edd6c_006ef2fa:
        MOV dword ptr [EBP + 0ffffff58h],EAX
    cameraNative006edd6c_006ef300:
        CMP EAX,EDX
    cameraNative006edd6c_006ef302:
        JL cameraNative006edd6c_006ee0e8
    cameraNative006edd6c_006ef308:
        MOV EAX,dword ptr [EBP + -044h]
    cameraNative006edd6c_006ef30b:
        LEA EDX,[EAX + 030h]
    cameraNative006edd6c_006ef30e:
        MOV ESI,dword ptr [EAX + 034h]
    cameraNative006edd6c_006ef311:
        MOV dword ptr [EBP + -080h],EDX
    cameraNative006edd6c_006ef314:
        LEA EDX,[ESI + 01h]
    cameraNative006edd6c_006ef317:
        MOV EAX,dword ptr [EAX + 030h]
    cameraNative006edd6c_006ef31a:
        CMP EDX,EAX
    cameraNative006edd6c_006ef31c:
        JG cameraNative006edd6c_006ef33a
    cameraNative006edd6c_006ef31e:
        LEA ECX,[ESI + ESI*01h]
    cameraNative006edd6c_006ef321:
        ADD ECX,ECX
    cameraNative006edd6c_006ef323:
        MOV EAX,dword ptr [EBP + -044h]
    cameraNative006edd6c_006ef326:
        ADD ECX,dword ptr [EAX + 038h]
    cameraNative006edd6c_006ef329:
        MOV EDX,dword ptr [EBP + 0ffffff08h]
    cameraNative006edd6c_006ef32f:
        MOV dword ptr [ECX],EDX
    cameraNative006edd6c_006ef331:
        MOV EDX,dword ptr [EAX + 034h]
    cameraNative006edd6c_006ef334:
        INC EDX
    cameraNative006edd6c_006ef335:
        MOV dword ptr [EAX + 034h],EDX
    cameraNative006edd6c_006ef338:
        JMP cameraNative006edd6c_006ef3a8
    cameraNative006edd6c_006ef33a:
        JLE cameraNative006edd6c_006ef356
    cameraNative006edd6c_006ef33c:
        LEA ECX,[ESI + 08h]
    cameraNative006edd6c_006ef33f:
        MOV EAX,080000001h
    cameraNative006edd6c_006ef344:
        IMUL ECX
    cameraNative006edd6c_006ef346:
        ADD EDX,ECX
    cameraNative006edd6c_006ef348:
        SAR EDX,02h
    cameraNative006edd6c_006ef34b:
        SAR ECX,01fh
    cameraNative006edd6c_006ef34e:
        SUB EDX,ECX
    cameraNative006edd6c_006ef350:
        ADD EDX,EDX
    cameraNative006edd6c_006ef352:
        ADD EDX,EDX
    cameraNative006edd6c_006ef354:
        ADD EDX,EDX
    cameraNative006edd6c_006ef356:
        MOV EDI,dword ptr [EBP + -044h]
    cameraNative006edd6c_006ef359:
        MOV ECX,dword ptr [EDI + 03ch]
    cameraNative006edd6c_006ef35c:
        ADD EDX,EDX
    cameraNative006edd6c_006ef35e:
        MOV dword ptr [EBP + 0ffffff58h],ECX
    cameraNative006edd6c_006ef364:
        ADD EDX,EDX
    cameraNative006edd6c_006ef366:
        MOV EAX,dword ptr [ECX]
    cameraNative006edd6c_006ef368:
        PUSH EDX
    cameraNative006edd6c_006ef369:
        PUSH dword ptr [EDI + 038h]
    cameraNative006edd6c_006ef36c:
        CALL dword ptr [EAX + 020h]
    cameraNative006edd6c_006ef36f:
        MOV EDI,EAX
    cameraNative006edd6c_006ef371:
        MOV ECX,dword ptr [EBP + 0ffffff58h]
    cameraNative006edd6c_006ef377:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ef379:
        PUSH EDI
    cameraNative006edd6c_006ef37a:
        CALL dword ptr [EDX + 08h]
    cameraNative006edd6c_006ef37d:
        TEST EDI,EDI
    cameraNative006edd6c_006ef37f:
        JZ cameraNative006edd6c_006ef3fa
    cameraNative006edd6c_006ef381:
        SHR EAX,02h
    cameraNative006edd6c_006ef384:
        MOV EDX,dword ptr [EBP + -044h]
    cameraNative006edd6c_006ef387:
        MOV dword ptr [EDX + 030h],EAX
    cameraNative006edd6c_006ef38a:
        MOV dword ptr [EDX + 038h],EDI
    cameraNative006edd6c_006ef38d:
        MOV EDX,dword ptr [EDX + 034h]
    cameraNative006edd6c_006ef390:
        ADD EDX,EDX
    cameraNative006edd6c_006ef392:
        ADD EDX,EDX
    cameraNative006edd6c_006ef394:
        ADD EDX,EDI
    cameraNative006edd6c_006ef396:
        MOV EAX,dword ptr [EBP + 0ffffff08h]
    cameraNative006edd6c_006ef39c:
        MOV dword ptr [EDX],EAX
    cameraNative006edd6c_006ef39e:
        MOV EAX,dword ptr [EBP + -044h]
    cameraNative006edd6c_006ef3a1:
        MOV EDX,dword ptr [EAX + 034h]
    cameraNative006edd6c_006ef3a4:
        INC EDX
    cameraNative006edd6c_006ef3a5:
        MOV dword ptr [EAX + 034h],EDX
    cameraNative006edd6c_006ef3a8:
        MOV EAX,dword ptr [EBP + -044h]
    cameraNative006edd6c_006ef3ab:
        MOV EDX,dword ptr [EAX + 038h]
    cameraNative006edd6c_006ef3ae:
        MOV ECX,dword ptr [EDX + ESI*04h]
    cameraNative006edd6c_006ef3b1:
        MOV ESI,dword ptr [EBP + 0ffffff64h]
    cameraNative006edd6c_006ef3b7:
        LEA EDI,[EBP + 0fffffec8h]
    cameraNative006edd6c_006ef3bd:
        MOV dword ptr [ECX + 04h],ESI
    cameraNative006edd6c_006ef3c0:
        INC ESI
    cameraNative006edd6c_006ef3c1:
        MOV dword ptr [EBP + 0ffffff64h],ESI
    cameraNative006edd6c_006ef3c7:
        MOV dword ptr [EBP + 0fffffd70h],EDI
    cameraNative006edd6c_006ef3cd:
        MOV dword ptr [EBP + -04h],0bh
    cameraNative006edd6c_006ef3d4:
        MOV dword ptr [EBP + -04h],03h
    cameraNative006edd6c_006ef3db:
        MOV EAX,dword ptr [EBP + 0fffffed0h]
    cameraNative006edd6c_006ef3e1:
        TEST EAX,EAX
    cameraNative006edd6c_006ef3e3:
        JZ cameraNative006edd6c_006ee35f
    cameraNative006edd6c_006ef3e9:
        MOV ECX,dword ptr [EBP + 0fffffed4h]
    cameraNative006edd6c_006ef3ef:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ef3f1:
        PUSH EAX
    cameraNative006edd6c_006ef3f2:
        CALL dword ptr [EDX + 024h]
    cameraNative006edd6c_006ef3f5:
        JMP cameraNative006edd6c_006ee35f
    cameraNative006edd6c_006ef3fa:
        MOV EDI,dword ptr [EBP + -044h]
    cameraNative006edd6c_006ef3fd:
        LEA ECX,[EDI + 038h]
    cameraNative006edd6c_006ef400:
        LEA EDX,[EDI + 034h]
    cameraNative006edd6c_006ef403:
        LEA EAX,[EBP + 0ffffff08h]
    cameraNative006edd6c_006ef409:
        PUSH 08h
    cameraNative006edd6c_006ef40b:
        PUSH EAX
    cameraNative006edd6c_006ef40c:
        PUSH 04h
    cameraNative006edd6c_006ef40e:
        PUSH 01h
    cameraNative006edd6c_006ef410:
        PUSH dword ptr [EDI + 034h]
    cameraNative006edd6c_006ef413:
        PUSH dword ptr [EDI + 03ch]
    cameraNative006edd6c_006ef416:
        PUSH EDX
    cameraNative006edd6c_006ef417:
        MOV EDX,dword ptr [EBP + -080h]
    cameraNative006edd6c_006ef41a:
        CALL cameraInsertArray
    cameraNative006edd6c_006ef41f:
        JMP cameraNative006edd6c_006ef3a8
    cameraNative006edd6c_006ef421:
        MOV dword ptr [EBP + 0ffffff50h],EDI
    cameraNative006edd6c_006ef427:
        MOV EDX,dword ptr [EBP + -034h]
    cameraNative006edd6c_006ef42a:
        LEA ECX,[EDX + 08h]
    cameraNative006edd6c_006ef42d:
        LEA EAX,[EDX + 04h]
    cameraNative006edd6c_006ef430:
        LEA EDI,[EBP + 0ffffff40h]
    cameraNative006edd6c_006ef436:
        PUSH 08h
    cameraNative006edd6c_006ef438:
        PUSH EDI
    cameraNative006edd6c_006ef439:
        MOV EDI,dword ptr [EBP + -040h]
    cameraNative006edd6c_006ef43c:
        PUSH 04h
    cameraNative006edd6c_006ef43e:
        PUSH 01h
    cameraNative006edd6c_006ef440:
        PUSH dword ptr [EDI + ESI*08h + 054h]
    cameraNative006edd6c_006ef444:
        PUSH dword ptr [EDI + ESI*08h + 05ch]
    cameraNative006edd6c_006ef448:
        PUSH EAX
    cameraNative006edd6c_006ef449:
        MOV EDI,dword ptr [EBP + 0ffffff50h]
    cameraNative006edd6c_006ef44f:
        CALL cameraInsertArray
    cameraNative006edd6c_006ef454:
        JMP cameraNative006edd6c_006ee345
    cameraNative006edd6c_006ef459:
        MOV ECX,offset cameraEmptyText
    cameraNative006edd6c_006ef45e:
        JMP cameraNative006edd6c_006ee266
    cameraNative006edd6c_006ef463:
        MOV EAX,offset cameraEmptyText
    cameraNative006edd6c_006ef468:
        JMP cameraNative006edd6c_006ee210
    cameraNative006edd6c_006ef46d:
        MOV EAX,offset cameraEmptyText
    cameraNative006edd6c_006ef472:
        JMP cameraNative006edd6c_006ee1c6
    cameraNative006edd6c_006ef477:
        MOV EAX,dword ptr [EBP + 0ffffff5ch]
    cameraNative006edd6c_006ef47d:
        TEST EAX,EAX
    cameraNative006edd6c_006ef47f:
        JZ cameraNative006edd6c_006ef496
    cameraNative006edd6c_006ef481:
        MOV EAX,dword ptr [EBP + -078h]
    cameraNative006edd6c_006ef484:
        TEST EAX,EAX
    cameraNative006edd6c_006ef486:
        JNZ cameraNative006edd6c_006ef496
    cameraNative006edd6c_006ef488:
        MOV ECX,dword ptr [EBP + -044h]
    cameraNative006edd6c_006ef48b:
        CALL cameraNative006f05d0
    cameraNative006edd6c_006ef490:
        MOV dword ptr [EBP + 0ffffff60h],EAX
    cameraNative006edd6c_006ef496:
        XOR EAX,EAX
    cameraNative006edd6c_006ef498:
        CMP dword ptr [EBP + 0fffffdech],00h
    cameraNative006edd6c_006ef49f:
        MOV dword ptr [EBP + -080h],EAX
    cameraNative006edd6c_006ef4a2:
        JBE cameraNative006edd6c_006ef737
    cameraNative006edd6c_006ef4a8:
        MOV EAX,dword ptr [EBP + 0ffffff60h]
    cameraNative006edd6c_006ef4ae:
        LEA EDX,[EAX + EAX*01h]
    cameraNative006edd6c_006ef4b1:
        ADD EDX,EDX
    cameraNative006edd6c_006ef4b3:
        SUB EDX,EAX
    cameraNative006edd6c_006ef4b5:
        ADD EDX,EDX
    cameraNative006edd6c_006ef4b7:
        ADD EDX,EDX
    cameraNative006edd6c_006ef4b9:
        MOV dword ptr [EBP + 0ffffff54h],EDX
    cameraNative006edd6c_006ef4bf:
        LEA ECX,[EDX + EDX*01h]
    cameraNative006edd6c_006ef4c2:
        ADD ECX,ECX
    cameraNative006edd6c_006ef4c4:
        ADD ECX,ECX
    cameraNative006edd6c_006ef4c6:
        MOV dword ptr [EBP + 0ffffff50h],ECX
    cameraNative006edd6c_006ef4cc:
        XOR EDI,EDI
    cameraNative006edd6c_006ef4ce:
        MOV EDX,dword ptr [EBP + 0fffffdf0h]
    cameraNative006edd6c_006ef4d4:
        MOV ECX,dword ptr [EBP + -080h]
    cameraNative006edd6c_006ef4d7:
        LEA EAX,[ECX + ECX*01h]
    cameraNative006edd6c_006ef4da:
        MOV ECX,dword ptr [EDX + ECX*04h]
    cameraNative006edd6c_006ef4dd:
        CMP dword ptr [ECX + 04h],00h
    cameraNative006edd6c_006ef4e1:
        MOV dword ptr [EBP + -078h],EAX
    cameraNative006edd6c_006ef4e4:
        JBE cameraNative006edd6c_006ef612
    cameraNative006edd6c_006ef4ea:
        MOV ESI,dword ptr [ECX + 08h]
    cameraNative006edd6c_006ef4ed:
        MOV EDX,dword ptr [ESI + EDI*04h]
    cameraNative006edd6c_006ef4f0:
        MOV EAX,dword ptr [EBP + 0fffffdd0h]
    cameraNative006edd6c_006ef4f6:
        MOV EAX,dword ptr [EAX + EDX*04h]
    cameraNative006edd6c_006ef4f9:
        LEA EDX,[EAX + EAX*01h]
    cameraNative006edd6c_006ef4fc:
        ADD EDX,EDX
    cameraNative006edd6c_006ef4fe:
        SUB EDX,EAX
    cameraNative006edd6c_006ef500:
        ADD EDX,EDX
    cameraNative006edd6c_006ef502:
        ADD EDX,EDX
    cameraNative006edd6c_006ef504:
        MOV dword ptr [EBP + 0ffffff58h],EDX
    cameraNative006edd6c_006ef50a:
        LEA EDX,[EDX + EDX*01h]
    cameraNative006edd6c_006ef50d:
        ADD EDX,EDX
    cameraNative006edd6c_006ef50f:
        ADD EDX,EDX
    cameraNative006edd6c_006ef511:
        MOV EAX,dword ptr [EBP + -044h]
    cameraNative006edd6c_006ef514:
        MOV ESI,dword ptr [EAX + 08h]
    cameraNative006edd6c_006ef517:
        MOV ECX,dword ptr [ECX + 010h]
    cameraNative006edd6c_006ef51a:
        LEA EAX,[ESI + EDX*01h + 050h]
    cameraNative006edd6c_006ef51e:
        MOV dword ptr [EBP + 0fffffe88h],ECX
    cameraNative006edd6c_006ef524:
        MOV ECX,dword ptr [EAX + 04h]
    cameraNative006edd6c_006ef527:
        LEA EDX,[ECX + 01h]
    cameraNative006edd6c_006ef52a:
        MOV dword ptr [EBP + 0ffffff64h],EAX
    cameraNative006edd6c_006ef530:
        MOV EAX,dword ptr [EAX]
    cameraNative006edd6c_006ef532:
        CMP EDX,EAX
    cameraNative006edd6c_006ef534:
        JG cameraNative006edd6c_006ef55a
    cameraNative006edd6c_006ef536:
        ADD ECX,ECX
    cameraNative006edd6c_006ef538:
        ADD ECX,ECX
    cameraNative006edd6c_006ef53a:
        MOV EAX,dword ptr [EBP + 0ffffff58h]
    cameraNative006edd6c_006ef540:
        ADD ECX,dword ptr [ESI + EAX*08h + 058h]
    cameraNative006edd6c_006ef544:
        MOV EDX,dword ptr [EBP + 0fffffe88h]
    cameraNative006edd6c_006ef54a:
        MOV dword ptr [ECX],EDX
    cameraNative006edd6c_006ef54c:
        MOV EDX,dword ptr [ESI + EAX*08h + 054h]
    cameraNative006edd6c_006ef550:
        INC EDX
    cameraNative006edd6c_006ef551:
        MOV dword ptr [ESI + EAX*08h + 054h],EDX
    cameraNative006edd6c_006ef555:
        JMP cameraNative006edd6c_006ef5fc
    cameraNative006edd6c_006ef55a:
        JLE cameraNative006edd6c_006ef576
    cameraNative006edd6c_006ef55c:
        ADD ECX,08h
    cameraNative006edd6c_006ef55f:
        MOV EAX,080000001h
    cameraNative006edd6c_006ef564:
        IMUL ECX
    cameraNative006edd6c_006ef566:
        ADD EDX,ECX
    cameraNative006edd6c_006ef568:
        SAR EDX,02h
    cameraNative006edd6c_006ef56b:
        SAR ECX,01fh
    cameraNative006edd6c_006ef56e:
        SUB EDX,ECX
    cameraNative006edd6c_006ef570:
        ADD EDX,EDX
    cameraNative006edd6c_006ef572:
        ADD EDX,EDX
    cameraNative006edd6c_006ef574:
        ADD EDX,EDX
    cameraNative006edd6c_006ef576:
        MOV dword ptr [EBP + -034h],EDI
    cameraNative006edd6c_006ef579:
        MOV EDI,dword ptr [EBP + 0ffffff58h]
    cameraNative006edd6c_006ef57f:
        MOV ECX,dword ptr [ESI + EDI*08h + 05ch]
    cameraNative006edd6c_006ef583:
        MOV dword ptr [EBP + 0ffffff60h],ECX
    cameraNative006edd6c_006ef589:
        ADD EDX,EDX
    cameraNative006edd6c_006ef58b:
        ADD EDX,EDX
    cameraNative006edd6c_006ef58d:
        MOV EAX,dword ptr [ECX]
    cameraNative006edd6c_006ef58f:
        PUSH EDX
    cameraNative006edd6c_006ef590:
        PUSH dword ptr [ESI + EDI*08h + 058h]
    cameraNative006edd6c_006ef594:
        MOV EDI,dword ptr [EBP + -034h]
    cameraNative006edd6c_006ef597:
        CALL dword ptr [EAX + 020h]
    cameraNative006edd6c_006ef59a:
        MOV dword ptr [EBP + 0ffffff5ch],EAX
    cameraNative006edd6c_006ef5a0:
        MOV ECX,dword ptr [EBP + 0ffffff60h]
    cameraNative006edd6c_006ef5a6:
        MOV EAX,dword ptr [ECX]
    cameraNative006edd6c_006ef5a8:
        MOV EDX,dword ptr [EBP + 0ffffff5ch]
    cameraNative006edd6c_006ef5ae:
        PUSH EDX
    cameraNative006edd6c_006ef5af:
        CALL dword ptr [EAX + 08h]
    cameraNative006edd6c_006ef5b2:
        MOV EDX,dword ptr [EBP + 0ffffff5ch]
    cameraNative006edd6c_006ef5b8:
        TEST EDX,EDX
    cameraNative006edd6c_006ef5ba:
        JZ cameraNative006edd6c_006ef7ed
    cameraNative006edd6c_006ef5c0:
        SHR EAX,02h
    cameraNative006edd6c_006ef5c3:
        MOV EDX,dword ptr [EBP + 0ffffff58h]
    cameraNative006edd6c_006ef5c9:
        MOV dword ptr [ESI + EDX*08h + 050h],EAX
    cameraNative006edd6c_006ef5cd:
        MOV EAX,dword ptr [EBP + 0ffffff5ch]
    cameraNative006edd6c_006ef5d3:
        MOV dword ptr [ESI + EDX*08h + 058h],EAX
    cameraNative006edd6c_006ef5d7:
        MOV EDX,dword ptr [ESI + EDX*08h + 054h]
    cameraNative006edd6c_006ef5db:
        ADD EDX,EDX
    cameraNative006edd6c_006ef5dd:
        ADD EDX,EDX
    cameraNative006edd6c_006ef5df:
        MOV EAX,dword ptr [EBP + 0fffffe88h]
    cameraNative006edd6c_006ef5e5:
        ADD EDX,dword ptr [EBP + 0ffffff5ch]
    cameraNative006edd6c_006ef5eb:
        MOV dword ptr [EDX],EAX
    cameraNative006edd6c_006ef5ed:
        MOV EAX,dword ptr [EBP + 0ffffff58h]
    cameraNative006edd6c_006ef5f3:
        MOV EDX,dword ptr [ESI + EAX*08h + 054h]
    cameraNative006edd6c_006ef5f7:
        INC EDX
    cameraNative006edd6c_006ef5f8:
        MOV dword ptr [ESI + EAX*08h + 054h],EDX
    cameraNative006edd6c_006ef5fc:
        INC EDI
    cameraNative006edd6c_006ef5fd:
        MOV EAX,dword ptr [EBP + 0fffffdf0h]
    cameraNative006edd6c_006ef603:
        MOV EDX,dword ptr [EBP + -078h]
    cameraNative006edd6c_006ef606:
        MOV ECX,dword ptr [EAX + EDX*02h]
    cameraNative006edd6c_006ef609:
        CMP EDI,dword ptr [ECX + 04h]
    cameraNative006edd6c_006ef60c:
        JC cameraNative006edd6c_006ef4ea
    cameraNative006edd6c_006ef612:
        MOVZX EAX,byte ptr [ECX + 014h]
    cameraNative006edd6c_006ef616:
        TEST EAX,EAX
    cameraNative006edd6c_006ef618:
        JZ cameraNative006edd6c_006ef719
    cameraNative006edd6c_006ef61e:
        MOV ESI,dword ptr [EBP + -044h]
    cameraNative006edd6c_006ef621:
        MOV ESI,dword ptr [ESI + 08h]
    cameraNative006edd6c_006ef624:
        MOV EDX,dword ptr [ECX + 010h]
    cameraNative006edd6c_006ef627:
        MOV dword ptr [EBP + 0fffffc54h],EDX
    cameraNative006edd6c_006ef62d:
        MOV EAX,dword ptr [EBP + 0ffffff50h]
    cameraNative006edd6c_006ef633:
        LEA EDI,[ESI + EAX*01h + 050h]
    cameraNative006edd6c_006ef637:
        MOV dword ptr [EBP + 0ffffff58h],EDI
    cameraNative006edd6c_006ef63d:
        MOV ECX,dword ptr [EDI + 04h]
    cameraNative006edd6c_006ef640:
        LEA EDX,[ECX + 01h]
    cameraNative006edd6c_006ef643:
        MOV dword ptr [EBP + 0ffffff64h],ECX
    cameraNative006edd6c_006ef649:
        MOV EAX,dword ptr [EDI]
    cameraNative006edd6c_006ef64b:
        CMP EDX,EAX
    cameraNative006edd6c_006ef64d:
        JG cameraNative006edd6c_006ef67f
    cameraNative006edd6c_006ef64f:
        ADD ECX,ECX
    cameraNative006edd6c_006ef651:
        ADD ECX,ECX
    cameraNative006edd6c_006ef653:
        MOV EAX,dword ptr [EBP + 0ffffff54h]
    cameraNative006edd6c_006ef659:
        ADD ECX,dword ptr [ESI + EAX*08h + 058h]
    cameraNative006edd6c_006ef65d:
        MOV EDX,dword ptr [EBP + 0fffffc54h]
    cameraNative006edd6c_006ef663:
        MOV dword ptr [ECX],EDX
    cameraNative006edd6c_006ef665:
        MOV EDX,dword ptr [ESI + EAX*08h + 054h]
    cameraNative006edd6c_006ef669:
        INC EDX
    cameraNative006edd6c_006ef66a:
        MOV ECX,dword ptr [EBP + -078h]
    cameraNative006edd6c_006ef66d:
        MOV dword ptr [ESI + EAX*08h + 054h],EDX
    cameraNative006edd6c_006ef671:
        MOV EDX,dword ptr [EBP + 0fffffdf0h]
    cameraNative006edd6c_006ef677:
        MOV ECX,dword ptr [EDX + ECX*02h]
    cameraNative006edd6c_006ef67a:
        JMP cameraNative006edd6c_006ef719
    cameraNative006edd6c_006ef67f:
        JLE cameraNative006edd6c_006ef69b
    cameraNative006edd6c_006ef681:
        ADD ECX,08h
    cameraNative006edd6c_006ef684:
        MOV EAX,080000001h
    cameraNative006edd6c_006ef689:
        IMUL ECX
    cameraNative006edd6c_006ef68b:
        ADD EDX,ECX
    cameraNative006edd6c_006ef68d:
        SAR EDX,02h
    cameraNative006edd6c_006ef690:
        SAR ECX,01fh
    cameraNative006edd6c_006ef693:
        SUB EDX,ECX
    cameraNative006edd6c_006ef695:
        ADD EDX,EDX
    cameraNative006edd6c_006ef697:
        ADD EDX,EDX
    cameraNative006edd6c_006ef699:
        ADD EDX,EDX
    cameraNative006edd6c_006ef69b:
        MOV EDI,dword ptr [EBP + 0ffffff54h]
    cameraNative006edd6c_006ef6a1:
        MOV ECX,dword ptr [ESI + EDI*08h + 05ch]
    cameraNative006edd6c_006ef6a5:
        ADD EDX,EDX
    cameraNative006edd6c_006ef6a7:
        MOV dword ptr [EBP + 0ffffff5ch],ECX
    cameraNative006edd6c_006ef6ad:
        ADD EDX,EDX
    cameraNative006edd6c_006ef6af:
        MOV EAX,dword ptr [ECX]
    cameraNative006edd6c_006ef6b1:
        PUSH EDX
    cameraNative006edd6c_006ef6b2:
        PUSH dword ptr [ESI + EDI*08h + 058h]
    cameraNative006edd6c_006ef6b6:
        CALL dword ptr [EAX + 020h]
    cameraNative006edd6c_006ef6b9:
        MOV dword ptr [EBP + 0ffffff60h],EAX
    cameraNative006edd6c_006ef6bf:
        MOV ECX,dword ptr [EBP + 0ffffff5ch]
    cameraNative006edd6c_006ef6c5:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ef6c7:
        PUSH EAX
    cameraNative006edd6c_006ef6c8:
        CALL dword ptr [EDX + 08h]
    cameraNative006edd6c_006ef6cb:
        MOV EDX,dword ptr [EBP + 0ffffff60h]
    cameraNative006edd6c_006ef6d1:
        TEST EDX,EDX
    cameraNative006edd6c_006ef6d3:
        JZ cameraNative006edd6c_006ef7af
    cameraNative006edd6c_006ef6d9:
        SHR EAX,02h
    cameraNative006edd6c_006ef6dc:
        MOV EDX,EDI
    cameraNative006edd6c_006ef6de:
        MOV dword ptr [ESI + EDX*08h + 050h],EAX
    cameraNative006edd6c_006ef6e2:
        MOV EAX,dword ptr [EBP + 0ffffff60h]
    cameraNative006edd6c_006ef6e8:
        MOV dword ptr [ESI + EDX*08h + 058h],EAX
    cameraNative006edd6c_006ef6ec:
        MOV EDX,dword ptr [ESI + EDX*08h + 054h]
    cameraNative006edd6c_006ef6f0:
        ADD EDX,EDX
    cameraNative006edd6c_006ef6f2:
        ADD EDX,EDX
    cameraNative006edd6c_006ef6f4:
        MOV EAX,dword ptr [EBP + 0fffffc54h]
    cameraNative006edd6c_006ef6fa:
        ADD EDX,dword ptr [EBP + 0ffffff60h]
    cameraNative006edd6c_006ef700:
        MOV dword ptr [EDX],EAX
    cameraNative006edd6c_006ef702:
        MOV EAX,EDI
    cameraNative006edd6c_006ef704:
        MOV EDX,dword ptr [ESI + EAX*08h + 054h]
    cameraNative006edd6c_006ef708:
        INC EDX
    cameraNative006edd6c_006ef709:
        MOV ECX,dword ptr [EBP + -078h]
    cameraNative006edd6c_006ef70c:
        MOV dword ptr [ESI + EAX*08h + 054h],EDX
    cameraNative006edd6c_006ef710:
        MOV EDX,dword ptr [EBP + 0fffffdf0h]
    cameraNative006edd6c_006ef716:
        MOV ECX,dword ptr [EDX + ECX*02h]
    cameraNative006edd6c_006ef719:
        TEST ECX,ECX
    cameraNative006edd6c_006ef71b:
        JZ cameraNative006edd6c_006ef724
    cameraNative006edd6c_006ef71d:
        PUSH 01h
    cameraNative006edd6c_006ef71f:
        CALL cameraDestroyCollection
    cameraNative006edd6c_006ef724:
        MOV EAX,dword ptr [EBP + -080h]
    cameraNative006edd6c_006ef727:
        INC EAX
    cameraNative006edd6c_006ef728:
        CMP EAX,dword ptr [EBP + 0fffffdech]
    cameraNative006edd6c_006ef72e:
        MOV dword ptr [EBP + -080h],EAX
    cameraNative006edd6c_006ef731:
        JC cameraNative006edd6c_006ef4cc
    cameraNative006edd6c_006ef737:
        LEA EAX,[EBP + 0fffffed8h]
    cameraNative006edd6c_006ef73d:
        MOV dword ptr [EBP + 0fffffc50h],EAX
    cameraNative006edd6c_006ef743:
        MOV dword ptr [EBP + -04h],024h
    cameraNative006edd6c_006ef74a:
        MOV dword ptr [EBP + -04h],01h
    cameraNative006edd6c_006ef751:
        MOV EAX,dword ptr [EBP + 0fffffee0h]
    cameraNative006edd6c_006ef757:
        TEST EAX,EAX
    cameraNative006edd6c_006ef759:
        JZ cameraNative006edd6c_006ef767
    cameraNative006edd6c_006ef75b:
        MOV ECX,dword ptr [EBP + 0fffffee4h]
    cameraNative006edd6c_006ef761:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ef763:
        PUSH EAX
    cameraNative006edd6c_006ef764:
        CALL dword ptr [EDX + 024h]
    cameraNative006edd6c_006ef767:
        MOV dword ptr [EBP + -04h],00h
    cameraNative006edd6c_006ef76e:
        LEA ECX,[EBP + 0fffffde8h]
    cameraNative006edd6c_006ef774:
        CALL cameraDestroyTab
    cameraNative006edd6c_006ef779:
        MOV dword ptr [EBP + -04h],0ffffffffh
    cameraNative006edd6c_006ef780:
        LEA ECX,[EBP + 0fffffdc8h]
    cameraNative006edd6c_006ef786:
        CALL cameraDestroyTab
    cameraNative006edd6c_006ef78b:
        MOV EAX,01h
    cameraNative006edd6c_006ef790:
        MOV EDI,dword ptr [EBP + 0ffffff48h]
    cameraNative006edd6c_006ef796:
        MOV ESI,dword ptr [EBP + 0ffffff4ch]
    cameraNative006edd6c_006ef79c:
        MOV ECX,dword ptr [EBP + -0ch]
    cameraNative006edd6c_006ef79f:
        MOV dword ptr FS:[00h],ECX
    cameraNative006edd6c_006ef7a6:
        MOV ESP,EBP
    cameraNative006edd6c_006ef7a8:
        POP EBP
    cameraNative006edd6c_006ef7a9:
        MOV ESP,EBX
    cameraNative006edd6c_006ef7ab:
        POP EBX
    cameraNative006edd6c_006ef7ac:
        RET 04h
    cameraNative006edd6c_006ef7af:
        MOV EDX,dword ptr [EBP + 0ffffff58h]
    cameraNative006edd6c_006ef7b5:
        LEA ECX,[EDX + 08h]
    cameraNative006edd6c_006ef7b8:
        LEA EAX,[EDX + 04h]
    cameraNative006edd6c_006ef7bb:
        LEA EDI,[EBP + 0fffffc54h]
    cameraNative006edd6c_006ef7c1:
        PUSH 08h
    cameraNative006edd6c_006ef7c3:
        PUSH EDI
    cameraNative006edd6c_006ef7c4:
        PUSH 04h
    cameraNative006edd6c_006ef7c6:
        MOV EDI,dword ptr [EBP + 0ffffff54h]
    cameraNative006edd6c_006ef7cc:
        PUSH 01h
    cameraNative006edd6c_006ef7ce:
        PUSH dword ptr [ESI + EDI*08h + 054h]
    cameraNative006edd6c_006ef7d2:
        PUSH dword ptr [ESI + EDI*08h + 05ch]
    cameraNative006edd6c_006ef7d6:
        PUSH EAX
    cameraNative006edd6c_006ef7d7:
        CALL cameraInsertArray
    cameraNative006edd6c_006ef7dc:
        MOV EAX,dword ptr [EBP + 0fffffdf0h]
    cameraNative006edd6c_006ef7e2:
        MOV EDX,dword ptr [EBP + -078h]
    cameraNative006edd6c_006ef7e5:
        MOV ECX,dword ptr [EAX + EDX*02h]
    cameraNative006edd6c_006ef7e8:
        JMP cameraNative006edd6c_006ef719
    cameraNative006edd6c_006ef7ed:
        MOV dword ptr [EBP + -034h],EDI
    cameraNative006edd6c_006ef7f0:
        MOV EDX,dword ptr [EBP + 0ffffff64h]
    cameraNative006edd6c_006ef7f6:
        LEA ECX,[EDX + 08h]
    cameraNative006edd6c_006ef7f9:
        LEA EAX,[EDX + 04h]
    cameraNative006edd6c_006ef7fc:
        LEA EDI,[EBP + 0fffffe88h]
    cameraNative006edd6c_006ef802:
        PUSH 08h
    cameraNative006edd6c_006ef804:
        PUSH EDI
    cameraNative006edd6c_006ef805:
        MOV EDI,dword ptr [EBP + 0ffffff58h]
    cameraNative006edd6c_006ef80b:
        PUSH 04h
    cameraNative006edd6c_006ef80d:
        PUSH 01h
    cameraNative006edd6c_006ef80f:
        PUSH dword ptr [ESI + EDI*08h + 054h]
    cameraNative006edd6c_006ef813:
        PUSH dword ptr [ESI + EDI*08h + 05ch]
    cameraNative006edd6c_006ef817:
        PUSH EAX
    cameraNative006edd6c_006ef818:
        MOV EDI,dword ptr [EBP + -034h]
    cameraNative006edd6c_006ef81b:
        CALL cameraInsertArray
    cameraNative006edd6c_006ef820:
        JMP cameraNative006edd6c_006ef5fc
    cameraNative006edd6c_006ef825:
        MOV ECX,dword ptr [EBX + 08h]
    cameraNative006edd6c_006ef828:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ef82a:
        LEA EAX,[EBP + 0fffffdc4h]
    cameraNative006edd6c_006ef830:
        PUSH 04h
    cameraNative006edd6c_006ef832:
        PUSH EAX
    cameraNative006edd6c_006ef833:
        CALL dword ptr [EDX + 04h]
    cameraNative006edd6c_006ef836:
        MOV ECX,dword ptr [EBX + 08h]
    cameraNative006edd6c_006ef839:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ef83b:
        LEA EAX,[EBP + 0fffffdbch]
    cameraNative006edd6c_006ef841:
        PUSH 04h
    cameraNative006edd6c_006ef843:
        PUSH EAX
    cameraNative006edd6c_006ef844:
        CALL dword ptr [EDX + 04h]
    cameraNative006edd6c_006ef847:
        MOV ECX,dword ptr [EBX + 08h]
    cameraNative006edd6c_006ef84a:
        MOV ESI,dword ptr [ECX]
    cameraNative006edd6c_006ef84c:
        MOV EAX,dword ptr [EBP + 0ffffff10h]
    cameraNative006edd6c_006ef852:
        MOV EDX,dword ptr [EAX + 010h]
    cameraNative006edd6c_006ef855:
        ADD EDX,038h
    cameraNative006edd6c_006ef858:
        PUSH 04h
    cameraNative006edd6c_006ef85a:
        PUSH EDX
    cameraNative006edd6c_006ef85b:
        CALL dword ptr [ESI + 04h]
    cameraNative006edd6c_006ef85e:
        MOV ECX,dword ptr [EBX + 08h]
    cameraNative006edd6c_006ef861:
        MOV ESI,dword ptr [ECX]
    cameraNative006edd6c_006ef863:
        MOV EAX,dword ptr [EBP + 0ffffff10h]
    cameraNative006edd6c_006ef869:
        MOV EDX,dword ptr [EAX + 010h]
    cameraNative006edd6c_006ef86c:
        ADD EDX,014h
    cameraNative006edd6c_006ef86f:
        PUSH 01h
    cameraNative006edd6c_006ef871:
        PUSH EDX
    cameraNative006edd6c_006ef872:
        CALL dword ptr [ESI + 04h]
    cameraNative006edd6c_006ef875:
        MOV ECX,dword ptr [EBX + 08h]
    cameraNative006edd6c_006ef878:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ef87a:
        LEA EAX,[EBP + 0fffffdc0h]
    cameraNative006edd6c_006ef880:
        PUSH 04h
    cameraNative006edd6c_006ef882:
        PUSH EAX
    cameraNative006edd6c_006ef883:
        CALL dword ptr [EDX + 04h]
    cameraNative006edd6c_006ef886:
        MOV ECX,dword ptr [EBX + 08h]
    cameraNative006edd6c_006ef889:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ef88b:
        LEA EAX,[EBP + 0fffffe94h]
    cameraNative006edd6c_006ef891:
        PUSH 01h
    cameraNative006edd6c_006ef893:
        PUSH EAX
    cameraNative006edd6c_006ef894:
        CALL dword ptr [EDX + 04h]
    cameraNative006edd6c_006ef897:
        MOV ECX,dword ptr [EBX + 08h]
    cameraNative006edd6c_006ef89a:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ef89c:
        MOV EAX,dword ptr [EBP + 0ffffff10h]
    cameraNative006edd6c_006ef8a2:
        ADD EAX,014h
    cameraNative006edd6c_006ef8a5:
        PUSH 01h
    cameraNative006edd6c_006ef8a7:
        PUSH EAX
    cameraNative006edd6c_006ef8a8:
        CALL dword ptr [EDX + 04h]
    cameraNative006edd6c_006ef8ab:
        MOV ESI,dword ptr [EBP + 0ffffff10h]
    cameraNative006edd6c_006ef8b1:
        MOVZX EDI,byte ptr [ESI + 014h]
    cameraNative006edd6c_006ef8b5:
        MOV EAX,dword ptr [EBP + 0ffffff5ch]
    cameraNative006edd6c_006ef8bb:
        OR EAX,EDI
    cameraNative006edd6c_006ef8bd:
        MOV EDX,00h
    cameraNative006edd6c_006ef8c2:
        MOV ECX,dword ptr [EBP + 0fffffee0h]
    cameraNative006edd6c_006ef8c8:
        SETNZ DL
    cameraNative006edd6c_006ef8cb:
        MOV dword ptr [EBP + 0ffffff5ch],EDX
    cameraNative006edd6c_006ef8d1:
        TEST ECX,ECX
    cameraNative006edd6c_006ef8d3:
        JZ cameraNative006edd6c_006eff61
    cameraNative006edd6c_006ef8d9:
        CMP dword ptr [EBP + 0fffffedch],00h
    cameraNative006edd6c_006ef8e0:
        JLE cameraNative006edd6c_006eff61
    cameraNative006edd6c_006ef8e6:
        MOV EDX,dword ptr [stringAllocator]
    cameraNative006edd6c_006ef8ec:
        CALL cameraDuplicateString
    cameraNative006edd6c_006ef8f1:
        MOV EDX,dword ptr [EBP + 0ffffff10h]
    cameraNative006edd6c_006ef8f7:
        MOV ECX,dword ptr [EDX + 010h]
    cameraNative006edd6c_006ef8fa:
        MOV ESI,dword ptr [EBP + 0ffffff64h]
    cameraNative006edd6c_006ef900:
        MOV dword ptr [ECX + 04h],EAX
    cameraNative006edd6c_006ef903:
        MOV EDI,dword ptr [EBP + 0ffffff10h]
    cameraNative006edd6c_006ef909:
        MOV EAX,dword ptr [EDI + 010h]
    cameraNative006edd6c_006ef90c:
        MOV dword ptr [EAX + 034h],ESI
    cameraNative006edd6c_006ef90f:
        MOV EAX,dword ptr [EBP + -044h]
    cameraNative006edd6c_006ef912:
        LEA EDX,[EAX + 020h]
    cameraNative006edd6c_006ef915:
        MOV dword ptr [EBP + -080h],EDX
    cameraNative006edd6c_006ef918:
        MOV EDX,dword ptr [EBP + 0ffffff10h]
    cameraNative006edd6c_006ef91e:
        ADD EDX,010h
    cameraNative006edd6c_006ef921:
        MOV dword ptr [EBP + 0ffffff50h],EDX
    cameraNative006edd6c_006ef927:
        MOV ECX,dword ptr [EAX + 024h]
    cameraNative006edd6c_006ef92a:
        LEA EDX,[ECX + 01h]
    cameraNative006edd6c_006ef92d:
        MOV EAX,dword ptr [EAX + 020h]
    cameraNative006edd6c_006ef930:
        INC ESI
    cameraNative006edd6c_006ef931:
        CMP EDX,EAX
    cameraNative006edd6c_006ef933:
        MOV dword ptr [EBP + 0ffffff64h],ESI
    cameraNative006edd6c_006ef939:
        JG cameraNative006edd6c_006ef965
    cameraNative006edd6c_006ef93b:
        MOV EAX,dword ptr [EBP + 0ffffff50h]
    cameraNative006edd6c_006ef941:
        TEST EAX,EAX
    cameraNative006edd6c_006ef943:
        JZ cameraNative006edd6c_006ef95d
    cameraNative006edd6c_006ef945:
        ADD ECX,ECX
    cameraNative006edd6c_006ef947:
        ADD ECX,ECX
    cameraNative006edd6c_006ef949:
        MOV EAX,dword ptr [EBP + -044h]
    cameraNative006edd6c_006ef94c:
        ADD ECX,dword ptr [EAX + 028h]
    cameraNative006edd6c_006ef94f:
        MOV EDX,dword ptr [EBP + 0ffffff50h]
    cameraNative006edd6c_006ef955:
        MOV ESI,dword ptr [EDX]
    cameraNative006edd6c_006ef957:
        MOV dword ptr [ECX],ESI
    cameraNative006edd6c_006ef959:
        MOV EDX,dword ptr [EAX + 024h]
    cameraNative006edd6c_006ef95c:
        INC EDX
    cameraNative006edd6c_006ef95d:
        MOV EAX,dword ptr [EBP + -044h]
    cameraNative006edd6c_006ef960:
        MOV dword ptr [EAX + 024h],EDX
    cameraNative006edd6c_006ef963:
        JMP cameraNative006edd6c_006ef9e2
    cameraNative006edd6c_006ef965:
        JLE cameraNative006edd6c_006ef981
    cameraNative006edd6c_006ef967:
        ADD ECX,08h
    cameraNative006edd6c_006ef96a:
        MOV EAX,080000001h
    cameraNative006edd6c_006ef96f:
        IMUL ECX
    cameraNative006edd6c_006ef971:
        ADD EDX,ECX
    cameraNative006edd6c_006ef973:
        SAR EDX,02h
    cameraNative006edd6c_006ef976:
        SAR ECX,01fh
    cameraNative006edd6c_006ef979:
        SUB EDX,ECX
    cameraNative006edd6c_006ef97b:
        ADD EDX,EDX
    cameraNative006edd6c_006ef97d:
        ADD EDX,EDX
    cameraNative006edd6c_006ef97f:
        ADD EDX,EDX
    cameraNative006edd6c_006ef981:
        MOV EAX,dword ptr [EBP + -044h]
    cameraNative006edd6c_006ef984:
        MOV ECX,dword ptr [EAX + 02ch]
    cameraNative006edd6c_006ef987:
        ADD EDX,EDX
    cameraNative006edd6c_006ef989:
        MOV dword ptr [EBP + 0ffffff58h],ECX
    cameraNative006edd6c_006ef98f:
        ADD EDX,EDX
    cameraNative006edd6c_006ef991:
        MOV ESI,dword ptr [ECX]
    cameraNative006edd6c_006ef993:
        PUSH EDX
    cameraNative006edd6c_006ef994:
        PUSH dword ptr [EAX + 028h]
    cameraNative006edd6c_006ef997:
        CALL dword ptr [ESI + 020h]
    cameraNative006edd6c_006ef99a:
        MOV ESI,EAX
    cameraNative006edd6c_006ef99c:
        MOV ECX,dword ptr [EBP + 0ffffff58h]
    cameraNative006edd6c_006ef9a2:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ef9a4:
        PUSH ESI
    cameraNative006edd6c_006ef9a5:
        CALL dword ptr [EDX + 08h]
    cameraNative006edd6c_006ef9a8:
        TEST ESI,ESI
    cameraNative006edd6c_006ef9aa:
        JZ cameraNative006edd6c_006eff37
    cameraNative006edd6c_006ef9b0:
        SHR EAX,02h
    cameraNative006edd6c_006ef9b3:
        MOV EDX,dword ptr [EBP + -044h]
    cameraNative006edd6c_006ef9b6:
        MOV ECX,dword ptr [EBP + 0ffffff50h]
    cameraNative006edd6c_006ef9bc:
        MOV dword ptr [EDX + 020h],EAX
    cameraNative006edd6c_006ef9bf:
        MOV EAX,dword ptr [EDX + 024h]
    cameraNative006edd6c_006ef9c2:
        TEST ECX,ECX
    cameraNative006edd6c_006ef9c4:
        MOV dword ptr [EDX + 028h],ESI
    cameraNative006edd6c_006ef9c7:
        JZ cameraNative006edd6c_006ef9db
    cameraNative006edd6c_006ef9c9:
        ADD EAX,EAX
    cameraNative006edd6c_006ef9cb:
        ADD EAX,EAX
    cameraNative006edd6c_006ef9cd:
        ADD EAX,ESI
    cameraNative006edd6c_006ef9cf:
        MOV EDX,ECX
    cameraNative006edd6c_006ef9d1:
        MOV ECX,dword ptr [EDX]
    cameraNative006edd6c_006ef9d3:
        MOV dword ptr [EAX],ECX
    cameraNative006edd6c_006ef9d5:
        MOV EAX,dword ptr [EBP + -044h]
    cameraNative006edd6c_006ef9d8:
        MOV EAX,dword ptr [EAX + 024h]
    cameraNative006edd6c_006ef9db:
        INC EAX
    cameraNative006edd6c_006ef9dc:
        MOV EDX,dword ptr [EBP + -044h]
    cameraNative006edd6c_006ef9df:
        MOV dword ptr [EDX + 024h],EAX
    cameraNative006edd6c_006ef9e2:
        MOV ECX,dword ptr [EBX + 08h]
    cameraNative006edd6c_006ef9e5:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006ef9e7:
        LEA EAX,[EBP + 0fffffe08h]
    cameraNative006edd6c_006ef9ed:
        PUSH 04h
    cameraNative006edd6c_006ef9ef:
        PUSH EAX
    cameraNative006edd6c_006ef9f0:
        CALL dword ptr [EDX + 04h]
    cameraNative006edd6c_006ef9f3:
        CMP dword ptr [EBP + 0fffffe08h],00h
    cameraNative006edd6c_006ef9fa:
        JZ cameraNative006edd6c_006efa2c
    cameraNative006edd6c_006ef9fc:
        MOV EDX,dword ptr [EBP + 0ffffff10h]
    cameraNative006edd6c_006efa02:
        MOV EAX,dword ptr [EBX + 08h]
    cameraNative006edd6c_006efa05:
        MOV ECX,dword ptr [EDX + 010h]
    cameraNative006edd6c_006efa08:
        PUSH EAX
    cameraNative006edd6c_006efa09:
        CALL cameraLoadPoseKeys
    cameraNative006edd6c_006efa0e:
        MOV EAX,dword ptr [EBP + 0ffffff10h]
    cameraNative006edd6c_006efa14:
        MOV EAX,dword ptr [EAX + 010h]
    cameraNative006edd6c_006efa17:
        MOV EDX,dword ptr [EAX + 0ch]
    cameraNative006edd6c_006efa1a:
        CMP EDX,01h
    cameraNative006edd6c_006efa1d:
        JNZ cameraNative006edd6c_006ee35f
    cameraNative006edd6c_006efa23:
        MOV byte ptr [EAX + 014h],00h
    cameraNative006edd6c_006efa27:
        JMP cameraNative006edd6c_006ee35f
    cameraNative006edd6c_006efa2c:
        MOV EAX,dword ptr [EBP + 0ffffff10h]
    cameraNative006edd6c_006efa32:
        MOV EDX,dword ptr [EAX + 010h]
    cameraNative006edd6c_006efa35:
        MOV dword ptr [EDX + 0ch],01h
    cameraNative006edd6c_006efa3c:
        MOV dword ptr [EBP + 0fffffc68h],00h
    cameraNative006edd6c_006efa46:
        PUSH 034h
    cameraNative006edd6c_006efa48:
        CALL cameraAllocateKeys
    cameraNative006edd6c_006efa4d:
        POP ECX
    cameraNative006edd6c_006efa4e:
        MOV dword ptr [EBP + 0fffffc58h],EAX
    cameraNative006edd6c_006efa54:
        MOV dword ptr [EBP + 0fffffc5ch],00h
    cameraNative006edd6c_006efa5e:
        MOV dword ptr [EBP + -04h],0fh
    cameraNative006edd6c_006efa65:
        TEST EAX,EAX
    cameraNative006edd6c_006efa67:
        JZ cameraNative006edd6c_006efa7f
    cameraNative006edd6c_006efa69:
        MOV dword ptr [EBP + 0fffffc5ch],01h
    cameraNative006edd6c_006efa73:
        MOV dword ptr [EBP + 0fffffc68h],00h
    cameraNative006edd6c_006efa7d:
        JMP cameraNative006edd6c_006efa81
    cameraNative006edd6c_006efa7f:
        XOR EAX,EAX
    cameraNative006edd6c_006efa81:
        MOV EDX,dword ptr [EBP + 0ffffff10h]
    cameraNative006edd6c_006efa87:
        MOV ECX,dword ptr [EDX + 010h]
    cameraNative006edd6c_006efa8a:
        MOV dword ptr [ECX + 08h],EAX
    cameraNative006edd6c_006efa8d:
        MOV dword ptr [EBP + -04h],03h
    cameraNative006edd6c_006efa94:
        MOV EDX,dword ptr [EBP + 0ffffff10h]
    cameraNative006edd6c_006efa9a:
        MOV ECX,dword ptr [EDX + 010h]
    cameraNative006edd6c_006efa9d:
        MOV ESI,dword ptr [ECX + 08h]
    cameraNative006edd6c_006efaa0:
        MOV dword ptr [EBP + 0ffffff58h],ESI
    cameraNative006edd6c_006efaa6:
        MOV EDI,dword ptr [EBP + 0fffffe98h]
    cameraNative006edd6c_006efaac:
        MOV EAX,dword ptr [EBP + 0fffffe9ch]
    cameraNative006edd6c_006efab2:
        MOV dword ptr [EBP + 0fffffd3ch],EDI
    cameraNative006edd6c_006efab8:
        FLD dword ptr [EBP + 0fffffe9ch]
    cameraNative006edd6c_006efabe:
        FST dword ptr [EBP + 0ffffff68h]
    cameraNative006edd6c_006efac4:
        MOV dword ptr [EBP + 0fffffd40h],EAX
    cameraNative006edd6c_006efaca:
        MOV EAX,dword ptr [EBP + 0fffffea0h]
    cameraNative006edd6c_006efad0:
        FLD dword ptr [EBP + 0fffffea0h]
    cameraNative006edd6c_006efad6:
        FST dword ptr [EBP + 0ffffff74h]
    cameraNative006edd6c_006efadc:
        MOV dword ptr [EBP + 0fffffd44h],EAX
    cameraNative006edd6c_006efae2:
        MOV EAX,dword ptr [EBP + 0fffffea4h]
    cameraNative006edd6c_006efae8:
        FLD dword ptr [EBP + 0fffffea4h]
    cameraNative006edd6c_006efaee:
        FST dword ptr [EBP + 0ffffff6ch]
    cameraNative006edd6c_006efaf4:
        MOV dword ptr [EBP + 0fffffd48h],EAX
    cameraNative006edd6c_006efafa:
        MOV EAX,dword ptr [EBP + 0fffffea8h]
    cameraNative006edd6c_006efb00:
        FLD dword ptr [EBP + 0fffffea8h]
    cameraNative006edd6c_006efb06:
        FST dword ptr [EBP + -07ch]
    cameraNative006edd6c_006efb09:
        MOV dword ptr [EBP + 0fffffd4ch],EAX
    cameraNative006edd6c_006efb0f:
        MOV EAX,dword ptr [EBP + 0fffffeach]
    cameraNative006edd6c_006efb15:
        FLD dword ptr [EBP + 0fffffeach]
    cameraNative006edd6c_006efb1b:
        FST dword ptr [EBP + 0ffffff70h]
    cameraNative006edd6c_006efb21:
        MOV dword ptr [EBP + 0fffffd50h],EAX
    cameraNative006edd6c_006efb27:
        MOV EAX,dword ptr [EBP + 0fffffeb0h]
    cameraNative006edd6c_006efb2d:
        FLD dword ptr [EBP + 0fffffeb0h]
    cameraNative006edd6c_006efb33:
        FST dword ptr [EBP + 0ffffff78h]
    cameraNative006edd6c_006efb39:
        MOV dword ptr [EBP + 0fffffd54h],EAX
    cameraNative006edd6c_006efb3f:
        MOV EAX,dword ptr [EBP + 0fffffeb4h]
    cameraNative006edd6c_006efb45:
        FLD dword ptr [EBP + 0fffffeb4h]
    cameraNative006edd6c_006efb4b:
        FST dword ptr [EBP + 0ffffff7ch]
    cameraNative006edd6c_006efb51:
        MOV dword ptr [EBP + 0fffffd58h],EAX
    cameraNative006edd6c_006efb57:
        MOV EAX,dword ptr [EBP + 0fffffeb8h]
    cameraNative006edd6c_006efb5d:
        MOV dword ptr [EBP + 0fffffd5ch],EAX
    cameraNative006edd6c_006efb63:
        MOV EAX,dword ptr [EBP + 0fffffebch]
    cameraNative006edd6c_006efb69:
        MOV dword ptr [EBP + 0fffffd60h],EAX
    cameraNative006edd6c_006efb6f:
        MOV EAX,dword ptr [EBP + 0fffffec0h]
    cameraNative006edd6c_006efb75:
        MOV dword ptr [EBP + 0fffffd64h],EAX
    cameraNative006edd6c_006efb7b:
        MOV EAX,dword ptr [EBP + 0fffffec4h]
    cameraNative006edd6c_006efb81:
        MOV dword ptr [EBP + 0fffffd68h],EAX
    cameraNative006edd6c_006efb87:
        FLD dword ptr [EBP + 0fffffe98h]
    cameraNative006edd6c_006efb8d:
        FMULP st(4), st(0)
    cameraNative006edd6c_006efb8f:
        FLD st(6)
    cameraNative006edd6c_006efb91:
        FXCH st(4)
    cameraNative006edd6c_006efb93:
        FMUL dword ptr [EBP + 0fffffeb8h]
    cameraNative006edd6c_006efb99:
        FXCH st(3)
    cameraNative006edd6c_006efb9b:
        FMUL st(0), st(4)
    cameraNative006edd6c_006efb9d:
        FXCH st(2)
    cameraNative006edd6c_006efb9f:
        FMUL st(0), st(4)
    cameraNative006edd6c_006efba1:
        FXCH st(4)
    cameraNative006edd6c_006efba3:
        FADDP st(3),st(0)
    cameraNative006edd6c_006efba5:
        FLD st(4)
    cameraNative006edd6c_006efba7:
        FMUL st(0), st(1)
    cameraNative006edd6c_006efba9:
        FMUL st(0), st(6)
    cameraNative006edd6c_006efbab:
        FADDP st(3),st(0)
    cameraNative006edd6c_006efbad:
        FXCH st(5)
    cameraNative006edd6c_006efbaf:
        FMUL dword ptr [EBP + 0fffffea8h]
    cameraNative006edd6c_006efbb5:
        FMULP st(3), st(0)
    cameraNative006edd6c_006efbb7:
        FXCH st(2)
    cameraNative006edd6c_006efbb9:
        FSUBP st(1), st(0)
    cameraNative006edd6c_006efbbb:
        FXCH st(2)
    cameraNative006edd6c_006efbbd:
        FMULP st(4), st(0)
    cameraNative006edd6c_006efbbf:
        FLD dword ptr [EBP + 0fffffeb8h]
    cameraNative006edd6c_006efbc5:
        FMUL st(0), st(4)
    cameraNative006edd6c_006efbc7:
        FXCH st(4)
    cameraNative006edd6c_006efbc9:
        FSUBP st(2),st(0)
    cameraNative006edd6c_006efbcb:
        FMULP st(2), st(0)
    cameraNative006edd6c_006efbcd:
        FLD dword ptr [EBP + 0fffffe98h]
    cameraNative006edd6c_006efbd3:
        FMUL st(0), st(2)
    cameraNative006edd6c_006efbd5:
        FXCH st(2)
    cameraNative006edd6c_006efbd7:
        FSUBP st(1), st(0)
    cameraNative006edd6c_006efbd9:
        FLD dword ptr [cameraConstant00904af0]
    cameraNative006edd6c_006efbdf:
        FXCH
    cameraNative006edd6c_006efbe1:
        FCOMP
    cameraNative006edd6c_006efbe3:
        FNSTSW AX
    cameraNative006edd6c_006efbe5:
        SAHF
    cameraNative006edd6c_006efbe6:
        JNC cameraNative006edd6c_006efc4c
    cameraNative006edd6c_006efbe8:
        FSTP st(2)
    cameraNative006edd6c_006efbea:
        FLD dword ptr [EBP + 0fffffd58h]
    cameraNative006edd6c_006efbf0:
        FCHS
    cameraNative006edd6c_006efbf2:
        FLD dword ptr [EBP + 0fffffd5ch]
    cameraNative006edd6c_006efbf8:
        FCHS
    cameraNative006edd6c_006efbfa:
        FLD dword ptr [EBP + 0ffffff78h]
    cameraNative006edd6c_006efc00:
        FCHS
    cameraNative006edd6c_006efc02:
        FST dword ptr [EBP + 0ffffff78h]
    cameraNative006edd6c_006efc08:
        FXCH st(2)
    cameraNative006edd6c_006efc0a:
        FST dword ptr [EBP + 0ffffff7ch]
    cameraNative006edd6c_006efc10:
        FXCH st(2)
    cameraNative006edd6c_006efc12:
        FSTP dword ptr [EBP + 0fffffc28h]
    cameraNative006edd6c_006efc18:
        FXCH
    cameraNative006edd6c_006efc1a:
        FSTP dword ptr [EBP + 0fffffc2ch]
    cameraNative006edd6c_006efc20:
        FST dword ptr [EBP + 0fffffc30h]
    cameraNative006edd6c_006efc26:
        MOV EAX,dword ptr [EBP + 0fffffc28h]
    cameraNative006edd6c_006efc2c:
        MOV EDX,dword ptr [EBP + 0fffffc2ch]
    cameraNative006edd6c_006efc32:
        MOV dword ptr [EBP + 0fffffd54h],EAX
    cameraNative006edd6c_006efc38:
        MOV ECX,dword ptr [EBP + 0fffffc30h]
    cameraNative006edd6c_006efc3e:
        MOV dword ptr [EBP + 0fffffd58h],EDX
    cameraNative006edd6c_006efc44:
        MOV dword ptr [EBP + 0fffffd5ch],ECX
    cameraNative006edd6c_006efc4a:
        FXCH st(2)
    cameraNative006edd6c_006efc4c:
        FLD st(1)
    cameraNative006edd6c_006efc4e:
        FADD dword ptr [cameraConstant00904af4]
    cameraNative006edd6c_006efc54:
        FLD dword ptr [EBP + -07ch]
    cameraNative006edd6c_006efc57:
        FSUBR st(0),st(1)
    cameraNative006edd6c_006efc59:
        FSUB st(0),st(4)
    cameraNative006edd6c_006efc5b:
        FCOM st(2)
    cameraNative006edd6c_006efc5d:
        FNSTSW AX
    cameraNative006edd6c_006efc5f:
        SAHF
    cameraNative006edd6c_006efc60:
        JNC cameraNative006edd6c_006efc6c
    cameraNative006edd6c_006efc62:
        FSTP st(0)
    cameraNative006edd6c_006efc64:
        FLD dword ptr [cameraConstant00904af0]
    cameraNative006edd6c_006efc6a:
        JMP cameraNative006edd6c_006efc74
    cameraNative006edd6c_006efc6c:
        FSQRT
    cameraNative006edd6c_006efc6e:
        FMUL dword ptr [cameraConstant00904af8]
    cameraNative006edd6c_006efc74:
        FST dword ptr [EBP + 0fffffe58h]
    cameraNative006edd6c_006efc7a:
        FCHS
    cameraNative006edd6c_006efc7c:
        FSTP dword ptr [EBP + 0fffffe5ch]
    cameraNative006edd6c_006efc82:
        FXCH st(2)
    cameraNative006edd6c_006efc84:
        FSUBR dword ptr [cameraConstant00904af4]
    cameraNative006edd6c_006efc8a:
        FLD dword ptr [EBP + -07ch]
    cameraNative006edd6c_006efc8d:
        FADD st(0),st(1)
    cameraNative006edd6c_006efc8f:
        FSUB st(0),st(4)
    cameraNative006edd6c_006efc91:
        FCOM st(2)
    cameraNative006edd6c_006efc93:
        FNSTSW AX
    cameraNative006edd6c_006efc95:
        SAHF
    cameraNative006edd6c_006efc96:
        JNC cameraNative006edd6c_006efca2
    cameraNative006edd6c_006efc98:
        FSTP st(0)
    cameraNative006edd6c_006efc9a:
        FLD dword ptr [cameraConstant00904af0]
    cameraNative006edd6c_006efca0:
        JMP cameraNative006edd6c_006efcaa
    cameraNative006edd6c_006efca2:
        FSQRT
    cameraNative006edd6c_006efca4:
        FMUL dword ptr [cameraConstant00904af8]
    cameraNative006edd6c_006efcaa:
        FST dword ptr [EBP + 0fffffe50h]
    cameraNative006edd6c_006efcb0:
        FCHS
    cameraNative006edd6c_006efcb2:
        FSTP dword ptr [EBP + 0fffffe54h]
    cameraNative006edd6c_006efcb8:
        FSUB dword ptr [EBP + -07ch]
    cameraNative006edd6c_006efcbb:
        FADD st(0),st(3)
    cameraNative006edd6c_006efcbd:
        FCOM
    cameraNative006edd6c_006efcbf:
        FNSTSW AX
    cameraNative006edd6c_006efcc1:
        SAHF
    cameraNative006edd6c_006efcc2:
        JNC cameraNative006edd6c_006efcce
    cameraNative006edd6c_006efcc4:
        FSTP st(0)
    cameraNative006edd6c_006efcc6:
        FLD dword ptr [cameraConstant00904af0]
    cameraNative006edd6c_006efccc:
        JMP cameraNative006edd6c_006efcd6
    cameraNative006edd6c_006efcce:
        FSQRT
    cameraNative006edd6c_006efcd0:
        FMUL dword ptr [cameraConstant00904af8]
    cameraNative006edd6c_006efcd6:
        FST dword ptr [EBP + 0fffffe48h]
    cameraNative006edd6c_006efcdc:
        FCHS
    cameraNative006edd6c_006efcde:
        FSTP dword ptr [EBP + 0fffffe4ch]
    cameraNative006edd6c_006efce4:
        FXCH
    cameraNative006edd6c_006efce6:
        FADD dword ptr [EBP + -07ch]
    cameraNative006edd6c_006efce9:
        FADDP st(2),st(0)
    cameraNative006edd6c_006efceb:
        FCOMP
    cameraNative006edd6c_006efced:
        FNSTSW AX
    cameraNative006edd6c_006efcef:
        SAHF
    cameraNative006edd6c_006efcf0:
        JBE cameraNative006edd6c_006efcfc
    cameraNative006edd6c_006efcf2:
        FSTP st(0)
    cameraNative006edd6c_006efcf4:
        FLD dword ptr [cameraConstant00904af0]
    cameraNative006edd6c_006efcfa:
        JMP cameraNative006edd6c_006efd04
    cameraNative006edd6c_006efcfc:
        FSQRT
    cameraNative006edd6c_006efcfe:
        FMUL dword ptr [cameraConstant00904af8]
    cameraNative006edd6c_006efd04:
        FST dword ptr [EBP + 0fffffe40h]
    cameraNative006edd6c_006efd0a:
        FCHS
    cameraNative006edd6c_006efd0c:
        XOR EDI,EDI
    cameraNative006edd6c_006efd0e:
        FSTP dword ptr [EBP + 0fffffe44h]
    cameraNative006edd6c_006efd14:
        FLD dword ptr [cameraConstant00904afc]
    cameraNative006edd6c_006efd1a:
        FSTP dword ptr [EBP + -050h]
    cameraNative006edd6c_006efd1d:
        XOR ESI,ESI
    cameraNative006edd6c_006efd1f:
        FLD dword ptr [EBP + EDI*04h + 0fffffe58h]
    cameraNative006edd6c_006efd26:
        FSTP dword ptr [EBP + -04ch]
    cameraNative006edd6c_006efd29:
        XOR ECX,ECX
    cameraNative006edd6c_006efd2b:
        FLD dword ptr [EBP + ESI*04h + 0fffffe50h]
    cameraNative006edd6c_006efd32:
        FST dword ptr [EBP + -048h]
    cameraNative006edd6c_006efd35:
        FLD dword ptr [EBP + -04ch]
    cameraNative006edd6c_006efd38:
        FLD st(0)
    cameraNative006edd6c_006efd3a:
        FMUL st(0), st(2)
    cameraNative006edd6c_006efd3c:
        FXCH st(2)
    cameraNative006edd6c_006efd3e:
        FMULP st(1), st(0)
    cameraNative006edd6c_006efd40:
        FLD dword ptr [cameraConstant00904b00]
    cameraNative006edd6c_006efd46:
        FMUL st(0), st(2)
    cameraNative006edd6c_006efd48:
        FMULP st(1), st(0)
    cameraNative006edd6c_006efd4a:
        FXCH
    cameraNative006edd6c_006efd4c:
        FSUB dword ptr [EBP + 0ffffff6ch]
    cameraNative006edd6c_006efd52:
        FSTP dword ptr [EBP + -064h]
    cameraNative006edd6c_006efd55:
        FSUB dword ptr [EBP + 0ffffff68h]
    cameraNative006edd6c_006efd5b:
        FSTP dword ptr [EBP + -07ch]
    cameraNative006edd6c_006efd5e:
        XOR EDX,EDX
    cameraNative006edd6c_006efd60:
        FLD dword ptr [EBP + ECX*04h + 0fffffe48h]
    cameraNative006edd6c_006efd67:
        FLD dword ptr [EBP + -04ch]
    cameraNative006edd6c_006efd6a:
        FLD st(0)
    cameraNative006edd6c_006efd6c:
        FMUL st(0), st(2)
    cameraNative006edd6c_006efd6e:
        FLD dword ptr [cameraConstant00904b00]
    cameraNative006edd6c_006efd74:
        FMUL st(0), st(1)
    cameraNative006edd6c_006efd76:
        FXCH
    cameraNative006edd6c_006efd78:
        FSUB dword ptr [EBP + 0ffffff78h]
    cameraNative006edd6c_006efd7e:
        FXCH st(2)
    cameraNative006edd6c_006efd80:
        FMUL st(0), st(3)
    cameraNative006edd6c_006efd82:
        FMUL st(0), st(1)
    cameraNative006edd6c_006efd84:
        FXCH st(2)
    cameraNative006edd6c_006efd86:
        FSTP dword ptr [EBP + -054h]
    cameraNative006edd6c_006efd89:
        FLD dword ptr [EBP + -048h]
    cameraNative006edd6c_006efd8c:
        FLD st(0)
    cameraNative006edd6c_006efd8e:
        FMUL st(0), st(4)
    cameraNative006edd6c_006efd90:
        FMUL st(0), st(2)
    cameraNative006edd6c_006efd92:
        FSUB dword ptr [EBP + 0ffffff7ch]
    cameraNative006edd6c_006efd98:
        FXCH
    cameraNative006edd6c_006efd9a:
        FMUL st(0), st(4)
    cameraNative006edd6c_006efd9c:
        FXCH
    cameraNative006edd6c_006efd9e:
        FSTP dword ptr [EBP + -058h]
    cameraNative006edd6c_006efda1:
        FMULP st(1), st(0)
    cameraNative006edd6c_006efda3:
        FXCH
    cameraNative006edd6c_006efda5:
        FSUB dword ptr [EBP + 0ffffff74h]
    cameraNative006edd6c_006efdab:
        FSTP dword ptr [EBP + -060h]
    cameraNative006edd6c_006efdae:
        FSUB dword ptr [EBP + 0ffffff70h]
    cameraNative006edd6c_006efdb4:
        FSTP dword ptr [EBP + -05ch]
    cameraNative006edd6c_006efdb7:
        FST dword ptr [EBP + -030h]
    cameraNative006edd6c_006efdba:
        FLD dword ptr [EBP + EDX*04h + 0fffffe40h]
    cameraNative006edd6c_006efdc1:
        FMUL st(0), st(1)
    cameraNative006edd6c_006efdc3:
        FLD dword ptr [cameraConstant00904b04]
    cameraNative006edd6c_006efdc9:
        FLD st(0)
    cameraNative006edd6c_006efdcb:
        FMUL st(0), st(3)
    cameraNative006edd6c_006efdcd:
        FADD dword ptr [EBP + -064h]
    cameraNative006edd6c_006efdd0:
        FMUL st(0), st(0)
    cameraNative006edd6c_006efdd2:
        FLD dword ptr [EBP + -048h]
    cameraNative006edd6c_006efdd5:
        FMUL st(0), st(3)
    cameraNative006edd6c_006efdd7:
        FLD dword ptr [cameraConstant00904b00]
    cameraNative006edd6c_006efddd:
        FLD st(0)
    cameraNative006edd6c_006efddf:
        FMUL st(0), st(2)
    cameraNative006edd6c_006efde1:
        FADD dword ptr [EBP + -054h]
    cameraNative006edd6c_006efde4:
        FMUL st(0), st(0)
    cameraNative006edd6c_006efde6:
        FXCH
    cameraNative006edd6c_006efde8:
        FMUL st(0), st(6)
    cameraNative006edd6c_006efdea:
        FXCH st(6)
    cameraNative006edd6c_006efdec:
        FADD dword ptr [EBP + -07ch]
    cameraNative006edd6c_006efdef:
        FMUL st(0), st(0)
    cameraNative006edd6c_006efdf1:
        FXCH st(2)
    cameraNative006edd6c_006efdf3:
        FMUL st(0), st(4)
    cameraNative006edd6c_006efdf5:
        FLD dword ptr [EBP + -04ch]
    cameraNative006edd6c_006efdf8:
        FMULP st(6), st(0)
    cameraNative006edd6c_006efdfa:
        FXCH st(4)
    cameraNative006edd6c_006efdfc:
        FMUL st(0), st(5)
    cameraNative006edd6c_006efdfe:
        FXCH st(6)
    cameraNative006edd6c_006efe00:
        FMULP st(5), st(0)
    cameraNative006edd6c_006efe02:
        FADDP st(2),st(0)
    cameraNative006edd6c_006efe04:
        FXCH st(4)
    cameraNative006edd6c_006efe06:
        FADD dword ptr [EBP + -058h]
    cameraNative006edd6c_006efe09:
        FMUL st(0), st(0)
    cameraNative006edd6c_006efe0b:
        FXCH st(4)
    cameraNative006edd6c_006efe0d:
        FADDP st(1), st(0)
    cameraNative006edd6c_006efe0f:
        FXCH
    cameraNative006edd6c_006efe11:
        FADD dword ptr [EBP + -060h]
    cameraNative006edd6c_006efe14:
        FMUL st(0), st(0)
    cameraNative006edd6c_006efe16:
        FXCH st(3)
    cameraNative006edd6c_006efe18:
        FADDP st(1), st(0)
    cameraNative006edd6c_006efe1a:
        FXCH
    cameraNative006edd6c_006efe1c:
        FADD dword ptr [EBP + -05ch]
    cameraNative006edd6c_006efe1f:
        FMUL st(0), st(0)
    cameraNative006edd6c_006efe21:
        FXCH st(2)
    cameraNative006edd6c_006efe23:
        FADDP st(1), st(0)
    cameraNative006edd6c_006efe25:
        FADDP st(1), st(0)
    cameraNative006edd6c_006efe27:
        FCOM dword ptr [EBP + -050h]
    cameraNative006edd6c_006efe2a:
        FNSTSW AX
    cameraNative006edd6c_006efe2c:
        SAHF
    cameraNative006edd6c_006efe2d:
        FLD dword ptr [EBP + -030h]
    cameraNative006edd6c_006efe30:
        FLD dword ptr [EBP + EDX*04h + 0fffffe40h]
    cameraNative006edd6c_006efe37:
        JNC cameraNative006edd6c_006efe5a
    cameraNative006edd6c_006efe39:
        FXCH st(2)
    cameraNative006edd6c_006efe3b:
        FSTP dword ptr [EBP + -050h]
    cameraNative006edd6c_006efe3e:
        FLD dword ptr [EBP + -04ch]
    cameraNative006edd6c_006efe41:
        FSTP dword ptr [EBP + -06ch]
    cameraNative006edd6c_006efe44:
        FLD dword ptr [EBP + -048h]
    cameraNative006edd6c_006efe47:
        FST dword ptr [EBP + -070h]
    cameraNative006edd6c_006efe4a:
        FXCH
    cameraNative006edd6c_006efe4c:
        FST dword ptr [EBP + -068h]
    cameraNative006edd6c_006efe4f:
        FXCH st(2)
    cameraNative006edd6c_006efe51:
        FST dword ptr [EBP + -074h]
    cameraNative006edd6c_006efe54:
        FXCH
    cameraNative006edd6c_006efe56:
        FXCH st(2)
    cameraNative006edd6c_006efe58:
        FXCH
    cameraNative006edd6c_006efe5a:
        FSTP st(0)
    cameraNative006edd6c_006efe5c:
        FSTP st(1)
    cameraNative006edd6c_006efe5e:
        INC EDX
    cameraNative006edd6c_006efe5f:
        CMP EDX,02h
    cameraNative006edd6c_006efe62:
        JL cameraNative006edd6c_006efdb7
    cameraNative006edd6c_006efe68:
        FSTP st(0)
    cameraNative006edd6c_006efe6a:
        INC ECX
    cameraNative006edd6c_006efe6b:
        CMP ECX,02h
    cameraNative006edd6c_006efe6e:
        JL cameraNative006edd6c_006efd5e
    cameraNative006edd6c_006efe74:
        INC ESI
    cameraNative006edd6c_006efe75:
        CMP ESI,02h
    cameraNative006edd6c_006efe78:
        JL cameraNative006edd6c_006efd29
    cameraNative006edd6c_006efe7e:
        INC EDI
    cameraNative006edd6c_006efe7f:
        CMP EDI,02h
    cameraNative006edd6c_006efe82:
        JL cameraNative006edd6c_006efd1d
    cameraNative006edd6c_006efe88:
        MOV EAX,dword ptr [EBP + 0ffffff58h]
    cameraNative006edd6c_006efe8e:
        PUSH EDI
    cameraNative006edd6c_006efe8f:
        FLD dword ptr [EBP + -06ch]
    cameraNative006edd6c_006efe92:
        FSTP dword ptr [EAX]
    cameraNative006edd6c_006efe94:
        FLD dword ptr [EBP + -070h]
    cameraNative006edd6c_006efe97:
        FSTP dword ptr [EAX + 04h]
    cameraNative006edd6c_006efe9a:
        FLD dword ptr [EBP + -068h]
    cameraNative006edd6c_006efe9d:
        FSTP dword ptr [EAX + 08h]
    cameraNative006edd6c_006efea0:
        FLD dword ptr [EBP + -074h]
    cameraNative006edd6c_006efea3:
        FSTP dword ptr [EAX + 0ch]
    cameraNative006edd6c_006efea6:
        MOV EDX,dword ptr [EBP + 0fffffebch]
    cameraNative006edd6c_006efeac:
        MOV ECX,dword ptr [EBP + 0fffffec0h]
    cameraNative006edd6c_006efeb2:
        MOV ESI,dword ptr [EBP + 0fffffec4h]
    cameraNative006edd6c_006efeb8:
        MOV dword ptr [EAX + 010h],EDX
    cameraNative006edd6c_006efebb:
        MOV dword ptr [EAX + 014h],ECX
    cameraNative006edd6c_006efebe:
        MOV dword ptr [EAX + 018h],ESI
    cameraNative006edd6c_006efec1:
        MOV EDI,dword ptr [EBP + 0fffffebch]
    cameraNative006edd6c_006efec7:
        MOV EDX,dword ptr [EBP + 0fffffec0h]
    cameraNative006edd6c_006efecd:
        MOV ECX,dword ptr [EBP + 0fffffec4h]
    cameraNative006edd6c_006efed3:
        MOV dword ptr [EAX + 01ch],EDI
    cameraNative006edd6c_006efed6:
        MOV dword ptr [EAX + 020h],EDX
    cameraNative006edd6c_006efed9:
        MOV EDX,03f800000h
    cameraNative006edd6c_006efede:
        MOV dword ptr [EAX + 024h],ECX
    cameraNative006edd6c_006efee1:
        MOV dword ptr [EAX + 028h],EDX
    cameraNative006edd6c_006efee4:
        FLD dword ptr [EBP + 0fffffdc4h]
    cameraNative006edd6c_006efeea:
        FMUL dword ptr [cameraConstant00904af8]
    cameraNative006edd6c_006efef0:
        FSTP dword ptr [ESP]
    cameraNative006edd6c_006efef3:
        CALL cameraTanFloat
    cameraNative006edd6c_006efef8:
        POP ECX
    cameraNative006edd6c_006efef9:
        MOV EAX,dword ptr [EBP + 0ffffff58h]
    cameraNative006edd6c_006efeff:
        FDIVR dword ptr [cameraConstant00904af4]
    cameraNative006edd6c_006eff05:
        FSTP dword ptr [EAX + 02ch]
    cameraNative006edd6c_006eff08:
        MOV EDX,dword ptr [EBP + 0fffffdc0h]
    cameraNative006edd6c_006eff0e:
        CMP EDX,02h
    cameraNative006edd6c_006eff11:
        JZ cameraNative006edd6c_006eff23
    cameraNative006edd6c_006eff13:
        XOR EAX,EAX
    cameraNative006edd6c_006eff15:
        MOV EDX,dword ptr [EBP + 0ffffff58h]
    cameraNative006edd6c_006eff1b:
        MOV dword ptr [EDX + 030h],EAX
    cameraNative006edd6c_006eff1e:
        JMP cameraNative006edd6c_006efa0e
    cameraNative006edd6c_006eff23:
        MOV EAX,dword ptr [EBP + 0fffffdbch]
    cameraNative006edd6c_006eff29:
        MOV EDX,dword ptr [EBP + 0ffffff58h]
    cameraNative006edd6c_006eff2f:
        MOV dword ptr [EDX + 030h],EAX
    cameraNative006edd6c_006eff32:
        JMP cameraNative006edd6c_006efa0e
    cameraNative006edd6c_006eff37:
        MOV ESI,dword ptr [EBP + -044h]
    cameraNative006edd6c_006eff3a:
        LEA ECX,[ESI + 028h]
    cameraNative006edd6c_006eff3d:
        LEA EDI,[ESI + 024h]
    cameraNative006edd6c_006eff40:
        PUSH 08h
    cameraNative006edd6c_006eff42:
        MOV EAX,dword ptr [EBP + 0ffffff50h]
    cameraNative006edd6c_006eff48:
        PUSH EAX
    cameraNative006edd6c_006eff49:
        MOV EDX,dword ptr [EBP + -080h]
    cameraNative006edd6c_006eff4c:
        PUSH 04h
    cameraNative006edd6c_006eff4e:
        PUSH 01h
    cameraNative006edd6c_006eff50:
        PUSH dword ptr [ESI + 024h]
    cameraNative006edd6c_006eff53:
        PUSH dword ptr [ESI + 02ch]
    cameraNative006edd6c_006eff56:
        PUSH EDI
    cameraNative006edd6c_006eff57:
        CALL cameraInsertArray
    cameraNative006edd6c_006eff5c:
        JMP cameraNative006edd6c_006ef9e2
    cameraNative006edd6c_006eff61:
        MOV ECX,offset cameraEmptyText
    cameraNative006edd6c_006eff66:
        JMP cameraNative006edd6c_006ef8e6
    cameraNative006edd6c_006eff6b:
        LEA ESI,[EBP + 0fffffdech]
    cameraNative006edd6c_006eff71:
        LEA EAX,[EBP + 0ffffff10h]
    cameraNative006edd6c_006eff77:
        LEA ECX,[EBP + 0fffffdf0h]
    cameraNative006edd6c_006eff7d:
        PUSH 08h
    cameraNative006edd6c_006eff7f:
        LEA EDX,[EBP + 0fffffde8h]
    cameraNative006edd6c_006eff85:
        PUSH EAX
    cameraNative006edd6c_006eff86:
        PUSH 04h
    cameraNative006edd6c_006eff88:
        PUSH 01h
    cameraNative006edd6c_006eff8a:
        PUSH dword ptr [EBP + 0fffffdech]
    cameraNative006edd6c_006eff90:
        PUSH dword ptr [EBP + 0fffffdf4h]
    cameraNative006edd6c_006eff96:
        PUSH ESI
    cameraNative006edd6c_006eff97:
        CALL cameraInsertArray
    cameraNative006edd6c_006eff9c:
        JMP cameraNative006edd6c_006ee621
    cameraNative006edd6c_006effa1:
        MOV dword ptr [EBP + 0fffffc70h],00h
    cameraNative006edd6c_006effab:
        LEA EAX,[EBP + 0fffffed8h]
    cameraNative006edd6c_006effb1:
        MOV dword ptr [EBP + 0fffffc48h],EAX
    cameraNative006edd6c_006effb7:
        MOV dword ptr [EBP + -04h],0ch
    cameraNative006edd6c_006effbe:
        MOV dword ptr [EBP + -04h],03h
    cameraNative006edd6c_006effc5:
        MOV EAX,dword ptr [EBP + 0fffffee0h]
    cameraNative006edd6c_006effcb:
        TEST EAX,EAX
    cameraNative006edd6c_006effcd:
        JZ cameraNative006edd6c_006effdb
    cameraNative006edd6c_006effcf:
        MOV ECX,dword ptr [EBP + 0fffffee4h]
    cameraNative006edd6c_006effd5:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006effd7:
        PUSH EAX
    cameraNative006edd6c_006effd8:
        CALL dword ptr [EDX + 024h]
    cameraNative006edd6c_006effdb:
        MOV dword ptr [EBP + 0fffffc74h],00h
    cameraNative006edd6c_006effe5:
        LEA ECX,[EBP + 0fffffde8h]
    cameraNative006edd6c_006effeb:
        CALL cameraDestroyTab
    cameraNative006edd6c_006efff0:
        MOV dword ptr [EBP + 0fffffc78h],00h
    cameraNative006edd6c_006efffa:
        LEA ECX,[EBP + 0fffffdc8h]
    cameraNative006edd6c_006f0000:
        CALL cameraDestroyTab
    cameraNative006edd6c_006f0005:
        XOR EAX,EAX
    cameraNative006edd6c_006f0007:
        MOV EDI,dword ptr [EBP + 0ffffff48h]
    cameraNative006edd6c_006f000d:
        MOV ESI,dword ptr [EBP + 0ffffff4ch]
    cameraNative006edd6c_006f0013:
        MOV ECX,dword ptr [EBP + -0ch]
    cameraNative006edd6c_006f0016:
        MOV dword ptr FS:[00h],ECX
    cameraNative006edd6c_006f001d:
        MOV ESP,EBP
    cameraNative006edd6c_006f001f:
        POP EBP
    cameraNative006edd6c_006f0020:
        MOV ESP,EBX
    cameraNative006edd6c_006f0022:
        POP EBX
    cameraNative006edd6c_006f0023:
        RET 04h
    cameraNative006edd6c_006f0026:
        MOV EDX,offset cameraEmptyText
    cameraNative006edd6c_006f002b:
        JMP cameraNative006edd6c_006ee461
    cameraNative006edd6c_006f0030:
        MOV ESI,offset cameraEmptyText
    cameraNative006edd6c_006f0035:
        JMP cameraNative006edd6c_006ee43c
    cameraNative006edd6c_006f003a:
        MOV ESI,dword ptr [EBP + 0fffffee0h]
    cameraNative006edd6c_006f0040:
        MOV EAX,dword ptr [EBP + 0fffffe18h]
    cameraNative006edd6c_006f0046:
        JMP cameraNative006edd6c_006ee427
    cameraNative006edd6c_006f004b:
        MOV EAX,dword ptr [EBP + -044h]
    cameraNative006edd6c_006f004e:
        MOV EDX,dword ptr [EAX + 04h]
    cameraNative006edd6c_006f0051:
        DEC EDX
    cameraNative006edd6c_006f0052:
        MOV ECX,dword ptr [EBP + 0fffffdd0h]
    cameraNative006edd6c_006f0058:
        MOV ESI,dword ptr [EBP + 0ffffff54h]
    cameraNative006edd6c_006f005e:
        LEA EDI,[EBP + 0fffffc7ch]
    cameraNative006edd6c_006f0064:
        MOV dword ptr [ECX + ESI*04h],EDX
    cameraNative006edd6c_006f0067:
        MOV dword ptr [EBP + 0fffffe78h],EDI
    cameraNative006edd6c_006f006d:
        MOV dword ptr [EBP + -04h],017h
    cameraNative006edd6c_006f0074:
        MOV dword ptr [EBP + -04h],018h
    cameraNative006edd6c_006f007b:
        MOV dword ptr [EBP + -04h],017h
    cameraNative006edd6c_006f0082:
        MOV EAX,dword ptr [EBP + 0fffffcd4h]
    cameraNative006edd6c_006f0088:
        TEST EAX,EAX
    cameraNative006edd6c_006f008a:
        JZ cameraNative006edd6c_006f0098
    cameraNative006edd6c_006f008c:
        MOV ECX,dword ptr [EBP + 0fffffcd8h]
    cameraNative006edd6c_006f0092:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006f0094:
        PUSH EAX
    cameraNative006edd6c_006f0095:
        CALL dword ptr [EDX + 024h]
    cameraNative006edd6c_006f0098:
        LEA EAX,[EBP + 0fffffc7ch]
    cameraNative006edd6c_006f009e:
        MOV dword ptr [EBP + 0fffffe28h],EAX
    cameraNative006edd6c_006f00a4:
        MOV dword ptr [EBP + -04h],019h
    cameraNative006edd6c_006f00ab:
        MOV dword ptr [EBP + -04h],03h
    cameraNative006edd6c_006f00b2:
        MOV EAX,dword ptr [EBP + 0fffffc84h]
    cameraNative006edd6c_006f00b8:
        TEST EAX,EAX
    cameraNative006edd6c_006f00ba:
        JZ cameraNative006edd6c_006ee35f
    cameraNative006edd6c_006f00c0:
        MOV ECX,dword ptr [EBP + 0fffffc88h]
    cameraNative006edd6c_006f00c6:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006f00c8:
        PUSH EAX
    cameraNative006edd6c_006f00c9:
        CALL dword ptr [EDX + 024h]
    cameraNative006edd6c_006f00cc:
        JMP cameraNative006edd6c_006ee35f
    cameraNative006edd6c_006f00d1:
        MOV EDX,dword ptr [EBP + -044h]
    cameraNative006edd6c_006f00d4:
        LEA ECX,[EDX + 08h]
    cameraNative006edd6c_006f00d7:
        LEA ESI,[EDX + 04h]
    cameraNative006edd6c_006f00da:
        PUSH 08h
    cameraNative006edd6c_006f00dc:
        MOV EAX,dword ptr [EBP + -03ch]
    cameraNative006edd6c_006f00df:
        PUSH EAX
    cameraNative006edd6c_006f00e0:
        PUSH 060h
    cameraNative006edd6c_006f00e2:
        PUSH 01h
    cameraNative006edd6c_006f00e4:
        PUSH dword ptr [EDX + 04h]
    cameraNative006edd6c_006f00e7:
        PUSH dword ptr [EDX + 0ch]
    cameraNative006edd6c_006f00ea:
        PUSH ESI
    cameraNative006edd6c_006f00eb:
        CALL cameraInsertArray
    cameraNative006edd6c_006f00f0:
        MOV dword ptr [EBP + 0ffffff58h],EAX
    cameraNative006edd6c_006f00f6:
        TEST EAX,EAX
    cameraNative006edd6c_006f00f8:
        JL cameraNative006edd6c_006f004b
    cameraNative006edd6c_006f00fe:
        JMP cameraNative006edd6c_006ee953
    cameraNative006edd6c_006f0103:
        CALL cameraRequiredStrings
    cameraNative006edd6c_006f0108:
        MOV dword ptr [EBP + -080h],EAX
    cameraNative006edd6c_006f010b:
        CMP EAX,dword ptr [EBP + 0fffffc88h]
    cameraNative006edd6c_006f0111:
        JZ cameraNative006edd6c_006ee823
    cameraNative006edd6c_006f0117:
        CMP dword ptr [EBP + 0fffffc84h],00h
    cameraNative006edd6c_006f011e:
        JZ cameraNative006edd6c_006f0191
    cameraNative006edd6c_006f0120:
        MOV ECX,EAX
    cameraNative006edd6c_006f0122:
        MOV EAX,dword ptr [ECX]
    cameraNative006edd6c_006f0124:
        PUSH dword ptr [EBP + 0fffffc80h]
    cameraNative006edd6c_006f012a:
        CALL dword ptr [EAX + 010h]
    cameraNative006edd6c_006f012d:
        MOV ESI,EAX
    cameraNative006edd6c_006f012f:
        MOV ECX,dword ptr [EBP + -080h]
    cameraNative006edd6c_006f0132:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006f0134:
        PUSH ESI
    cameraNative006edd6c_006f0135:
        CALL dword ptr [EDX + 08h]
    cameraNative006edd6c_006f0138:
        MOV dword ptr [EBP + 0ffffff58h],EAX
    cameraNative006edd6c_006f013e:
        TEST ESI,ESI
    cameraNative006edd6c_006f0140:
        JZ cameraNative006edd6c_006ee823
    cameraNative006edd6c_006f0146:
        PUSH dword ptr [EBP + 0fffffc80h]
    cameraNative006edd6c_006f014c:
        PUSH dword ptr [EBP + 0fffffc84h]
    cameraNative006edd6c_006f0152:
        PUSH ESI
    cameraNative006edd6c_006f0153:
        CALL cameraCopyMemory
    cameraNative006edd6c_006f0158:
        ADD ESP,0ch
    cameraNative006edd6c_006f015b:
        MOV EDX,dword ptr [EBP + 0fffffc84h]
    cameraNative006edd6c_006f0161:
        TEST EDX,EDX
    cameraNative006edd6c_006f0163:
        JZ cameraNative006edd6c_006f0171
    cameraNative006edd6c_006f0165:
        MOV ECX,dword ptr [EBP + 0fffffc88h]
    cameraNative006edd6c_006f016b:
        MOV EDI,dword ptr [ECX]
    cameraNative006edd6c_006f016d:
        PUSH EDX
    cameraNative006edd6c_006f016e:
        CALL dword ptr [EDI + 024h]
    cameraNative006edd6c_006f0171:
        MOV EDX,dword ptr [EBP + -080h]
    cameraNative006edd6c_006f0174:
        MOV EAX,dword ptr [EBP + 0ffffff58h]
    cameraNative006edd6c_006f017a:
        MOV dword ptr [EBP + 0fffffc88h],EDX
    cameraNative006edd6c_006f0180:
        MOV dword ptr [EBP + 0fffffc84h],ESI
    cameraNative006edd6c_006f0186:
        MOV dword ptr [EBP + 0fffffc7ch],EAX
    cameraNative006edd6c_006f018c:
        JMP cameraNative006edd6c_006ee823
    cameraNative006edd6c_006f0191:
        MOV dword ptr [EBP + 0fffffc88h],EAX
    cameraNative006edd6c_006f0197:
        JMP cameraNative006edd6c_006ee823
    cameraNative006edd6c_006f019c:
        MOV dword ptr [EBP + 0fffffc70h],00h
    cameraNative006edd6c_006f01a6:
        LEA EAX,[EBP + 0fffffed8h]
    cameraNative006edd6c_006f01ac:
        MOV dword ptr [EBP + 0fffffc40h],EAX
    cameraNative006edd6c_006f01b2:
        MOV dword ptr [EBP + -04h],010h
    cameraNative006edd6c_006f01b9:
        MOV dword ptr [EBP + -04h],03h
    cameraNative006edd6c_006f01c0:
        MOV EAX,dword ptr [EBP + 0fffffee0h]
    cameraNative006edd6c_006f01c6:
        TEST EAX,EAX
    cameraNative006edd6c_006f01c8:
        JZ cameraNative006edd6c_006f01d6
    cameraNative006edd6c_006f01ca:
        MOV ECX,dword ptr [EBP + 0fffffee4h]
    cameraNative006edd6c_006f01d0:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006f01d2:
        PUSH EAX
    cameraNative006edd6c_006f01d3:
        CALL dword ptr [EDX + 024h]
    cameraNative006edd6c_006f01d6:
        MOV dword ptr [EBP + 0fffffc74h],00h
    cameraNative006edd6c_006f01e0:
        LEA ECX,[EBP + 0fffffde8h]
    cameraNative006edd6c_006f01e6:
        CALL cameraDestroyTab
    cameraNative006edd6c_006f01eb:
        MOV dword ptr [EBP + 0fffffc78h],00h
    cameraNative006edd6c_006f01f5:
        LEA ECX,[EBP + 0fffffdc8h]
    cameraNative006edd6c_006f01fb:
        CALL cameraDestroyTab
    cameraNative006edd6c_006f0200:
        XOR EAX,EAX
    cameraNative006edd6c_006f0202:
        MOV EDI,dword ptr [EBP + 0ffffff48h]
    cameraNative006edd6c_006f0208:
        MOV ESI,dword ptr [EBP + 0ffffff4ch]
    cameraNative006edd6c_006f020e:
        MOV ECX,dword ptr [EBP + -0ch]
    cameraNative006edd6c_006f0211:
        MOV dword ptr FS:[00h],ECX
    cameraNative006edd6c_006f0218:
        MOV ESP,EBP
    cameraNative006edd6c_006f021a:
        POP EBP
    cameraNative006edd6c_006f021b:
        MOV ESP,EBX
    cameraNative006edd6c_006f021d:
        POP EBX
    cameraNative006edd6c_006f021e:
        RET 04h
    cameraNative006edd6c_006f0221:
        MOV EDX,offset cameraEmptyText
    cameraNative006edd6c_006f0226:
        JMP cameraNative006edd6c_006ee7a1
    cameraNative006edd6c_006f022b:
        MOV ESI,offset cameraEmptyText
    cameraNative006edd6c_006f0230:
        JMP cameraNative006edd6c_006ee77c
    cameraNative006edd6c_006f0235:
        MOV ESI,dword ptr [EBP + 0fffffee0h]
    cameraNative006edd6c_006f023b:
        MOV EAX,dword ptr [EBP + 0fffffe2ch]
    cameraNative006edd6c_006f0241:
        JMP cameraNative006edd6c_006ee767
    cameraNative006edd6c_006f0246:
        MOV EDX,dword ptr [EBP + -044h]
    cameraNative006edd6c_006f0249:
        LEA ECX,[EDX + 08h]
    cameraNative006edd6c_006f024c:
        LEA ESI,[EDX + 04h]
    cameraNative006edd6c_006f024f:
        PUSH 08h
    cameraNative006edd6c_006f0251:
        MOV EAX,dword ptr [EBP + -03ch]
    cameraNative006edd6c_006f0254:
        PUSH EAX
    cameraNative006edd6c_006f0255:
        PUSH 060h
    cameraNative006edd6c_006f0257:
        PUSH 01h
    cameraNative006edd6c_006f0259:
        PUSH dword ptr [EDX + 04h]
    cameraNative006edd6c_006f025c:
        PUSH dword ptr [EDX + 0ch]
    cameraNative006edd6c_006f025f:
        PUSH ESI
    cameraNative006edd6c_006f0260:
        CALL cameraInsertArray
    cameraNative006edd6c_006f0265:
        MOV dword ptr [EBP + 0ffffff58h],EAX
    cameraNative006edd6c_006f026b:
        TEST EAX,EAX
    cameraNative006edd6c_006f026d:
        JL cameraNative006edd6c_006ef230
    cameraNative006edd6c_006f0273:
        JMP cameraNative006edd6c_006ef03e
    cameraNative006edd6c_006f0278:
        CALL cameraRequiredStrings
    cameraNative006edd6c_006f027d:
        MOV dword ptr [EBP + -080h],EAX
    cameraNative006edd6c_006f0280:
        CMP EAX,dword ptr [EBP + 0fffffce8h]
    cameraNative006edd6c_006f0286:
        JZ cameraNative006edd6c_006eecb0
    cameraNative006edd6c_006f028c:
        CMP dword ptr [EBP + 0fffffce4h],00h
    cameraNative006edd6c_006f0293:
        JZ cameraNative006edd6c_006f0306
    cameraNative006edd6c_006f0295:
        MOV ECX,EAX
    cameraNative006edd6c_006f0297:
        MOV EAX,dword ptr [ECX]
    cameraNative006edd6c_006f0299:
        PUSH dword ptr [EBP + 0fffffce0h]
    cameraNative006edd6c_006f029f:
        CALL dword ptr [EAX + 010h]
    cameraNative006edd6c_006f02a2:
        MOV ESI,EAX
    cameraNative006edd6c_006f02a4:
        MOV ECX,dword ptr [EBP + -080h]
    cameraNative006edd6c_006f02a7:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006f02a9:
        PUSH ESI
    cameraNative006edd6c_006f02aa:
        CALL dword ptr [EDX + 08h]
    cameraNative006edd6c_006f02ad:
        MOV dword ptr [EBP + 0ffffff58h],EAX
    cameraNative006edd6c_006f02b3:
        TEST ESI,ESI
    cameraNative006edd6c_006f02b5:
        JZ cameraNative006edd6c_006eecb0
    cameraNative006edd6c_006f02bb:
        PUSH dword ptr [EBP + 0fffffce0h]
    cameraNative006edd6c_006f02c1:
        PUSH dword ptr [EBP + 0fffffce4h]
    cameraNative006edd6c_006f02c7:
        PUSH ESI
    cameraNative006edd6c_006f02c8:
        CALL cameraCopyMemory
    cameraNative006edd6c_006f02cd:
        ADD ESP,0ch
    cameraNative006edd6c_006f02d0:
        MOV EDX,dword ptr [EBP + 0fffffce4h]
    cameraNative006edd6c_006f02d6:
        TEST EDX,EDX
    cameraNative006edd6c_006f02d8:
        JZ cameraNative006edd6c_006f02e6
    cameraNative006edd6c_006f02da:
        MOV ECX,dword ptr [EBP + 0fffffce8h]
    cameraNative006edd6c_006f02e0:
        MOV EDI,dword ptr [ECX]
    cameraNative006edd6c_006f02e2:
        PUSH EDX
    cameraNative006edd6c_006f02e3:
        CALL dword ptr [EDI + 024h]
    cameraNative006edd6c_006f02e6:
        MOV EDX,dword ptr [EBP + -080h]
    cameraNative006edd6c_006f02e9:
        MOV EAX,dword ptr [EBP + 0ffffff58h]
    cameraNative006edd6c_006f02ef:
        MOV dword ptr [EBP + 0fffffce8h],EDX
    cameraNative006edd6c_006f02f5:
        MOV dword ptr [EBP + 0fffffce4h],ESI
    cameraNative006edd6c_006f02fb:
        MOV dword ptr [EBP + 0fffffcdch],EAX
    cameraNative006edd6c_006f0301:
        JMP cameraNative006edd6c_006eecb0
    cameraNative006edd6c_006f0306:
        MOV dword ptr [EBP + 0fffffce8h],EAX
    cameraNative006edd6c_006f030c:
        JMP cameraNative006edd6c_006eecb0
    cameraNative006edd6c_006f0311:
        MOV dword ptr [EBP + 0fffffc70h],00h
    cameraNative006edd6c_006f031b:
        LEA EAX,[EBP + 0fffffed8h]
    cameraNative006edd6c_006f0321:
        MOV dword ptr [EBP + 0fffffc38h],EAX
    cameraNative006edd6c_006f0327:
        MOV dword ptr [EBP + -04h],01ah
    cameraNative006edd6c_006f032e:
        MOV dword ptr [EBP + -04h],03h
    cameraNative006edd6c_006f0335:
        MOV EAX,dword ptr [EBP + 0fffffee0h]
    cameraNative006edd6c_006f033b:
        TEST EAX,EAX
    cameraNative006edd6c_006f033d:
        JZ cameraNative006edd6c_006f034b
    cameraNative006edd6c_006f033f:
        MOV ECX,dword ptr [EBP + 0fffffee4h]
    cameraNative006edd6c_006f0345:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006f0347:
        PUSH EAX
    cameraNative006edd6c_006f0348:
        CALL dword ptr [EDX + 024h]
    cameraNative006edd6c_006f034b:
        MOV dword ptr [EBP + 0fffffc74h],00h
    cameraNative006edd6c_006f0355:
        LEA ECX,[EBP + 0fffffde8h]
    cameraNative006edd6c_006f035b:
        CALL cameraDestroyTab
    cameraNative006edd6c_006f0360:
        MOV dword ptr [EBP + 0fffffc78h],00h
    cameraNative006edd6c_006f036a:
        LEA ECX,[EBP + 0fffffdc8h]
    cameraNative006edd6c_006f0370:
        CALL cameraDestroyTab
    cameraNative006edd6c_006f0375:
        XOR EAX,EAX
    cameraNative006edd6c_006f0377:
        MOV EDI,dword ptr [EBP + 0ffffff48h]
    cameraNative006edd6c_006f037d:
        MOV ESI,dword ptr [EBP + 0ffffff4ch]
    cameraNative006edd6c_006f0383:
        MOV ECX,dword ptr [EBP + -0ch]
    cameraNative006edd6c_006f0386:
        MOV dword ptr FS:[00h],ECX
    cameraNative006edd6c_006f038d:
        MOV ESP,EBP
    cameraNative006edd6c_006f038f:
        POP EBP
    cameraNative006edd6c_006f0390:
        MOV ESP,EBX
    cameraNative006edd6c_006f0392:
        POP EBX
    cameraNative006edd6c_006f0393:
        RET 04h
    cameraNative006edd6c_006f0396:
        MOV EDX,offset cameraEmptyText
    cameraNative006edd6c_006f039b:
        JMP cameraNative006edd6c_006eec2e
    cameraNative006edd6c_006f03a0:
        MOV ESI,offset cameraEmptyText
    cameraNative006edd6c_006f03a5:
        JMP cameraNative006edd6c_006eec09
    cameraNative006edd6c_006f03aa:
        MOV ESI,dword ptr [EBP + 0fffffee0h]
    cameraNative006edd6c_006f03b0:
        MOV EAX,dword ptr [EBP + 0fffffe64h]
    cameraNative006edd6c_006f03b6:
        JMP cameraNative006edd6c_006eebf4
    cameraNative006edd6c_006f03bb:
        CALL cameraRequiredStrings
    cameraNative006edd6c_006f03c0:
        MOV dword ptr [EBP + 0ffffff54h],EAX
    cameraNative006edd6c_006f03c6:
        CMP EAX,dword ptr [EBP + 0fffffee4h]
    cameraNative006edd6c_006f03cc:
        JZ cameraNative006edd6c_006edf00
    cameraNative006edd6c_006f03d2:
        CMP dword ptr [EBP + 0fffffee0h],00h
    cameraNative006edd6c_006f03d9:
        JZ cameraNative006edd6c_006f0452
    cameraNative006edd6c_006f03db:
        MOV ECX,EAX
    cameraNative006edd6c_006f03dd:
        MOV EAX,dword ptr [ECX]
    cameraNative006edd6c_006f03df:
        PUSH dword ptr [EBP + 0fffffedch]
    cameraNative006edd6c_006f03e5:
        CALL dword ptr [EAX + 010h]
    cameraNative006edd6c_006f03e8:
        MOV ESI,EAX
    cameraNative006edd6c_006f03ea:
        MOV ECX,dword ptr [EBP + 0ffffff54h]
    cameraNative006edd6c_006f03f0:
        MOV EDX,dword ptr [ECX]
    cameraNative006edd6c_006f03f2:
        PUSH ESI
    cameraNative006edd6c_006f03f3:
        CALL dword ptr [EDX + 08h]
    cameraNative006edd6c_006f03f6:
        MOV dword ptr [EBP + 0ffffff50h],EAX
    cameraNative006edd6c_006f03fc:
        TEST ESI,ESI
    cameraNative006edd6c_006f03fe:
        JZ cameraNative006edd6c_006edf00
    cameraNative006edd6c_006f0404:
        PUSH dword ptr [EBP + 0fffffedch]
    cameraNative006edd6c_006f040a:
        PUSH dword ptr [EBP + 0fffffee0h]
    cameraNative006edd6c_006f0410:
        PUSH ESI
    cameraNative006edd6c_006f0411:
        CALL cameraCopyMemory
    cameraNative006edd6c_006f0416:
        ADD ESP,0ch
    cameraNative006edd6c_006f0419:
        MOV EDX,dword ptr [EBP + 0fffffee0h]
    cameraNative006edd6c_006f041f:
        TEST EDX,EDX
    cameraNative006edd6c_006f0421:
        JZ cameraNative006edd6c_006f042f
    cameraNative006edd6c_006f0423:
        MOV ECX,dword ptr [EBP + 0fffffee4h]
    cameraNative006edd6c_006f0429:
        MOV EDI,dword ptr [ECX]
    cameraNative006edd6c_006f042b:
        PUSH EDX
    cameraNative006edd6c_006f042c:
        CALL dword ptr [EDI + 024h]
    cameraNative006edd6c_006f042f:
        MOV EDX,dword ptr [EBP + 0ffffff54h]
    cameraNative006edd6c_006f0435:
        MOV EAX,dword ptr [EBP + 0ffffff50h]
    cameraNative006edd6c_006f043b:
        MOV dword ptr [EBP + 0fffffee4h],EDX
    cameraNative006edd6c_006f0441:
        MOV dword ptr [EBP + 0fffffee0h],ESI
    cameraNative006edd6c_006f0447:
        MOV dword ptr [EBP + 0fffffed8h],EAX
    cameraNative006edd6c_006f044d:
        JMP cameraNative006edd6c_006edf00
    cameraNative006edd6c_006f0452:
        MOV dword ptr [EBP + 0fffffee4h],EAX
    cameraNative006edd6c_006f0458:
        JMP cameraNative006edd6c_006edf00
    }
}
__declspec(naked) void cameraNative006e7430() { //006e7430
    __asm {
    cameraNative006e7430_006e7430:
        PUSH EDI
    cameraNative006e7430_006e7431:
        PUSH ESI
    cameraNative006e7430_006e7432:
        PUSH EBP
    cameraNative006e7430_006e7433:
        PUSH EBX
    cameraNative006e7430_006e7434:
        SUB ESP,0130h
    cameraNative006e7430_006e743a:
        MOV ESI,ECX
    cameraNative006e7430_006e743c:
        MOV EDI,dword ptr [ESP + 014ch]
    cameraNative006e7430_006e7443:
        MOV EBP,dword ptr [ESP + 0150h]
    cameraNative006e7430_006e744a:
        MOV EBX,dword ptr [ESP + 0154h]
    cameraNative006e7430_006e7451:
        MOV ECX,dword ptr [ESI + 014h]
    cameraNative006e7430_006e7454:
        MOV EAX,dword ptr [ECX]
    cameraNative006e7430_006e7456:
        PUSH dword ptr [ESP + 0144h]
    cameraNative006e7430_006e745d:
        CALL dword ptr [EAX + 018h]
    cameraNative006e7430_006e7460:
        MOV ECX,dword ptr [ESI + 014h]
    cameraNative006e7430_006e7463:
        MOV EAX,dword ptr [ECX]
    cameraNative006e7430_006e7465:
        LEA EDX,[ESP + 0a4h]
    cameraNative006e7430_006e746c:
        PUSH EDX
    cameraNative006e7430_006e746d:
        LEA EDX,[ESP + 078h]
    cameraNative006e7430_006e7471:
        PUSH EDX
    cameraNative006e7430_006e7472:
        CALL dword ptr [EAX + 01ch]
    cameraNative006e7430_006e7475:
        MOV EDX,dword ptr [ESP + 0c8h]
    cameraNative006e7430_006e747c:
        MOV EAX,dword ptr [ESP + 0cch]
    cameraNative006e7430_006e7483:
        MOV ECX,dword ptr [ESP + 0d0h]
    cameraNative006e7430_006e748a:
        MOV dword ptr [EDI],EDX
    cameraNative006e7430_006e748c:
        MOV dword ptr [EDI + 04h],EAX
    cameraNative006e7430_006e748f:
        MOV dword ptr [EDI + 08h],ECX
    cameraNative006e7430_006e7492:
        MOV EDI,dword ptr [ESP + 0a4h]
    cameraNative006e7430_006e7499:
        MOV EAX,dword ptr [ESP + 0a8h]
    cameraNative006e7430_006e74a0:
        MOV dword ptr [ESP + 0e0h],EDI
    cameraNative006e7430_006e74a7:
        FLD dword ptr [ESP + 0a8h]
    cameraNative006e7430_006e74ae:
        FST dword ptr [ESP + 04h]
    cameraNative006e7430_006e74b2:
        FLD st(0)
    cameraNative006e7430_006e74b4:
        MOV dword ptr [ESP + 0e4h],EAX
    cameraNative006e7430_006e74bb:
        MOV EAX,dword ptr [ESP + 0ach]
    cameraNative006e7430_006e74c2:
        FLD dword ptr [ESP + 0ach]
    cameraNative006e7430_006e74c9:
        FST dword ptr [ESP + 0ch]
    cameraNative006e7430_006e74cd:
        MOV dword ptr [ESP + 0e8h],EAX
    cameraNative006e7430_006e74d4:
        MOV EAX,dword ptr [ESP + 0b0h]
    cameraNative006e7430_006e74db:
        FLD dword ptr [ESP + 0b0h]
    cameraNative006e7430_006e74e2:
        FMUL st(0), st(3)
    cameraNative006e7430_006e74e4:
        FST dword ptr [ESP + 08h]
    cameraNative006e7430_006e74e8:
        MOV dword ptr [ESP + 0ech],EAX
    cameraNative006e7430_006e74ef:
        MOV EAX,dword ptr [ESP + 0b4h]
    cameraNative006e7430_006e74f6:
        MOV dword ptr [ESP + 0f0h],EAX
    cameraNative006e7430_006e74fd:
        MOV EAX,dword ptr [ESP + 0b8h]
    cameraNative006e7430_006e7504:
        FLD dword ptr [ESP + 0b8h]
    cameraNative006e7430_006e750b:
        FST dword ptr [ESP]
    cameraNative006e7430_006e750e:
        FMUL st(0), st(3)
    cameraNative006e7430_006e7510:
        MOV dword ptr [ESP + 0f4h],EAX
    cameraNative006e7430_006e7517:
        MOV EAX,dword ptr [ESP + 0bch]
    cameraNative006e7430_006e751e:
        FLD dword ptr [ESP + 0bch]
    cameraNative006e7430_006e7525:
        FMUL st(0), st(4)
    cameraNative006e7430_006e7527:
        FST dword ptr [ESP + 010h]
    cameraNative006e7430_006e752b:
        MOV dword ptr [ESP + 0f8h],EAX
    cameraNative006e7430_006e7532:
        MOV EAX,dword ptr [ESP + 0c0h]
    cameraNative006e7430_006e7539:
        FLD dword ptr [ESP + 0c0h]
    cameraNative006e7430_006e7540:
        FST dword ptr [ESP + 014h]
    cameraNative006e7430_006e7544:
        FMUL st(0), st(2)
    cameraNative006e7430_006e7546:
        MOV dword ptr [ESP + 0fch],EAX
    cameraNative006e7430_006e754d:
        MOV EAX,dword ptr [ESP + 0c4h]
    cameraNative006e7430_006e7554:
        MOV dword ptr [ESP + 0100h],EAX
    cameraNative006e7430_006e755b:
        MOV EAX,dword ptr [ESP + 0c8h]
    cameraNative006e7430_006e7562:
        MOV dword ptr [ESP + 0104h],EAX
    cameraNative006e7430_006e7569:
        MOV EAX,dword ptr [ESP + 0cch]
    cameraNative006e7430_006e7570:
        MOV dword ptr [ESP + 0108h],EAX
    cameraNative006e7430_006e7577:
        MOV EAX,dword ptr [ESP + 0d0h]
    cameraNative006e7430_006e757e:
        MOV dword ptr [ESP + 010ch],EAX
    cameraNative006e7430_006e7585:
        FLD dword ptr [ESP + 0a4h]
    cameraNative006e7430_006e758c:
        FMUL dword ptr [ESP + 0b4h]
    cameraNative006e7430_006e7593:
        FMUL dword ptr [ESP + 0c4h]
    cameraNative006e7430_006e759a:
        FADDP st(6),st(0)
    cameraNative006e7430_006e759c:
        FMULP st(3), st(0)
    cameraNative006e7430_006e759e:
        FXCH st(2)
    cameraNative006e7430_006e75a0:
        FMUL st(0), st(3)
    cameraNative006e7430_006e75a2:
        FADDP st(4),st(0)
    cameraNative006e7430_006e75a4:
        FLD dword ptr [ESP + 0b4h]
    cameraNative006e7430_006e75ab:
        FMUL st(0), st(3)
    cameraNative006e7430_006e75ad:
        FXCH st(2)
    cameraNative006e7430_006e75af:
        FMULP st(3), st(0)
    cameraNative006e7430_006e75b1:
        FXCH st(2)
    cameraNative006e7430_006e75b3:
        FSUBP st(3),st(0)
    cameraNative006e7430_006e75b5:
        FLD dword ptr [ESP + 0c4h]
    cameraNative006e7430_006e75bc:
        FMUL st(0), st(4)
    cameraNative006e7430_006e75be:
        FXCH st(4)
    cameraNative006e7430_006e75c0:
        FSUBP st(3),st(0)
    cameraNative006e7430_006e75c2:
        FLD dword ptr [ESP + 0a4h]
    cameraNative006e7430_006e75c9:
        FMUL st(0), st(2)
    cameraNative006e7430_006e75cb:
        FXCH st(2)
    cameraNative006e7430_006e75cd:
        FSUBP st(3),st(0)
    cameraNative006e7430_006e75cf:
        FLD dword ptr [cameraConstant009049f0]
    cameraNative006e7430_006e75d5:
        FXCH st(3)
    cameraNative006e7430_006e75d7:
        FCOMP st(3)
    cameraNative006e7430_006e75d9:
        FNSTSW AX
    cameraNative006e7430_006e75db:
        SAHF
    cameraNative006e7430_006e75dc:
        FXCH st(2)
    cameraNative006e7430_006e75de:
        FSTP dword ptr [ESP + 018h]
    cameraNative006e7430_006e75e2:
        JNC cameraNative006e7430_006e763f
    cameraNative006e7430_006e75e4:
        FSTP st(2)
    cameraNative006e7430_006e75e6:
        FLD dword ptr [ESP + 0fch]
    cameraNative006e7430_006e75ed:
        FCHS
    cameraNative006e7430_006e75ef:
        FLD dword ptr [ESP + 0100h]
    cameraNative006e7430_006e75f6:
        FCHS
    cameraNative006e7430_006e75f8:
        FLD dword ptr [ESP + 010h]
    cameraNative006e7430_006e75fc:
        FCHS
    cameraNative006e7430_006e75fe:
        FST dword ptr [ESP + 010h]
    cameraNative006e7430_006e7602:
        FXCH st(2)
    cameraNative006e7430_006e7604:
        FST dword ptr [ESP + 014h]
    cameraNative006e7430_006e7608:
        FXCH st(2)
    cameraNative006e7430_006e760a:
        FSTP dword ptr [ESP + 0d4h]
    cameraNative006e7430_006e7611:
        FXCH
    cameraNative006e7430_006e7613:
        FSTP dword ptr [ESP + 0d8h]
    cameraNative006e7430_006e761a:
        FST dword ptr [ESP + 0dch]
    cameraNative006e7430_006e7621:
        MOV EAX,dword ptr [ESP + 0d4h]
    cameraNative006e7430_006e7628:
        MOV EDX,dword ptr [ESP + 0d8h]
    cameraNative006e7430_006e762f:
        MOV dword ptr [ESP + 0f8h],EAX
    cameraNative006e7430_006e7636:
        MOV dword ptr [ESP + 0fch],EDX
    cameraNative006e7430_006e763d:
        FXCH st(2)
    cameraNative006e7430_006e763f:
        FLD dword ptr [cameraConstant009049f4]
    cameraNative006e7430_006e7645:
        FLD st(1)
    cameraNative006e7430_006e7647:
        FADD st(0),st(1)
    cameraNative006e7430_006e7649:
        FLD st(3)
    cameraNative006e7430_006e764b:
        FSUBR st(0),st(1)
    cameraNative006e7430_006e764d:
        FSUB st(0),st(5)
    cameraNative006e7430_006e764f:
        FCOM dword ptr [ESP + 018h]
    cameraNative006e7430_006e7653:
        FNSTSW AX
    cameraNative006e7430_006e7655:
        SAHF
    cameraNative006e7430_006e7656:
        JNC cameraNative006e7430_006e7662
    cameraNative006e7430_006e7658:
        FSTP st(0)
    cameraNative006e7430_006e765a:
        FLD dword ptr [cameraConstant009049f0]
    cameraNative006e7430_006e7660:
        JMP cameraNative006e7430_006e766a
    cameraNative006e7430_006e7662:
        FSQRT
    cameraNative006e7430_006e7664:
        FMUL dword ptr [cameraConstant009049f8]
    cameraNative006e7430_006e766a:
        FST dword ptr [ESP + 0128h]
    cameraNative006e7430_006e7671:
        FCHS
    cameraNative006e7430_006e7673:
        FXCH st(2)
    cameraNative006e7430_006e7675:
        FSUBRP st(3),st(0)
    cameraNative006e7430_006e7677:
        FXCH
    cameraNative006e7430_006e7679:
        FSTP dword ptr [ESP + 012ch]
    cameraNative006e7430_006e7680:
        FLD st(2)
    cameraNative006e7430_006e7682:
        FADD st(0),st(2)
    cameraNative006e7430_006e7684:
        FSUB st(0),st(4)
    cameraNative006e7430_006e7686:
        FCOM dword ptr [ESP + 018h]
    cameraNative006e7430_006e768a:
        FNSTSW AX
    cameraNative006e7430_006e768c:
        SAHF
    cameraNative006e7430_006e768d:
        JNC cameraNative006e7430_006e7699
    cameraNative006e7430_006e768f:
        FSTP st(0)
    cameraNative006e7430_006e7691:
        FLD dword ptr [cameraConstant009049f0]
    cameraNative006e7430_006e7697:
        JMP cameraNative006e7430_006e76a1
    cameraNative006e7430_006e7699:
        FSQRT
    cameraNative006e7430_006e769b:
        FMUL dword ptr [cameraConstant009049f8]
    cameraNative006e7430_006e76a1:
        FST dword ptr [ESP + 0120h]
    cameraNative006e7430_006e76a8:
        FCHS
    cameraNative006e7430_006e76aa:
        FXCH st(2)
    cameraNative006e7430_006e76ac:
        FSUB st(0),st(3)
    cameraNative006e7430_006e76ae:
        FXCH st(2)
    cameraNative006e7430_006e76b0:
        FSTP dword ptr [ESP + 0124h]
    cameraNative006e7430_006e76b7:
        FXCH
    cameraNative006e7430_006e76b9:
        FADD st(0),st(3)
    cameraNative006e7430_006e76bb:
        FCOM dword ptr [ESP + 018h]
    cameraNative006e7430_006e76bf:
        FNSTSW AX
    cameraNative006e7430_006e76c1:
        SAHF
    cameraNative006e7430_006e76c2:
        JNC cameraNative006e7430_006e76ce
    cameraNative006e7430_006e76c4:
        FSTP st(0)
    cameraNative006e7430_006e76c6:
        FLD dword ptr [cameraConstant009049f0]
    cameraNative006e7430_006e76cc:
        JMP cameraNative006e7430_006e76d6
    cameraNative006e7430_006e76ce:
        FSQRT
    cameraNative006e7430_006e76d0:
        FMUL dword ptr [cameraConstant009049f8]
    cameraNative006e7430_006e76d6:
        FST dword ptr [ESP + 0118h]
    cameraNative006e7430_006e76dd:
        FCHS
    cameraNative006e7430_006e76df:
        FXCH st(2)
    cameraNative006e7430_006e76e1:
        FADDP st(1), st(0)
    cameraNative006e7430_006e76e3:
        FXCH
    cameraNative006e7430_006e76e5:
        FSTP dword ptr [ESP + 011ch]
    cameraNative006e7430_006e76ec:
        FADDP st(1), st(0)
    cameraNative006e7430_006e76ee:
        FCOM dword ptr [ESP + 018h]
    cameraNative006e7430_006e76f2:
        FNSTSW AX
    cameraNative006e7430_006e76f4:
        SAHF
    cameraNative006e7430_006e76f5:
        JNC cameraNative006e7430_006e76fb
    cameraNative006e7430_006e76f7:
        FSTP st(0)
    cameraNative006e7430_006e76f9:
        JMP cameraNative006e7430_006e7707
    cameraNative006e7430_006e76fb:
        FSQRT
    cameraNative006e7430_006e76fd:
        FMUL dword ptr [cameraConstant009049f8]
    cameraNative006e7430_006e7703:
        FSTP dword ptr [ESP + 018h]
    cameraNative006e7430_006e7707:
        FLD dword ptr [ESP + 018h]
    cameraNative006e7430_006e770b:
        XOR EDX,EDX
    cameraNative006e7430_006e770d:
        FLDZ
    cameraNative006e7430_006e770f:
        FXCH
    cameraNative006e7430_006e7711:
        FST dword ptr [ESP + 0110h]
    cameraNative006e7430_006e7718:
        FCHS
    cameraNative006e7430_006e771a:
        FST dword ptr [ESP + 0114h]
    cameraNative006e7430_006e7721:
        FLDZ
    cameraNative006e7430_006e7723:
        FLDZ
    cameraNative006e7430_006e7725:
        FLD dword ptr [cameraConstant009049fc]
    cameraNative006e7430_006e772b:
        FLDZ
    cameraNative006e7430_006e772d:
        FLD dword ptr [cameraConstant00904a00]
    cameraNative006e7430_006e7733:
        FLD dword ptr [cameraConstant00904a04]
    cameraNative006e7430_006e7739:
        FXCH st(7)
    cameraNative006e7430_006e773b:
        FSTP dword ptr [ESP + 02ch]
    cameraNative006e7430_006e773f:
        FXCH st(4)
    cameraNative006e7430_006e7741:
        FSTP dword ptr [ESP + 028h]
    cameraNative006e7430_006e7745:
        FXCH st(2)
    cameraNative006e7430_006e7747:
        FSTP dword ptr [ESP + 024h]
    cameraNative006e7430_006e774b:
        FXCH
    cameraNative006e7430_006e774d:
        FSTP dword ptr [ESP + 020h]
    cameraNative006e7430_006e7751:
        FSTP dword ptr [ESP + 01ch]
    cameraNative006e7430_006e7755:
        FXCH
    cameraNative006e7430_006e7757:
        XOR EDI,EDI
    cameraNative006e7430_006e7759:
        FLD st(1)
    cameraNative006e7430_006e775b:
        FLD st(1)
    cameraNative006e7430_006e775d:
        FLD dword ptr [ESP + EDX*04h + 0128h]
    cameraNative006e7430_006e7764:
        FMUL st(0), st(1)
    cameraNative006e7430_006e7766:
        FLD st(5)
    cameraNative006e7430_006e7768:
        FLD dword ptr [ESP + 018h]
    cameraNative006e7430_006e776c:
        FMUL st(0), st(2)
    cameraNative006e7430_006e776e:
        FMUL st(0), st(4)
    cameraNative006e7430_006e7770:
        FMUL st(0), st(7)
    cameraNative006e7430_006e7772:
        FXCH
    cameraNative006e7430_006e7774:
        FMUL st(0), st(3)
    cameraNative006e7430_006e7776:
        FXCH st(3)
    cameraNative006e7430_006e7778:
        FMUL st(0), st(6)
    cameraNative006e7430_006e777a:
        FSTP dword ptr [ESP + 03ch]
    cameraNative006e7430_006e777e:
        FXCH st(2)
    cameraNative006e7430_006e7780:
        FSTP dword ptr [ESP + 038h]
    cameraNative006e7430_006e7784:
        FXCH
    cameraNative006e7430_006e7786:
        FSTP dword ptr [ESP + 034h]
    cameraNative006e7430_006e778a:
        FXCH
    cameraNative006e7430_006e778c:
        FSTP dword ptr [ESP + 030h]
    cameraNative006e7430_006e7790:
        FSTP dword ptr [ESP + 044h]
    cameraNative006e7430_006e7794:
        FSTP dword ptr [ESP + 040h]
    cameraNative006e7430_006e7798:
        XOR ECX,ECX
    cameraNative006e7430_006e779a:
        FLD st(0)
    cameraNative006e7430_006e779c:
        FLD st(1)
    cameraNative006e7430_006e779e:
        FLD dword ptr [ESP + EDI*04h + 0120h]
    cameraNative006e7430_006e77a5:
        FLD dword ptr [ESP + 044h]
    cameraNative006e7430_006e77a9:
        FLD st(0)
    cameraNative006e7430_006e77ab:
        FMUL st(0), st(2)
    cameraNative006e7430_006e77ad:
        FXCH
    cameraNative006e7430_006e77af:
        FMUL st(0), st(2)
    cameraNative006e7430_006e77b1:
        FXCH
    cameraNative006e7430_006e77b3:
        FMUL st(0), st(5)
    cameraNative006e7430_006e77b5:
        FXCH
    cameraNative006e7430_006e77b7:
        FMUL st(0), st(5)
    cameraNative006e7430_006e77b9:
        FXCH
    cameraNative006e7430_006e77bb:
        FSUB dword ptr [ESP + 08h]
    cameraNative006e7430_006e77bf:
        FXCH
    cameraNative006e7430_006e77c1:
        FSUB dword ptr [ESP + 04h]
    cameraNative006e7430_006e77c5:
        FLD dword ptr [ESP + 018h]
    cameraNative006e7430_006e77c9:
        FMUL st(0), st(3)
    cameraNative006e7430_006e77cb:
        FMUL st(0), st(5)
    cameraNative006e7430_006e77cd:
        FXCH st(5)
    cameraNative006e7430_006e77cf:
        FSTP dword ptr [ESP + 04ch]
    cameraNative006e7430_006e77d3:
        FXCH st(4)
    cameraNative006e7430_006e77d5:
        FMUL st(0), st(6)
    cameraNative006e7430_006e77d7:
        FLD dword ptr [ESP + 040h]
    cameraNative006e7430_006e77db:
        FMUL st(0), st(3)
    cameraNative006e7430_006e77dd:
        FMUL st(0), st(4)
    cameraNative006e7430_006e77df:
        FXCH st(4)
    cameraNative006e7430_006e77e1:
        FSTP dword ptr [ESP + 048h]
    cameraNative006e7430_006e77e5:
        FXCH st(3)
    cameraNative006e7430_006e77e7:
        FMUL st(0), st(6)
    cameraNative006e7430_006e77e9:
        FSTP dword ptr [ESP + 050h]
    cameraNative006e7430_006e77ed:
        FXCH st(2)
    cameraNative006e7430_006e77ef:
        FSTP dword ptr [ESP + 054h]
    cameraNative006e7430_006e77f3:
        FXCH st(2)
    cameraNative006e7430_006e77f5:
        FSTP dword ptr [ESP + 058h]
    cameraNative006e7430_006e77f9:
        FSTP dword ptr [ESP + 05ch]
    cameraNative006e7430_006e77fd:
        FSTP dword ptr [ESP + 060h]
    cameraNative006e7430_006e7801:
        FSTP st(1)
    cameraNative006e7430_006e7803:
        FSTP st(0)
    cameraNative006e7430_006e7805:
        FLD dword ptr [ESP + ECX*04h + 0118h]
    cameraNative006e7430_006e780c:
        INC ECX
    cameraNative006e7430_006e780d:
        FLD dword ptr [ESP + 018h]
    cameraNative006e7430_006e7811:
        FMUL st(0), st(1)
    cameraNative006e7430_006e7813:
        FLD dword ptr [cameraConstant00904a04]
    cameraNative006e7430_006e7819:
        FMUL st(0), st(1)
    cameraNative006e7430_006e781b:
        FADD dword ptr [ESP + 05ch]
    cameraNative006e7430_006e781f:
        FMUL st(0), st(0)
    cameraNative006e7430_006e7821:
        FLD dword ptr [ESP + 044h]
    cameraNative006e7430_006e7825:
        FLD st(0)
    cameraNative006e7430_006e7827:
        FMUL st(0), st(4)
    cameraNative006e7430_006e7829:
        FLD dword ptr [cameraConstant00904a00]
    cameraNative006e7430_006e782f:
        FMUL st(0), st(1)
    cameraNative006e7430_006e7831:
        FMUL st(0), st(4)
    cameraNative006e7430_006e7833:
        FXCH
    cameraNative006e7430_006e7835:
        FSUB dword ptr [ESP + 010h]
    cameraNative006e7430_006e7839:
        FXCH st(2)
    cameraNative006e7430_006e783b:
        FMUL st(0), st(5)
    cameraNative006e7430_006e783d:
        FXCH st(2)
    cameraNative006e7430_006e783f:
        FST dword ptr [ESP + 068h]
    cameraNative006e7430_006e7843:
        FXCH
    cameraNative006e7430_006e7845:
        FMUL st(0), st(2)
    cameraNative006e7430_006e7847:
        FLD dword ptr [ESP + 04ch]
    cameraNative006e7430_006e784b:
        FADDP st(2),st(0)
    cameraNative006e7430_006e784d:
        FXCH
    cameraNative006e7430_006e784f:
        FMUL st(0), st(0)
    cameraNative006e7430_006e7851:
        FXCH st(4)
    cameraNative006e7430_006e7853:
        FADD dword ptr [ESP + 058h]
    cameraNative006e7430_006e7857:
        FMUL st(0), st(0)
    cameraNative006e7430_006e7859:
        FXCH st(4)
    cameraNative006e7430_006e785b:
        FADDP st(3),st(0)
    cameraNative006e7430_006e785d:
        FXCH st(3)
    cameraNative006e7430_006e785f:
        FSTP dword ptr [ESP + 06ch]
    cameraNative006e7430_006e7863:
        FLD dword ptr [ESP + 060h]
    cameraNative006e7430_006e7867:
        FLD st(0)
    cameraNative006e7430_006e7869:
        FMUL st(0), st(5)
    cameraNative006e7430_006e786b:
        FMUL st(0), st(4)
    cameraNative006e7430_006e786d:
        FSUB dword ptr [ESP + 014h]
    cameraNative006e7430_006e7871:
        FXCH
    cameraNative006e7430_006e7873:
        FMUL st(0), st(5)
    cameraNative006e7430_006e7875:
        FXCH
    cameraNative006e7430_006e7877:
        FST dword ptr [ESP + 070h]
    cameraNative006e7430_006e787b:
        FXCH st(4)
    cameraNative006e7430_006e787d:
        FMULP st(1), st(0)
    cameraNative006e7430_006e787f:
        FLD dword ptr [ESP + 034h]
    cameraNative006e7430_006e7883:
        FADDP st(4),st(0)
    cameraNative006e7430_006e7885:
        FXCH st(3)
    cameraNative006e7430_006e7887:
        FMUL st(0), st(0)
    cameraNative006e7430_006e7889:
        FXCH
    cameraNative006e7430_006e788b:
        FSUB dword ptr [ESP + 0ch]
    cameraNative006e7430_006e788f:
        FLD dword ptr [ESP + 054h]
    cameraNative006e7430_006e7893:
        FADD st(0),st(1)
    cameraNative006e7430_006e7895:
        FMUL st(0), st(0)
    cameraNative006e7430_006e7897:
        FXCH st(4)
    cameraNative006e7430_006e7899:
        FSUB dword ptr [ESP]
    cameraNative006e7430_006e789c:
        FLD dword ptr [ESP + 030h]
    cameraNative006e7430_006e78a0:
        FADD st(0),st(1)
    cameraNative006e7430_006e78a2:
        FMUL st(0), st(0)
    cameraNative006e7430_006e78a4:
        FXCH st(4)
    cameraNative006e7430_006e78a6:
        FADD dword ptr [ESP + 06ch]
    cameraNative006e7430_006e78aa:
        FADDP st(3),st(0)
    cameraNative006e7430_006e78ac:
        FXCH st(4)
    cameraNative006e7430_006e78ae:
        FADDP st(2),st(0)
    cameraNative006e7430_006e78b0:
        FXCH st(2)
    cameraNative006e7430_006e78b2:
        FADDP st(1), st(0)
    cameraNative006e7430_006e78b4:
        FST dword ptr [ESP + 064h]
    cameraNative006e7430_006e78b8:
        FCOMP dword ptr [ESP + 01ch]
    cameraNative006e7430_006e78bc:
        FNSTSW AX
    cameraNative006e7430_006e78be:
        SAHF
    cameraNative006e7430_006e78bf:
        FLD dword ptr [ESP + 068h]
    cameraNative006e7430_006e78c3:
        FLD dword ptr [ESP + 070h]
    cameraNative006e7430_006e78c7:
        JNC cameraNative006e7430_006e78f1
    cameraNative006e7430_006e78c9:
        FLD dword ptr [ESP + 064h]
    cameraNative006e7430_006e78cd:
        FSTP dword ptr [ESP + 01ch]
    cameraNative006e7430_006e78d1:
        FLD dword ptr [ESP + 044h]
    cameraNative006e7430_006e78d5:
        FSTP dword ptr [ESP + 020h]
    cameraNative006e7430_006e78d9:
        FLD dword ptr [ESP + 060h]
    cameraNative006e7430_006e78dd:
        FSTP dword ptr [ESP + 024h]
    cameraNative006e7430_006e78e1:
        FXCH st(4)
    cameraNative006e7430_006e78e3:
        FST dword ptr [ESP + 028h]
    cameraNative006e7430_006e78e7:
        FLD dword ptr [ESP + 018h]
    cameraNative006e7430_006e78eb:
        FSTP dword ptr [ESP + 02ch]
    cameraNative006e7430_006e78ef:
        FXCH st(4)
    cameraNative006e7430_006e78f1:
        FLD st(4)
    cameraNative006e7430_006e78f3:
        FMUL dword ptr [ESP + 040h]
    cameraNative006e7430_006e78f7:
        FLD dword ptr [cameraConstant00904a04]
    cameraNative006e7430_006e78fd:
        FMUL st(0), st(1)
    cameraNative006e7430_006e78ff:
        FADD dword ptr [ESP + 05ch]
    cameraNative006e7430_006e7903:
        FMUL st(0), st(0)
    cameraNative006e7430_006e7905:
        FXCH st(3)
    cameraNative006e7430_006e7907:
        FADD dword ptr [ESP + 048h]
    cameraNative006e7430_006e790b:
        FMUL st(0), st(0)
    cameraNative006e7430_006e790d:
        FADDP st(3),st(0)
    cameraNative006e7430_006e790f:
        FMUL dword ptr [cameraConstant00904a00]
    cameraNative006e7430_006e7915:
        FADD dword ptr [ESP + 058h]
    cameraNative006e7430_006e7919:
        FMUL st(0), st(0)
    cameraNative006e7430_006e791b:
        FADDP st(2),st(0)
    cameraNative006e7430_006e791d:
        FADD dword ptr [ESP + 038h]
    cameraNative006e7430_006e7921:
        FMUL st(0), st(0)
    cameraNative006e7430_006e7923:
        FADDP st(1), st(0)
    cameraNative006e7430_006e7925:
        FXCH
    cameraNative006e7430_006e7927:
        FADD dword ptr [ESP + 050h]
    cameraNative006e7430_006e792b:
        FMUL st(0), st(0)
    cameraNative006e7430_006e792d:
        FADDP st(1), st(0)
    cameraNative006e7430_006e792f:
        FXCH
    cameraNative006e7430_006e7931:
        FADD dword ptr [ESP + 03ch]
    cameraNative006e7430_006e7935:
        FMUL st(0), st(0)
    cameraNative006e7430_006e7937:
        FADDP st(1), st(0)
    cameraNative006e7430_006e7939:
        FCOM dword ptr [ESP + 01ch]
    cameraNative006e7430_006e793d:
        FNSTSW AX
    cameraNative006e7430_006e793f:
        SAHF
    cameraNative006e7430_006e7940:
        JNC cameraNative006e7430_006e7966
    cameraNative006e7430_006e7942:
        FST dword ptr [ESP + 01ch]
    cameraNative006e7430_006e7946:
        FLD dword ptr [ESP + 044h]
    cameraNative006e7430_006e794a:
        FSTP dword ptr [ESP + 020h]
    cameraNative006e7430_006e794e:
        FLD dword ptr [ESP + 060h]
    cameraNative006e7430_006e7952:
        FSTP dword ptr [ESP + 024h]
    cameraNative006e7430_006e7956:
        FXCH
    cameraNative006e7430_006e7958:
        FST dword ptr [ESP + 028h]
    cameraNative006e7430_006e795c:
        FLD dword ptr [ESP + 040h]
    cameraNative006e7430_006e7960:
        FSTP dword ptr [ESP + 02ch]
    cameraNative006e7430_006e7964:
        FXCH
    cameraNative006e7430_006e7966:
        FSTP st(1)
    cameraNative006e7430_006e7968:
        FSTP st(0)
    cameraNative006e7430_006e796a:
        CMP ECX,02h
    cameraNative006e7430_006e796d:
        JL cameraNative006e7430_006e7805
    cameraNative006e7430_006e7973:
        FLD dword ptr [cameraConstant00904a04]
    cameraNative006e7430_006e7979:
        INC EDI
    cameraNative006e7430_006e797a:
        CMP EDI,02h
    cameraNative006e7430_006e797d:
        FLD dword ptr [cameraConstant00904a00]
    cameraNative006e7430_006e7983:
        JL cameraNative006e7430_006e7798
    cameraNative006e7430_006e7989:
        FLD dword ptr [ESP + 040h]
    cameraNative006e7430_006e798d:
        INC EDX
    cameraNative006e7430_006e798e:
        CMP EDX,02h
    cameraNative006e7430_006e7991:
        JL cameraNative006e7430_006e7757
    cameraNative006e7430_006e7997:
        FSTP st(0)
    cameraNative006e7430_006e7999:
        FSTP st(1)
    cameraNative006e7430_006e799b:
        FSTP st(0)
    cameraNative006e7430_006e799d:
        FLD dword ptr [ESP + 02ch]
    cameraNative006e7430_006e79a1:
        FLD dword ptr [ESP + 028h]
    cameraNative006e7430_006e79a5:
        FLD dword ptr [ESP + 024h]
    cameraNative006e7430_006e79a9:
        FLD dword ptr [ESP + 020h]
    cameraNative006e7430_006e79ad:
        FSTP dword ptr [EBP]
    cameraNative006e7430_006e79b0:
        FSTP dword ptr [EBP + 04h]
    cameraNative006e7430_006e79b3:
        FSTP dword ptr [EBP + 08h]
    cameraNative006e7430_006e79b6:
        FSTP dword ptr [EBP + 0ch]
    cameraNative006e7430_006e79b9:
        MOV EAX,dword ptr [ESI + 0ch]
    cameraNative006e7430_006e79bc:
        MOV dword ptr [EBX],EAX
    cameraNative006e7430_006e79be:
        ADD ESP,0130h
    cameraNative006e7430_006e79c4:
        POP EBX
    cameraNative006e7430_006e79c5:
        POP EBP
    cameraNative006e7430_006e79c6:
        POP ESI
    cameraNative006e7430_006e79c7:
        POP EDI
    cameraNative006e7430_006e79c8:
        RET 014h
    }
}
__declspec(naked) void cameraNative006e79cc() { //006e79cc
    __asm {
    cameraNative006e79cc_006e79cc:
        PUSH EBP
    cameraNative006e79cc_006e79cd:
        MOV EBP,ESP
    cameraNative006e79cc_006e79cf:
        PUSH -01h
    cameraNative006e79cc_006e79d1:
        PUSH offset lrcTrackCameraHandler006e79cc
    cameraNative006e79cc_006e79d6:
        MOV EAX,FS:[00h]
    cameraNative006e79cc_006e79dc:
        PUSH EAX
    cameraNative006e79cc_006e79dd:
        MOV dword ptr FS:[00h],ESP
    cameraNative006e79cc_006e79e4:
        SUB ESP,0b0h
    cameraNative006e79cc_006e79ea:
        MOV dword ptr [EBP + -010h],ESP
    cameraNative006e79cc_006e79ed:
        MOV dword ptr [EBP + -038h],EDI
    cameraNative006e79cc_006e79f0:
        MOV dword ptr [EBP + -034h],ESI
    cameraNative006e79cc_006e79f3:
        MOV dword ptr [EBP + -030h],EBX
    cameraNative006e79cc_006e79f6:
        MOV dword ptr [EBP + -018h],ECX
    cameraNative006e79cc_006e79f9:
        MOV EAX,dword ptr [EBP + 08h]
    cameraNative006e79cc_006e79fc:
        TEST EAX,EAX
    cameraNative006e79cc_006e79fe:
        JZ cameraNative006e79cc_006e7e1d
    cameraNative006e79cc_006e7a04:
        MOV EAX,dword ptr [EBP + 08h]
    cameraNative006e79cc_006e7a07:
        MOV EDX,dword ptr [EAX + 088h]
    cameraNative006e79cc_006e7a0d:
        TEST EDX,EDX
    cameraNative006e79cc_006e7a0f:
        JZ cameraNative006e79cc_006e7e1d
    cameraNative006e79cc_006e7a15:
        MOV EAX,ECX
    cameraNative006e79cc_006e7a17:
        MOV ECX,dword ptr [EAX + 010h]
    cameraNative006e79cc_006e7a1a:
        TEST ECX,ECX
    cameraNative006e79cc_006e7a1c:
        JZ cameraNative006e79cc_006e7f5e
    cameraNative006e79cc_006e7a22:
        CMP dword ptr [EAX + 0ch],00h
    cameraNative006e79cc_006e7a26:
        JLE cameraNative006e79cc_006e7f5e
    cameraNative006e79cc_006e7a2c:
        PUSH ECX
    cameraNative006e79cc_006e7a2d:
        PUSH EDX
    cameraNative006e79cc_006e7a2e:
        CALL cameraCompareStrings
    cameraNative006e79cc_006e7a33:
        ADD ESP,08h
    cameraNative006e79cc_006e7a36:
        TEST EAX,EAX
    cameraNative006e79cc_006e7a38:
        JNZ cameraNative006e79cc_006e7e1d
    cameraNative006e79cc_006e7a3e:
        LEA EAX,[EBP + 0ffffff44h]
    cameraNative006e79cc_006e7a44:
        MOV ECX,dword ptr [stringAllocator]
    cameraNative006e79cc_006e7a4a:
        MOV EDX,00h
    cameraNative006e79cc_006e7a4f:
        MOV dword ptr [EBP + -054h],EAX
    cameraNative006e79cc_006e7a52:
        MOV dword ptr [EBP + -050h],ECX
    cameraNative006e79cc_006e7a55:
        MOV dword ptr [EBP + 0ffffff4ch],EDX
    cameraNative006e79cc_006e7a5b:
        MOV dword ptr [EBP + 0ffffff48h],EDX
    cameraNative006e79cc_006e7a61:
        MOV dword ptr [EBP + 0ffffff44h],EDX
    cameraNative006e79cc_006e7a67:
        MOV dword ptr [EBP + 0ffffff50h],ECX
    cameraNative006e79cc_006e7a6d:
        MOV dword ptr [EBP + -04h],00h
    cameraNative006e79cc_006e7a74:
        CMP dword ptr [EBP + -050h],00h
    cameraNative006e79cc_006e7a78:
        JZ cameraNative006e79cc_006e7ed4
    cameraNative006e79cc_006e7a7e:
        MOV EAX,0bf800000h
    cameraNative006e79cc_006e7a83:
        MOV ECX,dword ptr [scoreAllocator]
    cameraNative006e79cc_006e7a89:
        MOV EDX,00h
    cameraNative006e79cc_006e7a8e:
        MOV dword ptr [EBP + 0ffffff60h],EAX
    cameraNative006e79cc_006e7a94:
        MOV dword ptr [EBP + 0ffffff64h],EAX
    cameraNative006e79cc_006e7a9a:
        MOV dword ptr [EBP + -064h],EDX
    cameraNative006e79cc_006e7a9d:
        MOV dword ptr [EBP + -068h],EDX
    cameraNative006e79cc_006e7aa0:
        MOV dword ptr [EBP + -06ch],EDX
    cameraNative006e79cc_006e7aa3:
        MOV dword ptr [EBP + -060h],ECX
    cameraNative006e79cc_006e7aa6:
        MOV dword ptr [EBP + -04h],01h
    cameraNative006e79cc_006e7aad:
        MOV EAX,dword ptr [EBP + -018h]
    cameraNative006e79cc_006e7ab0:
        MOV EDI,dword ptr [EAX + 020h]
    cameraNative006e79cc_006e7ab3:
        TEST EDI,EDI
    cameraNative006e79cc_006e7ab5:
        JZ cameraNative006e79cc_006e7eca
    cameraNative006e79cc_006e7abb:
        CMP dword ptr [EAX + 01ch],00h
    cameraNative006e79cc_006e7abf:
        JLE cameraNative006e79cc_006e7eca
    cameraNative006e79cc_006e7ac5:
        TEST EDI,EDI
    cameraNative006e79cc_006e7ac7:
        JZ cameraNative006e79cc_006e7e67
    cameraNative006e79cc_006e7acd:
        XOR EAX,EAX
    cameraNative006e79cc_006e7acf:
        MOV DH,byte ptr [EDI]
    cameraNative006e79cc_006e7ad1:
        MOV ECX,EDI
    cameraNative006e79cc_006e7ad3:
        TEST DH,DH
    cameraNative006e79cc_006e7ad5:
        JZ cameraNative006e79cc_006e7adf
    cameraNative006e79cc_006e7ad7:
        INC ECX
    cameraNative006e79cc_006e7ad8:
        INC EAX
    cameraNative006e79cc_006e7ad9:
        MOV DL,byte ptr [ECX]
    cameraNative006e79cc_006e7adb:
        TEST DL,DL
    cameraNative006e79cc_006e7add:
        JNZ cameraNative006e79cc_006e7ad7
    cameraNative006e79cc_006e7adf:
        MOV ESI,EAX
    cameraNative006e79cc_006e7ae1:
        INC ESI
    cameraNative006e79cc_006e7ae2:
        CMP ESI,dword ptr [EBP + 0ffffff44h]
    cameraNative006e79cc_006e7ae8:
        JG cameraNative006e79cc_006e7af8
    cameraNative006e79cc_006e7aea:
        MOV dword ptr [EBP + 0ffffff48h],ESI
    cameraNative006e79cc_006e7af0:
        MOV EBX,dword ptr [EBP + 0ffffff4ch]
    cameraNative006e79cc_006e7af6:
        JMP cameraNative006e79cc_006e7b31
    cameraNative006e79cc_006e7af8:
        MOV ECX,dword ptr [EBP + 0ffffff50h]
    cameraNative006e79cc_006e7afe:
        MOV EDX,dword ptr [ECX]
    cameraNative006e79cc_006e7b00:
        MOV dword ptr [EBP + -024h],ECX
    cameraNative006e79cc_006e7b03:
        PUSH ESI
    cameraNative006e79cc_006e7b04:
        PUSH dword ptr [EBP + 0ffffff4ch]
    cameraNative006e79cc_006e7b0a:
        CALL dword ptr [EDX + 020h]
    cameraNative006e79cc_006e7b0d:
        MOV EBX,EAX
    cameraNative006e79cc_006e7b0f:
        MOV ECX,dword ptr [EBP + -024h]
    cameraNative006e79cc_006e7b12:
        MOV EDX,dword ptr [ECX]
    cameraNative006e79cc_006e7b14:
        PUSH EBX
    cameraNative006e79cc_006e7b15:
        CALL dword ptr [EDX + 08h]
    cameraNative006e79cc_006e7b18:
        TEST EBX,EBX
    cameraNative006e79cc_006e7b1a:
        JZ cameraNative006e79cc_006e7b3c
    cameraNative006e79cc_006e7b1c:
        MOV dword ptr [EBP + 0ffffff48h],ESI
    cameraNative006e79cc_006e7b22:
        SHR EAX,00h
    cameraNative006e79cc_006e7b25:
        MOV dword ptr [EBP + 0ffffff44h],EAX
    cameraNative006e79cc_006e7b2b:
        MOV dword ptr [EBP + 0ffffff4ch],EBX
    cameraNative006e79cc_006e7b31:
        PUSH ESI
    cameraNative006e79cc_006e7b32:
        PUSH EDI
    cameraNative006e79cc_006e7b33:
        PUSH EBX
    cameraNative006e79cc_006e7b34:
        CALL cameraCopyMemory
    cameraNative006e79cc_006e7b39:
        ADD ESP,0ch
    cameraNative006e79cc_006e7b3c:
        MOV dword ptr [EBP + -070h],00h
    cameraNative006e79cc_006e7b43:
        LEA EDX,[EBP + 0ffffff54h]
    cameraNative006e79cc_006e7b49:
        MOV EAX,dword ptr [EBP + 08h]
    cameraNative006e79cc_006e7b4c:
        PUSH EAX
    cameraNative006e79cc_006e7b4d:
        MOV EBX,dword ptr [EBP + -018h]
    cameraNative006e79cc_006e7b50:
        MOV ECX,dword ptr [EBX + 04h]
    cameraNative006e79cc_006e7b53:
        PUSH EDX
    cameraNative006e79cc_006e7b54:
        CALL cameraNative006e7f68
    cameraNative006e79cc_006e7b59:
        MOVZX EAX,AL
    cameraNative006e79cc_006e7b5c:
        TEST EAX,EAX
    cameraNative006e79cc_006e7b5e:
        JNZ cameraNative006e79cc_006e7bc4
    cameraNative006e79cc_006e7b60:
        LEA EAX,[EBP + 0ffffff44h]
    cameraNative006e79cc_006e7b66:
        MOV dword ptr [EBP + -03ch],EAX
    cameraNative006e79cc_006e7b69:
        MOV dword ptr [EBP + -04h],06h
    cameraNative006e79cc_006e7b70:
        MOV dword ptr [EBP + -04h],07h
    cameraNative006e79cc_006e7b77:
        MOV dword ptr [EBP + -04h],06h
    cameraNative006e79cc_006e7b7e:
        MOV EAX,dword ptr [EBP + -064h]
    cameraNative006e79cc_006e7b81:
        TEST EAX,EAX
    cameraNative006e79cc_006e7b83:
        JZ cameraNative006e79cc_006e7b8e
    cameraNative006e79cc_006e7b85:
        MOV ECX,dword ptr [EBP + -060h]
    cameraNative006e79cc_006e7b88:
        MOV EDX,dword ptr [ECX]
    cameraNative006e79cc_006e7b8a:
        PUSH EAX
    cameraNative006e79cc_006e7b8b:
        CALL dword ptr [EDX + 024h]
    cameraNative006e79cc_006e7b8e:
        LEA EAX,[EBP + 0ffffff44h]
    cameraNative006e79cc_006e7b94:
        MOV dword ptr [EBP + -04ch],EAX
    cameraNative006e79cc_006e7b97:
        MOV dword ptr [EBP + -04h],08h
    cameraNative006e79cc_006e7b9e:
        MOV dword ptr [EBP + -04h],0ffffffffh
    cameraNative006e79cc_006e7ba5:
        MOV EAX,dword ptr [EBP + 0ffffff4ch]
    cameraNative006e79cc_006e7bab:
        TEST EAX,EAX
    cameraNative006e79cc_006e7bad:
        JZ cameraNative006e79cc_006e7e1d
    cameraNative006e79cc_006e7bb3:
        MOV ECX,dword ptr [EBP + 0ffffff50h]
    cameraNative006e79cc_006e7bb9:
        MOV EDX,dword ptr [ECX]
    cameraNative006e79cc_006e7bbb:
        PUSH EAX
    cameraNative006e79cc_006e7bbc:
        CALL dword ptr [EDX + 024h]
    cameraNative006e79cc_006e7bbf:
        JMP cameraNative006e79cc_006e7e1d
    cameraNative006e79cc_006e7bc4:
        MOV EAX,EBX
    cameraNative006e79cc_006e7bc6:
        MOV EBX,dword ptr [EAX + 04h]
    cameraNative006e79cc_006e7bc9:
        LEA EDX,[EBP + 0ffffff44h]
    cameraNative006e79cc_006e7bcf:
        MOV dword ptr [EBP + -024h],EBX
    cameraNative006e79cc_006e7bd2:
        MOV ECX,dword ptr [EBX + 04h]
    cameraNative006e79cc_006e7bd5:
        LEA EAX,[ECX + 01h]
    cameraNative006e79cc_006e7bd8:
        MOV dword ptr [EBP + -01ch],EDX
    cameraNative006e79cc_006e7bdb:
        MOV EDX,dword ptr [EBX]
    cameraNative006e79cc_006e7bdd:
        CMP EAX,EDX
    cameraNative006e79cc_006e7bdf:
        MOV dword ptr [EBP + -02ch],ECX
    cameraNative006e79cc_006e7be2:
        JG cameraNative006e79cc_006e7beb
    cameraNative006e79cc_006e7be4:
        MOV EDX,EBX
    cameraNative006e79cc_006e7be6:
        MOV dword ptr [EDX + 04h],EAX
    cameraNative006e79cc_006e7be9:
        JMP cameraNative006e79cc_006e7c54
    cameraNative006e79cc_006e7beb:
        ADD EDX,08h
    cameraNative006e79cc_006e7bee:
        CMP EAX,EDX
    cameraNative006e79cc_006e7bf0:
        JG cameraNative006e79cc_006e7bf4
    cameraNative006e79cc_006e7bf2:
        MOV EAX,EDX
    cameraNative006e79cc_006e7bf4:
        MOV EDX,EBX
    cameraNative006e79cc_006e7bf6:
        MOV EBX,dword ptr [EDX + 0ch]
    cameraNative006e79cc_006e7bf9:
        MOV EDI,dword ptr [EDX + 08h]
    cameraNative006e79cc_006e7bfc:
        LEA ESI,[EAX + EAX*01h]
    cameraNative006e79cc_006e7bff:
        ADD ESI,ESI
    cameraNative006e79cc_006e7c01:
        MOV dword ptr [EBP + -028h],EDI
    cameraNative006e79cc_006e7c04:
        SUB ESI,EAX
    cameraNative006e79cc_006e7c06:
        ADD ESI,ESI
    cameraNative006e79cc_006e7c08:
        ADD ESI,ESI
    cameraNative006e79cc_006e7c0a:
        ADD ESI,ESI
    cameraNative006e79cc_006e7c0c:
        ADD ESI,ESI
    cameraNative006e79cc_006e7c0e:
        ADD ESI,ESI
    cameraNative006e79cc_006e7c10:
        MOV EAX,dword ptr [EBX]
    cameraNative006e79cc_006e7c12:
        MOV ECX,EBX
    cameraNative006e79cc_006e7c14:
        PUSH ESI
    cameraNative006e79cc_006e7c15:
        PUSH EDI
    cameraNative006e79cc_006e7c16:
        CALL dword ptr [EAX + 01ch]
    cameraNative006e79cc_006e7c19:
        MOV dword ptr [EBP + -02ch],EAX
    cameraNative006e79cc_006e7c1c:
        MOV EDX,dword ptr [EBX]
    cameraNative006e79cc_006e7c1e:
        MOV EAX,EDI
    cameraNative006e79cc_006e7c20:
        MOV ECX,EBX
    cameraNative006e79cc_006e7c22:
        PUSH EAX
    cameraNative006e79cc_006e7c23:
        CALL dword ptr [EDX + 08h]
    cameraNative006e79cc_006e7c26:
        MOV EDX,EAX
    cameraNative006e79cc_006e7c28:
        MOV ECX,dword ptr [EBP + -02ch]
    cameraNative006e79cc_006e7c2b:
        MOVZX ECX,CL
    cameraNative006e79cc_006e7c2e:
        TEST ECX,ECX
    cameraNative006e79cc_006e7c30:
        JZ cameraNative006e79cc_006e7e38
    cameraNative006e79cc_006e7c36:
        MOV ESI,dword ptr [EBP + -024h]
    cameraNative006e79cc_006e7c39:
        MOV EBX,dword ptr [ESI + 04h]
    cameraNative006e79cc_006e7c3c:
        MOV EAX,0aaaaaaabh
    cameraNative006e79cc_006e7c41:
        MUL EDX
    cameraNative006e79cc_006e7c43:
        SHR EDX,06h
    cameraNative006e79cc_006e7c46:
        MOV dword ptr [EBP + -02ch],EBX
    cameraNative006e79cc_006e7c49:
        MOV dword ptr [ESI],EDX
    cameraNative006e79cc_006e7c4b:
        MOV dword ptr [ESI + 08h],ECX
    cameraNative006e79cc_006e7c4e:
        LEA ECX,[EBX + 01h]
    cameraNative006e79cc_006e7c51:
        MOV dword ptr [ESI + 04h],ECX
    cameraNative006e79cc_006e7c54:
        MOV EAX,dword ptr [EBP + -02ch]
    cameraNative006e79cc_006e7c57:
        LEA EDX,[EAX + 01h]
    cameraNative006e79cc_006e7c5a:
        CMP EAX,EDX
    cameraNative006e79cc_006e7c5c:
        MOV dword ptr [EBP + -028h],EDX
    cameraNative006e79cc_006e7c5f:
        JGE cameraNative006e79cc_006e7b60
    cameraNative006e79cc_006e7c65:
        MOV EAX,dword ptr [EBP + -02ch]
    cameraNative006e79cc_006e7c68:
        LEA EDX,[EAX + EAX*01h]
    cameraNative006e79cc_006e7c6b:
        ADD EDX,EDX
    cameraNative006e79cc_006e7c6d:
        SUB EDX,EAX
    cameraNative006e79cc_006e7c6f:
        ADD EDX,EDX
    cameraNative006e79cc_006e7c71:
        ADD EDX,EDX
    cameraNative006e79cc_006e7c73:
        MOV dword ptr [EBP + -014h],EDX
    cameraNative006e79cc_006e7c76:
        LEA EAX,[EDX + EDX*01h]
    cameraNative006e79cc_006e7c79:
        ADD EAX,EAX
    cameraNative006e79cc_006e7c7b:
        ADD EAX,EAX
    cameraNative006e79cc_006e7c7d:
        MOV ECX,dword ptr [EBP + -024h]
    cameraNative006e79cc_006e7c80:
        MOV EBX,dword ptr [ECX + 08h]
    cameraNative006e79cc_006e7c83:
        MOV dword ptr [EBP + -018h],EBX
    cameraNative006e79cc_006e7c86:
        ADD EAX,EBX
    cameraNative006e79cc_006e7c88:
        JZ cameraNative006e79cc_006e7e02
    cameraNative006e79cc_006e7c8e:
        MOV dword ptr [EBP + -04h],02h
    cameraNative006e79cc_006e7c95:
        MOV dword ptr [EBP + -044h],EAX
    cameraNative006e79cc_006e7c98:
        MOV EDI,dword ptr [EBP + -01ch]
    cameraNative006e79cc_006e7c9b:
        MOV EDX,EBX
    cameraNative006e79cc_006e7c9d:
        MOV dword ptr [EBP + -040h],EDI
    cameraNative006e79cc_006e7ca0:
        MOV ESI,dword ptr [EDI + 0ch]
    cameraNative006e79cc_006e7ca3:
        MOV EBX,dword ptr [EBP + -014h]
    cameraNative006e79cc_006e7ca6:
        MOV dword ptr [EDX + EBX*08h + 0ch],ESI
    cameraNative006e79cc_006e7caa:
        XOR EAX,EAX
    cameraNative006e79cc_006e7cac:
        MOV dword ptr [EDX + EBX*08h + 04h],EAX
    cameraNative006e79cc_006e7cb0:
        MOV dword ptr [EDX + EBX*08h],EAX
    cameraNative006e79cc_006e7cb3:
        MOV EAX,dword ptr [EDI + 04h]
    cameraNative006e79cc_006e7cb6:
        TEST EAX,EAX
    cameraNative006e79cc_006e7cb8:
        JNZ cameraNative006e79cc_006e7ccb
    cameraNative006e79cc_006e7cba:
        XOR EBX,EBX
    cameraNative006e79cc_006e7cbc:
        MOV ECX,dword ptr [EBP + -014h]
    cameraNative006e79cc_006e7cbf:
        MOV dword ptr [EDX + ECX*08h + 08h],00h
    cameraNative006e79cc_006e7cc7:
        XOR EAX,EAX
    cameraNative006e79cc_006e7cc9:
        JMP cameraNative006e79cc_006e7cef
    cameraNative006e79cc_006e7ccb:
        MOV EDX,dword ptr [ESI]
    cameraNative006e79cc_006e7ccd:
        MOV ECX,ESI
    cameraNative006e79cc_006e7ccf:
        PUSH EAX
    cameraNative006e79cc_006e7cd0:
        CALL dword ptr [EDX + 010h]
    cameraNative006e79cc_006e7cd3:
        MOV EBX,EAX
    cameraNative006e79cc_006e7cd5:
        MOV EDX,dword ptr [ESI]
    cameraNative006e79cc_006e7cd7:
        MOV ECX,ESI
    cameraNative006e79cc_006e7cd9:
        PUSH EBX
    cameraNative006e79cc_006e7cda:
        CALL dword ptr [EDX + 08h]
    cameraNative006e79cc_006e7cdd:
        MOV EDX,dword ptr [EBP + -018h]
    cameraNative006e79cc_006e7ce0:
        MOV ECX,dword ptr [EBP + -014h]
    cameraNative006e79cc_006e7ce3:
        TEST EBX,EBX
    cameraNative006e79cc_006e7ce5:
        MOV dword ptr [EDX + ECX*08h + 08h],EBX
    cameraNative006e79cc_006e7ce9:
        JZ cameraNative006e79cc_006e7d06
    cameraNative006e79cc_006e7cef:
        MOV ESI,dword ptr [EDI + 04h]
    cameraNative006e79cc_006e7cf2:
        MOV dword ptr [EDX + ECX*08h + 04h],ESI
    cameraNative006e79cc_006e7cf6:
        MOV dword ptr [EDX + ECX*08h],EAX
    cameraNative006e79cc_006e7cf9:
        PUSH ESI
    cameraNative006e79cc_006e7cfa:
        PUSH dword ptr [EDI + 08h]
    cameraNative006e79cc_006e7cfd:
        PUSH EBX
    cameraNative006e79cc_006e7cfe:
        CALL cameraCopyMemory
    cameraNative006e79cc_006e7d03:
        ADD ESP,0ch
    cameraNative006e79cc_006e7d06:
        MOV dword ptr [EBP + -04h],03h
    cameraNative006e79cc_006e7d0d:
        MOV ESI,dword ptr [EBP + -040h]
    cameraNative006e79cc_006e7d10:
        MOV EBX,dword ptr [ESI + 010h]
    cameraNative006e79cc_006e7d13:
        MOV EAX,dword ptr [EBP + -018h]
    cameraNative006e79cc_006e7d16:
        MOV EDX,dword ptr [EBP + -014h]
    cameraNative006e79cc_006e7d19:
        MOV dword ptr [EAX + EDX*08h + 010h],EBX
    cameraNative006e79cc_006e7d1d:
        MOV ECX,dword ptr [ESI + 014h]
    cameraNative006e79cc_006e7d20:
        MOV dword ptr [EAX + EDX*08h + 014h],ECX
    cameraNative006e79cc_006e7d24:
        MOV EDI,dword ptr [ESI + 018h]
    cameraNative006e79cc_006e7d27:
        MOV dword ptr [EAX + EDX*08h + 018h],EDI
    cameraNative006e79cc_006e7d2b:
        MOV ECX,dword ptr [ESI + 01ch]
    cameraNative006e79cc_006e7d2e:
        XOR EDI,EDI
    cameraNative006e79cc_006e7d30:
        MOV dword ptr [EAX + EDX*08h + 01ch],ECX
    cameraNative006e79cc_006e7d34:
        MOV ECX,dword ptr [ESI + 020h]
    cameraNative006e79cc_006e7d37:
        MOV dword ptr [EAX + EDX*08h + 020h],ECX
    cameraNative006e79cc_006e7d3b:
        MOV ECX,dword ptr [ESI + 024h]
    cameraNative006e79cc_006e7d3e:
        MOV dword ptr [EAX + EDX*08h + 024h],ECX
    cameraNative006e79cc_006e7d42:
        MOV ECX,dword ptr [ESI + 028h]
    cameraNative006e79cc_006e7d45:
        MOV dword ptr [EAX + EDX*08h + 028h],ECX
    cameraNative006e79cc_006e7d49:
        MOV ECX,dword ptr [ESI + 02ch]
    cameraNative006e79cc_006e7d4c:
        MOV dword ptr [EAX + EDX*08h + 02ch],ECX
    cameraNative006e79cc_006e7d50:
        MOV ECX,dword ptr [ESI + 030h]
    cameraNative006e79cc_006e7d53:
        MOV dword ptr [EAX + EDX*08h + 030h],ECX
    cameraNative006e79cc_006e7d57:
        MOV ECX,dword ptr [ESI + 034h]
    cameraNative006e79cc_006e7d5a:
        MOV dword ptr [EAX + EDX*08h + 034h],ECX
    cameraNative006e79cc_006e7d5e:
        MOV ECX,dword ptr [ESI + 038h]
    cameraNative006e79cc_006e7d61:
        MOV dword ptr [EAX + EDX*08h + 038h],ECX
    cameraNative006e79cc_006e7d65:
        MOV ECX,dword ptr [ESI + 03ch]
    cameraNative006e79cc_006e7d68:
        MOV dword ptr [EAX + EDX*08h + 03ch],ECX
    cameraNative006e79cc_006e7d6c:
        MOV ECX,dword ptr [ESI + 040h]
    cameraNative006e79cc_006e7d6f:
        MOV dword ptr [EAX + EDX*08h + 040h],ECX
    cameraNative006e79cc_006e7d73:
        MOV ECX,dword ptr [ESI + 044h]
    cameraNative006e79cc_006e7d76:
        MOV dword ptr [EAX + EDX*08h + 044h],ECX
    cameraNative006e79cc_006e7d7a:
        MOV ECX,dword ptr [ESI + 048h]
    cameraNative006e79cc_006e7d7d:
        MOV dword ptr [EAX + EDX*08h + 048h],ECX
    cameraNative006e79cc_006e7d81:
        MOV ESI,dword ptr [EBP + -040h]
    cameraNative006e79cc_006e7d84:
        MOV ECX,dword ptr [ESI + 04ch]
    cameraNative006e79cc_006e7d87:
        MOV dword ptr [EAX + EDX*08h + 04ch],ECX
    cameraNative006e79cc_006e7d8b:
        MOV EBX,dword ptr [ESI + 05ch]
    cameraNative006e79cc_006e7d8e:
        MOV dword ptr [EAX + EDX*08h + 05ch],EBX
    cameraNative006e79cc_006e7d92:
        MOV dword ptr [EAX + EDX*08h + 054h],EDI
    cameraNative006e79cc_006e7d96:
        MOV dword ptr [EAX + EDX*08h + 050h],EDI
    cameraNative006e79cc_006e7d9a:
        MOV EAX,dword ptr [ESI + 054h]
    cameraNative006e79cc_006e7d9d:
        TEST EAX,EAX
    cameraNative006e79cc_006e7d9f:
        JNZ cameraNative006e79cc_006e7db8
    cameraNative006e79cc_006e7da1:
        XOR EAX,EAX
    cameraNative006e79cc_006e7da3:
        MOV EDX,dword ptr [EBP + -018h]
    cameraNative006e79cc_006e7da6:
        MOV ECX,dword ptr [EBP + -014h]
    cameraNative006e79cc_006e7da9:
        MOV dword ptr [EBP + -020h],EAX
    cameraNative006e79cc_006e7dac:
        XOR EAX,EAX
    cameraNative006e79cc_006e7dae:
        MOV dword ptr [EDX + ECX*08h + 058h],00h
    cameraNative006e79cc_006e7db6:
        JMP cameraNative006e79cc_006e7de0
    cameraNative006e79cc_006e7db8:
        ADD EAX,EAX
    cameraNative006e79cc_006e7dba:
        ADD EAX,EAX
    cameraNative006e79cc_006e7dbc:
        MOV EDX,dword ptr [EBX]
    cameraNative006e79cc_006e7dbe:
        PUSH EAX
    cameraNative006e79cc_006e7dbf:
        MOV ECX,EBX
    cameraNative006e79cc_006e7dc1:
        CALL dword ptr [EDX + 010h]
    cameraNative006e79cc_006e7dc4:
        MOV dword ptr [EBP + -020h],EAX
    cameraNative006e79cc_006e7dc7:
        MOV EDX,dword ptr [EBX]
    cameraNative006e79cc_006e7dc9:
        MOV ECX,EBX
    cameraNative006e79cc_006e7dcb:
        PUSH EAX
    cameraNative006e79cc_006e7dcc:
        CALL dword ptr [EDX + 08h]
    cameraNative006e79cc_006e7dcf:
        MOV EBX,dword ptr [EBP + -020h]
    cameraNative006e79cc_006e7dd2:
        MOV EDX,dword ptr [EBP + -018h]
    cameraNative006e79cc_006e7dd5:
        MOV ECX,dword ptr [EBP + -014h]
    cameraNative006e79cc_006e7dd8:
        MOV dword ptr [EDX + ECX*08h + 058h],EBX
    cameraNative006e79cc_006e7ddc:
        TEST EBX,EBX
    cameraNative006e79cc_006e7dde:
        JZ cameraNative006e79cc_006e7e02
    cameraNative006e79cc_006e7de0:
        MOV EBX,dword ptr [ESI + 054h]
    cameraNative006e79cc_006e7de3:
        MOV dword ptr [EDX + ECX*08h + 054h],EBX
    cameraNative006e79cc_006e7de7:
        SHR EAX,02h
    cameraNative006e79cc_006e7dea:
        ADD EBX,EBX
    cameraNative006e79cc_006e7dec:
        MOV dword ptr [EDX + ECX*08h + 050h],EAX
    cameraNative006e79cc_006e7df0:
        ADD EBX,EBX
    cameraNative006e79cc_006e7df2:
        MOV EAX,dword ptr [EBP + -020h]
    cameraNative006e79cc_006e7df5:
        PUSH EBX
    cameraNative006e79cc_006e7df6:
        PUSH dword ptr [ESI + 058h]
    cameraNative006e79cc_006e7df9:
        PUSH EAX
    cameraNative006e79cc_006e7dfa:
        CALL cameraCopyMemory
    cameraNative006e79cc_006e7dff:
        ADD ESP,0ch
    cameraNative006e79cc_006e7e02:
        MOV EAX,dword ptr [EBP + -02ch]
    cameraNative006e79cc_006e7e05:
        INC EAX
    cameraNative006e79cc_006e7e06:
        MOV EDX,dword ptr [EBP + -028h]
    cameraNative006e79cc_006e7e09:
        MOV dword ptr [EBP + -02ch],EAX
    cameraNative006e79cc_006e7e0c:
        ADD dword ptr [EBP + -01ch],060h
    cameraNative006e79cc_006e7e10:
        CMP EAX,EDX
    cameraNative006e79cc_006e7e12:
        JL cameraNative006e79cc_006e7c65
    cameraNative006e79cc_006e7e18:
        JMP cameraNative006e79cc_006e7b60
    cameraNative006e79cc_006e7e1d:
        XOR EAX,EAX
    cameraNative006e79cc_006e7e1f:
        MOV EDI,dword ptr [EBP + -038h]
    cameraNative006e79cc_006e7e22:
        MOV ESI,dword ptr [EBP + -034h]
    cameraNative006e79cc_006e7e25:
        MOV EBX,dword ptr [EBP + -030h]
    cameraNative006e79cc_006e7e28:
        MOV ECX,dword ptr [EBP + -0ch]
    cameraNative006e79cc_006e7e2b:
        MOV dword ptr FS:[00h],ECX
    cameraNative006e79cc_006e7e32:
        MOV ESP,EBP
    cameraNative006e79cc_006e7e34:
        POP EBP
    cameraNative006e79cc_006e7e35:
        RET 04h
    cameraNative006e79cc_006e7e38:
        MOV EDX,dword ptr [EBP + -024h]
    cameraNative006e79cc_006e7e3b:
        LEA ECX,[EDX + 08h]
    cameraNative006e79cc_006e7e3e:
        LEA EBX,[EDX + 04h]
    cameraNative006e79cc_006e7e41:
        PUSH 08h
    cameraNative006e79cc_006e7e43:
        MOV EAX,dword ptr [EBP + -01ch]
    cameraNative006e79cc_006e7e46:
        PUSH EAX
    cameraNative006e79cc_006e7e47:
        PUSH 060h
    cameraNative006e79cc_006e7e49:
        PUSH 01h
    cameraNative006e79cc_006e7e4b:
        PUSH dword ptr [EDX + 04h]
    cameraNative006e79cc_006e7e4e:
        PUSH dword ptr [EDX + 0ch]
    cameraNative006e79cc_006e7e51:
        PUSH EBX
    cameraNative006e79cc_006e7e52:
        CALL cameraInsertArray
    cameraNative006e79cc_006e7e57:
        MOV dword ptr [EBP + -02ch],EAX
    cameraNative006e79cc_006e7e5a:
        TEST EAX,EAX
    cameraNative006e79cc_006e7e5c:
        JL cameraNative006e79cc_006e7b60
    cameraNative006e79cc_006e7e62:
        JMP cameraNative006e79cc_006e7c54
    cameraNative006e79cc_006e7e67:
        CMP dword ptr [EBP + 0ffffff44h],00h
    cameraNative006e79cc_006e7e6e:
        JLE cameraNative006e79cc_006e7e82
    cameraNative006e79cc_006e7e70:
        MOV dword ptr [EBP + 0ffffff48h],01h
    cameraNative006e79cc_006e7e7a:
        MOV EBX,dword ptr [EBP + 0ffffff4ch]
    cameraNative006e79cc_006e7e80:
        JMP cameraNative006e79cc_006e7ec2
    cameraNative006e79cc_006e7e82:
        MOV ESI,dword ptr [EBP + 0ffffff50h]
    cameraNative006e79cc_006e7e88:
        MOV EAX,dword ptr [ESI]
    cameraNative006e79cc_006e7e8a:
        MOV ECX,ESI
    cameraNative006e79cc_006e7e8c:
        PUSH 01h
    cameraNative006e79cc_006e7e8e:
        PUSH dword ptr [EBP + 0ffffff4ch]
    cameraNative006e79cc_006e7e94:
        CALL dword ptr [EAX + 020h]
    cameraNative006e79cc_006e7e97:
        MOV EBX,EAX
    cameraNative006e79cc_006e7e99:
        MOV EDX,dword ptr [ESI]
    cameraNative006e79cc_006e7e9b:
        MOV ECX,ESI
    cameraNative006e79cc_006e7e9d:
        PUSH EBX
    cameraNative006e79cc_006e7e9e:
        CALL dword ptr [EDX + 08h]
    cameraNative006e79cc_006e7ea1:
        TEST EBX,EBX
    cameraNative006e79cc_006e7ea3:
        JZ cameraNative006e79cc_006e7b3c
    cameraNative006e79cc_006e7ea9:
        MOV dword ptr [EBP + 0ffffff48h],01h
    cameraNative006e79cc_006e7eb3:
        SHR EAX,00h
    cameraNative006e79cc_006e7eb6:
        MOV dword ptr [EBP + 0ffffff44h],EAX
    cameraNative006e79cc_006e7ebc:
        MOV dword ptr [EBP + 0ffffff4ch],EBX
    cameraNative006e79cc_006e7ec2:
        MOV byte ptr [EBX],00h
    cameraNative006e79cc_006e7ec5:
        JMP cameraNative006e79cc_006e7b3c
    cameraNative006e79cc_006e7eca:
        MOV EDI,offset cameraEmptyText
    cameraNative006e79cc_006e7ecf:
        JMP cameraNative006e79cc_006e7ac5
    cameraNative006e79cc_006e7ed4:
        CALL cameraRequiredStrings
    cameraNative006e79cc_006e7ed9:
        MOV EDI,EAX
    cameraNative006e79cc_006e7edb:
        CMP EDI,dword ptr [EBP + 0ffffff50h]
    cameraNative006e79cc_006e7ee1:
        JZ cameraNative006e79cc_006e7a7e
    cameraNative006e79cc_006e7ee7:
        CMP dword ptr [EBP + 0ffffff4ch],00h
    cameraNative006e79cc_006e7eee:
        JZ cameraNative006e79cc_006e7f53
    cameraNative006e79cc_006e7ef0:
        MOV EDX,dword ptr [EDI]
    cameraNative006e79cc_006e7ef2:
        MOV ECX,EDI
    cameraNative006e79cc_006e7ef4:
        PUSH dword ptr [EBP + 0ffffff48h]
    cameraNative006e79cc_006e7efa:
        CALL dword ptr [EDX + 010h]
    cameraNative006e79cc_006e7efd:
        MOV ESI,EAX
    cameraNative006e79cc_006e7eff:
        MOV EDX,dword ptr [EDI]
    cameraNative006e79cc_006e7f01:
        MOV ECX,EDI
    cameraNative006e79cc_006e7f03:
        PUSH ESI
    cameraNative006e79cc_006e7f04:
        CALL dword ptr [EDX + 08h]
    cameraNative006e79cc_006e7f07:
        MOV EBX,EAX
    cameraNative006e79cc_006e7f09:
        TEST ESI,ESI
    cameraNative006e79cc_006e7f0b:
        JZ cameraNative006e79cc_006e7a7e
    cameraNative006e79cc_006e7f11:
        PUSH dword ptr [EBP + 0ffffff48h]
    cameraNative006e79cc_006e7f17:
        PUSH dword ptr [EBP + 0ffffff4ch]
    cameraNative006e79cc_006e7f1d:
        PUSH ESI
    cameraNative006e79cc_006e7f1e:
        CALL cameraCopyMemory
    cameraNative006e79cc_006e7f23:
        ADD ESP,0ch
    cameraNative006e79cc_006e7f26:
        MOV EAX,dword ptr [EBP + 0ffffff4ch]
    cameraNative006e79cc_006e7f2c:
        TEST EAX,EAX
    cameraNative006e79cc_006e7f2e:
        JZ cameraNative006e79cc_006e7f3c
    cameraNative006e79cc_006e7f30:
        MOV ECX,dword ptr [EBP + 0ffffff50h]
    cameraNative006e79cc_006e7f36:
        MOV EDX,dword ptr [ECX]
    cameraNative006e79cc_006e7f38:
        PUSH EAX
    cameraNative006e79cc_006e7f39:
        CALL dword ptr [EDX + 024h]
    cameraNative006e79cc_006e7f3c:
        MOV dword ptr [EBP + 0ffffff50h],EDI
    cameraNative006e79cc_006e7f42:
        MOV dword ptr [EBP + 0ffffff4ch],ESI
    cameraNative006e79cc_006e7f48:
        MOV dword ptr [EBP + 0ffffff44h],EBX
    cameraNative006e79cc_006e7f4e:
        JMP cameraNative006e79cc_006e7a7e
    cameraNative006e79cc_006e7f53:
        MOV dword ptr [EBP + 0ffffff50h],EDI
    cameraNative006e79cc_006e7f59:
        JMP cameraNative006e79cc_006e7a7e
    cameraNative006e79cc_006e7f5e:
        MOV ECX,offset cameraEmptyText
    cameraNative006e79cc_006e7f63:
        JMP cameraNative006e79cc_006e7a2c
    }
}
__declspec(naked) void cameraNative006e84d8() { //006e84d8
    __asm {
    cameraNative006e84d8_006e84d8:
        PUSH EBP
    cameraNative006e84d8_006e84d9:
        MOV EBP,ESP
    cameraNative006e84d8_006e84db:
        PUSH -01h
    cameraNative006e84d8_006e84dd:
        PUSH offset lrcTrackCameraHandler006e84d8
    cameraNative006e84d8_006e84e2:
        MOV EAX,FS:[00h]
    cameraNative006e84d8_006e84e8:
        PUSH EAX
    cameraNative006e84d8_006e84e9:
        MOV dword ptr FS:[00h],ESP
    cameraNative006e84d8_006e84f0:
        SUB ESP,0b0h
    cameraNative006e84d8_006e84f6:
        MOV dword ptr [EBP + -010h],ESP
    cameraNative006e84d8_006e84f9:
        MOV dword ptr [EBP + -038h],EDI
    cameraNative006e84d8_006e84fc:
        MOV dword ptr [EBP + -034h],ESI
    cameraNative006e84d8_006e84ff:
        MOV dword ptr [EBP + -030h],EBX
    cameraNative006e84d8_006e8502:
        MOV dword ptr [EBP + -018h],ECX
    cameraNative006e84d8_006e8505:
        MOV EAX,dword ptr [EBP + 08h]
    cameraNative006e84d8_006e8508:
        TEST EAX,EAX
    cameraNative006e84d8_006e850a:
        JZ cameraNative006e84d8_006e8929
    cameraNative006e84d8_006e8510:
        MOV EAX,dword ptr [EBP + 08h]
    cameraNative006e84d8_006e8513:
        MOV EDX,dword ptr [EAX + 088h]
    cameraNative006e84d8_006e8519:
        TEST EDX,EDX
    cameraNative006e84d8_006e851b:
        JZ cameraNative006e84d8_006e8929
    cameraNative006e84d8_006e8521:
        MOV EAX,ECX
    cameraNative006e84d8_006e8523:
        MOV ECX,dword ptr [EAX + 010h]
    cameraNative006e84d8_006e8526:
        TEST ECX,ECX
    cameraNative006e84d8_006e8528:
        JZ cameraNative006e84d8_006e8a6a
    cameraNative006e84d8_006e852e:
        CMP dword ptr [EAX + 0ch],00h
    cameraNative006e84d8_006e8532:
        JLE cameraNative006e84d8_006e8a6a
    cameraNative006e84d8_006e8538:
        PUSH ECX
    cameraNative006e84d8_006e8539:
        PUSH EDX
    cameraNative006e84d8_006e853a:
        CALL cameraCompareStrings
    cameraNative006e84d8_006e853f:
        ADD ESP,08h
    cameraNative006e84d8_006e8542:
        TEST EAX,EAX
    cameraNative006e84d8_006e8544:
        JNZ cameraNative006e84d8_006e8929
    cameraNative006e84d8_006e854a:
        LEA EAX,[EBP + 0ffffff44h]
    cameraNative006e84d8_006e8550:
        MOV ECX,dword ptr [stringAllocator]
    cameraNative006e84d8_006e8556:
        MOV EDX,00h
    cameraNative006e84d8_006e855b:
        MOV dword ptr [EBP + -054h],EAX
    cameraNative006e84d8_006e855e:
        MOV dword ptr [EBP + -050h],ECX
    cameraNative006e84d8_006e8561:
        MOV dword ptr [EBP + 0ffffff4ch],EDX
    cameraNative006e84d8_006e8567:
        MOV dword ptr [EBP + 0ffffff48h],EDX
    cameraNative006e84d8_006e856d:
        MOV dword ptr [EBP + 0ffffff44h],EDX
    cameraNative006e84d8_006e8573:
        MOV dword ptr [EBP + 0ffffff50h],ECX
    cameraNative006e84d8_006e8579:
        MOV dword ptr [EBP + -04h],00h
    cameraNative006e84d8_006e8580:
        CMP dword ptr [EBP + -050h],00h
    cameraNative006e84d8_006e8584:
        JZ cameraNative006e84d8_006e89e0
    cameraNative006e84d8_006e858a:
        MOV EAX,0bf800000h
    cameraNative006e84d8_006e858f:
        MOV ECX,dword ptr [scoreAllocator]
    cameraNative006e84d8_006e8595:
        MOV EDX,00h
    cameraNative006e84d8_006e859a:
        MOV dword ptr [EBP + 0ffffff60h],EAX
    cameraNative006e84d8_006e85a0:
        MOV dword ptr [EBP + 0ffffff64h],EAX
    cameraNative006e84d8_006e85a6:
        MOV dword ptr [EBP + -064h],EDX
    cameraNative006e84d8_006e85a9:
        MOV dword ptr [EBP + -068h],EDX
    cameraNative006e84d8_006e85ac:
        MOV dword ptr [EBP + -06ch],EDX
    cameraNative006e84d8_006e85af:
        MOV dword ptr [EBP + -060h],ECX
    cameraNative006e84d8_006e85b2:
        MOV dword ptr [EBP + -04h],01h
    cameraNative006e84d8_006e85b9:
        MOV EAX,dword ptr [EBP + -018h]
    cameraNative006e84d8_006e85bc:
        MOV EDI,dword ptr [EAX + 020h]
    cameraNative006e84d8_006e85bf:
        TEST EDI,EDI
    cameraNative006e84d8_006e85c1:
        JZ cameraNative006e84d8_006e89d6
    cameraNative006e84d8_006e85c7:
        CMP dword ptr [EAX + 01ch],00h
    cameraNative006e84d8_006e85cb:
        JLE cameraNative006e84d8_006e89d6
    cameraNative006e84d8_006e85d1:
        TEST EDI,EDI
    cameraNative006e84d8_006e85d3:
        JZ cameraNative006e84d8_006e8973
    cameraNative006e84d8_006e85d9:
        XOR EAX,EAX
    cameraNative006e84d8_006e85db:
        MOV DH,byte ptr [EDI]
    cameraNative006e84d8_006e85dd:
        MOV ECX,EDI
    cameraNative006e84d8_006e85df:
        TEST DH,DH
    cameraNative006e84d8_006e85e1:
        JZ cameraNative006e84d8_006e85eb
    cameraNative006e84d8_006e85e3:
        INC ECX
    cameraNative006e84d8_006e85e4:
        INC EAX
    cameraNative006e84d8_006e85e5:
        MOV DL,byte ptr [ECX]
    cameraNative006e84d8_006e85e7:
        TEST DL,DL
    cameraNative006e84d8_006e85e9:
        JNZ cameraNative006e84d8_006e85e3
    cameraNative006e84d8_006e85eb:
        MOV ESI,EAX
    cameraNative006e84d8_006e85ed:
        INC ESI
    cameraNative006e84d8_006e85ee:
        CMP ESI,dword ptr [EBP + 0ffffff44h]
    cameraNative006e84d8_006e85f4:
        JG cameraNative006e84d8_006e8604
    cameraNative006e84d8_006e85f6:
        MOV dword ptr [EBP + 0ffffff48h],ESI
    cameraNative006e84d8_006e85fc:
        MOV EBX,dword ptr [EBP + 0ffffff4ch]
    cameraNative006e84d8_006e8602:
        JMP cameraNative006e84d8_006e863d
    cameraNative006e84d8_006e8604:
        MOV ECX,dword ptr [EBP + 0ffffff50h]
    cameraNative006e84d8_006e860a:
        MOV EDX,dword ptr [ECX]
    cameraNative006e84d8_006e860c:
        MOV dword ptr [EBP + -024h],ECX
    cameraNative006e84d8_006e860f:
        PUSH ESI
    cameraNative006e84d8_006e8610:
        PUSH dword ptr [EBP + 0ffffff4ch]
    cameraNative006e84d8_006e8616:
        CALL dword ptr [EDX + 020h]
    cameraNative006e84d8_006e8619:
        MOV EBX,EAX
    cameraNative006e84d8_006e861b:
        MOV ECX,dword ptr [EBP + -024h]
    cameraNative006e84d8_006e861e:
        MOV EDX,dword ptr [ECX]
    cameraNative006e84d8_006e8620:
        PUSH EBX
    cameraNative006e84d8_006e8621:
        CALL dword ptr [EDX + 08h]
    cameraNative006e84d8_006e8624:
        TEST EBX,EBX
    cameraNative006e84d8_006e8626:
        JZ cameraNative006e84d8_006e8648
    cameraNative006e84d8_006e8628:
        MOV dword ptr [EBP + 0ffffff48h],ESI
    cameraNative006e84d8_006e862e:
        SHR EAX,00h
    cameraNative006e84d8_006e8631:
        MOV dword ptr [EBP + 0ffffff44h],EAX
    cameraNative006e84d8_006e8637:
        MOV dword ptr [EBP + 0ffffff4ch],EBX
    cameraNative006e84d8_006e863d:
        PUSH ESI
    cameraNative006e84d8_006e863e:
        PUSH EDI
    cameraNative006e84d8_006e863f:
        PUSH EBX
    cameraNative006e84d8_006e8640:
        CALL cameraCopyMemory
    cameraNative006e84d8_006e8645:
        ADD ESP,0ch
    cameraNative006e84d8_006e8648:
        MOV dword ptr [EBP + -070h],01h
    cameraNative006e84d8_006e864f:
        LEA EDX,[EBP + 0ffffff54h]
    cameraNative006e84d8_006e8655:
        MOV EAX,dword ptr [EBP + 08h]
    cameraNative006e84d8_006e8658:
        PUSH EAX
    cameraNative006e84d8_006e8659:
        MOV EBX,dword ptr [EBP + -018h]
    cameraNative006e84d8_006e865c:
        MOV ECX,dword ptr [EBX + 04h]
    cameraNative006e84d8_006e865f:
        PUSH EDX
    cameraNative006e84d8_006e8660:
        CALL cameraNative006e8a74
    cameraNative006e84d8_006e8665:
        MOVZX EAX,AL
    cameraNative006e84d8_006e8668:
        TEST EAX,EAX
    cameraNative006e84d8_006e866a:
        JNZ cameraNative006e84d8_006e86d0
    cameraNative006e84d8_006e866c:
        LEA EAX,[EBP + 0ffffff44h]
    cameraNative006e84d8_006e8672:
        MOV dword ptr [EBP + -03ch],EAX
    cameraNative006e84d8_006e8675:
        MOV dword ptr [EBP + -04h],06h
    cameraNative006e84d8_006e867c:
        MOV dword ptr [EBP + -04h],07h
    cameraNative006e84d8_006e8683:
        MOV dword ptr [EBP + -04h],06h
    cameraNative006e84d8_006e868a:
        MOV EAX,dword ptr [EBP + -064h]
    cameraNative006e84d8_006e868d:
        TEST EAX,EAX
    cameraNative006e84d8_006e868f:
        JZ cameraNative006e84d8_006e869a
    cameraNative006e84d8_006e8691:
        MOV ECX,dword ptr [EBP + -060h]
    cameraNative006e84d8_006e8694:
        MOV EDX,dword ptr [ECX]
    cameraNative006e84d8_006e8696:
        PUSH EAX
    cameraNative006e84d8_006e8697:
        CALL dword ptr [EDX + 024h]
    cameraNative006e84d8_006e869a:
        LEA EAX,[EBP + 0ffffff44h]
    cameraNative006e84d8_006e86a0:
        MOV dword ptr [EBP + -04ch],EAX
    cameraNative006e84d8_006e86a3:
        MOV dword ptr [EBP + -04h],08h
    cameraNative006e84d8_006e86aa:
        MOV dword ptr [EBP + -04h],0ffffffffh
    cameraNative006e84d8_006e86b1:
        MOV EAX,dword ptr [EBP + 0ffffff4ch]
    cameraNative006e84d8_006e86b7:
        TEST EAX,EAX
    cameraNative006e84d8_006e86b9:
        JZ cameraNative006e84d8_006e8929
    cameraNative006e84d8_006e86bf:
        MOV ECX,dword ptr [EBP + 0ffffff50h]
    cameraNative006e84d8_006e86c5:
        MOV EDX,dword ptr [ECX]
    cameraNative006e84d8_006e86c7:
        PUSH EAX
    cameraNative006e84d8_006e86c8:
        CALL dword ptr [EDX + 024h]
    cameraNative006e84d8_006e86cb:
        JMP cameraNative006e84d8_006e8929
    cameraNative006e84d8_006e86d0:
        MOV EAX,EBX
    cameraNative006e84d8_006e86d2:
        MOV EBX,dword ptr [EAX + 04h]
    cameraNative006e84d8_006e86d5:
        LEA EDX,[EBP + 0ffffff44h]
    cameraNative006e84d8_006e86db:
        MOV dword ptr [EBP + -024h],EBX
    cameraNative006e84d8_006e86de:
        MOV ECX,dword ptr [EBX + 04h]
    cameraNative006e84d8_006e86e1:
        LEA EAX,[ECX + 01h]
    cameraNative006e84d8_006e86e4:
        MOV dword ptr [EBP + -01ch],EDX
    cameraNative006e84d8_006e86e7:
        MOV EDX,dword ptr [EBX]
    cameraNative006e84d8_006e86e9:
        CMP EAX,EDX
    cameraNative006e84d8_006e86eb:
        MOV dword ptr [EBP + -02ch],ECX
    cameraNative006e84d8_006e86ee:
        JG cameraNative006e84d8_006e86f7
    cameraNative006e84d8_006e86f0:
        MOV EDX,EBX
    cameraNative006e84d8_006e86f2:
        MOV dword ptr [EDX + 04h],EAX
    cameraNative006e84d8_006e86f5:
        JMP cameraNative006e84d8_006e8760
    cameraNative006e84d8_006e86f7:
        ADD EDX,08h
    cameraNative006e84d8_006e86fa:
        CMP EAX,EDX
    cameraNative006e84d8_006e86fc:
        JG cameraNative006e84d8_006e8700
    cameraNative006e84d8_006e86fe:
        MOV EAX,EDX
    cameraNative006e84d8_006e8700:
        MOV EDX,EBX
    cameraNative006e84d8_006e8702:
        MOV EBX,dword ptr [EDX + 0ch]
    cameraNative006e84d8_006e8705:
        MOV EDI,dword ptr [EDX + 08h]
    cameraNative006e84d8_006e8708:
        LEA ESI,[EAX + EAX*01h]
    cameraNative006e84d8_006e870b:
        ADD ESI,ESI
    cameraNative006e84d8_006e870d:
        MOV dword ptr [EBP + -028h],EDI
    cameraNative006e84d8_006e8710:
        SUB ESI,EAX
    cameraNative006e84d8_006e8712:
        ADD ESI,ESI
    cameraNative006e84d8_006e8714:
        ADD ESI,ESI
    cameraNative006e84d8_006e8716:
        ADD ESI,ESI
    cameraNative006e84d8_006e8718:
        ADD ESI,ESI
    cameraNative006e84d8_006e871a:
        ADD ESI,ESI
    cameraNative006e84d8_006e871c:
        MOV EAX,dword ptr [EBX]
    cameraNative006e84d8_006e871e:
        MOV ECX,EBX
    cameraNative006e84d8_006e8720:
        PUSH ESI
    cameraNative006e84d8_006e8721:
        PUSH EDI
    cameraNative006e84d8_006e8722:
        CALL dword ptr [EAX + 01ch]
    cameraNative006e84d8_006e8725:
        MOV dword ptr [EBP + -02ch],EAX
    cameraNative006e84d8_006e8728:
        MOV EDX,dword ptr [EBX]
    cameraNative006e84d8_006e872a:
        MOV EAX,EDI
    cameraNative006e84d8_006e872c:
        MOV ECX,EBX
    cameraNative006e84d8_006e872e:
        PUSH EAX
    cameraNative006e84d8_006e872f:
        CALL dword ptr [EDX + 08h]
    cameraNative006e84d8_006e8732:
        MOV EDX,EAX
    cameraNative006e84d8_006e8734:
        MOV ECX,dword ptr [EBP + -02ch]
    cameraNative006e84d8_006e8737:
        MOVZX ECX,CL
    cameraNative006e84d8_006e873a:
        TEST ECX,ECX
    cameraNative006e84d8_006e873c:
        JZ cameraNative006e84d8_006e8944
    cameraNative006e84d8_006e8742:
        MOV ESI,dword ptr [EBP + -024h]
    cameraNative006e84d8_006e8745:
        MOV EBX,dword ptr [ESI + 04h]
    cameraNative006e84d8_006e8748:
        MOV EAX,0aaaaaaabh
    cameraNative006e84d8_006e874d:
        MUL EDX
    cameraNative006e84d8_006e874f:
        SHR EDX,06h
    cameraNative006e84d8_006e8752:
        MOV dword ptr [EBP + -02ch],EBX
    cameraNative006e84d8_006e8755:
        MOV dword ptr [ESI],EDX
    cameraNative006e84d8_006e8757:
        MOV dword ptr [ESI + 08h],ECX
    cameraNative006e84d8_006e875a:
        LEA ECX,[EBX + 01h]
    cameraNative006e84d8_006e875d:
        MOV dword ptr [ESI + 04h],ECX
    cameraNative006e84d8_006e8760:
        MOV EAX,dword ptr [EBP + -02ch]
    cameraNative006e84d8_006e8763:
        LEA EDX,[EAX + 01h]
    cameraNative006e84d8_006e8766:
        CMP EAX,EDX
    cameraNative006e84d8_006e8768:
        MOV dword ptr [EBP + -028h],EDX
    cameraNative006e84d8_006e876b:
        JGE cameraNative006e84d8_006e866c
    cameraNative006e84d8_006e8771:
        MOV EAX,dword ptr [EBP + -02ch]
    cameraNative006e84d8_006e8774:
        LEA EDX,[EAX + EAX*01h]
    cameraNative006e84d8_006e8777:
        ADD EDX,EDX
    cameraNative006e84d8_006e8779:
        SUB EDX,EAX
    cameraNative006e84d8_006e877b:
        ADD EDX,EDX
    cameraNative006e84d8_006e877d:
        ADD EDX,EDX
    cameraNative006e84d8_006e877f:
        MOV dword ptr [EBP + -014h],EDX
    cameraNative006e84d8_006e8782:
        LEA EAX,[EDX + EDX*01h]
    cameraNative006e84d8_006e8785:
        ADD EAX,EAX
    cameraNative006e84d8_006e8787:
        ADD EAX,EAX
    cameraNative006e84d8_006e8789:
        MOV ECX,dword ptr [EBP + -024h]
    cameraNative006e84d8_006e878c:
        MOV EBX,dword ptr [ECX + 08h]
    cameraNative006e84d8_006e878f:
        MOV dword ptr [EBP + -018h],EBX
    cameraNative006e84d8_006e8792:
        ADD EAX,EBX
    cameraNative006e84d8_006e8794:
        JZ cameraNative006e84d8_006e890e
    cameraNative006e84d8_006e879a:
        MOV dword ptr [EBP + -04h],02h
    cameraNative006e84d8_006e87a1:
        MOV dword ptr [EBP + -044h],EAX
    cameraNative006e84d8_006e87a4:
        MOV EDI,dword ptr [EBP + -01ch]
    cameraNative006e84d8_006e87a7:
        MOV EDX,EBX
    cameraNative006e84d8_006e87a9:
        MOV dword ptr [EBP + -040h],EDI
    cameraNative006e84d8_006e87ac:
        MOV ESI,dword ptr [EDI + 0ch]
    cameraNative006e84d8_006e87af:
        MOV EBX,dword ptr [EBP + -014h]
    cameraNative006e84d8_006e87b2:
        MOV dword ptr [EDX + EBX*08h + 0ch],ESI
    cameraNative006e84d8_006e87b6:
        XOR EAX,EAX
    cameraNative006e84d8_006e87b8:
        MOV dword ptr [EDX + EBX*08h + 04h],EAX
    cameraNative006e84d8_006e87bc:
        MOV dword ptr [EDX + EBX*08h],EAX
    cameraNative006e84d8_006e87bf:
        MOV EAX,dword ptr [EDI + 04h]
    cameraNative006e84d8_006e87c2:
        TEST EAX,EAX
    cameraNative006e84d8_006e87c4:
        JNZ cameraNative006e84d8_006e87d7
    cameraNative006e84d8_006e87c6:
        XOR EBX,EBX
    cameraNative006e84d8_006e87c8:
        MOV ECX,dword ptr [EBP + -014h]
    cameraNative006e84d8_006e87cb:
        MOV dword ptr [EDX + ECX*08h + 08h],00h
    cameraNative006e84d8_006e87d3:
        XOR EAX,EAX
    cameraNative006e84d8_006e87d5:
        JMP cameraNative006e84d8_006e87fb
    cameraNative006e84d8_006e87d7:
        MOV EDX,dword ptr [ESI]
    cameraNative006e84d8_006e87d9:
        MOV ECX,ESI
    cameraNative006e84d8_006e87db:
        PUSH EAX
    cameraNative006e84d8_006e87dc:
        CALL dword ptr [EDX + 010h]
    cameraNative006e84d8_006e87df:
        MOV EBX,EAX
    cameraNative006e84d8_006e87e1:
        MOV EDX,dword ptr [ESI]
    cameraNative006e84d8_006e87e3:
        MOV ECX,ESI
    cameraNative006e84d8_006e87e5:
        PUSH EBX
    cameraNative006e84d8_006e87e6:
        CALL dword ptr [EDX + 08h]
    cameraNative006e84d8_006e87e9:
        MOV EDX,dword ptr [EBP + -018h]
    cameraNative006e84d8_006e87ec:
        MOV ECX,dword ptr [EBP + -014h]
    cameraNative006e84d8_006e87ef:
        TEST EBX,EBX
    cameraNative006e84d8_006e87f1:
        MOV dword ptr [EDX + ECX*08h + 08h],EBX
    cameraNative006e84d8_006e87f5:
        JZ cameraNative006e84d8_006e8812
    cameraNative006e84d8_006e87fb:
        MOV ESI,dword ptr [EDI + 04h]
    cameraNative006e84d8_006e87fe:
        MOV dword ptr [EDX + ECX*08h + 04h],ESI
    cameraNative006e84d8_006e8802:
        MOV dword ptr [EDX + ECX*08h],EAX
    cameraNative006e84d8_006e8805:
        PUSH ESI
    cameraNative006e84d8_006e8806:
        PUSH dword ptr [EDI + 08h]
    cameraNative006e84d8_006e8809:
        PUSH EBX
    cameraNative006e84d8_006e880a:
        CALL cameraCopyMemory
    cameraNative006e84d8_006e880f:
        ADD ESP,0ch
    cameraNative006e84d8_006e8812:
        MOV dword ptr [EBP + -04h],03h
    cameraNative006e84d8_006e8819:
        MOV ESI,dword ptr [EBP + -040h]
    cameraNative006e84d8_006e881c:
        MOV EBX,dword ptr [ESI + 010h]
    cameraNative006e84d8_006e881f:
        MOV EAX,dword ptr [EBP + -018h]
    cameraNative006e84d8_006e8822:
        MOV EDX,dword ptr [EBP + -014h]
    cameraNative006e84d8_006e8825:
        MOV dword ptr [EAX + EDX*08h + 010h],EBX
    cameraNative006e84d8_006e8829:
        MOV ECX,dword ptr [ESI + 014h]
    cameraNative006e84d8_006e882c:
        MOV dword ptr [EAX + EDX*08h + 014h],ECX
    cameraNative006e84d8_006e8830:
        MOV EDI,dword ptr [ESI + 018h]
    cameraNative006e84d8_006e8833:
        MOV dword ptr [EAX + EDX*08h + 018h],EDI
    cameraNative006e84d8_006e8837:
        MOV ECX,dword ptr [ESI + 01ch]
    cameraNative006e84d8_006e883a:
        XOR EDI,EDI
    cameraNative006e84d8_006e883c:
        MOV dword ptr [EAX + EDX*08h + 01ch],ECX
    cameraNative006e84d8_006e8840:
        MOV ECX,dword ptr [ESI + 020h]
    cameraNative006e84d8_006e8843:
        MOV dword ptr [EAX + EDX*08h + 020h],ECX
    cameraNative006e84d8_006e8847:
        MOV ECX,dword ptr [ESI + 024h]
    cameraNative006e84d8_006e884a:
        MOV dword ptr [EAX + EDX*08h + 024h],ECX
    cameraNative006e84d8_006e884e:
        MOV ECX,dword ptr [ESI + 028h]
    cameraNative006e84d8_006e8851:
        MOV dword ptr [EAX + EDX*08h + 028h],ECX
    cameraNative006e84d8_006e8855:
        MOV ECX,dword ptr [ESI + 02ch]
    cameraNative006e84d8_006e8858:
        MOV dword ptr [EAX + EDX*08h + 02ch],ECX
    cameraNative006e84d8_006e885c:
        MOV ECX,dword ptr [ESI + 030h]
    cameraNative006e84d8_006e885f:
        MOV dword ptr [EAX + EDX*08h + 030h],ECX
    cameraNative006e84d8_006e8863:
        MOV ECX,dword ptr [ESI + 034h]
    cameraNative006e84d8_006e8866:
        MOV dword ptr [EAX + EDX*08h + 034h],ECX
    cameraNative006e84d8_006e886a:
        MOV ECX,dword ptr [ESI + 038h]
    cameraNative006e84d8_006e886d:
        MOV dword ptr [EAX + EDX*08h + 038h],ECX
    cameraNative006e84d8_006e8871:
        MOV ECX,dword ptr [ESI + 03ch]
    cameraNative006e84d8_006e8874:
        MOV dword ptr [EAX + EDX*08h + 03ch],ECX
    cameraNative006e84d8_006e8878:
        MOV ECX,dword ptr [ESI + 040h]
    cameraNative006e84d8_006e887b:
        MOV dword ptr [EAX + EDX*08h + 040h],ECX
    cameraNative006e84d8_006e887f:
        MOV ECX,dword ptr [ESI + 044h]
    cameraNative006e84d8_006e8882:
        MOV dword ptr [EAX + EDX*08h + 044h],ECX
    cameraNative006e84d8_006e8886:
        MOV ECX,dword ptr [ESI + 048h]
    cameraNative006e84d8_006e8889:
        MOV dword ptr [EAX + EDX*08h + 048h],ECX
    cameraNative006e84d8_006e888d:
        MOV ESI,dword ptr [EBP + -040h]
    cameraNative006e84d8_006e8890:
        MOV ECX,dword ptr [ESI + 04ch]
    cameraNative006e84d8_006e8893:
        MOV dword ptr [EAX + EDX*08h + 04ch],ECX
    cameraNative006e84d8_006e8897:
        MOV EBX,dword ptr [ESI + 05ch]
    cameraNative006e84d8_006e889a:
        MOV dword ptr [EAX + EDX*08h + 05ch],EBX
    cameraNative006e84d8_006e889e:
        MOV dword ptr [EAX + EDX*08h + 054h],EDI
    cameraNative006e84d8_006e88a2:
        MOV dword ptr [EAX + EDX*08h + 050h],EDI
    cameraNative006e84d8_006e88a6:
        MOV EAX,dword ptr [ESI + 054h]
    cameraNative006e84d8_006e88a9:
        TEST EAX,EAX
    cameraNative006e84d8_006e88ab:
        JNZ cameraNative006e84d8_006e88c4
    cameraNative006e84d8_006e88ad:
        XOR EAX,EAX
    cameraNative006e84d8_006e88af:
        MOV EDX,dword ptr [EBP + -018h]
    cameraNative006e84d8_006e88b2:
        MOV ECX,dword ptr [EBP + -014h]
    cameraNative006e84d8_006e88b5:
        MOV dword ptr [EBP + -020h],EAX
    cameraNative006e84d8_006e88b8:
        XOR EAX,EAX
    cameraNative006e84d8_006e88ba:
        MOV dword ptr [EDX + ECX*08h + 058h],00h
    cameraNative006e84d8_006e88c2:
        JMP cameraNative006e84d8_006e88ec
    cameraNative006e84d8_006e88c4:
        ADD EAX,EAX
    cameraNative006e84d8_006e88c6:
        ADD EAX,EAX
    cameraNative006e84d8_006e88c8:
        MOV EDX,dword ptr [EBX]
    cameraNative006e84d8_006e88ca:
        PUSH EAX
    cameraNative006e84d8_006e88cb:
        MOV ECX,EBX
    cameraNative006e84d8_006e88cd:
        CALL dword ptr [EDX + 010h]
    cameraNative006e84d8_006e88d0:
        MOV dword ptr [EBP + -020h],EAX
    cameraNative006e84d8_006e88d3:
        MOV EDX,dword ptr [EBX]
    cameraNative006e84d8_006e88d5:
        MOV ECX,EBX
    cameraNative006e84d8_006e88d7:
        PUSH EAX
    cameraNative006e84d8_006e88d8:
        CALL dword ptr [EDX + 08h]
    cameraNative006e84d8_006e88db:
        MOV EBX,dword ptr [EBP + -020h]
    cameraNative006e84d8_006e88de:
        MOV EDX,dword ptr [EBP + -018h]
    cameraNative006e84d8_006e88e1:
        MOV ECX,dword ptr [EBP + -014h]
    cameraNative006e84d8_006e88e4:
        MOV dword ptr [EDX + ECX*08h + 058h],EBX
    cameraNative006e84d8_006e88e8:
        TEST EBX,EBX
    cameraNative006e84d8_006e88ea:
        JZ cameraNative006e84d8_006e890e
    cameraNative006e84d8_006e88ec:
        MOV EBX,dword ptr [ESI + 054h]
    cameraNative006e84d8_006e88ef:
        MOV dword ptr [EDX + ECX*08h + 054h],EBX
    cameraNative006e84d8_006e88f3:
        SHR EAX,02h
    cameraNative006e84d8_006e88f6:
        ADD EBX,EBX
    cameraNative006e84d8_006e88f8:
        MOV dword ptr [EDX + ECX*08h + 050h],EAX
    cameraNative006e84d8_006e88fc:
        ADD EBX,EBX
    cameraNative006e84d8_006e88fe:
        MOV EAX,dword ptr [EBP + -020h]
    cameraNative006e84d8_006e8901:
        PUSH EBX
    cameraNative006e84d8_006e8902:
        PUSH dword ptr [ESI + 058h]
    cameraNative006e84d8_006e8905:
        PUSH EAX
    cameraNative006e84d8_006e8906:
        CALL cameraCopyMemory
    cameraNative006e84d8_006e890b:
        ADD ESP,0ch
    cameraNative006e84d8_006e890e:
        MOV EAX,dword ptr [EBP + -02ch]
    cameraNative006e84d8_006e8911:
        INC EAX
    cameraNative006e84d8_006e8912:
        MOV EDX,dword ptr [EBP + -028h]
    cameraNative006e84d8_006e8915:
        MOV dword ptr [EBP + -02ch],EAX
    cameraNative006e84d8_006e8918:
        ADD dword ptr [EBP + -01ch],060h
    cameraNative006e84d8_006e891c:
        CMP EAX,EDX
    cameraNative006e84d8_006e891e:
        JL cameraNative006e84d8_006e8771
    cameraNative006e84d8_006e8924:
        JMP cameraNative006e84d8_006e866c
    cameraNative006e84d8_006e8929:
        XOR EAX,EAX
    cameraNative006e84d8_006e892b:
        MOV EDI,dword ptr [EBP + -038h]
    cameraNative006e84d8_006e892e:
        MOV ESI,dword ptr [EBP + -034h]
    cameraNative006e84d8_006e8931:
        MOV EBX,dword ptr [EBP + -030h]
    cameraNative006e84d8_006e8934:
        MOV ECX,dword ptr [EBP + -0ch]
    cameraNative006e84d8_006e8937:
        MOV dword ptr FS:[00h],ECX
    cameraNative006e84d8_006e893e:
        MOV ESP,EBP
    cameraNative006e84d8_006e8940:
        POP EBP
    cameraNative006e84d8_006e8941:
        RET 04h
    cameraNative006e84d8_006e8944:
        MOV EDX,dword ptr [EBP + -024h]
    cameraNative006e84d8_006e8947:
        LEA ECX,[EDX + 08h]
    cameraNative006e84d8_006e894a:
        LEA EBX,[EDX + 04h]
    cameraNative006e84d8_006e894d:
        PUSH 08h
    cameraNative006e84d8_006e894f:
        MOV EAX,dword ptr [EBP + -01ch]
    cameraNative006e84d8_006e8952:
        PUSH EAX
    cameraNative006e84d8_006e8953:
        PUSH 060h
    cameraNative006e84d8_006e8955:
        PUSH 01h
    cameraNative006e84d8_006e8957:
        PUSH dword ptr [EDX + 04h]
    cameraNative006e84d8_006e895a:
        PUSH dword ptr [EDX + 0ch]
    cameraNative006e84d8_006e895d:
        PUSH EBX
    cameraNative006e84d8_006e895e:
        CALL cameraInsertArray
    cameraNative006e84d8_006e8963:
        MOV dword ptr [EBP + -02ch],EAX
    cameraNative006e84d8_006e8966:
        TEST EAX,EAX
    cameraNative006e84d8_006e8968:
        JL cameraNative006e84d8_006e866c
    cameraNative006e84d8_006e896e:
        JMP cameraNative006e84d8_006e8760
    cameraNative006e84d8_006e8973:
        CMP dword ptr [EBP + 0ffffff44h],00h
    cameraNative006e84d8_006e897a:
        JLE cameraNative006e84d8_006e898e
    cameraNative006e84d8_006e897c:
        MOV dword ptr [EBP + 0ffffff48h],01h
    cameraNative006e84d8_006e8986:
        MOV EBX,dword ptr [EBP + 0ffffff4ch]
    cameraNative006e84d8_006e898c:
        JMP cameraNative006e84d8_006e89ce
    cameraNative006e84d8_006e898e:
        MOV ESI,dword ptr [EBP + 0ffffff50h]
    cameraNative006e84d8_006e8994:
        MOV EAX,dword ptr [ESI]
    cameraNative006e84d8_006e8996:
        MOV ECX,ESI
    cameraNative006e84d8_006e8998:
        PUSH 01h
    cameraNative006e84d8_006e899a:
        PUSH dword ptr [EBP + 0ffffff4ch]
    cameraNative006e84d8_006e89a0:
        CALL dword ptr [EAX + 020h]
    cameraNative006e84d8_006e89a3:
        MOV EBX,EAX
    cameraNative006e84d8_006e89a5:
        MOV EDX,dword ptr [ESI]
    cameraNative006e84d8_006e89a7:
        MOV ECX,ESI
    cameraNative006e84d8_006e89a9:
        PUSH EBX
    cameraNative006e84d8_006e89aa:
        CALL dword ptr [EDX + 08h]
    cameraNative006e84d8_006e89ad:
        TEST EBX,EBX
    cameraNative006e84d8_006e89af:
        JZ cameraNative006e84d8_006e8648
    cameraNative006e84d8_006e89b5:
        MOV dword ptr [EBP + 0ffffff48h],01h
    cameraNative006e84d8_006e89bf:
        SHR EAX,00h
    cameraNative006e84d8_006e89c2:
        MOV dword ptr [EBP + 0ffffff44h],EAX
    cameraNative006e84d8_006e89c8:
        MOV dword ptr [EBP + 0ffffff4ch],EBX
    cameraNative006e84d8_006e89ce:
        MOV byte ptr [EBX],00h
    cameraNative006e84d8_006e89d1:
        JMP cameraNative006e84d8_006e8648
    cameraNative006e84d8_006e89d6:
        MOV EDI,offset cameraEmptyText
    cameraNative006e84d8_006e89db:
        JMP cameraNative006e84d8_006e85d1
    cameraNative006e84d8_006e89e0:
        CALL cameraRequiredStrings
    cameraNative006e84d8_006e89e5:
        MOV EDI,EAX
    cameraNative006e84d8_006e89e7:
        CMP EDI,dword ptr [EBP + 0ffffff50h]
    cameraNative006e84d8_006e89ed:
        JZ cameraNative006e84d8_006e858a
    cameraNative006e84d8_006e89f3:
        CMP dword ptr [EBP + 0ffffff4ch],00h
    cameraNative006e84d8_006e89fa:
        JZ cameraNative006e84d8_006e8a5f
    cameraNative006e84d8_006e89fc:
        MOV EDX,dword ptr [EDI]
    cameraNative006e84d8_006e89fe:
        MOV ECX,EDI
    cameraNative006e84d8_006e8a00:
        PUSH dword ptr [EBP + 0ffffff48h]
    cameraNative006e84d8_006e8a06:
        CALL dword ptr [EDX + 010h]
    cameraNative006e84d8_006e8a09:
        MOV ESI,EAX
    cameraNative006e84d8_006e8a0b:
        MOV EDX,dword ptr [EDI]
    cameraNative006e84d8_006e8a0d:
        MOV ECX,EDI
    cameraNative006e84d8_006e8a0f:
        PUSH ESI
    cameraNative006e84d8_006e8a10:
        CALL dword ptr [EDX + 08h]
    cameraNative006e84d8_006e8a13:
        MOV EBX,EAX
    cameraNative006e84d8_006e8a15:
        TEST ESI,ESI
    cameraNative006e84d8_006e8a17:
        JZ cameraNative006e84d8_006e858a
    cameraNative006e84d8_006e8a1d:
        PUSH dword ptr [EBP + 0ffffff48h]
    cameraNative006e84d8_006e8a23:
        PUSH dword ptr [EBP + 0ffffff4ch]
    cameraNative006e84d8_006e8a29:
        PUSH ESI
    cameraNative006e84d8_006e8a2a:
        CALL cameraCopyMemory
    cameraNative006e84d8_006e8a2f:
        ADD ESP,0ch
    cameraNative006e84d8_006e8a32:
        MOV EAX,dword ptr [EBP + 0ffffff4ch]
    cameraNative006e84d8_006e8a38:
        TEST EAX,EAX
    cameraNative006e84d8_006e8a3a:
        JZ cameraNative006e84d8_006e8a48
    cameraNative006e84d8_006e8a3c:
        MOV ECX,dword ptr [EBP + 0ffffff50h]
    cameraNative006e84d8_006e8a42:
        MOV EDX,dword ptr [ECX]
    cameraNative006e84d8_006e8a44:
        PUSH EAX
    cameraNative006e84d8_006e8a45:
        CALL dword ptr [EDX + 024h]
    cameraNative006e84d8_006e8a48:
        MOV dword ptr [EBP + 0ffffff50h],EDI
    cameraNative006e84d8_006e8a4e:
        MOV dword ptr [EBP + 0ffffff4ch],ESI
    cameraNative006e84d8_006e8a54:
        MOV dword ptr [EBP + 0ffffff44h],EBX
    cameraNative006e84d8_006e8a5a:
        JMP cameraNative006e84d8_006e858a
    cameraNative006e84d8_006e8a5f:
        MOV dword ptr [EBP + 0ffffff50h],EDI
    cameraNative006e84d8_006e8a65:
        JMP cameraNative006e84d8_006e858a
    cameraNative006e84d8_006e8a6a:
        MOV ECX,offset cameraEmptyText
    cameraNative006e84d8_006e8a6f:
        JMP cameraNative006e84d8_006e8538
    }
}
__declspec(naked) void cameraNative006f05d0() { //006f05d0
    __asm {
    cameraNative006f05d0_006f05d0:
        PUSH EBP
    cameraNative006f05d0_006f05d1:
        MOV EBP,ESP
    cameraNative006f05d0_006f05d3:
        PUSH -01h
    cameraNative006f05d0_006f05d5:
        PUSH offset lrcTrackCameraHandler006f05d0
    cameraNative006f05d0_006f05da:
        MOV EAX,FS:[00h]
    cameraNative006f05d0_006f05e0:
        PUSH EAX
    cameraNative006f05d0_006f05e1:
        MOV dword ptr FS:[00h],ESP
    cameraNative006f05d0_006f05e8:
        SUB ESP,0b4h
    cameraNative006f05d0_006f05ee:
        MOV dword ptr [EBP + -010h],ESP
    cameraNative006f05d0_006f05f1:
        MOV dword ptr [EBP + -038h],EDI
    cameraNative006f05d0_006f05f4:
        MOV dword ptr [EBP + -034h],ESI
    cameraNative006f05d0_006f05f7:
        MOV dword ptr [EBP + -030h],EBX
    cameraNative006f05d0_006f05fa:
        MOV dword ptr [EBP + -024h],ECX
    cameraNative006f05d0_006f05fd:
        LEA EAX,[EBP + 0ffffff40h]
    cameraNative006f05d0_006f0603:
        MOV EDX,00h
    cameraNative006f05d0_006f0608:
        MOV dword ptr [EBP + -060h],EAX
    cameraNative006f05d0_006f060b:
        MOV EAX,[stringAllocator]
    cameraNative006f05d0_006f0610:
        MOV dword ptr [EBP + -05ch],EAX
    cameraNative006f05d0_006f0613:
        MOV dword ptr [EBP + 0ffffff48h],EDX
    cameraNative006f05d0_006f0619:
        MOV dword ptr [EBP + 0ffffff44h],EDX
    cameraNative006f05d0_006f061f:
        MOV dword ptr [EBP + 0ffffff40h],EDX
    cameraNative006f05d0_006f0625:
        MOV dword ptr [EBP + 0ffffff4ch],EAX
    cameraNative006f05d0_006f062b:
        MOV dword ptr [EBP + -04h],00h
    cameraNative006f05d0_006f0632:
        CMP dword ptr [EBP + -05ch],00h
    cameraNative006f05d0_006f0636:
        JZ cameraNative006f05d0_006f0a4b
    cameraNative006f05d0_006f063c:
        MOV EAX,0bf800000h
    cameraNative006f05d0_006f0641:
        MOV ECX,dword ptr [scoreAllocator]
    cameraNative006f05d0_006f0647:
        MOV EDX,00h
    cameraNative006f05d0_006f064c:
        MOV dword ptr [EBP + 0ffffff5ch],EAX
    cameraNative006f05d0_006f0652:
        MOV dword ptr [EBP + 0ffffff60h],EAX
    cameraNative006f05d0_006f0658:
        MOV dword ptr [EBP + -068h],EDX
    cameraNative006f05d0_006f065b:
        MOV dword ptr [EBP + -06ch],EDX
    cameraNative006f05d0_006f065e:
        MOV dword ptr [EBP + -070h],EDX
    cameraNative006f05d0_006f0661:
        MOV dword ptr [EBP + -064h],ECX
    cameraNative006f05d0_006f0664:
        MOV dword ptr [EBP + -04h],01h
    cameraNative006f05d0_006f066b:
        MOV EAX,offset cameraAnywhereText
    cameraNative006f05d0_006f0670:
        TEST EAX,EAX
    cameraNative006f05d0_006f0672:
        JZ cameraNative006f05d0_006f09e8
    cameraNative006f05d0_006f0678:
        MOV EAX,dword ptr [EBP + 0ffffff40h]
    cameraNative006f05d0_006f067e:
        CMP EAX,09h
    cameraNative006f05d0_006f0681:
        JL cameraNative006f05d0_006f0695
    cameraNative006f05d0_006f0683:
        MOV dword ptr [EBP + 0ffffff44h],09h
    cameraNative006f05d0_006f068d:
        MOV EBX,dword ptr [EBP + 0ffffff48h]
    cameraNative006f05d0_006f0693:
        JMP cameraNative006f05d0_006f06d1
    cameraNative006f05d0_006f0695:
        MOV ESI,dword ptr [EBP + 0ffffff4ch]
    cameraNative006f05d0_006f069b:
        MOV EAX,dword ptr [ESI]
    cameraNative006f05d0_006f069d:
        MOV ECX,ESI
    cameraNative006f05d0_006f069f:
        PUSH 09h
    cameraNative006f05d0_006f06a1:
        PUSH dword ptr [EBP + 0ffffff48h]
    cameraNative006f05d0_006f06a7:
        CALL dword ptr [EAX + 020h]
    cameraNative006f05d0_006f06aa:
        MOV EBX,EAX
    cameraNative006f05d0_006f06ac:
        MOV EDX,dword ptr [ESI]
    cameraNative006f05d0_006f06ae:
        MOV ECX,ESI
    cameraNative006f05d0_006f06b0:
        PUSH EBX
    cameraNative006f05d0_006f06b1:
        CALL dword ptr [EDX + 08h]
    cameraNative006f05d0_006f06b4:
        TEST EBX,EBX
    cameraNative006f05d0_006f06b6:
        JZ cameraNative006f05d0_006f06e7
    cameraNative006f05d0_006f06b8:
        MOV dword ptr [EBP + 0ffffff44h],09h
    cameraNative006f05d0_006f06c2:
        SHR EAX,00h
    cameraNative006f05d0_006f06c5:
        MOV dword ptr [EBP + 0ffffff40h],EAX
    cameraNative006f05d0_006f06cb:
        MOV dword ptr [EBP + 0ffffff48h],EBX
    cameraNative006f05d0_006f06d1:
        MOV EDX,offset cameraAnywhereText
    cameraNative006f05d0_006f06d6:
        MOV ESI,dword ptr [EDX]
    cameraNative006f05d0_006f06d8:
        MOV EDI,dword ptr [EDX + 04h]
    cameraNative006f05d0_006f06db:
        MOV dword ptr [EBX],ESI
    cameraNative006f05d0_006f06dd:
        MOVZX ECX,byte ptr [EDX + 08h]
    cameraNative006f05d0_006f06e1:
        MOV dword ptr [EBX + 04h],EDI
    cameraNative006f05d0_006f06e4:
        MOV byte ptr [EBX + 08h],CL
    cameraNative006f05d0_006f06e7:
        MOV dword ptr [EBP + -074h],02h
    cameraNative006f05d0_006f06ee:
        LEA EAX,[EBP + 0ffffff40h]
    cameraNative006f05d0_006f06f4:
        MOV ECX,dword ptr [EBP + -024h]
    cameraNative006f05d0_006f06f7:
        MOV dword ptr [EBP + -01ch],EAX
    cameraNative006f05d0_006f06fa:
        MOV EDX,dword ptr [ECX + 04h]
    cameraNative006f05d0_006f06fd:
        LEA EAX,[EDX + 01h]
    cameraNative006f05d0_006f0700:
        MOV dword ptr [EBP + -02ch],EDX
    cameraNative006f05d0_006f0703:
        MOV EDX,dword ptr [ECX]
    cameraNative006f05d0_006f0705:
        CMP EAX,EDX
    cameraNative006f05d0_006f0707:
        JG cameraNative006f05d0_006f0710
    cameraNative006f05d0_006f0709:
        MOV EDX,ECX
    cameraNative006f05d0_006f070b:
        MOV dword ptr [EDX + 04h],EAX
    cameraNative006f05d0_006f070e:
        JMP cameraNative006f05d0_006f0776
    cameraNative006f05d0_006f0710:
        ADD EDX,08h
    cameraNative006f05d0_006f0713:
        CMP EAX,EDX
    cameraNative006f05d0_006f0715:
        JG cameraNative006f05d0_006f0719
    cameraNative006f05d0_006f0717:
        MOV EAX,EDX
    cameraNative006f05d0_006f0719:
        MOV EDX,ECX
    cameraNative006f05d0_006f071b:
        MOV EBX,dword ptr [EDX + 0ch]
    cameraNative006f05d0_006f071e:
        MOV EDI,dword ptr [EDX + 08h]
    cameraNative006f05d0_006f0721:
        LEA ESI,[EAX + EAX*01h]
    cameraNative006f05d0_006f0724:
        ADD ESI,ESI
    cameraNative006f05d0_006f0726:
        MOV dword ptr [EBP + -028h],EDI
    cameraNative006f05d0_006f0729:
        SUB ESI,EAX
    cameraNative006f05d0_006f072b:
        ADD ESI,ESI
    cameraNative006f05d0_006f072d:
        ADD ESI,ESI
    cameraNative006f05d0_006f072f:
        ADD ESI,ESI
    cameraNative006f05d0_006f0731:
        ADD ESI,ESI
    cameraNative006f05d0_006f0733:
        ADD ESI,ESI
    cameraNative006f05d0_006f0735:
        MOV EAX,dword ptr [EBX]
    cameraNative006f05d0_006f0737:
        MOV ECX,EBX
    cameraNative006f05d0_006f0739:
        PUSH ESI
    cameraNative006f05d0_006f073a:
        PUSH EDI
    cameraNative006f05d0_006f073b:
        CALL dword ptr [EAX + 01ch]
    cameraNative006f05d0_006f073e:
        MOV dword ptr [EBP + -02ch],EAX
    cameraNative006f05d0_006f0741:
        MOV EDX,dword ptr [EBX]
    cameraNative006f05d0_006f0743:
        MOV EAX,EDI
    cameraNative006f05d0_006f0745:
        MOV ECX,EBX
    cameraNative006f05d0_006f0747:
        PUSH EAX
    cameraNative006f05d0_006f0748:
        CALL dword ptr [EDX + 08h]
    cameraNative006f05d0_006f074b:
        MOV EDX,EAX
    cameraNative006f05d0_006f074d:
        MOV ECX,dword ptr [EBP + -02ch]
    cameraNative006f05d0_006f0750:
        MOVZX ECX,CL
    cameraNative006f05d0_006f0753:
        TEST ECX,ECX
    cameraNative006f05d0_006f0755:
        JZ cameraNative006f05d0_006f09b9
    cameraNative006f05d0_006f075b:
        MOV EBX,dword ptr [EBP + -024h]
    cameraNative006f05d0_006f075e:
        MOV ESI,dword ptr [EBX + 04h]
    cameraNative006f05d0_006f0761:
        MOV EAX,0aaaaaaabh
    cameraNative006f05d0_006f0766:
        MUL EDX
    cameraNative006f05d0_006f0768:
        SHR EDX,06h
    cameraNative006f05d0_006f076b:
        MOV dword ptr [EBP + -02ch],ESI
    cameraNative006f05d0_006f076e:
        MOV dword ptr [EBX],EDX
    cameraNative006f05d0_006f0770:
        MOV dword ptr [EBX + 08h],ECX
    cameraNative006f05d0_006f0773:
        INC dword ptr [EBX + 04h]
    cameraNative006f05d0_006f0776:
        MOV EAX,dword ptr [EBP + -02ch]
    cameraNative006f05d0_006f0779:
        LEA EDX,[EAX + 01h]
    cameraNative006f05d0_006f077c:
        CMP EAX,EDX
    cameraNative006f05d0_006f077e:
        MOV dword ptr [EBP + -028h],EDX
    cameraNative006f05d0_006f0781:
        JGE cameraNative006f05d0_006f093a
    cameraNative006f05d0_006f0787:
        MOV EAX,dword ptr [EBP + -02ch]
    cameraNative006f05d0_006f078a:
        LEA EDX,[EAX + EAX*01h]
    cameraNative006f05d0_006f078d:
        ADD EDX,EDX
    cameraNative006f05d0_006f078f:
        SUB EDX,EAX
    cameraNative006f05d0_006f0791:
        ADD EDX,EDX
    cameraNative006f05d0_006f0793:
        ADD EDX,EDX
    cameraNative006f05d0_006f0795:
        MOV dword ptr [EBP + -014h],EDX
    cameraNative006f05d0_006f0798:
        LEA EAX,[EDX + EDX*01h]
    cameraNative006f05d0_006f079b:
        ADD EAX,EAX
    cameraNative006f05d0_006f079d:
        ADD EAX,EAX
    cameraNative006f05d0_006f079f:
        MOV ECX,dword ptr [EBP + -024h]
    cameraNative006f05d0_006f07a2:
        MOV EBX,dword ptr [ECX + 08h]
    cameraNative006f05d0_006f07a5:
        MOV dword ptr [EBP + -018h],EBX
    cameraNative006f05d0_006f07a8:
        ADD EAX,EBX
    cameraNative006f05d0_006f07aa:
        JZ cameraNative006f05d0_006f0924
    cameraNative006f05d0_006f07b0:
        MOV dword ptr [EBP + -04h],02h
    cameraNative006f05d0_006f07b7:
        MOV dword ptr [EBP + -040h],EAX
    cameraNative006f05d0_006f07ba:
        MOV EDI,dword ptr [EBP + -01ch]
    cameraNative006f05d0_006f07bd:
        MOV EDX,EBX
    cameraNative006f05d0_006f07bf:
        MOV dword ptr [EBP + -03ch],EDI
    cameraNative006f05d0_006f07c2:
        MOV ESI,dword ptr [EDI + 0ch]
    cameraNative006f05d0_006f07c5:
        MOV EBX,dword ptr [EBP + -014h]
    cameraNative006f05d0_006f07c8:
        MOV dword ptr [EDX + EBX*08h + 0ch],ESI
    cameraNative006f05d0_006f07cc:
        XOR EAX,EAX
    cameraNative006f05d0_006f07ce:
        MOV dword ptr [EDX + EBX*08h + 04h],EAX
    cameraNative006f05d0_006f07d2:
        MOV dword ptr [EDX + EBX*08h],EAX
    cameraNative006f05d0_006f07d5:
        MOV EAX,dword ptr [EDI + 04h]
    cameraNative006f05d0_006f07d8:
        TEST EAX,EAX
    cameraNative006f05d0_006f07da:
        JNZ cameraNative006f05d0_006f07ed
    cameraNative006f05d0_006f07dc:
        XOR EBX,EBX
    cameraNative006f05d0_006f07de:
        MOV ECX,dword ptr [EBP + -014h]
    cameraNative006f05d0_006f07e1:
        MOV dword ptr [EDX + ECX*08h + 08h],00h
    cameraNative006f05d0_006f07e9:
        XOR EAX,EAX
    cameraNative006f05d0_006f07eb:
        JMP cameraNative006f05d0_006f0811
    cameraNative006f05d0_006f07ed:
        MOV EDX,dword ptr [ESI]
    cameraNative006f05d0_006f07ef:
        MOV ECX,ESI
    cameraNative006f05d0_006f07f1:
        PUSH EAX
    cameraNative006f05d0_006f07f2:
        CALL dword ptr [EDX + 010h]
    cameraNative006f05d0_006f07f5:
        MOV EBX,EAX
    cameraNative006f05d0_006f07f7:
        MOV EDX,dword ptr [ESI]
    cameraNative006f05d0_006f07f9:
        MOV ECX,ESI
    cameraNative006f05d0_006f07fb:
        PUSH EBX
    cameraNative006f05d0_006f07fc:
        CALL dword ptr [EDX + 08h]
    cameraNative006f05d0_006f07ff:
        MOV EDX,dword ptr [EBP + -018h]
    cameraNative006f05d0_006f0802:
        MOV ECX,dword ptr [EBP + -014h]
    cameraNative006f05d0_006f0805:
        TEST EBX,EBX
    cameraNative006f05d0_006f0807:
        MOV dword ptr [EDX + ECX*08h + 08h],EBX
    cameraNative006f05d0_006f080b:
        JZ cameraNative006f05d0_006f0828
    cameraNative006f05d0_006f0811:
        MOV ESI,dword ptr [EDI + 04h]
    cameraNative006f05d0_006f0814:
        MOV dword ptr [EDX + ECX*08h + 04h],ESI
    cameraNative006f05d0_006f0818:
        MOV dword ptr [EDX + ECX*08h],EAX
    cameraNative006f05d0_006f081b:
        PUSH ESI
    cameraNative006f05d0_006f081c:
        PUSH dword ptr [EDI + 08h]
    cameraNative006f05d0_006f081f:
        PUSH EBX
    cameraNative006f05d0_006f0820:
        CALL cameraCopyMemory
    cameraNative006f05d0_006f0825:
        ADD ESP,0ch
    cameraNative006f05d0_006f0828:
        MOV dword ptr [EBP + -04h],03h
    cameraNative006f05d0_006f082f:
        MOV ESI,dword ptr [EBP + -03ch]
    cameraNative006f05d0_006f0832:
        MOV EBX,dword ptr [ESI + 010h]
    cameraNative006f05d0_006f0835:
        MOV EAX,dword ptr [EBP + -018h]
    cameraNative006f05d0_006f0838:
        MOV EDX,dword ptr [EBP + -014h]
    cameraNative006f05d0_006f083b:
        MOV dword ptr [EAX + EDX*08h + 010h],EBX
    cameraNative006f05d0_006f083f:
        MOV ECX,dword ptr [ESI + 014h]
    cameraNative006f05d0_006f0842:
        MOV dword ptr [EAX + EDX*08h + 014h],ECX
    cameraNative006f05d0_006f0846:
        MOV EDI,dword ptr [ESI + 018h]
    cameraNative006f05d0_006f0849:
        MOV dword ptr [EAX + EDX*08h + 018h],EDI
    cameraNative006f05d0_006f084d:
        MOV ECX,dword ptr [ESI + 01ch]
    cameraNative006f05d0_006f0850:
        XOR EDI,EDI
    cameraNative006f05d0_006f0852:
        MOV dword ptr [EAX + EDX*08h + 01ch],ECX
    cameraNative006f05d0_006f0856:
        MOV ECX,dword ptr [ESI + 020h]
    cameraNative006f05d0_006f0859:
        MOV dword ptr [EAX + EDX*08h + 020h],ECX
    cameraNative006f05d0_006f085d:
        MOV ECX,dword ptr [ESI + 024h]
    cameraNative006f05d0_006f0860:
        MOV dword ptr [EAX + EDX*08h + 024h],ECX
    cameraNative006f05d0_006f0864:
        MOV ECX,dword ptr [ESI + 028h]
    cameraNative006f05d0_006f0867:
        MOV dword ptr [EAX + EDX*08h + 028h],ECX
    cameraNative006f05d0_006f086b:
        MOV ECX,dword ptr [ESI + 02ch]
    cameraNative006f05d0_006f086e:
        MOV dword ptr [EAX + EDX*08h + 02ch],ECX
    cameraNative006f05d0_006f0872:
        MOV ECX,dword ptr [ESI + 030h]
    cameraNative006f05d0_006f0875:
        MOV dword ptr [EAX + EDX*08h + 030h],ECX
    cameraNative006f05d0_006f0879:
        MOV ECX,dword ptr [ESI + 034h]
    cameraNative006f05d0_006f087c:
        MOV dword ptr [EAX + EDX*08h + 034h],ECX
    cameraNative006f05d0_006f0880:
        MOV ECX,dword ptr [ESI + 038h]
    cameraNative006f05d0_006f0883:
        MOV dword ptr [EAX + EDX*08h + 038h],ECX
    cameraNative006f05d0_006f0887:
        MOV ECX,dword ptr [ESI + 03ch]
    cameraNative006f05d0_006f088a:
        MOV dword ptr [EAX + EDX*08h + 03ch],ECX
    cameraNative006f05d0_006f088e:
        MOV ECX,dword ptr [ESI + 040h]
    cameraNative006f05d0_006f0891:
        MOV dword ptr [EAX + EDX*08h + 040h],ECX
    cameraNative006f05d0_006f0895:
        MOV ECX,dword ptr [ESI + 044h]
    cameraNative006f05d0_006f0898:
        MOV dword ptr [EAX + EDX*08h + 044h],ECX
    cameraNative006f05d0_006f089c:
        MOV ECX,dword ptr [ESI + 048h]
    cameraNative006f05d0_006f089f:
        MOV dword ptr [EAX + EDX*08h + 048h],ECX
    cameraNative006f05d0_006f08a3:
        MOV ESI,dword ptr [EBP + -03ch]
    cameraNative006f05d0_006f08a6:
        MOV ECX,dword ptr [ESI + 04ch]
    cameraNative006f05d0_006f08a9:
        MOV dword ptr [EAX + EDX*08h + 04ch],ECX
    cameraNative006f05d0_006f08ad:
        MOV EBX,dword ptr [ESI + 05ch]
    cameraNative006f05d0_006f08b0:
        MOV dword ptr [EAX + EDX*08h + 05ch],EBX
    cameraNative006f05d0_006f08b4:
        MOV dword ptr [EAX + EDX*08h + 054h],EDI
    cameraNative006f05d0_006f08b8:
        MOV dword ptr [EAX + EDX*08h + 050h],EDI
    cameraNative006f05d0_006f08bc:
        MOV EAX,dword ptr [ESI + 054h]
    cameraNative006f05d0_006f08bf:
        TEST EAX,EAX
    cameraNative006f05d0_006f08c1:
        JNZ cameraNative006f05d0_006f08da
    cameraNative006f05d0_006f08c3:
        XOR EAX,EAX
    cameraNative006f05d0_006f08c5:
        MOV EDX,dword ptr [EBP + -018h]
    cameraNative006f05d0_006f08c8:
        MOV ECX,dword ptr [EBP + -014h]
    cameraNative006f05d0_006f08cb:
        MOV dword ptr [EBP + -020h],EAX
    cameraNative006f05d0_006f08ce:
        XOR EAX,EAX
    cameraNative006f05d0_006f08d0:
        MOV dword ptr [EDX + ECX*08h + 058h],00h
    cameraNative006f05d0_006f08d8:
        JMP cameraNative006f05d0_006f0902
    cameraNative006f05d0_006f08da:
        ADD EAX,EAX
    cameraNative006f05d0_006f08dc:
        ADD EAX,EAX
    cameraNative006f05d0_006f08de:
        MOV EDX,dword ptr [EBX]
    cameraNative006f05d0_006f08e0:
        PUSH EAX
    cameraNative006f05d0_006f08e1:
        MOV ECX,EBX
    cameraNative006f05d0_006f08e3:
        CALL dword ptr [EDX + 010h]
    cameraNative006f05d0_006f08e6:
        MOV dword ptr [EBP + -020h],EAX
    cameraNative006f05d0_006f08e9:
        MOV EDX,dword ptr [EBX]
    cameraNative006f05d0_006f08eb:
        MOV ECX,EBX
    cameraNative006f05d0_006f08ed:
        PUSH EAX
    cameraNative006f05d0_006f08ee:
        CALL dword ptr [EDX + 08h]
    cameraNative006f05d0_006f08f1:
        MOV EBX,dword ptr [EBP + -020h]
    cameraNative006f05d0_006f08f4:
        MOV EDX,dword ptr [EBP + -018h]
    cameraNative006f05d0_006f08f7:
        MOV ECX,dword ptr [EBP + -014h]
    cameraNative006f05d0_006f08fa:
        MOV dword ptr [EDX + ECX*08h + 058h],EBX
    cameraNative006f05d0_006f08fe:
        TEST EBX,EBX
    cameraNative006f05d0_006f0900:
        JZ cameraNative006f05d0_006f0924
    cameraNative006f05d0_006f0902:
        MOV EBX,dword ptr [ESI + 054h]
    cameraNative006f05d0_006f0905:
        MOV dword ptr [EDX + ECX*08h + 054h],EBX
    cameraNative006f05d0_006f0909:
        SHR EAX,02h
    cameraNative006f05d0_006f090c:
        ADD EBX,EBX
    cameraNative006f05d0_006f090e:
        MOV dword ptr [EDX + ECX*08h + 050h],EAX
    cameraNative006f05d0_006f0912:
        ADD EBX,EBX
    cameraNative006f05d0_006f0914:
        MOV EAX,dword ptr [EBP + -020h]
    cameraNative006f05d0_006f0917:
        PUSH EBX
    cameraNative006f05d0_006f0918:
        PUSH dword ptr [ESI + 058h]
    cameraNative006f05d0_006f091b:
        PUSH EAX
    cameraNative006f05d0_006f091c:
        CALL cameraCopyMemory
    cameraNative006f05d0_006f0921:
        ADD ESP,0ch
    cameraNative006f05d0_006f0924:
        MOV EAX,dword ptr [EBP + -02ch]
    cameraNative006f05d0_006f0927:
        INC EAX
    cameraNative006f05d0_006f0928:
        MOV EDX,dword ptr [EBP + -028h]
    cameraNative006f05d0_006f092b:
        MOV dword ptr [EBP + -02ch],EAX
    cameraNative006f05d0_006f092e:
        ADD dword ptr [EBP + -01ch],060h
    cameraNative006f05d0_006f0932:
        CMP EAX,EDX
    cameraNative006f05d0_006f0934:
        JL cameraNative006f05d0_006f0787
    cameraNative006f05d0_006f093a:
        MOV EAX,dword ptr [EBP + -024h]
    cameraNative006f05d0_006f093d:
        MOV EDX,dword ptr [EAX + 04h]
    cameraNative006f05d0_006f0940:
        DEC EDX
    cameraNative006f05d0_006f0941:
        MOV dword ptr [EBP + -024h],EDX
    cameraNative006f05d0_006f0944:
        LEA ECX,[EBP + 0ffffff40h]
    cameraNative006f05d0_006f094a:
        MOV dword ptr [EBP + -048h],ECX
    cameraNative006f05d0_006f094d:
        MOV dword ptr [EBP + -04h],06h
    cameraNative006f05d0_006f0954:
        MOV dword ptr [EBP + -04h],07h
    cameraNative006f05d0_006f095b:
        MOV dword ptr [EBP + -04h],06h
    cameraNative006f05d0_006f0962:
        MOV EAX,dword ptr [EBP + -068h]
    cameraNative006f05d0_006f0965:
        TEST EAX,EAX
    cameraNative006f05d0_006f0967:
        JZ cameraNative006f05d0_006f0972
    cameraNative006f05d0_006f0969:
        MOV ECX,dword ptr [EBP + -064h]
    cameraNative006f05d0_006f096c:
        MOV EDX,dword ptr [ECX]
    cameraNative006f05d0_006f096e:
        PUSH EAX
    cameraNative006f05d0_006f096f:
        CALL dword ptr [EDX + 024h]
    cameraNative006f05d0_006f0972:
        LEA EAX,[EBP + 0ffffff40h]
    cameraNative006f05d0_006f0978:
        MOV dword ptr [EBP + -058h],EAX
    cameraNative006f05d0_006f097b:
        MOV dword ptr [EBP + -04h],08h
    cameraNative006f05d0_006f0982:
        MOV dword ptr [EBP + -04h],0ffffffffh
    cameraNative006f05d0_006f0989:
        MOV EAX,dword ptr [EBP + 0ffffff48h]
    cameraNative006f05d0_006f098f:
        TEST EAX,EAX
    cameraNative006f05d0_006f0991:
        JZ cameraNative006f05d0_006f099f
    cameraNative006f05d0_006f0993:
        MOV ECX,dword ptr [EBP + 0ffffff4ch]
    cameraNative006f05d0_006f0999:
        MOV EDX,dword ptr [ECX]
    cameraNative006f05d0_006f099b:
        PUSH EAX
    cameraNative006f05d0_006f099c:
        CALL dword ptr [EDX + 024h]
    cameraNative006f05d0_006f099f:
        MOV EAX,dword ptr [EBP + -024h]
    cameraNative006f05d0_006f09a2:
        MOV EDI,dword ptr [EBP + -038h]
    cameraNative006f05d0_006f09a5:
        MOV ESI,dword ptr [EBP + -034h]
    cameraNative006f05d0_006f09a8:
        MOV EBX,dword ptr [EBP + -030h]
    cameraNative006f05d0_006f09ab:
        MOV ECX,dword ptr [EBP + -0ch]
    cameraNative006f05d0_006f09ae:
        MOV dword ptr FS:[00h],ECX
    cameraNative006f05d0_006f09b5:
        MOV ESP,EBP
    cameraNative006f05d0_006f09b7:
        POP EBP
    cameraNative006f05d0_006f09b8:
        RET
    cameraNative006f05d0_006f09b9:
        MOV EDX,dword ptr [EBP + -024h]
    cameraNative006f05d0_006f09bc:
        LEA ECX,[EDX + 08h]
    cameraNative006f05d0_006f09bf:
        LEA EBX,[EDX + 04h]
    cameraNative006f05d0_006f09c2:
        PUSH 08h
    cameraNative006f05d0_006f09c4:
        MOV EAX,dword ptr [EBP + -01ch]
    cameraNative006f05d0_006f09c7:
        PUSH EAX
    cameraNative006f05d0_006f09c8:
        PUSH 060h
    cameraNative006f05d0_006f09ca:
        PUSH 01h
    cameraNative006f05d0_006f09cc:
        PUSH dword ptr [EDX + 04h]
    cameraNative006f05d0_006f09cf:
        PUSH dword ptr [EDX + 0ch]
    cameraNative006f05d0_006f09d2:
        PUSH EBX
    cameraNative006f05d0_006f09d3:
        CALL cameraInsertArray
    cameraNative006f05d0_006f09d8:
        MOV dword ptr [EBP + -02ch],EAX
    cameraNative006f05d0_006f09db:
        TEST EAX,EAX
    cameraNative006f05d0_006f09dd:
        JL cameraNative006f05d0_006f093a
    cameraNative006f05d0_006f09e3:
        JMP cameraNative006f05d0_006f0776
    cameraNative006f05d0_006f09e8:
        CMP dword ptr [EBP + 0ffffff40h],00h
    cameraNative006f05d0_006f09ef:
        JLE cameraNative006f05d0_006f0a03
    cameraNative006f05d0_006f09f1:
        MOV dword ptr [EBP + 0ffffff44h],01h
    cameraNative006f05d0_006f09fb:
        MOV EBX,dword ptr [EBP + 0ffffff48h]
    cameraNative006f05d0_006f0a01:
        JMP cameraNative006f05d0_006f0a43
    cameraNative006f05d0_006f0a03:
        MOV ESI,dword ptr [EBP + 0ffffff4ch]
    cameraNative006f05d0_006f0a09:
        MOV EAX,dword ptr [ESI]
    cameraNative006f05d0_006f0a0b:
        MOV ECX,ESI
    cameraNative006f05d0_006f0a0d:
        PUSH 01h
    cameraNative006f05d0_006f0a0f:
        PUSH dword ptr [EBP + 0ffffff48h]
    cameraNative006f05d0_006f0a15:
        CALL dword ptr [EAX + 020h]
    cameraNative006f05d0_006f0a18:
        MOV EBX,EAX
    cameraNative006f05d0_006f0a1a:
        MOV EDX,dword ptr [ESI]
    cameraNative006f05d0_006f0a1c:
        MOV ECX,ESI
    cameraNative006f05d0_006f0a1e:
        PUSH EBX
    cameraNative006f05d0_006f0a1f:
        CALL dword ptr [EDX + 08h]
    cameraNative006f05d0_006f0a22:
        TEST EBX,EBX
    cameraNative006f05d0_006f0a24:
        JZ cameraNative006f05d0_006f06e7
    cameraNative006f05d0_006f0a2a:
        MOV dword ptr [EBP + 0ffffff44h],01h
    cameraNative006f05d0_006f0a34:
        SHR EAX,00h
    cameraNative006f05d0_006f0a37:
        MOV dword ptr [EBP + 0ffffff40h],EAX
    cameraNative006f05d0_006f0a3d:
        MOV dword ptr [EBP + 0ffffff48h],EBX
    cameraNative006f05d0_006f0a43:
        MOV byte ptr [EBX],00h
    cameraNative006f05d0_006f0a46:
        JMP cameraNative006f05d0_006f06e7
    cameraNative006f05d0_006f0a4b:
        CALL cameraRequiredStrings
    cameraNative006f05d0_006f0a50:
        MOV EDI,EAX
    cameraNative006f05d0_006f0a52:
        CMP EDI,dword ptr [EBP + 0ffffff4ch]
    cameraNative006f05d0_006f0a58:
        JZ cameraNative006f05d0_006f063c
    cameraNative006f05d0_006f0a5e:
        CMP dword ptr [EBP + 0ffffff48h],00h
    cameraNative006f05d0_006f0a65:
        JZ cameraNative006f05d0_006f0aca
    cameraNative006f05d0_006f0a67:
        MOV EDX,dword ptr [EDI]
    cameraNative006f05d0_006f0a69:
        MOV ECX,EDI
    cameraNative006f05d0_006f0a6b:
        PUSH dword ptr [EBP + 0ffffff44h]
    cameraNative006f05d0_006f0a71:
        CALL dword ptr [EDX + 010h]
    cameraNative006f05d0_006f0a74:
        MOV ESI,EAX
    cameraNative006f05d0_006f0a76:
        MOV EDX,dword ptr [EDI]
    cameraNative006f05d0_006f0a78:
        MOV ECX,EDI
    cameraNative006f05d0_006f0a7a:
        PUSH ESI
    cameraNative006f05d0_006f0a7b:
        CALL dword ptr [EDX + 08h]
    cameraNative006f05d0_006f0a7e:
        MOV EBX,EAX
    cameraNative006f05d0_006f0a80:
        TEST ESI,ESI
    cameraNative006f05d0_006f0a82:
        JZ cameraNative006f05d0_006f063c
    cameraNative006f05d0_006f0a88:
        PUSH dword ptr [EBP + 0ffffff44h]
    cameraNative006f05d0_006f0a8e:
        PUSH dword ptr [EBP + 0ffffff48h]
    cameraNative006f05d0_006f0a94:
        PUSH ESI
    cameraNative006f05d0_006f0a95:
        CALL cameraCopyMemory
    cameraNative006f05d0_006f0a9a:
        ADD ESP,0ch
    cameraNative006f05d0_006f0a9d:
        MOV EAX,dword ptr [EBP + 0ffffff48h]
    cameraNative006f05d0_006f0aa3:
        TEST EAX,EAX
    cameraNative006f05d0_006f0aa5:
        JZ cameraNative006f05d0_006f0ab3
    cameraNative006f05d0_006f0aa7:
        MOV ECX,dword ptr [EBP + 0ffffff4ch]
    cameraNative006f05d0_006f0aad:
        MOV EDX,dword ptr [ECX]
    cameraNative006f05d0_006f0aaf:
        PUSH EAX
    cameraNative006f05d0_006f0ab0:
        CALL dword ptr [EDX + 024h]
    cameraNative006f05d0_006f0ab3:
        MOV dword ptr [EBP + 0ffffff4ch],EDI
    cameraNative006f05d0_006f0ab9:
        MOV dword ptr [EBP + 0ffffff48h],ESI
    cameraNative006f05d0_006f0abf:
        MOV dword ptr [EBP + 0ffffff40h],EBX
    cameraNative006f05d0_006f0ac5:
        JMP cameraNative006f05d0_006f063c
    cameraNative006f05d0_006f0aca:
        MOV dword ptr [EBP + 0ffffff4ch],EDI
    cameraNative006f05d0_006f0ad0:
        JMP cameraNative006f05d0_006f063c
    }
}
__declspec(naked) void cameraNative006e7f68() { //006e7f68
    __asm {
    cameraNative006e7f68_006e7f68:
        PUSH EDI
    cameraNative006e7f68_006e7f69:
        PUSH EBP
    cameraNative006e7f68_006e7f6a:
        PUSH EBX
    cameraNative006e7f68_006e7f6b:
        SUB ESP,0dch
    cameraNative006e7f68_006e7f71:
        MOV EBP,dword ptr [ESP + 0ech]
    cameraNative006e7f68_006e7f78:
        MOV EBX,dword ptr [ESP + 0f0h]
    cameraNative006e7f68_006e7f7f:
        MOV ECX,EBX
    cameraNative006e7f68_006e7f81:
        CALL cameraNative006e84b0
    cameraNative006e7f68_006e7f86:
        MOV ECX,EAX
    cameraNative006e7f68_006e7f88:
        TEST ECX,ECX
    cameraNative006e7f68_006e7f8a:
        JZ cameraNative006e7f68_006e849f
    cameraNative006e7f68_006e7f90:
        MOV EDX,07f7fffffh
    cameraNative006e7f68_006e7f95:
        MOV EDI,0ff7fffffh
    cameraNative006e7f68_006e7f9a:
        MOV dword ptr [ESP + 054h],EDX
    cameraNative006e7f68_006e7f9e:
        MOV dword ptr [ESP + 058h],EDX
    cameraNative006e7f68_006e7fa2:
        MOV dword ptr [ESP + 05ch],EDX
    cameraNative006e7f68_006e7fa6:
        MOV dword ptr [ESP + 048h],EDI
    cameraNative006e7f68_006e7faa:
        MOV dword ptr [ESP + 04ch],EDI
    cameraNative006e7f68_006e7fae:
        MOV dword ptr [ESP + 050h],EDI
    cameraNative006e7f68_006e7fb2:
        MOV dword ptr [ESP + 03ch],EDX
    cameraNative006e7f68_006e7fb6:
        MOV dword ptr [ESP + 040h],EDX
    cameraNative006e7f68_006e7fba:
        MOV dword ptr [ESP + 044h],EDX
    cameraNative006e7f68_006e7fbe:
        MOV dword ptr [ESP + 0a8h],07f7fffffh
    cameraNative006e7f68_006e7fc9:
        MOV dword ptr [ESP + 0ach],07f7fffffh
    cameraNative006e7f68_006e7fd4:
        MOV dword ptr [ESP + 0b0h],07f7fffffh
    cameraNative006e7f68_006e7fdf:
        MOV dword ptr [ESP + 030h],EDI
    cameraNative006e7f68_006e7fe3:
        MOV dword ptr [ESP + 034h],EDI
    cameraNative006e7f68_006e7fe7:
        MOV dword ptr [ESP + 038h],EDI
    cameraNative006e7f68_006e7feb:
        XOR EDI,EDI
    cameraNative006e7f68_006e7fed:
        MOV dword ptr [ESP + 0b4h],0ff7fffffh
    cameraNative006e7f68_006e7ff8:
        MOV dword ptr [ESP + 0b8h],0ff7fffffh
    cameraNative006e7f68_006e8003:
        MOV dword ptr [ESP + 0bch],0ff7fffffh
    cameraNative006e7f68_006e800e:
        CMP dword ptr [ECX + 04h],00h
    cameraNative006e7f68_006e8012:
        JLE cameraNative006e7f68_006e80ff
    cameraNative006e7f68_006e8018:
        FLD dword ptr [ESP + 0a8h]
    cameraNative006e7f68_006e801f:
        LEA EAX,[EDI + EDI*01h]
    cameraNative006e7f68_006e8022:
        ADD EAX,EAX
    cameraNative006e7f68_006e8024:
        FLD dword ptr [ESP + 0b4h]
    cameraNative006e7f68_006e802b:
        LEA EDX,[EAX + EAX*01h]
    cameraNative006e7f68_006e802e:
        ADD EDX,EAX
    cameraNative006e7f68_006e8030:
        FLD dword ptr [ESP + 0ach]
    cameraNative006e7f68_006e8037:
        FLD dword ptr [ESP + 0b8h]
    cameraNative006e7f68_006e803e:
        FLD dword ptr [ESP + 0b0h]
    cameraNative006e7f68_006e8045:
        FLD dword ptr [ESP + 0bch]
    cameraNative006e7f68_006e804c:
        MOV dword ptr [ESP + 0c0h],ESI
    cameraNative006e7f68_006e8053:
        MOV ESI,dword ptr [ECX + 08h]
    cameraNative006e7f68_006e8056:
        INC EDI
    cameraNative006e7f68_006e8057:
        FLD dword ptr [EDX + ESI*01h]
    cameraNative006e7f68_006e805a:
        FCOM st(6)
    cameraNative006e7f68_006e805c:
        FNSTSW AX
    cameraNative006e7f68_006e805e:
        SAHF
    cameraNative006e7f68_006e805f:
        JNC cameraNative006e7f68_006e8063
    cameraNative006e7f68_006e8061:
        FST st(6)
    cameraNative006e7f68_006e8063:
        FCOM st(5)
    cameraNative006e7f68_006e8065:
        FNSTSW AX
    cameraNative006e7f68_006e8067:
        SAHF
    cameraNative006e7f68_006e8068:
        FXCH st(6)
    cameraNative006e7f68_006e806a:
        FST dword ptr [ESP + 0a8h]
    cameraNative006e7f68_006e8071:
        FXCH st(6)
    cameraNative006e7f68_006e8073:
        JBE cameraNative006e7f68_006e8077
    cameraNative006e7f68_006e8075:
        FST st(5)
    cameraNative006e7f68_006e8077:
        FSTP st(0)
    cameraNative006e7f68_006e8079:
        FXCH st(4)
    cameraNative006e7f68_006e807b:
        FST dword ptr [ESP + 0b4h]
    cameraNative006e7f68_006e8082:
        FLD dword ptr [EDX + ESI*01h + 04h]
    cameraNative006e7f68_006e8086:
        FCOM st(4)
    cameraNative006e7f68_006e8088:
        FNSTSW AX
    cameraNative006e7f68_006e808a:
        SAHF
    cameraNative006e7f68_006e808b:
        FCOM st(3)
    cameraNative006e7f68_006e808d:
        FNSTSW AX
    cameraNative006e7f68_006e808f:
        JNC cameraNative006e7f68_006e8093
    cameraNative006e7f68_006e8091:
        FST st(4)
    cameraNative006e7f68_006e8093:
        SAHF
    cameraNative006e7f68_006e8094:
        FXCH st(4)
    cameraNative006e7f68_006e8096:
        FST dword ptr [ESP + 0ach]
    cameraNative006e7f68_006e809d:
        FXCH st(4)
    cameraNative006e7f68_006e809f:
        JBE cameraNative006e7f68_006e80a3
    cameraNative006e7f68_006e80a1:
        FST st(3)
    cameraNative006e7f68_006e80a3:
        FSTP st(0)
    cameraNative006e7f68_006e80a5:
        FXCH st(2)
    cameraNative006e7f68_006e80a7:
        FST dword ptr [ESP + 0b8h]
    cameraNative006e7f68_006e80ae:
        FLD dword ptr [EDX + ESI*01h + 08h]
    cameraNative006e7f68_006e80b2:
        FCOM st(2)
    cameraNative006e7f68_006e80b4:
        FNSTSW AX
    cameraNative006e7f68_006e80b6:
        SAHF
    cameraNative006e7f68_006e80b7:
        FCOM st(5)
    cameraNative006e7f68_006e80b9:
        FNSTSW AX
    cameraNative006e7f68_006e80bb:
        JNC cameraNative006e7f68_006e80bf
    cameraNative006e7f68_006e80bd:
        FST st(2)
    cameraNative006e7f68_006e80bf:
        SAHF
    cameraNative006e7f68_006e80c0:
        FXCH st(2)
    cameraNative006e7f68_006e80c2:
        FST dword ptr [ESP + 0b0h]
    cameraNative006e7f68_006e80c9:
        FXCH st(2)
    cameraNative006e7f68_006e80cb:
        JBE cameraNative006e7f68_006e80cf
    cameraNative006e7f68_006e80cd:
        FST st(5)
    cameraNative006e7f68_006e80cf:
        FSTP st(0)
    cameraNative006e7f68_006e80d1:
        FXCH st(4)
    cameraNative006e7f68_006e80d3:
        FST dword ptr [ESP + 0bch]
    cameraNative006e7f68_006e80da:
        ADD EDX,0ch
    cameraNative006e7f68_006e80dd:
        CMP EDI,dword ptr [ECX + 04h]
    cameraNative006e7f68_006e80e0:
        FXCH st(4)
    cameraNative006e7f68_006e80e2:
        FXCH st(2)
    cameraNative006e7f68_006e80e4:
        FXCH st(4)
    cameraNative006e7f68_006e80e6:
        JL cameraNative006e7f68_006e8053
    cameraNative006e7f68_006e80ec:
        FSTP st(0)
    cameraNative006e7f68_006e80ee:
        FSTP st(0)
    cameraNative006e7f68_006e80f0:
        FSTP st(0)
    cameraNative006e7f68_006e80f2:
        FSTP st(0)
    cameraNative006e7f68_006e80f4:
        FSTP st(0)
    cameraNative006e7f68_006e80f6:
        FSTP st(0)
    cameraNative006e7f68_006e80f8:
        MOV ESI,dword ptr [ESP + 0c0h]
    cameraNative006e7f68_006e80ff:
        FLD dword ptr [ESP + 0b4h]
    cameraNative006e7f68_006e8106:
        FSUB dword ptr [ESP + 0a8h]
    cameraNative006e7f68_006e810d:
        FLD dword ptr [ESP + 0b8h]
    cameraNative006e7f68_006e8114:
        FSUB dword ptr [ESP + 0ach]
    cameraNative006e7f68_006e811b:
        FLD dword ptr [ESP + 0bch]
    cameraNative006e7f68_006e8122:
        FSUB dword ptr [ESP + 0b0h]
    cameraNative006e7f68_006e8129:
        FLD dword ptr [cameraConstant00904a14]
    cameraNative006e7f68_006e812f:
        FMUL st(0), st(3)
    cameraNative006e7f68_006e8131:
        FMUL st(0), st(2)
    cameraNative006e7f68_006e8133:
        FMUL st(0), st(1)
    cameraNative006e7f68_006e8135:
        FXCH st(3)
    cameraNative006e7f68_006e8137:
        FSTP dword ptr [EBP + 030h]
    cameraNative006e7f68_006e813a:
        FXCH
    cameraNative006e7f68_006e813c:
        FSTP dword ptr [EBP + 034h]
    cameraNative006e7f68_006e813f:
        FSTP dword ptr [EBP + 038h]
    cameraNative006e7f68_006e8142:
        MOV EAX,dword ptr [EBX + 044h]
    cameraNative006e7f68_006e8145:
        MOV EDX,dword ptr [EBX + 048h]
    cameraNative006e7f68_006e8148:
        MOV EDI,dword ptr [EBX + 04ch]
    cameraNative006e7f68_006e814b:
        MOV dword ptr [ESP + 060h],EAX
    cameraNative006e7f68_006e814f:
        MOV EAX,dword ptr [EBX + 050h]
    cameraNative006e7f68_006e8152:
        MOV dword ptr [ESP + 064h],EDX
    cameraNative006e7f68_006e8156:
        MOV dword ptr [ESP + 068h],EDI
    cameraNative006e7f68_006e815a:
        MOV dword ptr [ESP + 06ch],EAX
    cameraNative006e7f68_006e815e:
        MOV EAX,dword ptr [EBX + 054h]
    cameraNative006e7f68_006e8161:
        MOV dword ptr [ESP + 070h],EAX
    cameraNative006e7f68_006e8165:
        MOV EAX,dword ptr [EBX + 058h]
    cameraNative006e7f68_006e8168:
        MOV dword ptr [ESP + 074h],EAX
    cameraNative006e7f68_006e816c:
        MOV EAX,dword ptr [EBX + 05ch]
    cameraNative006e7f68_006e816f:
        MOV dword ptr [ESP + 078h],EAX
    cameraNative006e7f68_006e8173:
        MOV EAX,dword ptr [EBX + 060h]
    cameraNative006e7f68_006e8176:
        MOV dword ptr [ESP + 07ch],EAX
    cameraNative006e7f68_006e817a:
        MOV EAX,dword ptr [EBX + 064h]
    cameraNative006e7f68_006e817d:
        MOV dword ptr [ESP + 080h],EAX
    cameraNative006e7f68_006e8184:
        MOV EAX,dword ptr [EBX + 068h]
    cameraNative006e7f68_006e8187:
        MOV dword ptr [ESP + 084h],EAX
    cameraNative006e7f68_006e818e:
        MOV EAX,dword ptr [EBX + 06ch]
    cameraNative006e7f68_006e8191:
        MOV dword ptr [ESP + 088h],EAX
    cameraNative006e7f68_006e8198:
        MOV EAX,dword ptr [EBX + 070h]
    cameraNative006e7f68_006e819b:
        MOV dword ptr [ESP + 08ch],EAX
    cameraNative006e7f68_006e81a2:
        XOR EAX,EAX
    cameraNative006e7f68_006e81a4:
        FLD dword ptr [ESP + 0a8h]
    cameraNative006e7f68_006e81ab:
        FADD dword ptr [ESP + 0b4h]
    cameraNative006e7f68_006e81b2:
        FLD dword ptr [ESP + 0ach]
    cameraNative006e7f68_006e81b9:
        FXCH
    cameraNative006e7f68_006e81bb:
        FMUL st(0), st(2)
    cameraNative006e7f68_006e81bd:
        FXCH
    cameraNative006e7f68_006e81bf:
        FADD dword ptr [ESP + 0b8h]
    cameraNative006e7f68_006e81c6:
        FMUL st(0), st(2)
    cameraNative006e7f68_006e81c8:
        FLD dword ptr [ESP + 0b0h]
    cameraNative006e7f68_006e81cf:
        FADD dword ptr [ESP + 0bch]
    cameraNative006e7f68_006e81d6:
        FMULP st(3), st(0)
    cameraNative006e7f68_006e81d8:
        FXCH
    cameraNative006e7f68_006e81da:
        FSTP dword ptr [ESP + 090h]
    cameraNative006e7f68_006e81e1:
        FSTP dword ptr [ESP + 094h]
    cameraNative006e7f68_006e81e8:
        FSTP dword ptr [ESP + 098h]
    cameraNative006e7f68_006e81ef:
        JMP cameraNative006e7f68_006e81f8
    cameraNative006e7f68_006e81f1:
        FSTP dword ptr [ESP + EAX*04h + 098h]
    cameraNative006e7f68_006e81f8:
        FLD dword ptr [EBX + EAX*04h + 068h]
    cameraNative006e7f68_006e81fc:
        MOV EDX,dword ptr [EBX + EAX*04h + 068h]
    cameraNative006e7f68_006e8200:
        MOV dword ptr [ESP + EAX*04h + 09ch],EDX
    cameraNative006e7f68_006e8207:
        FLD dword ptr [ESP + 090h]
    cameraNative006e7f68_006e820e:
        FMUL dword ptr [EBX + EAX*04h + 044h]
    cameraNative006e7f68_006e8212:
        FADDP st(1), st(0)
    cameraNative006e7f68_006e8214:
        FST dword ptr [ESP + EAX*04h + 09ch]
    cameraNative006e7f68_006e821b:
        FLD dword ptr [ESP + 094h]
    cameraNative006e7f68_006e8222:
        FMUL dword ptr [EBX + EAX*04h + 050h]
    cameraNative006e7f68_006e8226:
        FADDP st(1), st(0)
    cameraNative006e7f68_006e8228:
        FST dword ptr [ESP + EAX*04h + 09ch]
    cameraNative006e7f68_006e822f:
        FLD dword ptr [ESP + 098h]
    cameraNative006e7f68_006e8236:
        FMUL dword ptr [EBX + EAX*04h + 05ch]
    cameraNative006e7f68_006e823a:
        FADDP st(1), st(0)
    cameraNative006e7f68_006e823c:
        INC EAX
    cameraNative006e7f68_006e823d:
        CMP EAX,03h
    cameraNative006e7f68_006e8240:
        JL cameraNative006e7f68_006e81f1
    cameraNative006e7f68_006e8242:
        FSTP dword ptr [ESP + EAX*04h + 098h]
    cameraNative006e7f68_006e8249:
        FLD dword ptr [ESP + 070h]
    cameraNative006e7f68_006e824d:
        FLD dword ptr [ESP + 060h]
    cameraNative006e7f68_006e8251:
        FMUL st(0), st(1)
    cameraNative006e7f68_006e8253:
        FST dword ptr [ESP + 0c4h]
    cameraNative006e7f68_006e825a:
        FLD dword ptr [ESP + 064h]
    cameraNative006e7f68_006e825e:
        FLD st(0)
    cameraNative006e7f68_006e8260:
        FMUL dword ptr [ESP + 074h]
    cameraNative006e7f68_006e8264:
        FST dword ptr [ESP + 0c8h]
    cameraNative006e7f68_006e826b:
        FLD dword ptr [ESP + 06ch]
    cameraNative006e7f68_006e826f:
        FLD st(0)
    cameraNative006e7f68_006e8271:
        FMUL dword ptr [ESP + 07ch]
    cameraNative006e7f68_006e8275:
        FST dword ptr [ESP + 0cch]
    cameraNative006e7f68_006e827c:
        FLD dword ptr [ESP + 080h]
    cameraNative006e7f68_006e8283:
        FMULP st(5), st(0)
    cameraNative006e7f68_006e8285:
        FLD dword ptr [ESP + 078h]
    cameraNative006e7f68_006e8289:
        FLD st(0)
    cameraNative006e7f68_006e828b:
        FMULP st(4), st(0)
    cameraNative006e7f68_006e828d:
        FXCH st(3)
    cameraNative006e7f68_006e828f:
        FADDP st(5),st(0)
    cameraNative006e7f68_006e8291:
        FLD dword ptr [ESP + 068h]
    cameraNative006e7f68_006e8295:
        FLD st(0)
    cameraNative006e7f68_006e8297:
        FMULP st(2), st(0)
    cameraNative006e7f68_006e8299:
        FXCH
    cameraNative006e7f68_006e829b:
        FADDP st(5),st(0)
    cameraNative006e7f68_006e829d:
        FMUL st(0), st(5)
    cameraNative006e7f68_006e829f:
        FMULP st(2), st(0)
    cameraNative006e7f68_006e82a1:
        FXCH
    cameraNative006e7f68_006e82a3:
        FSUBP st(3),st(0)
    cameraNative006e7f68_006e82a5:
        FLD st(1)
    cameraNative006e7f68_006e82a7:
        FMULP st(1), st(0)
    cameraNative006e7f68_006e82a9:
        FLD dword ptr [ESP + 080h]
    cameraNative006e7f68_006e82b0:
        FMUL st(0), st(1)
    cameraNative006e7f68_006e82b2:
        FXCH
    cameraNative006e7f68_006e82b4:
        FSUBP st(3),st(0)
    cameraNative006e7f68_006e82b6:
        FLD dword ptr [ESP + 074h]
    cameraNative006e7f68_006e82ba:
        FLD st(0)
    cameraNative006e7f68_006e82bc:
        FLD st(5)
    cameraNative006e7f68_006e82be:
        FLD dword ptr [ESP + 07ch]
    cameraNative006e7f68_006e82c2:
        FMUL st(0), st(2)
    cameraNative006e7f68_006e82c4:
        FXCH
    cameraNative006e7f68_006e82c6:
        FMUL st(0), st(4)
    cameraNative006e7f68_006e82c8:
        FXCH st(2)
    cameraNative006e7f68_006e82ca:
        FMUL dword ptr [ESP + 060h]
    cameraNative006e7f68_006e82ce:
        FSUBP st(6),st(0)
    cameraNative006e7f68_006e82d0:
        FLD st(0)
    cameraNative006e7f68_006e82d2:
        FMUL st(0), st(3)
    cameraNative006e7f68_006e82d4:
        FSUBP st(2),st(0)
    cameraNative006e7f68_006e82d6:
        FXCH
    cameraNative006e7f68_006e82d8:
        FDIV st(0),st(5)
    cameraNative006e7f68_006e82da:
        FST dword ptr [ESP + 0d0h]
    cameraNative006e7f68_006e82e1:
        FXCH st(4)
    cameraNative006e7f68_006e82e3:
        FCHS
    cameraNative006e7f68_006e82e5:
        FXCH st(4)
    cameraNative006e7f68_006e82e7:
        FSTP dword ptr [ESP]
    cameraNative006e7f68_006e82ea:
        FXCH st(2)
    cameraNative006e7f68_006e82ec:
        FMUL st(0), st(3)
    cameraNative006e7f68_006e82ee:
        FLD dword ptr [ESP + 068h]
    cameraNative006e7f68_006e82f2:
        FMUL st(0), st(3)
    cameraNative006e7f68_006e82f4:
        FXCH st(3)
    cameraNative006e7f68_006e82f6:
        FADDP st(4),st(0)
    cameraNative006e7f68_006e82f8:
        FXCH st(3)
    cameraNative006e7f68_006e82fa:
        FDIV st(0),st(4)
    cameraNative006e7f68_006e82fc:
        FXCH st(2)
    cameraNative006e7f68_006e82fe:
        FMUL st(0), st(5)
    cameraNative006e7f68_006e8300:
        FXCH st(2)
    cameraNative006e7f68_006e8302:
        FST dword ptr [ESP + 0d4h]
    cameraNative006e7f68_006e8309:
        MOV EDX,dword ptr [ESP]
    cameraNative006e7f68_006e830c:
        FSTP dword ptr [ESP + 04h]
    cameraNative006e7f68_006e8310:
        MOV ECX,dword ptr [ESP + 04h]
    cameraNative006e7f68_006e8314:
        FLD dword ptr [ESP + 0c8h]
    cameraNative006e7f68_006e831b:
        FSUBRP st(5),st(0)
    cameraNative006e7f68_006e831d:
        FXCH st(3)
    cameraNative006e7f68_006e831f:
        FDIV st(4),st(0)
    cameraNative006e7f68_006e8321:
        FXCH st(4)
    cameraNative006e7f68_006e8323:
        FST dword ptr [ESP + 0c8h]
    cameraNative006e7f68_006e832a:
        FSTP dword ptr [ESP + 08h]
    cameraNative006e7f68_006e832e:
        FLD dword ptr [ESP + 06ch]
    cameraNative006e7f68_006e8332:
        FLD st(0)
    cameraNative006e7f68_006e8334:
        FCHS
    cameraNative006e7f68_006e8336:
        FMUL st(0), st(3)
    cameraNative006e7f68_006e8338:
        MOV EAX,dword ptr [ESP + 08h]
    cameraNative006e7f68_006e833c:
        FLD dword ptr [ESP + 078h]
    cameraNative006e7f68_006e8340:
        FLD st(0)
    cameraNative006e7f68_006e8342:
        FMUL st(0), st(6)
    cameraNative006e7f68_006e8344:
        FADDP st(2),st(0)
    cameraNative006e7f68_006e8346:
        FXCH
    cameraNative006e7f68_006e8348:
        FDIV st(0),st(6)
    cameraNative006e7f68_006e834a:
        FLD st(1)
    cameraNative006e7f68_006e834c:
        FXCH
    cameraNative006e7f68_006e834e:
        FST dword ptr [ESP + 0d8h]
    cameraNative006e7f68_006e8355:
        FXCH
    cameraNative006e7f68_006e8357:
        FMUL st(0), st(4)
    cameraNative006e7f68_006e8359:
        FXCH st(3)
    cameraNative006e7f68_006e835b:
        FMUL st(0), st(4)
    cameraNative006e7f68_006e835d:
        FXCH
    cameraNative006e7f68_006e835f:
        FSTP dword ptr [ESP + 0ch]
    cameraNative006e7f68_006e8363:
        MOV EBX,dword ptr [ESP + 0ch]
    cameraNative006e7f68_006e8367:
        FLD dword ptr [ESP + 060h]
    cameraNative006e7f68_006e836b:
        FMUL st(0), st(5)
    cameraNative006e7f68_006e836d:
        FXCH st(3)
    cameraNative006e7f68_006e836f:
        FSUBP st(5),st(0)
    cameraNative006e7f68_006e8371:
        FXCH st(4)
    cameraNative006e7f68_006e8373:
        FDIV st(0),st(6)
    cameraNative006e7f68_006e8375:
        FXCH st(2)
    cameraNative006e7f68_006e8377:
        FCHS
    cameraNative006e7f68_006e8379:
        FMUL st(0), st(5)
    cameraNative006e7f68_006e837b:
        FXCH st(2)
    cameraNative006e7f68_006e837d:
        FST dword ptr [ESP + 010h]
    cameraNative006e7f68_006e8381:
        FXCH st(3)
    cameraNative006e7f68_006e8383:
        FADDP st(5),st(0)
    cameraNative006e7f68_006e8385:
        FXCH st(4)
    cameraNative006e7f68_006e8387:
        FDIV st(0),st(5)
    cameraNative006e7f68_006e8389:
        FST dword ptr [ESP + 014h]
    cameraNative006e7f68_006e838d:
        MOV EDI,dword ptr [ESP + 010h]
    cameraNative006e7f68_006e8391:
        FLD dword ptr [ESP + 070h]
    cameraNative006e7f68_006e8395:
        FMUL st(0), st(5)
    cameraNative006e7f68_006e8397:
        FLD dword ptr [ESP + 0cch]
    cameraNative006e7f68_006e839e:
        FSUBRP st(1), st(0)
    cameraNative006e7f68_006e83a0:
        FDIV st(0),st(6)
    cameraNative006e7f68_006e83a2:
        FST dword ptr [ESP + 018h]
    cameraNative006e7f68_006e83a6:
        FXCH st(2)
    cameraNative006e7f68_006e83a8:
        FMUL dword ptr [ESP + 07ch]
    cameraNative006e7f68_006e83ac:
        FLD dword ptr [ESP + 064h]
    cameraNative006e7f68_006e83b0:
        FMUL st(0), st(6)
    cameraNative006e7f68_006e83b2:
        FXCH st(6)
    cameraNative006e7f68_006e83b4:
        FADDP st(1), st(0)
    cameraNative006e7f68_006e83b6:
        FDIV st(0),st(6)
    cameraNative006e7f68_006e83b8:
        FXCH st(5)
    cameraNative006e7f68_006e83ba:
        FMULP st(4), st(0)
    cameraNative006e7f68_006e83bc:
        FXCH st(4)
    cameraNative006e7f68_006e83be:
        FST dword ptr [ESP + 01ch]
    cameraNative006e7f68_006e83c2:
        FLD dword ptr [ESP + 0c4h]
    cameraNative006e7f68_006e83c9:
        FSUBRP st(4),st(0)
    cameraNative006e7f68_006e83cb:
        FXCH st(5)
    cameraNative006e7f68_006e83cd:
        FDIVP st(3),st(0)
    cameraNative006e7f68_006e83cf:
        FXCH st(2)
    cameraNative006e7f68_006e83d1:
        FST dword ptr [ESP + 020h]
    cameraNative006e7f68_006e83d5:
        FLD dword ptr [ESP + 0d0h]
    cameraNative006e7f68_006e83dc:
        FCHS
    cameraNative006e7f68_006e83de:
        FMUL dword ptr [ESP + 09ch]
    cameraNative006e7f68_006e83e5:
        FLD dword ptr [ESP + 0d8h]
    cameraNative006e7f68_006e83ec:
        FLD dword ptr [ESP + 0a0h]
    cameraNative006e7f68_006e83f3:
        FMUL st(0), st(1)
    cameraNative006e7f68_006e83f5:
        FXCH
    cameraNative006e7f68_006e83f7:
        FSUBP st(2),st(0)
    cameraNative006e7f68_006e83f9:
        FMUL st(0), st(3)
    cameraNative006e7f68_006e83fb:
        FLD dword ptr [ESP + 0a4h]
    cameraNative006e7f68_006e8402:
        FMUL st(0), st(5)
    cameraNative006e7f68_006e8404:
        FXCH st(5)
    cameraNative006e7f68_006e8406:
        FSUBP st(2),st(0)
    cameraNative006e7f68_006e8408:
        FXCH
    cameraNative006e7f68_006e840a:
        FSTP dword ptr [ESP + 024h]
    cameraNative006e7f68_006e840e:
        FXCH st(3)
    cameraNative006e7f68_006e8410:
        FMUL st(0), st(5)
    cameraNative006e7f68_006e8412:
        FXCH st(3)
    cameraNative006e7f68_006e8414:
        FMULP st(4), st(0)
    cameraNative006e7f68_006e8416:
        FLD dword ptr [ESP + 0d4h]
    cameraNative006e7f68_006e841d:
        FCHS
    cameraNative006e7f68_006e841f:
        FXCH st(3)
    cameraNative006e7f68_006e8421:
        FMULP st(1), st(0)
    cameraNative006e7f68_006e8423:
        FXCH st(2)
    cameraNative006e7f68_006e8425:
        FMUL dword ptr [ESP + 09ch]
    cameraNative006e7f68_006e842c:
        FSUBRP st(1), st(0)
    cameraNative006e7f68_006e842e:
        FSUBRP st(3),st(0)
    cameraNative006e7f68_006e8430:
        FXCH st(2)
    cameraNative006e7f68_006e8432:
        FSTP dword ptr [ESP + 028h]
    cameraNative006e7f68_006e8436:
        FLD dword ptr [ESP + 0c8h]
    cameraNative006e7f68_006e843d:
        FCHS
    cameraNative006e7f68_006e843f:
        FMUL dword ptr [ESP + 09ch]
    cameraNative006e7f68_006e8446:
        FSUBRP st(1), st(0)
    cameraNative006e7f68_006e8448:
        FSUBRP st(1), st(0)
    cameraNative006e7f68_006e844a:
        FSTP dword ptr [ESP + 02ch]
    cameraNative006e7f68_006e844e:
        MOV dword ptr [EBP],EDX
    cameraNative006e7f68_006e8451:
        MOV dword ptr [EBP + 04h],ECX
    cameraNative006e7f68_006e8454:
        MOV dword ptr [EBP + 08h],EAX
    cameraNative006e7f68_006e8457:
        MOV dword ptr [EBP + 0ch],EBX
    cameraNative006e7f68_006e845a:
        MOV EAX,dword ptr [ESP + 014h]
    cameraNative006e7f68_006e845e:
        MOV dword ptr [EBP + 010h],EDI
    cameraNative006e7f68_006e8461:
        MOV dword ptr [EBP + 014h],EAX
    cameraNative006e7f68_006e8464:
        MOV EAX,dword ptr [ESP + 018h]
    cameraNative006e7f68_006e8468:
        MOV dword ptr [EBP + 018h],EAX
    cameraNative006e7f68_006e846b:
        MOV EAX,dword ptr [ESP + 01ch]
    cameraNative006e7f68_006e846f:
        MOV dword ptr [EBP + 01ch],EAX
    cameraNative006e7f68_006e8472:
        MOV EAX,dword ptr [ESP + 020h]
    cameraNative006e7f68_006e8476:
        MOV dword ptr [EBP + 020h],EAX
    cameraNative006e7f68_006e8479:
        MOV EAX,dword ptr [ESP + 024h]
    cameraNative006e7f68_006e847d:
        MOV dword ptr [EBP + 024h],EAX
    cameraNative006e7f68_006e8480:
        MOV EAX,dword ptr [ESP + 028h]
    cameraNative006e7f68_006e8484:
        MOV dword ptr [EBP + 028h],EAX
    cameraNative006e7f68_006e8487:
        MOV EAX,dword ptr [ESP + 02ch]
    cameraNative006e7f68_006e848b:
        MOV dword ptr [EBP + 02ch],EAX
    cameraNative006e7f68_006e848e:
        MOV EAX,01h
    cameraNative006e7f68_006e8493:
        ADD ESP,0dch
    cameraNative006e7f68_006e8499:
        POP EBX
    cameraNative006e7f68_006e849a:
        POP EBP
    cameraNative006e7f68_006e849b:
        POP EDI
    cameraNative006e7f68_006e849c:
        RET 08h
    cameraNative006e7f68_006e849f:
        XOR EAX,EAX
    cameraNative006e7f68_006e84a1:
        ADD ESP,0dch
    cameraNative006e7f68_006e84a7:
        POP EBX
    cameraNative006e7f68_006e84a8:
        POP EBP
    cameraNative006e7f68_006e84a9:
        POP EDI
    cameraNative006e7f68_006e84aa:
        RET 08h
    }
}
__declspec(naked) void cameraNative006e84b0() { //006e84b0
    __asm {
    cameraNative006e84b0_006e84b0:
        PUSH EBP
    cameraNative006e84b0_006e84b1:
        MOV EBP,ECX
    cameraNative006e84b0_006e84b3:
        TEST EBP,EBP
    cameraNative006e84b0_006e84b5:
        JZ cameraNative006e84b0_006e84cc
    cameraNative006e84b0_006e84b7:
        MOV ECX,dword ptr [EBP + 07ch]
    cameraNative006e84b0_006e84ba:
        TEST ECX,ECX
    cameraNative006e84b0_006e84bc:
        JZ cameraNative006e84b0_006e84cc
    cameraNative006e84b0_006e84be:
        MOV EAX,dword ptr [ECX]
    cameraNative006e84b0_006e84c0:
        PUSH 02h
    cameraNative006e84b0_006e84c2:
        CALL dword ptr [EAX + 08h]
    cameraNative006e84b0_006e84c5:
        MOVZX EAX,AL
    cameraNative006e84b0_006e84c8:
        TEST EAX,EAX
    cameraNative006e84b0_006e84ca:
        JNZ cameraNative006e84b0_006e84d0
    cameraNative006e84b0_006e84cc:
        XOR EAX,EAX
    cameraNative006e84b0_006e84ce:
        POP EBP
    cameraNative006e84b0_006e84cf:
        RET
    cameraNative006e84b0_006e84d0:
        MOV EDX,dword ptr [EBP + 07ch]
    cameraNative006e84b0_006e84d3:
        MOV EAX,dword ptr [EDX + 04h]
    cameraNative006e84b0_006e84d6:
        POP EBP
    cameraNative006e84b0_006e84d7:
        RET
    }
}
__declspec(naked) void cameraNative006e8a74() { //006e8a74
    __asm {
    cameraNative006e8a74_006e8a74:
        PUSH EDI
    cameraNative006e8a74_006e8a75:
        PUSH EBP
    cameraNative006e8a74_006e8a76:
        SUB ESP,070h
    cameraNative006e8a74_006e8a79:
        MOV EBP,dword ptr [ESP + 080h]
    cameraNative006e8a74_006e8a80:
        MOV ECX,EBP
    cameraNative006e8a74_006e8a82:
        CALL cameraNative006e84b0
    cameraNative006e8a74_006e8a87:
        MOV EDI,EAX
    cameraNative006e8a74_006e8a89:
        TEST EDI,EDI
    cameraNative006e8a74_006e8a8b:
        JZ cameraNative006e8a74_006e8d8e
    cameraNative006e8a74_006e8a91:
        MOV EDX,07f7fffffh
    cameraNative006e8a74_006e8a96:
        MOV EAX,0ff7fffffh
    cameraNative006e8a74_006e8a9b:
        XOR ECX,ECX
    cameraNative006e8a74_006e8a9d:
        MOV dword ptr [ESP + 028h],EDX
    cameraNative006e8a74_006e8aa1:
        MOV dword ptr [ESP + 02ch],EDX
    cameraNative006e8a74_006e8aa5:
        MOV dword ptr [ESP + 030h],EDX
    cameraNative006e8a74_006e8aa9:
        MOV dword ptr [ESP + 01ch],EAX
    cameraNative006e8a74_006e8aad:
        MOV dword ptr [ESP + 020h],EAX
    cameraNative006e8a74_006e8ab1:
        MOV dword ptr [ESP + 024h],EAX
    cameraNative006e8a74_006e8ab5:
        MOV dword ptr [ESP + 010h],EDX
    cameraNative006e8a74_006e8ab9:
        MOV dword ptr [ESP + 014h],EDX
    cameraNative006e8a74_006e8abd:
        MOV dword ptr [ESP + 018h],EDX
    cameraNative006e8a74_006e8ac1:
        MOV dword ptr [ESP + 04ch],07f7fffffh
    cameraNative006e8a74_006e8ac9:
        MOV dword ptr [ESP + 050h],07f7fffffh
    cameraNative006e8a74_006e8ad1:
        MOV dword ptr [ESP + 054h],07f7fffffh
    cameraNative006e8a74_006e8ad9:
        MOV dword ptr [ESP + 04h],EAX
    cameraNative006e8a74_006e8add:
        MOV dword ptr [ESP + 08h],EAX
    cameraNative006e8a74_006e8ae1:
        MOV dword ptr [ESP + 0ch],EAX
    cameraNative006e8a74_006e8ae5:
        MOV dword ptr [ESP + 058h],0ff7fffffh
    cameraNative006e8a74_006e8aed:
        MOV dword ptr [ESP + 05ch],0ff7fffffh
    cameraNative006e8a74_006e8af5:
        MOV dword ptr [ESP + 060h],0ff7fffffh
    cameraNative006e8a74_006e8afd:
        CMP dword ptr [EDI + 04h],00h
    cameraNative006e8a74_006e8b01:
        JLE cameraNative006e8a74_006e8d81
    cameraNative006e8a74_006e8b07:
        LEA EAX,[ECX + ECX*01h]
    cameraNative006e8a74_006e8b0a:
        ADD EAX,EAX
    cameraNative006e8a74_006e8b0c:
        LEA EDX,[EAX + EAX*01h]
    cameraNative006e8a74_006e8b0f:
        ADD EDX,EAX
    cameraNative006e8a74_006e8b11:
        MOV dword ptr [ESP],ESI
    cameraNative006e8a74_006e8b14:
        MOV ESI,dword ptr [EDI + 08h]
    cameraNative006e8a74_006e8b17:
        INC ECX
    cameraNative006e8a74_006e8b18:
        FLD dword ptr [EBP + 044h]
    cameraNative006e8a74_006e8b1b:
        FMUL dword ptr [EDX + ESI*01h]
    cameraNative006e8a74_006e8b1e:
        FLD dword ptr [EBP + 050h]
    cameraNative006e8a74_006e8b21:
        FMUL dword ptr [EDX + ESI*01h + 04h]
    cameraNative006e8a74_006e8b25:
        FADDP st(1), st(0)
    cameraNative006e8a74_006e8b27:
        FLD dword ptr [EBP + 05ch]
    cameraNative006e8a74_006e8b2a:
        FMUL dword ptr [EDX + ESI*01h + 08h]
    cameraNative006e8a74_006e8b2e:
        FADDP st(1), st(0)
    cameraNative006e8a74_006e8b30:
        FADD dword ptr [EBP + 068h]
    cameraNative006e8a74_006e8b33:
        FST dword ptr [ESP + 064h]
    cameraNative006e8a74_006e8b37:
        FLD dword ptr [EBP + 048h]
    cameraNative006e8a74_006e8b3a:
        FMUL dword ptr [EDX + ESI*01h]
    cameraNative006e8a74_006e8b3d:
        FLD dword ptr [EBP + 054h]
    cameraNative006e8a74_006e8b40:
        FMUL dword ptr [EDX + ESI*01h + 04h]
    cameraNative006e8a74_006e8b44:
        FADDP st(1), st(0)
    cameraNative006e8a74_006e8b46:
        FLD dword ptr [EBP + 060h]
    cameraNative006e8a74_006e8b49:
        FMUL dword ptr [EDX + ESI*01h + 08h]
    cameraNative006e8a74_006e8b4d:
        FADDP st(1), st(0)
    cameraNative006e8a74_006e8b4f:
        FADD dword ptr [EBP + 06ch]
    cameraNative006e8a74_006e8b52:
        FSTP dword ptr [ESP + 068h]
    cameraNative006e8a74_006e8b56:
        FLD dword ptr [EBP + 04ch]
    cameraNative006e8a74_006e8b59:
        FMUL dword ptr [EDX + ESI*01h]
    cameraNative006e8a74_006e8b5c:
        FLD dword ptr [EBP + 058h]
    cameraNative006e8a74_006e8b5f:
        FMUL dword ptr [EDX + ESI*01h + 04h]
    cameraNative006e8a74_006e8b63:
        FADDP st(1), st(0)
    cameraNative006e8a74_006e8b65:
        FLD dword ptr [EBP + 064h]
    cameraNative006e8a74_006e8b68:
        FMUL dword ptr [EDX + ESI*01h + 08h]
    cameraNative006e8a74_006e8b6c:
        FADDP st(1), st(0)
    cameraNative006e8a74_006e8b6e:
        ADD EDX,0ch
    cameraNative006e8a74_006e8b71:
        FADD dword ptr [EBP + 070h]
    cameraNative006e8a74_006e8b74:
        FSTP dword ptr [ESP + 06ch]
    cameraNative006e8a74_006e8b78:
        FLD dword ptr [ESP + 04ch]
    cameraNative006e8a74_006e8b7c:
        FCOM
    cameraNative006e8a74_006e8b7e:
        FNSTSW AX
    cameraNative006e8a74_006e8b80:
        SAHF
    cameraNative006e8a74_006e8b81:
        FXCH
    cameraNative006e8a74_006e8b83:
        JBE cameraNative006e8a74_006e8b87
    cameraNative006e8a74_006e8b85:
        FST st(1)
    cameraNative006e8a74_006e8b87:
        FXCH
    cameraNative006e8a74_006e8b89:
        FST dword ptr [ESP + 04ch]
    cameraNative006e8a74_006e8b8d:
        FLD dword ptr [ESP + 058h]
    cameraNative006e8a74_006e8b91:
        FCOM st(2)
    cameraNative006e8a74_006e8b93:
        FNSTSW AX
    cameraNative006e8a74_006e8b95:
        SAHF
    cameraNative006e8a74_006e8b96:
        JC cameraNative006e8a74_006e8b9a
    cameraNative006e8a74_006e8b98:
        FST st(2)
    cameraNative006e8a74_006e8b9a:
        FSTP st(0)
    cameraNative006e8a74_006e8b9c:
        FXCH
    cameraNative006e8a74_006e8b9e:
        FST dword ptr [ESP + 058h]
    cameraNative006e8a74_006e8ba2:
        FLD dword ptr [ESP + 068h]
    cameraNative006e8a74_006e8ba6:
        FLD dword ptr [ESP + 050h]
    cameraNative006e8a74_006e8baa:
        FCOM
    cameraNative006e8a74_006e8bac:
        FNSTSW AX
    cameraNative006e8a74_006e8bae:
        SAHF
    cameraNative006e8a74_006e8baf:
        FXCH
    cameraNative006e8a74_006e8bb1:
        JBE cameraNative006e8a74_006e8bb5
    cameraNative006e8a74_006e8bb3:
        FST st(1)
    cameraNative006e8a74_006e8bb5:
        FXCH
    cameraNative006e8a74_006e8bb7:
        FSTP dword ptr [ESP + 050h]
    cameraNative006e8a74_006e8bbb:
        FLD dword ptr [ESP + 05ch]
    cameraNative006e8a74_006e8bbf:
        FCOM
    cameraNative006e8a74_006e8bc1:
        FNSTSW AX
    cameraNative006e8a74_006e8bc3:
        SAHF
    cameraNative006e8a74_006e8bc4:
        JC cameraNative006e8a74_006e8bc8
    cameraNative006e8a74_006e8bc6:
        FST st(1)
    cameraNative006e8a74_006e8bc8:
        FSTP st(0)
    cameraNative006e8a74_006e8bca:
        FSTP dword ptr [ESP + 05ch]
    cameraNative006e8a74_006e8bce:
        FLD dword ptr [ESP + 06ch]
    cameraNative006e8a74_006e8bd2:
        FLD dword ptr [ESP + 054h]
    cameraNative006e8a74_006e8bd6:
        FCOM
    cameraNative006e8a74_006e8bd8:
        FNSTSW AX
    cameraNative006e8a74_006e8bda:
        SAHF
    cameraNative006e8a74_006e8bdb:
        FXCH
    cameraNative006e8a74_006e8bdd:
        JBE cameraNative006e8a74_006e8be1
    cameraNative006e8a74_006e8bdf:
        FST st(1)
    cameraNative006e8a74_006e8be1:
        FXCH
    cameraNative006e8a74_006e8be3:
        FSTP dword ptr [ESP + 054h]
    cameraNative006e8a74_006e8be7:
        FLD dword ptr [ESP + 060h]
    cameraNative006e8a74_006e8beb:
        FCOM
    cameraNative006e8a74_006e8bed:
        FNSTSW AX
    cameraNative006e8a74_006e8bef:
        SAHF
    cameraNative006e8a74_006e8bf0:
        JC cameraNative006e8a74_006e8bf4
    cameraNative006e8a74_006e8bf2:
        FST st(1)
    cameraNative006e8a74_006e8bf4:
        FSTP st(0)
    cameraNative006e8a74_006e8bf6:
        FSTP dword ptr [ESP + 060h]
    cameraNative006e8a74_006e8bfa:
        CMP ECX,dword ptr [EDI + 04h]
    cameraNative006e8a74_006e8bfd:
        JGE cameraNative006e8a74_006e8c08
    cameraNative006e8a74_006e8bff:
        FSTP st(1)
    cameraNative006e8a74_006e8c01:
        FSTP st(0)
    cameraNative006e8a74_006e8c03:
        JMP cameraNative006e8a74_006e8b14
    cameraNative006e8a74_006e8c08:
        MOV ESI,dword ptr [ESP]
    cameraNative006e8a74_006e8c0b:
        FCOMPP
    cameraNative006e8a74_006e8c0d:
        FNSTSW AX
    cameraNative006e8a74_006e8c0f:
        SAHF
    cameraNative006e8a74_006e8c10:
        JC cameraNative006e8a74_006e8c2c
    cameraNative006e8a74_006e8c12:
        FLD dword ptr [ESP + 050h]
    cameraNative006e8a74_006e8c16:
        FCOMP dword ptr [ESP + 05ch]
    cameraNative006e8a74_006e8c1a:
        FNSTSW AX
    cameraNative006e8a74_006e8c1c:
        SAHF
    cameraNative006e8a74_006e8c1d:
        JA cameraNative006e8a74_006e8c2c
    cameraNative006e8a74_006e8c1f:
        FLD dword ptr [ESP + 054h]
    cameraNative006e8a74_006e8c23:
        FCOMP dword ptr [ESP + 060h]
    cameraNative006e8a74_006e8c27:
        FNSTSW AX
    cameraNative006e8a74_006e8c29:
        SAHF
    cameraNative006e8a74_006e8c2a:
        JBE cameraNative006e8a74_006e8c33
    cameraNative006e8a74_006e8c2c:
        MOV EAX,01h
    cameraNative006e8a74_006e8c31:
        JMP cameraNative006e8a74_006e8c35
    cameraNative006e8a74_006e8c33:
        XOR EAX,EAX
    cameraNative006e8a74_006e8c35:
        TEST EAX,EAX
    cameraNative006e8a74_006e8c37:
        JZ cameraNative006e8a74_006e8ce6
    cameraNative006e8a74_006e8c3d:
        MOV EAX,dword ptr [EBP + 068h]
    cameraNative006e8a74_006e8c40:
        MOV EDX,dword ptr [EBP + 06ch]
    cameraNative006e8a74_006e8c43:
        MOV ECX,dword ptr [EBP + 070h]
    cameraNative006e8a74_006e8c46:
        MOV dword ptr [ESP + 040h],03f800000h
    cameraNative006e8a74_006e8c4e:
        XOR EDI,EDI
    cameraNative006e8a74_006e8c50:
        MOV dword ptr [ESP + 044h],EDI
    cameraNative006e8a74_006e8c54:
        MOV dword ptr [ESP + 048h],EDI
    cameraNative006e8a74_006e8c58:
        FLD dword ptr [EBP + 044h]
    cameraNative006e8a74_006e8c5b:
        FMUL dword ptr [ESP + 040h]
    cameraNative006e8a74_006e8c5f:
        FLD dword ptr [EBP + 050h]
    cameraNative006e8a74_006e8c62:
        FMUL dword ptr [ESP + 044h]
    cameraNative006e8a74_006e8c66:
        FADDP st(1), st(0)
    cameraNative006e8a74_006e8c68:
        FLD dword ptr [EBP + 05ch]
    cameraNative006e8a74_006e8c6b:
        FMUL dword ptr [ESP + 048h]
    cameraNative006e8a74_006e8c6f:
        FADDP st(1), st(0)
    cameraNative006e8a74_006e8c71:
        FADD dword ptr [EBP + 068h]
    cameraNative006e8a74_006e8c74:
        FST dword ptr [ESP + 034h]
    cameraNative006e8a74_006e8c78:
        FLD dword ptr [EBP + 048h]
    cameraNative006e8a74_006e8c7b:
        FXCH
    cameraNative006e8a74_006e8c7d:
        FMUL st(0), st(0)
    cameraNative006e8a74_006e8c7f:
        FXCH
    cameraNative006e8a74_006e8c81:
        FMUL dword ptr [ESP + 040h]
    cameraNative006e8a74_006e8c85:
        FLD dword ptr [EBP + 054h]
    cameraNative006e8a74_006e8c88:
        FMUL dword ptr [ESP + 044h]
    cameraNative006e8a74_006e8c8c:
        FADDP st(1), st(0)
    cameraNative006e8a74_006e8c8e:
        FLD dword ptr [EBP + 060h]
    cameraNative006e8a74_006e8c91:
        FMUL dword ptr [ESP + 048h]
    cameraNative006e8a74_006e8c95:
        FADDP st(1), st(0)
    cameraNative006e8a74_006e8c97:
        FADD dword ptr [EBP + 06ch]
    cameraNative006e8a74_006e8c9a:
        FST dword ptr [ESP + 038h]
    cameraNative006e8a74_006e8c9e:
        FMUL st(0), st(0)
    cameraNative006e8a74_006e8ca0:
        FADDP st(1), st(0)
    cameraNative006e8a74_006e8ca2:
        FLD dword ptr [EBP + 04ch]
    cameraNative006e8a74_006e8ca5:
        FMUL dword ptr [ESP + 040h]
    cameraNative006e8a74_006e8ca9:
        FLD dword ptr [EBP + 058h]
    cameraNative006e8a74_006e8cac:
        FMUL dword ptr [ESP + 044h]
    cameraNative006e8a74_006e8cb0:
        FADDP st(1), st(0)
    cameraNative006e8a74_006e8cb2:
        FLD dword ptr [EBP + 064h]
    cameraNative006e8a74_006e8cb5:
        FMUL dword ptr [ESP + 048h]
    cameraNative006e8a74_006e8cb9:
        FADDP st(1), st(0)
    cameraNative006e8a74_006e8cbb:
        FADD dword ptr [EBP + 070h]
    cameraNative006e8a74_006e8cbe:
        MOV EBP,dword ptr [ESP + 07ch]
    cameraNative006e8a74_006e8cc2:
        FST dword ptr [ESP + 03ch]
    cameraNative006e8a74_006e8cc6:
        FMUL st(0), st(0)
    cameraNative006e8a74_006e8cc8:
        FADDP st(1), st(0)
    cameraNative006e8a74_006e8cca:
        FSQRT
    cameraNative006e8a74_006e8ccc:
        FLD st(0)
    cameraNative006e8a74_006e8cce:
        FMUL st(0), st(0)
    cameraNative006e8a74_006e8cd0:
        MOV dword ptr [EBP],EAX
    cameraNative006e8a74_006e8cd3:
        MOV dword ptr [EBP + 04h],EDX
    cameraNative006e8a74_006e8cd6:
        MOV dword ptr [EBP + 08h],ECX
    cameraNative006e8a74_006e8cd9:
        FXCH
    cameraNative006e8a74_006e8cdb:
        FSTP dword ptr [EBP + 0ch]
    cameraNative006e8a74_006e8cde:
        FSTP dword ptr [EBP + 010h]
    cameraNative006e8a74_006e8ce1:
        JMP cameraNative006e8a74_006e8d74
    cameraNative006e8a74_006e8ce6:
        FLD dword ptr [ESP + 058h]
    cameraNative006e8a74_006e8cea:
        MOV EAX,dword ptr [ESP + 07ch]
    cameraNative006e8a74_006e8cee:
        FLD dword ptr [ESP + 04ch]
    cameraNative006e8a74_006e8cf2:
        FLD st(0)
    cameraNative006e8a74_006e8cf4:
        FADD st(0),st(2)
    cameraNative006e8a74_006e8cf6:
        FLD dword ptr [ESP + 05ch]
    cameraNative006e8a74_006e8cfa:
        FXCH st(2)
    cameraNative006e8a74_006e8cfc:
        FSUBP st(3),st(0)
    cameraNative006e8a74_006e8cfe:
        FLD dword ptr [ESP + 050h]
    cameraNative006e8a74_006e8d02:
        FLD st(0)
    cameraNative006e8a74_006e8d04:
        FADD st(0),st(3)
    cameraNative006e8a74_006e8d06:
        FLD dword ptr [ESP + 054h]
    cameraNative006e8a74_006e8d0a:
        FXCH st(2)
    cameraNative006e8a74_006e8d0c:
        FSUBP st(4),st(0)
    cameraNative006e8a74_006e8d0e:
        FLD dword ptr [ESP + 060h]
    cameraNative006e8a74_006e8d12:
        FADD st(2),st(0)
    cameraNative006e8a74_006e8d14:
        FXCH st(3)
    cameraNative006e8a74_006e8d16:
        FMUL dword ptr [cameraConstant00904a24]
    cameraNative006e8a74_006e8d1c:
        FXCH
    cameraNative006e8a74_006e8d1e:
        FMUL dword ptr [cameraConstant00904a24]
    cameraNative006e8a74_006e8d24:
        FXCH st(2)
    cameraNative006e8a74_006e8d26:
        FMUL dword ptr [cameraConstant00904a24]
    cameraNative006e8a74_006e8d2c:
        FXCH st(3)
    cameraNative006e8a74_006e8d2e:
        FSUB dword ptr [ESP + 054h]
    cameraNative006e8a74_006e8d32:
        FXCH st(5)
    cameraNative006e8a74_006e8d34:
        FMUL dword ptr [cameraConstant00904a24]
    cameraNative006e8a74_006e8d3a:
        FMUL st(0), st(0)
    cameraNative006e8a74_006e8d3c:
        FXCH st(4)
    cameraNative006e8a74_006e8d3e:
        FMUL dword ptr [cameraConstant00904a24]
    cameraNative006e8a74_006e8d44:
        FMUL st(0), st(0)
    cameraNative006e8a74_006e8d46:
        FADDP st(4),st(0)
    cameraNative006e8a74_006e8d48:
        FXCH st(4)
    cameraNative006e8a74_006e8d4a:
        FMUL dword ptr [cameraConstant00904a24]
    cameraNative006e8a74_006e8d50:
        FMUL st(0), st(0)
    cameraNative006e8a74_006e8d52:
        FADDP st(3),st(0)
    cameraNative006e8a74_006e8d54:
        FXCH st(2)
    cameraNative006e8a74_006e8d56:
        FSQRT
    cameraNative006e8a74_006e8d58:
        FMUL dword ptr [cameraConstant00904a28]
    cameraNative006e8a74_006e8d5e:
        FLD st(0)
    cameraNative006e8a74_006e8d60:
        FMUL st(0), st(0)
    cameraNative006e8a74_006e8d62:
        FXCH st(4)
    cameraNative006e8a74_006e8d64:
        FSTP dword ptr [EAX]
    cameraNative006e8a74_006e8d66:
        FXCH st(2)
    cameraNative006e8a74_006e8d68:
        FSTP dword ptr [EAX + 04h]
    cameraNative006e8a74_006e8d6b:
        FSTP dword ptr [EAX + 08h]
    cameraNative006e8a74_006e8d6e:
        FSTP dword ptr [EAX + 0ch]
    cameraNative006e8a74_006e8d71:
        FSTP dword ptr [EAX + 010h]
    cameraNative006e8a74_006e8d74:
        MOV EAX,01h
    cameraNative006e8a74_006e8d79:
        ADD ESP,070h
    cameraNative006e8a74_006e8d7c:
        POP EBP
    cameraNative006e8a74_006e8d7d:
        POP EDI
    cameraNative006e8a74_006e8d7e:
        RET 08h
    cameraNative006e8a74_006e8d81:
        FLD dword ptr [ESP + 04ch]
    cameraNative006e8a74_006e8d85:
        FLD dword ptr [ESP + 058h]
    cameraNative006e8a74_006e8d89:
        JMP cameraNative006e8a74_006e8c0b
    cameraNative006e8a74_006e8d8e:
        XOR EAX,EAX
    cameraNative006e8a74_006e8d90:
        ADD ESP,070h
    cameraNative006e8a74_006e8d93:
        POP EBP
    cameraNative006e8a74_006e8d94:
        POP EDI
    cameraNative006e8a74_006e8d95:
        RET 08h
    }
}
__declspec(naked) void cameraNative006ed6f4() { //006ed6f4
    __asm {
    cameraNative006ed6f4_006ed6f4:
        PUSH EBX
    cameraNative006ed6f4_006ed6f5:
        MOV EAX,dword ptr [ECX + 08h]
    cameraNative006ed6f4_006ed6f8:
        XOR EDX,EDX
    cameraNative006ed6f4_006ed6fa:
        CMP dword ptr [ECX + 0ch],00h
    cameraNative006ed6f4_006ed6fe:
        JBE cameraNative006ed6f4_006ed74d
    cameraNative006ed6f4_006ed700:
        FLD dword ptr [cameraConstant00904ad8]
    cameraNative006ed6f4_006ed706:
        LEA EBX,[EDX + EDX*01h]
    cameraNative006ed6f4_006ed709:
        ADD EBX,EBX
    cameraNative006ed6f4_006ed70b:
        SUB EBX,EDX
    cameraNative006ed6f4_006ed70d:
        LEA EBX,[EDX + EBX*04h]
    cameraNative006ed6f4_006ed710:
        ADD EBX,EBX
    cameraNative006ed6f4_006ed712:
        ADD EBX,EBX
    cameraNative006ed6f4_006ed714:
        LEA EBX,[EAX + EBX*01h + 030h]
    cameraNative006ed6f4_006ed718:
        FLD dword ptr [EBX]
    cameraNative006ed6f4_006ed71a:
        FMUL dword ptr [ESP + 08h]
    cameraNative006ed6f4_006ed71e:
        FCOM
    cameraNative006ed6f4_006ed720:
        FNSTSW AX
    cameraNative006ed6f4_006ed722:
        SAHF
    cameraNative006ed6f4_006ed723:
        JNC cameraNative006ed6f4_006ed72f
    cameraNative006ed6f4_006ed725:
        FSTP st(0)
    cameraNative006ed6f4_006ed727:
        FLD dword ptr [cameraConstant00904ad8]
    cameraNative006ed6f4_006ed72d:
        JMP cameraNative006ed6f4_006ed740
    cameraNative006ed6f4_006ed72f:
        FLD dword ptr [cameraConstant00904adc]
    cameraNative006ed6f4_006ed735:
        FCOM
    cameraNative006ed6f4_006ed737:
        FNSTSW AX
    cameraNative006ed6f4_006ed739:
        SAHF
    cameraNative006ed6f4_006ed73a:
        JNC cameraNative006ed6f4_006ed73e
    cameraNative006ed6f4_006ed73c:
        FST st(1)
    cameraNative006ed6f4_006ed73e:
        FSTP st(0)
    cameraNative006ed6f4_006ed740:
        FSTP dword ptr [EBX]
    cameraNative006ed6f4_006ed742:
        ADD EBX,034h
    cameraNative006ed6f4_006ed745:
        INC EDX
    cameraNative006ed6f4_006ed746:
        CMP EDX,dword ptr [ECX + 0ch]
    cameraNative006ed6f4_006ed749:
        JC cameraNative006ed6f4_006ed718
    cameraNative006ed6f4_006ed74b:
        FSTP st(0)
    cameraNative006ed6f4_006ed74d:
        POP EBX
    cameraNative006ed6f4_006ed74e:
        RET 04h
    }
}
__declspec(naked) void cameraNative006ed754() { //006ed754
    __asm {
    cameraNative006ed754_006ed754:
        PUSH EBX
    cameraNative006ed754_006ed755:
        MOV EDX,dword ptr [ECX + 08h]
    cameraNative006ed754_006ed758:
        FLD dword ptr [ESP + 08h]
    cameraNative006ed754_006ed75c:
        FLD dword ptr [cameraConstant00904ae0]
    cameraNative006ed754_006ed762:
        FCOM
    cameraNative006ed754_006ed764:
        FNSTSW AX
    cameraNative006ed754_006ed766:
        SAHF
    cameraNative006ed754_006ed767:
        JBE cameraNative006ed754_006ed76d
    cameraNative006ed754_006ed769:
        FSTP st(1)
    cameraNative006ed754_006ed76b:
        JMP cameraNative006ed754_006ed782
    cameraNative006ed754_006ed76d:
        FSTP st(0)
    cameraNative006ed754_006ed76f:
        FLD dword ptr [cameraConstant00904ae4]
    cameraNative006ed754_006ed775:
        FCOM
    cameraNative006ed754_006ed777:
        FNSTSW AX
    cameraNative006ed754_006ed779:
        SAHF
    cameraNative006ed754_006ed77a:
        FXCH
    cameraNative006ed754_006ed77c:
        JC cameraNative006ed754_006ed780
    cameraNative006ed754_006ed77e:
        FST st(1)
    cameraNative006ed754_006ed780:
        FSTP st(0)
    cameraNative006ed754_006ed782:
        XOR EAX,EAX
    cameraNative006ed754_006ed784:
        CMP dword ptr [ECX + 0ch],00h
    cameraNative006ed754_006ed788:
        JBE cameraNative006ed754_006ed7ab
    cameraNative006ed754_006ed78a:
        LEA EBX,[EAX + EAX*01h]
    cameraNative006ed754_006ed78d:
        ADD EBX,EBX
    cameraNative006ed754_006ed78f:
        SUB EBX,EAX
    cameraNative006ed754_006ed791:
        LEA EBX,[EAX + EBX*04h]
    cameraNative006ed754_006ed794:
        ADD EBX,EBX
    cameraNative006ed754_006ed796:
        ADD EBX,EBX
    cameraNative006ed754_006ed798:
        FST dword ptr [EBX + EDX*01h + 030h]
    cameraNative006ed754_006ed79c:
        ADD EBX,034h
    cameraNative006ed754_006ed79f:
        INC EAX
    cameraNative006ed754_006ed7a0:
        CMP EAX,dword ptr [ECX + 0ch]
    cameraNative006ed754_006ed7a3:
        JC cameraNative006ed754_006ed798
    cameraNative006ed754_006ed7a5:
        FSTP st(0)
    cameraNative006ed754_006ed7a7:
        POP EBX
    cameraNative006ed754_006ed7a8:
        RET 04h
    cameraNative006ed754_006ed7ab:
        FSTP st(0)
    cameraNative006ed754_006ed7ad:
        POP EBX
    cameraNative006ed754_006ed7ae:
        RET 04h
    }
}
__declspec(naked) void cameraNative006ed7b4() { //006ed7b4
    __asm {
    cameraNative006ed7b4_006ed7b4:
        PUSH EDI
    cameraNative006ed7b4_006ed7b5:
        PUSH EBX
    cameraNative006ed7b4_006ed7b6:
        SUB ESP,08h
    cameraNative006ed7b4_006ed7b9:
        MOV EDI,ECX
    cameraNative006ed7b4_006ed7bb:
        MOV EBX,dword ptr [EDI + 08h]
    cameraNative006ed7b4_006ed7be:
        FLD dword ptr [ESP + 014h]
    cameraNative006ed7b4_006ed7c2:
        FMUL dword ptr [cameraConstant00904ae8]
    cameraNative006ed7b4_006ed7c8:
        FDIV double ptr [cameraConstant009049c0]
    cameraNative006ed7b4_006ed7ce:
        FMUL double ptr [cameraConstant009049c8]
    cameraNative006ed7b4_006ed7d4:
        FSTP double ptr [ESP]
    cameraNative006ed7b4_006ed7d7:
        CALL cameraTanDouble
    cameraNative006ed7b4_006ed7dc:
        XOR EDX,EDX
    cameraNative006ed7b4_006ed7de:
        CMP dword ptr [EDI + 0ch],00h
    cameraNative006ed7b4_006ed7e2:
        FDIVR double ptr [cameraConstant009049d0]
    cameraNative006ed7b4_006ed7e8:
        JBE cameraNative006ed7b4_006ed80f
    cameraNative006ed7b4_006ed7ea:
        LEA EAX,[EDX + EDX*01h]
    cameraNative006ed7b4_006ed7ed:
        ADD EAX,EAX
    cameraNative006ed7b4_006ed7ef:
        SUB EAX,EDX
    cameraNative006ed7b4_006ed7f1:
        LEA EAX,[EDX + EAX*04h]
    cameraNative006ed7b4_006ed7f4:
        ADD EAX,EAX
    cameraNative006ed7b4_006ed7f6:
        ADD EAX,EAX
    cameraNative006ed7b4_006ed7f8:
        FST dword ptr [EAX + EBX*01h + 02ch]
    cameraNative006ed7b4_006ed7fc:
        ADD EAX,034h
    cameraNative006ed7b4_006ed7ff:
        INC EDX
    cameraNative006ed7b4_006ed800:
        CMP EDX,dword ptr [EDI + 0ch]
    cameraNative006ed7b4_006ed803:
        JC cameraNative006ed7b4_006ed7f8
    cameraNative006ed7b4_006ed805:
        FSTP st(0)
    cameraNative006ed7b4_006ed807:
        ADD ESP,08h
    cameraNative006ed7b4_006ed80a:
        POP EBX
    cameraNative006ed7b4_006ed80b:
        POP EDI
    cameraNative006ed7b4_006ed80c:
        RET 04h
    cameraNative006ed7b4_006ed80f:
        FSTP st(0)
    cameraNative006ed7b4_006ed811:
        ADD ESP,08h
    cameraNative006ed7b4_006ed814:
        POP EBX
    cameraNative006ed7b4_006ed815:
        POP EDI
    cameraNative006ed7b4_006ed816:
        RET 04h
    }
}
