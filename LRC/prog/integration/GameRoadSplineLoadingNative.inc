//Complete pinned original CFGs; only symbolic relocation and borrowed MathTables address.
void __fastcall roadTransformBezier(NativeRoadBezierSpline*,void*,const NativeScoreTransform*);
void __fastcall roadRecalculateBezier(NativeRoadBezierSpline*);
void __fastcall roadBuildDistanceSpline(NativeScoreSpline*,void*,NativeRoadBezierSpline*);
const std::uint32_t roadSplineLiteral_00904888=0x40400000u;
const std::uint32_t roadSplineLiteral_0090488c=0x40000000u;
const std::uint32_t roadSplineLiteral_009048d8=0x00000000u;
const std::uint32_t roadSplineLiteral_009048dc=0x41100000u;
const std::uint32_t roadSplineLiteral_009048e0=0x41400000u;
const std::uint32_t roadSplineLiteral_009048e4=0x40800000u;
const std::uint32_t roadSplineLiteral_009048e8=0x40c00000u;
const std::uint32_t roadSplineLiteral_009048ec=0x3f6325fcu;
const std::uint32_t roadSplineLiteral_009048f0=0x3f000000u;
const std::uint32_t roadSplineLiteral_009048f4=0x3de6d021u;
const std::uint32_t roadSplineLiteral_009048f8=0x40a00000u;
const std::uint32_t roadSplineLiteral_009048fc=0x41000000u;
const std::uint32_t roadSplineLiteral_00904900=0x3d638e39u;
__declspec(naked) void __fastcall roadTransformBezier(NativeRoadBezierSpline*,void*,const NativeScoreTransform*) {
    __asm {
    roadSpline_006e0f54:
        SUB esp, 0x30
    roadSpline_006e0f57:
        XOR edx, edx
    roadSpline_006e0f59:
        CMP dword ptr [ecx + 4], 0
    roadSpline_006e0f5d:
        JLE roadSpline_006e10f7
    roadSpline_006e0f63:
        LEA eax, [edx + edx*8]
    roadSpline_006e0f66:
        ADD eax, eax
    roadSpline_006e0f68:
        ADD eax, eax
    roadSpline_006e0f6a:
        ADD eax, eax
    roadSpline_006e0f6c:
        MOV dword ptr [esp + 0x2c], ebx
    roadSpline_006e0f70:
        MOV dword ptr [esp + 0x28], esi
    roadSpline_006e0f74:
        MOV esi, dword ptr [esp + 0x34]
    roadSpline_006e0f78:
        MOV dword ptr [esp + 0x24], edi
    roadSpline_006e0f7c:
        MOV ebx, dword ptr [ecx + 8]
    roadSpline_006e0f7f:
        INC edx
    roadSpline_006e0f80:
        FLD dword ptr [esi]
    roadSpline_006e0f82:
        FMUL dword ptr [eax + ebx]
    roadSpline_006e0f85:
        FADD dword ptr [esi + 0x24]
    roadSpline_006e0f88:
        FLD dword ptr [esi + 0xc]
    roadSpline_006e0f8b:
        FMUL dword ptr [eax + ebx + 4]
    roadSpline_006e0f8f:
        FADDP st(1), st(0)
    roadSpline_006e0f91:
        FLD dword ptr [esi + 0x18]
    roadSpline_006e0f94:
        FMUL dword ptr [eax + ebx + 8]
    roadSpline_006e0f98:
        FADDP st(1), st(0)
    roadSpline_006e0f9a:
        FSTP dword ptr [esp + 0x18]
    roadSpline_006e0f9e:
        FLD dword ptr [esi + 4]
    roadSpline_006e0fa1:
        FMUL dword ptr [eax + ebx]
    roadSpline_006e0fa4:
        FADD dword ptr [esi + 0x28]
    roadSpline_006e0fa7:
        FLD dword ptr [esi + 0x10]
    roadSpline_006e0faa:
        FMUL dword ptr [eax + ebx + 4]
    roadSpline_006e0fae:
        FADDP st(1), st(0)
    roadSpline_006e0fb0:
        FLD dword ptr [esi + 0x1c]
    roadSpline_006e0fb3:
        FMUL dword ptr [eax + ebx + 8]
    roadSpline_006e0fb7:
        FADDP st(1), st(0)
    roadSpline_006e0fb9:
        FSTP dword ptr [esp + 0x1c]
    roadSpline_006e0fbd:
        FLD dword ptr [esi + 8]
    roadSpline_006e0fc0:
        FMUL dword ptr [eax + ebx]
    roadSpline_006e0fc3:
        FADD dword ptr [esi + 0x2c]
    roadSpline_006e0fc6:
        FLD dword ptr [esi + 0x14]
    roadSpline_006e0fc9:
        FMUL dword ptr [eax + ebx + 4]
    roadSpline_006e0fcd:
        FADDP st(1), st(0)
    roadSpline_006e0fcf:
        FLD dword ptr [esi + 0x20]
    roadSpline_006e0fd2:
        FMUL dword ptr [eax + ebx + 8]
    roadSpline_006e0fd6:
        FADDP st(1), st(0)
    roadSpline_006e0fd8:
        FSTP dword ptr [esp + 0x20]
    roadSpline_006e0fdc:
        MOV edi, dword ptr [esp + 0x18]
    roadSpline_006e0fe0:
        MOV dword ptr [eax + ebx], edi
    roadSpline_006e0fe3:
        MOV edi, dword ptr [esp + 0x1c]
    roadSpline_006e0fe7:
        MOV dword ptr [eax + ebx + 4], edi
    roadSpline_006e0feb:
        MOV edi, dword ptr [esp + 0x20]
    roadSpline_006e0fef:
        MOV dword ptr [eax + ebx + 8], edi
    roadSpline_006e0ff3:
        FLD dword ptr [esi]
    roadSpline_006e0ff5:
        FMUL dword ptr [eax + ebx + 0xc]
    roadSpline_006e0ff9:
        FADD dword ptr [esi + 0x24]
    roadSpline_006e0ffc:
        FLD dword ptr [esi + 0xc]
    roadSpline_006e0fff:
        FMUL dword ptr [eax + ebx + 0x10]
    roadSpline_006e1003:
        FADDP st(1), st(0)
    roadSpline_006e1005:
        FLD dword ptr [esi + 0x18]
    roadSpline_006e1008:
        FMUL dword ptr [eax + ebx + 0x14]
    roadSpline_006e100c:
        FADDP st(1), st(0)
    roadSpline_006e100e:
        FSTP dword ptr [esp + 0xc]
    roadSpline_006e1012:
        FLD dword ptr [esi + 4]
    roadSpline_006e1015:
        FMUL dword ptr [eax + ebx + 0xc]
    roadSpline_006e1019:
        FADD dword ptr [esi + 0x28]
    roadSpline_006e101c:
        FLD dword ptr [esi + 0x10]
    roadSpline_006e101f:
        FMUL dword ptr [eax + ebx + 0x10]
    roadSpline_006e1023:
        FADDP st(1), st(0)
    roadSpline_006e1025:
        FLD dword ptr [esi + 0x1c]
    roadSpline_006e1028:
        FMUL dword ptr [eax + ebx + 0x14]
    roadSpline_006e102c:
        FADDP st(1), st(0)
    roadSpline_006e102e:
        FSTP dword ptr [esp + 0x10]
    roadSpline_006e1032:
        FLD dword ptr [esi + 8]
    roadSpline_006e1035:
        FMUL dword ptr [eax + ebx + 0xc]
    roadSpline_006e1039:
        FADD dword ptr [esi + 0x2c]
    roadSpline_006e103c:
        FLD dword ptr [esi + 0x14]
    roadSpline_006e103f:
        FMUL dword ptr [eax + ebx + 0x10]
    roadSpline_006e1043:
        FADDP st(1), st(0)
    roadSpline_006e1045:
        FLD dword ptr [esi + 0x20]
    roadSpline_006e1048:
        FMUL dword ptr [eax + ebx + 0x14]
    roadSpline_006e104c:
        FADDP st(1), st(0)
    roadSpline_006e104e:
        FSTP dword ptr [esp + 0x14]
    roadSpline_006e1052:
        MOV edi, dword ptr [esp + 0xc]
    roadSpline_006e1056:
        MOV dword ptr [eax + ebx + 0xc], edi
    roadSpline_006e105a:
        MOV edi, dword ptr [esp + 0x10]
    roadSpline_006e105e:
        MOV dword ptr [eax + ebx + 0x10], edi
    roadSpline_006e1062:
        MOV edi, dword ptr [esp + 0x14]
    roadSpline_006e1066:
        MOV dword ptr [eax + ebx + 0x14], edi
    roadSpline_006e106a:
        FLD dword ptr [esi]
    roadSpline_006e106c:
        FMUL dword ptr [eax + ebx + 0x18]
    roadSpline_006e1070:
        FADD dword ptr [esi + 0x24]
    roadSpline_006e1073:
        FLD dword ptr [esi + 0xc]
    roadSpline_006e1076:
        FMUL dword ptr [eax + ebx + 0x1c]
    roadSpline_006e107a:
        FADDP st(1), st(0)
    roadSpline_006e107c:
        FLD dword ptr [esi + 0x18]
    roadSpline_006e107f:
        FMUL dword ptr [eax + ebx + 0x20]
    roadSpline_006e1083:
        FADDP st(1), st(0)
    roadSpline_006e1085:
        FSTP dword ptr [esp]
    roadSpline_006e1088:
        FLD dword ptr [esi + 4]
    roadSpline_006e108b:
        FMUL dword ptr [eax + ebx + 0x18]
    roadSpline_006e108f:
        FADD dword ptr [esi + 0x28]
    roadSpline_006e1092:
        FLD dword ptr [esi + 0x10]
    roadSpline_006e1095:
        FMUL dword ptr [eax + ebx + 0x1c]
    roadSpline_006e1099:
        FADDP st(1), st(0)
    roadSpline_006e109b:
        FLD dword ptr [esi + 0x1c]
    roadSpline_006e109e:
        FMUL dword ptr [eax + ebx + 0x20]
    roadSpline_006e10a2:
        FADDP st(1), st(0)
    roadSpline_006e10a4:
        FSTP dword ptr [esp + 4]
    roadSpline_006e10a8:
        FLD dword ptr [esi + 8]
    roadSpline_006e10ab:
        FMUL dword ptr [eax + ebx + 0x18]
    roadSpline_006e10af:
        FADD dword ptr [esi + 0x2c]
    roadSpline_006e10b2:
        FLD dword ptr [esi + 0x14]
    roadSpline_006e10b5:
        FMUL dword ptr [eax + ebx + 0x1c]
    roadSpline_006e10b9:
        FADDP st(1), st(0)
    roadSpline_006e10bb:
        FLD dword ptr [esi + 0x20]
    roadSpline_006e10be:
        FMUL dword ptr [eax + ebx + 0x20]
    roadSpline_006e10c2:
        FADDP st(1), st(0)
    roadSpline_006e10c4:
        FSTP dword ptr [esp + 8]
    roadSpline_006e10c8:
        MOV edi, dword ptr [esp]
    roadSpline_006e10cb:
        MOV dword ptr [eax + ebx + 0x18], edi
    roadSpline_006e10cf:
        MOV edi, dword ptr [esp + 4]
    roadSpline_006e10d3:
        MOV dword ptr [eax + ebx + 0x1c], edi
    roadSpline_006e10d7:
        MOV edi, dword ptr [esp + 8]
    roadSpline_006e10db:
        MOV dword ptr [eax + ebx + 0x20], edi
    roadSpline_006e10df:
        ADD eax, 0x48
    roadSpline_006e10e2:
        CMP edx, dword ptr [ecx + 4]
    roadSpline_006e10e5:
        JL roadSpline_006e0f7c
    roadSpline_006e10eb:
        MOV ebx, dword ptr [esp + 0x2c]
    roadSpline_006e10ef:
        MOV esi, dword ptr [esp + 0x28]
    roadSpline_006e10f3:
        MOV edi, dword ptr [esp + 0x24]
    roadSpline_006e10f7:
        ADD esp, 0x30
    roadSpline_006e10fa:
        RET 4
    }
}

