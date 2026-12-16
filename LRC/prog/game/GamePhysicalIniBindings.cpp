#include "GamePhysicalIniBindings.h"
#include "GameVehicleFactory.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameIniFiles.h"
#include "integration/GameLuaStrings.h"
#include "integration/GameState.h"
#include <cstring>
#include <cstdlib>
#include <memory>
#include <stdexcept>
#include <unordered_map>

namespace lrc::game {
namespace {
template<std::size_t Count> bool SectionVector(const foundation::IniSection* section,
    const char* key,float (&parts)[Count]) {
    const char* value=PhysicalIniSectionString(section,nullptr,key,nullptr);
    if(!value)return false;
    GameLuaString text(value); //original temporary String and its captured allocator
    std::size_t used=0;
    for(std::int32_t at=0;at<text.value.count-1;++at) {
        if(text.value.characters[at]!=',')continue;
        text.value.characters[at]=0;
        parts[used++]=static_cast<float>(std::strtod(text.CStr(),nullptr));
        if(used==Count)return true; //original ignores additional components
        const auto remaining=text.value.count-at-1;
        if(remaining>0)std::memmove(text.value.characters,text.value.characters+at+1,remaining);
        text.value.count=remaining;at=-1;
    }
    parts[used++]=static_cast<float>(std::strtod(text.CStr(),nullptr));
    return used==Count; //short vectors use the complete fallback
}
}
foundation::Vector3* __fastcall PhysicalIniSectionPoint3(const foundation::IniSection* section,
    void*,foundation::Vector3* output,const char* key,const foundation::Vector3* fallback) {
    float parts[3];
    *output=SectionVector(section,key,parts)?foundation::Vector3{parts[0],parts[1],parts[2]}:*fallback;
    return output;
}
foundation::Vector4* __fastcall PhysicalIniSectionPoint4(const foundation::IniSection* section,
    void*,foundation::Vector4* output,const char* key,const foundation::Vector4* fallback) {
    float parts[4];
    *output=SectionVector(section,key,parts)?foundation::Vector4{parts[0],parts[1],parts[2],parts[3]}:*fallback;
    return output;
}
foundation::Vector2* __fastcall PhysicalIniSectionPoint2(const foundation::IniSection* section,
    void*,foundation::Vector2* output,const char* key,const foundation::Vector2* fallback) {
    //0079999c splits a captured native String at commas and uses strtod.
    //Missing components use the pair fallback; present nonnumeric components
    //convert to0. Extra components are ignored after the second conversion.
    const char* value=PhysicalIniSectionString(section,nullptr,key,nullptr);
    if(!value){*output=*fallback;return output;}
    GameLuaString text(value); //same String allocator009b6a34 and native Tab header
    float parts[2];std::int32_t used=0;
    for(std::int32_t at=0;at<text.value.count-1;++at) {
        if(text.value.characters[at]!=',')continue;
        text.value.characters[at]=0;
        parts[used++]=static_cast<float>(std::strtod(text.CStr(),nullptr));
        if(used==2){*output={parts[0],parts[1]};return output;}
        const auto remaining=text.value.count-at-1;
        if(remaining>0)std::memmove(text.value.characters,text.value.characters+at+1,remaining);
        text.value.count=remaining;at=-1;
    }
    parts[used++]=static_cast<float>(std::strtod(text.CStr(),nullptr));
    *output=used<2?*fallback:foundation::Vector2{parts[0],parts[1]};
    return output;
}
namespace {
struct IniOwner {
    std::unique_ptr<foundation::IniReader> storage;
    foundation::IniReader* parser;
    std::uint32_t borrows;
};
std::unordered_map<const void*,IniOwner> nativeParsers;

foundation::IniReader& parser(const void* address) {
    const auto at=nativeParsers.find(address);
    if(at!=nativeParsers.end()) return *at->second.parser;
    auto& factory=GameVehicleFactory::Required();
    //00930c54 lazy owner and00930c5c embedded reader both resolve to this
    //exact factory identity. Activation does not load or copy its parser.
    if(address==&factory || address==&raceVinyls.get<std::uint32_t, 0x44>()
        || address==&raceVinyls.get<std::uint32_t, 0x4c>())
        return factory.PhysicsConfiguration();
    throw std::logic_error("Physical native INI address has no Engine parser owner");
}
unsigned char lower(unsigned char value) {
    return value>='A' && value<='Z' ? static_cast<unsigned char>(value+('a'-'A')) : value;
}
bool sameKey(const char* first,const char* second) {
    if(!first || !second) return first==second;
    while(*first && *second) {
        if(lower(static_cast<unsigned char>(*first++))!=lower(static_cast<unsigned char>(*second++))) return false;
    }
    return *first==*second;
}
}
PhysicalIniBorrow::PhysicalIniBorrow(foundation::IniReader& value) : address_(&value) {
    auto at=nativeParsers.find(address_);
    if(at!=nativeParsers.end()) {
        if(at->second.parser!=&value || at->second.storage)
            throw std::logic_error("Physical INI identity is already owned");
        ++at->second.borrows;
    } else nativeParsers.emplace(address_,IniOwner{nullptr,&value,1});
}
PhysicalIniBorrow::~PhysicalIniBorrow() {
    auto at=nativeParsers.find(address_);
    if(--at->second.borrows==0) nativeParsers.erase(at);
}
void* __fastcall ConstructPhysicalIni(void* address) {
    auto value=std::make_unique<foundation::IniReader>();
    auto* raw=value.get();
    const auto added=nativeParsers.emplace(address,IniOwner{std::move(value),raw,0});
    if(!added.second) throw std::logic_error("Physical native INI storage is already constructed");
    return address;
}
void __fastcall DestroyPhysicalIni(void* address) {
    auto at=nativeParsers.find(address);
    if(at==nativeParsers.end() || !at->second.storage)
        throw std::logic_error("Physical native INI destructor has no owning construction");
    nativeParsers.erase(at); //Engine destructor owns every parsed section and entry
}
void* __fastcall ConstructPhysicalIniFile(void* address,void*,const char* filename,
    const char* section) {
    ConstructPhysicalIni(address);
    try {
        GameIniFiles files(GameFoundationBridge::Required().Files());
        //00797bd8 constructs the reader before00797d20 loads the file and
        //selects the supplied section. A null section is not a clear flag.
        parser(address).LoadFileAndSelect(filename,section,files);
    } catch(...) {
        DestroyPhysicalIni(address);
        throw;
    }
    return address;
}
void __fastcall ClearPhysicalIni(void* address) { parser(address).Clear(); } //007984dc
std::uint8_t __fastcall LoadPhysicalIniFile(void* address,void*,const char* name,std::uint8_t clear) { //00798168,RET08
    GameIniFiles files(GameFoundationBridge::Required().Files());
    return parser(address).LoadFile(name,files,clear!=0);
}
void __fastcall LoadPhysicalIniIncludes(void* address) { //00797f8c
    GameIniFiles files(GameFoundationBridge::Required().Files());
    parser(address).LoadIncludes(files);
}
const foundation::IniSection* __fastcall PhysicalIniSelectedSection(const void* address) { //007991cc
    static const foundation::IniSection emptySection;
    auto& reader=parser(address);
    const auto selected=reader.SelectedSection();
    return selected>=0 && static_cast<std::size_t>(selected)<reader.Sections().size()
        ? &reader.Sections()[selected] : &emptySection;
}
std::uint8_t __fastcall LoadPhysicalIniText(void* address,void*,const char* text,std::uint8_t clear) {
    return parser(address).LoadText(text,clear!=0);
}
std::uint8_t __fastcall SelectPhysicalIniSection(void* address,void*,const char* name) {
    return parser(address).SelectSection(name);
}
std::uint8_t __fastcall LoadAndSelectPhysicalIni(void* address,void*,const char* text,const char* name) {
    return parser(address).LoadTextAndSelect(text,name);
}
const char* __fastcall PhysicalIniString(const void* address,void*,const char* name,const char* fallback) {
    return parser(address).GetString(name,fallback);
}
const char* __fastcall PhysicalIniSectionString(const foundation::IniSection* section,void*,
    const char* name,const char* fallback) {
    if(!name) return fallback;
    for(const auto& entry:section->entries)
        if(sameKey(entry.name.c_str(),name)) return entry.value.c_str();
    return fallback;
}
std::int32_t __fastcall PhysicalIniBool(const void* address,void*,const char* name,std::int32_t fallback) {
    // 00799384 obtains the selected section and forwards the full fallback
    // to 0079939c. A byte/bool return leaves stale upper EAX bits for native callers.
    return PhysicalIniSectionBool(PhysicalIniSelectedSection(address),nullptr,name,fallback);
}
std::int32_t __fastcall PhysicalIniInt(const void* address,void*,const char* name,std::int32_t fallback) {
    return parser(address).GetInt(name,fallback);
}
std::int32_t __fastcall PhysicalIniSectionBool(const foundation::IniSection* section,void*,
    const char* name,std::int32_t fallback) {
    const auto* value=PhysicalIniSectionString(section,nullptr,name,nullptr);
    if(!value) return fallback;
    if(sameKey(value,"on") || sameKey(value,"yes") || sameKey(value,"true")) return 1;
    if(sameKey(value,"off") || sameKey(value,"no") || sameKey(value,"false")) return 0;
    return std::strtol(value,nullptr,0)!=0;
}
double __fastcall PhysicalIniSectionReal(const foundation::IniSection* section,void*,
    const char* name,float fallback) {
    const auto* value=PhysicalIniSectionString(section,nullptr,name,nullptr);
    return value ? std::strtod(value,nullptr) : static_cast<double>(fallback);
}
double __fastcall PhysicalIniReal(const void* address,void*,const char* name,float fallback) {
    return ScoreIniReal(parser(address),name,fallback);
}
foundation::Color32* __fastcall PhysicalIniColor(const void* address,void*,foundation::Color32* out,
    const char* name,std::uint32_t fallback) {
    foundation::Color32 color;
    std::memcpy(&color,&fallback,4);
    *out=parser(address).GetColor(name,color);
    return out;
}
foundation::Vector2* __fastcall PhysicalIniPoint2(const void* address,void*,foundation::Vector2* out,
    const char* name,const foundation::Vector2* fallback) {
    *out=parser(address).GetPoint2(name,*fallback);
    return out;
}
foundation::Vector3* __fastcall PhysicalIniPoint3(const void* address,void*,foundation::Vector3* out,
    const char* name,const foundation::Vector3* fallback) {
    *out=parser(address).GetPoint3(name,*fallback);
    return out;
}
foundation::Vector4* __fastcall PhysicalIniColor4(const void* address,void*,foundation::Vector4* out,
    const char* name,const foundation::Vector4* fallback) {
    *out=parser(address).GetColor4(name,*fallback);
    return out;
}
}
