// Generated from preserved 005066D4 with source-owned runtime bindings.
// See prepare-native-pose.py for donor, instruction and x87 verification.
        PUSH EDI
        PUSH ESI
        PUSH EBP
        PUSH EBX
        SUB ESP,0x4c0
        MOV EDX,ECX
        FLD dword ptr [ESP + 0x4d4]
        MOV EAX,0xffffffff
        XOR EBP,EBP
        MOV dword ptr [ESP + 0x418],EAX
        MOV dword ptr [ESP + 0x3f8],EAX
        MOV EAX,dword ptr [replayPoseVehicleCount]
        MOV EAX,[EAX]
        TEST EAX,EAX
        JLE pose_00507072
        MOV dword ptr [ESP + 0x8],EDX
        FSTP ST(0)
    pose_0050670f:
        MOV EBX,dword ptr [replayPoseVehicles]
        MOV EBX,dword ptr [EBX]
        MOV EBX,dword ptr [EBX + EBP*0x4]
        MOV EAX,dword ptr [EBX]
        PUSH 0x10000001
        MOV ECX,EBX
        CALL dword ptr [EAX + 0x78]
        MOVZX EAX,AL
        TEST EAX,EAX
        JZ pose_0050674e
        MOV ECX,dword ptr [EBX + 0x11c]
        TEST ECX,ECX
        JZ pose_0050674e
        MOV EAX,dword ptr [ECX]
        PUSH 0x70637274
        CALL dword ptr [EAX + 0xc]
        MOVZX EAX,AL
        TEST EAX,EAX
        MOV EAX,0x0
        SETZ AL
        JMP pose_00506750
    pose_0050674e:
        XOR EAX,EAX
    pose_00506750:
        TEST EAX,EAX
        JZ pose_00507059
        MOV EDI,dword ptr [EBX + 0x22c]
        MOV ECX,dword ptr [replayPoseStorage]
        MOV ECX,dword ptr [ECX]
        XOR ESI,ESI
        MOV EDX,dword ptr [ECX + 0x48]
        TEST EDX,EDX
        JLE pose_0050677e
        MOV EAX,dword ptr [ECX + 0x4c]
    pose_00506770:
        CMP EBX,dword ptr [EAX + ESI*0x8]
        JZ pose_005091dc
    pose_00506779:
        INC ESI
        CMP ESI,EDX
        JL pose_00506770
    pose_0050677e:
        MOV ESI,0xffffffff
    pose_00506783:
        PUSH ESI
        MOV EAX,dword ptr [ESP + 0xc]
        PUSH dword ptr [EAX + 0x28]
        CALL replayPoseSamplePresent
        MOV EDI,EAX
        MOV EDX,EDI
        AND EDX,0xff
        TEST EDX,EDX
        JNZ pose_005067c6
        MOV ECX,dword ptr [replayPoseStorage]
        MOV ECX,dword ptr [ECX]
        MOV EDX,dword ptr [ECX]
        MOV EAX,dword ptr [ESP + 0x8]
        MOV EAX,dword ptr [EAX + 0x28]
        DEC EDX
        CMP EAX,EDX
        JGE pose_005067c6
        INC EAX
        PUSH ESI
        PUSH EAX
        CALL replayPoseSamplePresent
        MOVZX EAX,AL
        TEST EAX,EAX
        JZ pose_005067c6
        MOV EDI,0x1
    pose_005067c6:
        AND EDI,0xff
        TEST EDI,EDI
        JZ pose_00507059
        TEST EBX,EBX
        JZ pose_00507059
        MOV ECX,dword ptr [EBX + 0x234]
        MOV EAX,dword ptr [ECX]
        CALL dword ptr [EAX + 0x4]
        MOV EAX,0x7f7fffff
        MOV EDX,0xff7fffff
        MOV dword ptr [ESP + 0x1d0],EAX
        MOV dword ptr [ESP + 0x1d4],EAX
        MOV dword ptr [ESP + 0x1d8],EAX
        MOV dword ptr [ESP + 0x3fc],0x7f7fffff
        MOV dword ptr [ESP + 0x400],0x7f7fffff
        MOV dword ptr [ESP + 0x404],0x7f7fffff
        MOV dword ptr [ESP + 0x1c4],EDX
        MOV dword ptr [ESP + 0x1c8],EDX
        MOV dword ptr [ESP + 0x1cc],EDX
        MOV dword ptr [ESP + 0x408],0xff7fffff
        MOV dword ptr [ESP + 0x40c],0xff7fffff
        MOV dword ptr [ESP + 0x410],0xff7fffff
        MOV EDX,dword ptr [replayPoseFrame]
        MOV EDX,dword ptr [EDX]
        TEST EDX,EDX
        JZ pose_00506872
        MOV EAX,dword ptr [replayPosePaused]
        MOVZX EAX,byte ptr [EAX]
        TEST EAX,EAX
        JZ pose_005068aa
    pose_00506872:
        FLD dword ptr [replayPoseConstant008fc178]
        XOR EAX,EAX
        FLD dword ptr [replayPoseConstant008fc178]
        MOV dword ptr [ESP + 0x278],EAX
        FLD dword ptr [replayPoseConstant008fc178]
        MOV dword ptr [ESP + 0x27c],EAX
        FLD dword ptr [replayPoseConstant008fc178]
        MOV dword ptr [ESP + 0x280],EAX
        FXCH ST(1)
        FXCH ST(3)
        JMP pose_00506941
    pose_005068aa:
        PUSH dword ptr [EBX + 0x22c]
        MOV ECX,dword ptr [replayPoseStorage]
        MOV ECX,dword ptr [ECX]
        PUSH EBX
        PUSH EDX
        CALL physicalRuntimeDependency00509860
        FLD dword ptr [EAX + 0x20]
        MOV ECX,dword ptr [replayPoseStorage]
        MOV ECX,dword ptr [ECX]
        FSTP dword ptr [ESP + 0x38]
        FLD dword ptr [EAX + 0x24]
        FSTP dword ptr [ESP + 0x30]
        FLD dword ptr [EAX + 0x28]
        FSTP dword ptr [ESP + 0x34]
        MOV EAX,dword ptr [replayPoseFrame]
        MOV EAX,[EAX]
        DEC EAX
        PUSH dword ptr [EBX + 0x22c]
        PUSH EBX
        PUSH EAX
        CALL physicalRuntimeDependency00509860
        FLD dword ptr [EAX + 0x20]
        FLD dword ptr [EAX + 0x24]
        FLD dword ptr [EAX + 0x28]
        PUSH EAX
        MOV EAX,dword ptr [replayPoseBlend]
        FLD dword ptr [EAX]
        POP EAX
        FLD dword ptr [replayPoseConstant008fc174]
        FSUB ST(0), ST(1)
        FMUL ST(4), ST(0)
        FMUL ST(3), ST(0)
        FMULP ST(2), ST(0)
        FLD dword ptr [ESP + 0x38]
        FMUL ST(0), ST(1)
        FADDP ST(4), ST(0)
        FLD dword ptr [ESP + 0x30]
        FMUL ST(0), ST(1)
        FADDP ST(3), ST(0)
        FLD dword ptr [ESP + 0x34]
        FMULP ST(1), ST(0)
        FADDP ST(1), ST(0)
        FXCH ST(2)
        FST dword ptr [ESP + 0x278]
        FXCH ST(1)
        FST dword ptr [ESP + 0x27c]
        FXCH ST(2)
        FST dword ptr [ESP + 0x280]
        FLD dword ptr [replayPoseConstant008fc178]
    pose_00506941:
        FLD dword ptr [ESP + 0x4d4]
        FMUL ST(3), ST(0)
        FMUL ST(4), ST(0)
        FMUL ST(2), ST(0)
        FMUL ST(1), ST(0)
        FMUL ST(1), ST(0)
        FLD dword ptr [replayPoseConstant008fc17c]
        FMUL ST(0), ST(1)
        FMULP ST(1), ST(0)
        FLD dword ptr [replayPoseConstant008fc180]
        FLD ST(0)
        FDIVR ST(0), ST(3)
        FXCH ST(1)
        FDIV ST(2), ST(0)
        FDIVP ST(3), ST(0)
        FADDP ST(4), ST(0)
        FADDP ST(4), ST(0)
        FADDP ST(1), ST(0)
        XOR EDI,EDI
        CMP dword ptr [EBX + 0x1f0],0x0
        JLE pose_005091eb
        LEA EAX,[EDI + EDI*0x1]
        ADD EAX,EAX
        SUB EAX,EDI
        LEA ESI,[EDI + EAX*0x4]
        LEA ESI,[EDI + ESI*0x4]
        ADD ESI,ESI
        ADD ESI,ESI
        ADD ESI,ESI
        MOV dword ptr [ESP + 0x2c],EBX
        MOV dword ptr [ESP + 0x48],EBP
        FSTP dword ptr [ESP + 0x3c]
        FXCH ST(1)
        FSTP dword ptr [ESP + 0x40]
        FSTP dword ptr [ESP + 0x44]
    pose_005069aa:
        MOV ECX,dword ptr [ESP + 0x2c]
        MOV EBP,dword ptr [ECX + 0x1f4]
        LEA EBX,[ESI + EBP*0x1]
        LEA EAX,[ESP + 0x448]
        MOV EDX,EDI
        PUSH EAX
        CALL ReplayPhysicalVehicleTransform
        FLD dword ptr [ESP + 0x46c]
        FLD dword ptr [ESP + 0x470]
        FLD dword ptr [ESP + 0x474]
        FXCH ST(2)
        FADD dword ptr [ESP + 0x44]
        FXCH ST(1)
        FADD dword ptr [ESP + 0x40]
        FXCH ST(2)
        FADD dword ptr [ESP + 0x3c]
        FXCH ST(1)
        FSTP dword ptr [ESP + 0x434]
        FXCH ST(1)
        FSTP dword ptr [ESP + 0x438]
        FSTP dword ptr [ESP + 0x43c]
        MOV EAX,dword ptr [ESP + 0x434]
        MOV dword ptr [ESP + 0x46c],EAX
        MOV EAX,dword ptr [ESP + 0x438]
        MOV dword ptr [ESP + 0x470],EAX
        MOV EAX,dword ptr [ESP + 0x43c]
        MOV dword ptr [ESP + 0x474],EAX
        MOV EAX,dword ptr [ESP + 0x448]
        MOV dword ptr [ESI + EBP*0x1 + 0x40],EAX
        MOV EAX,dword ptr [ESP + 0x44c]
        MOV dword ptr [ESI + EBP*0x1 + 0x44],EAX
        MOV EAX,dword ptr [ESP + 0x450]
        MOV dword ptr [ESI + EBP*0x1 + 0x48],EAX
        MOV EAX,dword ptr [ESP + 0x454]
        MOV dword ptr [ESI + EBP*0x1 + 0x4c],EAX
        MOV EAX,dword ptr [ESP + 0x458]
        MOV dword ptr [ESI + EBP*0x1 + 0x50],EAX
        MOV EAX,dword ptr [ESP + 0x45c]
        MOV dword ptr [ESI + EBP*0x1 + 0x54],EAX
        MOV EAX,dword ptr [ESP + 0x460]
        MOV dword ptr [ESI + EBP*0x1 + 0x58],EAX
        MOV EAX,dword ptr [ESP + 0x464]
        MOV dword ptr [ESI + EBP*0x1 + 0x5c],EAX
        MOV EAX,dword ptr [ESP + 0x468]
        MOV dword ptr [ESI + EBP*0x1 + 0x60],EAX
        MOV EAX,dword ptr [ESP + 0x46c]
        MOV dword ptr [ESI + EBP*0x1 + 0x64],EAX
        MOV EAX,dword ptr [ESP + 0x470]
        MOV dword ptr [ESI + EBP*0x1 + 0x68],EAX
        MOV EAX,dword ptr [ESP + 0x474]
        MOV dword ptr [ESI + EBP*0x1 + 0x6c],EAX
        MOV EAX,0x7f7fffff
        MOV dword ptr [ESP + 0x428],EAX
        MOV dword ptr [ESP + 0x42c],EAX
        MOV dword ptr [ESP + 0x430],EAX
        MOV EAX,0xff7fffff
        MOV dword ptr [ESP + 0x478],0x7f7fffff
        MOV dword ptr [ESP + 0x47c],0x7f7fffff
        MOV dword ptr [ESP + 0x480],0x7f7fffff
        MOV dword ptr [ESP + 0x41c],EAX
        MOV dword ptr [ESP + 0x420],EAX
        MOV dword ptr [ESP + 0x424],EAX
        MOV dword ptr [ESP + 0x484],0xff7fffff
        MOV dword ptr [ESP + 0x488],0xff7fffff
        MOV dword ptr [ESP + 0x48c],0xff7fffff
        FLD dword ptr [ESI + EBP*0x1 + 0xe8]
        FCOMP dword ptr [ESI + EBP*0x1 + 0xf4]
        FNSTSW AX
        SAHF
        JA pose_00506b63
        FLD dword ptr [ESI + EBP*0x1 + 0xec]
        FCOMP dword ptr [ESI + EBP*0x1 + 0xf8]
        FNSTSW AX
        SAHF
        JA pose_00506b63
        FLD dword ptr [ESI + EBP*0x1 + 0xf0]
        FCOMP dword ptr [ESI + EBP*0x1 + 0xfc]
        FNSTSW AX
        SAHF
        JBE pose_00506b6a
    pose_00506b63:
        MOV EAX,0x1
        JMP pose_00506b6c
    pose_00506b6a:
        XOR EAX,EAX
    pose_00506b6c:
        TEST EAX,EAX
        JZ pose_00506b83
        FLD dword ptr [ESP + 0x478]
        FLD dword ptr [ESP + 0x484]
        JMP pose_00506eed
    pose_00506b83:
        XOR EAX,EAX
        MOV dword ptr [ESP + 0x18],EBP
        MOV dword ptr [ESP + 0x14],ESI
        MOV dword ptr [ESP + 0x28],EDI
    pose_00506b91:
        LEA ESI,[EBX + 0xec]
        LEA EDX,[EBX + 0x104]
        MOV dword ptr [ESP + 0x24],EDX
        MOV dword ptr [ESP + 0x20],EAX
        MOV dword ptr [ESP + 0x1c],EBX
    pose_00506ba9:
        MOV dword ptr [ESP + 0x10],ESI
        MOV ECX,dword ptr [ESP + 0x20]
        MOV EDX,dword ptr [ESP + 0x1c]
        MOV EAX,dword ptr [ECX + EDX*0x1 + 0xe8]
        MOV EDI,dword ptr [ESI]
        MOV EBX,dword ptr [ESP + 0x18]
        FLD dword ptr [ECX + EDX*0x1 + 0xe8]
        MOV EBP,dword ptr [ESP + 0x14]
        FLD dword ptr [ESI]
        MOV ESI,dword ptr [EBP + EBX*0x1 + 0xf0]
        FLD dword ptr [EBP + EBX*0x1 + 0xf0]
        MOV dword ptr [ESP + 0x4b4],EAX
        MOV dword ptr [ESP + 0x4b8],EDI
        MOV dword ptr [ESP + 0x4bc],ESI
        FXCH ST(2)
        FMUL dword ptr [ESP + 0x448]
        MOV ESI,dword ptr [ESP + 0x10]
        FADD dword ptr [ESP + 0x46c]
        FXCH ST(1)
        FMUL dword ptr [ESP + 0x454]
        FADDP ST(1), ST(0)
        FXCH ST(1)
        FMUL dword ptr [ESP + 0x460]
        FADDP ST(1), ST(0)
        FST dword ptr [ESP + 0x49c]
        FLD dword ptr [ESP + 0x44c]
        FMUL dword ptr [ESP + 0x4b4]
        FADD dword ptr [ESP + 0x470]
        FLD dword ptr [ESP + 0x458]
        FMUL dword ptr [ESP + 0x4b8]
        FADDP ST(1), ST(0)
        FLD dword ptr [ESP + 0x464]
        FMUL dword ptr [ESP + 0x4bc]
        FADDP ST(1), ST(0)
        FSTP dword ptr [ESP + 0x4a0]
        FLD dword ptr [ESP + 0x450]
        FMUL dword ptr [ESP + 0x4b4]
        FADD dword ptr [ESP + 0x474]
        FLD dword ptr [ESP + 0x45c]
        FMUL dword ptr [ESP + 0x4b8]
        FADDP ST(1), ST(0)
        FLD dword ptr [ESP + 0x468]
        FMUL dword ptr [ESP + 0x4bc]
        FADDP ST(1), ST(0)
        FSTP dword ptr [ESP + 0x4a4]
        FLD dword ptr [ESP + 0x478]
        FCOM ST(1)
        FNSTSW AX
        SAHF
        FXCH ST(1)
        JBE pose_00506cad
        FST ST(1)
    pose_00506cad:
        FXCH ST(1)
        FSTP dword ptr [ESP + 0x478]
        FLD dword ptr [ESP + 0x484]
        FCOM ST(1)
        FNSTSW AX
        SAHF
        JC pose_00506cc6
        FST ST(1)
    pose_00506cc6:
        FSTP ST(0)
        FST dword ptr [ESP + 0x484]
        FLD dword ptr [ESP + 0x4a0]
        FLD dword ptr [ESP + 0x47c]
        FCOM ST(1)
        FNSTSW AX
        SAHF
        FXCH ST(1)
        JBE pose_00506ce8
        FST ST(1)
    pose_00506ce8:
        FXCH ST(1)
        FSTP dword ptr [ESP + 0x47c]
        FLD dword ptr [ESP + 0x488]
        FCOM ST(1)
        FNSTSW AX
        SAHF
        JC pose_00506d01
        FST ST(1)
    pose_00506d01:
        FSTP ST(0)
        FST dword ptr [ESP + 0x488]
        FLD dword ptr [ESP + 0x4a4]
        FLD dword ptr [ESP + 0x480]
        FCOM ST(1)
        FNSTSW AX
        SAHF
        FXCH ST(1)
        JBE pose_00506d23
        FST ST(1)
    pose_00506d23:
        FXCH ST(1)
        FSTP dword ptr [ESP + 0x480]
        FLD dword ptr [ESP + 0x48c]
        FCOM ST(1)
        FNSTSW AX
        SAHF
        JC pose_00506d3c
        FST ST(1)
    pose_00506d3c:
        FSTP ST(0)
        FST dword ptr [ESP + 0x48c]
        MOV EDI,dword ptr [ECX + EDX*0x1 + 0xe8]
        MOV EAX,dword ptr [ESI]
        FLD dword ptr [ECX + EDX*0x1 + 0xe8]
        MOV EDX,dword ptr [EBP + EBX*0x1 + 0xfc]
        FLD dword ptr [ESI]
        FLD dword ptr [EBP + EBX*0x1 + 0xfc]
        MOV dword ptr [ESP + 0x4a8],EDI
        MOV dword ptr [ESP + 0x4ac],EAX
        MOV dword ptr [ESP + 0x4b0],EDX
        FXCH ST(2)
        FMUL dword ptr [ESP + 0x448]
        FADD dword ptr [ESP + 0x46c]
        FXCH ST(1)
        FMUL dword ptr [ESP + 0x454]
        FADDP ST(1), ST(0)
        FXCH ST(1)
        FMUL dword ptr [ESP + 0x460]
        FADDP ST(1), ST(0)
        FST dword ptr [ESP + 0x490]
        FLD dword ptr [ESP + 0x44c]
        FMUL dword ptr [ESP + 0x4a8]
        FADD dword ptr [ESP + 0x470]
        FLD dword ptr [ESP + 0x458]
        FMUL dword ptr [ESP + 0x4ac]
        FADDP ST(1), ST(0)
        FLD dword ptr [ESP + 0x464]
        FMUL dword ptr [ESP + 0x4b0]
        FADDP ST(1), ST(0)
        FSTP dword ptr [ESP + 0x494]
        FLD dword ptr [ESP + 0x450]
        FMUL dword ptr [ESP + 0x4a8]
        FADD dword ptr [ESP + 0x474]
        FLD dword ptr [ESP + 0x45c]
        FMUL dword ptr [ESP + 0x4ac]
        FADDP ST(1), ST(0)
        FLD dword ptr [ESP + 0x468]
        FMUL dword ptr [ESP + 0x4b0]
        FADDP ST(1), ST(0)
        FSTP dword ptr [ESP + 0x498]
        FLD dword ptr [ESP + 0x478]
        FCOM ST(1)
        FNSTSW AX
        SAHF
        FXCH ST(1)
        FCOM ST(4)
        FNSTSW AX
        JBE pose_00506e35
        FST ST(1)
    pose_00506e35:
        SAHF
        MOV EDX,dword ptr [ESP + 0x24]
        FXCH ST(1)
        FST dword ptr [ESP + 0x478]
        FXCH ST(4)
        JA pose_00506e49
        FST ST(1)
    pose_00506e49:
        FSTP ST(0)
        FST dword ptr [ESP + 0x484]
        ADD ESI,0xc
        FLD dword ptr [ESP + 0x494]
        FLD dword ptr [ESP + 0x47c]
        FCOM ST(1)
        FNSTSW AX
        SAHF
        FXCH ST(1)
        FCOM ST(4)
        FNSTSW AX
        JBE pose_00506e72
        FST ST(1)
    pose_00506e72:
        SAHF
        FXCH ST(1)
        FSTP dword ptr [ESP + 0x47c]
        FXCH ST(3)
        JA pose_00506e82
        FST ST(3)
    pose_00506e82:
        FSTP ST(0)
        FXCH ST(2)
        FSTP dword ptr [ESP + 0x488]
        FLD dword ptr [ESP + 0x498]
        FLD dword ptr [ESP + 0x480]
        FCOM ST(1)
        FNSTSW AX
        SAHF
        FXCH ST(1)
        JBE pose_00506ea6
        FST ST(1)
    pose_00506ea6:
        FCOM ST(2)
        FNSTSW AX
        SAHF
        FXCH ST(1)
        FSTP dword ptr [ESP + 0x480]
        FXCH ST(1)
        JA pose_00506eba
        FST ST(1)
    pose_00506eba:
        FSTP ST(0)
        FSTP dword ptr [ESP + 0x48c]
        CMP EDX,ESI
        JBE pose_00506ed0
        FSTP ST(1)
        FSTP ST(0)
        JMP pose_00506ba9
    pose_00506ed0:
        MOV EAX,ECX
        MOV EBX,dword ptr [ESP + 0x1c]
        ADD EAX,0xc
        CMP EAX,0x18
        JGE pose_00506ee7
        FSTP ST(1)
        FSTP ST(0)
        JMP pose_00506b91
    pose_00506ee7:
        MOV ESI,EBP
        MOV EDI,dword ptr [ESP + 0x28]
    pose_00506eed:
        FCOM ST(1)
        FNSTSW AX
        SAHF
        JC pose_00506f1a
        FLD dword ptr [ESP + 0x47c]
        FCOMP dword ptr [ESP + 0x488]
        FNSTSW AX
        SAHF
        JA pose_00506f1a
        FLD dword ptr [ESP + 0x480]
        FCOMP dword ptr [ESP + 0x48c]
        FNSTSW AX
        SAHF
        JBE pose_00506f21
    pose_00506f1a:
        MOV EAX,0x1
        JMP pose_00506f23
    pose_00506f21:
        XOR EAX,EAX
    pose_00506f23:
        TEST EAX,EAX
        JNZ pose_00506fdf
        FLD dword ptr [ESP + 0x3fc]
        FCOM ST(2)
        FNSTSW AX
        SAHF
        JA pose_00506f3b
        FST ST(2)
    pose_00506f3b:
        FSTP ST(0)
        FXCH ST(1)
        FSTP dword ptr [ESP + 0x3fc]
        FLD dword ptr [ESP + 0x408]
        FCOM ST(1)
        FNSTSW AX
        SAHF
        JC pose_00506f56
        FST ST(1)
    pose_00506f56:
        FSTP ST(0)
        FSTP dword ptr [ESP + 0x408]
        FLD dword ptr [ESP + 0x47c]
        FLD dword ptr [ESP + 0x400]
        FCOM ST(1)
        FNSTSW AX
        SAHF
        JA pose_00506f76
        FST ST(1)
    pose_00506f76:
        FSTP ST(0)
        FSTP dword ptr [ESP + 0x400]
        FLD dword ptr [ESP + 0x488]
        FLD dword ptr [ESP + 0x40c]
        FCOM ST(1)
        FNSTSW AX
        SAHF
        JC pose_00506f96
        FST ST(1)
    pose_00506f96:
        FSTP ST(0)
        FSTP dword ptr [ESP + 0x40c]
        FLD dword ptr [ESP + 0x480]
        FLD dword ptr [ESP + 0x404]
        FCOM ST(1)
        FNSTSW AX
        SAHF
        JA pose_00506fb6
        FST ST(1)
    pose_00506fb6:
        FSTP ST(0)
        FSTP dword ptr [ESP + 0x404]
        FLD dword ptr [ESP + 0x48c]
        FLD dword ptr [ESP + 0x410]
        FCOM ST(1)
        FNSTSW AX
        SAHF
        JC pose_00506fd6
        FST ST(1)
    pose_00506fd6:
        FXCH ST(1)
        FST dword ptr [ESP + 0x410]
    pose_00506fdf:
        FSTP ST(0)
        FSTP ST(0)
        LEA EAX,[ESP + 0x448]
        MOV ECX,EBX
        PUSH 0xff
        PUSH EAX
        CALL lrcExp_0046f868
        ADD ESI,0x1a8
        INC EDI
        MOV EAX,dword ptr [ESP + 0x2c]
        CMP EDI,dword ptr [EAX + 0x1f0]
        JL pose_005069aa
        MOV EBX,EAX
        MOV EBP,dword ptr [ESP + 0x48]
    pose_00507014:
        MOV ECX,dword ptr [EBX + 0x234]
        LEA EDX,[ESP + 0x3fc]
        CALL lrcExp_00467b3c
        MOV EAX,dword ptr [EBX]
        MOV ECX,EBX
        PUSH 0x10000001
        CALL dword ptr [EAX + 0x78]
        MOVZX EAX,AL
        TEST EAX,EAX
        JZ pose_00507059
        XOR ESI,ESI
        CMP dword ptr [EBX + 0x4b8],0x0
        JLE pose_00507059
    pose_00507044:
        MOV EDX,dword ptr [EBX]
        XOR EAX,EAX
        MOV ECX,EBX
        PUSH EAX
        PUSH EAX
        PUSH ESI
        CALL dword ptr [EDX + 0x38]
        INC ESI
        CMP ESI,dword ptr [EBX + 0x4b8]
        JL pose_00507044
    pose_00507059:
        INC EBP
        MOV EAX,dword ptr [replayPoseVehicleCount]
        MOV EAX,[EAX]
        CMP EBP,EAX
        JL pose_0050670f
        MOV EDX,dword ptr [ESP + 0x8]
        FLD dword ptr [ESP + 0x4d4]
    pose_00507072:
        XOR EBP,EBP
        MOV ECX,dword ptr [replayPoseStorage]
        MOV ECX,dword ptr [ECX]
        CMP dword ptr [ECX + 0x4],0x0
        JLE pose_00507c3d
        FSTP ST(0)
        MOV EBX,EDX
    pose_00507088:
        PUSH EBP
        PUSH dword ptr [EBX + 0x28]
        CALL replayPoseSamplePresent
        MOV ESI,EAX
        MOV ECX,ESI
        AND ECX,0xff
        TEST ECX,ECX
        JZ pose_005070a7
        MOV ECX,dword ptr [replayPoseStorage]
        MOV ECX,dword ptr [ECX]
        JMP pose_005070d1
    pose_005070a7:
        MOV ECX,dword ptr [replayPoseStorage]
        MOV ECX,dword ptr [ECX]
        MOV EDI,dword ptr [ECX]
        MOV EAX,dword ptr [EBX + 0x28]
        DEC EDI
        CMP EAX,EDI
        JGE pose_005070d1
        INC EAX
        PUSH EBP
        PUSH EAX
        CALL replayPoseSamplePresent
        MOV ECX,dword ptr [replayPoseStorage]
        MOV ECX,dword ptr [ECX]
        MOVZX EAX,AL
        TEST EAX,EAX
        JZ pose_005070d1
        MOV ESI,0x1
    pose_005070d1:
        AND ESI,0xff
        TEST ESI,ESI
        JZ pose_00507c25
        MOV EAX,dword ptr [ECX + 0x4c]
        MOV ESI,dword ptr [EAX + EBP*0x8]
        MOV EDI,dword ptr [EAX + EBP*0x8 + 0x4]
        MOV dword ptr [ESP + 0x28],EDI
        MOV EDI,dword ptr [replayPoseFrame]
        MOV EDI,dword ptr [EDI]
        TEST EDI,EDI
        JZ pose_00507193
        MOV EAX,dword ptr [replayPosePaused]
        MOVZX EAX,byte ptr [EAX]
        TEST EAX,EAX
        JNZ pose_00507193
        PUSH dword ptr [ESI + 0x22c]
        PUSH ESI
        PUSH EDI
        CALL physicalRuntimeDependency00509860
        FLD dword ptr [EAX + 0x20]
        MOV ECX,dword ptr [replayPoseStorage]
        MOV ECX,dword ptr [ECX]
        FSTP dword ptr [ESP + 0x44]
        FLD dword ptr [EAX + 0x24]
        FSTP dword ptr [ESP + 0x40]
        FLD dword ptr [EAX + 0x28]
        FSTP dword ptr [ESP + 0x3c]
        MOV EAX,dword ptr [replayPoseFrame]
        MOV EAX,[EAX]
        DEC EAX
        PUSH dword ptr [ESI + 0x22c]
        PUSH ESI
        PUSH EAX
        CALL physicalRuntimeDependency00509860
        FLD dword ptr [EAX + 0x20]
        FLD dword ptr [EAX + 0x24]
        FLD dword ptr [EAX + 0x28]
        PUSH EAX
        MOV EAX,dword ptr [replayPoseBlend]
        FLD dword ptr [EAX]
        POP EAX
        FLD dword ptr [replayPoseConstant008fc174]
        FSUB ST(0), ST(1)
        FMUL ST(4), ST(0)
        FMUL ST(3), ST(0)
        FMULP ST(2), ST(0)
        FLD dword ptr [ESP + 0x44]
        FMUL ST(0), ST(1)
        FADDP ST(4), ST(0)
        FLD dword ptr [ESP + 0x40]
        FMUL ST(0), ST(1)
        FADDP ST(3), ST(0)
        FLD dword ptr [ESP + 0x3c]
        FMULP ST(1), ST(0)
        FADDP ST(1), ST(0)
        FXCH ST(2)
        FSTP dword ptr [ESP + 0x308]
        FSTP dword ptr [ESP + 0x30c]
        FSTP dword ptr [ESP + 0x310]
        JMP pose_005071aa
    pose_00507193:
        XOR EAX,EAX
        MOV dword ptr [ESP + 0x308],EAX
        MOV dword ptr [ESP + 0x30c],EAX
        MOV dword ptr [ESP + 0x310],EAX
    pose_005071aa:
        MOV EDI,dword ptr [ESP + 0x28]
        LEA EAX,[EDI + EDI*0x1]
        ADD EAX,EAX
        SUB EAX,EDI
        LEA EAX,[EDI + EAX*0x4]
        LEA EAX,[EDI + EAX*0x4]
        MOV dword ptr [ESP + 0x2c],EAX
        LEA ECX,[EAX + EAX*0x1]
        ADD ECX,ECX
        ADD ECX,ECX
        MOV EAX,dword ptr [ESI + 0x1f4]
        ADD ECX,EAX
        MOV dword ptr [ESP + 0x48],EAX
        MOV EAX,0xffffffff
        XOR EDX,EDX
        MOV dword ptr [ESP + 0x414],0xffffffff
        MOV EDI,dword ptr [replayPoseVehicleCount]
        MOV EDI,dword ptr [EDI]
        TEST EDI,EDI
        MOV dword ptr [ESP + 0x24],EAX
        JLE pose_00507205
        MOV EAX,dword ptr [replayPoseVehicles]
        MOV EAX,[EAX]
    pose_005071f7:
        CMP ESI,dword ptr [EAX + EDX*0x4]
        JZ pose_005091d3
        INC EDX
        CMP EDX,EDI
        JL pose_005071f7
    pose_00507205:
        LEA EDX,[ESP + 0x418]
        LEA EDI,[ESP + 0x3f8]
        LEA EAX,[ESP + 0x414]
        PUSH EAX
        PUSH EDI
        PUSH EDX
        PUSH ESI
        LEA EAX,[ESP + 0x1bc]
        PUSH EAX
        LEA EAX,[ESP + 0x1f0]
        PUSH EAX
        LEA EAX,[ESP + 0x314]
        PUSH EAX
        CALL lrcExp_00470264
        MOVZX EAX,AL
        TEST EAX,EAX
        JZ pose_00507c1f
        MOV EAX,dword ptr [ESP + 0x48]
        MOV EDI,dword ptr [ESP + 0x2c]
        MOV EAX,dword ptr [EAX + EDI*0x8 + 0xe4]
        CMP EAX,-0x1
        JZ pose_005072a6
        MOV ECX,dword ptr [ESP + 0x418]
        CALL physicalRuntimeDependency006b7c8c
        MOVZX EAX,byte ptr [EAX + 0x31]
        TEST EAX,EAX
        JNZ pose_005072a6
        MOV EAX,dword ptr [ESI]
        LEA EDX,[ESP + 0x2fc]
        LEA EDI,[ESP + 0x1dc]
        PUSH EDI
        MOV ECX,ESI
        PUSH EDX
        MOV EDI,dword ptr [ESP + 0x50]
        MOV EDX,dword ptr [ESP + 0x34]
        PUSH dword ptr [EDI + EDX*0x8 + 0xe4]
        CALL dword ptr [EAX + 0x38]
        MOVZX EAX,AL
        TEST EAX,EAX
        JZ pose_005072a6
        MOV ECX,dword ptr [replayPoseStorage]
        MOV ECX,dword ptr [ECX]
        JMP pose_00507c25
    pose_005072a6:
        MOV ECX,ESI
        CALL VehicleSelectedSegment
        MOV ECX,dword ptr [replayPoseStorage]
        MOV ECX,dword ptr [ECX]
        MOV EDX,dword ptr [ESP + 0x24]
        LEA EDI,[EDX + EDX*0x1]
        ADD EDI,EDI
        SUB EDI,EDX
        ADD EDI,EDI
        MOV EDX,dword ptr [ECX + 0x90]
        FLD dword ptr [EAX + 0x40]
        FMUL dword ptr [EDX + EDI*0x8]
        FADD dword ptr [EAX + 0x64]
        FLD dword ptr [EAX + 0x4c]
        FMUL dword ptr [EDX + EDI*0x8 + 0x4]
        FADDP ST(1), ST(0)
        FLD dword ptr [EAX + 0x58]
        FMUL dword ptr [EDX + EDI*0x8 + 0x8]
        FADDP ST(1), ST(0)
        FST dword ptr [ESP + 0x3a4]
        FLD dword ptr [EAX + 0x44]
        FMUL dword ptr [EDX + EDI*0x8]
        FADD dword ptr [EAX + 0x68]
        FLD dword ptr [EAX + 0x50]
        FMUL dword ptr [EDX + EDI*0x8 + 0x4]
        FADDP ST(1), ST(0)
        FLD dword ptr [EAX + 0x5c]
        FMUL dword ptr [EDX + EDI*0x8 + 0x8]
        FADDP ST(1), ST(0)
        FST dword ptr [ESP + 0x44]
        FST dword ptr [ESP + 0x3a8]
        FLD dword ptr [EAX + 0x48]
        FMUL dword ptr [EDX + EDI*0x8]
        FADD dword ptr [EAX + 0x6c]
        FLD dword ptr [EAX + 0x54]
        FMUL dword ptr [EDX + EDI*0x8 + 0x4]
        FADDP ST(1), ST(0)
        FLD dword ptr [EAX + 0x60]
        FMUL dword ptr [EDX + EDI*0x8 + 0x8]
        FADDP ST(1), ST(0)
        XOR EDX,EDX
        FST dword ptr [ESP + 0x40]
        FST dword ptr [ESP + 0x3ac]
        FLD dword ptr [ESP + 0x308]
        FLD dword ptr [ESP + 0x4d4]
        FMUL ST(1), ST(0)
        FXCH ST(1)
        FSUBR ST(0), ST(4)
        FLD dword ptr [ESP + 0x30c]
        FMUL ST(0), ST(2)
        FSUBP ST(4), ST(0)
        FLD dword ptr [ESP + 0x310]
        FMUL ST(0), ST(2)
        FSUBP ST(3), ST(0)
        FLD dword ptr [replayPoseConstant008fc178]
        FMUL ST(0), ST(2)
        FMUL ST(0), ST(2)
        FLD dword ptr [replayPoseConstant008fc17c]
        FMUL ST(0), ST(3)
        FMULP ST(3), ST(0)
        FLD dword ptr [replayPoseConstant008fc180]
        FLD ST(0)
        FDIVR ST(0), ST(2)
        FXCH ST(1)
        FDIV ST(4), ST(0)
        FDIVP ST(2), ST(0)
        FSUBP ST(2), ST(0)
        FXCH ST(2)
        FSUBP ST(4), ST(0)
        FXCH ST(1)
        FSUBP ST(2), ST(0)
        FSUB ST(3), ST(0)
        FSTP dword ptr [ESP + 0x26c]
        FXCH ST(1)
        FST dword ptr [ESP + 0x270]
        FXCH ST(1)
        FST dword ptr [ESP + 0x274]
        MOV EAX,dword ptr [ECX + 0x90]
        MOV ECX,dword ptr [EAX + EDI*0x8 + 0xc]
        FLD dword ptr [EAX + EDI*0x8 + 0xc]
        MOV dword ptr [ESP + 0x248],ECX
        MOV ECX,dword ptr [EAX + EDI*0x8 + 0x10]
        MOV dword ptr [ESP + 0x24c],ECX
        MOV ECX,dword ptr [EAX + EDI*0x8 + 0x14]
        MOV dword ptr [ESP + 0x250],ECX
        MOV ECX,dword ptr [EAX + EDI*0x8 + 0x18]
        FLD dword ptr [EAX + EDI*0x8 + 0x18]
        MOV dword ptr [ESP + 0x254],ECX
        MOV ECX,dword ptr [EAX + EDI*0x8 + 0x1c]
        MOV dword ptr [ESP + 0x258],ECX
        MOV ECX,dword ptr [EAX + EDI*0x8 + 0x20]
        MOV dword ptr [ESP + 0x25c],ECX
        MOV ECX,dword ptr [EAX + EDI*0x8 + 0x24]
        FLD dword ptr [EAX + EDI*0x8 + 0x24]
        MOV dword ptr [ESP + 0x260],ECX
        MOV ECX,dword ptr [EAX + EDI*0x8 + 0x28]
        MOV dword ptr [ESP + 0x264],ECX
        MOV EAX,dword ptr [EAX + EDI*0x8 + 0x2c]
        MOV dword ptr [ESP + 0x268],EAX
        MOV dword ptr [ESP + 0x2d8],EDX
        MOV dword ptr [ESP + 0x2dc],EDX
        MOV dword ptr [ESP + 0x2e0],EDX
        FXCH ST(5)
        FSTP dword ptr [ESP + 0x3c]
        FLD dword ptr [ESP + 0x44]
        FSUBRP ST(4), ST(0)
        FXCH ST(3)
        FSTP dword ptr [ESP + 0x44]
        FLD dword ptr [ESP + 0x40]
        FSUBRP ST(2), ST(0)
        FXCH ST(1)
        FSTP dword ptr [ESP + 0x40]
        FMUL dword ptr [ESP + 0x2d8]
        FXCH ST(1)
        FMUL dword ptr [ESP + 0x2dc]
        FADDP ST(1), ST(0)
        FXCH ST(1)
        FMUL dword ptr [ESP + 0x2e0]
        FADDP ST(1), ST(0)
        FST dword ptr [ESP + 0x29c]
        FLD dword ptr [ESP + 0x24c]
        FMUL dword ptr [ESP + 0x2d8]
        FLD dword ptr [ESP + 0x258]
        FMUL dword ptr [ESP + 0x2dc]
        FADDP ST(1), ST(0)
        FLD dword ptr [ESP + 0x264]
        FMUL dword ptr [ESP + 0x2e0]
        FADDP ST(1), ST(0)
        FLD ST(0)
        FXCH ST(1)
        FST dword ptr [ESP + 0x2a0]
        FCHS
        FLD dword ptr [ESP + 0x250]
        FMUL dword ptr [ESP + 0x2d8]
        FLD dword ptr [ESP + 0x25c]
        FMUL dword ptr [ESP + 0x2dc]
        FADDP ST(1), ST(0)
        FLD dword ptr [ESP + 0x268]
        FMUL dword ptr [ESP + 0x2e0]
        FADDP ST(1), ST(0)
        FLD ST(0)
        FXCH ST(1)
        FST dword ptr [ESP + 0x2a4]
        FXCH ST(1)
        FCHS
        FLD dword ptr [ESP + 0x2fc]
        FSUB dword ptr [ESP + 0x3a4]
        FLD dword ptr [ESP + 0x300]
        FXCH ST(1)
        FMUL ST(3), ST(0)
        FMULP ST(4), ST(0)
        FSUB dword ptr [ESP + 0x3a8]
        FMUL ST(1), ST(0)
        FLD dword ptr [ESP + 0x304]
        FSUB dword ptr [ESP + 0x3ac]
        FMUL ST(5), ST(0)
        FXCH ST(5)
        FADDP ST(2), ST(0)
        FLD ST(5)
        FCHS
        FMULP ST(5), ST(0)
        FXCH ST(4)
        FADDP ST(2), ST(0)
        FXCH ST(3)
        FMULP ST(4), ST(0)
        FXCH ST(3)
        FADDP ST(1), ST(0)
        FLD dword ptr [ESP + 0x3c]
        FADDP ST(2), ST(0)
        FXCH ST(1)
        FCHS
        FLD dword ptr [ESP + 0x44]
        FADDP ST(3), ST(0)
        FXCH ST(2)
        FCHS
        FLD dword ptr [ESP + 0x40]
        FADDP ST(2), ST(0)
        FXCH ST(1)
        FCHS
        FXCH ST(2)
        FSTP dword ptr [ESP + 0x1b8]
        FSTP dword ptr [ESP + 0x1bc]
        FSTP dword ptr [ESP + 0x1c0]
        MOV dword ptr [ESP + 0xbc],EDX
        MOV dword ptr [ESP + 0xc0],EDX
        MOV dword ptr [ESP + 0xc4],EDX
        MOV dword ptr [ESP + 0xc8],EDX
        MOV dword ptr [ESP + 0xcc],EDX
        MOV dword ptr [ESP + 0xd0],EDX
        MOV dword ptr [ESP + 0xd4],EDX
        MOV dword ptr [ESP + 0xd8],EDX
        MOV dword ptr [ESP + 0xdc],EDX
        MOV EAX,0x3f800000
        XOR EDI,EDI
        MOV dword ptr [ESP + 0xdc],EAX
        MOV dword ptr [ESP + 0xcc],EAX
        MOV dword ptr [ESP + 0xbc],EAX
        MOV dword ptr [ESP + 0x2b4],EDI
        MOV dword ptr [ESP + 0x2b8],EDI
        MOV dword ptr [ESP + 0x2bc],EDI
        MOV dword ptr [ESP + 0x2c0],EDI
        MOV dword ptr [ESP + 0x2c4],EDI
        MOV dword ptr [ESP + 0x2c8],EDI
        MOV dword ptr [ESP + 0x2cc],EDI
        MOV dword ptr [ESP + 0x2d0],EDI
        MOV dword ptr [ESP + 0x2d4],EDI
        MOV EDI,dword ptr [ESP + 0x48]
        MOV EAX,dword ptr [ESP + 0x2c]
        MOV EDX,dword ptr [EDI + EAX*0x8 + 0xe0]
        FLD dword ptr [EDI + EAX*0x8 + 0xe0]
        LEA ECX,[ESP + 0x2b4]
        FSTP dword ptr [ESP + 0x44]
        FLD dword ptr [EDI + EAX*0x8 + 0xe0]
        FSTP dword ptr [ESP + 0x40]
        FLD dword ptr [EDI + EAX*0x8 + 0xe0]
        FSTP dword ptr [ESP + 0x3c]
        XOR EAX,EAX
        LEA EDI,[ESP + 0x1b8]
        MOV dword ptr [ESP + 0x2d4],EDX
        MOV dword ptr [ESP + 0x2c4],EDX
        FLD dword ptr [ESP + 0x2fc]
        LEA EDX,[ESP + 0x140]
        FSUB dword ptr [ESP + 0x3a4]
        FST dword ptr [ESP + 0x38]
        FLD dword ptr [ESP + 0x300]
        FSUB dword ptr [ESP + 0x3a8]
        FST dword ptr [ESP + 0x34]
        FLD ST(0)
        FCHS
        FLD dword ptr [ESP + 0x304]
        FSUB dword ptr [ESP + 0x3ac]
        FST dword ptr [ESP + 0x30]
        FLD ST(0)
        FCHS
        MOV dword ptr [ESP + 0x244],EAX
        MOV dword ptr [ESP + 0x234],EAX
        MOV dword ptr [ESP + 0x224],EAX
        FXCH ST(1)
        FST dword ptr [ESP + 0x228]
        FXCH ST(1)
        FST dword ptr [ESP + 0x4c]
        FST dword ptr [ESP + 0x230]
        FXCH ST(2)
        FST dword ptr [ESP + 0x50]
        FSTP dword ptr [ESP + 0x22c]
        FXCH ST(2)
        FST dword ptr [ESP + 0x23c]
        FXCH ST(3)
        FST dword ptr [ESP + 0x238]
        FCHS
        FST dword ptr [ESP + 0x54]
        FSTP dword ptr [ESP + 0x240]
        FLD dword ptr [replayPoseConstant008fc178]
        FLD dword ptr [ESP + 0x248]
        FMUL ST(1), ST(0)
        FLD dword ptr [ESP + 0x24c]
        FLD ST(0)
        FMUL ST(0), ST(4)
        FADDP ST(3), ST(0)
        FLD dword ptr [ESP + 0x250]
        FLD ST(0)
        FMUL ST(0), ST(7)
        FADDP ST(4), ST(0)
        FXCH ST(3)
        FSTP dword ptr [ESP + 0x58]
        FLD dword ptr [replayPoseConstant008fc178]
        FMUL dword ptr [ESP + 0x254]
        FLD dword ptr [ESP + 0x258]
        FMUL ST(0), ST(5)
        FADDP ST(1), ST(0)
        FLD dword ptr [ESP + 0x25c]
        FMUL ST(0), ST(7)
        FADDP ST(1), ST(0)
        FSTP dword ptr [ESP + 0x5c]
        FLD dword ptr [replayPoseConstant008fc178]
        FMUL dword ptr [ESP + 0x260]
        FLD dword ptr [ESP + 0x264]
        FMULP ST(5), ST(0)
        FADDP ST(4), ST(0)
        FLD dword ptr [ESP + 0x268]
        FLD ST(0)
        FMULP ST(7), ST(0)
        FXCH ST(6)
        FADDP ST(4), ST(0)
        FLD ST(1)
        FMUL ST(0), ST(5)
        FXCH ST(4)
        FSTP dword ptr [ESP + 0x60]
        FLD dword ptr [ESP + 0x234]
        FLD ST(0)
        FMULP ST(2), ST(0)
        FXCH ST(1)
        FADDP ST(4), ST(0)
        FLD dword ptr [ESP + 0x54]
        FMUL ST(3), ST(0)
        FXCH ST(3)
        FADDP ST(4), ST(0)
        FLD ST(0)
        FXCH ST(4)
        FSTP dword ptr [ESP + 0x64]
        FXCH ST(2)
        FMUL ST(5), ST(0)
        FLD dword ptr [ESP + 0x254]
        FMUL ST(0), ST(5)
        FLD dword ptr [ESP + 0x258]
        FMUL ST(5), ST(0)
        FXCH ST(5)
        FADDP ST(1), ST(0)
        FLD dword ptr [ESP + 0x25c]
        FMULP ST(2), ST(0)
        FADDP ST(1), ST(0)
        FSTP dword ptr [ESP + 0x68]
        FLD dword ptr [ESP + 0x260]
        FLD ST(0)
        FMULP ST(5), ST(0)
        FLD dword ptr [ESP + 0x264]
        FMUL ST(3), ST(0)
        FXCH ST(3)
        FADDP ST(5), ST(0)
        FXCH ST(5)
        FADDP ST(4), ST(0)
        FXCH ST(3)
        FSTP dword ptr [ESP + 0x6c]
        FLD dword ptr [ESP + 0x50]
        FMUL ST(3), ST(0)
        FMUL ST(4), ST(0)
        FLD dword ptr [ESP + 0x24c]
        FLD dword ptr [ESP + 0x38]
        FMUL ST(1), ST(0)
        FXCH ST(1)
        FADDP ST(5), ST(0)
        FMUL ST(3), ST(0)
        FLD dword ptr [ESP + 0x244]
        FXCH ST(1)
        FMUL ST(3), ST(0)
        FXCH ST(3)
        FADDP ST(6), ST(0)
        FLD dword ptr [ESP + 0x250]
        FMUL ST(0), ST(1)
        FADDP ST(5), ST(0)
        FXCH ST(4)
        FSTP dword ptr [ESP + 0x70]
        FLD dword ptr [ESP + 0x254]
        FMUL ST(0), ST(1)
        FADDP ST(3), ST(0)
        FLD dword ptr [ESP + 0x25c]
        FMUL ST(0), ST(4)
        FADDP ST(3), ST(0)
        FXCH ST(2)
        FSTP dword ptr [ESP + 0x74]
        FXCH ST(2)
        FMUL dword ptr [ESP + 0x268]
        FADDP ST(3), ST(0)
        FXCH ST(2)
        FSTP dword ptr [ESP + 0x78]
        MOV dword ptr [ESP + 0x220],EAX
        MOV dword ptr [ESP + 0x210],EAX
        MOV dword ptr [ESP + 0x200],EAX
        FLD dword ptr [ESP + 0x30]
        FST dword ptr [ESP + 0x204]
        FLD dword ptr [ESP + 0x4c]
        FST dword ptr [ESP + 0x20c]
        FXCH ST(3)
        FST dword ptr [ESP + 0x208]
        FLD dword ptr [ESP + 0x34]
        FSTP dword ptr [ESP + 0x218]
        FXCH ST(2)
        FST dword ptr [ESP + 0x214]
        FLD dword ptr [ESP + 0x54]
        FST dword ptr [ESP + 0x21c]
        FLD dword ptr [ESP + 0x60]
        FMUL ST(4), ST(0)
        FLD dword ptr [ESP + 0x5c]
        FLD ST(0)
        FMULP ST(5), ST(0)
        FXCH ST(4)
        FADDP ST(5), ST(0)
        FLD dword ptr [replayPoseConstant008fc178]
        FLD dword ptr [ESP + 0x58]
        FMUL ST(1), ST(0)
        FXCH ST(1)
        FADDP ST(6), ST(0)
        FXCH ST(5)
        FSTP dword ptr [ESP + 0x7c]
        FLD ST(0)
        FMUL ST(0), ST(3)
        FLD dword ptr [ESP + 0x210]
        FMUL ST(0), ST(5)
        FADDP ST(1), ST(0)
        FLD ST(6)
        FMUL ST(0), ST(6)
        FADDP ST(1), ST(0)
        FSTP dword ptr [ESP + 0x80]
        FXCH ST(1)
        FMULP ST(3), ST(0)
        FLD dword ptr [ESP + 0x220]
        FMUL ST(1), ST(0)
        FXCH ST(3)
        FADDP ST(1), ST(0)
        FXCH ST(3)
        FMUL dword ptr [ESP + 0x34]
        FADDP ST(3), ST(0)
        FXCH ST(2)
        FSTP dword ptr [ESP + 0x60]
        FLD dword ptr [ESP + 0x50]
        FLD dword ptr [ESP + 0x6c]
        FMUL ST(1), ST(0)
        FLD dword ptr [ESP + 0x68]
        FLD ST(0)
        FMUL dword ptr [ESP + 0x30]
        FADDP ST(3), ST(0)
        FLD dword ptr [replayPoseConstant008fc178]
        FLD dword ptr [ESP + 0x64]
        FMUL ST(1), ST(0)
        FXCH ST(1)
        FADDP ST(4), ST(0)
        FXCH ST(3)
        FSTP dword ptr [ESP + 0x5c]
        FLD ST(1)
        FMUL ST(0), ST(5)
        FLD dword ptr [ESP + 0x210]
        FMUL ST(0), ST(2)
        FADDP ST(1), ST(0)
        FLD ST(6)
        FMUL ST(0), ST(4)
        FADDP ST(1), ST(0)
        FSTP dword ptr [ESP + 0x58]
        FXCH ST(1)
        FMUL ST(0), ST(3)
        FXCH ST(1)
        FMUL dword ptr [ESP + 0x54]
        FADDP ST(1), ST(0)
        FXCH ST(1)
        FMUL dword ptr [ESP + 0x34]
        FADDP ST(1), ST(0)
        FSTP dword ptr [ESP + 0x6c]
        FLD dword ptr [ESP + 0x50]
        FLD dword ptr [ESP + 0x78]
        FMUL ST(1), ST(0)
        FMUL ST(3), ST(0)
        FLD dword ptr [ESP + 0x30]
        FXCH ST(3)
        FMULP ST(1), ST(0)
        FLD dword ptr [ESP + 0x74]
        FMUL ST(3), ST(0)
        FXCH ST(3)
        FADDP ST(2), ST(0)
        FLD dword ptr [replayPoseConstant008fc178]
        FLD dword ptr [ESP + 0x70]
        FMUL ST(1), ST(0)
        FXCH ST(1)
        FADDP ST(3), ST(0)
        FMUL ST(5), ST(0)
        FLD dword ptr [ESP + 0x210]
        FMUL ST(0), ST(4)
        FADDP ST(5), ST(0)
        FXCH ST(5)
        FADDP ST(4), ST(0)
        FXCH ST(2)
        FMUL dword ptr [ESP + 0x54]
        FADDP ST(2), ST(0)
        FXCH ST(3)
        FMUL dword ptr [ESP + 0x34]
        FADDP ST(1), ST(0)
        FLD dword ptr [ESP + 0x44]
        FSUB dword ptr [ESP + 0x7c]
        FST dword ptr [ESP + 0x44]
        FST dword ptr [ESP + 0x2b4]
        FLD dword ptr [ESP + 0x5c]
        FSUBR dword ptr [ESP + 0x2b8]
        FST dword ptr [ESP + 0x5c]
        FST dword ptr [ESP + 0x2b8]
        FXCH ST(4)
        FSUBR dword ptr [ESP + 0x2bc]
        FST dword ptr [ESP + 0x50]
        FSTP dword ptr [ESP + 0x2bc]
        FLD dword ptr [ESP + 0x80]
        FSUBR dword ptr [ESP + 0x2c0]
        FST dword ptr [ESP + 0x80]
        FST dword ptr [ESP + 0x2c0]
        FLD dword ptr [ESP + 0x40]
        FSUB dword ptr [ESP + 0x58]
        FMUL ST(2), ST(0)
        FST dword ptr [ESP + 0x40]
        FST dword ptr [ESP + 0x2c4]
        FXCH ST(4)
        FSUBR dword ptr [ESP + 0x2c8]
        FST dword ptr [ESP + 0x38]
        FST dword ptr [ESP + 0x2c8]
        FLD dword ptr [ESP + 0x60]
        FSUBR dword ptr [ESP + 0x2cc]
        FST dword ptr [ESP + 0x60]
        FSTP dword ptr [ESP + 0x2cc]
        FLD dword ptr [ESP + 0x6c]
        FSUBR dword ptr [ESP + 0x2d0]
        FST dword ptr [ESP + 0x6c]
        FST dword ptr [ESP + 0x2d0]
        FLD dword ptr [ESP + 0x3c]
        FSUBRP ST(5), ST(0)
        FLD ST(6)
        FMULP ST(2), ST(0)
        FXCH ST(4)
        FST dword ptr [ESP + 0x3c]
        FLD ST(2)
        FMULP ST(5), ST(0)
        FST dword ptr [ESP + 0x2d4]
        FMUL ST(0), ST(3)
        FXCH ST(3)
        FSTP dword ptr [ESP + 0x7c]
        FST dword ptr [ESP + 0x78]
        FXCH ST(3)
        FST dword ptr [ESP + 0x74]
        FLD dword ptr [ESP + 0x60]
        FLD ST(0)
        FMULP ST(5), ST(0)
        FXCH ST(4)
        FADDP ST(3), ST(0)
        FLD dword ptr [ESP + 0x50]
        FLD ST(0)
        FMULP ST(2), ST(0)
        FXCH ST(1)
        FADDP ST(3), ST(0)
        FMUL ST(0), ST(4)
        FMULP ST(3), ST(0)
        FXCH ST(2)
        FSUBP ST(1), ST(0)
        FLD ST(3)
        FMULP ST(2), ST(0)
        FLD ST(2)
        FLD dword ptr [ESP + 0x3c]
        FMUL ST(3), ST(0)
        FXCH ST(3)
        FSUBP ST(2), ST(0)
        FLD dword ptr [ESP + 0x38]
        FLD ST(0)
        FXCH ST(2)
        FMUL ST(0), ST(4)
        FLD dword ptr [ESP + 0x6c]
        FMUL ST(3), ST(0)
        FXCH ST(7)
        FCHS
        FXCH ST(3)
        FMUL dword ptr [ESP + 0x44]
        FSUBP ST(4), ST(0)
        FLD ST(6)
        FMUL ST(0), ST(2)
        FSUBP ST(1), ST(0)
        FDIV ST(0), ST(3)
        FSTP dword ptr [ESP + 0x140]
        FXCH ST(1)
        FMUL ST(0), ST(3)
        FLD dword ptr [ESP + 0x50]
        FMUL ST(6), ST(0)
        FXCH ST(6)
        FADDP ST(1), ST(0)
        FDIV ST(0), ST(2)
        FXCH ST(4)
        FMUL ST(0), ST(5)
        FXCH ST(4)
        FSTP dword ptr [ESP + 0x144]
        FLD dword ptr [ESP + 0x78]
        FSUBRP ST(4), ST(0)
        FXCH ST(1)
        FDIV ST(3), ST(0)
        FXCH ST(3)
        FSTP dword ptr [ESP + 0x148]
        FLD dword ptr [ESP + 0x80]
        FLD ST(0)
        FCHS
        FMUL ST(0), ST(3)
        FLD dword ptr [ESP + 0x60]
        FLD ST(0)
        FMUL ST(0), ST(4)
        FADDP ST(2), ST(0)
        FXCH ST(1)
        FDIV ST(0), ST(5)
        FSTP dword ptr [ESP + 0x14c]
        FLD ST(0)
        FMUL ST(0), ST(6)
        FLD dword ptr [ESP + 0x44]
        FMUL ST(5), ST(0)
        FXCH ST(1)
        FSUBP ST(5), ST(0)
        FXCH ST(4)
        FDIV ST(0), ST(5)
        FXCH ST(4)
        FCHS
        FMUL ST(3), ST(0)
        FXCH ST(4)
        FSTP dword ptr [ESP + 0x150]
        FXCH ST(1)
        FMUL ST(5), ST(0)
        FXCH ST(5)
        FADDP ST(2), ST(0)
        FXCH ST(1)
        FDIV ST(0), ST(3)
        FSTP dword ptr [ESP + 0x154]
        FLD dword ptr [ESP + 0x40]
        FMUL ST(0), ST(1)
        FLD dword ptr [ESP + 0x74]
        FSUBRP ST(1), ST(0)
        FDIV ST(0), ST(3)
        FSTP dword ptr [ESP + 0x158]
        FXCH ST(1)
        FMUL dword ptr [ESP + 0x6c]
        FLD dword ptr [ESP + 0x5c]
        FMUL ST(2), ST(0)
        FXCH ST(2)
        FADDP ST(1), ST(0)
        FDIV ST(0), ST(2)
        FXCH ST(1)
        FMULP ST(3), ST(0)
        FSTP dword ptr [ESP + 0x15c]
        FLD dword ptr [ESP + 0x7c]
        FSUBRP ST(2), ST(0)
        FDIVP ST(1), ST(0)
        FSTP dword ptr [ESP + 0x160]
        MOV EAX,dword ptr [ESI]
        PUSH dword ptr [ESP + 0x3f8]
        PUSH dword ptr [ESP + 0x41c]
        PUSH EDI
        PUSH EDX
        PUSH ECX
        LEA EDI,[ESP + 0x25c]
        MOV ECX,ESI
        PUSH EDI
        LEA EDI,[ESP + 0xd4]
        PUSH EDI
        LEA EDI,[ESP + 0x2f4]
        PUSH EDI
        LEA EDI,[ESP + 0x28c]
        PUSH EDI
        LEA EDI,[ESP + 0x3c8]
        PUSH EDI
        LEA EDI,[ESP + 0x1d4]
        PUSH EDI
        LEA EDI,[ESP + 0x208]
        PUSH EDI
        LEA EDI,[ESP + 0x32c]
        PUSH EDI
        MOV EDI,dword ptr [ESP + 0x508]
        PUSH EDI
        MOV EDI,dword ptr [ESP + 0x60]
        PUSH EDI
        LEA EDI,[ESP + 0x140]
        PUSH EDI
        CALL dword ptr [EAX + 0x30]
        MOV ECX,dword ptr [replayPoseStorage]
        MOV ECX,dword ptr [ECX]
        JMP pose_00507c25
    pose_00507c1f:
        MOV ECX,dword ptr [replayPoseStorage]
        MOV ECX,dword ptr [ECX]
    pose_00507c25:
        INC EBP
        CMP EBP,dword ptr [ECX + 0x4]
        JL pose_00507088
        MOV EDX,EBX
        MOV EAX,dword ptr [replayPoseVehicleCount]
        MOV EAX,[EAX]
        FLD dword ptr [ESP + 0x4d4]
    pose_00507c3d:
        XOR EBP,EBP
        TEST EAX,EAX
        JLE pose_005091f6
        MOV dword ptr [ESP + 0x8],EDX
        FSTP ST(0)
    pose_00507c4d:
        MOV ESI,dword ptr [replayPoseVehicles]
        MOV ESI,dword ptr [ESI]
        MOV ESI,dword ptr [ESI + EBP*0x4]
        MOV EAX,dword ptr [ESI]
        PUSH 0x10000001
        MOV ECX,ESI
        CALL dword ptr [EAX + 0x78]
        MOVZX EAX,AL
        TEST EAX,EAX
        JZ pose_00507c8c
        MOV ECX,dword ptr [ESI + 0x11c]
        TEST ECX,ECX
        JZ pose_00507c8c
        MOV EAX,dword ptr [ECX]
        PUSH 0x70637274
        CALL dword ptr [EAX + 0xc]
        MOVZX EAX,AL
        TEST EAX,EAX
        MOV EAX,0x0
        SETZ AL
        JMP pose_00507c8e
    pose_00507c8c:
        XOR EAX,EAX
    pose_00507c8e:
        TEST EAX,EAX
        JNZ pose_00507c9f
        MOV EAX,dword ptr [replayPoseVehicleCount]
        MOV EAX,[EAX]
        LEA EDX,[EBP + 0x1]
        JMP pose_0050919e
    pose_00507c9f:
        MOV EDI,dword ptr [ESI + 0x22c]
        MOV ECX,dword ptr [replayPoseStorage]
        MOV ECX,dword ptr [ECX]
        XOR EBX,EBX
        MOV EDX,dword ptr [ECX + 0x48]
        TEST EDX,EDX
        JLE pose_00507cc5
        MOV EAX,dword ptr [ECX + 0x4c]
    pose_00507cb7:
        CMP ESI,dword ptr [EAX + EBX*0x8]
        JZ pose_005091c4
    pose_00507cc0:
        INC EBX
        CMP EBX,EDX
        JL pose_00507cb7
    pose_00507cc5:
        MOV EBX,0xffffffff
    pose_00507cca:
        PUSH EBX
        MOV EAX,dword ptr [ESP + 0xc]
        PUSH dword ptr [EAX + 0x28]
        CALL replayPoseSamplePresent
        MOV EDI,EAX
        MOV EDX,EDI
        AND EDX,0xff
        TEST EDX,EDX
        JNZ pose_00507d0d
        MOV ECX,dword ptr [replayPoseStorage]
        MOV ECX,dword ptr [ECX]
        MOV EDX,dword ptr [ECX]
        MOV EAX,dword ptr [ESP + 0x8]
        MOV EAX,dword ptr [EAX + 0x28]
        DEC EDX
        CMP EAX,EDX
        JGE pose_00507d0d
        INC EAX
        PUSH EBX
        PUSH EAX
        CALL replayPoseSamplePresent
        MOVZX EAX,AL
        TEST EAX,EAX
        JZ pose_00507d0d
        MOV EDI,0x1
    pose_00507d0d:
        AND EDI,0xff
        TEST EDI,EDI
        JNZ pose_00507d24
        MOV EAX,dword ptr [replayPoseVehicleCount]
        MOV EAX,[EAX]
        LEA EDX,[EBP + 0x1]
        JMP pose_0050919e
    pose_00507d24:
        MOV EDX,dword ptr [replayPoseFrame]
        MOV EDX,dword ptr [EDX]
        TEST EDX,EDX
        JZ pose_00507d39
        MOV EAX,dword ptr [replayPosePaused]
        MOVZX EAX,byte ptr [EAX]
        TEST EAX,EAX
        JZ pose_00507d55
    pose_00507d39:
        XOR EAX,EAX
        MOV dword ptr [ESP + 0x284],EAX
        MOV dword ptr [ESP + 0x288],EAX
        MOV dword ptr [ESP + 0x28c],EAX
        JMP pose_00507de2
    pose_00507d55:
        PUSH dword ptr [ESI + 0x22c]
        MOV ECX,dword ptr [replayPoseStorage]
        MOV ECX,dword ptr [ECX]
        PUSH ESI
        PUSH EDX
        CALL physicalRuntimeDependency00509860
        FLD dword ptr [EAX + 0x20]
        MOV ECX,dword ptr [replayPoseStorage]
        MOV ECX,dword ptr [ECX]
        FSTP dword ptr [ESP + 0x44]
        FLD dword ptr [EAX + 0x24]
        FSTP dword ptr [ESP + 0x3c]
        FLD dword ptr [EAX + 0x28]
        FSTP dword ptr [ESP + 0x40]
        MOV EAX,dword ptr [replayPoseFrame]
        MOV EAX,[EAX]
        DEC EAX
        PUSH dword ptr [ESI + 0x22c]
        PUSH ESI
        PUSH EAX
        CALL physicalRuntimeDependency00509860
        FLD dword ptr [EAX + 0x20]
        FLD dword ptr [EAX + 0x24]
        FLD dword ptr [EAX + 0x28]
        PUSH EAX
        MOV EAX,dword ptr [replayPoseBlend]
        FLD dword ptr [EAX]
        POP EAX
        FLD dword ptr [replayPoseConstant008fc174]
        FSUB ST(0), ST(1)
        FMUL ST(4), ST(0)
        FMUL ST(3), ST(0)
        FMULP ST(2), ST(0)
        FLD dword ptr [ESP + 0x44]
        FMUL ST(0), ST(1)
        FADDP ST(4), ST(0)
        FLD dword ptr [ESP + 0x3c]
        FMUL ST(0), ST(1)
        FADDP ST(3), ST(0)
        FLD dword ptr [ESP + 0x40]
        FMULP ST(1), ST(0)
        FADDP ST(1), ST(0)
        FXCH ST(2)
        FSTP dword ptr [ESP + 0x284]
        FSTP dword ptr [ESP + 0x288]
        FSTP dword ptr [ESP + 0x28c]
    pose_00507de2:
        LEA EDX,[EBP + 0x1]
        MOV EBX,EDX
        MOV EAX,dword ptr [replayPoseVehicleCount]
        MOV EAX,[EAX]
        CMP EDX,EAX
        JGE pose_0050919e
        MOV dword ptr [ESP + 0x4],EDX
        MOV dword ptr [ESP + 0x14],ESI
        MOV dword ptr [ESP + 0x10],EBP
    pose_00507e00:
        MOV EBP,dword ptr [replayPoseVehicles]
        MOV EBP,dword ptr [EBP]
        MOV EBP,dword ptr [EBP + EBX*0x4]
        MOV EAX,dword ptr [EBP]
        PUSH 0x10000001
        MOV ECX,EBP
        CALL dword ptr [EAX + 0x78]
        MOVZX EAX,AL
        TEST EAX,EAX
        JZ pose_00507e41
        MOV ECX,dword ptr [EBP + 0x11c]
        TEST ECX,ECX
        JZ pose_00507e41
        MOV EAX,dword ptr [ECX]
        PUSH 0x70637274
        CALL dword ptr [EAX + 0xc]
        MOVZX EAX,AL
        TEST EAX,EAX
        MOV EAX,0x0
        SETZ AL
        JMP pose_00507e43
    pose_00507e41:
        XOR EAX,EAX
    pose_00507e43:
        TEST EAX,EAX
        JZ pose_0050918c
        MOV EDI,dword ptr [EBP + 0x22c]
        MOV ECX,dword ptr [replayPoseStorage]
        MOV ECX,dword ptr [ECX]
        XOR ESI,ESI
        MOV EDX,dword ptr [ECX + 0x48]
        TEST EDX,EDX
        JLE pose_00507e71
        MOV EAX,dword ptr [ECX + 0x4c]
    pose_00507e63:
        CMP EBP,dword ptr [EAX + ESI*0x8]
        JZ pose_005091b5
    pose_00507e6c:
        INC ESI
        CMP ESI,EDX
        JL pose_00507e63
    pose_00507e71:
        MOV ESI,0xffffffff
    pose_00507e76:
        PUSH ESI
        MOV EAX,dword ptr [ESP + 0xc]
        PUSH dword ptr [EAX + 0x28]
        CALL replayPoseSamplePresent
        MOV EDI,EAX
        MOV EDX,EDI
        AND EDX,0xff
        TEST EDX,EDX
        JNZ pose_00507eb9
        MOV ECX,dword ptr [replayPoseStorage]
        MOV ECX,dword ptr [ECX]
        MOV EDX,dword ptr [ECX]
        MOV EAX,dword ptr [ESP + 0x8]
        MOV EAX,dword ptr [EAX + 0x28]
        DEC EDX
        CMP EAX,EDX
        JGE pose_00507eb9
        INC EAX
        PUSH ESI
        PUSH EAX
        CALL replayPoseSamplePresent
        MOVZX EAX,AL
        TEST EAX,EAX
        JZ pose_00507eb9
        MOV EDI,0x1
    pose_00507eb9:
        AND EDI,0xff
        TEST EDI,EDI
        JZ pose_0050918c
        MOV EAX,dword ptr [ESP + 0x14]
        MOV ECX,dword ptr [EAX + 0x234]
        ADD ECX,0x8
        MOV EDX,dword ptr [EBP + 0x234]
        ADD EDX,0x8
        PUSH EDX
        CALL lrcExp_00482c4c
        MOVZX EAX,AL
        TEST EAX,EAX
        JNZ pose_0050918c
        MOV EDX,dword ptr [replayPoseFrame]
        MOV EDX,dword ptr [EDX]
        TEST EDX,EDX
        JZ pose_00507f03
        MOV EAX,dword ptr [replayPosePaused]
        MOVZX EAX,byte ptr [EAX]
        TEST EAX,EAX
        JZ pose_00507f1f
    pose_00507f03:
        XOR EAX,EAX
        MOV dword ptr [ESP + 0x1e8],EAX
        MOV dword ptr [ESP + 0x1ec],EAX
        MOV dword ptr [ESP + 0x1f0],EAX
        JMP pose_00507fac
    pose_00507f1f:
        PUSH dword ptr [EBP + 0x22c]
        MOV ECX,dword ptr [replayPoseStorage]
        MOV ECX,dword ptr [ECX]
        PUSH EBP
        PUSH EDX
        CALL physicalRuntimeDependency00509860
        FLD dword ptr [EAX + 0x20]
        MOV ECX,dword ptr [replayPoseStorage]
        MOV ECX,dword ptr [ECX]
        FSTP dword ptr [ESP + 0x44]
        FLD dword ptr [EAX + 0x24]
        FSTP dword ptr [ESP + 0x40]
        FLD dword ptr [EAX + 0x28]
        FSTP dword ptr [ESP + 0x3c]
        MOV EAX,dword ptr [replayPoseFrame]
        MOV EAX,[EAX]
        DEC EAX
        PUSH dword ptr [EBP + 0x22c]
        PUSH EBP
        PUSH EAX
        CALL physicalRuntimeDependency00509860
        FLD dword ptr [EAX + 0x20]
        FLD dword ptr [EAX + 0x24]
        FLD dword ptr [EAX + 0x28]
        PUSH EAX
        MOV EAX,dword ptr [replayPoseBlend]
        FLD dword ptr [EAX]
        POP EAX
        FLD dword ptr [replayPoseConstant008fc174]
        FSUB ST(0), ST(1)
        FMUL ST(4), ST(0)
        FMUL ST(3), ST(0)
        FMULP ST(2), ST(0)
        FLD dword ptr [ESP + 0x44]
        FMUL ST(0), ST(1)
        FADDP ST(4), ST(0)
        FLD dword ptr [ESP + 0x40]
        FMUL ST(0), ST(1)
        FADDP ST(3), ST(0)
        FLD dword ptr [ESP + 0x3c]
        FMULP ST(1), ST(0)
        FADDP ST(1), ST(0)
        FXCH ST(2)
        FSTP dword ptr [ESP + 0x1e8]
        FSTP dword ptr [ESP + 0x1ec]
        FSTP dword ptr [ESP + 0x1f0]
    pose_00507fac:
        XOR ESI,ESI
        MOV EAX,dword ptr [ESP + 0x14]
        MOV EAX,dword ptr [EAX + 0x1f0]
        TEST EAX,EAX
        JLE pose_0050918c
        MOV EDX,dword ptr [EBP + 0x1f0]
        LEA EDI,[ESI + ESI*0x1]
        ADD EDI,EDI
        MOV dword ptr [ESP + 0x48],EDX
        SUB EDI,ESI
        LEA EDX,[ESI + EDI*0x4]
        LEA EDX,[ESI + EDX*0x4]
        ADD EDX,EDX
        ADD EDX,EDX
        ADD EDX,EDX
        MOV dword ptr [ESP],EBP
        MOV dword ptr [ESP + 0xc],EBX
        MOV EBX,EAX
        MOV EAX,dword ptr [ESP + 0x48]
    pose_00507fea:
        MOV ECX,dword ptr [ESP + 0x14]
        MOV ECX,dword ptr [ECX + 0x1f4]
        LEA EDI,[EDX + ECX*0x1]
        XOR EBP,EBP
        TEST EAX,EAX
        JLE pose_00509179
        MOV EAX,dword ptr [ESP + 0x10]
        LEA EBX,[EAX + EAX*0x1]
        ADD EBX,EBX
        SUB EBX,EAX
        ADD EBX,EBX
        MOV EAX,dword ptr [ESP + 0xc]
        MOV dword ptr [ESP + 0x1c],EBX
        LEA EBX,[EAX + EAX*0x1]
        ADD EBX,EBX
        SUB EBX,EAX
        ADD EBX,EBX
        LEA EAX,[EBP + EBP*0x1]
        MOV dword ptr [ESP + 0x18],EBX
        ADD EAX,EAX
        SUB EAX,EBP
        LEA EAX,[EBP + EAX*0x4]
        LEA EBX,[EBP + EAX*0x4]
        ADD EBX,EBX
        ADD EBX,EBX
        ADD EBX,EBX
        MOV dword ptr [ESP + 0x2c],EDI
        MOV dword ptr [ESP + 0x20],ECX
        MOV dword ptr [ESP + 0x24],EDX
        MOV dword ptr [ESP + 0x28],ESI
        MOV ESI,dword ptr [ESP]
    pose_0050804c:
        MOV EDI,dword ptr [ESI + 0x1f4]
        LEA EAX,[EBX + EDI*0x1]
        XOR EDX,EDX
        MOV dword ptr [ESP + 0x444],EDX
        LEA ECX,[ESP + 0x444]
        MOV dword ptr [ESP + 0x440],EDX
        LEA EDX,[ESP + 0x440]
        PUSH EDX
        PUSH ECX
        MOV EDX,dword ptr [ESP + 0x1c]
        PUSH EDX
        LEA EDX,[ESP + 0x29c]
        PUSH EDX
        LEA EDX,[ESP + 0x39c]
        PUSH EDX
        LEA EDX,[ESP + 0x394]
        PUSH EDX
        PUSH ESI
        PUSH EAX
        MOV ECX,dword ptr [ESP + 0x4c]
        CALL lrcExp_00470458
        MOVZX EAX,AL
        TEST EAX,EAX
        JZ pose_00509152
        XOR EAX,EAX
        MOV dword ptr [ESP + 0x3b0],EAX
        MOV dword ptr [ESP + 0x3b4],EAX
        MOV dword ptr [ESP + 0x3b8],EAX
        MOV dword ptr [ESP + 0x398],EAX
        MOV dword ptr [ESP + 0x39c],EAX
        MOV dword ptr [ESP + 0x3a0],EAX
        MOV dword ptr [ESP + 0x110],EAX
        MOV dword ptr [ESP + 0x114],EAX
        MOV dword ptr [ESP + 0x118],EAX
        MOV dword ptr [ESP + 0x11c],EAX
        MOV dword ptr [ESP + 0x120],EAX
        MOV dword ptr [ESP + 0x124],EAX
        MOV dword ptr [ESP + 0x128],EAX
        MOV dword ptr [ESP + 0x12c],EAX
        MOV dword ptr [ESP + 0x130],EAX
        MOV EAX,0x3f800000
        XOR EDX,EDX
        MOV dword ptr [ESP + 0x130],EAX
        MOV dword ptr [ESP + 0x120],EAX
        MOV dword ptr [ESP + 0x110],EAX
        MOV dword ptr [ESP + 0xe0],EDX
        MOV dword ptr [ESP + 0xe4],EDX
        MOV dword ptr [ESP + 0xe8],EDX
        MOV dword ptr [ESP + 0xec],EDX
        MOV dword ptr [ESP + 0xf0],EDX
        MOV dword ptr [ESP + 0xf4],EDX
        MOV dword ptr [ESP + 0xf8],EDX
        MOV dword ptr [ESP + 0xfc],EDX
        MOV dword ptr [ESP + 0x100],EDX
        MOV EAX,0x3f800000
        MOV ECX,dword ptr [ESP + 0x14]
        MOV dword ptr [ESP + 0x100],EAX
        MOV dword ptr [ESP + 0xf0],EAX
        MOV dword ptr [ESP + 0xe0],EAX
        CALL VehicleSelectedSegment
        MOV dword ptr [ESP + 0x48],EDI
        MOV ECX,dword ptr [replayPoseStorage]
        MOV ECX,dword ptr [ECX]
        MOV EDI,dword ptr [ECX + 0x90]
        FLD dword ptr [EAX + 0x40]
        MOV EDX,dword ptr [ESP + 0x1c]
        FMUL dword ptr [EDI + EDX*0x8]
        FADD dword ptr [EAX + 0x64]
        FLD dword ptr [EAX + 0x4c]
        FMUL dword ptr [EDI + EDX*0x8 + 0x4]
        FADDP ST(1), ST(0)
        FLD dword ptr [EAX + 0x58]
        FMUL dword ptr [EDI + EDX*0x8 + 0x8]
        FADDP ST(1), ST(0)
        FST dword ptr [ESP + 0x3ec]
        FLD dword ptr [EAX + 0x44]
        FMUL dword ptr [EDI + EDX*0x8]
        FADD dword ptr [EAX + 0x68]
        FLD dword ptr [EAX + 0x50]
        FMUL dword ptr [EDI + EDX*0x8 + 0x4]
        FADDP ST(1), ST(0)
        FLD dword ptr [EAX + 0x5c]
        FMUL dword ptr [EDI + EDX*0x8 + 0x8]
        FADDP ST(1), ST(0)
        FST dword ptr [ESP + 0x3f0]
        FLD dword ptr [EAX + 0x48]
        FMUL dword ptr [EDI + EDX*0x8]
        FADD dword ptr [EAX + 0x6c]
        FLD dword ptr [EAX + 0x54]
        FMUL dword ptr [EDI + EDX*0x8 + 0x4]
        FADDP ST(1), ST(0)
        FLD dword ptr [EAX + 0x60]
        FMUL dword ptr [EDI + EDX*0x8 + 0x8]
        FADDP ST(1), ST(0)
        FST dword ptr [ESP + 0x3f4]
        FLD dword ptr [ESP + 0x284]
        FLD dword ptr [ESP + 0x4d4]
        FMUL ST(1), ST(0)
        FXCH ST(1)
        FSUBP ST(4), ST(0)
        FLD dword ptr [ESP + 0x288]
        FMUL ST(0), ST(1)
        FSUBP ST(3), ST(0)
        FLD dword ptr [ESP + 0x28c]
        FMUL ST(0), ST(1)
        FSUBP ST(2), ST(0)
        FLD dword ptr [replayPoseConstant008fc178]
        FMUL ST(0), ST(1)
        FMUL ST(0), ST(1)
        FLD dword ptr [replayPoseConstant008fc17c]
        FMUL ST(0), ST(2)
        FMULP ST(2), ST(0)
        FLD dword ptr [replayPoseConstant008fc180]
        FLD ST(0)
        FDIVR ST(0), ST(2)
        FXCH ST(1)
        FDIV ST(3), ST(0)
        FDIVP ST(2), ST(0)
        FSUBP ST(5), ST(0)
        FXCH ST(1)
        FSUBP ST(3), ST(0)
        FSUBP ST(1), ST(0)
        FXCH ST(2)
        FSTP dword ptr [ESP + 0x2a8]
        FSTP dword ptr [ESP + 0x2ac]
        FSTP dword ptr [ESP + 0x2b0]
        MOV EAX,dword ptr [ECX + 0x90]
        MOV EDI,dword ptr [EAX + EDX*0x8 + 0xc]
        MOV dword ptr [ESP + 0x35c],EDI
        MOV EDI,dword ptr [EAX + EDX*0x8 + 0x10]
        MOV ECX,ESI
        MOV dword ptr [ESP + 0x360],EDI
        MOV EDI,dword ptr [EAX + EDX*0x8 + 0x14]
        MOV dword ptr [ESP + 0x364],EDI
        MOV EDI,dword ptr [EAX + EDX*0x8 + 0x18]
        MOV dword ptr [ESP + 0x368],EDI
        MOV EDI,dword ptr [EAX + EDX*0x8 + 0x1c]
        MOV dword ptr [ESP + 0x36c],EDI
        MOV EDI,dword ptr [EAX + EDX*0x8 + 0x20]
        MOV dword ptr [ESP + 0x370],EDI
        MOV EDI,dword ptr [EAX + EDX*0x8 + 0x24]
        MOV dword ptr [ESP + 0x374],EDI
        MOV EDI,dword ptr [EAX + EDX*0x8 + 0x28]
        MOV dword ptr [ESP + 0x378],EDI
        MOV EAX,dword ptr [EAX + EDX*0x8 + 0x2c]
        MOV EDI,dword ptr [ESP + 0x48]
        MOV dword ptr [ESP + 0x37c],EAX
        CALL VehicleSelectedSegment
        MOV dword ptr [ESP + 0x48],EDI
        MOV ECX,dword ptr [replayPoseStorage]
        MOV ECX,dword ptr [ECX]
        MOV EDI,dword ptr [ECX + 0x90]
        FLD dword ptr [EAX + 0x40]
        MOV EDX,dword ptr [ESP + 0x18]
        FMUL dword ptr [EDI + EDX*0x8]
        FADD dword ptr [EAX + 0x64]
        FLD dword ptr [EAX + 0x4c]
        FMUL dword ptr [EDI + EDX*0x8 + 0x4]
        FADDP ST(1), ST(0)
        FLD dword ptr [EAX + 0x58]
        FMUL dword ptr [EDI + EDX*0x8 + 0x8]
        FADDP ST(1), ST(0)
        FST dword ptr [ESP + 0x3bc]
        FLD dword ptr [EAX + 0x44]
        FMUL dword ptr [EDI + EDX*0x8]
        FADD dword ptr [EAX + 0x68]
        FLD dword ptr [EAX + 0x50]
        FMUL dword ptr [EDI + EDX*0x8 + 0x4]
        FADDP ST(1), ST(0)
        FLD dword ptr [EAX + 0x5c]
        FMUL dword ptr [EDI + EDX*0x8 + 0x8]
        FADDP ST(1), ST(0)
        FST dword ptr [ESP + 0x3c0]
        FLD dword ptr [EAX + 0x48]
        FMUL dword ptr [EDI + EDX*0x8]
        FADD dword ptr [EAX + 0x6c]
        FLD dword ptr [EAX + 0x54]
        FMUL dword ptr [EDI + EDX*0x8 + 0x4]
        FADDP ST(1), ST(0)
        FLD dword ptr [EAX + 0x60]
        FMUL dword ptr [EDI + EDX*0x8 + 0x8]
        FADDP ST(1), ST(0)
        FST dword ptr [ESP + 0x3c4]
        MOV EAX,dword ptr [ECX + 0x90]
        MOV EDI,dword ptr [EAX + EDX*0x8 + 0xc]
        FLD dword ptr [ESP + 0x1e8]
        FLD dword ptr [ESP + 0x4d4]
        FMUL ST(1), ST(0)
        FXCH ST(1)
        FSUBP ST(4), ST(0)
        FLD dword ptr [ESP + 0x1ec]
        FMUL ST(0), ST(1)
        FSUBP ST(3), ST(0)
        FLD dword ptr [ESP + 0x1f0]
        FMUL ST(0), ST(1)
        FSUBP ST(2), ST(0)
        FLD dword ptr [replayPoseConstant008fc178]
        FMUL ST(0), ST(1)
        FMUL ST(0), ST(1)
        FLD dword ptr [replayPoseConstant008fc17c]
        FMUL ST(0), ST(2)
        FMULP ST(2), ST(0)
        FLD dword ptr [replayPoseConstant008fc180]
        FLD ST(0)
        FDIVR ST(0), ST(2)
        FXCH ST(1)
        FDIV ST(3), ST(0)
        FDIVP ST(2), ST(0)
        FSUBP ST(5), ST(0)
        FXCH ST(4)
        FSTP dword ptr [ESP + 0x30]
        FSUBP ST(2), ST(0)
        FSUBRP ST(2), ST(0)
        FSTP dword ptr [ESP + 0x34]
        FSTP dword ptr [ESP + 0x38]
        MOV dword ptr [ESP + 0x164],EDI
        MOV EDI,dword ptr [EAX + EDX*0x8 + 0x10]
        MOV dword ptr [ESP + 0x168],EDI
        MOV EDI,dword ptr [EAX + EDX*0x8 + 0x14]
        MOV dword ptr [ESP + 0x16c],EDI
        MOV EDI,dword ptr [EAX + EDX*0x8 + 0x18]
        MOV dword ptr [ESP + 0x170],EDI
        MOV EDI,dword ptr [EAX + EDX*0x8 + 0x1c]
        MOV dword ptr [ESP + 0x174],EDI
        MOV EDI,dword ptr [EAX + EDX*0x8 + 0x20]
        MOV dword ptr [ESP + 0x178],EDI
        MOV EDI,dword ptr [EAX + EDX*0x8 + 0x24]
        MOV dword ptr [ESP + 0x17c],EDI
        MOV EDI,dword ptr [EAX + EDX*0x8 + 0x28]
        MOV EAX,dword ptr [EAX + EDX*0x8 + 0x2c]
        MOV dword ptr [ESP + 0x180],EDI
        MOV EDI,dword ptr [ESP + 0x48]
        MOV dword ptr [ESP + 0x184],EAX
        XOR EAX,EAX
        MOV dword ptr [ESP + 0x3c8],EAX
        MOV dword ptr [ESP + 0x3cc],EAX
        MOV dword ptr [ESP + 0x3d0],EAX
        MOV dword ptr [ESP + 0x3d4],EAX
        MOV dword ptr [ESP + 0x3d8],EAX
        MOV dword ptr [ESP + 0x3dc],EAX
        MOV dword ptr [ESP + 0x3e0],EAX
        MOV dword ptr [ESP + 0x3e4],EAX
        MOV dword ptr [ESP + 0x3e8],EAX
        MOV EDX,dword ptr [ESP + 0x20]
        MOV EAX,dword ptr [ESP + 0x24]
        FLD dword ptr [EAX + EDX*0x1 + 0xe0]
        FADD dword ptr [EBX + EDI*0x1 + 0xe0]
        FST dword ptr [ESP + 0x80]
        XOR EDI,EDI
        FSTP dword ptr [ESP + 0x7c]
        FLD dword ptr [ESP + 0x380]
        FSUB dword ptr [ESP + 0x3ec]
        FST dword ptr [ESP + 0x78]
        FLD dword ptr [ESP + 0x384]
        FSUB dword ptr [ESP + 0x3f0]
        FST dword ptr [ESP + 0x74]
        FLD ST(0)
        FCHS
        FLD dword ptr [ESP + 0x388]
        FSUB dword ptr [ESP + 0x3f4]
        FST dword ptr [ESP + 0x70]
        FLD ST(0)
        FCHS
        MOV dword ptr [ESP + 0x358],EDI
        MOV dword ptr [ESP + 0x348],EDI
        MOV dword ptr [ESP + 0x338],EDI
        FXCH ST(1)
        FST dword ptr [ESP + 0x33c]
        FXCH ST(1)
        FST dword ptr [ESP + 0x6c]
        FST dword ptr [ESP + 0x344]
        FXCH ST(2)
        FST dword ptr [ESP + 0x68]
        FSTP dword ptr [ESP + 0x340]
        FXCH ST(2)
        FST dword ptr [ESP + 0x350]
        FXCH ST(3)
        FST dword ptr [ESP + 0x34c]
        FCHS
        FST dword ptr [ESP + 0x64]
        FSTP dword ptr [ESP + 0x354]
        FLD dword ptr [ESP + 0x38c]
        FSUB dword ptr [ESP + 0x3bc]
        FST dword ptr [ESP + 0x60]
        FLD dword ptr [ESP + 0x390]
        FSUB dword ptr [ESP + 0x3c0]
        FST dword ptr [ESP + 0x5c]
        FLD dword ptr [ESP + 0x394]
        FSUB dword ptr [ESP + 0x3c4]
        FST dword ptr [ESP + 0x58]
        MOV dword ptr [ESP + 0x334],EDI
        MOV dword ptr [ESP + 0x324],EDI
        MOV dword ptr [ESP + 0x314],EDI
        FST dword ptr [ESP + 0x318]
        FCHS
        FST dword ptr [ESP + 0x54]
        FSTP dword ptr [ESP + 0x320]
        FLD ST(0)
        FCHS
        FST dword ptr [ESP + 0x50]
        FSTP dword ptr [ESP + 0x31c]
        FSTP dword ptr [ESP + 0x32c]
        FST dword ptr [ESP + 0x328]
        FCHS
        FST dword ptr [ESP + 0x4c]
        FSTP dword ptr [ESP + 0x330]
        FLD dword ptr [ESP + 0x338]
        FLD ST(0)
        FLD dword ptr [ESP + 0x35c]
        FMUL ST(1), ST(0)
        FLD dword ptr [ESP + 0x360]
        FLD ST(0)
        FMUL ST(0), ST(5)
        FADDP ST(3), ST(0)
        FXCH ST(1)
        FMUL ST(0), ST(5)
        FLD dword ptr [ESP + 0x364]
        FMUL ST(0), ST(7)
        FADDP ST(3), ST(0)
        FXCH ST(2)
        FSTP dword ptr [ESP + 0x84]
        FLD ST(2)
        FMUL dword ptr [ESP + 0x368]
        FLD dword ptr [ESP + 0x36c]
        FMUL ST(0), ST(5)
        FADDP ST(1), ST(0)
        FLD dword ptr [ESP + 0x370]
        FMUL ST(0), ST(7)
        FADDP ST(1), ST(0)
        FSTP dword ptr [ESP + 0x88]
        FLD dword ptr [ESP + 0x374]
        FMUL ST(3), ST(0)
        FLD dword ptr [ESP + 0x378]
        FMULP ST(5), ST(0)
        FXCH ST(4)
        FADDP ST(3), ST(0)
        FLD dword ptr [ESP + 0x37c]
        FLD ST(0)
        FMULP ST(7), ST(0)
        FXCH ST(6)
        FADDP ST(3), ST(0)
        FXCH ST(2)
        FSTP dword ptr [ESP + 0x8c]
        FLD dword ptr [ESP + 0x348]
        FLD ST(0)
        FMULP ST(3), ST(0)
        FXCH ST(2)
        FADDP ST(1), ST(0)
        FLD dword ptr [ESP + 0x364]
        FLD ST(2)
        FLD dword ptr [ESP + 0x64]
        FMUL ST(2), ST(0)
        FXCH ST(2)
        FADDP ST(3), ST(0)
        FXCH ST(2)
        FSTP dword ptr [ESP + 0x90]
        FMUL ST(5), ST(0)
        FLD dword ptr [ESP + 0x368]
        FMUL ST(0), ST(5)
        FLD dword ptr [ESP + 0x36c]
        FMUL ST(3), ST(0)
        FXCH ST(3)
        FADDP ST(1), ST(0)
        FLD dword ptr [ESP + 0x370]
        FMULP ST(2), ST(0)
        FADDP ST(1), ST(0)
        FSTP dword ptr [ESP + 0x94]
        FLD ST(2)
        FMULP ST(4), ST(0)
        FXCH ST(1)
        FMUL dword ptr [ESP + 0x378]
        FADDP ST(3), ST(0)
        FXCH ST(3)
        FADDP ST(2), ST(0)
        FXCH ST(1)
        FSTP dword ptr [ESP + 0x98]
        FLD dword ptr [ESP + 0x35c]
        FLD dword ptr [ESP + 0x68]
        FMUL ST(1), ST(0)
        FMUL ST(2), ST(0)
        FLD dword ptr [ESP + 0x360]
        FLD dword ptr [ESP + 0x78]
        FMUL ST(1), ST(0)
        FXCH ST(1)
        FADDP ST(3), ST(0)
        FMUL ST(4), ST(0)
        FLD dword ptr [ESP + 0x358]
        FLD ST(0)
        FMUL dword ptr [ESP + 0x364]
        FADDP ST(4), ST(0)
        FXCH ST(3)
        FSTP dword ptr [ESP + 0x9c]
        FLD ST(1)
        FLD dword ptr [ESP + 0x368]
        FMUL ST(0), ST(3)
        FADDP ST(6), ST(0)
        FLD ST(3)
        FMUL dword ptr [ESP + 0x370]
        FADDP ST(6), ST(0)
        FXCH ST(5)
        FSTP dword ptr [ESP + 0xa0]
        FLD dword ptr [ESP + 0x378]
        FMUL ST(0), ST(1)
        FADDP ST(4), ST(0)
        FLD ST(2)
        FMUL dword ptr [ESP + 0x37c]
        FADDP ST(4), ST(0)
        FXCH ST(3)
        FSTP dword ptr [ESP + 0xa4]
        FLD dword ptr [ESP + 0x8c]
        FMUL ST(4), ST(0)
        FLD dword ptr [ESP + 0x88]
        FLD ST(0)
        FMUL dword ptr [ESP + 0x70]
        FADDP ST(6), ST(0)
        FLD dword ptr [ESP + 0x338]
        FLD dword ptr [ESP + 0x84]
        FMUL ST(1), ST(0)
        FXCH ST(1)
        FADDP ST(7), ST(0)
        FXCH ST(6)
        FSTP dword ptr [ESP + 0xa8]
        FLD ST(1)
        FMUL ST(0), ST(5)
        FLD dword ptr [ESP + 0x348]
        FMUL ST(0), ST(2)
        FADDP ST(1), ST(0)
        FLD dword ptr [ESP + 0x6c]
        FMUL ST(0), ST(7)
        FADDP ST(1), ST(0)
        FSTP dword ptr [ESP + 0xac]
        FXCH ST(1)
        FMUL ST(0), ST(3)
        FLD dword ptr [ESP + 0x64]
        FMUL ST(2), ST(0)
        FXCH ST(2)
        FADDP ST(1), ST(0)
        FXCH ST(5)
        FMUL dword ptr [ESP + 0x74]
        FADDP ST(5), ST(0)
        FXCH ST(4)
        FSTP dword ptr [ESP + 0x8c]
        FLD dword ptr [ESP + 0x98]
        FMUL ST(1), ST(0)
        FLD dword ptr [ESP + 0x94]
        FLD ST(0)
        FMUL dword ptr [ESP + 0x70]
        FADDP ST(3), ST(0)
        FLD dword ptr [ESP + 0x338]
        FLD dword ptr [ESP + 0x90]
        FMUL ST(1), ST(0)
        FXCH ST(1)
        FADDP ST(4), ST(0)
        FXCH ST(3)
        FSTP dword ptr [ESP + 0x88]
        FLD ST(1)
        FMUL ST(0), ST(5)
        FLD dword ptr [ESP + 0x348]
        FMUL ST(0), ST(2)
        FADDP ST(1), ST(0)
        FLD dword ptr [ESP + 0x6c]
        FMUL ST(0), ST(4)
        FADDP ST(1), ST(0)
        FSTP dword ptr [ESP + 0x84]
        FXCH ST(1)
        FMUL ST(0), ST(3)
        FXCH ST(1)
        FMUL ST(0), ST(5)
        FADDP ST(1), ST(0)
        FXCH ST(1)
        FMUL dword ptr [ESP + 0x74]
        FADDP ST(1), ST(0)
        FSTP dword ptr [ESP + 0x98]
        FLD dword ptr [ESP + 0x68]
        FLD dword ptr [ESP + 0xa4]
        FMUL ST(1), ST(0)
        FMUL ST(3), ST(0)
        FMULP ST(2), ST(0)
        FLD dword ptr [ESP + 0x70]
        FLD dword ptr [ESP + 0xa0]
        FMUL ST(1), ST(0)
        FXCH ST(1)
        FADDP ST(2), ST(0)
        FLD dword ptr [ESP + 0x338]
        FLD dword ptr [ESP + 0x9c]
        FMUL ST(1), ST(0)
        FXCH ST(1)
        FADDP ST(3), ST(0)
        FLD dword ptr [ESP + 0x348]
        FMUL ST(0), ST(2)
        FADDP ST(5), ST(0)
        FLD dword ptr [ESP + 0x6c]
        FMUL ST(0), ST(1)
        FADDP ST(5), ST(0)
        FXCH ST(5)
        FMULP ST(1), ST(0)
        FADDP ST(2), ST(0)
        FXCH ST(3)
        FMUL dword ptr [ESP + 0x74]
        FADDP ST(1), ST(0)
        FLD dword ptr [ESP + 0x7c]
        FSUB dword ptr [ESP + 0xa8]
        FSTP dword ptr [ESP + 0x7c]
        FLD dword ptr [ESP + 0x88]
        FSUBR dword ptr [ESP + 0x3cc]
        FSTP dword ptr [ESP + 0x88]
        FXCH ST(2)
        FSUBR dword ptr [ESP + 0x3d0]
        FSTP dword ptr [ESP + 0x68]
        FLD dword ptr [ESP + 0xac]
        FSUBR dword ptr [ESP + 0x3d4]
        FSTP dword ptr [ESP + 0xac]
        FLD dword ptr [ESP + 0x84]
        FLD dword ptr [ESP + 0x80]
        FSUBR ST(1), ST(0)
        FSUBRP ST(3), ST(0)
        FSTP dword ptr [ESP + 0x84]
        FSUBR dword ptr [ESP + 0x3dc]
        FSTP dword ptr [ESP + 0x78]
        FLD dword ptr [ESP + 0x8c]
        FSUBR dword ptr [ESP + 0x3e0]
        FSTP dword ptr [ESP + 0x8c]
        FLD dword ptr [ESP + 0x98]
        FSUBR dword ptr [ESP + 0x3e4]
        FSTP dword ptr [ESP + 0x98]
        FSTP dword ptr [ESP + 0x80]
        FLD dword ptr [ESP + 0x314]
        FLD ST(0)
        FLD dword ptr [ESP + 0x35c]
        FMUL ST(1), ST(0)
        FLD dword ptr [ESP + 0x360]
        FLD ST(0)
        FLD dword ptr [ESP + 0x54]
        FMUL ST(1), ST(0)
        FXCH ST(1)
        FADDP ST(4), ST(0)
        FLD dword ptr [ESP + 0x364]
        FLD ST(0)
        FLD dword ptr [ESP + 0x5c]
        FMUL ST(1), ST(0)
        FXCH ST(1)
        FADDP ST(6), ST(0)
        FXCH ST(5)
        FSTP dword ptr [ESP + 0xa8]
        FLD ST(5)
        FMUL dword ptr [ESP + 0x368]
        FLD dword ptr [ESP + 0x36c]
        FMUL ST(0), ST(3)
        FADDP ST(1), ST(0)
        FLD dword ptr [ESP + 0x370]
        FMUL ST(0), ST(6)
        FADDP ST(1), ST(0)
        FSTP dword ptr [ESP + 0xa4]
        FLD dword ptr [ESP + 0x374]
        FMUL ST(6), ST(0)
        FLD dword ptr [ESP + 0x378]
        FMULP ST(3), ST(0)
        FXCH ST(2)
        FADDP ST(6), ST(0)
        FLD dword ptr [ESP + 0x37c]
        FLD ST(0)
        FMULP ST(6), ST(0)
        FXCH ST(5)
        FADDP ST(6), ST(0)
        FXCH ST(5)
        FSTP dword ptr [ESP + 0xa0]
        FLD dword ptr [ESP + 0x58]
        FMUL ST(3), ST(0)
        FLD dword ptr [ESP + 0x324]
        FLD ST(0)
        FMULP ST(4), ST(0)
        FXCH ST(3)
        FADDP ST(4), ST(0)
        FLD dword ptr [ESP + 0x4c]
        FMUL ST(6), ST(0)
        FXCH ST(6)
        FADDP ST(4), ST(0)
        FXCH ST(3)
        FSTP dword ptr [ESP + 0x9c]
        FLD ST(1)
        FLD dword ptr [ESP + 0x368]
        FMUL ST(0), ST(4)
        FXCH ST(5)
        FMUL ST(0), ST(6)
        FLD dword ptr [ESP + 0x36c]
        FMUL ST(2), ST(0)
        FXCH ST(2)
        FADDP ST(6), ST(0)
        FLD dword ptr [ESP + 0x370]
        FMULP ST(7), ST(0)
        FXCH ST(6)
        FADDP ST(5), ST(0)
        FXCH ST(4)
        FSTP dword ptr [ESP + 0x94]
        FLD ST(0)
        FMULP ST(3), ST(0)
        FLD dword ptr [ESP + 0x378]
        FMUL ST(2), ST(0)
        FXCH ST(2)
        FADDP ST(3), ST(0)
        FXCH ST(4)
        FADDP ST(2), ST(0)
        FXCH ST(1)
        FSTP dword ptr [ESP + 0x90]
        FLD dword ptr [ESP + 0x35c]
        FLD dword ptr [ESP + 0x50]
        FMUL ST(1), ST(0)
        FMUL ST(4), ST(0)
        FLD dword ptr [ESP + 0x360]
        FLD dword ptr [ESP + 0x60]
        FMUL ST(1), ST(0)
        FXCH ST(1)
        FADDP ST(3), ST(0)
        FMUL ST(4), ST(0)
        FLD dword ptr [ESP + 0x334]
        FXCH ST(1)
        FMUL ST(4), ST(0)
        FXCH ST(4)
        FADDP ST(6), ST(0)
        FLD dword ptr [ESP + 0x364]
        FMUL ST(0), ST(1)
        FADDP ST(3), ST(0)
        FXCH ST(2)
        FSTP dword ptr [ESP + 0xb0]
        FLD dword ptr [ESP + 0x368]
        FMUL ST(0), ST(1)
        FADDP ST(4), ST(0)
        FLD dword ptr [ESP + 0x370]
        FMUL ST(0), ST(2)
        FADDP ST(4), ST(0)
        FXCH ST(3)
        FSTP dword ptr [ESP + 0xb4]
        FLD dword ptr [ESP + 0x37c]
        FMUL ST(0), ST(1)
        FADDP ST(4), ST(0)
        FLD ST(2)
        FXCH ST(4)
        FSTP dword ptr [ESP + 0xb8]
        FLD dword ptr [ESP + 0xa0]
        FMUL ST(4), ST(0)
        FLD dword ptr [ESP + 0xa4]
        FLD ST(0)
        FMUL dword ptr [ESP + 0x58]
        FADDP ST(6), ST(0)
        FLD dword ptr [ESP + 0x314]
        FLD dword ptr [ESP + 0xa8]
        FMUL ST(1), ST(0)
        FXCH ST(1)
        FADDP ST(7), ST(0)
        FXCH ST(6)
        FSTP dword ptr [ESP + 0x74]
        FLD ST(1)
        FMUL ST(0), ST(4)
        FLD dword ptr [ESP + 0x324]
        FMUL ST(0), ST(2)
        FADDP ST(1), ST(0)
        FLD dword ptr [ESP + 0x54]
        FMUL ST(0), ST(7)
        FADDP ST(1), ST(0)
        FSTP dword ptr [ESP + 0x70]
        FXCH ST(1)
        FMUL ST(0), ST(2)
        FLD dword ptr [ESP + 0x4c]
        FMUL ST(2), ST(0)
        FXCH ST(2)
        FADDP ST(1), ST(0)
        FXCH ST(5)
        FMUL dword ptr [ESP + 0x5c]
        FADDP ST(5), ST(0)
        FXCH ST(4)
        FSTP dword ptr [ESP + 0xa0]
        FLD dword ptr [ESP + 0x90]
        FMUL ST(3), ST(0)
        FLD dword ptr [ESP + 0x94]
        FLD ST(0)
        FMUL dword ptr [ESP + 0x58]
        FADDP ST(5), ST(0)
        FLD dword ptr [ESP + 0x314]
        FLD dword ptr [ESP + 0x9c]
        FMUL ST(1), ST(0)
        FXCH ST(1)
        FADDP ST(6), ST(0)
        FXCH ST(5)
        FSTP dword ptr [ESP + 0xa8]
        FLD ST(1)
        FMUL ST(0), ST(4)
        FLD dword ptr [ESP + 0x324]
        FMUL ST(0), ST(2)
        FADDP ST(1), ST(0)
        FLD dword ptr [ESP + 0x54]
        FMUL ST(0), ST(6)
        FADDP ST(1), ST(0)
        FSTP dword ptr [ESP + 0xa4]
        FXCH ST(1)
        FMUL ST(0), ST(2)
        FXCH ST(1)
        FMUL ST(0), ST(5)
        FADDP ST(1), ST(0)
        FXCH ST(3)
        FMUL dword ptr [ESP + 0x5c]
        FADDP ST(3), ST(0)
        FXCH ST(2)
        FSTP dword ptr [ESP + 0x90]
        FLD dword ptr [ESP + 0x50]
        FLD dword ptr [ESP + 0xb8]
        FMUL ST(1), ST(0)
        FMUL ST(2), ST(0)
        FMULP ST(3), ST(0)
        FLD dword ptr [ESP + 0x58]
        FLD dword ptr [ESP + 0xb4]
        FMUL ST(1), ST(0)
        FXCH ST(1)
        FADDP ST(2), ST(0)
        FLD dword ptr [ESP + 0x314]
        FLD dword ptr [ESP + 0xb0]
        FMUL ST(1), ST(0)
        FXCH ST(1)
        FADDP ST(3), ST(0)
        FLD dword ptr [ESP + 0x324]
        FMUL ST(0), ST(2)
        FADDP ST(4), ST(0)
        FLD dword ptr [ESP + 0x54]
        FMUL ST(0), ST(1)
        FADDP ST(4), ST(0)
        FXCH ST(5)
        FMULP ST(1), ST(0)
        FADDP ST(3), ST(0)
        FXCH ST(3)
        FMUL dword ptr [ESP + 0x5c]
        FADDP ST(2), ST(0)
        FLD dword ptr [ESP + 0x7c]
        FSUB dword ptr [ESP + 0x74]
        FST dword ptr [ESP + 0x7c]
        FST dword ptr [ESP + 0x3c8]
        FLD dword ptr [ESP + 0x88]
        FSUB dword ptr [ESP + 0xa8]
        FST dword ptr [ESP + 0x88]
        FST dword ptr [ESP + 0x3cc]
        FLD dword ptr [ESP + 0x68]
        FSUBRP ST(5), ST(0)
        FXCH ST(4)
        FST dword ptr [ESP + 0x68]
        FSTP dword ptr [ESP + 0x3d0]
        FLD dword ptr [ESP + 0xac]
        FSUB dword ptr [ESP + 0x70]
        FST dword ptr [ESP + 0xac]
        FST dword ptr [ESP + 0x3d4]
        FLD dword ptr [ESP + 0x84]
        FSUB dword ptr [ESP + 0xa4]
        FMUL ST(2), ST(0)
        FST dword ptr [ESP + 0x84]
        FST dword ptr [ESP + 0x3d8]
        FLD dword ptr [ESP + 0x78]
        FSUBRP ST(4), ST(0)
        FXCH ST(3)
        FST dword ptr [ESP + 0x78]
        FST dword ptr [ESP + 0x3dc]
        FLD dword ptr [ESP + 0x8c]
        FSUB dword ptr [ESP + 0xa0]
        FST dword ptr [ESP + 0x8c]
        FSTP dword ptr [ESP + 0x3e0]
        FLD dword ptr [ESP + 0x98]
        FSUB dword ptr [ESP + 0x90]
        FST dword ptr [ESP + 0x98]
        FST dword ptr [ESP + 0x3e4]
        FLD dword ptr [ESP + 0x80]
        FSUBRP ST(6), ST(0)
        FLD ST(6)
        FXCH ST(6)
        FST dword ptr [ESP + 0x80]
        FXCH ST(2)
        FMULP ST(6), ST(0)
        FLD ST(2)
        FXCH ST(2)
        FST dword ptr [ESP + 0x3e8]
        FXCH ST(1)
        FMULP ST(2), ST(0)
        FXCH ST(3)
        FST dword ptr [ESP + 0xb8]
        FMULP ST(3), ST(0)
        FXCH ST(4)
        FST dword ptr [ESP + 0xb4]
        FXCH ST(4)
        FST dword ptr [ESP + 0xb0]
        FLD dword ptr [ESP + 0x8c]
        FLD ST(0)
        FMULP ST(6), ST(0)
        FXCH ST(5)
        FADDP ST(3), ST(0)
        FLD dword ptr [ESP + 0x68]
        FLD ST(0)
        FMULP ST(2), ST(0)
        FXCH ST(1)
        FADDP ST(3), ST(0)
        FMUL ST(0), ST(3)
        FMULP ST(4), ST(0)
        FXCH ST(3)
        FSUBP ST(1), ST(0)
        FLD ST(3)
        FMULP ST(3), ST(0)
        FLD dword ptr [ESP + 0x80]
        FMUL ST(3), ST(0)
        FXCH ST(3)
        FSUBP ST(1), ST(0)
        FLD dword ptr [ESP + 0x78]
        FLD ST(0)
        FLD ST(3)
        FLD dword ptr [ESP + 0x98]
        FMUL ST(2), ST(0)
        FXCH ST(1)
        FMUL ST(0), ST(6)
        FXCH ST(2)
        FMUL dword ptr [ESP + 0x7c]
        FSUBP ST(4), ST(0)
        FLD ST(0)
        FMUL ST(0), ST(3)
        FSUBP ST(2), ST(0)
        FXCH ST(1)
        FDIV ST(0), ST(3)
        FSTP dword ptr [ESP + 0x188]
        FXCH ST(5)
        FCHS
        FMUL ST(0), ST(4)
        FLD dword ptr [ESP + 0x68]
        FMUL ST(6), ST(0)
        FXCH ST(6)
        FADDP ST(1), ST(0)
        FDIV ST(0), ST(2)
        FXCH ST(3)
        FMUL ST(0), ST(5)
        FXCH ST(3)
        FSTP dword ptr [ESP + 0x18c]
        FLD dword ptr [ESP + 0xb4]
        FSUBRP ST(3), ST(0)
        FXCH ST(1)
        FDIV ST(2), ST(0)
        FXCH ST(2)
        FSTP dword ptr [ESP + 0x190]
        FLD dword ptr [ESP + 0xac]
        FLD ST(0)
        FCHS
        FMUL ST(0), ST(4)
        FLD dword ptr [ESP + 0x8c]
        FLD ST(0)
        FMUL ST(0), ST(4)
        FADDP ST(2), ST(0)
        FXCH ST(1)
        FDIV ST(0), ST(4)
        FSTP dword ptr [ESP + 0x194]
        FLD ST(0)
        FMUL ST(0), ST(6)
        FLD dword ptr [ESP + 0x7c]
        FMUL ST(6), ST(0)
        FXCH ST(1)
        FSUBP ST(6), ST(0)
        FXCH ST(4)
        FDIV ST(5), ST(0)
        FXCH ST(4)
        FCHS
        FMUL ST(3), ST(0)
        FXCH ST(5)
        FSTP dword ptr [ESP + 0x198]
        FXCH ST(1)
        FMUL ST(5), ST(0)
        FXCH ST(5)
        FADDP ST(2), ST(0)
        FXCH ST(1)
        FDIV ST(0), ST(2)
        FSTP dword ptr [ESP + 0x19c]
        FLD dword ptr [ESP + 0x84]
        FMUL ST(0), ST(1)
        FLD dword ptr [ESP + 0xb0]
        FSUBRP ST(1), ST(0)
        FDIV ST(0), ST(2)
        FSTP dword ptr [ESP + 0x1a0]
        FXCH ST(2)
        FMUL dword ptr [ESP + 0x98]
        FLD dword ptr [ESP + 0x88]
        FMUL ST(3), ST(0)
        FXCH ST(3)
        FADDP ST(1), ST(0)
        FDIV ST(0), ST(1)
        FXCH ST(2)
        FMULP ST(3), ST(0)
        FXCH ST(1)
        FSTP dword ptr [ESP + 0x1a4]
        FLD dword ptr [ESP + 0xb8]
        FSUBRP ST(2), ST(0)
        FDIVP ST(1), ST(0)
        FSTP dword ptr [ESP + 0x1a8]
        FLD dword ptr [ESP + 0x3bc]
        FSUB dword ptr [ESP + 0x30]
        FSTP dword ptr [ESP + 0x44]
        FLD dword ptr [ESP + 0x3c0]
        FSUB dword ptr [ESP + 0x34]
        FSTP dword ptr [ESP + 0x40]
        FLD dword ptr [ESP + 0x3c4]
        FSUB dword ptr [ESP + 0x38]
        FSTP dword ptr [ESP + 0x3c]
        FLD dword ptr [ESP + 0x164]
        FMUL dword ptr [ESP + 0x398]
        FLD dword ptr [ESP + 0x170]
        FMUL dword ptr [ESP + 0x39c]
        FADDP ST(1), ST(0)
        FLD dword ptr [ESP + 0x17c]
        FMUL dword ptr [ESP + 0x3a0]
        FADDP ST(1), ST(0)
        FST dword ptr [ESP + 0x2f0]
        FLD dword ptr [ESP + 0x168]
        FMUL dword ptr [ESP + 0x398]
        FLD dword ptr [ESP + 0x174]
        FMUL dword ptr [ESP + 0x39c]
        FADDP ST(1), ST(0)
        FLD dword ptr [ESP + 0x180]
        FMUL dword ptr [ESP + 0x3a0]
        FADDP ST(1), ST(0)
        FST dword ptr [ESP + 0x2f4]
        FLD dword ptr [ESP + 0x16c]
        FMUL dword ptr [ESP + 0x398]
        FLD dword ptr [ESP + 0x178]
        FMUL dword ptr [ESP + 0x39c]
        FADDP ST(1), ST(0)
        FLD ST(1)
        FLD dword ptr [ESP + 0x184]
        FXCH ST(3)
        FCHS
        MOV ECX,dword ptr [ESP + 0x14]
        FXCH ST(3)
        FMUL dword ptr [ESP + 0x3a0]
        FADDP ST(2), ST(0)
        FLD ST(1)
        FXCH ST(2)
        FST dword ptr [ESP + 0x2f8]
        FXCH ST(2)
        FCHS
        FLD dword ptr [ESP + 0x38c]
        FSUB dword ptr [ESP + 0x3bc]
        FLD dword ptr [ESP + 0x390]
        FXCH ST(1)
        FMUL ST(4), ST(0)
        FMULP ST(5), ST(0)
        FSUB dword ptr [ESP + 0x3c0]
        FMUL ST(1), ST(0)
        FLD dword ptr [ESP + 0x394]
        FSUB dword ptr [ESP + 0x3c4]
        FMUL ST(3), ST(0)
        FXCH ST(3)
        FADDP ST(2), ST(0)
        FLD ST(5)
        FCHS
        FMULP ST(3), ST(0)
        FXCH ST(2)
        FADDP ST(3), ST(0)
        FXCH ST(1)
        FMULP ST(4), ST(0)
        FXCH ST(3)
        FADDP ST(2), ST(0)
        FLD dword ptr [ESP + 0x44]
        FADDP ST(3), ST(0)
        FXCH ST(2)
        FSTP dword ptr [ESP + 0x44]
        FLD dword ptr [ESP + 0x40]
        FADDP ST(2), ST(0)
        FXCH ST(1)
        FSTP dword ptr [ESP + 0x40]
        FLD dword ptr [ESP + 0x3c]
        FADDP ST(1), ST(0)
        FSTP dword ptr [ESP + 0x3c]
        FLD dword ptr [ESP + 0x3ec]
        FSUB dword ptr [ESP + 0x2a8]
        FSTP dword ptr [ESP + 0xb8]
        FLD dword ptr [ESP + 0x3f0]
        FSUB dword ptr [ESP + 0x2ac]
        FSTP dword ptr [ESP + 0xb4]
        FLD dword ptr [ESP + 0x3f4]
        FSUB dword ptr [ESP + 0x2b0]
        FSTP dword ptr [ESP + 0xb0]
        FLD dword ptr [ESP + 0x35c]
        FMUL dword ptr [ESP + 0x3b0]
        FLD dword ptr [ESP + 0x368]
        FMUL dword ptr [ESP + 0x3b4]
        FADDP ST(1), ST(0)
        FLD dword ptr [ESP + 0x374]
        FMUL dword ptr [ESP + 0x3b8]
        FADDP ST(1), ST(0)
        FST dword ptr [ESP + 0x2e4]
        FLD dword ptr [ESP + 0x360]
        FMUL dword ptr [ESP + 0x3b0]
        FLD dword ptr [ESP + 0x36c]
        FMUL dword ptr [ESP + 0x3b4]
        FADDP ST(1), ST(0)
        FLD dword ptr [ESP + 0x378]
        FMUL dword ptr [ESP + 0x3b8]
        FADDP ST(1), ST(0)
        FLD ST(0)
        FXCH ST(1)
        FST dword ptr [ESP + 0x2e8]
        FCHS
        FLD dword ptr [ESP + 0x364]
        FMUL dword ptr [ESP + 0x3b0]
        FLD dword ptr [ESP + 0x370]
        FMUL dword ptr [ESP + 0x3b4]
        FADDP ST(1), ST(0)
        FLD dword ptr [ESP + 0x37c]
        FMUL dword ptr [ESP + 0x3b8]
        FADDP ST(1), ST(0)
        FLD ST(0)
        FXCH ST(1)
        FST dword ptr [ESP + 0x2ec]
        FXCH ST(1)
        FCHS
        MOV EDI,dword ptr [ESP + 0x440]
        FLD dword ptr [ESP + 0x380]
        MOV EDX,dword ptr [ESP + 0x444]
        FSUB dword ptr [ESP + 0x3ec]
        FMUL ST(2), ST(0)
        FMULP ST(3), ST(0)
        FLD dword ptr [ESP + 0x384]
        FSUB dword ptr [ESP + 0x3f0]
        FLD dword ptr [ESP + 0x388]
        FXCH ST(1)
        FMUL ST(2), ST(0)
        FXCH ST(1)
        FSUB dword ptr [ESP + 0x3f4]
        FMUL ST(5), ST(0)
        FXCH ST(5)
        FADDP ST(2), ST(0)
        FLD ST(5)
        FCHS
        FMULP ST(5), ST(0)
        FXCH ST(4)
        FADDP ST(2), ST(0)
        FXCH ST(3)
        FMULP ST(4), ST(0)
        FXCH ST(3)
        FADDP ST(1), ST(0)
        FLD dword ptr [ESP + 0xb8]
        FADDP ST(2), ST(0)
        FLD dword ptr [ESP + 0xb4]
        FADDP ST(3), ST(0)
        FLD dword ptr [ESP + 0xb0]
        FADDP ST(1), ST(0)
        FLD dword ptr [ESP + 0x44]
        FSUBRP ST(2), ST(0)
        FLD dword ptr [ESP + 0x40]
        FSUBRP ST(3), ST(0)
        FLD dword ptr [ESP + 0x3c]
        FSUBRP ST(1), ST(0)
        FXCH ST(1)
        FSTP dword ptr [ESP + 0x1f4]
        FXCH ST(1)
        FSTP dword ptr [ESP + 0x1f8]
        FSTP dword ptr [ESP + 0x1fc]
        MOV EAX,dword ptr [ECX]
        PUSH dword ptr [EDX]
        PUSH dword ptr [EDI]
        LEA EDX,[ESP + 0x1fc]
        PUSH EDX
        LEA EDX,[ESP + 0x194]
        PUSH EDX
        LEA EDX,[ESP + 0x3d8]
        PUSH EDX
        LEA EDX,[ESP + 0x370]
        PUSH EDX
        LEA EDX,[ESP + 0x128]
        PUSH EDX
        LEA EDX,[ESP + 0x3cc]
        PUSH EDX
        LEA EDX,[ESP + 0x2c8]
        PUSH EDX
        LEA EDX,[ESP + 0x410]
        PUSH EDX
        LEA EDX,[ESP + 0x2b8]
        PUSH EDX
        LEA EDX,[ESP + 0x3b8]
        PUSH EDX
        LEA EDX,[ESP + 0x3b0]
        PUSH EDX
        MOV EDX,dword ptr [ESP + 0x508]
        PUSH EDX
        PUSH EBP
        PUSH ESI
        MOV EDX,dword ptr [ESP + 0x68]
        PUSH EDX
        LEA EDX,[ESP + 0x178]
        PUSH EDX
        CALL dword ptr [EAX + 0x34]
    pose_00509152:
        ADD EBX,0x1a8
        INC EBP
        MOV EAX,dword ptr [ESI + 0x1f0]
        CMP EBP,EAX
        JL pose_0050804c
        MOV EDX,dword ptr [ESP + 0x24]
        MOV ESI,dword ptr [ESP + 0x28]
        MOV ECX,dword ptr [ESP + 0x14]
        MOV EBX,dword ptr [ECX + 0x1f0]
    pose_00509179:
        ADD EDX,0x1a8
        INC ESI
        CMP ESI,EBX
        JL pose_00507fea
        MOV EBX,dword ptr [ESP + 0xc]
    pose_0050918c:
        INC EBX
        MOV EAX,dword ptr [replayPoseVehicleCount]
        MOV EAX,[EAX]
        CMP EBX,EAX
        JL pose_00507e00
        MOV EDX,dword ptr [ESP + 0x4]
    pose_0050919e:
        MOV EBP,EDX
        CMP EDX,EAX
        JL pose_00507c4d
        ADD ESP,0x4c0
        POP EBX
        POP EBP
        POP ESI
        POP EDI
        RET 0x4
    pose_005091b5:
        CMP EDI,dword ptr [EAX + ESI*0x8 + 0x4]
        JZ pose_00507e76
        JMP pose_00507e6c
    pose_005091c4:
        CMP EDI,dword ptr [EAX + EBX*0x8 + 0x4]
        JZ pose_00507cca
        JMP pose_00507cc0
    pose_005091d3:
        MOV dword ptr [ESP + 0x24],EDX
        JMP pose_00507205
    pose_005091dc:
        CMP EDI,dword ptr [EAX + ESI*0x8 + 0x4]
        JZ pose_00506783
        JMP pose_00506779
    pose_005091eb:
        FSTP ST(1)
        FSTP ST(1)
        FSTP ST(0)
        JMP pose_00507014
    pose_005091f6:
        FSTP ST(0)
        ADD ESP,0x4c0
        POP EBX
        POP EBP
        POP ESI
        POP EDI
        RET 0x4
