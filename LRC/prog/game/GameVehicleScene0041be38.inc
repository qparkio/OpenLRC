// Complete source0041be38 from output/garage_vehicle_scene_and_fx_owners; garage_scene_source.py.
// Compiled calls/required mutable owners replace all absolute EXE dependencies.
    scene_0041be38:
        PUSH EBP
    scene_0041be39:
        MOV EBP,ESP
    scene_0041be3b:
        SUB ESP,0x80
    scene_0041be41:
        FLD dword ptr [EBP + 0x8]
    scene_0041be44:
        FLD dword ptr [sceneConstant008f97a4]
    scene_0041be4a:
        FCOM ST(1)
    scene_0041be4c:
        FNSTSW AX
    scene_0041be4e:
        SAHF
    scene_0041be4f:
        JNC scene_0041be55
    scene_0041be51:
        FSTP ST(1)
    scene_0041be53:
        JMP scene_0041be6a
    scene_0041be55:
        FSTP ST(0)
    scene_0041be57:
        FLD dword ptr [sceneConstant008f97a8]
    scene_0041be5d:
        FCOM ST(1)
    scene_0041be5f:
        FNSTSW AX
    scene_0041be61:
        SAHF
    scene_0041be62:
        FXCH ST(1)
    scene_0041be64:
        JA scene_0041be68
    scene_0041be66:
        FST ST(1)
    scene_0041be68:
        FSTP ST(0)
    scene_0041be6a:
        MOV EDX,sceneIdentity
        MOV EDX,dword ptr [EDX]
    scene_0041be70:
        MOV EAX,sceneIdentity
        MOV EAX,[EAX + 0x4]
    scene_0041be75:
        MOV dword ptr [EBP - 0x50],EDX
    scene_0041be78:
        MOV dword ptr [EBP - 0x4c],EAX
    scene_0041be7b:
        MOV EAX,sceneIdentity
        MOV EAX,[EAX + 0x8]
    scene_0041be80:
        MOV dword ptr [EBP - 0x48],EAX
    scene_0041be83:
        MOV EAX,sceneIdentity
        MOV EAX,[EAX + 0xc]
    scene_0041be88:
        MOV dword ptr [EBP - 0x44],EAX
    scene_0041be8b:
        MOV EAX,sceneIdentity
        MOV EAX,[EAX + 0x10]
    scene_0041be90:
        MOV dword ptr [EBP - 0x40],EAX
    scene_0041be93:
        MOV EAX,sceneIdentity
        MOV EAX,[EAX + 0x14]
    scene_0041be98:
        MOV dword ptr [EBP - 0x3c],EAX
    scene_0041be9b:
        MOV EAX,sceneIdentity
        MOV EAX,[EAX + 0x18]
    scene_0041bea0:
        MOV dword ptr [EBP - 0x38],EAX
    scene_0041bea3:
        MOV EAX,sceneIdentity
        MOV EAX,[EAX + 0x1c]
    scene_0041bea8:
        MOV dword ptr [EBP - 0x34],EAX
    scene_0041beab:
        MOV EAX,sceneIdentity
        MOV EAX,[EAX + 0x20]
    scene_0041beb0:
        MOV dword ptr [EBP - 0x30],EAX
    scene_0041beb3:
        MOV EAX,sceneIdentity
        MOV EAX,[EAX + 0x24]
    scene_0041beb8:
        MOV dword ptr [EBP - 0x2c],EAX
    scene_0041bebb:
        MOV EAX,sceneIdentity
        MOV EAX,[EAX + 0x28]
    scene_0041bec0:
        MOV dword ptr [EBP - 0x28],EAX
    scene_0041bec3:
        MOV EAX,sceneIdentity
        MOV EAX,[EAX + 0x2c]
    scene_0041bec8:
        MOV dword ptr [EBP - 0x24],EAX
    scene_0041becb:
        FLD dword ptr [ECX + 0x6c]
    scene_0041bece:
        FLD dword ptr [ECX + 0x70]
    scene_0041bed1:
        FCOM ST(1)
    scene_0041bed3:
        FNSTSW AX
    scene_0041bed5:
        SAHF
    scene_0041bed6:
        JZ scene_0041c325
    scene_0041bedc:
        FSUB st(0), ST(1)
    scene_0041bede:
        FMULP ST(2), ST(0)
    scene_0041bee0:
        FADDP ST(1), ST(0)
    scene_0041bee2:
        FMUL dword ptr [sceneConstant008f97ac]
    scene_0041bee8:
        MOV EAX,dword ptr [ECX + 0x4]
    scene_0041beeb:
        CMP EAX,0x1
    scene_0041beee:
        FDIV dword ptr [sceneConstant008f97b0]
    scene_0041bef4:
        JZ scene_0041c068
    scene_0041befa:
        CMP EAX,0x2
    scene_0041befd:
        JNZ scene_0041bf98
    scene_0041bf03:
        XOR EAX,EAX
    scene_0041bf05:
        MOV dword ptr [EBP - 0x50],EAX
    scene_0041bf08:
        MOV dword ptr [EBP - 0x4c],EAX
    scene_0041bf0b:
        MOV dword ptr [EBP - 0x48],EAX
    scene_0041bf0e:
        MOV dword ptr [EBP - 0x44],EAX
    scene_0041bf11:
        MOV dword ptr [EBP - 0x40],EAX
    scene_0041bf14:
        MOV dword ptr [EBP - 0x3c],EAX
    scene_0041bf17:
        MOV dword ptr [EBP - 0x38],EAX
    scene_0041bf1a:
        MOV dword ptr [EBP - 0x34],EAX
    scene_0041bf1d:
        MOV dword ptr [EBP - 0x30],EAX
    scene_0041bf20:
        MOV dword ptr [EBP - 0x2c],EAX
    scene_0041bf23:
        MOV dword ptr [EBP - 0x28],EAX
    scene_0041bf26:
        MOV dword ptr [EBP - 0x24],EAX
    scene_0041bf29:
        FLD dword ptr [sceneConstant008f97a4]
    scene_0041bf2f:
        MOV EDX,0x3f800000
    scene_0041bf34:
        FLD dword ptr [sceneConstant008f97a4]
    scene_0041bf3a:
        MOV dword ptr [EBP - 0x40],EDX
    scene_0041bf3d:
        FLD dword ptr [sceneConstant008f97a4]
    scene_0041bf43:
        FSTP dword ptr [EBP - 0xc]
    scene_0041bf46:
        FXCH ST(2)
    scene_0041bf48:
        FCOM dword ptr [sceneConstant008f97a8]
    scene_0041bf4e:
        FNSTSW AX
    scene_0041bf50:
        SAHF
    scene_0041bf51:
        JZ scene_0041c28f
    scene_0041bf57:
        FSTP ST(1)
    scene_0041bf59:
        FSINCOS
    scene_0041bf5b:
        FLD ST(1)
    scene_0041bf5d:
        FCHS
    scene_0041bf5f:
        FXCH ST(1)
    scene_0041bf61:
        FST dword ptr [EBP - 0xc]
    scene_0041bf64:
        FST dword ptr [EBP - 0x50]
    scene_0041bf67:
        FST dword ptr [EBP - 0x30]
    scene_0041bf6a:
        FXCH ST(2)
    scene_0041bf6c:
        FST dword ptr [EBP - 0x48]
    scene_0041bf6f:
        FXCH ST(1)
    scene_0041bf71:
        FST dword ptr [EBP - 0x18]
    scene_0041bf74:
        FSTP dword ptr [EBP - 0x38]
    scene_0041bf77:
        FLD dword ptr [EBP - 0x4c]
    scene_0041bf7a:
        FSTP dword ptr [EBP - 0x20]
    scene_0041bf7d:
        FLD dword ptr [EBP - 0x44]
    scene_0041bf80:
        FSTP dword ptr [EBP - 0x10]
    scene_0041bf83:
        FLD dword ptr [EBP - 0x3c]
    scene_0041bf86:
        FSTP dword ptr [EBP - 0x1c]
    scene_0041bf89:
        FLD dword ptr [EBP - 0x34]
    scene_0041bf8c:
        FSTP dword ptr [EBP - 0x14]
    scene_0041bf8f:
        FXCH ST(2)
    scene_0041bf91:
        FXCH ST(1)
    scene_0041bf93:
        JMP scene_0041c0f7
    scene_0041bf98:
        CMP EAX,0x3
    scene_0041bf9b:
        JNZ scene_0041c034
    scene_0041bfa1:
        XOR EAX,EAX
    scene_0041bfa3:
        MOV dword ptr [EBP - 0x50],EAX
    scene_0041bfa6:
        MOV dword ptr [EBP - 0x4c],EAX
    scene_0041bfa9:
        MOV dword ptr [EBP - 0x48],EAX
    scene_0041bfac:
        MOV dword ptr [EBP - 0x44],EAX
    scene_0041bfaf:
        MOV dword ptr [EBP - 0x40],EAX
    scene_0041bfb2:
        MOV dword ptr [EBP - 0x3c],EAX
    scene_0041bfb5:
        MOV dword ptr [EBP - 0x38],EAX
    scene_0041bfb8:
        MOV dword ptr [EBP - 0x34],EAX
    scene_0041bfbb:
        MOV dword ptr [EBP - 0x30],EAX
    scene_0041bfbe:
        MOV dword ptr [EBP - 0x2c],EAX
    scene_0041bfc1:
        MOV dword ptr [EBP - 0x28],EAX
    scene_0041bfc4:
        MOV dword ptr [EBP - 0x24],EAX
    scene_0041bfc7:
        FLD dword ptr [sceneConstant008f97a4]
    scene_0041bfcd:
        MOV EDX,0x3f800000
    scene_0041bfd2:
        MOV dword ptr [EBP - 0x30],EDX
    scene_0041bfd5:
        FLD dword ptr [sceneConstant008f97a4]
    scene_0041bfdb:
        FLD dword ptr [sceneConstant008f97a4]
    scene_0041bfe1:
        FSTP dword ptr [EBP - 0xc]
    scene_0041bfe4:
        FXCH ST(2)
    scene_0041bfe6:
        FCOM dword ptr [sceneConstant008f97a8]
    scene_0041bfec:
        FNSTSW AX
    scene_0041bfee:
        SAHF
    scene_0041bfef:
        JZ scene_0041c2c1
    scene_0041bff5:
        FSTP ST(2)
    scene_0041bff7:
        FXCH ST(1)
    scene_0041bff9:
        FSINCOS
    scene_0041bffb:
        FXCH ST(1)
    scene_0041bffd:
        FST dword ptr [EBP - 0x10]
    scene_0041c000:
        FXCH ST(1)
    scene_0041c002:
        FST dword ptr [EBP - 0x40]
    scene_0041c005:
        FST dword ptr [EBP - 0xc]
    scene_0041c008:
        FST dword ptr [EBP - 0x50]
    scene_0041c00b:
        FXCH ST(1)
    scene_0041c00d:
        FST dword ptr [EBP - 0x44]
    scene_0041c010:
        FCHS
    scene_0041c012:
        FST dword ptr [EBP - 0x20]
    scene_0041c015:
        FSTP dword ptr [EBP - 0x4c]
    scene_0041c018:
        FLD dword ptr [EBP - 0x48]
    scene_0041c01b:
        FLD dword ptr [EBP - 0x3c]
    scene_0041c01e:
        FSTP dword ptr [EBP - 0x1c]
    scene_0041c021:
        FLD dword ptr [EBP - 0x38]
    scene_0041c024:
        FSTP dword ptr [EBP - 0x18]
    scene_0041c027:
        FLD dword ptr [EBP - 0x34]
    scene_0041c02a:
        FSTP dword ptr [EBP - 0x14]
    scene_0041c02d:
        FXCH ST(2)
    scene_0041c02f:
        JMP scene_0041c0f7
    scene_0041c034:
        FSTP ST(0)
    scene_0041c036:
        FLD dword ptr [EBP - 0x50]
    scene_0041c039:
        FSTP dword ptr [EBP - 0xc]
    scene_0041c03c:
        FLD dword ptr [EBP - 0x4c]
    scene_0041c03f:
        FSTP dword ptr [EBP - 0x20]
    scene_0041c042:
        FLD dword ptr [EBP - 0x48]
    scene_0041c045:
        FLD dword ptr [EBP - 0x44]
    scene_0041c048:
        FSTP dword ptr [EBP - 0x10]
    scene_0041c04b:
        FLD dword ptr [EBP - 0x40]
    scene_0041c04e:
        FLD dword ptr [EBP - 0x3c]
    scene_0041c051:
        FSTP dword ptr [EBP - 0x1c]
    scene_0041c054:
        FLD dword ptr [EBP - 0x38]
    scene_0041c057:
        FSTP dword ptr [EBP - 0x18]
    scene_0041c05a:
        FLD dword ptr [EBP - 0x34]
    scene_0041c05d:
        FSTP dword ptr [EBP - 0x14]
    scene_0041c060:
        FLD dword ptr [EBP - 0x30]
    scene_0041c063:
        JMP scene_0041c0f7
    scene_0041c068:
        XOR EAX,EAX
    scene_0041c06a:
        MOV dword ptr [EBP - 0x50],EAX
    scene_0041c06d:
        MOV dword ptr [EBP - 0x4c],EAX
    scene_0041c070:
        MOV dword ptr [EBP - 0x48],EAX
    scene_0041c073:
        MOV dword ptr [EBP - 0x44],EAX
    scene_0041c076:
        MOV dword ptr [EBP - 0x40],EAX
    scene_0041c079:
        MOV dword ptr [EBP - 0x3c],EAX
    scene_0041c07c:
        MOV dword ptr [EBP - 0x38],EAX
    scene_0041c07f:
        MOV dword ptr [EBP - 0x34],EAX
    scene_0041c082:
        MOV dword ptr [EBP - 0x30],EAX
    scene_0041c085:
        MOV dword ptr [EBP - 0x2c],EAX
    scene_0041c088:
        MOV dword ptr [EBP - 0x28],EAX
    scene_0041c08b:
        MOV dword ptr [EBP - 0x24],EAX
    scene_0041c08e:
        FLD dword ptr [sceneConstant008f97a4]
    scene_0041c094:
        MOV EDX,0x3f800000
    scene_0041c099:
        FLD dword ptr [sceneConstant008f97a4]
    scene_0041c09f:
        FLD dword ptr [sceneConstant008f97a4]
    scene_0041c0a5:
        FSTP dword ptr [EBP - 0xc]
    scene_0041c0a8:
        MOV dword ptr [EBP - 0x50],EDX
    scene_0041c0ab:
        FXCH ST(2)
    scene_0041c0ad:
        FCOM dword ptr [sceneConstant008f97a8]
    scene_0041c0b3:
        FNSTSW AX
    scene_0041c0b5:
        SAHF
    scene_0041c0b6:
        JZ scene_0041c2f3
    scene_0041c0bc:
        FSTP ST(2)
    scene_0041c0be:
        FSTP ST(0)
    scene_0041c0c0:
        FSINCOS
    scene_0041c0c2:
        FXCH ST(1)
    scene_0041c0c4:
        FST dword ptr [EBP - 0x14]
    scene_0041c0c7:
        FLD ST(1)
    scene_0041c0c9:
        FXCH ST(2)
    scene_0041c0cb:
        FST dword ptr [EBP - 0x30]
    scene_0041c0ce:
        FST dword ptr [EBP - 0x40]
    scene_0041c0d1:
        FXCH ST(1)
    scene_0041c0d3:
        FST dword ptr [EBP - 0x34]
    scene_0041c0d6:
        FCHS
    scene_0041c0d8:
        FST dword ptr [EBP - 0x1c]
    scene_0041c0db:
        FSTP dword ptr [EBP - 0x3c]
    scene_0041c0de:
        FLD dword ptr [EBP - 0x4c]
    scene_0041c0e1:
        FSTP dword ptr [EBP - 0x20]
    scene_0041c0e4:
        FLD dword ptr [EBP - 0x48]
    scene_0041c0e7:
        FLD dword ptr [EBP - 0x44]
    scene_0041c0ea:
        FSTP dword ptr [EBP - 0x10]
    scene_0041c0ed:
        FLD dword ptr [EBP - 0x38]
    scene_0041c0f0:
        FSTP dword ptr [EBP - 0x18]
    scene_0041c0f3:
        FXCH ST(2)
    scene_0041c0f5:
        FXCH ST(1)
    scene_0041c0f7:
        FXCH ST(1)
    scene_0041c0f9:
        FST dword ptr [EBP - 0x8]
    scene_0041c0fc:
        FXCH ST(2)
    scene_0041c0fe:
        FST dword ptr [EBP - 0x4]
    scene_0041c101:
        FLD dword ptr [ECX + 0x8]
    scene_0041c104:
        FLD dword ptr [EBP - 0xc]
    scene_0041c107:
        FLD ST(0)
    scene_0041c109:
        FMUL st(0), ST(2)
    scene_0041c10b:
        FLD dword ptr [EBP - 0x20]
    scene_0041c10e:
        FLD dword ptr [ECX + 0x14]
    scene_0041c111:
        FMUL ST(1), ST(0)
    scene_0041c113:
        FXCH ST(1)
    scene_0041c115:
        FADDP ST(2), ST(0)
    scene_0041c117:
        FMUL ST(6), ST(0)
    scene_0041c119:
        FLD dword ptr [ECX + 0x20]
    scene_0041c11c:
        FMUL ST(5), ST(0)
    scene_0041c11e:
        FXCH ST(5)
    scene_0041c120:
        FADDP ST(2), ST(0)
    scene_0041c122:
        FXCH ST(1)
    scene_0041c124:
        FSTP dword ptr [EBP - 0x80]
    scene_0041c127:
        MOV EAX,dword ptr [EBP - 0x80]
    scene_0041c12a:
        FLD dword ptr [EBP - 0x10]
    scene_0041c12d:
        FLD ST(0)
    scene_0041c12f:
        FMUL st(0), ST(4)
    scene_0041c131:
        FADDP ST(7), ST(0)
    scene_0041c133:
        FLD dword ptr [EBP - 0x1c]
    scene_0041c136:
        FMUL st(0), ST(5)
    scene_0041c138:
        FADDP ST(7), ST(0)
    scene_0041c13a:
        FXCH ST(6)
    scene_0041c13c:
        FSTP dword ptr [EBP - 0x74]
    scene_0041c13f:
        FLD dword ptr [EBP - 0x18]
    scene_0041c142:
        FMUL st(0), ST(3)
    scene_0041c144:
        FLD dword ptr [EBP - 0x14]
    scene_0041c147:
        FMUL st(0), ST(2)
    scene_0041c149:
        FADDP ST(1), ST(0)
    scene_0041c14b:
        FLD ST(5)
    scene_0041c14d:
        FMUL st(0), ST(5)
    scene_0041c14f:
        FADDP ST(1), ST(0)
    scene_0041c151:
        FSTP dword ptr [EBP - 0x68]
    scene_0041c154:
        FLD dword ptr [EBP - 0x2c]
    scene_0041c157:
        FMUL ST(3), ST(0)
    scene_0041c159:
        FXCH ST(3)
    scene_0041c15b:
        FADD dword ptr [ECX + 0x2c]
    scene_0041c15e:
        FXCH ST(1)
    scene_0041c160:
        FMUL dword ptr [EBP - 0x28]
    scene_0041c163:
        FADDP ST(1), ST(0)
    scene_0041c165:
        FXCH ST(3)
    scene_0041c167:
        FMUL dword ptr [EBP - 0x24]
    scene_0041c16a:
        FADDP ST(3), ST(0)
    scene_0041c16c:
        FXCH ST(2)
    scene_0041c16e:
        FSTP dword ptr [EBP - 0x5c]
    scene_0041c171:
        FLD dword ptr [ECX + 0xc]
    scene_0041c174:
        FMUL ST(2), ST(0)
    scene_0041c176:
        FLD dword ptr [EBP - 0x20]
    scene_0041c179:
        FLD dword ptr [ECX + 0x18]
    scene_0041c17c:
        FMUL ST(1), ST(0)
    scene_0041c17e:
        FXCH ST(1)
    scene_0041c180:
        FADDP ST(4), ST(0)
    scene_0041c182:
        FLD dword ptr [EBP - 0x4]
    scene_0041c185:
        FLD dword ptr [ECX + 0x24]
    scene_0041c188:
        FMUL ST(1), ST(0)
    scene_0041c18a:
        FXCH ST(1)
    scene_0041c18c:
        FADDP ST(5), ST(0)
    scene_0041c18e:
        FXCH ST(4)
    scene_0041c190:
        FSTP dword ptr [EBP - 0x7c]
    scene_0041c193:
        FLD ST(5)
    scene_0041c195:
        FMUL st(0), ST(2)
    scene_0041c197:
        FLD dword ptr [EBP - 0x8]
    scene_0041c19a:
        FMUL st(0), ST(2)
    scene_0041c19c:
        FADDP ST(1), ST(0)
    scene_0041c19e:
        FLD dword ptr [EBP - 0x1c]
    scene_0041c1a1:
        FMUL st(0), ST(5)
    scene_0041c1a3:
        FADDP ST(1), ST(0)
    scene_0041c1a5:
        FSTP dword ptr [EBP - 0x70]
    scene_0041c1a8:
        MOV EDX,dword ptr [EBP - 0x7c]
    scene_0041c1ab:
        FLD dword ptr [EBP - 0x18]
    scene_0041c1ae:
        FMUL st(0), ST(2)
    scene_0041c1b0:
        FXCH ST(2)
    scene_0041c1b2:
        FMUL st(0), ST(3)
    scene_0041c1b4:
        FLD dword ptr [EBP - 0x14]
    scene_0041c1b7:
        FMUL st(0), ST(2)
    scene_0041c1b9:
        FADDP ST(3), ST(0)
    scene_0041c1bb:
        FLD ST(5)
    scene_0041c1bd:
        FMUL st(0), ST(5)
    scene_0041c1bf:
        FADDP ST(3), ST(0)
    scene_0041c1c1:
        FXCH ST(2)
    scene_0041c1c3:
        FSTP dword ptr [EBP - 0x64]
    scene_0041c1c6:
        FXCH ST(1)
    scene_0041c1c8:
        FADD dword ptr [ECX + 0x30]
    scene_0041c1cb:
        FXCH ST(1)
    scene_0041c1cd:
        FMUL dword ptr [EBP - 0x28]
    scene_0041c1d0:
        FADDP ST(1), ST(0)
    scene_0041c1d2:
        FXCH ST(2)
    scene_0041c1d4:
        FMUL dword ptr [EBP - 0x24]
    scene_0041c1d7:
        FADDP ST(2), ST(0)
    scene_0041c1d9:
        FXCH ST(1)
    scene_0041c1db:
        FSTP dword ptr [EBP - 0x58]
    scene_0041c1de:
        FLD dword ptr [ECX + 0x10]
    scene_0041c1e1:
        FLD dword ptr [ECX + 0x1c]
    scene_0041c1e4:
        FXCH ST(1)
    scene_0041c1e6:
        FMUL ST(4), ST(0)
    scene_0041c1e8:
        FLD dword ptr [EBP - 0xc]
    scene_0041c1eb:
        FMUL st(0), ST(1)
    scene_0041c1ed:
        FLD dword ptr [EBP - 0x20]
    scene_0041c1f0:
        FMUL st(0), ST(3)
    scene_0041c1f2:
        FADDP ST(1), ST(0)
    scene_0041c1f4:
        FLD dword ptr [ECX + 0x28]
    scene_0041c1f7:
        FMUL ST(5), ST(0)
    scene_0041c1f9:
        FLD dword ptr [EBP - 0x4]
    scene_0041c1fc:
        FMUL st(0), ST(1)
    scene_0041c1fe:
        FADDP ST(2), ST(0)
    scene_0041c200:
        FXCH ST(1)
    scene_0041c202:
        FSTP dword ptr [EBP - 0x78]
    scene_0041c205:
        FLD dword ptr [EBP - 0x8]
    scene_0041c208:
        FMUL st(0), ST(3)
    scene_0041c20a:
        FADDP ST(6), ST(0)
    scene_0041c20c:
        FLD dword ptr [EBP - 0x1c]
    scene_0041c20f:
        FMUL st(0), ST(1)
    scene_0041c211:
        FADDP ST(6), ST(0)
    scene_0041c213:
        FXCH ST(5)
    scene_0041c215:
        FSTP dword ptr [EBP - 0x6c]
    scene_0041c218:
        FLD dword ptr [EBP - 0x18]
    scene_0041c21b:
        FMUL st(0), ST(1)
    scene_0041c21d:
        FXCH ST(3)
    scene_0041c21f:
        FMULP ST(1), ST(0)
    scene_0041c221:
        FLD dword ptr [EBP - 0x14]
    scene_0041c224:
        FMUL st(0), ST(2)
    scene_0041c226:
        FADDP ST(3), ST(0)
    scene_0041c228:
        FXCH ST(3)
    scene_0041c22a:
        FADDP ST(2), ST(0)
    scene_0041c22c:
        FXCH ST(1)
    scene_0041c22e:
        FSTP dword ptr [EBP - 0x60]
    scene_0041c231:
        FXCH ST(1)
    scene_0041c233:
        FADD dword ptr [ECX + 0x34]
    scene_0041c236:
        FXCH ST(1)
    scene_0041c238:
        FMUL dword ptr [EBP - 0x28]
    scene_0041c23b:
        FADDP ST(1), ST(0)
    scene_0041c23d:
        FXCH ST(1)
    scene_0041c23f:
        FMUL dword ptr [EBP - 0x24]
    scene_0041c242:
        FADDP ST(1), ST(0)
    scene_0041c244:
        FSTP dword ptr [EBP - 0x54]
    scene_0041c247:
        MOV dword ptr [ECX + 0x38],EAX
    scene_0041c24a:
        MOV EAX,dword ptr [EBP - 0x78]
    scene_0041c24d:
        MOV dword ptr [ECX + 0x3c],EDX
    scene_0041c250:
        MOV dword ptr [ECX + 0x40],EAX
    scene_0041c253:
        MOV EAX,dword ptr [EBP - 0x74]
    scene_0041c256:
        MOV dword ptr [ECX + 0x44],EAX
    scene_0041c259:
        MOV EAX,dword ptr [EBP - 0x70]
    scene_0041c25c:
        MOV dword ptr [ECX + 0x48],EAX
    scene_0041c25f:
        MOV EAX,dword ptr [EBP - 0x6c]
    scene_0041c262:
        MOV dword ptr [ECX + 0x4c],EAX
    scene_0041c265:
        MOV EAX,dword ptr [EBP - 0x68]
    scene_0041c268:
        MOV dword ptr [ECX + 0x50],EAX
    scene_0041c26b:
        MOV EAX,dword ptr [EBP - 0x64]
    scene_0041c26e:
        MOV dword ptr [ECX + 0x54],EAX
    scene_0041c271:
        MOV EAX,dword ptr [EBP - 0x60]
    scene_0041c274:
        MOV dword ptr [ECX + 0x58],EAX
    scene_0041c277:
        MOV EAX,dword ptr [EBP - 0x5c]
    scene_0041c27a:
        MOV dword ptr [ECX + 0x5c],EAX
    scene_0041c27d:
        MOV EAX,dword ptr [EBP - 0x58]
    scene_0041c280:
        MOV dword ptr [ECX + 0x60],EAX
    scene_0041c283:
        MOV EAX,dword ptr [EBP - 0x54]
    scene_0041c286:
        MOV dword ptr [ECX + 0x64],EAX
    scene_0041c289:
        MOV ESP,EBP
    scene_0041c28b:
        POP EBP
    scene_0041c28c:
        RET 0x4
    scene_0041c28f:
        FSTP ST(0)
    scene_0041c291:
        MOV dword ptr [EBP - 0x50],EDX
    scene_0041c294:
        MOV dword ptr [EBP - 0x30],EDX
    scene_0041c297:
        FLD dword ptr [EBP - 0x4c]
    scene_0041c29a:
        FSTP dword ptr [EBP - 0x20]
    scene_0041c29d:
        FLD dword ptr [EBP - 0x48]
    scene_0041c2a0:
        FLD dword ptr [EBP - 0x44]
    scene_0041c2a3:
        FSTP dword ptr [EBP - 0x10]
    scene_0041c2a6:
        FLD dword ptr [EBP - 0x3c]
    scene_0041c2a9:
        FSTP dword ptr [EBP - 0x1c]
    scene_0041c2ac:
        FLD dword ptr [EBP - 0x38]
    scene_0041c2af:
        FSTP dword ptr [EBP - 0x18]
    scene_0041c2b2:
        FLD dword ptr [EBP - 0x34]
    scene_0041c2b5:
        FSTP dword ptr [EBP - 0x14]
    scene_0041c2b8:
        FXCH ST(2)
    scene_0041c2ba:
        FXCH ST(1)
    scene_0041c2bc:
        JMP scene_0041c0f7
    scene_0041c2c1:
        FSTP ST(0)
    scene_0041c2c3:
        MOV dword ptr [EBP - 0x50],EDX
    scene_0041c2c6:
        MOV dword ptr [EBP - 0x40],EDX
    scene_0041c2c9:
        FLD dword ptr [EBP - 0x4c]
    scene_0041c2cc:
        FSTP dword ptr [EBP - 0x20]
    scene_0041c2cf:
        FLD dword ptr [EBP - 0x48]
    scene_0041c2d2:
        FLD dword ptr [EBP - 0x44]
    scene_0041c2d5:
        FSTP dword ptr [EBP - 0x10]
    scene_0041c2d8:
        FLD dword ptr [EBP - 0x3c]
    scene_0041c2db:
        FSTP dword ptr [EBP - 0x1c]
    scene_0041c2de:
        FLD dword ptr [EBP - 0x38]
    scene_0041c2e1:
        FSTP dword ptr [EBP - 0x18]
    scene_0041c2e4:
        FLD dword ptr [EBP - 0x34]
    scene_0041c2e7:
        FSTP dword ptr [EBP - 0x14]
    scene_0041c2ea:
        FXCH ST(2)
    scene_0041c2ec:
        FXCH ST(1)
    scene_0041c2ee:
        JMP scene_0041c0f7
    scene_0041c2f3:
        FSTP ST(0)
    scene_0041c2f5:
        MOV dword ptr [EBP - 0x40],EDX
    scene_0041c2f8:
        MOV dword ptr [EBP - 0x30],EDX
    scene_0041c2fb:
        FLD dword ptr [EBP - 0x4c]
    scene_0041c2fe:
        FSTP dword ptr [EBP - 0x20]
    scene_0041c301:
        FLD dword ptr [EBP - 0x48]
    scene_0041c304:
        FLD dword ptr [EBP - 0x44]
    scene_0041c307:
        FSTP dword ptr [EBP - 0x10]
    scene_0041c30a:
        FLD dword ptr [EBP - 0x3c]
    scene_0041c30d:
        FSTP dword ptr [EBP - 0x1c]
    scene_0041c310:
        FLD dword ptr [EBP - 0x38]
    scene_0041c313:
        FSTP dword ptr [EBP - 0x18]
    scene_0041c316:
        FLD dword ptr [EBP - 0x34]
    scene_0041c319:
        FSTP dword ptr [EBP - 0x14]
    scene_0041c31c:
        FXCH ST(2)
    scene_0041c31e:
        FXCH ST(1)
    scene_0041c320:
        JMP scene_0041c0f7
    scene_0041c325:
        FSTP ST(2)
    scene_0041c327:
        FSTP ST(1)
    scene_0041c329:
        FSTP ST(0)
    scene_0041c32b:
        FLD dword ptr [EBP - 0x50]
    scene_0041c32e:
        FSTP dword ptr [EBP - 0xc]
    scene_0041c331:
        FLD dword ptr [EBP - 0x4c]
    scene_0041c334:
        FSTP dword ptr [EBP - 0x20]
    scene_0041c337:
        FLD dword ptr [EBP - 0x48]
    scene_0041c33a:
        FLD dword ptr [EBP - 0x44]
    scene_0041c33d:
        FSTP dword ptr [EBP - 0x10]
    scene_0041c340:
        FLD dword ptr [EBP - 0x40]
    scene_0041c343:
        FLD dword ptr [EBP - 0x3c]
    scene_0041c346:
        FSTP dword ptr [EBP - 0x1c]
    scene_0041c349:
        FLD dword ptr [EBP - 0x38]
    scene_0041c34c:
        FSTP dword ptr [EBP - 0x18]
    scene_0041c34f:
        FLD dword ptr [EBP - 0x34]
    scene_0041c352:
        FSTP dword ptr [EBP - 0x14]
    scene_0041c355:
        FLD dword ptr [EBP - 0x30]
    scene_0041c358:
        JMP scene_0041c0f7
