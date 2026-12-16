alignas(8) static const unsigned char previewConstant_8fc62c[] = {0x00, 0x00, 0x34, 0x43};
alignas(8) static const unsigned char previewConstant_8fc630[] = {0xdb, 0x0f, 0x49, 0x40};
__declspec(naked) void __fastcall viewerDebugAngles(const NativeScoreVector*, double*) {
    __asm {
        mov eax, ecx
        //0053592e
        fld dword ptr [previewConstant_8fc62c]
        //00535934
        fld dword ptr [eax]
        //00535936
        fmul st(0), st(1)
        //00535938
        fld dword ptr [previewConstant_8fc630]
        //0053593e
        fdiv st(1), st(0)
        //00535940
        fld dword ptr [eax + 4]
        //00535943
        fmul st(0), st(3)
        //00535945
        fdiv st(0), st(1)
        //00535947
        fld dword ptr [eax + 8]
        //0053594a
        fmulp st(4), st(0)
        //0053594c
        fxch st(1)
        //0053594e
        fdivp st(3), st(0)
        fxch st(1)
        fstp qword ptr [edx]
        fstp qword ptr [edx + 8]
        fstp qword ptr [edx + 010h]
        ret
    }
}
