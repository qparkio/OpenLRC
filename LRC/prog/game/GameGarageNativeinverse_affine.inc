// Complete inverse_affine, source: recovery/native/output/garage_save_and_world_dependencies/function_0045f99c.asm.txt.
// Relocated by recovery/native/garage_rasterizer_source.py; no calls into the EXE.
    native_00460893:
        FLD dword ptr [EBP - 0x1ec]
    native_00460899:
        FLD dword ptr [EBP - 0x1e8]
    native_0046089f:
        FLD ST(1)
    native_004608a1:
        FLD dword ptr [EBP - 0x1f8]
    native_004608a7:
        FMUL st(0), ST(2)
    native_004608a9:
        FST dword ptr [EBP + -0x30]
    native_004608ac:
        FLD dword ptr [EBP - 0x1f4]
    native_004608b2:
        FLD ST(0)
    native_004608b4:
        FMUL dword ptr [EBP - 0x1e4]
    native_004608ba:
        FST dword ptr [EBP + -0x2c]
    native_004608bd:
        FXCH ST(3)
    native_004608bf:
        FMUL dword ptr [EBP - 0x1dc]
    native_004608c5:
        FST dword ptr [EBP + -0x28]
    native_004608c8:
        FLD dword ptr [EBP - 0x1d8]
    native_004608ce:
        FMULP ST(3), ST(0)
    native_004608d0:
        FLD dword ptr [EBP - 0x1e0]
    native_004608d6:
        FLD ST(0)
    native_004608d8:
        FMULP ST(5), ST(0)
    native_004608da:
        FXCH ST(4)
    native_004608dc:
        FADDP ST(3), ST(0)
    native_004608de:
        FLD dword ptr [EBP - 0x1f0]
    native_004608e4:
        FLD ST(0)
    native_004608e6:
        FMULP ST(2), ST(0)
    native_004608e8:
        FXCH ST(1)
    native_004608ea:
        FADDP ST(3), ST(0)
    native_004608ec:
        FMUL st(0), ST(4)
    native_004608ee:
        FMULP ST(3), ST(0)
    native_004608f0:
        FXCH ST(2)
    native_004608f2:
        FSUBP ST(1), ST(0)
    native_004608f4:
        FLD ST(1)
    native_004608f6:
        FMULP ST(4), ST(0)
    native_004608f8:
        FLD ST(2)
    native_004608fa:
        FLD dword ptr [EBP - 0x1d8]
    native_00460900:
        FMUL ST(5), ST(0)
    native_00460902:
        FXCH ST(5)
    native_00460904:
        FSUBP ST(2), ST(0)
    native_00460906:
        FLD dword ptr [EBP - 0x1e4]
    native_0046090c:
        FLD ST(0)
    native_0046090e:
        FXCH ST(2)
    native_00460910:
        FMUL st(0), ST(6)
    native_00460912:
        FLD dword ptr [EBP - 0x1dc]
    native_00460918:
        FMUL ST(3), ST(0)
    native_0046091a:
        FXCH ST(5)
    native_0046091c:
        FCHS
    native_0046091e:
        FXCH ST(3)
    native_00460920:
        FMUL dword ptr [EBP - 0x1f8]
    native_00460926:
        FSUBP ST(4), ST(0)
    native_00460928:
        FLD ST(4)
    native_0046092a:
        FMUL st(0), ST(2)
    native_0046092c:
        FSUBP ST(1), ST(0)
    native_0046092e:
        FDIV st(0), ST(3)
    native_00460930:
        FST dword ptr [EBP + -0x24]
    native_00460933:
        FXCH ST(2)
    native_00460935:
        FMUL st(0), ST(6)
    native_00460937:
        FXCH ST(2)
    native_00460939:
        FSTP dword ptr [EBP - 0x318]
    native_0046093f:
        FLD dword ptr [EBP - 0x1f0]
    native_00460945:
        FMUL ST(4), ST(0)
    native_00460947:
        FXCH ST(4)
    native_00460949:
        FADDP ST(2), ST(0)
    native_0046094b:
        FXCH ST(1)
    native_0046094d:
        FDIV st(0), ST(2)
    native_0046094f:
        FXCH ST(3)
    native_00460951:
        FMUL ST(4), ST(0)
    native_00460953:
        FXCH ST(3)
    native_00460955:
        FST dword ptr [EBP + -0x20]
    native_00460958:
        FSTP dword ptr [EBP - 0x314]
    native_0046095e:
        FLD dword ptr [EBP + -0x2c]
    native_00460961:
        FSUBRP ST(4), ST(0)
    native_00460963:
        FXCH ST(1)
    native_00460965:
        FDIV ST(3), ST(0)
    native_00460967:
        FXCH ST(3)
    native_00460969:
        FST dword ptr [EBP + -0x2c]
    native_0046096c:
        FSTP dword ptr [EBP - 0x310]
    native_00460972:
        FLD dword ptr [EBP - 0x1ec]
    native_00460978:
        FLD ST(0)
    native_0046097a:
        FCHS
    native_0046097c:
        FMUL st(0), ST(5)
    native_0046097e:
        FLD dword ptr [EBP - 0x1e0]
    native_00460984:
        FLD ST(0)
    native_00460986:
        FMUL st(0), ST(4)
    native_00460988:
        FADDP ST(2), ST(0)
    native_0046098a:
        FXCH ST(1)
    native_0046098c:
        FDIV st(0), ST(5)
    native_0046098e:
        FLD ST(1)
    native_00460990:
        FMUL st(0), ST(5)
    native_00460992:
        FXCH ST(1)
    native_00460994:
        FST dword ptr [EBP + -0x1c]
    native_00460997:
        FXCH ST(3)
    native_00460999:
        FMUL ST(5), ST(0)
    native_0046099b:
        FXCH ST(3)
    native_0046099d:
        FSTP dword ptr [EBP - 0x30c]
    native_004609a3:
        FLD dword ptr [EBP - 0x1f8]
    native_004609a9:
        FMUL ST(7), ST(0)
    native_004609ab:
        FXCH ST(1)
    native_004609ad:
        FSUBP ST(7), ST(0)
    native_004609af:
        FXCH ST(5)
    native_004609b1:
        FDIV ST(6), ST(0)
    native_004609b3:
        FXCH ST(6)
    native_004609b5:
        FST dword ptr [EBP - 0x308]
    native_004609bb:
        FXCH ST(5)
    native_004609bd:
        FCHS
    native_004609bf:
        FMUL ST(3), ST(0)
    native_004609c1:
        FXCH ST(4)
    native_004609c3:
        FADDP ST(3), ST(0)
    native_004609c5:
        FXCH ST(2)
    native_004609c7:
        FDIV st(0), ST(5)
    native_004609c9:
        FST dword ptr [EBP - 0x304]
    native_004609cf:
        FLD dword ptr [EBP - 0x1e8]
    native_004609d5:
        FMUL st(0), ST(3)
    native_004609d7:
        FLD dword ptr [EBP + -0x28]
    native_004609da:
        FSUBRP ST(1), ST(0)
    native_004609dc:
        FDIV st(0), ST(6)
    native_004609de:
        FST dword ptr [EBP - 0x300]
    native_004609e4:
        FXCH ST(4)
    native_004609e6:
        FMUL dword ptr [EBP - 0x1dc]
    native_004609ec:
        FLD dword ptr [EBP - 0x1f4]
    native_004609f2:
        FMUL ST(4), ST(0)
    native_004609f4:
        FXCH ST(4)
    native_004609f6:
        FADDP ST(1), ST(0)
    native_004609f8:
        FDIV st(0), ST(6)
    native_004609fa:
        FXCH ST(3)
    native_004609fc:
        FMULP ST(2), ST(0)
    native_004609fe:
        FXCH ST(2)
    native_00460a00:
        FST dword ptr [EBP - 0x2fc]
    native_00460a06:
        FLD dword ptr [EBP + -0x30]
    native_00460a09:
        FSUBRP ST(2), ST(0)
    native_00460a0b:
        FXCH ST(5)
    native_00460a0d:
        FDIVP ST(1), ST(0)
    native_00460a0f:
        FST dword ptr [EBP - 0x2f8]
    native_00460a15:
        FLD dword ptr [EBP - 0x1d0]
    native_00460a1b:
        FLD dword ptr [EBP + -0x24]
    native_00460a1e:
        FCHS
    native_00460a20:
        FXCH ST(1)
    native_00460a22:
        FMUL ST(5), ST(0)
    native_00460a24:
        FXCH ST(1)
    native_00460a26:
        FMUL dword ptr [EBP - 0x1d4]
    native_00460a2c:
        FLD dword ptr [EBP + -0x1c]
    native_00460a2f:
        FMUL st(0), ST(2)
    native_00460a31:
        FSUBP ST(1), ST(0)
    native_00460a33:
        FXCH ST(3)
    native_00460a35:
        FMULP ST(1), ST(0)
    native_00460a37:
        FLD dword ptr [EBP - 0x1cc]
    native_00460a3d:
        FMUL ST(4), ST(0)
    native_00460a3f:
        FXCH ST(4)
    native_00460a41:
        FSUBP ST(3), ST(0)
    native_00460a43:
        FXCH ST(2)
    native_00460a45:
        FSTP dword ptr [EBP - 0x2f4]
    native_00460a4b:
        FXCH ST(2)
    native_00460a4d:
        FMUL ST(4), ST(0)
    native_00460a4f:
        FMULP ST(2), ST(0)
    native_00460a51:
        FLD dword ptr [EBP + -0x20]
    native_00460a54:
        FCHS
    native_00460a56:
        FMUL dword ptr [EBP - 0x1d4]
    native_00460a5c:
        FSUBRP ST(3), ST(0)
    native_00460a5e:
        FXCH ST(3)
    native_00460a60:
        FSUBP ST(2), ST(0)
    native_00460a62:
        FXCH ST(1)
    native_00460a64:
        FSTP dword ptr [EBP - 0x2f0]
    native_00460a6a:
        FLD dword ptr [EBP + -0x2c]
    native_00460a6d:
        FCHS
    native_00460a6f:
        FMUL dword ptr [EBP - 0x1d4]
    native_00460a75:
        FSUBRP ST(2), ST(0)
    native_00460a77:
        FSUBP ST(1), ST(0)
    native_00460a79:
        FSTP dword ptr [EBP - 0x2ec]
