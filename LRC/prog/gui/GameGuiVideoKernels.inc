const std::uint32_t guiVideoConstant_00901b08 = 0x43f00000u;
const std::uint32_t guiVideoConstant_00901b0c = 0x44200000u;
__declspec(naked) std::int32_t __fastcall guiVideoDrawKernel(NativeGuiVideoPlayer*,void*,events::EventRecord*,events::EventHubStorage*) { //005e2168
    __asm {
    guiVideoDrawKernel_005e2168:
        PUSH edi
    guiVideoDrawKernel_005e2169:
        PUSH ebx
    guiVideoDrawKernel_005e216a:
        SUB esp, 0xc
    guiVideoDrawKernel_005e216d:
        MOV edi, ecx
    guiVideoDrawKernel_005e216f:
        MOV ecx, dword ptr [edi + 0x1b0]
    guiVideoDrawKernel_005e2175:
        TEST ecx, ecx
    guiVideoDrawKernel_005e2177:
        JE guiVideoDrawKernel_005e223e
    guiVideoDrawKernel_005e217d:
        MOV eax, dword ptr [ecx]
    guiVideoDrawKernel_005e217f:
        PUSH 0
    guiVideoDrawKernel_005e2181:
        CALL dword ptr [eax + 0x1c]
    guiVideoDrawKernel_005e2184:
        MOV ebx, eax
    guiVideoDrawKernel_005e2186:
        CALL guiVideoEndDrawing
    guiVideoDrawKernel_005e218b:
        CALL guiVideoClip
    guiVideoDrawKernel_005e2190:
        FLD dword ptr [eax + 8]
    guiVideoDrawKernel_005e2193:
        FSUB dword ptr [eax]
    guiVideoDrawKernel_005e2195:
        FSTP dword ptr [esp + 8]
    guiVideoDrawKernel_005e2199:
        FLD dword ptr [eax + 0xc]
    guiVideoDrawKernel_005e219c:
        FSUB dword ptr [eax + 4]
    guiVideoDrawKernel_005e219f:
        FSTP dword ptr [esp + 4]
    guiVideoDrawKernel_005e21a3:
        CALL guiVideoPrepareFont
    guiVideoDrawKernel_005e21a8:
        TEST ebx, ebx
    guiVideoDrawKernel_005e21aa:
        JE guiVideoDrawKernel_005e2248
    guiVideoDrawKernel_005e21b0:
        MOV dword ptr [esp], 0xffffffff
    guiVideoDrawKernel_005e21b7:
        PUSH dword ptr [esp]
    guiVideoDrawKernel_005e21ba:
        CALL guiVideoColor
    guiVideoDrawKernel_005e21bf:
        FLD dword ptr [edi + 0x44]
    guiVideoDrawKernel_005e21c2:
        XOR edx, edx
    guiVideoDrawKernel_005e21c4:
        MOV eax, 0x3f800000
    guiVideoDrawKernel_005e21c9:
        FLD dword ptr [edi + 0x48]
    guiVideoDrawKernel_005e21cc:
        ADD esp, -0x28
    guiVideoDrawKernel_005e21cf:
        FLD st(1)
    guiVideoDrawKernel_005e21d1:
        FLD dword ptr [guiVideoConstant_00901b0c]
    guiVideoDrawKernel_005e21d7:
        FMUL st(1), st(0)
    guiVideoDrawKernel_005e21d9:
        FLD st(2)
    guiVideoDrawKernel_005e21db:
        FLD dword ptr [guiVideoConstant_00901b08]
    guiVideoDrawKernel_005e21e1:
        FMUL st(1), st(0)
    guiVideoDrawKernel_005e21e3:
        MOV ecx, ebx
    guiVideoDrawKernel_005e21e5:
        FLD dword ptr [esp + 0x30]
    guiVideoDrawKernel_005e21e9:
        FDIV st(4), st(0)
    guiVideoDrawKernel_005e21eb:
        FXCH st(4)
    guiVideoDrawKernel_005e21ed:
        FSTP dword ptr [esp]
    guiVideoDrawKernel_005e21f0:
        FLD dword ptr [esp + 0x2c]
    guiVideoDrawKernel_005e21f4:
        FDIV st(2), st(0)
    guiVideoDrawKernel_005e21f6:
        FXCH st(2)
    guiVideoDrawKernel_005e21f8:
        FSTP dword ptr [esp + 4]
    guiVideoDrawKernel_005e21fc:
        FXCH st(5)
    guiVideoDrawKernel_005e21fe:
        FADD dword ptr [edi + 0x4c]
    guiVideoDrawKernel_005e2201:
        FMULP st(2), st(0)
    guiVideoDrawKernel_005e2203:
        FXCH st(2)
    guiVideoDrawKernel_005e2205:
        FDIVP st(1), st(0)
    guiVideoDrawKernel_005e2207:
        FSTP dword ptr [esp + 8]
    guiVideoDrawKernel_005e220b:
        FXCH st(1)
    guiVideoDrawKernel_005e220d:
        FADD dword ptr [edi + 0x50]
    guiVideoDrawKernel_005e2210:
        FMULP st(2), st(0)
    guiVideoDrawKernel_005e2212:
        FDIVP st(1), st(0)
    guiVideoDrawKernel_005e2214:
        FSTP dword ptr [esp + 0xc]
    guiVideoDrawKernel_005e2218:
        MOV dword ptr [esp + 0x10], edx
    guiVideoDrawKernel_005e221c:
        MOV dword ptr [esp + 0x14], edx
    guiVideoDrawKernel_005e2220:
        MOV dword ptr [esp + 0x18], eax
    guiVideoDrawKernel_005e2224:
        MOV dword ptr [esp + 0x1c], edx
    guiVideoDrawKernel_005e2228:
        MOV dword ptr [esp + 0x20], edx
    guiVideoDrawKernel_005e222c:
        MOV dword ptr [esp + 0x24], eax
    guiVideoDrawKernel_005e2230:
        CALL DrawGameFontTextureQuad
    guiVideoDrawKernel_005e2235:
        XOR ecx, ecx
    guiVideoDrawKernel_005e2237:
        XOR edx, edx
    guiVideoDrawKernel_005e2239:
        CALL guiVideoBeginDrawing
    guiVideoDrawKernel_005e223e:
        XOR eax, eax
    guiVideoDrawKernel_005e2240:
        ADD esp, 0xc
    guiVideoDrawKernel_005e2243:
        POP ebx
    guiVideoDrawKernel_005e2244:
        POP edi
    guiVideoDrawKernel_005e2245:
        RET 8
    guiVideoDrawKernel_005e2248:
        MOV dword ptr [esp], 0xff000000
    guiVideoDrawKernel_005e224f:
        JMP guiVideoDrawKernel_005e21b7
    }
}
