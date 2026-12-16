static const std::uint8_t flyArithmeticConstants[]={0x0,0x0,0x0,0x0,0x0,0x0,0x80,0x3f,0xdb,0xf,0xc9,0xbf,0xdb,0xf,0xc9,0x3f,0x0,0x0,0x80,0xbf,0x0,0x0,0x0,0x0};
__declspec(naked) void flyBeginFrame() {
    __asm {
fly_006d1500:
        PUSH EDI
fly_006d1501:
        PUSH EBP
fly_006d1502:
        SUB ESP,0xc4
fly_006d1508:
        MOV EBP,ECX
fly_006d150a:
        CALL flyConsoleVisible
        TEST AL,AL
        JZ fly_006d152c
fly_006d1521:
        ADD ESP,0xc4
fly_006d1527:
        POP EBP
fly_006d1528:
        POP EDI
fly_006d1529:
        RET 0x8
fly_006d152c:
        FLD dword ptr [ESP + 0xd0]
fly_006d1533:
        FCHS
fly_006d1535:
        PUSH eax
        MOV eax,dword ptr [flyMovementParameters]
        FMUL dword ptr [eax + 0x0]
        POP eax
fly_006d153b:
        FLD ST(0)
fly_006d153d:
        FABS
fly_006d153f:
        FLD dword ptr [ESP + 0xd4]
fly_006d1546:
        FCHS
fly_006d1548:
        PUSH eax
        MOV eax,dword ptr [flyMovementParameters]
        FMUL dword ptr [eax + 0x4]
        POP eax
fly_006d154e:
        FLD dword ptr [EBP + 0x38]
fly_006d1551:
        FLD ST(0)
fly_006d1553:
        FABS
fly_006d1555:
        FCOMP ST(3)
fly_006d1557:
        FXCH ST(2)
fly_006d1559:
        FSTP ST(0)
fly_006d155b:
        FNSTSW AX
fly_006d155d:
        SAHF
fly_006d155e:
        JA fly_006d156f
fly_006d1560:
        FLD ST(1)
fly_006d1562:
        FMUL st(0), ST(3)
fly_006d1564:
        FCOMP dword ptr [flyArithmeticConstants + 0x0]
fly_006d156a:
        FNSTSW AX
fly_006d156c:
        SAHF
fly_006d156d:
        JNC fly_006d1577
fly_006d156f:
        PUSH eax
        MOV eax,dword ptr [flyMovementParameters]
        FLD dword ptr [eax + 0xc]
        POP eax
fly_006d1575:
        JMP fly_006d157d
fly_006d1577:
        PUSH eax
        MOV eax,dword ptr [flyMovementParameters]
        FLD dword ptr [eax + 0x8]
        POP eax
fly_006d157d:
        FLD dword ptr [EBP + 0x3c]
fly_006d1580:
        FLD ST(0)
fly_006d1582:
        FABS
fly_006d1584:
        FLD ST(3)
fly_006d1586:
        FABS
fly_006d1588:
        FCOMPP
fly_006d158a:
        FNSTSW AX
fly_006d158c:
        SAHF
fly_006d158d:
        JC fly_006d159e
fly_006d158f:
        FLD ST(0)
fly_006d1591:
        FMUL st(0), ST(3)
fly_006d1593:
        FCOMP dword ptr [flyArithmeticConstants + 0x0]
fly_006d1599:
        FNSTSW AX
fly_006d159b:
        SAHF
fly_006d159c:
        JNC fly_006d15a6
fly_006d159e:
        PUSH eax
        MOV eax,dword ptr [flyMovementParameters]
        FLD dword ptr [eax + 0x14]
        POP eax
fly_006d15a4:
        JMP fly_006d15ac
fly_006d15a6:
        PUSH eax
        MOV eax,dword ptr [flyMovementParameters]
        FLD dword ptr [eax + 0x10]
        POP eax
fly_006d15ac:
        FLD dword ptr [flyArithmeticConstants + 0x4]
fly_006d15b2:
        FLD ST(3)
fly_006d15b4:
        FSUBR st(0), ST(1)
fly_006d15b6:
        FMULP ST(7), ST(0)
fly_006d15b8:
        FXCH ST(3)
fly_006d15ba:
        FMULP ST(5), ST(0)
fly_006d15bc:
        FXCH ST(4)
fly_006d15be:
        FADDP ST(5), ST(0)
fly_006d15c0:
        FXCH ST(4)
fly_006d15c2:
        FST dword ptr [EBP + 0x38]
fly_006d15c5:
        FXCH ST(1)
fly_006d15c7:
        FSUB st(0), ST(3)
fly_006d15c9:
        FMULP ST(2), ST(0)
fly_006d15cb:
        FXCH ST(2)
fly_006d15cd:
        FMULP ST(3), ST(0)
fly_006d15cf:
        FADDP ST(2), ST(0)
fly_006d15d1:
        FXCH ST(1)
fly_006d15d3:
        FST dword ptr [EBP + 0x3c]
fly_006d15d6:
        FLD dword ptr [EBP + 0x40]
fly_006d15d9:
        FADDP ST(2), ST(0)
fly_006d15db:
        FXCH ST(1)
fly_006d15dd:
        FST dword ptr [EBP + 0x40]
fly_006d15e0:
        FLD dword ptr [EBP + 0x44]
fly_006d15e3:
        FADDP ST(2), ST(0)
fly_006d15e5:
        FXCH ST(1)
fly_006d15e7:
        FCOM dword ptr [flyArithmeticConstants + 0x8]
fly_006d15ed:
        FNSTSW AX
fly_006d15ef:
        SAHF
fly_006d15f0:
        JNC fly_006d15fe
fly_006d15f2:
        FSTP ST(0)
fly_006d15f4:
        MOV EAX,0xbfc90fdb
fly_006d15f9:
        MOV dword ptr [EBP + 0x44],EAX
fly_006d15fc:
        JMP fly_006d1612
fly_006d15fe:
        FLD dword ptr [flyArithmeticConstants + 0xc]
fly_006d1604:
        FCOM ST(1)
fly_006d1606:
        FNSTSW AX
fly_006d1608:
        SAHF
fly_006d1609:
        JNC fly_006d160d
fly_006d160b:
        FST ST(1)
fly_006d160d:
        FSTP ST(0)
fly_006d160f:
        FSTP dword ptr [EBP + 0x44]
fly_006d1612:
        MOV EAX,dword ptr [EBP + 0x6c]
fly_006d1615:
        MOV dword ptr [ESP + 0xb8],EAX
fly_006d161c:
        MOV EDX,dword ptr [EBP + 0x70]
fly_006d161f:
        XOR EAX,EAX
fly_006d1621:
        MOV dword ptr [ESP + 0xbc],EDX
fly_006d1628:
        MOV EDI,dword ptr [EBP + 0x74]
fly_006d162b:
        MOV dword ptr [ESP + 0xc0],EDI
fly_006d1632:
        MOV dword ptr [ESP + 0x7c],EAX
fly_006d1636:
        MOV dword ptr [ESP + 0x80],EAX
fly_006d163d:
        MOV dword ptr [ESP + 0x84],EAX
fly_006d1644:
        MOV dword ptr [ESP + 0x88],EAX
fly_006d164b:
        MOV dword ptr [ESP + 0x8c],EAX
fly_006d1652:
        MOV dword ptr [ESP + 0x90],EAX
fly_006d1659:
        MOV dword ptr [ESP + 0x94],EAX
fly_006d1660:
        MOV dword ptr [ESP + 0x98],EAX
fly_006d1667:
        MOV dword ptr [ESP + 0x9c],EAX
fly_006d166e:
        MOV dword ptr [ESP + 0xa0],EAX
fly_006d1675:
        MOV dword ptr [ESP + 0xa4],EAX
fly_006d167c:
        MOV dword ptr [ESP + 0xa8],EAX
fly_006d1683:
        MOV EDX,0x3f800000
fly_006d1688:
        MOV dword ptr [ESP + 0x8c],EDX
fly_006d168f:
        FCOM dword ptr [flyArithmeticConstants + 0x0]
fly_006d1695:
        FNSTSW AX
fly_006d1697:
        SAHF
fly_006d1698:
        JZ fly_006d1c40
fly_006d169e:
        FSINCOS
fly_006d16a0:
        LEA ECX,[ESP + 0x84]
fly_006d16a7:
        LEA EDX,[ESP + 0x94]
fly_006d16ae:
        FST dword ptr [ESP + 0x7c]
fly_006d16b2:
        FSTP dword ptr [ESP + 0x9c]
fly_006d16b9:
        FST dword ptr [ECX]
fly_006d16bb:
        FCHS
fly_006d16bd:
        FSTP dword ptr [EDX]
fly_006d16bf:
        FLD dword ptr [EBP + 0x44]
fly_006d16c2:
        XOR EAX,EAX
fly_006d16c4:
        MOV dword ptr [ESP + 0x4c],EAX
fly_006d16c8:
        MOV dword ptr [ESP + 0x50],EAX
fly_006d16cc:
        MOV dword ptr [ESP + 0x54],EAX
fly_006d16d0:
        MOV dword ptr [ESP + 0x58],EAX
fly_006d16d4:
        MOV dword ptr [ESP + 0x5c],EAX
fly_006d16d8:
        MOV dword ptr [ESP + 0x60],EAX
fly_006d16dc:
        MOV dword ptr [ESP + 0x64],EAX
fly_006d16e0:
        MOV dword ptr [ESP + 0x68],EAX
fly_006d16e4:
        MOV dword ptr [ESP + 0x6c],EAX
fly_006d16e8:
        MOV dword ptr [ESP + 0x70],EAX
fly_006d16ec:
        MOV dword ptr [ESP + 0x74],EAX
fly_006d16f0:
        MOV dword ptr [ESP + 0x78],EAX
fly_006d16f4:
        MOV EDI,0x3f800000
fly_006d16f9:
        FLD dword ptr [flyArithmeticConstants + 0x4]
fly_006d16ff:
        FLD dword ptr [flyArithmeticConstants + 0x4]
fly_006d1705:
        MOV dword ptr [ESP + 0x4c],EDI
fly_006d1709:
        FXCH ST(2)
fly_006d170b:
        FCOM dword ptr [flyArithmeticConstants + 0x0]
fly_006d1711:
        FNSTSW AX
fly_006d1713:
        SAHF
fly_006d1714:
        JZ fly_006d1c22
fly_006d171a:
        FSTP ST(2)
fly_006d171c:
        FSTP ST(0)
fly_006d171e:
        FSINCOS
fly_006d1720:
        FLD ST(0)
fly_006d1722:
        FLD ST(2)
fly_006d1724:
        FXCH ST(2)
fly_006d1726:
        FST dword ptr [ESP + 0x6c]
fly_006d172a:
        FXCH ST(2)
fly_006d172c:
        FCHS
fly_006d172e:
        FXCH ST(2)
fly_006d1730:
        FST dword ptr [ESP + 0x5c]
fly_006d1734:
        FXCH ST(3)
fly_006d1736:
        FST dword ptr [ESP + 0x68]
fly_006d173a:
        FXCH ST(2)
fly_006d173c:
        FST dword ptr [ESP]
fly_006d173f:
        FSTP dword ptr [ESP + 0x60]
fly_006d1743:
        FXCH ST(1)
fly_006d1745:
        FST dword ptr [ESP + 0xc]
fly_006d1749:
        FXCH ST(1)
fly_006d174b:
        FST dword ptr [ESP + 0x8]
fly_006d174f:
        FXCH ST(2)
fly_006d1751:
        FSTP dword ptr [ESP + 0x4]
fly_006d1755:
        FLD dword ptr [ESP + 0x7c]
fly_006d1759:
        FLD dword ptr [EDX]
fly_006d175b:
        FLD ST(0)
fly_006d175d:
        FLD dword ptr [ESP + 0x88]
fly_006d1764:
        FLD ST(0)
fly_006d1766:
        FXCH ST(1)
fly_006d1768:
        FMUL ST(6), ST(0)
fly_006d176a:
        FLD dword ptr [flyArithmeticConstants + 0x4]
fly_006d1770:
        FMUL st(0), ST(5)
fly_006d1772:
        FXCH ST(1)
fly_006d1774:
        FMUL ST(6), ST(0)
fly_006d1776:
        FXCH ST(2)
fly_006d1778:
        FMUL dword ptr [ESP + 0x50]
fly_006d177c:
        FADDP ST(1), ST(0)
fly_006d177e:
        FLD dword ptr [ESP + 0x54]
fly_006d1782:
        FMUL ST(3), ST(0)
fly_006d1784:
        FXCH ST(3)
fly_006d1786:
        FADDP ST(1), ST(0)
fly_006d1788:
        FSTP dword ptr [ESP + 0x10]
fly_006d178c:
        FLD ST(3)
fly_006d178e:
        MOV EAX,dword ptr [ESP + 0x10]
fly_006d1792:
        FLD dword ptr [ESP + 0x58]
fly_006d1796:
        FMUL ST(1), ST(0)
fly_006d1798:
        FXCH ST(7)
fly_006d179a:
        FADDP ST(1), ST(0)
fly_006d179c:
        FLD dword ptr [ESP]
fly_006d179f:
        FMUL st(0), ST(4)
fly_006d17a1:
        FADDP ST(1), ST(0)
fly_006d17a3:
        FSTP dword ptr [ESP + 0x1c]
fly_006d17a7:
        FLD ST(3)
fly_006d17a9:
        FLD dword ptr [ESP + 0x64]
fly_006d17ad:
        FMUL ST(1), ST(0)
fly_006d17af:
        FXCH ST(6)
fly_006d17b1:
        FADDP ST(1), ST(0)
fly_006d17b3:
        FLD dword ptr [ESP + 0x4]
fly_006d17b7:
        FMUL st(0), ST(4)
fly_006d17b9:
        FADDP ST(1), ST(0)
fly_006d17bb:
        FSTP dword ptr [ESP + 0x28]
fly_006d17bf:
        FXCH ST(3)
fly_006d17c1:
        FMUL dword ptr [ESP + 0x70]
fly_006d17c5:
        FADD dword ptr [ESP + 0xa0]
fly_006d17cc:
        FXCH ST(3)
fly_006d17ce:
        FMUL dword ptr [ESP + 0x74]
fly_006d17d2:
        FADDP ST(3), ST(0)
fly_006d17d4:
        FXCH ST(1)
fly_006d17d6:
        FMUL dword ptr [ESP + 0x78]
fly_006d17da:
        FADDP ST(2), ST(0)
fly_006d17dc:
        FXCH ST(1)
fly_006d17de:
        FSTP dword ptr [ESP + 0x34]
fly_006d17e2:
        FLD dword ptr [ESP + 0x80]
fly_006d17e9:
        FLD dword ptr [flyArithmeticConstants + 0x4]
fly_006d17ef:
        FMUL st(0), ST(1)
fly_006d17f1:
        FLD dword ptr [ESP + 0x8c]
fly_006d17f8:
        FLD ST(0)
fly_006d17fa:
        FMUL dword ptr [ESP + 0x50]
fly_006d17fe:
        FADDP ST(2), ST(0)
fly_006d1800:
        FLD dword ptr [ESP + 0x98]
fly_006d1807:
        FLD ST(0)
fly_006d1809:
        FMUL st(0), ST(5)
fly_006d180b:
        FADDP ST(3), ST(0)
fly_006d180d:
        FXCH ST(2)
fly_006d180f:
        FSTP dword ptr [ESP + 0x14]
fly_006d1813:
        FLD ST(2)
fly_006d1815:
        FMUL st(0), ST(6)
fly_006d1817:
        FLD dword ptr [ESP + 0x8]
fly_006d181b:
        FMUL st(0), ST(2)
fly_006d181d:
        FADDP ST(1), ST(0)
fly_006d181f:
        FLD dword ptr [ESP]
fly_006d1822:
        FMUL st(0), ST(3)
fly_006d1824:
        FADDP ST(1), ST(0)
fly_006d1826:
        FSTP dword ptr [ESP + 0x20]
fly_006d182a:
        FLD ST(2)
fly_006d182c:
        FMUL st(0), ST(5)
fly_006d182e:
        FLD dword ptr [ESP + 0xc]
fly_006d1832:
        FMUL st(0), ST(2)
fly_006d1834:
        FADDP ST(1), ST(0)
fly_006d1836:
        FLD dword ptr [ESP + 0x4]
fly_006d183a:
        FMUL st(0), ST(3)
fly_006d183c:
        FADDP ST(1), ST(0)
fly_006d183e:
        FSTP dword ptr [ESP + 0x2c]
fly_006d1842:
        MOV EDX,dword ptr [ESP + 0x14]
fly_006d1846:
        FLD dword ptr [ESP + 0x70]
fly_006d184a:
        FMUL ST(3), ST(0)
fly_006d184c:
        FXCH ST(3)
fly_006d184e:
        FADD dword ptr [ESP + 0xa4]
fly_006d1855:
        FXCH ST(1)
fly_006d1857:
        FMUL dword ptr [ESP + 0x74]
fly_006d185b:
        FADDP ST(1), ST(0)
fly_006d185d:
        FXCH ST(1)
fly_006d185f:
        FMUL dword ptr [ESP + 0x78]
fly_006d1863:
        FADDP ST(1), ST(0)
fly_006d1865:
        FSTP dword ptr [ESP + 0x38]
fly_006d1869:
        FLD dword ptr [ECX]
fly_006d186b:
        FMUL ST(4), ST(0)
fly_006d186d:
        FMUL ST(3), ST(0)
fly_006d186f:
        FLD dword ptr [flyArithmeticConstants + 0x4]
fly_006d1875:
        FMUL st(0), ST(1)
fly_006d1877:
        FXCH ST(2)
fly_006d1879:
        FMULP ST(1), ST(0)
fly_006d187b:
        FLD dword ptr [ESP + 0x90]
fly_006d1882:
        FLD dword ptr [ESP + 0x50]
fly_006d1886:
        FMUL st(0), ST(1)
fly_006d1888:
        FADDP ST(3), ST(0)
fly_006d188a:
        FLD dword ptr [ESP + 0x9c]
fly_006d1891:
        FMUL ST(4), ST(0)
fly_006d1893:
        FXCH ST(4)
fly_006d1895:
        FADDP ST(3), ST(0)
fly_006d1897:
        FXCH ST(2)
fly_006d1899:
        FSTP dword ptr [ESP + 0x18]
fly_006d189d:
        MOV EDI,dword ptr [ESP + 0x18]
fly_006d18a1:
        FLD dword ptr [ESP + 0x8]
fly_006d18a5:
        FMUL st(0), ST(2)
fly_006d18a7:
        FADDP ST(5), ST(0)
fly_006d18a9:
        FLD dword ptr [ESP]
fly_006d18ac:
        FMUL st(0), ST(3)
fly_006d18ae:
        FADDP ST(5), ST(0)
fly_006d18b0:
        FXCH ST(4)
fly_006d18b2:
        FSTP dword ptr [ESP + 0x24]
fly_006d18b6:
        FLD dword ptr [ESP + 0xc]
fly_006d18ba:
        FMUL st(0), ST(1)
fly_006d18bc:
        FADDP ST(3), ST(0)
fly_006d18be:
        FLD dword ptr [ESP + 0x4]
fly_006d18c2:
        FMUL st(0), ST(2)
fly_006d18c4:
        FADDP ST(3), ST(0)
fly_006d18c6:
        FXCH ST(2)
fly_006d18c8:
        FSTP dword ptr [ESP + 0x30]
fly_006d18cc:
        FXCH ST(2)
fly_006d18ce:
        FADD dword ptr [ESP + 0xa8]
fly_006d18d5:
        FXCH ST(1)
fly_006d18d7:
        FMUL dword ptr [ESP + 0x74]
fly_006d18db:
        FADDP ST(1), ST(0)
fly_006d18dd:
        FXCH ST(1)
fly_006d18df:
        FMUL dword ptr [ESP + 0x78]
fly_006d18e3:
        FADDP ST(1), ST(0)
fly_006d18e5:
        FSTP dword ptr [ESP + 0x3c]
fly_006d18e9:
        MOV dword ptr [EBP + 0x48],EAX
fly_006d18ec:
        MOV dword ptr [EBP + 0x4c],EDX
fly_006d18ef:
        MOV EAX,dword ptr [ESP + 0x1c]
fly_006d18f3:
        MOV dword ptr [EBP + 0x50],EDI
fly_006d18f6:
        MOV dword ptr [EBP + 0x54],EAX
fly_006d18f9:
        MOV EAX,dword ptr [ESP + 0x20]
fly_006d18fd:
        MOV dword ptr [EBP + 0x58],EAX
fly_006d1900:
        MOV EAX,dword ptr [ESP + 0x24]
fly_006d1904:
        MOV dword ptr [EBP + 0x5c],EAX
fly_006d1907:
        MOV EAX,dword ptr [ESP + 0x28]
fly_006d190b:
        MOV dword ptr [EBP + 0x60],EAX
fly_006d190e:
        MOV EAX,dword ptr [ESP + 0x2c]
fly_006d1912:
        MOV dword ptr [EBP + 0x64],EAX
fly_006d1915:
        MOV EAX,dword ptr [ESP + 0x30]
fly_006d1919:
        MOV dword ptr [EBP + 0x68],EAX
fly_006d191c:
        MOV EAX,dword ptr [ESP + 0x34]
fly_006d1920:
        MOV dword ptr [EBP + 0x6c],EAX
fly_006d1923:
        MOV EAX,dword ptr [ESP + 0x38]
fly_006d1927:
        MOV dword ptr [EBP + 0x70],EAX
fly_006d192a:
        MOV EAX,dword ptr [ESP + 0x3c]
fly_006d192e:
        MOV dword ptr [EBP + 0x74],EAX
fly_006d1931:
        MOV EAX,dword ptr [ESP + 0xb8]
fly_006d1938:
        MOV dword ptr [EBP + 0x6c],EAX
fly_006d193b:
        MOV EAX,dword ptr [ESP + 0xbc]
fly_006d1942:
        MOV dword ptr [EBP + 0x70],EAX
fly_006d1945:
        MOV EAX,dword ptr [ESP + 0xc0]
fly_006d194c:
        MOV dword ptr [EBP + 0x74],EAX
fly_006d194f:
        PUSH dword ptr [EBP + 0x44]
fly_006d1952:
        PUSH dword ptr [EBP + 0x40]
fly_006d1955:
        CALL flySetEnvironmentAngles
fly_006d195a:
        PUSH eax
        MOV eax,dword ptr [flyMovementParameters]
        FLD dword ptr [eax + 0x18]
        POP eax
fly_006d1960:
        LEA ECX,[EBP + 0x20]
fly_006d1963:
        FSTP dword ptr [ESP]
fly_006d1966:
        FLD dword ptr [flyArithmeticConstants + 0x0]
fly_006d196c:
        FSTP dword ptr [ESP + 0xc]
fly_006d1970:
        FLD dword ptr [flyArithmeticConstants + 0x0]
fly_006d1976:
        FSTP dword ptr [ESP + 0x8]
fly_006d197a:
        FLD dword ptr [flyArithmeticConstants + 0x0]
fly_006d1980:
        FSTP dword ptr [ESP + 0x4]
fly_006d1984:
        CALL flyShortcutPressed
fly_006d1989:
        MOVZX EAX,AL
fly_006d198c:
        TEST EAX,EAX
fly_006d198e:
        JZ fly_006d1999
fly_006d1990:
        PUSH eax
        MOV eax,dword ptr [flyMovementParameters]
        FLD dword ptr [eax + 0x1c]
        POP eax
fly_006d1996:
        FSTP dword ptr [ESP]
fly_006d1999:
        LEA ECX,[EBP + 0x18]
fly_006d199c:
        CALL flyShortcutPressed
fly_006d19a1:
        MOVZX EAX,AL
fly_006d19a4:
        TEST EAX,EAX
fly_006d19a6:
        JZ fly_006d19cb
fly_006d19a8:
        FLD dword ptr [EBP + 0x60]
fly_006d19ab:
        FLD dword ptr [EBP + 0x64]
fly_006d19ae:
        FLD dword ptr [EBP + 0x68]
fly_006d19b1:
        FLD dword ptr [flyArithmeticConstants + 0x0]
fly_006d19b7:
        FADD ST(3), ST(0)
fly_006d19b9:
        FADD ST(2), ST(0)
fly_006d19bb:
        FADDP ST(1), ST(0)
fly_006d19bd:
        FXCH ST(2)
fly_006d19bf:
        FSTP dword ptr [ESP + 0xc]
fly_006d19c3:
        FSTP dword ptr [ESP + 0x8]
fly_006d19c7:
        FSTP dword ptr [ESP + 0x4]
fly_006d19cb:
        LEA ECX,[EBP + 0x1c]
fly_006d19ce:
        CALL flyShortcutPressed
fly_006d19d3:
        MOVZX EAX,AL
fly_006d19d6:
        TEST EAX,EAX
fly_006d19d8:
        JZ fly_006d19fb
fly_006d19da:
        FLD dword ptr [ESP + 0xc]
fly_006d19de:
        FSUB dword ptr [EBP + 0x60]
fly_006d19e1:
        FSTP dword ptr [ESP + 0xc]
fly_006d19e5:
        FLD dword ptr [ESP + 0x8]
fly_006d19e9:
        FSUB dword ptr [EBP + 0x64]
fly_006d19ec:
        FSTP dword ptr [ESP + 0x8]
fly_006d19f0:
        FLD dword ptr [ESP + 0x4]
fly_006d19f4:
        FSUB dword ptr [EBP + 0x68]
fly_006d19f7:
        FSTP dword ptr [ESP + 0x4]
fly_006d19fb:
        LEA ECX,[EBP + 0x8]
fly_006d19fe:
        CALL flyShortcutPressed
fly_006d1a03:
        MOVZX EAX,AL
fly_006d1a06:
        TEST EAX,EAX
fly_006d1a08:
        JZ fly_006d1a2b
fly_006d1a0a:
        FLD dword ptr [ESP + 0xc]
fly_006d1a0e:
        FSUB dword ptr [EBP + 0x48]
fly_006d1a11:
        FSTP dword ptr [ESP + 0xc]
fly_006d1a15:
        FLD dword ptr [ESP + 0x8]
fly_006d1a19:
        FSUB dword ptr [EBP + 0x4c]
fly_006d1a1c:
        FSTP dword ptr [ESP + 0x8]
fly_006d1a20:
        FLD dword ptr [ESP + 0x4]
fly_006d1a24:
        FSUB dword ptr [EBP + 0x50]
fly_006d1a27:
        FSTP dword ptr [ESP + 0x4]
fly_006d1a2b:
        LEA ECX,[EBP + 0xc]
fly_006d1a2e:
        CALL flyShortcutPressed
fly_006d1a33:
        MOVZX EAX,AL
fly_006d1a36:
        TEST EAX,EAX
fly_006d1a38:
        JZ fly_006d1a5b
fly_006d1a3a:
        FLD dword ptr [ESP + 0xc]
fly_006d1a3e:
        FADD dword ptr [EBP + 0x48]
fly_006d1a41:
        FSTP dword ptr [ESP + 0xc]
fly_006d1a45:
        FLD dword ptr [ESP + 0x8]
fly_006d1a49:
        FADD dword ptr [EBP + 0x4c]
fly_006d1a4c:
        FSTP dword ptr [ESP + 0x8]
fly_006d1a50:
        FLD dword ptr [ESP + 0x4]
fly_006d1a54:
        FADD dword ptr [EBP + 0x50]
fly_006d1a57:
        FSTP dword ptr [ESP + 0x4]
fly_006d1a5b:
        LEA ECX,[EBP + 0x10]
fly_006d1a5e:
        CALL flyShortcutPressed
fly_006d1a63:
        MOVZX EAX,AL
fly_006d1a66:
        TEST EAX,EAX
fly_006d1a68:
        JZ fly_006d1a8b
fly_006d1a6a:
        FLD dword ptr [ESP + 0xc]
fly_006d1a6e:
        FADD dword ptr [EBP + 0x54]
fly_006d1a71:
        FSTP dword ptr [ESP + 0xc]
fly_006d1a75:
        FLD dword ptr [ESP + 0x8]
fly_006d1a79:
        FADD dword ptr [EBP + 0x58]
fly_006d1a7c:
        FSTP dword ptr [ESP + 0x8]
fly_006d1a80:
        FLD dword ptr [ESP + 0x4]
fly_006d1a84:
        FADD dword ptr [EBP + 0x5c]
fly_006d1a87:
        FSTP dword ptr [ESP + 0x4]
fly_006d1a8b:
        LEA ECX,[EBP + 0x14]
fly_006d1a8e:
        CALL flyShortcutPressed
fly_006d1a93:
        MOVZX EAX,AL
fly_006d1a96:
        TEST EAX,EAX
fly_006d1a98:
        JZ fly_006d1abb
fly_006d1a9a:
        FLD dword ptr [ESP + 0xc]
fly_006d1a9e:
        FSUB dword ptr [EBP + 0x54]
fly_006d1aa1:
        FSTP dword ptr [ESP + 0xc]
fly_006d1aa5:
        FLD dword ptr [ESP + 0x8]
fly_006d1aa9:
        FSUB dword ptr [EBP + 0x58]
fly_006d1aac:
        FSTP dword ptr [ESP + 0x8]
fly_006d1ab0:
        FLD dword ptr [ESP + 0x4]
fly_006d1ab4:
        FSUB dword ptr [EBP + 0x5c]
fly_006d1ab7:
        FSTP dword ptr [ESP + 0x4]
fly_006d1abb:
        LEA ECX,[EBP + 0x24]
fly_006d1abe:
        CALL flyShortcutPressed
fly_006d1ac3:
        MOVZX EAX,AL
fly_006d1ac6:
        TEST EAX,EAX
fly_006d1ac8:
        JZ fly_006d1af2
fly_006d1aca:
        FLD dword ptr [flyArithmeticConstants + 0x0]
fly_006d1ad0:
        FLD dword ptr [ESP + 0xc]
fly_006d1ad4:
        FADD st(0), ST(1)
fly_006d1ad6:
        FSTP dword ptr [ESP + 0xc]
fly_006d1ada:
        FLD dword ptr [ESP + 0x8]
fly_006d1ade:
        FADD dword ptr [flyArithmeticConstants + 0x4]
fly_006d1ae4:
        FSTP dword ptr [ESP + 0x8]
fly_006d1ae8:
        FLD dword ptr [ESP + 0x4]
fly_006d1aec:
        FADDP ST(1), ST(0)
fly_006d1aee:
        FSTP dword ptr [ESP + 0x4]
fly_006d1af2:
        LEA ECX,[EBP + 0x28]
fly_006d1af5:
        CALL flyShortcutPressed
fly_006d1afa:
        FLD dword ptr [flyArithmeticConstants + 0x0]
fly_006d1b00:
        MOVZX EAX,AL
fly_006d1b03:
        TEST EAX,EAX
fly_006d1b05:
        JZ fly_006d1b29
fly_006d1b07:
        FLD dword ptr [ESP + 0xc]
fly_006d1b0b:
        FADD st(0), ST(1)
fly_006d1b0d:
        FSTP dword ptr [ESP + 0xc]
fly_006d1b11:
        FLD dword ptr [ESP + 0x8]
fly_006d1b15:
        FADD dword ptr [flyArithmeticConstants + 0x10]
fly_006d1b1b:
        FSTP dword ptr [ESP + 0x8]
fly_006d1b1f:
        FLD dword ptr [ESP + 0x4]
fly_006d1b23:
        FADD st(0), ST(1)
fly_006d1b25:
        FSTP dword ptr [ESP + 0x4]
fly_006d1b29:
        FLD dword ptr [ESP + 0xc]
fly_006d1b2d:
        FCOMP ST(1)
fly_006d1b2f:
        FNSTSW AX
fly_006d1b31:
        SAHF
fly_006d1b32:
        JZ fly_006d1bf8
fly_006d1b38:
        FSTP ST(0)
fly_006d1b3a:
        XOR EAX,EAX
fly_006d1b3c:
        TEST EAX,EAX
fly_006d1b3e:
        JZ fly_006d1b48
fly_006d1b40:
        PUSH eax
        MOV eax,dword ptr [flyMovementParameters]
        FLD dword ptr [eax + 0x24]
        POP eax
fly_006d1b46:
        JMP fly_006d1b4e
fly_006d1b48:
        PUSH eax
        MOV eax,dword ptr [flyMovementParameters]
        FLD dword ptr [eax + 0x20]
        POP eax
fly_006d1b4e:
        FLD dword ptr [EBP + 0x2c]
fly_006d1b51:
        FMUL st(0), ST(1)
fly_006d1b53:
        FLD dword ptr [EBP + 0x30]
fly_006d1b56:
        FMUL st(0), ST(2)
fly_006d1b58:
        FLD dword ptr [EBP + 0x34]
fly_006d1b5b:
        FMUL st(0), ST(3)
fly_006d1b5d:
        FXCH ST(3)
fly_006d1b5f:
        FSUBR dword ptr [flyArithmeticConstants + 0x4]
fly_006d1b65:
        FLD dword ptr [ESP]
fly_006d1b68:
        FMULP ST(1), ST(0)
fly_006d1b6a:
        FLD dword ptr [ESP + 0xc]
fly_006d1b6e:
        FMUL st(0), ST(1)
fly_006d1b70:
        FADDP ST(3), ST(0)
fly_006d1b72:
        FLD dword ptr [ESP + 0x8]
fly_006d1b76:
        FMUL st(0), ST(1)
fly_006d1b78:
        FADDP ST(2), ST(0)
fly_006d1b7a:
        FLD dword ptr [ESP + 0x4]
fly_006d1b7e:
        FMULP ST(1), ST(0)
fly_006d1b80:
        FADDP ST(3), ST(0)
fly_006d1b82:
        FXCH ST(1)
fly_006d1b84:
        FST dword ptr [EBP + 0x2c]
fly_006d1b87:
        FXCH ST(1)
fly_006d1b89:
        FST dword ptr [EBP + 0x30]
fly_006d1b8c:
        FXCH ST(2)
fly_006d1b8e:
        FST dword ptr [EBP + 0x34]
fly_006d1b91:
        FLD dword ptr [EBP + 0x6c]
fly_006d1b94:
        FLD dword ptr [EBP + 0x70]
fly_006d1b97:
        FXCH ST(3)
fly_006d1b99:
        FADDP ST(1), ST(0)
fly_006d1b9b:
        FXCH ST(3)
fly_006d1b9d:
        FADDP ST(2), ST(0)
fly_006d1b9f:
        FLD dword ptr [EBP + 0x74]
fly_006d1ba2:
        FADDP ST(1), ST(0)
fly_006d1ba4:
        FXCH ST(2)
fly_006d1ba6:
        FSTP dword ptr [ESP + 0xac]
fly_006d1bad:
        FSTP dword ptr [ESP + 0xb0]
fly_006d1bb4:
        FSTP dword ptr [ESP + 0xb4]
fly_006d1bbb:
        MOV EDI,dword ptr [ESP + 0xac]
fly_006d1bc2:
        MOV dword ptr [EBP + 0x6c],EDI
fly_006d1bc5:
        MOV EDX,dword ptr [ESP + 0xb0]
fly_006d1bcc:
        MOV dword ptr [EBP + 0x70],EDX
fly_006d1bcf:
        MOV EAX,dword ptr [ESP + 0xb4]
fly_006d1bd6:
        MOV dword ptr [EBP + 0x74],EAX
fly_006d1bd9:
        MOV dword ptr [ESP + 0x40],EDI
fly_006d1bdd:
        MOV dword ptr [ESP + 0x44],EDX
fly_006d1be1:
        MOV dword ptr [ESP + 0x48],EAX
fly_006d1be5:
        PUSH EAX
fly_006d1be6:
        PUSH EDX
fly_006d1be7:
        PUSH EDI
fly_006d1be8:
        CALL flySetEnvironmentPosition
fly_006d1bed:
        ADD ESP,0xc4
fly_006d1bf3:
        POP EBP
fly_006d1bf4:
        POP EDI
fly_006d1bf5:
        RET 0x8
fly_006d1bf8:
        FLD dword ptr [ESP + 0x8]
fly_006d1bfc:
        FCOMP ST(1)
fly_006d1bfe:
        FNSTSW AX
fly_006d1c00:
        SAHF
fly_006d1c01:
        JNZ fly_006d1b38
fly_006d1c07:
        FLD dword ptr [ESP + 0x4]
fly_006d1c0b:
        FCOMP ST(1)
fly_006d1c0d:
        FNSTSW AX
fly_006d1c0f:
        SAHF
fly_006d1c10:
        JNZ fly_006d1b38
fly_006d1c16:
        FSTP ST(0)
fly_006d1c18:
        MOV EAX,0x1
fly_006d1c1d:
        JMP fly_006d1b3c
fly_006d1c22:
        FSTP ST(0)
fly_006d1c24:
        MOV dword ptr [ESP + 0x5c],EDI
fly_006d1c28:
        MOV dword ptr [ESP + 0x6c],EDI
fly_006d1c2c:
        FLD dword ptr [ESP + 0x68]
fly_006d1c30:
        FLD dword ptr [ESP + 0x60]
fly_006d1c34:
        FSTP dword ptr [ESP]
fly_006d1c37:
        FXCH ST(1)
fly_006d1c39:
        FXCH ST(2)
fly_006d1c3b:
        JMP fly_006d1743
fly_006d1c40:
        FSTP ST(0)
fly_006d1c42:
        MOV dword ptr [ESP + 0x7c],EDX
fly_006d1c46:
        LEA ECX,[ESP + 0x84]
fly_006d1c4d:
        MOV dword ptr [ESP + 0x9c],EDX
fly_006d1c54:
        LEA EDX,[ESP + 0x94]
fly_006d1c5b:
        JMP fly_006d16bf
    }
}
__declspec(naked) void flyGetCamera() {
    __asm {
fly_006d1c60:
        MOV EDX,dword ptr [ESP + 0x4]
fly_006d1c64:
        MOV EAX,dword ptr [ECX + 0x48]
fly_006d1c67:
        MOV dword ptr [EDX],EAX
fly_006d1c69:
        MOV EAX,dword ptr [ECX + 0x4c]
fly_006d1c6c:
        MOV dword ptr [EDX + 0x4],EAX
fly_006d1c6f:
        MOV EAX,dword ptr [ECX + 0x50]
fly_006d1c72:
        MOV dword ptr [EDX + 0x8],EAX
fly_006d1c75:
        MOV EAX,dword ptr [ECX + 0x54]
fly_006d1c78:
        MOV dword ptr [EDX + 0xc],EAX
fly_006d1c7b:
        MOV EAX,dword ptr [ECX + 0x58]
fly_006d1c7e:
        MOV dword ptr [EDX + 0x10],EAX
fly_006d1c81:
        MOV EAX,dword ptr [ECX + 0x5c]
fly_006d1c84:
        MOV dword ptr [EDX + 0x14],EAX
fly_006d1c87:
        MOV EAX,dword ptr [ECX + 0x60]
fly_006d1c8a:
        MOV dword ptr [EDX + 0x18],EAX
fly_006d1c8d:
        MOV EAX,dword ptr [ECX + 0x64]
fly_006d1c90:
        MOV dword ptr [EDX + 0x1c],EAX
fly_006d1c93:
        MOV EAX,dword ptr [ECX + 0x68]
fly_006d1c96:
        MOV dword ptr [EDX + 0x20],EAX
fly_006d1c99:
        MOV EAX,dword ptr [ECX + 0x6c]
fly_006d1c9c:
        MOV dword ptr [EDX + 0x24],EAX
fly_006d1c9f:
        MOV EAX,dword ptr [ECX + 0x70]
fly_006d1ca2:
        MOV dword ptr [EDX + 0x28],EAX
fly_006d1ca5:
        MOV EAX,dword ptr [ECX + 0x74]
fly_006d1ca8:
        MOV dword ptr [EDX + 0x2c],EAX
fly_006d1cab:
        MOV EAX,0x1
fly_006d1cb0:
        RET 0x4
    }
}
__declspec(naked) void flySetCamera() {
    __asm {
fly_006d1cb4:
        PUSH EDI
fly_006d1cb5:
        PUSH EBP
fly_006d1cb6:
        PUSH EBX
fly_006d1cb7:
        SUB ESP,0x10
fly_006d1cba:
        MOV EBP,ECX
fly_006d1cbc:
        MOV EBX,dword ptr [ESP + 0x20]
fly_006d1cc0:
        FLD dword ptr [EBX + 0x1c]
fly_006d1cc3:
        FCOM dword ptr [flyArithmeticConstants + 0x14]
fly_006d1cc9:
        FNSTSW AX
fly_006d1ccb:
        SAHF
fly_006d1ccc:
        JNC fly_006d1cd7
fly_006d1cce:
        FSTP ST(0)
fly_006d1cd0:
        MOV EDI,0xffffffff
fly_006d1cd5:
        JMP fly_006d1ceb
fly_006d1cd7:
        FCOMP dword ptr [flyArithmeticConstants + 0x14]
fly_006d1cdd:
        FNSTSW AX
fly_006d1cdf:
        SAHF
fly_006d1ce0:
        JBE fly_006d1ce9
fly_006d1ce2:
        MOV EDI,0x1
fly_006d1ce7:
        JMP fly_006d1ceb
fly_006d1ce9:
        XOR EDI,EDI
fly_006d1ceb:
        PUSH dword ptr [EBX + 0x10]
fly_006d1cee:
        CALL NativeGameAcosFloat
fly_006d1cf3:
        POP ECX
fly_006d1cf4:
        MOV dword ptr [ESP],EDI
fly_006d1cf7:
        FILD dword ptr [ESP]
fly_006d1cfa:
        FMULP ST(1), ST(0)
fly_006d1cfc:
        FSTP dword ptr [EBP + 0x44]
fly_006d1cff:
        FLD dword ptr [EBX + 0x8]
fly_006d1d02:
        FCOM dword ptr [flyArithmeticConstants + 0x14]
fly_006d1d08:
        FNSTSW AX
fly_006d1d0a:
        SAHF
fly_006d1d0b:
        JNC fly_006d1d16
fly_006d1d0d:
        FSTP ST(0)
fly_006d1d0f:
        MOV EDI,0xffffffff
fly_006d1d14:
        JMP fly_006d1d2a
fly_006d1d16:
        FCOMP dword ptr [flyArithmeticConstants + 0x14]
fly_006d1d1c:
        FNSTSW AX
fly_006d1d1e:
        SAHF
fly_006d1d1f:
        JBE fly_006d1d28
fly_006d1d21:
        MOV EDI,0x1
fly_006d1d26:
        JMP fly_006d1d2a
fly_006d1d28:
        XOR EDI,EDI
fly_006d1d2a:
        PUSH dword ptr [EBX]
fly_006d1d2c:
        CALL NativeGameAcosFloat
fly_006d1d31:
        POP ECX
fly_006d1d32:
        MOV dword ptr [ESP + 0x8],EDI
fly_006d1d36:
        FILD dword ptr [ESP + 0x8]
fly_006d1d3a:
        FMULP ST(1), ST(0)
fly_006d1d3c:
        FSTP dword ptr [EBP + 0x40]
fly_006d1d3f:
        MOV EAX,dword ptr [EBX]
fly_006d1d41:
        MOV dword ptr [EBP + 0x48],EAX
fly_006d1d44:
        MOV EDX,dword ptr [EBX + 0x4]
fly_006d1d47:
        MOV dword ptr [EBP + 0x4c],EDX
fly_006d1d4a:
        MOV EDI,dword ptr [EBX + 0x8]
fly_006d1d4d:
        MOV dword ptr [EBP + 0x50],EDI
fly_006d1d50:
        MOV EAX,dword ptr [EBX + 0xc]
fly_006d1d53:
        MOV dword ptr [EBP + 0x54],EAX
fly_006d1d56:
        MOV EAX,dword ptr [EBX + 0x10]
fly_006d1d59:
        MOV dword ptr [EBP + 0x58],EAX
fly_006d1d5c:
        MOV EAX,dword ptr [EBX + 0x14]
fly_006d1d5f:
        MOV dword ptr [EBP + 0x5c],EAX
fly_006d1d62:
        MOV EAX,dword ptr [EBX + 0x18]
fly_006d1d65:
        MOV dword ptr [EBP + 0x60],EAX
fly_006d1d68:
        MOV EAX,dword ptr [EBX + 0x1c]
fly_006d1d6b:
        MOV dword ptr [EBP + 0x64],EAX
fly_006d1d6e:
        MOV EAX,dword ptr [EBX + 0x20]
fly_006d1d71:
        MOV dword ptr [EBP + 0x68],EAX
fly_006d1d74:
        MOV EAX,dword ptr [EBX + 0x24]
fly_006d1d77:
        MOV dword ptr [EBP + 0x6c],EAX
fly_006d1d7a:
        MOV EAX,dword ptr [EBX + 0x28]
fly_006d1d7d:
        MOV dword ptr [EBP + 0x70],EAX
fly_006d1d80:
        MOV EBX,dword ptr [EBX + 0x2c]
fly_006d1d83:
        MOV dword ptr [EBP + 0x74],EBX
fly_006d1d86:
        ADD ESP,0x10
fly_006d1d89:
        POP EBX
fly_006d1d8a:
        POP EBP
fly_006d1d8b:
        POP EDI
fly_006d1d8c:
        RET 0x4
    }
}
