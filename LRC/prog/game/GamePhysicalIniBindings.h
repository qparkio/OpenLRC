#pragma once
#include "recovery/foundation_ini.h"

namespace lrc::game {
// The native stack reservation is 0x28. Its address is an identity key for
// the owning Engine parser; the semantic IniReader is never placed over it.
// Native source callers pass this key only to the concrete ABI leaves below.
class PhysicalIniBorrow {
public:
    explicit PhysicalIniBorrow(foundation::IniReader&);
    ~PhysicalIniBorrow();
    PhysicalIniBorrow(const PhysicalIniBorrow&) = delete;
    PhysicalIniBorrow& operator=(const PhysicalIniBorrow&) = delete;
    void* NativeAddress() const noexcept { return address_; }
private:
    void* address_;
};
void* __fastcall ConstructPhysicalIni(void*); //00797934,no stack argument
void* __fastcall ConstructPhysicalIniFile(void*,void*,const char* filename,
    const char* section); //00797bd8,RET08; section may be null
void __fastcall DestroyPhysicalIni(void*); //00797dc0,no stack argument
void __fastcall ClearPhysicalIni(void*); //007984dc
std::uint8_t __fastcall LoadPhysicalIniFile(void*,void*,const char*,std::uint8_t); //00798168,RET08
void __fastcall LoadPhysicalIniIncludes(void*); //00797f8c
const foundation::IniSection* __fastcall PhysicalIniSelectedSection(const void*); //007991cc
std::uint8_t __fastcall LoadPhysicalIniText(void*,void*,const char*,std::uint8_t); //00798720,RET08
std::uint8_t __fastcall SelectPhysicalIniSection(void*,void*,const char*); //007990a8,RET04
std::uint8_t __fastcall LoadAndSelectPhysicalIni(void*,void*,const char*,const char*); //00799114,RET08
const char* __fastcall PhysicalIniString(const void*,void*,const char*,const char*); //007991b4,RET08
const char* __fastcall PhysicalIniSectionString(const foundation::IniSection*,void*,
    const char*,const char*); //00799358,RET08
foundation::Vector2* __fastcall PhysicalIniSectionPoint2(const foundation::IniSection*,void*,
    foundation::Vector2*,const char*,const foundation::Vector2*); //0079999c,RET0c
foundation::Vector3* __fastcall PhysicalIniSectionPoint3(const foundation::IniSection*,void*,
    foundation::Vector3*,const char*,const foundation::Vector3*); //00797328,RET0c
foundation::Vector4* __fastcall PhysicalIniSectionPoint4(const foundation::IniSection*,void*,
    foundation::Vector4*,const char*,const foundation::Vector4*); //00797620,RET0c
// Original bool getters return a full EAX integer, including the unmodified
// fallback. Native camera/physics callers test EAX, not just AL.
std::int32_t __fastcall PhysicalIniSectionBool(const foundation::IniSection*,void*,
    const char*,std::int32_t); //0079939c,RET08
double __fastcall PhysicalIniSectionReal(const foundation::IniSection*,void*,
    const char*,float); //007994f8,RET08,live double ST0
std::int32_t __fastcall PhysicalIniBool(const void*,void*,const char*,std::int32_t); //00799384,RET08
std::int32_t __fastcall PhysicalIniInt(const void*,void*,const char*,std::int32_t); //00799490,RET08
double __fastcall PhysicalIniReal(const void*,void*,const char*,float); //007994e0,RET08,live double ST0
foundation::Color32* __fastcall PhysicalIniColor(const void*,void*,foundation::Color32*,
    const char*,std::uint32_t); //00799834,RET0c,hidden output first
foundation::Vector2* __fastcall PhysicalIniPoint2(const void*,void*,foundation::Vector2*,
    const char*,const foundation::Vector2*); //0079997c,RET0c
foundation::Vector3* __fastcall PhysicalIniPoint3(const void*,void*,foundation::Vector3*,
    const char*,const foundation::Vector3*); //00799c80,RET0c
foundation::Vector4* __fastcall PhysicalIniColor4(const void*,void*,foundation::Vector4*,
    const char*,const foundation::Vector4*); //00799ca0,RET0c; direct Point4 alias
}
