//Exact native ownership action funclets; EBP is restored by MSVC FH3.
__declspec(naked) void __cdecl lrcSceneFlareAction008d5050() {
    __asm {
    lrcSceneFlareLocal008d5050:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d5057:
        mov ECX, dword ptr [EBP - 0x30]
    lrcSceneFlareLocal008d505a:
        add ECX, 0x10
    lrcSceneFlareLocal008d505d:
        JMP flareReleaseStringTable
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d5062() {
    __asm {
    lrcSceneFlareLocal008d5062:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d5069:
        mov ECX, dword ptr [EBP - 0x30]
    lrcSceneFlareLocal008d506c:
        JMP flareReleaseTable
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d5071() {
    __asm {
    lrcSceneFlareLocal008d5071:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d5078:
        mov ECX, dword ptr [EBP - 0x28]
    lrcSceneFlareLocal008d507b:
        JMP flareReleaseTable
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d50b4() {
    __asm {
    lrcSceneFlareLocal008d50b4:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d50bb:
        lea ECX, [EBP - 0x48]
    lrcSceneFlareLocal008d50be:
        JMP flareDestroySectorTree
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d50d0() {
    __asm {
    lrcSceneFlareLocal008d50d0:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d50d7:
        cmp dword ptr [EBP - 0x4c], 0
    lrcSceneFlareLocal008d50db:
        JE lrcSceneFlareLocal008d50e6
    lrcSceneFlareLocal008d50dd:
        mov EAX, dword ptr [EBP - 0x44]
    lrcSceneFlareLocal008d50e0:
        cmp EAX, 1
    lrcSceneFlareLocal008d50e3:
        JE lrcSceneFlareLocal008d50e7
    lrcSceneFlareLocal008d50e5:
        ret 
    lrcSceneFlareLocal008d50e6:
        ret 
    lrcSceneFlareLocal008d50e7:
        push dword ptr [EBP - 0xd8]
    lrcSceneFlareLocal008d50ed:
        CALL flareReleaseStackMemory
    lrcSceneFlareLocal008d50f2:
        pop ECX
    lrcSceneFlareLocal008d50f3:
        JMP lrcSceneFlareLocal008d50e5
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d50f5() {
    __asm {
    lrcSceneFlareLocal008d50f5:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d50fc:
        cmp dword ptr [EBP - 0x50], 0
    lrcSceneFlareLocal008d5100:
        JE lrcSceneFlareLocal008d510b
    lrcSceneFlareLocal008d5102:
        mov EAX, dword ptr [EBP - 0x48]
    lrcSceneFlareLocal008d5105:
        cmp EAX, 1
    lrcSceneFlareLocal008d5108:
        JE lrcSceneFlareLocal008d510c
    lrcSceneFlareLocal008d510a:
        ret 
    lrcSceneFlareLocal008d510b:
        ret 
    lrcSceneFlareLocal008d510c:
        push dword ptr [EBP - 0xdc]
    lrcSceneFlareLocal008d5112:
        CALL flareReleaseStackMemory
    lrcSceneFlareLocal008d5117:
        pop ECX
    lrcSceneFlareLocal008d5118:
        JMP lrcSceneFlareLocal008d510a
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d511a() {
    __asm {
    lrcSceneFlareLocal008d511a:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d5121:
        lea ECX, [EBP - 0x134]
    lrcSceneFlareLocal008d5127:
        JMP DestroyPhysicalIni
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d512c() {
    __asm {
    lrcSceneFlareLocal008d512c:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d5133:
        mov ECX, dword ptr [EBP - 0x10c]
    lrcSceneFlareLocal008d5139:
        JMP flareReleaseTable
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d513e() {
    __asm {
    lrcSceneFlareLocal008d513e:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d5145:
        mov ECX, dword ptr [EBP - 0x54]
    lrcSceneFlareLocal008d5148:
        JMP flareReleaseTable
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d514d() {
    __asm {
    lrcSceneFlareLocal008d514d:
        ret 
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d514e() {
    __asm {
    lrcSceneFlareLocal008d514e:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d5155:
        lea ECX, [EBP - 0x78]
    lrcSceneFlareLocal008d5158:
        JMP flareReleaseString
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d5168() {
    __asm {
    lrcSceneFlareLocal008d5168:
        ret 
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d5169() {
    __asm {
    lrcSceneFlareLocal008d5169:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d5170:
        cmp dword ptr [EBP - 0xf0], 0
    lrcSceneFlareLocal008d5177:
        JE lrcSceneFlareLocal008d5185
    lrcSceneFlareLocal008d5179:
        mov EAX, dword ptr [EBP - 0xf8]
    lrcSceneFlareLocal008d517f:
        cmp EAX, 1
    lrcSceneFlareLocal008d5182:
        JE lrcSceneFlareLocal008d5186
    lrcSceneFlareLocal008d5184:
        ret 
    lrcSceneFlareLocal008d5185:
        ret 
    lrcSceneFlareLocal008d5186:
        mov ECX, dword ptr [EBP - 0x100]
    lrcSceneFlareLocal008d518c:
        JMP flareReleaseTable
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d5191() {
    __asm {
    lrcSceneFlareLocal008d5191:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d5198:
        mov ECX, dword ptr [EBP - 0x108]
    lrcSceneFlareLocal008d519e:
        JMP flareReleaseTable
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d51a3() {
    __asm {
    lrcSceneFlareLocal008d51a3:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d51aa:
        mov ECX, dword ptr [EBP - 0x108]
    lrcSceneFlareLocal008d51b0:
        add ECX, 0x10
    lrcSceneFlareLocal008d51b3:
        JMP flareReleaseStringTable
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d51b8() {
    __asm {
    lrcSceneFlareLocal008d51b8:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d51bf:
        mov ECX, dword ptr [EBP - 0x158]
    lrcSceneFlareLocal008d51c5:
        JMP flareReleaseTable
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d51ca() {
    __asm {
    lrcSceneFlareLocal008d51ca:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d51d1:
        mov ECX, dword ptr [EBP - 0x118]
    lrcSceneFlareLocal008d51d7:
        JMP flareReleaseTable
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d51dc() {
    __asm {
    lrcSceneFlareLocal008d51dc:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d51e3:
        lea ECX, [EBP - 0x150]
    lrcSceneFlareLocal008d51e9:
        JMP flareReleaseString
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d51ee() {
    __asm {
    lrcSceneFlareLocal008d51ee:
        ret 
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d51ef() {
    __asm {
    lrcSceneFlareLocal008d51ef:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d51f6:
        cmp dword ptr [EBP - 0xf4], 0
    lrcSceneFlareLocal008d51fd:
        JE lrcSceneFlareLocal008d520b
    lrcSceneFlareLocal008d51ff:
        mov EAX, dword ptr [EBP - 0xfc]
    lrcSceneFlareLocal008d5205:
        cmp EAX, 1
    lrcSceneFlareLocal008d5208:
        JE lrcSceneFlareLocal008d520c
    lrcSceneFlareLocal008d520a:
        ret 
    lrcSceneFlareLocal008d520b:
        ret 
    lrcSceneFlareLocal008d520c:
        mov ECX, dword ptr [EBP - 0x104]
    lrcSceneFlareLocal008d5212:
        JMP flareReleaseTable
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d5217() {
    __asm {
    lrcSceneFlareLocal008d5217:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d521e:
        mov ECX, dword ptr [EBP - 0x110]
    lrcSceneFlareLocal008d5224:
        JMP flareReleaseTable
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d5229() {
    __asm {
    lrcSceneFlareLocal008d5229:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d5230:
        mov ECX, dword ptr [EBP - 0x110]
    lrcSceneFlareLocal008d5236:
        add ECX, 0x10
    lrcSceneFlareLocal008d5239:
        JMP flareReleaseStringTable
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d523e() {
    __asm {
    lrcSceneFlareLocal008d523e:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d5245:
        mov ECX, dword ptr [EBP - 0x160]
    lrcSceneFlareLocal008d524b:
        JMP flareReleaseTable
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d5250() {
    __asm {
    lrcSceneFlareLocal008d5250:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d5257:
        mov ECX, dword ptr [EBP - 0x120]
    lrcSceneFlareLocal008d525d:
        JMP flareReleaseTable
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d5262() {
    __asm {
    lrcSceneFlareLocal008d5262:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d5269:
        cmp dword ptr [EBP - 0x44], 0
    lrcSceneFlareLocal008d526d:
        JNE lrcSceneFlareLocal008d5270
    lrcSceneFlareLocal008d526f:
        ret 
    lrcSceneFlareLocal008d5270:
        mov ECX, dword ptr [EBP - 0x60]
    lrcSceneFlareLocal008d5273:
        JMP flareReleaseTable
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d5278() {
    __asm {
    lrcSceneFlareLocal008d5278:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d527f:
        lea ECX, [EBP - 0x9c]
    lrcSceneFlareLocal008d5285:
        JMP flareReleaseString
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d528a() {
    __asm {
    lrcSceneFlareLocal008d528a:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d5291:
        lea ECX, [EBP - 0xec]
    lrcSceneFlareLocal008d5297:
        JMP flareDestroySectorTree
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d529c() {
    __asm {
    lrcSceneFlareLocal008d529c:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d52a3:
        cmp dword ptr [EBP - 0x50], 0
    lrcSceneFlareLocal008d52a7:
        JNE lrcSceneFlareLocal008d52aa
    lrcSceneFlareLocal008d52a9:
        ret 
    lrcSceneFlareLocal008d52aa:
        mov ECX, dword ptr [EBP - 0x88]
    lrcSceneFlareLocal008d52b0:
        JMP flareReleaseTable
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d52b5() {
    __asm {
    lrcSceneFlareLocal008d52b5:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d52bc:
        lea ECX, [EBP - 0x140]
    lrcSceneFlareLocal008d52c2:
        JMP flareReleaseString
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d52c7() {
    __asm {
    lrcSceneFlareLocal008d52c7:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d52ce:
        mov ECX, dword ptr [EBP - 0x68]
    lrcSceneFlareLocal008d52d1:
        JMP flareReleaseTable
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d52d6() {
    __asm {
    lrcSceneFlareLocal008d52d6:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d52dd:
        mov ECX, dword ptr [EBP - 0x48]
    lrcSceneFlareLocal008d52e0:
        JMP flareReleaseTable
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d52e5() {
    __asm {
    lrcSceneFlareLocal008d52e5:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d52ec:
        lea ECX, [EBP - 0x78]
    lrcSceneFlareLocal008d52ef:
        JMP flareReleaseString
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d52f4() {
    __asm {
    lrcSceneFlareLocal008d52f4:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d52fb:
        lea ECX, [EBP - 0xc4]
    lrcSceneFlareLocal008d5301:
        JMP flareDestroySectorTree
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d5310() {
    __asm {
    lrcSceneFlareLocal008d5310:
        ret 
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d5311() {
    __asm {
    lrcSceneFlareLocal008d5311:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d5318:
        cmp dword ptr [EBP - 0x104], 0
    lrcSceneFlareLocal008d531f:
        JE lrcSceneFlareLocal008d532d
    lrcSceneFlareLocal008d5321:
        mov EAX, dword ptr [EBP - 0x10c]
    lrcSceneFlareLocal008d5327:
        cmp EAX, 1
    lrcSceneFlareLocal008d532a:
        JE lrcSceneFlareLocal008d532e
    lrcSceneFlareLocal008d532c:
        ret 
    lrcSceneFlareLocal008d532d:
        ret 
    lrcSceneFlareLocal008d532e:
        mov ECX, dword ptr [EBP - 0x114]
    lrcSceneFlareLocal008d5334:
        JMP flareReleaseTable
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d5339() {
    __asm {
    lrcSceneFlareLocal008d5339:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d5340:
        mov ECX, dword ptr [EBP - 0x11c]
    lrcSceneFlareLocal008d5346:
        JMP flareReleaseTable
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d534b() {
    __asm {
    lrcSceneFlareLocal008d534b:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d5352:
        mov ECX, dword ptr [EBP - 0x11c]
    lrcSceneFlareLocal008d5358:
        add ECX, 0x10
    lrcSceneFlareLocal008d535b:
        JMP flareReleaseStringTable
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d5360() {
    __asm {
    lrcSceneFlareLocal008d5360:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d5367:
        mov ECX, dword ptr [EBP - 0x16c]
    lrcSceneFlareLocal008d536d:
        JMP flareReleaseTable
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d5372() {
    __asm {
    lrcSceneFlareLocal008d5372:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d5379:
        mov ECX, dword ptr [EBP - 0x12c]
    lrcSceneFlareLocal008d537f:
        JMP flareReleaseTable
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d5384() {
    __asm {
    lrcSceneFlareLocal008d5384:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d538b:
        lea ECX, [EBP - 0x164]
    lrcSceneFlareLocal008d5391:
        JMP flareReleaseString
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d5396() {
    __asm {
    lrcSceneFlareLocal008d5396:
        ret 
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d5397() {
    __asm {
    lrcSceneFlareLocal008d5397:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d539e:
        cmp dword ptr [EBP - 0x108], 0
    lrcSceneFlareLocal008d53a5:
        JE lrcSceneFlareLocal008d53b3
    lrcSceneFlareLocal008d53a7:
        mov EAX, dword ptr [EBP - 0x110]
    lrcSceneFlareLocal008d53ad:
        cmp EAX, 1
    lrcSceneFlareLocal008d53b0:
        JE lrcSceneFlareLocal008d53b4
    lrcSceneFlareLocal008d53b2:
        ret 
    lrcSceneFlareLocal008d53b3:
        ret 
    lrcSceneFlareLocal008d53b4:
        mov ECX, dword ptr [EBP - 0x118]
    lrcSceneFlareLocal008d53ba:
        JMP flareReleaseTable
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d53bf() {
    __asm {
    lrcSceneFlareLocal008d53bf:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d53c6:
        mov ECX, dword ptr [EBP - 0x124]
    lrcSceneFlareLocal008d53cc:
        JMP flareReleaseTable
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d53d1() {
    __asm {
    lrcSceneFlareLocal008d53d1:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d53d8:
        mov ECX, dword ptr [EBP - 0x124]
    lrcSceneFlareLocal008d53de:
        add ECX, 0x10
    lrcSceneFlareLocal008d53e1:
        JMP flareReleaseStringTable
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d53e6() {
    __asm {
    lrcSceneFlareLocal008d53e6:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d53ed:
        mov ECX, dword ptr [EBP - 0x174]
    lrcSceneFlareLocal008d53f3:
        JMP flareReleaseTable
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d53f8() {
    __asm {
    lrcSceneFlareLocal008d53f8:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d53ff:
        mov ECX, dword ptr [EBP - 0x134]
    lrcSceneFlareLocal008d5405:
        JMP flareReleaseTable
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d540a() {
    __asm {
    lrcSceneFlareLocal008d540a:
        ret 
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d540b() {
    __asm {
    lrcSceneFlareLocal008d540b:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d5412:
        mov ECX, dword ptr [EBP - 0xcc]
    lrcSceneFlareLocal008d5418:
        JMP flareReleaseTable
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d541d() {
    __asm {
    lrcSceneFlareLocal008d541d:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d5424:
        mov ECX, dword ptr [EBP - 0x8c]
    lrcSceneFlareLocal008d542a:
        JMP flareReleaseTable
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d542f() {
    __asm {
    lrcSceneFlareLocal008d542f:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d5436:
        cmp dword ptr [EBP - 0x5c], 0
    lrcSceneFlareLocal008d543a:
        JE lrcSceneFlareLocal008d5445
    lrcSceneFlareLocal008d543c:
        mov EAX, dword ptr [EBP - 0x54]
    lrcSceneFlareLocal008d543f:
        cmp EAX, 1
    lrcSceneFlareLocal008d5442:
        JE lrcSceneFlareLocal008d5446
    lrcSceneFlareLocal008d5444:
        ret 
    lrcSceneFlareLocal008d5445:
        ret 
    lrcSceneFlareLocal008d5446:
        push dword ptr [EBP - 0x80]
    lrcSceneFlareLocal008d5449:
        CALL flareReleaseStackMemory
    lrcSceneFlareLocal008d544e:
        pop ECX
    lrcSceneFlareLocal008d544f:
        JMP lrcSceneFlareLocal008d5444
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d5451() {
    __asm {
    lrcSceneFlareLocal008d5451:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d5458:
        lea ECX, [EBP - 0x154]
    lrcSceneFlareLocal008d545e:
        JMP flareReleaseString
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d5463() {
    __asm {
    lrcSceneFlareLocal008d5463:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d546a:
        mov ECX, dword ptr [EBP - 0x4c]
    lrcSceneFlareLocal008d546d:
        JMP flareReleaseTable
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d5472() {
    __asm {
    lrcSceneFlareLocal008d5472:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d5479:
        mov ECX, dword ptr [EBP - 0xc4]
    lrcSceneFlareLocal008d547f:
        JMP flareReleaseTable
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d5484() {
    __asm {
    lrcSceneFlareLocal008d5484:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d548b:
        mov ECX, dword ptr [EBP - 0x64]
    lrcSceneFlareLocal008d548e:
        JMP flareReleaseTable
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d5493() {
    __asm {
    lrcSceneFlareLocal008d5493:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d549a:
        lea ECX, [EBP - 0x7c]
    lrcSceneFlareLocal008d549d:
        JMP flareReleaseString
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d54a2() {
    __asm {
    lrcSceneFlareLocal008d54a2:
        ret 
    }
}
__declspec(naked) void __cdecl lrcSceneFlareAction008d54a3() {
    __asm {
    lrcSceneFlareLocal008d54a3:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFlareLocal008d54aa:
        cmp dword ptr [EBP - 0x60], 0
    lrcSceneFlareLocal008d54ae:
        JE lrcSceneFlareLocal008d54b9
    lrcSceneFlareLocal008d54b0:
        mov EAX, dword ptr [EBP - 0x58]
    lrcSceneFlareLocal008d54b3:
        cmp EAX, 1
    lrcSceneFlareLocal008d54b6:
        JE lrcSceneFlareLocal008d54ba
    lrcSceneFlareLocal008d54b8:
        ret 
    lrcSceneFlareLocal008d54b9:
        ret 
    lrcSceneFlareLocal008d54ba:
        push dword ptr [EBP - 0x84]
    lrcSceneFlareLocal008d54c0:
        CALL flareReleaseStackMemory
    lrcSceneFlareLocal008d54c5:
        pop ECX
    lrcSceneFlareLocal008d54c6:
        JMP lrcSceneFlareLocal008d54b8
    }
}
