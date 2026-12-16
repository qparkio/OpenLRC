//Exact native ownership action funclets; EBP is restored by MSVC FH3.
__declspec(naked) void __cdecl lrcRefTexAction008a61cc() {
    __asm {
    lrcRefTexLocal008a61cc:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcRefTexLocal008a61d3:
        cmp dword ptr [EBP - 0x58], 0
    lrcRefTexLocal008a61d7:
        JNE lrcRefTexLocal008a61da
    lrcRefTexLocal008a61d9:
        ret 
    lrcRefTexLocal008a61da:
        lea ECX, [EBP - 0x70]
    lrcRefTexLocal008a61dd:
        JMP reftexRawTabDestroy
    }
}
