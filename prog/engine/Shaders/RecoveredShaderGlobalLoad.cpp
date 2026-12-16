#include "../include/native_shader_global_load.h"

namespace dagor_native::shaders {
namespace {
void Assign(ShaderGlobalText& target,const char* text){lrc::foundation::AssignStringStorage(target.storage,*target.allocator,text);}
const char* Text(const ShaderGlobalText& target){return target.storage.data&&target.storage.count>0?reinterpret_cast<const char*>(target.storage.data):"";}
void Destroy(ShaderGlobalText& text){if(text.storage.data)text.allocator->release(text.allocator->context,text.storage.data);}
void Construct(ShaderGlobalLoadRuntime& runtime,ShaderGlobalText& text){
    text.storage={};text.allocator=runtime.strings;
    if(!text.allocator)text.allocator=runtime.fallbackStrings(runtime.fallbackContext);
}
void ReadName(ShaderGlobalLoadRuntime& runtime,ShaderGlobalText& target,lrc::foundation::ByteInput& input,ShaderSerializedNames& names){
    input.Read(&runtime.serializedInteger,4);Assign(target,names.Lookup(runtime.serializedInteger,1));
}
}
void LoadShaderGlobal(ShaderGlobalLoadRuntime& runtime,ShaderGlobalVariable& variable,lrc::foundation::ByteInput& input,ShaderSerializedNames& names){
    ReadName(runtime,variable.name,input,names);
    variable.nameId=InternShaderName(runtime.names,Text(variable.name));
    input.Read(&variable.type,4);input.Read(variable.value,16);
}
void LoadShaderGlobals(ShaderGlobalLoadRuntime& runtime,lrc::foundation::ByteInput& input,ShaderSerializedNames& names){
    ReadName(runtime,runtime.groupName,input,names);
    input.Read(&runtime.serializedInteger,4);const auto count=runtime.serializedInteger;
    auto& table=runtime.globals.variables;
    if(count>table.capacity){
        const auto allocator=table.allocator;
        auto* next=static_cast<ShaderGlobalVariable*>(allocator.reallocate(allocator.context,table.entries,static_cast<std::uint32_t>(count)*40u));
        const auto actual=allocator.getSize(allocator.context,next);
        if(!next){
            // Native 00654148 jumps to the read loop even when realloc fails;
            // count exceeds the old capacity. Its subsequent out-of-bounds
            // destination is not a safe C++ operation. Stop at that boundary.
            throw ShaderGlobalArrayAllocationFailure();
        }
        table.capacity=static_cast<std::int32_t>(actual/40u);table.entries=next;
    }
    if(table.count<count){for(auto i=table.count;i<count;++i)Construct(runtime,table.entries[i].name);}
    else{for(auto i=count;i<table.count;++i)Destroy(table.entries[i].name);}
    table.count=count;
    // The requested count is captured before callbacks. The array address is
    // reloaded for each read exactly as the original loop does.
    for(std::int32_t i=0;i<count;++i)LoadShaderGlobal(runtime,table.entries[i],input,names);
    runtime.variants->Load(input,names);
}
void ClearShaderGlobals(ShaderGlobalLoadRuntime& runtime){
    auto& globals=runtime.globals;auto& table=globals.variables;
    for(std::int32_t i=0;i<table.count;++i){auto& variable=table.entries[i];if(variable.type==ShaderGlobalType::Texture)globals.textures.release(globals.textures.context,static_cast<std::int32_t>(variable.value[0]),0);}
    for(std::int32_t i=0;i<table.count;++i)Destroy(table.entries[i].name);
    if(table.entries)table.allocator.release(table.allocator.context,table.entries);
    table.entries=nullptr;table.count=0;table.capacity=0;
    Assign(runtime.groupName,"");runtime.variants->Clear();
}
} // namespace dagor_native::shaders
