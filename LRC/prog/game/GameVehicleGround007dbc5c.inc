// Complete native007dbc5c from output/garage_ground_normal_trace.
// Local compiled source; no original executable addresses or callbacks.
    native_007dbc5c:
        PUSH EDI
    native_007dbc5d:
        PUSH ESI
    native_007dbc5e:
        PUSH EBP
    native_007dbc5f:
        PUSH EBX
    native_007dbc60:
        SUB ESP,0x48
    native_007dbc63:
        MOV EBP,ECX
    native_007dbc65:
        MOV EBX,dword ptr [ESP + 0x5c]
    native_007dbc69:
        FLD dword ptr [EBP + 0x2c]
    native_007dbc6c:
        FLD dword ptr [EBP + 0x38]
    native_007dbc6f:
        FCOM ST(1)
    native_007dbc71:
        FNSTSW AX
    native_007dbc73:
        SAHF
    native_007dbc74:
        JC native_007dbc8c
    native_007dbc76:
        FLD dword ptr [EBP + 0x30]
    native_007dbc79:
        FCOMP dword ptr [EBP + 0x3c]
    native_007dbc7c:
        FNSTSW AX
    native_007dbc7e:
        SAHF
    native_007dbc7f:
        JA native_007dbc8c
    native_007dbc81:
        FLD dword ptr [EBP + 0x34]
    native_007dbc84:
        FCOMP dword ptr [EBP + 0x40]
    native_007dbc87:
        FNSTSW AX
    native_007dbc89:
        SAHF
    native_007dbc8a:
        JBE native_007dbc93
    native_007dbc8c:
        MOV EAX,0x1
    native_007dbc91:
        JMP native_007dbc95
    native_007dbc93:
        XOR EAX,EAX
    native_007dbc95:
        TEST EAX,EAX
    native_007dbc97:
        JNZ native_007dbd0a
    native_007dbc99:
        FXCH ST(1)
    native_007dbc9b:
        FCOMP dword ptr [EBX + 0x8c]
    native_007dbca1:
        FNSTSW AX
    native_007dbca3:
        SAHF
    native_007dbca4:
        JA native_007dbd04
    native_007dbca6:
        FCOMP dword ptr [EBX + 0x80]
    native_007dbcac:
        FNSTSW AX
    native_007dbcae:
        SAHF
    native_007dbcaf:
        JC native_007dbd00
    native_007dbcb1:
        FLD dword ptr [EBP + 0x30]
    native_007dbcb4:
        FCOMP dword ptr [EBX + 0x90]
    native_007dbcba:
        FNSTSW AX
    native_007dbcbc:
        SAHF
    native_007dbcbd:
        JA native_007dbcfc
    native_007dbcbf:
        FLD dword ptr [EBP + 0x3c]
    native_007dbcc2:
        FCOMP dword ptr [EBX + 0x84]
    native_007dbcc8:
        FNSTSW AX
    native_007dbcca:
        SAHF
    native_007dbccb:
        JC native_007dbcf8
    native_007dbccd:
        FLD dword ptr [EBP + 0x34]
    native_007dbcd0:
        FCOMP dword ptr [EBX + 0x94]
    native_007dbcd6:
        FNSTSW AX
    native_007dbcd8:
        SAHF
    native_007dbcd9:
        JA native_007dbcf4
    native_007dbcdb:
        FLD dword ptr [EBP + 0x40]
    native_007dbcde:
        FCOMP dword ptr [EBX + 0x88]
    native_007dbce4:
        FNSTSW AX
    native_007dbce6:
        SAHF
    native_007dbce7:
        JNC native_007dbced
    native_007dbce9:
        XOR EAX,EAX
    native_007dbceb:
        JMP native_007dbd10
    native_007dbced:
        MOV EAX,0x1
    native_007dbcf2:
        JMP native_007dbd10
    native_007dbcf4:
        XOR EAX,EAX
    native_007dbcf6:
        JMP native_007dbd10
    native_007dbcf8:
        XOR EAX,EAX
    native_007dbcfa:
        JMP native_007dbd10
    native_007dbcfc:
        XOR EAX,EAX
    native_007dbcfe:
        JMP native_007dbd10
    native_007dbd00:
        XOR EAX,EAX
    native_007dbd02:
        JMP native_007dbd10
    native_007dbd04:
        FSTP ST(0)
    native_007dbd06:
        XOR EAX,EAX
    native_007dbd08:
        JMP native_007dbd10
    native_007dbd0a:
        FSTP ST(1)
    native_007dbd0c:
        FSTP ST(0)
    native_007dbd0e:
        XOR EAX,EAX
    native_007dbd10:
        TEST EAX,EAX
    native_007dbd12:
        JNZ native_007dbd23
    native_007dbd14:
        MOV EAX,0xffffffff
    native_007dbd19:
        ADD ESP,0x48
    native_007dbd1c:
        POP EBX
    native_007dbd1d:
        POP EBP
    native_007dbd1e:
        POP ESI
    native_007dbd1f:
        POP EDI
    native_007dbd20:
        RET 0x14
    native_007dbd23:
        MOV EAX,dword ptr [EBP + 0x24]
    native_007dbd26:
        MOV ESI,dword ptr [EBP + 0x28]
    native_007dbd29:
        CMP EAX,ESI
    native_007dbd2b:
        JG native_007dbdf3
    native_007dbd31:
        MOV EDI,EAX
    native_007dbd33:
        JLE native_007dbd39
    native_007dbd35:
        MOV EDI,ESI
    native_007dbd37:
        MOV ESI,EAX
    native_007dbd39:
        INC ESI
    native_007dbd3a:
        CMP EDI,ESI
    native_007dbd3c:
        JZ native_007dbd7c
    native_007dbd3e:
        MOV ECX,EDI
    native_007dbd40:
        AND ECX,0x1f
    native_007dbd43:
        JZ native_007dbd7c
    native_007dbd45:
        MOV EAX,EDI
    native_007dbd47:
        SAR EAX,0x5
    native_007dbd4a:
        MOV dword ptr [ESP + 0x3c],EAX
    native_007dbd4e:
        XOR EAX,EAX
    native_007dbd50:
        MOV EDX,0x1
    native_007dbd55:
        SHL EDX,CL
    native_007dbd57:
        TEST ECX,ECX
    native_007dbd59:
        MOV dword ptr [ESP + 0x40],EDX
    native_007dbd5d:
        JZ native_007dbd70
    native_007dbd5f:
        CMP EDI,ESI
    native_007dbd61:
        JGE native_007dbd70
    native_007dbd63:
        OR EAX,EDX
    native_007dbd65:
        ADD EDX,EDX
    native_007dbd67:
        INC EDI
    native_007dbd68:
        TEST EDI,0x1f
    native_007dbd6e:
        JNZ native_007dbd5f
    native_007dbd70:
        MOV EDX,dword ptr [EBP + 0x1c]
    native_007dbd73:
        NOT EAX
    native_007dbd75:
        MOV ECX,dword ptr [ESP + 0x3c]
    native_007dbd79:
        AND dword ptr [EDX + ECX*0x4],EAX
    native_007dbd7c:
        MOV EAX,ESI
    native_007dbd7e:
        AND EAX,0x1f
    native_007dbd81:
        JZ native_007dbdd3
    native_007dbd83:
        MOV EDX,ESI
    native_007dbd85:
        SAR EDX,0x5
    native_007dbd88:
        LEA ECX,[ESI + -0x1]
    native_007dbd8b:
        MOV dword ptr [ESP + 0x38],EDX
    native_007dbd8f:
        XOR EDX,EDX
    native_007dbd91:
        MOV dword ptr [ESP + 0x3c],EDX
    native_007dbd95:
        MOV EDX,0x1
    native_007dbd9a:
        SHL EDX,CL
    native_007dbd9c:
        TEST EAX,EAX
    native_007dbd9e:
        MOV dword ptr [ESP + 0x40],EDX
    native_007dbda2:
        JZ native_007dbdc3
    native_007dbda4:
        MOV EAX,EDX
    native_007dbda6:
        MOV EDX,dword ptr [ESP + 0x3c]
    native_007dbdaa:
        CMP ESI,EDI
    native_007dbdac:
        JLE native_007dc138
    native_007dbdb2:
        OR EDX,EAX
    native_007dbdb4:
        SAR EAX,0x1
    native_007dbdb6:
        DEC ESI
    native_007dbdb7:
        TEST ESI,0x1f
    native_007dbdbd:
        JNZ native_007dbdaa
    native_007dbdbf:
        MOV dword ptr [ESP + 0x3c],EDX
    native_007dbdc3:
        MOV EDX,dword ptr [EBP + 0x1c]
    native_007dbdc6:
        MOV EAX,dword ptr [ESP + 0x3c]
    native_007dbdca:
        NOT EAX
    native_007dbdcc:
        MOV ECX,dword ptr [ESP + 0x38]
    native_007dbdd0:
        AND dword ptr [EDX + ECX*0x4],EAX
    native_007dbdd3:
        CMP ESI,EDI
    native_007dbdd5:
        JZ native_007dbdf3
    native_007dbdd7:
        SUB ESI,EDI
    native_007dbdd9:
        INC ESI
    native_007dbdda:
        SAR ESI,0x3
    native_007dbddd:
        SAR EDI,0x5
    native_007dbde0:
        ADD EDI,EDI
    native_007dbde2:
        ADD EDI,EDI
    native_007dbde4:
        ADD EDI,dword ptr [EBP + 0x1c]
    native_007dbde7:
        PUSH ESI
    native_007dbde8:
        PUSH 0x0
    native_007dbdea:
        PUSH EDI
    native_007dbdeb:
        CALL groundClear
    native_007dbdf0:
        ADD ESP,0xc
    native_007dbdf3:
        MOV EAX,dword ptr [EBP + 0x88]
    native_007dbdf9:
        MOV EDI,0xffffffff
    native_007dbdfe:
        MOV dword ptr [EBP + 0x24],EAX
    native_007dbe01:
        MOV dword ptr [EBP + 0x28],0xffffffff
    native_007dbe08:
        MOV dword ptr [ESP + 0x38],EDI
    native_007dbe0c:
        MOV EDI,dword ptr [EBP + 0x68]
    native_007dbe0f:
        FLD dword ptr [EBP + 0x58]
    native_007dbe12:
        FLD dword ptr [EBX + 0x80]
    native_007dbe18:
        FDIV st(0), ST(1)
    native_007dbe1a:
        FLD dword ptr [EBP + 0x5c]
    native_007dbe1d:
        FLD dword ptr [EBX + 0x84]
    native_007dbe23:
        FDIV st(0), ST(1)
    native_007dbe25:
        FLD dword ptr [EBP + 0x60]
    native_007dbe28:
        FLD dword ptr [EBX + 0x88]
    native_007dbe2e:
        FDIV st(0), ST(1)
    native_007dbe30:
        FXCH ST(4)
    native_007dbe32:
        FNSTCW word ptr [ESP]
    native_007dbe35:
        MOVZX EAX,word ptr [ESP]
    native_007dbe39:
        AND EAX,0xfffff3ff
    native_007dbe3e:
        OR EAX,0x400
    native_007dbe43:
        MOV dword ptr [ESP + 0x8],EAX
    native_007dbe47:
        FLDCW word ptr [ESP + 0x8]
    native_007dbe4b:
        FISTP dword ptr [ESP + 0x10]
    native_007dbe4f:
        FLDCW word ptr [ESP]
    native_007dbe52:
        MOV EDX,dword ptr [ESP + 0x10]
    native_007dbe56:
        FXCH ST(1)
    native_007dbe58:
        FNSTCW word ptr [ESP]
    native_007dbe5b:
        MOVZX EAX,word ptr [ESP]
    native_007dbe5f:
        AND EAX,0xfffff3ff
    native_007dbe64:
        OR EAX,0x400
    native_007dbe69:
        MOV dword ptr [ESP + 0x8],EAX
    native_007dbe6d:
        FLDCW word ptr [ESP + 0x8]
    native_007dbe71:
        FISTP dword ptr [ESP + 0x10]
    native_007dbe75:
        FLDCW word ptr [ESP]
    native_007dbe78:
        MOV EAX,dword ptr [ESP + 0x10]
    native_007dbe7c:
        MOV dword ptr [ESP + 0x40],EAX
    native_007dbe80:
        FXCH ST(2)
    native_007dbe82:
        FNSTCW word ptr [ESP]
    native_007dbe85:
        MOVZX EAX,word ptr [ESP]
    native_007dbe89:
        AND EAX,0xfffff3ff
    native_007dbe8e:
        OR EAX,0x400
    native_007dbe93:
        MOV dword ptr [ESP + 0x8],EAX
    native_007dbe97:
        FLDCW word ptr [ESP + 0x8]
    native_007dbe9b:
        FISTP dword ptr [ESP + 0x10]
    native_007dbe9f:
        FLDCW word ptr [ESP]
    native_007dbea2:
        MOV ECX,dword ptr [ESP + 0x10]
    native_007dbea6:
        FLD dword ptr [EBX + 0x8c]
    native_007dbeac:
        FDIVRP ST(3), ST(0)
    native_007dbeae:
        FLD dword ptr [EBX + 0x90]
    native_007dbeb4:
        FDIVRP ST(1), ST(0)
    native_007dbeb6:
        FLD dword ptr [EBX + 0x94]
    native_007dbebc:
        FDIVRP ST(2), ST(0)
    native_007dbebe:
        FXCH ST(2)
    native_007dbec0:
        FNSTCW word ptr [ESP]
    native_007dbec3:
        MOVZX EAX,word ptr [ESP]
    native_007dbec7:
        AND EAX,0xfffff3ff
    native_007dbecc:
        OR EAX,0x400
    native_007dbed1:
        MOV dword ptr [ESP + 0x8],EAX
    native_007dbed5:
        FLDCW word ptr [ESP + 0x8]
    native_007dbed9:
        FISTP dword ptr [ESP + 0x10]
    native_007dbedd:
        FLDCW word ptr [ESP]
    native_007dbee0:
        MOV EBX,dword ptr [ESP + 0x10]
    native_007dbee4:
        FXCH ST(1)
    native_007dbee6:
        FNSTCW word ptr [ESP]
    native_007dbee9:
        MOVZX EAX,word ptr [ESP]
    native_007dbeed:
        AND EAX,0xfffff3ff
    native_007dbef2:
        OR EAX,0x400
    native_007dbef7:
        MOV dword ptr [ESP + 0x8],EAX
    native_007dbefb:
        FLDCW word ptr [ESP + 0x8]
    native_007dbeff:
        FISTP dword ptr [ESP + 0x10]
    native_007dbf03:
        FLDCW word ptr [ESP]
    native_007dbf06:
        MOV ESI,dword ptr [ESP + 0x10]
    native_007dbf0a:
        FNSTCW word ptr [ESP]
    native_007dbf0d:
        MOVZX EAX,word ptr [ESP]
    native_007dbf11:
        AND EAX,0xfffff3ff
    native_007dbf16:
        OR EAX,0x400
    native_007dbf1b:
        MOV dword ptr [ESP + 0x8],EAX
    native_007dbf1f:
        FLDCW word ptr [ESP + 0x8]
    native_007dbf23:
        FISTP dword ptr [ESP + 0x10]
    native_007dbf27:
        FLDCW word ptr [ESP]
    native_007dbf2a:
        MOV EAX,dword ptr [EBP + 0x64]
    native_007dbf2d:
        CMP EAX,EDX
    native_007dbf2f:
        JG native_007dbf33
    native_007dbf31:
        MOV EAX,EDX
    native_007dbf33:
        MOV EDX,dword ptr [ESP + 0x40]
    native_007dbf37:
        CMP EDI,EDX
    native_007dbf39:
        JG native_007dbf3d
    native_007dbf3b:
        MOV EDI,EDX
    native_007dbf3d:
        MOV EDX,dword ptr [EBP + 0x6c]
    native_007dbf40:
        CMP EDX,ECX
    native_007dbf42:
        MOV dword ptr [ESP + 0x1c],EDI
    native_007dbf46:
        JG native_007dbf4a
    native_007dbf48:
        MOV EDX,ECX
    native_007dbf4a:
        MOV dword ptr [ESP + 0x20],EDX
    native_007dbf4e:
        MOV ECX,dword ptr [EBP + 0x70]
    native_007dbf51:
        CMP ECX,EBX
    native_007dbf53:
        JL native_007dbf57
    native_007dbf55:
        MOV ECX,EBX
    native_007dbf57:
        MOV EDX,dword ptr [EBP + 0x74]
    native_007dbf5a:
        CMP EDX,ESI
    native_007dbf5c:
        JL native_007dbf60
    native_007dbf5e:
        MOV EDX,ESI
    native_007dbf60:
        MOV ESI,dword ptr [EBP + 0x78]
    native_007dbf63:
        MOV EBX,dword ptr [ESP + 0x10]
    native_007dbf67:
        CMP ESI,EBX
    native_007dbf69:
        JL native_007dbf6d
    native_007dbf6b:
        MOV ESI,EBX
    native_007dbf6d:
        CMP ECX,EAX
    native_007dbf6f:
        MOV EBX,dword ptr [ESP + 0x5c]
    native_007dbf73:
        JL native_007dc12a
    native_007dbf79:
        CMP EDX,EDI
    native_007dbf7b:
        JL native_007dc12a
    native_007dbf81:
        MOV EDI,dword ptr [ESP + 0x20]
    native_007dbf85:
        CMP ESI,EDI
    native_007dbf87:
        JL native_007dc12a
    native_007dbf8d:
        CMP EDI,ESI
    native_007dbf8f:
        JG native_007dc12a
    native_007dbf95:
        MOV dword ptr [ESP + 0x44],EBP
    native_007dbf99:
        MOV EBP,dword ptr [ESP + 0x1c]
    native_007dbf9d:
        MOV EBX,EBP
    native_007dbf9f:
        CMP EBP,EDX
    native_007dbfa1:
        JG native_007dc121
    native_007dbfa7:
        MOV dword ptr [ESP + 0x2c],ESI
    native_007dbfab:
        MOV dword ptr [ESP + 0x20],EDI
    native_007dbfaf:
        MOV EBP,EAX
    native_007dbfb1:
        CMP EAX,ECX
    native_007dbfb3:
        JG native_007dc10c
    native_007dbfb9:
        MOV dword ptr [ESP + 0x34],EBP
    native_007dbfbd:
        MOV dword ptr [ESP + 0x30],EBX
    native_007dbfc1:
        MOV dword ptr [ESP + 0x28],EDX
    native_007dbfc5:
        MOV dword ptr [ESP + 0x24],ECX
    native_007dbfc9:
        MOV dword ptr [ESP + 0x18],EAX
    native_007dbfcd:
        MOV EDX,dword ptr [ESP + 0x44]
    native_007dbfd1:
        MOV EAX,dword ptr [EDX + 0x98]
    native_007dbfd7:
        MOV EDX,dword ptr [EAX + 0xc]
    native_007dbfda:
        MOV dword ptr [ESP + 0x3c],EAX
    native_007dbfde:
        DEC EDX
    native_007dbfdf:
        MOV EBX,dword ptr [ESP + 0x34]
    native_007dbfe3:
        MOV dword ptr [ESP + 0x40],EDX
    native_007dbfe7:
        NOT EDX
    native_007dbfe9:
        AND EBX,EDX
    native_007dbfeb:
        MOV ECX,dword ptr [ESP + 0x30]
    native_007dbfef:
        AND ECX,EDX
    native_007dbff1:
        XOR EBP,EBP
    native_007dbff3:
        AND EDX,dword ptr [ESP + 0x20]
    native_007dbff7:
        MOV EAX,dword ptr [EAX + 0x4]
    native_007dbffa:
        TEST EAX,EAX
    native_007dbffc:
        JLE native_007dc028
    native_007dbffe:
        MOV ESI,dword ptr [ESP + 0x3c]
    native_007dc002:
        MOV EDI,dword ptr [ESI]
    native_007dc004:
        LEA ESI,[EBP + EBP*0x1]
    native_007dc008:
        ADD ESI,ESI
    native_007dc00a:
        SUB ESI,EBP
    native_007dc00c:
        ADD ESI,ESI
    native_007dc00e:
        ADD ESI,ESI
    native_007dc010:
        SUB ESI,EBP
    native_007dc012:
        ADD ESI,ESI
    native_007dc014:
        ADD ESI,ESI
    native_007dc016:
        CMP EBX,dword ptr [ESI + EDI*0x1 + 0x20]
    native_007dc01a:
        JZ native_007dc27f
    native_007dc020:
        ADD ESI,0x2c
    native_007dc023:
        INC EBP
    native_007dc024:
        CMP EBP,EAX
    native_007dc026:
        JL native_007dc016
    native_007dc028:
        MOV EBP,0xffffffff
    native_007dc02d:
        TEST EBP,EBP
    native_007dc02f:
        JGE native_007dc03d
    native_007dc031:
        MOV EAX,dword ptr [ESP + 0x3c]
    native_007dc035:
        MOV EAX,dword ptr [EAX + 0x8]
    native_007dc038:
        JMP native_007dc0e0
    native_007dc03d:
        LEA EAX,[EBP + EBP*0x1]
    native_007dc041:
        ADD EAX,EAX
    native_007dc043:
        SUB EAX,EBP
    native_007dc045:
        ADD EAX,EAX
    native_007dc047:
        ADD EAX,EAX
    native_007dc049:
        SUB EAX,EBP
    native_007dc04b:
        ADD EAX,EAX
    native_007dc04d:
        ADD EAX,EAX
    native_007dc04f:
        MOV ESI,dword ptr [ESP + 0x3c]
    native_007dc053:
        ADD EAX,dword ptr [ESI]
    native_007dc055:
        MOV EBP,dword ptr [ESP + 0x34]
    native_007dc059:
        MOV EDX,dword ptr [ESP + 0x40]
    native_007dc05d:
        AND EBP,EDX
    native_007dc05f:
        MOV EBX,dword ptr [ESP + 0x30]
    native_007dc063:
        AND EBX,EDX
    native_007dc065:
        MOV ECX,dword ptr [ESI + 0x8]
    native_007dc068:
        AND EDX,dword ptr [ESP + 0x20]
    native_007dc06c:
        MOV ESI,0x1
    native_007dc071:
        MOV dword ptr [ESP + 0x40],EDX
    native_007dc075:
        SHL ESI,CL
    native_007dc077:
        SAR ESI,0x1
    native_007dc079:
        CMP ESI,0x1
    native_007dc07c:
        JZ native_007dc258
    native_007dc082:
        TEST ESI,EBP
    native_007dc084:
        JZ native_007dc08d
    native_007dc086:
        MOV EDX,0x1
    native_007dc08b:
        JMP native_007dc08f
    native_007dc08d:
        XOR EDX,EDX
    native_007dc08f:
        TEST EBX,ESI
    native_007dc091:
        JZ native_007dc09a
    native_007dc093:
        MOV ECX,0x1
    native_007dc098:
        JMP native_007dc09c
    native_007dc09a:
        XOR ECX,ECX
    native_007dc09c:
        MOV EDI,dword ptr [ESP + 0x40]
    native_007dc0a0:
        TEST EDI,ESI
    native_007dc0a2:
        JZ native_007dc0ab
    native_007dc0a4:
        MOV EDI,0x1
    native_007dc0a9:
        JMP native_007dc0ad
    native_007dc0ab:
        XOR EDI,EDI
    native_007dc0ad:
        ADD EDX,EDX
    native_007dc0af:
        ADD EDX,EDX
    native_007dc0b1:
        ADD EAX,EDX
    native_007dc0b3:
        ADD ECX,ECX
    native_007dc0b5:
        ADD ECX,ECX
    native_007dc0b7:
        ADD ECX,ECX
    native_007dc0b9:
        ADD EAX,ECX
    native_007dc0bb:
        ADD EDI,EDI
    native_007dc0bd:
        MOV ECX,dword ptr [EAX + EDI*0x8]
    native_007dc0c0:
        TEST ECX,ECX
    native_007dc0c2:
        JNZ native_007dc0d3
    native_007dc0c4:
        XOR EAX,EAX
    native_007dc0c6:
        TEST ESI,ESI
    native_007dc0c8:
        JZ native_007dc0e0
    native_007dc0ca:
        INC EAX
    native_007dc0cb:
        SAR ESI,0x1
    native_007dc0cd:
        TEST ESI,ESI
    native_007dc0cf:
        JNZ native_007dc0ca
    native_007dc0d1:
        JMP native_007dc0e0
    native_007dc0d3:
        PUSH ESI
    native_007dc0d4:
        MOV EAX,dword ptr [ESP + 0x44]
    native_007dc0d8:
        PUSH EAX
    native_007dc0d9:
        PUSH EBX
    native_007dc0da:
        PUSH EBP
    native_007dc0db:
        CALL groundTreeLeaf
    native_007dc0e0:
        CMP EAX,0xfffff
    native_007dc0e5:
        JA native_007dc141
    native_007dc0e7:
        MOV EAX,dword ptr [ESP + 0x34]
    native_007dc0eb:
        INC EAX
    native_007dc0ec:
        MOV EDX,dword ptr [ESP + 0x24]
    native_007dc0f0:
        MOV dword ptr [ESP + 0x34],EAX
    native_007dc0f4:
        CMP EAX,EDX
    native_007dc0f6:
        JLE native_007dbfcd
    native_007dc0fc:
        MOV EBX,dword ptr [ESP + 0x30]
    native_007dc100:
        MOV EDX,dword ptr [ESP + 0x28]
    native_007dc104:
        MOV ECX,dword ptr [ESP + 0x24]
    native_007dc108:
        MOV EAX,dword ptr [ESP + 0x18]
    native_007dc10c:
        INC EBX
    native_007dc10d:
        CMP EBX,EDX
    native_007dc10f:
        JLE native_007dbfaf
    native_007dc115:
        MOV ESI,dword ptr [ESP + 0x2c]
    native_007dc119:
        MOV EDI,dword ptr [ESP + 0x20]
    native_007dc11d:
        MOV EBP,dword ptr [ESP + 0x1c]
    native_007dc121:
        INC EDI
    native_007dc122:
        CMP EDI,ESI
    native_007dc124:
        JLE native_007dbf9d
    native_007dc12a:
        MOV EAX,dword ptr [ESP + 0x38]
    native_007dc12e:
        ADD ESP,0x48
    native_007dc131:
        POP EBX
    native_007dc132:
        POP EBP
    native_007dc133:
        POP ESI
    native_007dc134:
        POP EDI
    native_007dc135:
        RET 0x14
    native_007dc138:
        MOV dword ptr [ESP + 0x3c],EDX
    native_007dc13c:
        JMP native_007dbdc3
    native_007dc141:
        MOV EBP,dword ptr [EAX]
    native_007dc143:
        TEST EBP,EBP
    native_007dc145:
        JZ native_007dc0e7
    native_007dc147:
        MOV EAX,dword ptr [EBP + 0x10]
    native_007dc14a:
        TEST EAX,EAX
    native_007dc14c:
        JNZ native_007dc19e
    native_007dc14e:
        MOV EAX,0xffffffff
    native_007dc153:
        MOV EBX,dword ptr [EBP + 0x14]
    native_007dc156:
        MOV EDX,dword ptr [EBP + 0x18]
    native_007dc159:
        CMP EBX,EDX
    native_007dc15b:
        JNC native_007dc1ed
    native_007dc161:
        MOV dword ptr [ESP + 0x3c],EAX
    native_007dc165:
        MOV dword ptr [ESP + 0x40],EDX
    native_007dc169:
        MOV EBP,dword ptr [EBX]
    native_007dc16b:
        AND EBP,0xffffff
    native_007dc171:
        MOV EAX,EBP
    native_007dc173:
        SAR EAX,0x5
    native_007dc176:
        MOV EDX,dword ptr [ESP + 0x44]
    native_007dc17a:
        MOV EDI,dword ptr [EDX + 0x1c]
    native_007dc17d:
        MOV ESI,dword ptr [EDI + EAX*0x4]
    native_007dc180:
        MOV ECX,EBP
    native_007dc182:
        MOV EDX,0x1
    native_007dc187:
        SHL EDX,CL
    native_007dc189:
        TEST EDX,ESI
    native_007dc18b:
        JZ native_007dc1ff
    native_007dc18d:
        ADD EBX,0x4
    native_007dc190:
        MOV EAX,dword ptr [ESP + 0x40]
    native_007dc194:
        CMP EBX,EAX
    native_007dc196:
        JC native_007dc169
    native_007dc198:
        MOV EAX,dword ptr [ESP + 0x3c]
    native_007dc19c:
        JMP native_007dc1ed
    native_007dc19e:
        PUSH EAX
    native_007dc19f:
        MOV EAX,dword ptr [ESP + 0x70]
    native_007dc1a3:
        PUSH EAX
    native_007dc1a4:
        MOV EDX,dword ptr [ESP + 0x70]
    native_007dc1a8:
        PUSH EDX
    native_007dc1a9:
        MOV EBX,dword ptr [ESP + 0x70]
    native_007dc1ad:
        PUSH EBX
    native_007dc1ae:
        MOV ESI,dword ptr [ESP + 0x70]
    native_007dc1b2:
        PUSH ESI
    native_007dc1b3:
        MOV EDI,dword ptr [ESP + 0x70]
    native_007dc1b7:
        PUSH EDI
    native_007dc1b8:
        MOV ECX,dword ptr [ESP + 0x5c]
    native_007dc1bc:
        CALL groundElementHierarchy
    native_007dc1c1:
        MOV EBX,EAX
    native_007dc1c3:
        PUSH dword ptr [EBP + 0x14]
    native_007dc1c6:
        MOV EDX,dword ptr [ESP + 0x70]
    native_007dc1ca:
        PUSH EDX
    native_007dc1cb:
        MOV EBP,dword ptr [ESP + 0x70]
    native_007dc1cf:
        PUSH EBP
    native_007dc1d0:
        MOV ESI,dword ptr [ESP + 0x70]
    native_007dc1d4:
        PUSH ESI
    native_007dc1d5:
        MOV EDI,dword ptr [ESP + 0x70]
    native_007dc1d9:
        PUSH EDI
    native_007dc1da:
        MOV EDX,dword ptr [ESP + 0x70]
    native_007dc1de:
        PUSH EDX
    native_007dc1df:
        MOV ECX,dword ptr [ESP + 0x5c]
    native_007dc1e3:
        CALL groundElementHierarchy
    native_007dc1e8:
        CMP EAX,-0x1
    native_007dc1eb:
        JZ native_007dc254
    native_007dc1ed:
        CMP EAX,-0x1
    native_007dc1f0:
        JZ native_007dc0e7
    native_007dc1f6:
        MOV dword ptr [ESP + 0x38],EAX
    native_007dc1fa:
        JMP native_007dc0e7
    native_007dc1ff:
        OR ESI,EDX
    native_007dc201:
        MOV ECX,dword ptr [ESP + 0x44]
    native_007dc205:
        MOV dword ptr [EDI + EAX*0x4],ESI
    native_007dc208:
        MOV EAX,dword ptr [ECX + 0x24]
    native_007dc20b:
        CMP EBP,EAX
    native_007dc20d:
        JGE native_007dc211
    native_007dc20f:
        MOV EAX,EBP
    native_007dc211:
        MOV EDX,dword ptr [ECX + 0x28]
    native_007dc214:
        CMP EBP,EDX
    native_007dc216:
        MOV dword ptr [ECX + 0x24],EAX
    native_007dc219:
        MOV ESI,dword ptr [ESP + 0x6c]
    native_007dc21d:
        JLE native_007dc221
    native_007dc21f:
        MOV EDX,EBP
    native_007dc221:
        MOV dword ptr [ECX + 0x28],EDX
    native_007dc224:
        PUSH ESI
    native_007dc225:
        MOV EDI,dword ptr [ESP + 0x6c]
    native_007dc229:
        PUSH EDI
    native_007dc22a:
        MOV EAX,dword ptr [ESP + 0x6c]
    native_007dc22e:
        PUSH EAX
    native_007dc22f:
        MOV EAX,dword ptr [ESP + 0x6c]
    native_007dc233:
        PUSH EAX
    native_007dc234:
        MOV EAX,dword ptr [ESP + 0x6c]
    native_007dc238:
        PUSH EAX
    native_007dc239:
        PUSH dword ptr [EBX]
    native_007dc23b:
        CALL groundElementTriangle
    native_007dc240:
        MOVZX EAX,AL
    native_007dc243:
        TEST EAX,EAX
    native_007dc245:
        JZ native_007dc18d
    native_007dc24b:
        MOV dword ptr [ESP + 0x3c],EBP
    native_007dc24f:
        JMP native_007dc18d
    native_007dc254:
        MOV EAX,EBX
    native_007dc256:
        JMP native_007dc1ed
    native_007dc258:
        AND EBP,0x1
    native_007dc25b:
        ADD EBP,EBP
    native_007dc25d:
        ADD EBP,EBP
    native_007dc25f:
        ADD EAX,EBP
    native_007dc261:
        AND EBX,0x1
    native_007dc264:
        ADD EBX,EBX
    native_007dc266:
        ADD EBX,EBX
    native_007dc268:
        ADD EBX,EBX
    native_007dc26a:
        ADD EAX,EBX
    native_007dc26c:
        AND EDX,0x1
    native_007dc26f:
        ADD EDX,EDX
    native_007dc271:
        ADD EDX,EDX
    native_007dc273:
        ADD EDX,EDX
    native_007dc275:
        ADD EDX,EDX
    native_007dc277:
        LEA EAX,[EAX + EDX*0x1]
    native_007dc27a:
        JMP native_007dc0e0
    native_007dc27f:
        CMP ECX,dword ptr [ESI + EDI*0x1 + 0x24]
    native_007dc283:
        JNZ native_007dc020
    native_007dc289:
        CMP EDX,dword ptr [ESI + EDI*0x1 + 0x28]
    native_007dc28d:
        JZ native_007dc02d
    native_007dc293:
        JMP native_007dc020