__declspec(naked) void __fastcall roadRecalculateBezier(NativeRoadBezierSpline*) {
    __asm {
    roadSpline_006e1100:
        PUSH esi
    roadSpline_006e1101:
        MOV edx, 1
    roadSpline_006e1106:
        MOV eax, dword ptr [ecx + 4]
    roadSpline_006e1109:
        CMP eax, 1
    roadSpline_006e110c:
        JLE roadSpline_006e1215
    roadSpline_006e1112:
        FLD dword ptr [roadSplineLiteral_00904888]
    roadSpline_006e1118:
        LEA eax, [edx + edx*8]
    roadSpline_006e111b:
        ADD eax, eax
    roadSpline_006e111d:
        FLD dword ptr [roadSplineLiteral_0090488c]
    roadSpline_006e1123:
        ADD eax, eax
    roadSpline_006e1125:
        ADD eax, eax
    roadSpline_006e1127:
        MOV dword ptr [esp], ebx
    roadSpline_006e112a:
        MOV ebx, edx
    roadSpline_006e112c:
        MOV edx, eax
    roadSpline_006e112e:
        MOV eax, dword ptr [ecx + 8]
    roadSpline_006e1131:
        INC ebx
    roadSpline_006e1132:
        FLD dword ptr [edx + eax - 0x30]
    roadSpline_006e1136:
        FSUB dword ptr [edx + eax - 0x3c]
    roadSpline_006e113a:
        FLD dword ptr [edx + eax - 0x2c]
    roadSpline_006e113e:
        FXCH st(1)
    roadSpline_006e1140:
        FMUL st(0), st(3)
    roadSpline_006e1142:
        FXCH st(1)
    roadSpline_006e1144:
        FSUB dword ptr [edx + eax - 0x38]
    roadSpline_006e1148:
        FMUL st(0), st(3)
    roadSpline_006e114a:
        FLD dword ptr [edx + eax - 0x28]
    roadSpline_006e114e:
        FSUB dword ptr [edx + eax - 0x34]
    roadSpline_006e1152:
        FMUL st(0), st(4)
    roadSpline_006e1154:
        FXCH st(2)
    roadSpline_006e1156:
        FSTP dword ptr [edx + eax - 0x24]
    roadSpline_006e115a:
        FSTP dword ptr [edx + eax - 0x20]
    roadSpline_006e115e:
        FSTP dword ptr [edx + eax - 0x1c]
    roadSpline_006e1162:
        FLD dword ptr [edx + eax - 0x3c]
    roadSpline_006e1166:
        FADD dword ptr [edx + eax]
    roadSpline_006e1169:
        FLD dword ptr [edx + eax - 0x38]
    roadSpline_006e116d:
        FADD dword ptr [edx + eax + 4]
    roadSpline_006e1171:
        FLD dword ptr [edx + eax - 0x34]
    roadSpline_006e1175:
        FADD dword ptr [edx + eax + 8]
    roadSpline_006e1179:
        FLD dword ptr [edx + eax - 0x30]
    roadSpline_006e117d:
        FMUL st(0), st(4)
    roadSpline_006e117f:
        FSUBP st(3), st(0)
    roadSpline_006e1181:
        FLD dword ptr [edx + eax - 0x2c]
    roadSpline_006e1185:
        FMUL st(0), st(4)
    roadSpline_006e1187:
        FSUBP st(2), st(0)
    roadSpline_006e1189:
        FLD dword ptr [edx + eax - 0x28]
    roadSpline_006e118d:
        FMUL st(0), st(4)
    roadSpline_006e118f:
        FSUBP st(1), st(0)
    roadSpline_006e1191:
        FXCH st(2)
    roadSpline_006e1193:
        FMUL st(0), st(4)
    roadSpline_006e1195:
        FXCH st(1)
    roadSpline_006e1197:
        FMUL st(0), st(4)
    roadSpline_006e1199:
        FXCH st(2)
    roadSpline_006e119b:
        FMUL st(0), st(4)
    roadSpline_006e119d:
        FXCH st(1)
    roadSpline_006e119f:
        FSTP dword ptr [edx + eax - 0x18]
    roadSpline_006e11a3:
        FXCH st(1)
    roadSpline_006e11a5:
        FSTP dword ptr [edx + eax - 0x14]
    roadSpline_006e11a9:
        FSTP dword ptr [edx + eax - 0x10]
    roadSpline_006e11ad:
        FLD dword ptr [edx + eax - 0x30]
    roadSpline_006e11b1:
        FSUB dword ptr [edx + eax]
    roadSpline_006e11b4:
        FMUL st(0), st(2)
    roadSpline_006e11b6:
        FLD dword ptr [edx + eax - 0x2c]
    roadSpline_006e11ba:
        FSUB dword ptr [edx + eax + 4]
    roadSpline_006e11be:
        FLD dword ptr [edx + eax - 0x28]
    roadSpline_006e11c2:
        FXCH st(1)
    roadSpline_006e11c4:
        FMUL st(0), st(4)
    roadSpline_006e11c6:
        FXCH st(1)
    roadSpline_006e11c8:
        FSUB dword ptr [edx + eax + 8]
    roadSpline_006e11cc:
        FMUL st(0), st(4)
    roadSpline_006e11ce:
        FXCH st(2)
    roadSpline_006e11d0:
        FADD dword ptr [edx + eax + 0xc]
    roadSpline_006e11d4:
        FXCH st(1)
    roadSpline_006e11d6:
        FADD dword ptr [edx + eax + 0x10]
    roadSpline_006e11da:
        FXCH st(2)
    roadSpline_006e11dc:
        FADD dword ptr [edx + eax + 0x14]
    roadSpline_006e11e0:
        FXCH st(1)
    roadSpline_006e11e2:
        FSUB dword ptr [edx + eax - 0x3c]
    roadSpline_006e11e6:
        FXCH st(2)
    roadSpline_006e11e8:
        FSUB dword ptr [edx + eax - 0x38]
    roadSpline_006e11ec:
        FXCH st(1)
    roadSpline_006e11ee:
        FSUB dword ptr [edx + eax - 0x34]
    roadSpline_006e11f2:
        FXCH st(2)
    roadSpline_006e11f4:
        FSTP dword ptr [edx + eax - 0xc]
    roadSpline_006e11f8:
        FSTP dword ptr [edx + eax - 8]
    roadSpline_006e11fc:
        FSTP dword ptr [edx + eax - 4]
    roadSpline_006e1200:
        MOV eax, dword ptr [ecx + 4]
    roadSpline_006e1203:
        ADD edx, 0x48
    roadSpline_006e1206:
        CMP ebx, eax
    roadSpline_006e1208:
        JL roadSpline_006e112e
    roadSpline_006e120e:
        FSTP st(0)
    roadSpline_006e1210:
        FSTP st(0)
    roadSpline_006e1212:
        MOV ebx, dword ptr [esp]
    roadSpline_006e1215:
        MOVZX edx, byte ptr [ecx + 0x10]
    roadSpline_006e1219:
        TEST edx, edx
    roadSpline_006e121b:
        JE roadSpline_006e12f6
    roadSpline_006e1221:
        LEA eax, [eax + eax*8]
    roadSpline_006e1224:
        MOV ecx, dword ptr [ecx + 8]
    roadSpline_006e1227:
        FLD dword ptr [ecx + eax*8 - 0x30]
    roadSpline_006e122b:
        FSUB dword ptr [ecx + eax*8 - 0x3c]
    roadSpline_006e122f:
        FLD dword ptr [ecx + eax*8 - 0x2c]
    roadSpline_006e1233:
        FSUB dword ptr [ecx + eax*8 - 0x38]
    roadSpline_006e1237:
        FLD dword ptr [ecx + eax*8 - 0x28]
    roadSpline_006e123b:
        FSUB dword ptr [ecx + eax*8 - 0x34]
    roadSpline_006e123f:
        FLD dword ptr [roadSplineLiteral_00904888]
    roadSpline_006e1245:
        FMUL st(3), st(0)
    roadSpline_006e1247:
        FMUL st(2), st(0)
    roadSpline_006e1249:
        FMUL st(1), st(0)
    roadSpline_006e124b:
        FXCH st(3)
    roadSpline_006e124d:
        FSTP dword ptr [ecx + eax*8 - 0x24]
    roadSpline_006e1251:
        FXCH st(1)
    roadSpline_006e1253:
        FSTP dword ptr [ecx + eax*8 - 0x20]
    roadSpline_006e1257:
        FSTP dword ptr [ecx + eax*8 - 0x1c]
    roadSpline_006e125b:
        FLD dword ptr [ecx + eax*8 - 0x3c]
    roadSpline_006e125f:
        FADD dword ptr [ecx]
    roadSpline_006e1261:
        FLD dword ptr [ecx + eax*8 - 0x38]
    roadSpline_006e1265:
        FADD dword ptr [ecx + 4]
    roadSpline_006e1268:
        FLD dword ptr [ecx + eax*8 - 0x34]
    roadSpline_006e126c:
        FADD dword ptr [ecx + 8]
    roadSpline_006e126f:
        FLD dword ptr [roadSplineLiteral_0090488c]
    roadSpline_006e1275:
        FLD dword ptr [ecx + eax*8 - 0x30]
    roadSpline_006e1279:
        FMUL st(0), st(1)
    roadSpline_006e127b:
        FSUBP st(4), st(0)
    roadSpline_006e127d:
        FXCH st(3)
    roadSpline_006e127f:
        FMUL st(0), st(4)
    roadSpline_006e1281:
        FLD dword ptr [ecx + eax*8 - 0x2c]
    roadSpline_006e1285:
        FMUL st(0), st(4)
    roadSpline_006e1287:
        FSUBP st(3), st(0)
    roadSpline_006e1289:
        FLD dword ptr [ecx + eax*8 - 0x28]
    roadSpline_006e128d:
        FMULP st(4), st(0)
    roadSpline_006e128f:
        FXCH st(3)
    roadSpline_006e1291:
        FSUBP st(1), st(0)
    roadSpline_006e1293:
        FXCH st(1)
    roadSpline_006e1295:
        FMUL st(0), st(3)
    roadSpline_006e1297:
        FXCH st(1)
    roadSpline_006e1299:
        FMUL st(0), st(3)
    roadSpline_006e129b:
        FXCH st(2)
    roadSpline_006e129d:
        FSTP dword ptr [ecx + eax*8 - 0x18]
    roadSpline_006e12a1:
        FSTP dword ptr [ecx + eax*8 - 0x14]
    roadSpline_006e12a5:
        FSTP dword ptr [ecx + eax*8 - 0x10]
    roadSpline_006e12a9:
        FLD dword ptr [ecx + eax*8 - 0x30]
    roadSpline_006e12ad:
        FSUB dword ptr [ecx]
    roadSpline_006e12af:
        FMUL st(0), st(1)
    roadSpline_006e12b1:
        FLD dword ptr [ecx + eax*8 - 0x2c]
    roadSpline_006e12b5:
        FSUB dword ptr [ecx + 4]
    roadSpline_006e12b8:
        FLD dword ptr [ecx + eax*8 - 0x28]
    roadSpline_006e12bc:
        FXCH st(1)
    roadSpline_006e12be:
        FMUL st(0), st(3)
    roadSpline_006e12c0:
        FXCH st(1)
    roadSpline_006e12c2:
        FSUB dword ptr [ecx + 8]
    roadSpline_006e12c5:
        FMULP st(3), st(0)
    roadSpline_006e12c7:
        FXCH st(1)
    roadSpline_006e12c9:
        FADD dword ptr [ecx + 0xc]
    roadSpline_006e12cc:
        FXCH st(1)
    roadSpline_006e12ce:
        FADD dword ptr [ecx + 0x10]
    roadSpline_006e12d1:
        FXCH st(2)
    roadSpline_006e12d3:
        FADD dword ptr [ecx + 0x14]
    roadSpline_006e12d6:
        FXCH st(1)
    roadSpline_006e12d8:
        FSUB dword ptr [ecx + eax*8 - 0x3c]
    roadSpline_006e12dc:
        FXCH st(2)
    roadSpline_006e12de:
        FSUB dword ptr [ecx + eax*8 - 0x38]
    roadSpline_006e12e2:
        FXCH st(1)
    roadSpline_006e12e4:
        FSUB dword ptr [ecx + eax*8 - 0x34]
    roadSpline_006e12e8:
        FXCH st(2)
    roadSpline_006e12ea:
        FSTP dword ptr [ecx + eax*8 - 0xc]
    roadSpline_006e12ee:
        FSTP dword ptr [ecx + eax*8 - 8]
    roadSpline_006e12f2:
        FSTP dword ptr [ecx + eax*8 - 4]
    roadSpline_006e12f6:
        POP ecx
    roadSpline_006e12f7:
        RET
    }
}

