// Native 0041e510, source-only transcription from output/garage_preparation_native_owners.
native_0041e510:
    PUSH EDI
native_0041e511:
    PUSH EBX
native_0041e512:
    MOV EBX,ECX
native_0041e514:
    MOV EDI,dword ptr [ESP + 0xc]
native_0041e518:
    TEST EDI,EDI
native_0041e51a:
    JL native_0041e544
native_0041e51c:
    CMP EDI,dword ptr [EBX + 0x84]
native_0041e522:
    JGE native_0041e544
native_0041e524:
    PUSH EDI
native_0041e525:
    MOV ECX,EBX
native_0041e527:
    CALL factoryVisualUpdateNode
native_0041e52c:
    LEA EAX,[EDI + EDI*0x4]
native_0041e52f:
    ADD EAX,EAX
native_0041e531:
    ADD EAX,EAX
native_0041e533:
    ADD EAX,EAX
native_0041e535:
    ADD EAX,EAX
native_0041e537:
    ADD EAX,EAX
native_0041e539:
    ADD EAX,dword ptr [EBX + 0x88]
native_0041e53f:
    POP EBX
native_0041e540:
    POP EDI
native_0041e541:
    RET 0x4
native_0041e544:
    MOV EAX,lrcFactoryVisualIdentity
native_0041e549:
    POP EBX
native_0041e54a:
    POP EDI
native_0041e54b:
    RET 0x4
