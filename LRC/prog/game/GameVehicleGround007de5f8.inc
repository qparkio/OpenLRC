// Complete native007de5f8 from output/garage_ground_collision_dependencies.
// Local compiled source; no original executable addresses or callbacks.
    native_007de5f8:
        PUSH EDI
    native_007de5f9:
        PUSH ESI
    native_007de5fa:
        PUSH EBX
    native_007de5fb:
        SUB ESP,0x10
    native_007de5fe:
        MOV EDI,ECX
    native_007de600:
        MOV ESI,dword ptr [ESP + 0x34]
    native_007de604:
        MOV EAX,dword ptr [ESI + 0x10]
    native_007de607:
        TEST EAX,EAX
    native_007de609:
        JNZ native_007de66a
    native_007de60b:
        MOV EDX,0xffffffff
    native_007de610:
        MOV EBX,dword ptr [ESI + 0x14]
    native_007de613:
        MOV EAX,dword ptr [ESI + 0x18]
    native_007de616:
        CMP EBX,EAX
    native_007de618:
        JNC native_007de65f
    native_007de61a:
        MOV dword ptr [ESP + 0x8],EAX
    native_007de61e:
        MOV dword ptr [ESP + 0x4],EDX
    native_007de622:
        MOV dword ptr [ESP + 0xc],EDI
    native_007de626:
        MOV dword ptr [ESP],EBP
    native_007de629:
        MOV EBP,dword ptr [EBX]
    native_007de62b:
        AND EBP,0xffffff
    native_007de631:
        MOV EAX,EBP
    native_007de633:
        SAR EAX,0x5
    native_007de636:
        MOV EDX,dword ptr [ESP + 0xc]
    native_007de63a:
        MOV EDI,dword ptr [EDX + 0x1c]
    native_007de63d:
        MOV ESI,dword ptr [EDI + EAX*0x4]
    native_007de640:
        MOV ECX,EBP
    native_007de642:
        MOV EDX,0x1
    native_007de647:
        SHL EDX,CL
    native_007de649:
        TEST EDX,ESI
    native_007de64b:
        JZ native_007de6be
    native_007de64d:
        ADD EBX,0x4
    native_007de650:
        MOV EAX,dword ptr [ESP + 0x8]
    native_007de654:
        CMP EBX,EAX
    native_007de656:
        JC native_007de629
    native_007de658:
        MOV EDX,dword ptr [ESP + 0x4]
    native_007de65c:
        MOV EBP,dword ptr [ESP]
    native_007de65f:
        MOV EAX,EDX
    native_007de661:
        ADD ESP,0x10
    native_007de664:
        POP EBX
    native_007de665:
        POP ESI
    native_007de666:
        POP EDI
    native_007de667:
        RET 0x18
    native_007de66a:
        PUSH EAX
    native_007de66b:
        MOV EAX,dword ptr [ESP + 0x34]
    native_007de66f:
        MOV ECX,EDI
    native_007de671:
        PUSH EAX
    native_007de672:
        MOV EDX,dword ptr [ESP + 0x34]
    native_007de676:
        PUSH EDX
    native_007de677:
        MOV EBX,dword ptr [ESP + 0x34]
    native_007de67b:
        PUSH EBX
    native_007de67c:
        MOV EAX,dword ptr [ESP + 0x34]
    native_007de680:
        PUSH EAX
    native_007de681:
        MOV EAX,dword ptr [ESP + 0x34]
    native_007de685:
        PUSH EAX
    native_007de686:
        CALL groundElementHierarchy
    native_007de68b:
        MOV EBX,EAX
    native_007de68d:
        PUSH dword ptr [ESI + 0x14]
    native_007de690:
        MOV EDX,dword ptr [ESP + 0x34]
    native_007de694:
        MOV ECX,EDI
    native_007de696:
        PUSH EDX
    native_007de697:
        MOV ESI,dword ptr [ESP + 0x34]
    native_007de69b:
        PUSH ESI
    native_007de69c:
        MOV EDX,dword ptr [ESP + 0x34]
    native_007de6a0:
        PUSH EDX
    native_007de6a1:
        MOV EDX,dword ptr [ESP + 0x34]
    native_007de6a5:
        PUSH EDX
    native_007de6a6:
        MOV EDX,dword ptr [ESP + 0x34]
    native_007de6aa:
        PUSH EDX
    native_007de6ab:
        CALL groundElementHierarchy
    native_007de6b0:
        CMP EAX,-0x1
    native_007de6b3:
        JZ native_007de713
    native_007de6b5:
        ADD ESP,0x10
    native_007de6b8:
        POP EBX
    native_007de6b9:
        POP ESI
    native_007de6ba:
        POP EDI
    native_007de6bb:
        RET 0x18
    native_007de6be:
        OR ESI,EDX
    native_007de6c0:
        MOV ECX,dword ptr [ESP + 0xc]
    native_007de6c4:
        MOV dword ptr [EDI + EAX*0x4],ESI
    native_007de6c7:
        MOV EAX,dword ptr [ECX + 0x24]
    native_007de6ca:
        CMP EBP,EAX
    native_007de6cc:
        JGE native_007de6d0
    native_007de6ce:
        MOV EAX,EBP
    native_007de6d0:
        MOV EDX,dword ptr [ECX + 0x28]
    native_007de6d3:
        CMP EBP,EDX
    native_007de6d5:
        MOV dword ptr [ECX + 0x24],EAX
    native_007de6d8:
        MOV ESI,dword ptr [ESP + 0x30]
    native_007de6dc:
        JLE native_007de6e0
    native_007de6de:
        MOV EDX,EBP
    native_007de6e0:
        MOV dword ptr [ECX + 0x28],EDX
    native_007de6e3:
        PUSH ESI
    native_007de6e4:
        MOV EDI,dword ptr [ESP + 0x30]
    native_007de6e8:
        PUSH EDI
    native_007de6e9:
        MOV EAX,dword ptr [ESP + 0x30]
    native_007de6ed:
        PUSH EAX
    native_007de6ee:
        MOV EAX,dword ptr [ESP + 0x30]
    native_007de6f2:
        PUSH EAX
    native_007de6f3:
        MOV EAX,dword ptr [ESP + 0x30]
    native_007de6f7:
        PUSH EAX
    native_007de6f8:
        PUSH dword ptr [EBX]
    native_007de6fa:
        CALL groundElementTriangle
    native_007de6ff:
        MOVZX EAX,AL
    native_007de702:
        TEST EAX,EAX
    native_007de704:
        JZ native_007de64d
    native_007de70a:
        MOV dword ptr [ESP + 0x4],EBP
    native_007de70e:
        JMP native_007de64d
    native_007de713:
        MOV EAX,EBX
    native_007de715:
        ADD ESP,0x10
    native_007de718:
        POP EBX
    native_007de719:
        POP ESI
    native_007de71a:
        POP EDI
    native_007de71b:
        RET 0x18
