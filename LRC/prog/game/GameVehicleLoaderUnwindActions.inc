//Exact native ownership action funclets; EBP is restored by MSVC FH3.
__declspec(naked) void __cdecl loaderUnwindAction008bb390() {
    __asm {
    loaderUnwind_008bb390:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb397:
        mov ECX, dword ptr [EBP - 0x358]
    loaderUnwind_008bb39d:
        mov EDX, dword ptr [EBP - 0x354]
    loaderUnwind_008bb3a3:
        JMP loaderUnwindAllocation
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb3a8() {
    __asm {
    loaderUnwind_008bb3a8:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb3af:
        mov ECX, dword ptr [EBP - 0x1d8]
    loaderUnwind_008bb3b5:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb3ba() {
    __asm {
    loaderUnwind_008bb3ba:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb3c1:
        lea ECX, [EBP - 0x8c]
    loaderUnwind_008bb3c7:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb3cc() {
    __asm {
    loaderUnwind_008bb3cc:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb3d3:
        mov ECX, dword ptr [EBP - 0xe8]
    loaderUnwind_008bb3d9:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb3de() {
    __asm {
    loaderUnwind_008bb3de:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb3e5:
        mov ECX, dword ptr [EBP - 0x140]
    loaderUnwind_008bb3eb:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb3f0() {
    __asm {
    loaderUnwind_008bb3f0:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb3f7:
        mov ECX, dword ptr [EBP - 0x350]
    loaderUnwind_008bb3fd:
        mov EDX, dword ptr [EBP - 0x34c]
    loaderUnwind_008bb403:
        JMP loaderUnwindAllocation
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb408() {
    __asm {
    loaderUnwind_008bb408:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb40f:
        lea ECX, [EBP - 0x108]
    loaderUnwind_008bb415:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb41a() {
    __asm {
    loaderUnwind_008bb41a:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb421:
        mov ECX, dword ptr [EBP - 0x348]
    loaderUnwind_008bb427:
        mov EDX, dword ptr [EBP - 0x344]
    loaderUnwind_008bb42d:
        JMP loaderUnwindAllocation
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb432() {
    __asm {
    loaderUnwind_008bb432:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb439:
        mov ECX, dword ptr [EBP - 0xf0]
    loaderUnwind_008bb43f:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb444() {
    __asm {
    loaderUnwind_008bb444:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb44b:
        mov ECX, dword ptr [EBP - 0x340]
    loaderUnwind_008bb451:
        mov EDX, dword ptr [EBP - 0x33c]
    loaderUnwind_008bb457:
        JMP loaderUnwindAllocation
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb45c() {
    __asm {
    loaderUnwind_008bb45c:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb463:
        mov ECX, dword ptr [EBP - 0x1e0]
    loaderUnwind_008bb469:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb46e() {
    __asm {
    loaderUnwind_008bb46e:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb475:
        mov ECX, dword ptr [EBP - 0xf8]
    loaderUnwind_008bb47b:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb480() {
    __asm {
    loaderUnwind_008bb480:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb487:
        mov ECX, dword ptr [EBP - 0x338]
    loaderUnwind_008bb48d:
        mov EDX, dword ptr [EBP - 0x334]
    loaderUnwind_008bb493:
        JMP loaderUnwindAllocation
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb498() {
    __asm {
    loaderUnwind_008bb498:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb49f:
        lea ECX, [EBP - 0x9c]
    loaderUnwind_008bb4a5:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb4aa() {
    __asm {
    loaderUnwind_008bb4aa:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb4b1:
        mov ECX, dword ptr [EBP - 0x330]
    loaderUnwind_008bb4b7:
        mov EDX, dword ptr [EBP - 0x32c]
    loaderUnwind_008bb4bd:
        JMP loaderUnwindAllocation
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb4cc() {
    __asm {
    loaderUnwind_008bb4cc:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb4d3:
        lea ECX, [EBP - 0x50]
    loaderUnwind_008bb4d6:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb4db() {
    __asm {
    loaderUnwind_008bb4db:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb4e2:
        mov ECX, dword ptr [EBP - 0x40]
    loaderUnwind_008bb4e5:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb4ea() {
    __asm {
    loaderUnwind_008bb4ea:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb4f1:
        mov ECX, dword ptr [EBP - 0x58]
    loaderUnwind_008bb4f4:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb504() {
    __asm {
    loaderUnwind_008bb504:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb50b:
        mov ECX, dword ptr [EBP - 0x220]
    loaderUnwind_008bb511:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb516() {
    __asm {
    loaderUnwind_008bb516:
        ret 
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb517() {
    __asm {
    loaderUnwind_008bb517:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb51e:
        mov ECX, dword ptr [EBP - 0x1c0]
    loaderUnwind_008bb524:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb529() {
    __asm {
    loaderUnwind_008bb529:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb530:
        mov ECX, dword ptr [EBP - 0x3a0]
    loaderUnwind_008bb536:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb53b() {
    __asm {
    loaderUnwind_008bb53b:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb542:
        mov ECX, dword ptr [EBP - 0x1f8]
    loaderUnwind_008bb548:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb54d() {
    __asm {
    loaderUnwind_008bb54d:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb554:
        lea ECX, [EBP - 0x288]
    loaderUnwind_008bb55a:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb55f() {
    __asm {
    loaderUnwind_008bb55f:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb566:
        mov ECX, dword ptr [EBP - 0x210]
    loaderUnwind_008bb56c:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb571() {
    __asm {
    loaderUnwind_008bb571:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb578:
        mov ECX, dword ptr [EBP - 0x398]
    loaderUnwind_008bb57e:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb583() {
    __asm {
    loaderUnwind_008bb583:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb58a:
        mov ECX, dword ptr [EBP - 0x380]
    loaderUnwind_008bb590:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb595() {
    __asm {
    loaderUnwind_008bb595:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb59c:
        lea ECX, [EBP - 0x298]
    loaderUnwind_008bb5a2:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb5a7() {
    __asm {
    loaderUnwind_008bb5a7:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb5ae:
        mov ECX, dword ptr [EBP - 0x218]
    loaderUnwind_008bb5b4:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb5b9() {
    __asm {
    loaderUnwind_008bb5b9:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb5c0:
        mov ECX, dword ptr [EBP - 0x228]
    loaderUnwind_008bb5c6:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb5cb() {
    __asm {
    loaderUnwind_008bb5cb:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb5d2:
        lea ECX, [EBP - 0x1d4]
    loaderUnwind_008bb5d8:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb5dd() {
    __asm {
    loaderUnwind_008bb5dd:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb5e4:
        mov ECX, dword ptr [EBP - 0x328]
    loaderUnwind_008bb5ea:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb5ef() {
    __asm {
    loaderUnwind_008bb5ef:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb5f6:
        mov ECX, dword ptr [EBP - 0x230]
    loaderUnwind_008bb5fc:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb601() {
    __asm {
    loaderUnwind_008bb601:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb608:
        lea ECX, [EBP - 0x1f4]
    loaderUnwind_008bb60e:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb613() {
    __asm {
    loaderUnwind_008bb613:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb61a:
        lea ECX, [EBP - 0x2b8]
    loaderUnwind_008bb620:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb625() {
    __asm {
    loaderUnwind_008bb625:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb62c:
        mov ECX, dword ptr [EBP - 0x1b0]
    loaderUnwind_008bb632:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb637() {
    __asm {
    loaderUnwind_008bb637:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb63e:
        mov ECX, dword ptr [EBP - 0x1b8]
    loaderUnwind_008bb644:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb649() {
    __asm {
    loaderUnwind_008bb649:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb650:
        mov ECX, dword ptr [EBP - 0x330]
    loaderUnwind_008bb656:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb65b() {
    __asm {
    loaderUnwind_008bb65b:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb662:
        mov ECX, dword ptr [EBP - 0x238]
    loaderUnwind_008bb668:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb66d() {
    __asm {
    loaderUnwind_008bb66d:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb674:
        lea ECX, [EBP - 0x1e4]
    loaderUnwind_008bb67a:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb67f() {
    __asm {
    loaderUnwind_008bb67f:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb686:
        mov ECX, dword ptr [EBP - 0x100]
    loaderUnwind_008bb68c:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb691() {
    __asm {
    loaderUnwind_008bb691:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb698:
        mov ECX, dword ptr [EBP - 0x378]
    loaderUnwind_008bb69e:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb6a3() {
    __asm {
    loaderUnwind_008bb6a3:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb6aa:
        lea ECX, [EBP - 0xb0]
    loaderUnwind_008bb6b0:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb6b5() {
    __asm {
    loaderUnwind_008bb6b5:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb6bc:
        mov ECX, dword ptr [EBP - 0x88]
    loaderUnwind_008bb6c2:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb6c7() {
    __asm {
    loaderUnwind_008bb6c7:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb6ce:
        mov ECX, dword ptr [EBP - 0x320]
    loaderUnwind_008bb6d4:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb6d9() {
    __asm {
    loaderUnwind_008bb6d9:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb6e0:
        lea ECX, [EBP - 0x268]
    loaderUnwind_008bb6e6:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb6eb() {
    __asm {
    loaderUnwind_008bb6eb:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb6f2:
        mov ECX, dword ptr [EBP - 0x200]
    loaderUnwind_008bb6f8:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb6fd() {
    __asm {
    loaderUnwind_008bb6fd:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb704:
        mov ECX, dword ptr [EBP - 0x388]
    loaderUnwind_008bb70a:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb70f() {
    __asm {
    loaderUnwind_008bb70f:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb716:
        mov ECX, dword ptr [EBP - 0x1a8]
    loaderUnwind_008bb71c:
        add ECX, 4
    loaderUnwind_008bb71f:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb724() {
    __asm {
    loaderUnwind_008bb724:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb72b:
        mov ECX, dword ptr [EBP - 0x1a0]
    loaderUnwind_008bb731:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb736() {
    __asm {
    loaderUnwind_008bb736:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb73d:
        lea ECX, [EBP - 0x258]
    loaderUnwind_008bb743:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb748() {
    __asm {
    loaderUnwind_008bb748:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb74f:
        lea ECX, [EBP - 0x278]
    loaderUnwind_008bb755:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb75a() {
    __asm {
    loaderUnwind_008bb75a:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb761:
        mov ECX, dword ptr [EBP - 0x208]
    loaderUnwind_008bb767:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb76c() {
    __asm {
    loaderUnwind_008bb76c:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb773:
        mov ECX, dword ptr [EBP - 0x3b4]
    loaderUnwind_008bb779:
        mov EDX, dword ptr [EBP - 0x3b0]
    loaderUnwind_008bb77f:
        JMP loaderUnwindAllocation
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb784() {
    __asm {
    loaderUnwind_008bb784:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb78b:
        mov ECX, dword ptr [EBP - 0x390]
    loaderUnwind_008bb791:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb796() {
    __asm {
    loaderUnwind_008bb796:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb79d:
        lea ECX, [EBP - 0x2a8]
    loaderUnwind_008bb7a3:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb7a8() {
    __asm {
    loaderUnwind_008bb7a8:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb7af:
        mov ECX, dword ptr [EBP - 0x3ac]
    loaderUnwind_008bb7b5:
        mov EDX, dword ptr [EBP - 0x3a8]
    loaderUnwind_008bb7bb:
        JMP loaderUnwindAllocation
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb7d8() {
    __asm {
    loaderUnwind_008bb7d8:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb7df:
        mov ECX, dword ptr [EBP - 0x78]
    loaderUnwind_008bb7e2:
        mov EDX, dword ptr [EBP - 0x74]
    loaderUnwind_008bb7e5:
        JMP loaderUnwindAllocation
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb7ea() {
    __asm {
    loaderUnwind_008bb7ea:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb7f1:
        lea ECX, [EBP - 0x44]
    loaderUnwind_008bb7f4:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb7f9() {
    __asm {
    loaderUnwind_008bb7f9:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb800:
        mov ECX, dword ptr [EBP - 0x48]
    loaderUnwind_008bb803:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb814() {
    __asm {
    loaderUnwind_008bb814:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb81b:
        mov ECX, dword ptr [EBP - 0x88]
    loaderUnwind_008bb821:
        mov EDX, dword ptr [EBP - 0x84]
    loaderUnwind_008bb827:
        JMP loaderUnwindAllocation
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb82c() {
    __asm {
    loaderUnwind_008bb82c:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb833:
        cmp dword ptr [EBP - 0x7c], 0
    loaderUnwind_008bb837:
        JE loaderUnwind_008bb842
    loaderUnwind_008bb839:
        mov EAX, dword ptr [EBP - 0x78]
    loaderUnwind_008bb83c:
        cmp EAX, 1
    loaderUnwind_008bb83f:
        JE loaderUnwind_008bb843
    loaderUnwind_008bb841:
        ret 
    loaderUnwind_008bb842:
        ret 
    loaderUnwind_008bb843:
        lea ECX, [EBP - 0x80]
    loaderUnwind_008bb846:
        JMP loaderUnwindReference
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb8e8() {
    __asm {
    loaderUnwind_008bb8e8:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb8ef:
        mov ECX, dword ptr [EBP - 0x8c]
    loaderUnwind_008bb8f5:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb8fa() {
    __asm {
    loaderUnwind_008bb8fa:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb901:
        mov ECX, dword ptr [EBP - 0x104]
    loaderUnwind_008bb907:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb90c() {
    __asm {
    loaderUnwind_008bb90c:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb913:
        lea ECX, [EBP - 0x88]
    loaderUnwind_008bb919:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb91e() {
    __asm {
    loaderUnwind_008bb91e:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb925:
        mov ECX, dword ptr [EBP - 0x74]
    loaderUnwind_008bb928:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb92d() {
    __asm {
    loaderUnwind_008bb92d:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb934:
        lea ECX, [EBP - 0xbc]
    loaderUnwind_008bb93a:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb93f() {
    __asm {
    loaderUnwind_008bb93f:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb946:
        lea ECX, [EBP - 0x114]
    loaderUnwind_008bb94c:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb951() {
    __asm {
    loaderUnwind_008bb951:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb958:
        mov ECX, dword ptr [EBP - 0xa4]
    loaderUnwind_008bb95e:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb963() {
    __asm {
    loaderUnwind_008bb963:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb96a:
        mov ECX, dword ptr [EBP - 0xac]
    loaderUnwind_008bb970:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb975() {
    __asm {
    loaderUnwind_008bb975:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb97c:
        mov ECX, dword ptr [EBP - 0x5c]
    loaderUnwind_008bb97f:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb984() {
    __asm {
    loaderUnwind_008bb984:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb98b:
        lea ECX, [EBP - 0xa0]
    loaderUnwind_008bb991:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb996() {
    __asm {
    loaderUnwind_008bb996:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb99d:
        mov ECX, dword ptr [EBP - 0xdc]
    loaderUnwind_008bb9a3:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb9a8() {
    __asm {
    loaderUnwind_008bb9a8:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb9af:
        lea ECX, [EBP - 0x124]
    loaderUnwind_008bb9b5:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb9ba() {
    __asm {
    loaderUnwind_008bb9ba:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb9c1:
        mov ECX, dword ptr [EBP - 0xe4]
    loaderUnwind_008bb9c7:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb9cc() {
    __asm {
    loaderUnwind_008bb9cc:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb9d3:
        mov ECX, dword ptr [EBP - 0xfc]
    loaderUnwind_008bb9d9:
        JMP loaderUnwindRawTable
    }
}
__declspec(naked) void __cdecl loaderUnwindAction008bb9de() {
    __asm {
    loaderUnwind_008bb9de:
        mov dword ptr [EBP - 4], 0xffffffff
    loaderUnwind_008bb9e5:
        lea ECX, [EBP - 0x6c]
    loaderUnwind_008bb9e8:
        JMP loaderUnwindRawTable
    }
}
