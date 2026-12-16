//Native 0071eed4 from output/garage_legacy_bparser_and_texture_script; complete source body and original ownership.
script_0071eed4:
    CMP dword ptr [ECX + 0x14],0x0
script_0071eed8:
    JLE script_0071eedd
script_0071eeda:
    XOR EAX,EAX
script_0071eedc:
    RET
script_0071eedd:
    MOVZX EAX,byte ptr [ECX + 0x20]
script_0071eee1:
    RET