__declspec(naked) void __fastcall roadBuildDistanceSpline(NativeScoreSpline*,void*,NativeRoadBezierSpline*) {
    __asm {
    roadSpline_006e1530:
        PUSH edi
    roadSpline_006e1531:
        PUSH esi
    roadSpline_006e1532:
        PUSH ebp
    roadSpline_006e1533:
        PUSH ebx
    roadSpline_006e1534:
        SUB esp, 0x24
    roadSpline_006e1537:
        MOV esi, ecx
    roadSpline_006e1539:
        MOV ebp, dword ptr [esp + 0x38]
    roadSpline_006e153d:
        TEST ebp, ebp
    roadSpline_006e153f:
        JE roadSpline_006e18c2
    roadSpline_006e1545:
        MOVZX edi, byte ptr [ebp + 0x10]
    roadSpline_006e1549:
        TEST edi, edi
    roadSpline_006e154b:
        MOV eax, 0
    roadSpline_006e1550:
        SETNE al
    roadSpline_006e1553:
        MOV byte ptr [esi + 0x14], al
    roadSpline_006e1556:
        MOVZX edx, byte ptr [ebp + 0x10]
    roadSpline_006e155a:
        TEST edx, edx
    roadSpline_006e155c:
        JE roadSpline_006e1563
    roadSpline_006e155e:
        MOV ebx, dword ptr [ebp + 4]
    roadSpline_006e1561:
        JMP roadSpline_006e1567
    roadSpline_006e1563:
        MOV ebx, dword ptr [ebp + 4]
    roadSpline_006e1566:
        DEC ebx
    roadSpline_006e1567:
        CMP ebx, dword ptr [esi + 4]
    roadSpline_006e156a:
        JG roadSpline_006e1571
    roadSpline_006e156c:
        MOV dword ptr [esi + 8], ebx
    roadSpline_006e156f:
        JMP roadSpline_006e15b5
    roadSpline_006e1571:
        MOV ecx, dword ptr [esi + 0x10]
    roadSpline_006e1574:
        LEA eax, [ebx + ebx]
    roadSpline_006e1577:
        ADD eax, eax
    roadSpline_006e1579:
        MOV dword ptr [esp + 0x18], ecx
    roadSpline_006e157d:
        ADD eax, eax
    roadSpline_006e157f:
        SUB eax, ebx
    roadSpline_006e1581:
        ADD eax, eax
    roadSpline_006e1583:
        ADD eax, eax
    roadSpline_006e1585:
        ADD eax, eax
    roadSpline_006e1587:
        MOV edx, dword ptr [ecx]
    roadSpline_006e1589:
        PUSH eax
    roadSpline_006e158a:
        PUSH dword ptr [esi + 0xc]
    roadSpline_006e158d:
        CALL dword ptr [edx + 0x20]
    roadSpline_006e1590:
        MOV edi, eax
    roadSpline_006e1592:
        MOV ecx, dword ptr [esp + 0x18]
    roadSpline_006e1596:
        MOV edx, dword ptr [ecx]
    roadSpline_006e1598:
        PUSH edi
    roadSpline_006e1599:
        CALL dword ptr [edx + 8]
    roadSpline_006e159c:
        MOV edx, eax
    roadSpline_006e159e:
        TEST edi, edi
    roadSpline_006e15a0:
        JE roadSpline_006e15b5
    roadSpline_006e15a2:
        MOV dword ptr [esi + 8], ebx
    roadSpline_006e15a5:
        SHR edx, 3
    roadSpline_006e15a8:
        MOV eax, 0x24924925
    roadSpline_006e15ad:
        MUL edx
    roadSpline_006e15af:
        MOV dword ptr [esi + 4], edx
    roadSpline_006e15b2:
        MOV dword ptr [esi + 0xc], edi
    roadSpline_006e15b5:
        MOV ecx, ebp
    roadSpline_006e15b7:
        CALL roadRecalculateBezier
    roadSpline_006e15bc:
        MOV dword ptr [esi], 0
    roadSpline_006e15c2:
        XOR edi, edi
    roadSpline_006e15c4:
        TEST ebx, ebx
    roadSpline_006e15c6:
        JLE roadSpline_006e18c2
    roadSpline_006e15cc:
        FLD dword ptr [roadSplineLiteral_009048dc]
    roadSpline_006e15d2:
        LEA edx, [edi + edi*8]
    roadSpline_006e15d5:
        ADD edx, edx
    roadSpline_006e15d7:
        FLD dword ptr [roadSplineLiteral_009048e0]
    roadSpline_006e15dd:
        ADD edx, edx
    roadSpline_006e15df:
        ADD edx, edx
    roadSpline_006e15e1:
        FLD dword ptr [roadSplineLiteral_009048e4]
    roadSpline_006e15e7:
        LEA eax, [edi + edi]
    roadSpline_006e15ea:
        ADD eax, eax
    roadSpline_006e15ec:
        FLD dword ptr [roadSplineLiteral_009048e8]
    roadSpline_006e15f2:
        ADD eax, eax
    roadSpline_006e15f4:
        SUB eax, edi
    roadSpline_006e15f6:
        FLD dword ptr [roadSplineLiteral_009048ec]
    roadSpline_006e15fc:
        ADD eax, eax
    roadSpline_006e15fe:
        ADD eax, eax
    roadSpline_006e1600:
        FLD dword ptr [roadSplineLiteral_009048f0]
    roadSpline_006e1606:
        ADD eax, eax
    roadSpline_006e1608:
        FLD dword ptr [roadSplineLiteral_009048f4]
    roadSpline_006e160e:
        FLD dword ptr [roadSplineLiteral_00904900]
    roadSpline_006e1614:
        MOV dword ptr [esp + 0x18], edi
    roadSpline_006e1618:
        MOV dword ptr [esp + 0x14], ebx
    roadSpline_006e161c:
        FSTP st(0)
    roadSpline_006e161e:
        FSTP st(0)
    roadSpline_006e1620:
        FSTP st(0)
    roadSpline_006e1622:
        FSTP st(0)
    roadSpline_006e1624:
        FSTP st(0)
    roadSpline_006e1626:
        FSTP st(0)
    roadSpline_006e1628:
        FSTP st(0)
    roadSpline_006e162a:
        FSTP st(0)
    roadSpline_006e162c:
        MOV ebx, dword ptr [ebp + 8]
    roadSpline_006e162f:
        MOV edi, dword ptr [esi + 0xc]
    roadSpline_006e1632:
        MOV ecx, dword ptr [edx + ebx + 0xc]
    roadSpline_006e1636:
        MOV dword ptr [eax + edi + 8], ecx
    roadSpline_006e163a:
        MOV ecx, dword ptr [edx + ebx + 0x10]
    roadSpline_006e163e:
        MOV dword ptr [eax + edi + 0xc], ecx
    roadSpline_006e1642:
        MOV ebx, dword ptr [edx + ebx + 0x14]
    roadSpline_006e1646:
        MOV dword ptr [eax + edi + 0x10], ebx
    roadSpline_006e164a:
        MOV ebx, dword ptr [ebp + 8]
    roadSpline_006e164d:
        MOV edi, dword ptr [esi + 0xc]
    roadSpline_006e1650:
        MOV ecx, dword ptr [edx + ebx + 0x24]
    roadSpline_006e1654:
        MOV dword ptr [eax + edi + 0x14], ecx
    roadSpline_006e1658:
        MOV ecx, dword ptr [edx + ebx + 0x28]
    roadSpline_006e165c:
        MOV dword ptr [eax + edi + 0x18], ecx
    roadSpline_006e1660:
        MOV ebx, dword ptr [edx + ebx + 0x2c]
    roadSpline_006e1664:
        MOV dword ptr [eax + edi + 0x1c], ebx
    roadSpline_006e1668:
        MOV ebx, dword ptr [ebp + 8]
    roadSpline_006e166b:
        MOV edi, dword ptr [esi + 0xc]
    roadSpline_006e166e:
        MOV ecx, dword ptr [edx + ebx + 0x30]
    roadSpline_006e1672:
        MOV dword ptr [eax + edi + 0x20], ecx
    roadSpline_006e1676:
        MOV ecx, dword ptr [edx + ebx + 0x34]
    roadSpline_006e167a:
        MOV dword ptr [eax + edi + 0x24], ecx
    roadSpline_006e167e:
        MOV ebx, dword ptr [edx + ebx + 0x38]
    roadSpline_006e1682:
        MOV dword ptr [eax + edi + 0x28], ebx
    roadSpline_006e1686:
        MOV ebx, dword ptr [ebp + 8]
    roadSpline_006e1689:
        MOV edi, dword ptr [esi + 0xc]
    roadSpline_006e168c:
        MOV ecx, dword ptr [edx + ebx + 0x3c]
    roadSpline_006e1690:
        MOV dword ptr [eax + edi + 0x2c], ecx
    roadSpline_006e1694:
        MOV ecx, dword ptr [edx + ebx + 0x40]
    roadSpline_006e1698:
        MOV dword ptr [eax + edi + 0x30], ecx
    roadSpline_006e169c:
        MOV ebx, dword ptr [edx + ebx + 0x44]
    roadSpline_006e16a0:
        MOV dword ptr [eax + edi + 0x34], ebx
    roadSpline_006e16a4:
        MOV ebx, dword ptr [esi + 0xc]
    roadSpline_006e16a7:
        FLD dword ptr [eax + ebx + 0x2c]
    roadSpline_006e16ab:
        FLD dword ptr [eax + ebx + 0x30]
    roadSpline_006e16af:
        FLD st(1)
    roadSpline_006e16b1:
        FMUL st(0), st(0)
    roadSpline_006e16b3:
        FLD dword ptr [eax + ebx + 0x34]
    roadSpline_006e16b7:
        FLD st(2)
    roadSpline_006e16b9:
        FMUL st(0), st(0)
    roadSpline_006e16bb:
        FADDP st(2), st(0)
    roadSpline_006e16bd:
        FLD st(0)
    roadSpline_006e16bf:
        FMUL st(0), st(0)
    roadSpline_006e16c1:
        FADDP st(2), st(0)
    roadSpline_006e16c3:
        FLD st(3)
    roadSpline_006e16c5:
        FXCH st(2)
    roadSpline_006e16c7:
        FMUL dword ptr [roadSplineLiteral_009048dc]
    roadSpline_006e16cd:
        FSTP dword ptr [esp + 0x20]
    roadSpline_006e16d1:
        FLD dword ptr [eax + ebx + 0x20]
    roadSpline_006e16d5:
        FMUL st(2), st(0)
    roadSpline_006e16d7:
        FLD st(3)
    roadSpline_006e16d9:
        FLD dword ptr [eax + ebx + 0x24]
    roadSpline_006e16dd:
        FMUL st(1), st(0)
    roadSpline_006e16df:
        FXCH st(1)
    roadSpline_006e16e1:
        FADDP st(4), st(0)
    roadSpline_006e16e3:
        FLD st(2)
    roadSpline_006e16e5:
        FLD dword ptr [eax + ebx + 0x28]
    roadSpline_006e16e9:
        FMUL st(1), st(0)
    roadSpline_006e16eb:
        FXCH st(1)
    roadSpline_006e16ed:
        FADDP st(5), st(0)
    roadSpline_006e16ef:
        FLD st(1)
    roadSpline_006e16f1:
        FXCH st(5)
    roadSpline_006e16f3:
        FMUL dword ptr [roadSplineLiteral_009048e0]
    roadSpline_006e16f9:
        FXCH st(5)
    roadSpline_006e16fb:
        FMUL st(0), st(0)
    roadSpline_006e16fd:
        FXCH st(5)
    roadSpline_006e16ff:
        FSTP dword ptr [esp + 0x1c]
    roadSpline_006e1703:
        FLD st(2)
    roadSpline_006e1705:
        FMUL st(0), st(0)
    roadSpline_006e1707:
        FADDP st(5), st(0)
    roadSpline_006e1709:
        FMUL st(0), st(0)
    roadSpline_006e170b:
        FADDP st(4), st(0)
    roadSpline_006e170d:
        FLD dword ptr [eax + ebx + 0x14]
    roadSpline_006e1711:
        FMUL st(6), st(0)
    roadSpline_006e1713:
        FMUL st(2), st(0)
    roadSpline_006e1715:
        FLD dword ptr [eax + ebx + 0x18]
    roadSpline_006e1719:
        FMUL st(6), st(0)
    roadSpline_006e171b:
        FXCH st(6)
    roadSpline_006e171d:
        FADDP st(7), st(0)
    roadSpline_006e171f:
        FLD dword ptr [eax + ebx + 0x1c]
    roadSpline_006e1723:
        FMUL st(4), st(0)
    roadSpline_006e1725:
        FXCH st(4)
    roadSpline_006e1727:
        FADDP st(7), st(0)
    roadSpline_006e1729:
        FLD dword ptr [roadSplineLiteral_009048e4]
    roadSpline_006e172f:
        FMUL st(5), st(0)
    roadSpline_006e1731:
        FXCH st(2)
    roadSpline_006e1733:
        FMUL st(0), st(6)
    roadSpline_006e1735:
        FXCH st(7)
    roadSpline_006e1737:
        FMUL dword ptr [roadSplineLiteral_009048e8]
    roadSpline_006e173d:
        FADDP st(5), st(0)
    roadSpline_006e173f:
        FXCH st(6)
    roadSpline_006e1741:
        FADDP st(2), st(0)
    roadSpline_006e1743:
        FLD dword ptr [eax + ebx + 0x28]
    roadSpline_006e1747:
        FMUL st(0), st(3)
    roadSpline_006e1749:
        FADDP st(2), st(0)
    roadSpline_006e174b:
        FMULP st(1), st(0)
    roadSpline_006e174d:
        FXCH st(4)
    roadSpline_006e174f:
        FMUL st(0), st(0)
    roadSpline_006e1751:
        FXCH st(3)
    roadSpline_006e1753:
        FMUL st(0), st(0)
    roadSpline_006e1755:
        FADDP st(3), st(0)
    roadSpline_006e1757:
        FMUL st(0), st(0)
    roadSpline_006e1759:
        FADDP st(2), st(0)
    roadSpline_006e175b:
        FLD dword ptr [roadSplineLiteral_009048ec]
    roadSpline_006e1761:
        FLD st(0)
    roadSpline_006e1763:
        FLD dword ptr [esp + 0x20]
    roadSpline_006e1767:
        FMUL st(1), st(0)
    roadSpline_006e1769:
        FXCH st(1)
    roadSpline_006e176b:
        FADD dword ptr [esp + 0x1c]
    roadSpline_006e176f:
        FMUL st(0), st(2)
    roadSpline_006e1771:
        FADD st(0), st(3)
    roadSpline_006e1773:
        FMUL st(0), st(2)
    roadSpline_006e1775:
        FADD st(0), st(5)
    roadSpline_006e1777:
        FMULP st(2), st(0)
    roadSpline_006e1779:
        FXCH st(1)
    roadSpline_006e177b:
        FADD st(0), st(3)
    roadSpline_006e177d:
        FSTP dword ptr [esp + 0x10]
    roadSpline_006e1781:
        MOV ecx, dword ptr [esp + 0x10]
    roadSpline_006e1785:
        TEST ecx, ecx
    roadSpline_006e1787:
        JNE roadSpline_006e1791
    roadSpline_006e1789:
        FLD dword ptr [roadSplineLiteral_009048d8]
    roadSpline_006e178f:
        JMP roadSpline_006e17bc
    roadSpline_006e1791:
        MOV ebx, ecx
    roadSpline_006e1793:
        SHR ebx, 8
    roadSpline_006e1796:
        MOVZX edi, bx
    roadSpline_006e1799:
        ADD ecx, 0xc0800000
    roadSpline_006e179f:
        SHR ecx, 1
    roadSpline_006e17a1:
        ADD ecx, 0x3f800000
    roadSpline_006e17a7:
        AND ecx, 0x7f800000
    roadSpline_006e17ad:
        push eax
        mov eax,dword ptr [roadSplineSqrtMantissas]
        or ecx, dword ptr [edi*4 + eax]
        pop eax
    roadSpline_006e17b4:
        MOV dword ptr [esp + 0x10], ecx
    roadSpline_006e17b8:
        FLD dword ptr [esp + 0x10]
    roadSpline_006e17bc:
        FLD st(1)
    roadSpline_006e17be:
        FLD dword ptr [roadSplineLiteral_009048f0]
    roadSpline_006e17c4:
        FMUL st(1), st(0)
    roadSpline_006e17c6:
        FXCH st(1)
    roadSpline_006e17c8:
        FADD dword ptr [esp + 0x1c]
    roadSpline_006e17cc:
        FMUL st(0), st(1)
    roadSpline_006e17ce:
        FADD st(0), st(4)
    roadSpline_006e17d0:
        FMUL st(0), st(1)
    roadSpline_006e17d2:
        FADD st(0), st(6)
    roadSpline_006e17d4:
        FMULP st(1), st(0)
    roadSpline_006e17d6:
        FADD st(0), st(4)
    roadSpline_006e17d8:
        FSTP dword ptr [esp + 8]
    roadSpline_006e17dc:
        MOV ecx, dword ptr [esp + 8]
    roadSpline_006e17e0:
        TEST ecx, ecx
    roadSpline_006e17e2:
        JNE roadSpline_006e17ec
    roadSpline_006e17e4:
        FLD dword ptr [roadSplineLiteral_009048d8]
    roadSpline_006e17ea:
        JMP roadSpline_006e1817
    roadSpline_006e17ec:
        MOV ebx, ecx
    roadSpline_006e17ee:
        SHR ebx, 8
    roadSpline_006e17f1:
        MOVZX edi, bx
    roadSpline_006e17f4:
        ADD ecx, 0xc0800000
    roadSpline_006e17fa:
        SHR ecx, 1
    roadSpline_006e17fc:
        ADD ecx, 0x3f800000
    roadSpline_006e1802:
        AND ecx, 0x7f800000
    roadSpline_006e1808:
        push eax
        mov eax,dword ptr [roadSplineSqrtMantissas]
        or ecx, dword ptr [edi*4 + eax]
        pop eax
    roadSpline_006e180f:
        MOV dword ptr [esp + 8], ecx
    roadSpline_006e1813:
        FLD dword ptr [esp + 8]
    roadSpline_006e1817:
        FLD dword ptr [roadSplineLiteral_009048f4]
    roadSpline_006e181d:
        FMUL st(3), st(0)
    roadSpline_006e181f:
        FXCH st(3)
    roadSpline_006e1821:
        FADD dword ptr [esp + 0x1c]
    roadSpline_006e1825:
        FMUL st(0), st(3)
    roadSpline_006e1827:
        FADDP st(4), st(0)
    roadSpline_006e1829:
        FXCH st(2)
    roadSpline_006e182b:
        FMUL st(3), st(0)
    roadSpline_006e182d:
        FXCH st(5)
    roadSpline_006e182f:
        FADDP st(3), st(0)
    roadSpline_006e1831:
        FXCH st(4)
    roadSpline_006e1833:
        FMULP st(2), st(0)
    roadSpline_006e1835:
        FXCH st(2)
    roadSpline_006e1837:
        FADDP st(1), st(0)
    roadSpline_006e1839:
        FSTP dword ptr [esp]
    roadSpline_006e183c:
        MOV ecx, dword ptr [esp]
    roadSpline_006e183f:
        TEST ecx, ecx
    roadSpline_006e1841:
        JNE roadSpline_006e184b
    roadSpline_006e1843:
        FLD dword ptr [roadSplineLiteral_009048d8]
    roadSpline_006e1849:
        JMP roadSpline_006e1874
    roadSpline_006e184b:
        MOV ebx, ecx
    roadSpline_006e184d:
        SHR ebx, 8
    roadSpline_006e1850:
        MOVZX edi, bx
    roadSpline_006e1853:
        ADD ecx, 0xc0800000
    roadSpline_006e1859:
        SHR ecx, 1
    roadSpline_006e185b:
        ADD ecx, 0x3f800000
    roadSpline_006e1861:
        AND ecx, 0x7f800000
    roadSpline_006e1867:
        push eax
        mov eax,dword ptr [roadSplineSqrtMantissas]
        or ecx, dword ptr [edi*4 + eax]
        pop eax
    roadSpline_006e186e:
        MOV dword ptr [esp], ecx
    roadSpline_006e1871:
        FLD dword ptr [esp]
    roadSpline_006e1874:
        FLD dword ptr [roadSplineLiteral_009048f8]
    roadSpline_006e187a:
        FMUL st(3), st(0)
    roadSpline_006e187c:
        FMULP st(1), st(0)
    roadSpline_006e187e:
        FXCH st(1)
    roadSpline_006e1880:
        FMUL dword ptr [roadSplineLiteral_009048fc]
    roadSpline_006e1886:
        FADDP st(2), st(0)
    roadSpline_006e1888:
        FADDP st(1), st(0)
    roadSpline_006e188a:
        FMUL dword ptr [roadSplineLiteral_00904900]
    roadSpline_006e1890:
        MOV ebx, dword ptr [esi + 0xc]
    roadSpline_006e1893:
        ADD edx, 0x48
    roadSpline_006e1896:
        FSTP dword ptr [eax + ebx]
    roadSpline_006e1899:
        MOV edi, dword ptr [esi + 0xc]
    roadSpline_006e189c:
        MOV ebx, dword ptr [esi + 0xc]
    roadSpline_006e189f:
        FLD dword ptr [eax + edi]
    roadSpline_006e18a2:
        MOV edi, dword ptr [esp + 0x14]
    roadSpline_006e18a6:
        FADD dword ptr [esi]
    roadSpline_006e18a8:
        FST dword ptr [esi]
    roadSpline_006e18aa:
        FSTP dword ptr [eax + ebx + 4]
    roadSpline_006e18ae:
        ADD eax, 0x38
    roadSpline_006e18b1:
        MOV ebx, dword ptr [esp + 0x18]
    roadSpline_006e18b5:
        INC ebx
    roadSpline_006e18b6:
        CMP ebx, edi
    roadSpline_006e18b8:
        MOV dword ptr [esp + 0x18], ebx
    roadSpline_006e18bc:
        JL roadSpline_006e162c
    roadSpline_006e18c2:
        ADD esp, 0x24
    roadSpline_006e18c5:
        POP ebx
    roadSpline_006e18c6:
        POP ebp
    roadSpline_006e18c7:
        POP esi
    roadSpline_006e18c8:
        POP edi
    roadSpline_006e18c9:
        RET 4
    }
}
