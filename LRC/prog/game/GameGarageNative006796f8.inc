// Complete 006796f8, source: recovery/native/output/garage_projection_inverse/function_006796f8.asm.txt.
// Relocated by recovery/native/garage_rasterizer_source.py; no calls into the EXE.
    native_006796f8:
        PUSH EDI
    native_006796f9:
        PUSH ESI
    native_006796fa:
        PUSH EBP
    native_006796fb:
        PUSH EBX
    native_006796fc:
        SUB ESP,0x40
    native_006796ff:
        MOV dword ptr [ESP + 0x34],EDX
    native_00679703:
        MOV ESI,ECX
    native_00679705:
        MOV EAX,dword ptr [ESI]
    native_00679707:
        MOV dword ptr [ESP + 0x24],EAX
    native_0067970b:
        MOV EAX,dword ptr [ESI + 0x4]
    native_0067970e:
        MOV EBP,dword ptr [ESI + 0x18]
    native_00679711:
        MOV dword ptr [ESP + 0x38],EAX
    native_00679715:
        MOV EAX,dword ptr [ESI + 0x8]
    native_00679718:
        MOV EDI,dword ptr [ESI + 0x1c]
    native_0067971b:
        MOV dword ptr [ESP + 0x8],EAX
    native_0067971f:
        MOV EAX,dword ptr [ESI + 0xc]
    native_00679722:
        MOV EDX,dword ptr [ESI + 0x28]
    native_00679725:
        MOV dword ptr [ESP + 0xc],EAX
    native_00679729:
        MOV EAX,dword ptr [ESI + 0x10]
    native_0067972c:
        MOV ECX,dword ptr [ESI + 0x2c]
    native_0067972f:
        MOV dword ptr [ESP + 0x28],EAX
    native_00679733:
        MOV EAX,dword ptr [ESI + 0x14]
    native_00679736:
        MOV EBX,dword ptr [ESI + 0x38]
    native_00679739:
        MOV dword ptr [ESP + 0x18],EAX
    native_0067973d:
        MOV EAX,dword ptr [ESI + 0x20]
    native_00679740:
        MOV dword ptr [ESP + 0x1c],EBP
    native_00679744:
        MOV dword ptr [ESP + 0x10],EDI
    native_00679748:
        MOV dword ptr [ESP + 0x3c],EAX
    native_0067974c:
        MOV EAX,dword ptr [ESI + 0x24]
    native_0067974f:
        MOV dword ptr [ESP + 0x4],EAX
    native_00679753:
        MOV EAX,dword ptr [ESI + 0x30]
    native_00679756:
        MOV dword ptr [ESP + 0x20],EDX
    native_0067975a:
        MOV dword ptr [ESP + 0x14],ECX
    native_0067975e:
        MOV dword ptr [ESP + 0x2c],EAX
    native_00679762:
        MOV EAX,dword ptr [ESI + 0x34]
    native_00679765:
        MOV ESI,dword ptr [ESI + 0x3c]
    native_00679768:
        MOV dword ptr [ESP + 0x30],EAX
    native_0067976c:
        MOV dword ptr [ESP],ESI
    native_0067976f:
        PUSH ESI
    native_00679770:
        PUSH ECX
    native_00679771:
        PUSH EDI
    native_00679772:
        PUSH EBX
    native_00679773:
        PUSH EDX
    native_00679774:
        PUSH EBP
    native_00679775:
        PUSH EAX
    native_00679776:
        MOV EAX,dword ptr [ESP + 0x20]
    native_0067977a:
        PUSH EAX
    native_0067977b:
        MOV EAX,dword ptr [ESP + 0x38]
    native_0067977f:
        PUSH EAX
    native_00679780:
        MOV EBP,dword ptr [ESP + 0x60]
    native_00679784:
        MOV ESI,dword ptr [ESP + 0x5c]
    native_00679788:
        MOV EDI,dword ptr [ESP + 0x58]
    native_0067978c:
        CALL lrcGarageDeterminant3
    native_00679791:
        MOV EAX,dword ptr [ESP]
    native_00679794:
        FSTP dword ptr [EDI]
    native_00679796:
        PUSH EAX
    native_00679797:
        MOV EDX,dword ptr [ESP + 0x18]
    native_0067979b:
        PUSH EDX
    native_0067979c:
        MOV ECX,dword ptr [ESP + 0x18]
    native_006797a0:
        PUSH ECX
    native_006797a1:
        PUSH EBX
    native_006797a2:
        MOV EAX,dword ptr [ESP + 0x30]
    native_006797a6:
        PUSH EAX
    native_006797a7:
        MOV EAX,dword ptr [ESP + 0x30]
    native_006797ab:
        PUSH EAX
    native_006797ac:
        MOV EAX,dword ptr [ESP + 0x44]
    native_006797b0:
        PUSH EAX
    native_006797b1:
        PUSH EBP
    native_006797b2:
        MOV EAX,dword ptr [ESP + 0x48]
    native_006797b6:
        PUSH EAX
    native_006797b7:
        CALL lrcGarageDeterminant3
    native_006797bc:
        FCHS
    native_006797be:
        MOV EAX,dword ptr [ESP]
    native_006797c1:
        FSTP dword ptr [EDI + 0x10]
    native_006797c4:
        PUSH EAX
    native_006797c5:
        MOV EDX,dword ptr [ESP + 0x18]
    native_006797c9:
        PUSH EDX
    native_006797ca:
        MOV ECX,dword ptr [ESP + 0x18]
    native_006797ce:
        PUSH ECX
    native_006797cf:
        MOV EAX,dword ptr [ESP + 0x3c]
    native_006797d3:
        PUSH EAX
    native_006797d4:
        MOV EAX,dword ptr [ESP + 0x14]
    native_006797d8:
        PUSH EAX
    native_006797d9:
        MOV EAX,dword ptr [ESP + 0x2c]
    native_006797dd:
        PUSH EAX
    native_006797de:
        MOV EAX,dword ptr [ESP + 0x44]
    native_006797e2:
        PUSH EAX
    native_006797e3:
        PUSH EBP
    native_006797e4:
        MOV EAX,dword ptr [ESP + 0x48]
    native_006797e8:
        PUSH EAX
    native_006797e9:
        CALL lrcGarageDeterminant3
    native_006797ee:
        FSTP dword ptr [EDI + 0x20]
    native_006797f1:
        PUSH EBX
    native_006797f2:
        MOV EAX,dword ptr [ESP + 0x24]
    native_006797f6:
        PUSH EAX
    native_006797f7:
        MOV EDX,dword ptr [ESP + 0x24]
    native_006797fb:
        PUSH EDX
    native_006797fc:
        MOV ECX,dword ptr [ESP + 0x3c]
    native_00679800:
        PUSH ECX
    native_00679801:
        MOV EAX,dword ptr [ESP + 0x14]
    native_00679805:
        PUSH EAX
    native_00679806:
        MOV EAX,dword ptr [ESP + 0x2c]
    native_0067980a:
        PUSH EAX
    native_0067980b:
        MOV EAX,dword ptr [ESP + 0x44]
    native_0067980f:
        PUSH EAX
    native_00679810:
        PUSH EBP
    native_00679811:
        MOV EAX,dword ptr [ESP + 0x48]
    native_00679815:
        PUSH EAX
    native_00679816:
        CALL lrcGarageDeterminant3
    native_0067981b:
        FCHS
    native_0067981d:
        MOV EAX,dword ptr [ESP]
    native_00679820:
        FSTP dword ptr [EDI + 0x30]
    native_00679823:
        PUSH EAX
    native_00679824:
        MOV EDX,dword ptr [ESP + 0x18]
    native_00679828:
        PUSH EDX
    native_00679829:
        MOV ECX,dword ptr [ESP + 0x14]
    native_0067982d:
        PUSH ECX
    native_0067982e:
        PUSH EBX
    native_0067982f:
        MOV EAX,dword ptr [ESP + 0x30]
    native_00679833:
        PUSH EAX
    native_00679834:
        MOV EAX,dword ptr [ESP + 0x1c]
    native_00679838:
        PUSH EAX
    native_00679839:
        MOV EAX,dword ptr [ESP + 0x48]
    native_0067983d:
        PUSH EAX
    native_0067983e:
        MOV EAX,dword ptr [ESP + 0x20]
    native_00679842:
        PUSH EAX
    native_00679843:
        PUSH ESI
    native_00679844:
        CALL lrcGarageDeterminant3
    native_00679849:
        FCHS
    native_0067984b:
        MOV EAX,dword ptr [ESP]
    native_0067984e:
        FSTP dword ptr [EDI + 0x4]
    native_00679851:
        PUSH EAX
    native_00679852:
        MOV EDX,dword ptr [ESP + 0x18]
    native_00679856:
        PUSH EDX
    native_00679857:
        MOV ECX,dword ptr [ESP + 0x14]
    native_0067985b:
        PUSH ECX
    native_0067985c:
        PUSH EBX
    native_0067985d:
        MOV EAX,dword ptr [ESP + 0x30]
    native_00679861:
        PUSH EAX
    native_00679862:
        MOV EAX,dword ptr [ESP + 0x1c]
    native_00679866:
        PUSH EAX
    native_00679867:
        MOV EAX,dword ptr [ESP + 0x44]
    native_0067986b:
        PUSH EAX
    native_0067986c:
        PUSH EBP
    native_0067986d:
        MOV EAX,dword ptr [ESP + 0x44]
    native_00679871:
        PUSH EAX
    native_00679872:
        CALL lrcGarageDeterminant3
    native_00679877:
        MOV EAX,dword ptr [ESP]
    native_0067987a:
        FSTP dword ptr [EDI + 0x14]
    native_0067987d:
        PUSH EAX
    native_0067987e:
        MOV EDX,dword ptr [ESP + 0x18]
    native_00679882:
        PUSH EDX
    native_00679883:
        MOV ECX,dword ptr [ESP + 0x14]
    native_00679887:
        PUSH ECX
    native_00679888:
        MOV EAX,dword ptr [ESP + 0x3c]
    native_0067988c:
        PUSH EAX
    native_0067988d:
        MOV EAX,dword ptr [ESP + 0x14]
    native_00679891:
        PUSH EAX
    native_00679892:
        PUSH ESI
    native_00679893:
        MOV EAX,dword ptr [ESP + 0x44]
    native_00679897:
        PUSH EAX
    native_00679898:
        PUSH EBP
    native_00679899:
        MOV EAX,dword ptr [ESP + 0x44]
    native_0067989d:
        PUSH EAX
    native_0067989e:
        CALL lrcGarageDeterminant3
    native_006798a3:
        FCHS
    native_006798a5:
        FSTP dword ptr [EDI + 0x24]
    native_006798a8:
        PUSH EBX
    native_006798a9:
        MOV EAX,dword ptr [ESP + 0x24]
    native_006798ad:
        PUSH EAX
    native_006798ae:
        MOV EDX,dword ptr [ESP + 0x10]
    native_006798b2:
        PUSH EDX
    native_006798b3:
        MOV ECX,dword ptr [ESP + 0x3c]
    native_006798b7:
        PUSH ECX
    native_006798b8:
        MOV EAX,dword ptr [ESP + 0x14]
    native_006798bc:
        PUSH EAX
    native_006798bd:
        PUSH ESI
    native_006798be:
        MOV EAX,dword ptr [ESP + 0x44]
    native_006798c2:
        PUSH EAX
    native_006798c3:
        PUSH EBP
    native_006798c4:
        MOV EAX,dword ptr [ESP + 0x44]
    native_006798c8:
        PUSH EAX
    native_006798c9:
        CALL lrcGarageDeterminant3
    native_006798ce:
        MOV EAX,dword ptr [ESP]
    native_006798d1:
        FSTP dword ptr [EDI + 0x34]
    native_006798d4:
        PUSH EAX
    native_006798d5:
        MOV EDX,dword ptr [ESP + 0x14]
    native_006798d9:
        PUSH EDX
    native_006798da:
        MOV ECX,dword ptr [ESP + 0x14]
    native_006798de:
        PUSH ECX
    native_006798df:
        PUSH EBX
    native_006798e0:
        MOV EAX,dword ptr [ESP + 0x2c]
    native_006798e4:
        PUSH EAX
    native_006798e5:
        MOV EAX,dword ptr [ESP + 0x1c]
    native_006798e9:
        PUSH EAX
    native_006798ea:
        MOV EAX,dword ptr [ESP + 0x48]
    native_006798ee:
        PUSH EAX
    native_006798ef:
        MOV EAX,dword ptr [ESP + 0x34]
    native_006798f3:
        PUSH EAX
    native_006798f4:
        PUSH ESI
    native_006798f5:
        CALL lrcGarageDeterminant3
    native_006798fa:
        MOV EAX,dword ptr [ESP]
    native_006798fd:
        FSTP dword ptr [EDI + 0x8]
    native_00679900:
        PUSH EAX
    native_00679901:
        MOV EDX,dword ptr [ESP + 0x14]
    native_00679905:
        PUSH EDX
    native_00679906:
        MOV ECX,dword ptr [ESP + 0x14]
    native_0067990a:
        PUSH ECX
    native_0067990b:
        PUSH EBX
    native_0067990c:
        MOV EAX,dword ptr [ESP + 0x2c]
    native_00679910:
        PUSH EAX
    native_00679911:
        MOV EAX,dword ptr [ESP + 0x1c]
    native_00679915:
        PUSH EAX
    native_00679916:
        MOV EAX,dword ptr [ESP + 0x44]
    native_0067991a:
        PUSH EAX
    native_0067991b:
        MOV EAX,dword ptr [ESP + 0x44]
    native_0067991f:
        PUSH EAX
    native_00679920:
        MOV EAX,dword ptr [ESP + 0x44]
    native_00679924:
        PUSH EAX
    native_00679925:
        CALL lrcGarageDeterminant3
    native_0067992a:
        FCHS
    native_0067992c:
        MOV EAX,dword ptr [ESP]
    native_0067992f:
        FSTP dword ptr [EDI + 0x18]
    native_00679932:
        PUSH EAX
    native_00679933:
        MOV EDX,dword ptr [ESP + 0x14]
    native_00679937:
        PUSH EDX
    native_00679938:
        MOV ECX,dword ptr [ESP + 0x14]
    native_0067993c:
        PUSH ECX
    native_0067993d:
        MOV EAX,dword ptr [ESP + 0x3c]
    native_00679941:
        PUSH EAX
    native_00679942:
        MOV EAX,dword ptr [ESP + 0x28]
    native_00679946:
        PUSH EAX
    native_00679947:
        PUSH ESI
    native_00679948:
        MOV EAX,dword ptr [ESP + 0x44]
    native_0067994c:
        PUSH EAX
    native_0067994d:
        MOV EAX,dword ptr [ESP + 0x44]
    native_00679951:
        PUSH EAX
    native_00679952:
        MOV EAX,dword ptr [ESP + 0x44]
    native_00679956:
        PUSH EAX
    native_00679957:
        CALL lrcGarageDeterminant3
    native_0067995c:
        FSTP dword ptr [EDI + 0x28]
    native_0067995f:
        PUSH EBX
    native_00679960:
        MOV EAX,dword ptr [ESP + 0x20]
    native_00679964:
        PUSH EAX
    native_00679965:
        MOV EDX,dword ptr [ESP + 0x10]
    native_00679969:
        PUSH EDX
    native_0067996a:
        MOV ECX,dword ptr [ESP + 0x3c]
    native_0067996e:
        PUSH ECX
    native_0067996f:
        MOV EBX,dword ptr [ESP + 0x28]
    native_00679973:
        PUSH EBX
    native_00679974:
        PUSH ESI
    native_00679975:
        MOV EAX,dword ptr [ESP + 0x44]
    native_00679979:
        PUSH EAX
    native_0067997a:
        MOV EAX,dword ptr [ESP + 0x44]
    native_0067997e:
        PUSH EAX
    native_0067997f:
        MOV EAX,dword ptr [ESP + 0x44]
    native_00679983:
        PUSH EAX
    native_00679984:
        CALL lrcGarageDeterminant3
    native_00679989:
        FCHS
    native_0067998b:
        MOV EAX,dword ptr [ESP + 0x14]
    native_0067998f:
        FSTP dword ptr [EDI + 0x38]
    native_00679992:
        PUSH EAX
    native_00679993:
        MOV EDX,dword ptr [ESP + 0x14]
    native_00679997:
        PUSH EDX
    native_00679998:
        MOV ECX,dword ptr [ESP + 0x14]
    native_0067999c:
        PUSH ECX
    native_0067999d:
        MOV EBX,dword ptr [ESP + 0x2c]
    native_006799a1:
        PUSH EBX
    native_006799a2:
        MOV EAX,dword ptr [ESP + 0x2c]
    native_006799a6:
        PUSH EAX
    native_006799a7:
        MOV EAX,dword ptr [ESP + 0x1c]
    native_006799ab:
        PUSH EAX
    native_006799ac:
        MOV EAX,dword ptr [ESP + 0x1c]
    native_006799b0:
        PUSH EAX
    native_006799b1:
        MOV EAX,dword ptr [ESP + 0x34]
    native_006799b5:
        PUSH EAX
    native_006799b6:
        PUSH ESI
    native_006799b7:
        CALL lrcGarageDeterminant3
    native_006799bc:
        FCHS
    native_006799be:
        MOV EAX,dword ptr [ESP + 0x14]
    native_006799c2:
        FSTP dword ptr [EDI + 0xc]
    native_006799c5:
        PUSH EAX
    native_006799c6:
        MOV EDX,dword ptr [ESP + 0x14]
    native_006799ca:
        PUSH EDX
    native_006799cb:
        MOV ECX,dword ptr [ESP + 0x14]
    native_006799cf:
        PUSH ECX
    native_006799d0:
        PUSH EBX
    native_006799d1:
        MOV EAX,dword ptr [ESP + 0x2c]
    native_006799d5:
        PUSH EAX
    native_006799d6:
        MOV EAX,dword ptr [ESP + 0x1c]
    native_006799da:
        PUSH EAX
    native_006799db:
        PUSH EBP
    native_006799dc:
        MOV EAX,dword ptr [ESP + 0x44]
    native_006799e0:
        PUSH EAX
    native_006799e1:
        MOV EAX,dword ptr [ESP + 0x44]
    native_006799e5:
        PUSH EAX
    native_006799e6:
        CALL lrcGarageDeterminant3
    native_006799eb:
        MOV EAX,dword ptr [ESP + 0x14]
    native_006799ef:
        FSTP dword ptr [EDI + 0x1c]
    native_006799f2:
        PUSH EAX
    native_006799f3:
        MOV EDX,dword ptr [ESP + 0x14]
    native_006799f7:
        PUSH EDX
    native_006799f8:
        MOV ECX,dword ptr [ESP + 0x14]
    native_006799fc:
        PUSH ECX
    native_006799fd:
        MOV EBX,dword ptr [ESP + 0x10]
    native_00679a01:
        PUSH EBX
    native_00679a02:
        MOV EAX,dword ptr [ESP + 0x28]
    native_00679a06:
        PUSH EAX
    native_00679a07:
        PUSH ESI
    native_00679a08:
        PUSH EBP
    native_00679a09:
        MOV EAX,dword ptr [ESP + 0x44]
    native_00679a0d:
        PUSH EAX
    native_00679a0e:
        MOV EAX,dword ptr [ESP + 0x44]
    native_00679a12:
        PUSH EAX
    native_00679a13:
        CALL lrcGarageDeterminant3
    native_00679a18:
        FCHS
    native_00679a1a:
        MOV EAX,dword ptr [ESP + 0x20]
    native_00679a1e:
        FSTP dword ptr [EDI + 0x2c]
    native_00679a21:
        PUSH EAX
    native_00679a22:
        MOV EDX,dword ptr [ESP + 0x20]
    native_00679a26:
        PUSH EDX
    native_00679a27:
        MOV ECX,dword ptr [ESP + 0x10]
    native_00679a2b:
        PUSH ECX
    native_00679a2c:
        PUSH EBX
    native_00679a2d:
        MOV EAX,dword ptr [ESP + 0x28]
    native_00679a31:
        PUSH EAX
    native_00679a32:
        PUSH ESI
    native_00679a33:
        PUSH EBP
    native_00679a34:
        MOV EBP,dword ptr [ESP + 0x44]
    native_00679a38:
        PUSH EBP
    native_00679a39:
        MOV ESI,dword ptr [ESP + 0x44]
    native_00679a3d:
        PUSH ESI
    native_00679a3e:
        CALL lrcGarageDeterminant3
    native_00679a43:
        FSTP dword ptr [EDI + 0x3c]
    native_00679a46:
        ADD ESP,0x40
    native_00679a49:
        POP EBX
    native_00679a4a:
        POP EBP
    native_00679a4b:
        POP ESI
    native_00679a4c:
        POP EDI
    native_00679a4d:
        RET
