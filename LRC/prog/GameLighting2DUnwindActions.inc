//Exact native ownership action funclets; EBP is restored by MSVC FH3.
__declspec(naked) void __cdecl lrcLightingAction008a5628() {
    __asm {
    lrcLightingLocal008a5628:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLightingLocal008a562f:
        lea ECX, [EBP - 0x74]
    lrcLightingLocal008a5632:
        JMP lightingIniRelease
    }
}
__declspec(naked) void __cdecl lrcLightingAction008a5644() {
    __asm {
    lrcLightingLocal008a5644:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLightingLocal008a564b:
        mov ECX, dword ptr [EBP - 0x28]
    lrcLightingLocal008a564e:
        JMP lightingRawTabDestructor
    }
}
__declspec(naked) void __cdecl lrcLightingAction008a5653() {
    __asm {
    lrcLightingLocal008a5653:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLightingLocal008a565a:
        mov ECX, dword ptr [EBP - 0x30]
    lrcLightingLocal008a565d:
        add ECX, 0x74
    lrcLightingLocal008a5660:
        JMP lightingRawTabDestructor
    }
}
__declspec(naked) void __cdecl lrcLightingAction008a5665() {
    __asm {
    lrcLightingLocal008a5665:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLightingLocal008a566c:
        mov ECX, dword ptr [EBP - 0x38]
    lrcLightingLocal008a566f:
        JMP lightingNative00421f5c
    }
}
__declspec(naked) void __cdecl lrcLightingAction008a5674() {
    __asm {
    lrcLightingLocal008a5674:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLightingLocal008a567b:
        mov ECX, dword ptr [EBP - 0x30]
    lrcLightingLocal008a567e:
        add ECX, 0x84
    lrcLightingLocal008a5684:
        JMP lightingRawTabDestructor
    }
}
__declspec(naked) void __cdecl lrcLightingAction008a5689() {
    __asm {
    lrcLightingLocal008a5689:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLightingLocal008a5690:
        mov ECX, dword ptr [EBP - 0x30]
    lrcLightingLocal008a5693:
        add ECX, 0xa0
    lrcLightingLocal008a5699:
        JMP lightingNative004220bc
    }
}
__declspec(naked) void __cdecl lrcLightingAction008a56a8() {
    __asm {
    lrcLightingLocal008a56a8:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLightingLocal008a56af:
        mov ECX, dword ptr [EBP - 0x24]
    lrcLightingLocal008a56b2:
        add ECX, 0x84
    lrcLightingLocal008a56b8:
        JMP lightingRawTabDestructor
    }
}
__declspec(naked) void __cdecl lrcLightingAction008a56bd() {
    __asm {
    lrcLightingLocal008a56bd:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLightingLocal008a56c4:
        mov ECX, dword ptr [EBP - 0x24]
    lrcLightingLocal008a56c7:
        add ECX, 0x74
    lrcLightingLocal008a56ca:
        JMP lightingRawTabDestructor
    }
}
__declspec(naked) void __cdecl lrcLightingAction008a56cf() {
    __asm {
    lrcLightingLocal008a56cf:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLightingLocal008a56d6:
        mov ECX, dword ptr [EBP - 0x24]
    lrcLightingLocal008a56d9:
        add ECX, 0xa0
    lrcLightingLocal008a56df:
        JMP lightingNative004220bc
    }
}
__declspec(naked) void __cdecl lrcLightingAction008a56e4() {
    __asm {
    lrcLightingLocal008a56e4:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLightingLocal008a56eb:
        mov ECX, dword ptr [EBP - 0x28]
    lrcLightingLocal008a56ee:
        JMP lightingRawTabDestructor
    }
}
__declspec(naked) void __cdecl lrcLightingAction008a5700() {
    __asm {
    lrcLightingLocal008a5700:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLightingLocal008a5707:
        mov ECX, dword ptr [EBP - 0x24]
    lrcLightingLocal008a570a:
        JMP lightingRawTabDestructor
    }
}
__declspec(naked) void __cdecl lrcLightingAction008a571c() {
    __asm {
    lrcLightingLocal008a571c:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLightingLocal008a5723:
        mov ECX, dword ptr [EBP - 0x24]
    lrcLightingLocal008a5726:
        JMP lightingRawTabDestructor
    }
}
__declspec(naked) void __cdecl lrcLightingAction008a5754() {
    __asm {
    lrcLightingLocal008a5754:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLightingLocal008a575b:
        cmp dword ptr [EBP - 0x30], 0
    lrcLightingLocal008a575f:
        JE lrcLightingLocal008a576a
    lrcLightingLocal008a5761:
        mov EAX, dword ptr [EBP - 0x2c]
    lrcLightingLocal008a5764:
        cmp EAX, 1
    lrcLightingLocal008a5767:
        JE lrcLightingLocal008a576b
    lrcLightingLocal008a5769:
        ret 
    lrcLightingLocal008a576a:
        ret 
    lrcLightingLocal008a576b:
        mov ECX, dword ptr [EBP - 0x34]
    lrcLightingLocal008a576e:
        JMP lightingFreeAny
    }
}
__declspec(naked) void __cdecl lrcLightingAction008a5780() {
    __asm {
    lrcLightingLocal008a5780:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLightingLocal008a5787:
        mov ECX, dword ptr [EBP - 0x40]
    lrcLightingLocal008a578a:
        add ECX, 0x74
    lrcLightingLocal008a578d:
        JMP lightingRawTabDestructor
    }
}
__declspec(naked) void __cdecl lrcLightingAction008a5792() {
    __asm {
    lrcLightingLocal008a5792:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLightingLocal008a5799:
        mov ECX, dword ptr [EBP - 0x40]
    lrcLightingLocal008a579c:
        add ECX, 0x84
    lrcLightingLocal008a57a2:
        JMP lightingRawTabDestructor
    }
}
__declspec(naked) void __cdecl lrcLightingAction008a57a7() {
    __asm {
    lrcLightingLocal008a57a7:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLightingLocal008a57ae:
        cmp dword ptr [EBP - 0x48], 0
    lrcLightingLocal008a57b2:
        JE lrcLightingLocal008a57bd
    lrcLightingLocal008a57b4:
        mov EAX, dword ptr [EBP - 0x3c]
    lrcLightingLocal008a57b7:
        cmp EAX, 1
    lrcLightingLocal008a57ba:
        JE lrcLightingLocal008a57be
    lrcLightingLocal008a57bc:
        ret 
    lrcLightingLocal008a57bd:
        ret 
    lrcLightingLocal008a57be:
        push dword ptr [EBP - 0x60]
    lrcLightingLocal008a57c1:
        CALL lightingDeleteTemporary
    lrcLightingLocal008a57c6:
        pop ECX
    lrcLightingLocal008a57c7:
        JMP lrcLightingLocal008a57bc
    }
}
__declspec(naked) void __cdecl lrcLightingAction008a57c9() {
    __asm {
    lrcLightingLocal008a57c9:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLightingLocal008a57d0:
        mov ECX, dword ptr [EBP - 0x68]
    lrcLightingLocal008a57d3:
        JMP lightingRawTabDestructor
    }
}
__declspec(naked) void __cdecl lrcLightingAction008a57d8() {
    __asm {
    lrcLightingLocal008a57d8:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLightingLocal008a57df:
        cmp dword ptr [EBP - 0x8c], 0
    lrcLightingLocal008a57e6:
        JE lrcLightingLocal008a57f4
    lrcLightingLocal008a57e8:
        mov EAX, dword ptr [EBP - 0x88]
    lrcLightingLocal008a57ee:
        cmp EAX, 1
    lrcLightingLocal008a57f1:
        JE lrcLightingLocal008a57f5
    lrcLightingLocal008a57f3:
        ret 
    lrcLightingLocal008a57f4:
        ret 
    lrcLightingLocal008a57f5:
        mov ECX, dword ptr [EBP - 0x90]
    lrcLightingLocal008a57fb:
        JMP lightingFreeAny
    }
}
__declspec(naked) void __cdecl lrcLightingAction008a5800() {
    __asm {
    lrcLightingLocal008a5800:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLightingLocal008a5807:
        cmp dword ptr [EBP - 0x70], 0
    lrcLightingLocal008a580b:
        JE lrcLightingLocal008a5816
    lrcLightingLocal008a580d:
        mov EAX, dword ptr [EBP - 0x5c]
    lrcLightingLocal008a5810:
        cmp EAX, 1
    lrcLightingLocal008a5813:
        JE lrcLightingLocal008a5817
    lrcLightingLocal008a5815:
        ret 
    lrcLightingLocal008a5816:
        ret 
    lrcLightingLocal008a5817:
        mov ECX, dword ptr [EBP - 0x78]
    lrcLightingLocal008a581a:
        JMP lightingFreeAny
    }
}
__declspec(naked) void __cdecl lrcLightingAction008a582c() {
    __asm {
    lrcLightingLocal008a582c:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLightingLocal008a5833:
        mov ECX, dword ptr [EBP - 0x60]
    lrcLightingLocal008a5836:
        JMP lightingFileInputDestroy
    }
}
__declspec(naked) void __cdecl lrcLightingAction008a583b() {
    __asm {
    lrcLightingLocal008a583b:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLightingLocal008a5842:
        mov ECX, dword ptr [EBP - 0x88]
    lrcLightingLocal008a5848:
        JMP lightingRawTabDestructor
    }
}
__declspec(naked) void __cdecl lrcLightingAction008a584d() {
    __asm {
    lrcLightingLocal008a584d:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLightingLocal008a5854:
        mov ECX, dword ptr [EBP - 0x40]
    lrcLightingLocal008a5857:
        add ECX, 0x74
    lrcLightingLocal008a585a:
        JMP lightingRawTabDestructor
    }
}
__declspec(naked) void __cdecl lrcLightingAction008a585f() {
    __asm {
    lrcLightingLocal008a585f:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLightingLocal008a5866:
        mov ECX, dword ptr [EBP - 0x90]
    lrcLightingLocal008a586c:
        JMP lightingRawTabDestructor
    }
}
__declspec(naked) void __cdecl lrcLightingAction008a5871() {
    __asm {
    lrcLightingLocal008a5871:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLightingLocal008a5878:
        mov ECX, dword ptr [EBP - 0x40]
    lrcLightingLocal008a587b:
        add ECX, 0x84
    lrcLightingLocal008a5881:
        JMP lightingRawTabDestructor
    }
}
__declspec(naked) void __cdecl lrcLightingAction008a5886() {
    __asm {
    lrcLightingLocal008a5886:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLightingLocal008a588d:
        cmp dword ptr [EBP - 0xdc], 0
    lrcLightingLocal008a5894:
        JE lrcLightingLocal008a58a2
    lrcLightingLocal008a5896:
        mov EAX, dword ptr [EBP - 0xd8]
    lrcLightingLocal008a589c:
        cmp EAX, 1
    lrcLightingLocal008a589f:
        JE lrcLightingLocal008a58a3
    lrcLightingLocal008a58a1:
        ret 
    lrcLightingLocal008a58a2:
        ret 
    lrcLightingLocal008a58a3:
        mov ECX, dword ptr [EBP - 0xe0]
    lrcLightingLocal008a58a9:
        JMP lightingFreeAny
    }
}
__declspec(naked) void __cdecl lrcLightingAction008a58ae() {
    __asm {
    lrcLightingLocal008a58ae:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLightingLocal008a58b5:
        cmp dword ptr [EBP - 0xb4], 0
    lrcLightingLocal008a58bc:
        JE lrcLightingLocal008a58ca
    lrcLightingLocal008a58be:
        mov EAX, dword ptr [EBP - 0x98]
    lrcLightingLocal008a58c4:
        cmp EAX, 1
    lrcLightingLocal008a58c7:
        JE lrcLightingLocal008a58cb
    lrcLightingLocal008a58c9:
        ret 
    lrcLightingLocal008a58ca:
        ret 
    lrcLightingLocal008a58cb:
        mov ECX, dword ptr [EBP - 0xc8]
    lrcLightingLocal008a58d1:
        JMP lightingFreeAny
    }
}
__declspec(naked) void __cdecl lrcLightingAction008a58d6() {
    __asm {
    lrcLightingLocal008a58d6:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLightingLocal008a58dd:
        mov ECX, dword ptr [EBP - 0x80]
    lrcLightingLocal008a58e0:
        JMP lightingRawTabDestructor
    }
}
__declspec(naked) void __cdecl lrcLightingAction008a58e5() {
    __asm {
    lrcLightingLocal008a58e5:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLightingLocal008a58ec:
        mov ECX, dword ptr [EBP - 0xc0]
    lrcLightingLocal008a58f2:
        JMP lightingRawTabDestructor
    }
}
__declspec(naked) void __cdecl lrcLightingAction008a58f7() {
    __asm {
    lrcLightingLocal008a58f7:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLightingLocal008a58fe:
        lea ECX, [EBP - 0xb0]
    lrcLightingLocal008a5904:
        JMP lightingFileInputDestroy
    }
}
__declspec(naked) void __cdecl lrcLightingAction008a5909() {
    __asm {
    lrcLightingLocal008a5909:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLightingLocal008a5910:
        cmp dword ptr [EBP - 0x4c], 0
    lrcLightingLocal008a5914:
        JNE lrcLightingLocal008a5917
    lrcLightingLocal008a5916:
        ret 
    lrcLightingLocal008a5917:
        lea ECX, [EBP - 0x5c]
    lrcLightingLocal008a591a:
        JMP lightingRawTabDestructor
    }
}
__declspec(naked) void __cdecl lrcLightingAction008a591f() {
    __asm {
    lrcLightingLocal008a591f:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLightingLocal008a5926:
        cmp dword ptr [EBP - 0x48], 0
    lrcLightingLocal008a592a:
        JE lrcLightingLocal008a5935
    lrcLightingLocal008a592c:
        mov EAX, dword ptr [EBP - 0x3c]
    lrcLightingLocal008a592f:
        cmp EAX, 1
    lrcLightingLocal008a5932:
        JE lrcLightingLocal008a5936
    lrcLightingLocal008a5934:
        ret 
    lrcLightingLocal008a5935:
        ret 
    lrcLightingLocal008a5936:
        push dword ptr [EBP - 0x78]
    lrcLightingLocal008a5939:
        CALL lightingDeleteTemporary
    lrcLightingLocal008a593e:
        pop ECX
    lrcLightingLocal008a593f:
        JMP lrcLightingLocal008a5934
    }
}
