//Exact native00778274 camera inverse; donor809f75b5..., no donor code calls.
    //00778274 57
    PUSH EDI
    //00778275 83ec48
    SUB ESP, 0X48
    //00778278 8b7c2450
    MOV EDI, dword ptr [ESP + 0X50]
    //0077827c 8b0d0c569b00
    MOV ECX,dword ptr [particleSettingsDriverCell]
    MOV ECX,dword ptr [ECX]
    //00778282 8b01
    MOV EAX, dword ptr [ECX]
    //00778284 57
    PUSH EDI
    //00778285 ff9010010000
    CALL dword ptr [EAX + 0X110]
    //0077828b d94710
    FLD dword ptr [EDI + 0X10]
    //0077828e d907
    FLD dword ptr [EDI]
    //00778290 d8c9
    FMUL ST(0), ST(1)
    //00778292 d9542430
    FST dword ptr [ESP + 0X30]
    //00778296 d94704
    FLD dword ptr [EDI + 4]
    //00778299 d9c0
    FLD ST(0)
    //0077829b d84f14
    FMUL dword ptr [EDI + 0X14]
    //0077829e d9542434
    FST dword ptr [ESP + 0X34]
    //007782a2 d9470c
    FLD dword ptr [EDI + 0XC]
    //007782a5 d9c0
    FLD ST(0)
    //007782a7 d84f1c
    FMUL dword ptr [EDI + 0X1C]
    //007782aa d9542438
    FST dword ptr [ESP + 0X38]
    //007782ae d94720
    FLD dword ptr [EDI + 0X20]
    //007782b1 decd
    FMULP ST(5), ST(0)
    //007782b3 d94718
    FLD dword ptr [EDI + 0X18]
    //007782b6 d9c0
    FLD ST(0)
    //007782b8 decc
    FMULP ST(4), ST(0)
    //007782ba d9cb
    FXCH ST(3)
    //007782bc dec5
    FADDP ST(5), ST(0)
    //007782be d94708
    FLD dword ptr [EDI + 8]
    //007782c1 d9c0
    FLD ST(0)
    //007782c3 deca
    FMULP ST(2), ST(0)
    //007782c5 d9c9
    FXCH ST(1)
    //007782c7 dec5
    FADDP ST(5), ST(0)
    //007782c9 d8cd
    FMUL ST(0), ST(5)
    //007782cb deca
    FMULP ST(2), ST(0)
    //007782cd d9c9
    FXCH ST(1)
    //007782cf deeb
    FSUBP ST(3), ST(0)
    //007782d1 d9c1
    FLD ST(1)
    //007782d3 dec9
    FMULP ST(1), ST(0)
    //007782d5 d94720
    FLD dword ptr [EDI + 0X20]
    //007782d8 dcc9
    FMUL ST(1), ST(0)
    //007782da d9c9
    FXCH ST(1)
    //007782dc deeb
    FSUBP ST(3), ST(0)
    //007782de d94714
    FLD dword ptr [EDI + 0X14]
    //007782e1 d9c0
    FLD ST(0)
    //007782e3 d9c5
    FLD ST(5)
    //007782e5 d9471c
    FLD dword ptr [EDI + 0X1C]
    //007782e8 dcca
    FMUL ST(2), ST(0)
    //007782ea d9c9
    FXCH ST(1)
    //007782ec d8cc
    FMUL ST(0), ST(4)
    //007782ee d9ca
    FXCH ST(2)
    //007782f0 d80f
    FMUL dword ptr [EDI]
    //007782f2 deee
    FSUBP ST(6), ST(0)
    //007782f4 d9c0
    FLD ST(0)
    //007782f6 d8cb
    FMUL ST(0), ST(3)
    //007782f8 deea
    FSUBP ST(2), ST(0)
    //007782fa d9c9
    FXCH ST(1)
    //007782fc d8f5
    FDIV ST(0), ST(5)
    //007782fe d954243c
    FST dword ptr [ESP + 0X3C]
    //00778302 d9cc
    FXCH ST(4)
    //00778304 d9e0
    FCHS 
    //00778306 d9cc
    FXCH ST(4)
    //00778308 d91c24
    FSTP dword ptr [ESP]
    //0077830b d9ca
    FXCH ST(2)
    //0077830d dccb
    FMUL ST(3), ST(0)
    //0077830f d94708
    FLD dword ptr [EDI + 8]
    //00778312 dccb
    FMUL ST(3), ST(0)
    //00778314 d9cb
    FXCH ST(3)
    //00778316 dec4
    FADDP ST(4), ST(0)
    //00778318 d9cb
    FXCH ST(3)
    //0077831a d8f4
    FDIV ST(0), ST(4)
    //0077831c d9ca
    FXCH ST(2)
    //0077831e dccd
    FMUL ST(5), ST(0)
    //00778320 d9ca
    FXCH ST(2)
    //00778322 d9542440
    FST dword ptr [ESP + 0X40]
    //00778326 8b0424
    MOV EAX, dword ptr [ESP]
    //00778329 d95c2404
    FSTP dword ptr [ESP + 4]
    //0077832d 8b542404
    MOV EDX, dword ptr [ESP + 4]
    //00778331 d9442434
    FLD dword ptr [ESP + 0X34]
    //00778335 dee5
    FSUBRP ST(5), ST(0)
    //00778337 d9cb
    FXCH ST(3)
    //00778339 dcfc
    FDIV ST(4), ST(0)
    //0077833b d9cc
    FXCH ST(4)
    //0077833d d9542434
    FST dword ptr [ESP + 0X34]
    //00778341 d95c2408
    FSTP dword ptr [ESP + 8]
    //00778345 d9470c
    FLD dword ptr [EDI + 0XC]
    //00778348 d9c0
    FLD ST(0)
    //0077834a d9e0
    FCHS 
    //0077834c d8cb
    FMUL ST(0), ST(3)
    //0077834e 8b4c2408
    MOV ECX, dword ptr [ESP + 8]
    //00778352 d94718
    FLD dword ptr [EDI + 0X18]
    //00778355 d9c0
    FLD ST(0)
    //00778357 d8ce
    FMUL ST(0), ST(6)
    //00778359 dec2
    FADDP ST(2), ST(0)
    //0077835b d9c9
    FXCH ST(1)
    //0077835d d8f6
    FDIV ST(0), ST(6)
    //0077835f d9c1
    FLD ST(1)
    //00778361 d9c9
    FXCH ST(1)
    //00778363 d9542444
    FST dword ptr [ESP + 0X44]
    //00778367 d9c9
    FXCH ST(1)
    //00778369 d8cc
    FMUL ST(0), ST(4)
    //0077836b d9cb
    FXCH ST(3)
    //0077836d dccc
    FMUL ST(4), ST(0)
    //0077836f d9c9
    FXCH ST(1)
    //00778371 d95c240c
    FSTP dword ptr [ESP + 0XC]
    //00778375 d907
    FLD dword ptr [EDI]
    //00778377 dccd
    FMUL ST(5), ST(0)
    //00778379 d9cb
    FXCH ST(3)
    //0077837b deed
    FSUBP ST(5), ST(0)
    //0077837d d9cc
    FXCH ST(4)
    //0077837f d8f6
    FDIV ST(0), ST(6)
    //00778381 d9542410
    FST dword ptr [ESP + 0X10]
    //00778385 d9ca
    FXCH ST(2)
    //00778387 d9e0
    FCHS 
    //00778389 dccd
    FMUL ST(5), ST(0)
    //0077838b d9cb
    FXCH ST(3)
    //0077838d dec5
    FADDP ST(5), ST(0)
    //0077838f d9cc
    FXCH ST(4)
    //00778391 d8f5
    FDIV ST(0), ST(5)
    //00778393 d9c9
    FXCH ST(1)
    //00778395 d9e0
    FCHS 
    //00778397 d9c9
    FXCH ST(1)
    //00778399 d9542414
    FST dword ptr [ESP + 0X14]
    //0077839d d9e0
    FCHS 
    //0077839f d94710
    FLD dword ptr [EDI + 0X10]
    //007783a2 d8cd
    FMUL ST(0), ST(5)
    //007783a4 d9442438
    FLD dword ptr [ESP + 0X38]
    //007783a8 dee1
    FSUBRP ST(1), ST(0)
    //007783aa d8f6
    FDIV ST(0), ST(6)
    //007783ac d9542418
    FST dword ptr [ESP + 0X18]
    //007783b0 d9e0
    FCHS 
    //007783b2 d9cb
    FXCH ST(3)
    //007783b4 d84f1c
    FMUL dword ptr [EDI + 0X1C]
    //007783b7 d94704
    FLD dword ptr [EDI + 4]
    //007783ba dcce
    FMUL ST(6), ST(0)
    //007783bc d9ce
    FXCH ST(6)
    //007783be dec1
    FADDP ST(1), ST(0)
    //007783c0 d8f6
    FDIV ST(0), ST(6)
    //007783c2 d954241c
    FST dword ptr [ESP + 0X1C]
    //007783c6 d9cd
    FXCH ST(5)
    //007783c8 decc
    FMULP ST(4), ST(0)
    //007783ca d9cc
    FXCH ST(4)
    //007783cc d9e0
    FCHS 
    //007783ce d9442430
    FLD dword ptr [ESP + 0X30]
    //007783d2 dee4
    FSUBRP ST(4), ST(0)
    //007783d4 d9cd
    FXCH ST(5)
    //007783d6 defb
    FDIVP ST(3), ST(0)
    //007783d8 d9ca
    FXCH ST(2)
    //007783da d9542420
    FST dword ptr [ESP + 0X20]
    //007783de d9e0
    FCHS 
    //007783e0 d944243c
    FLD dword ptr [ESP + 0X3C]
    //007783e4 d9e0
    FCHS 
    //007783e6 d84f24
    FMUL dword ptr [EDI + 0X24]
    //007783e9 d9442444
    FLD dword ptr [ESP + 0X44]
    //007783ed d9e0
    FCHS 
    //007783ef d84f28
    FMUL dword ptr [EDI + 0X28]
    //007783f2 dec1
    FADDP ST(1), ST(0)
    //007783f4 d9ca
    FXCH ST(2)
    //007783f6 d84f2c
    FMUL dword ptr [EDI + 0X2C]
    //007783f9 dec2
    FADDP ST(2), ST(0)
    //007783fb d9c9
    FXCH ST(1)
    //007783fd d95c2424
    FSTP dword ptr [ESP + 0X24]
    //00778401 d9442440
    FLD dword ptr [ESP + 0X40]
    //00778405 d9e0
    FCHS 
    //00778407 d84f24
    FMUL dword ptr [EDI + 0X24]
    //0077840a d9ca
    FXCH ST(2)
    //0077840c d84f28
    FMUL dword ptr [EDI + 0X28]
    //0077840f dec2
    FADDP ST(2), ST(0)
    //00778411 d9cb
    FXCH ST(3)
    //00778413 d84f2c
    FMUL dword ptr [EDI + 0X2C]
    //00778416 dec1
    FADDP ST(1), ST(0)
    //00778418 d95c2428
    FSTP dword ptr [ESP + 0X28]
    //0077841c d9442434
    FLD dword ptr [ESP + 0X34]
    //00778420 d9e0
    FCHS 
    //00778422 d84f24
    FMUL dword ptr [EDI + 0X24]
    //00778425 d9c9
    FXCH ST(1)
    //00778427 d84f28
    FMUL dword ptr [EDI + 0X28]
    //0077842a dec1
    FADDP ST(1), ST(0)
    //0077842c d9c9
    FXCH ST(1)
    //0077842e d84f2c
    FMUL dword ptr [EDI + 0X2C]
    //00778431 dec1
    FADDP ST(1), ST(0)
    //00778433 d95c242c
    FSTP dword ptr [ESP + 0X2C]
    //00778437 8907
    MOV dword ptr [EDI], EAX
    //00778439 8b44240c
    MOV EAX, dword ptr [ESP + 0XC]
    //0077843d 895704
    MOV dword ptr [EDI + 4], EDX
    //00778440 894f08
    MOV dword ptr [EDI + 8], ECX
    //00778443 89470c
    MOV dword ptr [EDI + 0XC], EAX
    //00778446 8b442410
    MOV EAX, dword ptr [ESP + 0X10]
    //0077844a 894710
    MOV dword ptr [EDI + 0X10], EAX
    //0077844d 8b442414
    MOV EAX, dword ptr [ESP + 0X14]
    //00778451 894714
    MOV dword ptr [EDI + 0X14], EAX
    //00778454 8b442418
    MOV EAX, dword ptr [ESP + 0X18]
    //00778458 894718
    MOV dword ptr [EDI + 0X18], EAX
    //0077845b 8b44241c
    MOV EAX, dword ptr [ESP + 0X1C]
    //0077845f 89471c
    MOV dword ptr [EDI + 0X1C], EAX
    //00778462 8b442420
    MOV EAX, dword ptr [ESP + 0X20]
    //00778466 894720
    MOV dword ptr [EDI + 0X20], EAX
    //00778469 8b442424
    MOV EAX, dword ptr [ESP + 0X24]
    //0077846d 894724
    MOV dword ptr [EDI + 0X24], EAX
    //00778470 8b442428
    MOV EAX, dword ptr [ESP + 0X28]
    //00778474 894728
    MOV dword ptr [EDI + 0X28], EAX
    //00778477 8b44242c
    MOV EAX, dword ptr [ESP + 0X2C]
    //0077847b 89472c
    MOV dword ptr [EDI + 0X2C], EAX
    //0077847e 83c448
    ADD ESP, 0X48
    //00778481 5f
    POP EDI
    //00778482 c20400
    RET 4
