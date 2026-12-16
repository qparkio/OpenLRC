#include "../include/native_shader_globals.h"
#include "../recovery/foundation_legacy_numeric.h"
#include "../recovery/managed_textures.h"
#include <cstring>
#include <string_view>

namespace dagor_native::shaders {
namespace {
bool Space(unsigned char c){return c==' ' || (c>='\t' && c<='\r');}
void SkipSpace(const char*& text){while(Space(static_cast<unsigned char>(*text)))++text;}
bool ScanInteger(const char*& text,std::uint32_t& value){
    SkipSpace(text);bool negative=false;
    if(*text=='+' || *text=='-')negative=*text++=='-';
    if(*text<'0' || *text>'9')return false;
    std::uint32_t result=0;
    do{result=result*10u+static_cast<unsigned>(*text++-'0');}while(*text>='0' && *text<='9');
    value=negative?0u-result:result;return true;
}
bool ScanReal(const char*& text,std::uint32_t& value){
    SkipSpace(text);const auto* begin=text;
    if(*text=='+' || *text=='-')++text;
    unsigned digits=0;
    while(*text>='0' && *text<='9'){++text;++digits;}
    if(*text=='.'){++text;while(*text>='0' && *text<='9'){++text;++digits;}}
    if(!digits)return false;
    // The linked CRT consumes incomplete E exponents, but does not accept D,
    // hexadecimal, INF or NAN tokens. The numeric kernel is recovered already.
    if(*text=='e' || *text=='E'){
        ++text;if(*text=='+' || *text=='-')++text;
        while(*text>='0' && *text<='9')++text;
    }
    const float real=lrc::foundation::detail::LegacyScannedFloat(std::string_view(begin,static_cast<std::size_t>(text-begin)));
    std::memcpy(&value,&real,sizeof(value));return true;
}
ShaderGlobalVariable* FindTyped(ShaderGlobalRuntime& runtime,std::int32_t name,ShaderGlobalType type){
    const auto index=FindShaderGlobal(runtime,name);
    if(index<0)return nullptr;
    auto* result=runtime.variables.entries+index;return result->type==type?result:nullptr;
}
void ReleaseTexture(void* context,std::int32_t id,std::int32_t variant){
    lrc::resources::ReleaseManagedTexture(*static_cast<lrc::resources::ManagedTextureManager*>(context),id,variant);
}
std::uintptr_t AcquireTexture(void* context,std::int32_t id,std::int32_t variant){
    return lrc::resources::AcquireManagedTexture(*static_cast<lrc::resources::ManagedTextureManager*>(context),id,variant);
}
}
std::int32_t FindShaderGlobal(const ShaderGlobalRuntime& runtime,std::int32_t nameId){
    if(nameId!=-1)for(std::int32_t i=0;i<runtime.variables.count;++i)if(runtime.variables.entries[i].nameId==nameId)return i;
    return -1;
}
bool SetShaderGlobalInteger(ShaderGlobalRuntime& runtime,std::int32_t nameId,std::int32_t value){
    auto* variable=FindTyped(runtime,nameId,ShaderGlobalType::Integer);if(!variable)return false;
    variable->value[0]=static_cast<std::uint32_t>(value);return true;
}
bool SetShaderGlobalReal(ShaderGlobalRuntime& runtime,std::int32_t nameId,float value){
    auto* variable=FindTyped(runtime,nameId,ShaderGlobalType::Real);if(!variable)return false;
    std::memcpy(variable->value,&value,sizeof(value));return true;
}
bool SetShaderGlobalVector(ShaderGlobalRuntime& runtime,std::int32_t nameId,const std::uint32_t value[4]){
    auto* variable=FindTyped(runtime,nameId,ShaderGlobalType::Vector);if(!variable)return false;
    // Sequential loads/stores preserve the native behavior for overlapping
    // source and destination ranges; memcpy would require nonoverlap.
    for(unsigned i=0;i<4;++i)variable->value[i]=value[i];return true;
}
bool SetShaderGlobalTexture(ShaderGlobalRuntime& runtime,std::int32_t nameId,std::int32_t managedId){
    auto* variable=FindTyped(runtime,nameId,ShaderGlobalType::Texture);if(!variable)return false;
    // Keep this captured entry across callbacks, as native EBP does. Releasing
    // even an unchanged managed ID occurs before writing/acquiring the new ID.
    runtime.textures.release(runtime.textures.context,static_cast<std::int32_t>(variable->value[0]),0);
    variable->value[0]=static_cast<std::uint32_t>(managedId);
    variable->value[1]=static_cast<std::uint32_t>(runtime.textures.acquire(runtime.textures.context,managedId,0));
    return true;
}
bool ParseShaderGlobal(ShaderGlobalRuntime& runtime,std::int32_t tableIndex,const char* text){
    if(tableIndex<0 || tableIndex>=runtime.variables.count || !text)return false;
    auto& variable=runtime.variables.entries[tableIndex];
    switch(variable.type){
    case ShaderGlobalType::Integer:return ScanInteger(text,variable.value[0]);
    case ShaderGlobalType::Real:return ScanReal(text,variable.value[0]);
    case ShaderGlobalType::Vector:{unsigned converted=0;while(converted<4 && ScanReal(text,variable.value[converted]))++converted;return converted>=3;}
    default:return false;
    }
}
void ConnectShaderGlobalTextures(ShaderGlobalRuntime& runtime,lrc::resources::ManagedTextureManager& manager){runtime.textures={&manager,ReleaseTexture,AcquireTexture};}
void ConnectShaderGlobalValues(ShaderGlobalRuntime& globals,ShaderScriptRuntime& script){script.globals=reinterpret_cast<ShaderGlobalRecord*>(globals.variables.entries);}
} // namespace dagor_native::shaders
