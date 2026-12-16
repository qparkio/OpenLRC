#include "../include/native_shader_variant_program.h"
#include <cstring>

namespace dagor_native::shaders {
namespace {
using lrc::foundation::ContainerAllocator;
void ReleaseCode(ShaderVariantCode& code){if(code.bytes.data)code.allocator->release(code.allocator->context,code.bytes.data);}
void ConstructCode(ShaderVariantCode& code,ContainerAllocator* allocator){code.codeId=-1;code.bytes={};code.allocator=allocator;}
void Context(ShaderVariantProgramRuntime& runtime,std::int32_t line){
    if(!runtime.diagnostics.setContext)throw std::logic_error("shader variant diagnostic context is not connected");
    runtime.diagnostics.setContext(runtime.diagnostics.context,runtime.source,line);
}
void FatalText(ShaderVariantProgramRuntime& runtime,const char* text){
    if(!runtime.diagnostics.fatalText)throw std::logic_error("shader variant fatal diagnostic is not connected");
    runtime.diagnostics.fatalText(runtime.diagnostics.context,text);
}
void DiagnosticContext(void* context,const char* source,std::int32_t line){static_cast<lrc::foundation::EngineDiagnostics*>(context)->SetContext(source,line);}
void DiagnosticText(void* context,const char* text){static_cast<lrc::foundation::EngineDiagnostics*>(context)->FatalWithShutdown(text);}
void DiagnosticInteger(void* context,const char* text,std::int32_t value){static_cast<lrc::foundation::EngineDiagnostics*>(context)->FatalWithShutdown(text,value);}
ShaderVariantInterval* IntervalAt(ShaderVariantTable* table,std::int32_t index){
    if(index<0)return nullptr;
    // A returning fatal handler must repair a missing local table before the
    // native range check dereferences it. This is a host boundary on corrupt input.
    if(!table)throw ShaderVariantProgramAllocationFailure();
    return index<table->storage.count?(*table)[index]:nullptr;
}
std::int32_t ReadCount(ShaderVariantProgramRuntime& runtime,lrc::foundation::ByteInput& input){
    input.Read(runtime.variants.serializedInteger,4);return *runtime.variants.serializedInteger;
}
void ValidateCount(std::int32_t count,std::uint32_t stride){
    if(count<0 || static_cast<std::uint32_t>(count)>0x7fffffffu/stride)throw ShaderVariantProgramAllocationFailure();
}
}
void ConnectShaderVariantDiagnostics(ShaderVariantProgramRuntime& runtime,lrc::foundation::EngineDiagnostics& diagnostics){runtime.diagnostics={&diagnostics,DiagnosticContext,DiagnosticText,DiagnosticInteger};}
ShaderVariantTable& GetGlobalShaderVariants(ShaderVariantProgramRuntime& runtime){return *runtime.globalIntervals;}
void ConstructShaderVariantProgram(ShaderVariantProgramRuntime& runtime,ShaderVariantProgram& program){
    program.parameters.storage={};program.parameters.allocator=runtime.arrays;program.intervals=nullptr;
    program.ownedIntervals.storage={};program.ownedIntervals.allocator=runtime.arrays;
    program.codes.storage={};program.codes.allocator=runtime.arrays;program.cachedCodeIndex=-1;
}
void DestroyShaderVariantProgram(ShaderVariantProgramRuntime& runtime,ShaderVariantProgram& program){
    for(std::int32_t i=0;i<program.codes.storage.count;++i)ReleaseCode(program.codes[i]);
    if(program.codes.storage.data)program.codes.allocator->release(program.codes.allocator->context,program.codes.storage.data);
    DestroyShaderVariants(runtime.variants,program.ownedIntervals);
    if(program.parameters.storage.data)program.parameters.allocator->release(program.parameters.allocator->context,program.parameters.storage.data);
    // The destructor does not clear either value table, the borrowed table, or
    // the cache index. Only the owning interval destructor zeros its storage.
}
void LoadShaderVariantCode(ShaderVariantCode& code,lrc::foundation::ByteInput& input){
    input.Read(&code.codeId,4);std::int32_t requested;input.Read(&requested,4);ValidateCount(requested,1);
    unsigned char* destination;
    if(requested<=code.bytes.capacity){code.bytes.count=requested;destination=code.bytes.data;}
    else{
        auto& allocator=*code.allocator;
        destination=static_cast<unsigned char*>(allocator.reallocate(allocator.context,code.bytes.data,static_cast<std::uint32_t>(requested)));
        const auto actual=allocator.getSize(allocator.context,destination); // also called for NULL
        if(destination){code.bytes.count=requested;code.bytes.capacity=static_cast<std::int32_t>(actual);code.bytes.data=destination;}
        else{destination=code.bytes.data;requested=code.bytes.count;}
    }
    input.Read(destination,requested); // an allocation failure reads the OLD count
}
ShaderVariantCode* FindShaderVariantCode(ShaderVariantProgram& program,const lrc::foundation::RawStorage& state){
    const auto previous=program.cachedCodeIndex;
    const auto matches=[&](const ShaderVariantCode& code){return code.bytes.count==state.count && (!state.count || std::memcmp(code.bytes.data,state.data,static_cast<std::size_t>(state.count))==0);};
    if(previous>=0 && matches(program.codes[previous]))return &program.codes[previous];
    const auto count=program.codes.storage.count;
    for(std::int32_t i=0;i<count;++i){if(i==previous)continue;if(matches(program.codes[i])){program.cachedCodeIndex=i;return &program.codes[i];}}
    return nullptr; // failed lookup deliberately retains the previous cache index
}
void BindShaderVariantParameters(ShaderVariantProgramRuntime& runtime,ShaderVariantProgram& program,ShaderVariantTable* intervals){
    program.intervals=intervals;if(!intervals)return;
    for(std::int32_t i=0;i<program.parameters.storage.count;++i){
        // Original EDI captures this record for all callbacks in the iteration;
        // the next iteration reloads the possibly relocated table.
        auto& parameter=program.parameters[i];const auto source=parameter.source;parameter.interval=nullptr;
        if(source==ShaderVariantParameterSource::Builtin){
            parameter.minimum=0;parameter.maximum=parameter.index==4?2:1;
        }else if(source==ShaderVariantParameterSource::LocalInterval || source==ShaderVariantParameterSource::SecondaryLocalInterval){
            auto* local=program.intervals;auto index=parameter.index;
            if(!local || index==-1){Context(runtime,86);FatalText(runtime,"interval type not initialized!");local=program.intervals;index=parameter.index;}
            parameter.interval=IntervalAt(local,index);
            if(!parameter.interval){Context(runtime,89);FatalText(runtime,"interval not found!");}
        }else if(source==ShaderVariantParameterSource::GlobalInterval){
            if(parameter.index==-1){Context(runtime,94);FatalText(runtime,"interval type not initialized!");}
            parameter.interval=IntervalAt(&GetGlobalShaderVariants(runtime),parameter.index);
            if(!parameter.interval){Context(runtime,97);FatalText(runtime,"interval not found!");}
        }else{
            Context(runtime,101);
            if(!runtime.diagnostics.fatalInteger)throw std::logic_error("shader variant integer diagnostic is not connected");
            runtime.diagnostics.fatalInteger(runtime.diagnostics.context,"unknown variant type - %d!",static_cast<std::uint8_t>(parameter.source));
        }
        if(parameter.interval){parameter.minimum=0;parameter.maximum=static_cast<std::int8_t>(static_cast<std::uint32_t>(parameter.interval->ranges.storage.count)-1u);}
    }
}
void LoadShaderVariantProgram(ShaderVariantProgramRuntime& runtime,ShaderVariantProgram& program,lrc::foundation::ByteInput& input,ShaderSerializedNames& names){
    LoadShaderVariants(runtime.variants,program.ownedIntervals,input,names);
    const auto parameterCount=ReadCount(runtime,input);ValidateCount(parameterCount,8);
    auto& parameters=program.parameters;
    if(parameterCount>parameters.storage.capacity){
        auto& allocator=*parameters.allocator;
        auto* next=static_cast<unsigned char*>(allocator.reallocate(allocator.context,parameters.storage.data,static_cast<std::uint32_t>(parameterCount)*8u));
        const auto actual=allocator.getSize(allocator.context,next);
        if(!next)throw ShaderVariantProgramAllocationFailure(); // native next Read would overflow old storage
        parameters.storage.capacity=static_cast<std::int32_t>(actual/8u);parameters.storage.data=next;
    }
    parameters.storage.count=parameterCount;
    if(parameterCount)input.Read(parameters.storage.data,parameterCount*8);
    for(std::int32_t i=0;i<parameters.storage.count;++i)parameters[i].interval=nullptr;
    BindShaderVariantParameters(runtime,program,&program.ownedIntervals);
    const auto codeCount=ReadCount(runtime,input);ValidateCount(codeCount,20);
    auto& codes=program.codes;
    if(codeCount>codes.storage.capacity){
        auto& allocator=*codes.allocator;
        auto* next=static_cast<unsigned char*>(allocator.reallocate(allocator.context,codes.storage.data,static_cast<std::uint32_t>(codeCount)*20u));
        const auto actual=allocator.getSize(allocator.context,next);
        if(!next)throw ShaderVariantProgramAllocationFailure(); // native would still enter the requested read loop
        codes.storage.capacity=static_cast<std::int32_t>(actual/20u);codes.storage.data=next;
    }
    const auto oldCount=codes.storage.count;
    for(auto i=oldCount;i<codeCount;++i)ConstructCode(codes[i],runtime.arrays);
    for(auto i=codeCount;i<codes.storage.count;++i)ReleaseCode(codes[i]);
    codes.storage.count=codeCount;
    for(std::int32_t i=0;i<codeCount;++i)LoadShaderVariantCode(codes[i],input);
    program.cachedCodeIndex=-1;
}
} // namespace dagor_native::shaders
