#include "../include/native_shader_variant_values.h"
#include "../recovery/foundation_string_concat.h"
#include <cstring>

namespace dagor_native::shaders {
namespace {
using namespace lrc::foundation;
void Release(ShaderGlobalText& text){if(text.storage.data)text.allocator->release(text.allocator->context,text.storage.data);text.storage={};}
struct OwnedText {
    ShaderGlobalText text;
    explicit OwnedText(ContainerAllocator* allocator):text{{},allocator}{}
    ~OwnedText(){Release(text);}
    OwnedText(const OwnedText&)=delete;OwnedText& operator=(const OwnedText&)=delete;
};
void Copy(ShaderGlobalText& destination,const RawStorage& source,ContainerAllocator* allocator){
    destination={{},allocator};if(!source.count)return;
    auto* next=static_cast<unsigned char*>(allocator->allocate(allocator->context,source.count));
    const auto actual=allocator->getSize(allocator->context,next);
    destination.storage.data=next;
    if(next){destination.storage.count=source.count;destination.storage.capacity=static_cast<std::int32_t>(actual);std::memmove(next,source.data,source.count);}
}
const char* Text(const ShaderGlobalText& text){return text.storage.data&&text.storage.count>0?reinterpret_cast<const char*>(text.storage.data):"";}
void Literal(ShaderVariantValueRuntime& runtime,ShaderGlobalText& destination,const char* value){destination={{},runtime.program.variants.strings};AssignStringStorage(destination.storage,*destination.allocator,value);}
void Decorate(ShaderVariantValueRuntime& runtime,ShaderGlobalText& destination,const RawStorage& name,ContainerAllocator* nameAllocator,const char* begin,const char* end){
    OwnedText copied(nameAllocator);Copy(copied.text,name,nameAllocator);
    OwnedText combined(runtime.program.variants.strings);
    {
        // The native temporary prefix is assigned, extended with counted name
        // bytes, and then deep-copied; these copies are not elided.
        auto* allocator=runtime.program.variants.strings;StringBuffer prefix(*allocator);prefix.Assign(begin);
        prefix.AppendBytes(Text(copied.text),copied.text.storage.count>0?copied.text.storage.count-1:0);
        Copy(combined.text,prefix.Storage(),allocator);
    }
    Release(copied.text);
    OwnedText suffix(runtime.program.variants.strings);Literal(runtime,suffix.text,end);
    destination.allocator=combined.text.allocator;
    destination.storage=ConcatenateStrings(combined.text.storage,suffix.text.storage,*combined.text.allocator);
    // Suffix destruction precedes the intermediate combined string.
}
ShaderVariantInterval* At(const ShaderVariantTable* table,std::int32_t index){return table&&index>=0&&index<table->storage.count?(*table)[index]:nullptr;}
void FatalNormalization(void* context,const char* format,double value,std::int32_t index,const char* text){static_cast<EngineDiagnostics*>(context)->FatalWithShutdown(format,value,index,text);}
}
void ConnectShaderVariantValueDiagnostics(ShaderVariantValueRuntime& runtime,lrc::foundation::EngineDiagnostics& diagnostics){ConnectShaderVariantDiagnostics(runtime.program,diagnostics);runtime.diagnosticContext=&diagnostics;runtime.fatalNormalization=FatalNormalization;}
void DescribeShaderVariantParameter(ShaderVariantValueRuntime& runtime,const ShaderVariantProgram& program,ShaderGlobalText& destination,std::int32_t index){
    const auto& parameter=program.parameters[index];const char* missing=nullptr;const char* prefix=nullptr;ShaderVariantInterval* interval=nullptr;
    switch(parameter.source){
    case ShaderVariantParameterSource::Builtin:
        switch(parameter.index){
        case 2:Literal(runtime,destination,"MODE_GLOBILLUM");return;
        case 3:Literal(runtime,destination,"MODE_GLOBILLUM1ST");return;
        case 7:Literal(runtime,destination,"MODE_GLOBILLUMFULL");return;
        case 4:Literal(runtime,destination,"MODE_LIGHTING");return;
        case 5:Literal(runtime,destination,"TWO_SIDED");return;
        case 6:Literal(runtime,destination,"REAL_TWO_SIDED");return;
        default:Literal(runtime,destination,"???");return;
        }
    case ShaderVariantParameterSource::LocalInterval:interval=At(program.intervals,parameter.index);missing="INTERVAL";prefix="INTERVAL(";break;
    case ShaderVariantParameterSource::SecondaryLocalInterval:interval=At(program.intervals,parameter.index);missing="GL_OVERRIDE_INTERVAL";prefix="GL_OVERRIDE_INTERVAL(";break;
    case ShaderVariantParameterSource::GlobalInterval:interval=At(&GetGlobalShaderVariants(runtime.program),parameter.index);missing="GLOBAL_INTERVAL";prefix="GLOBAL_INTERVAL(";break;
    default:Literal(runtime,destination,"???");return;
    }
    if(!interval){Literal(runtime,destination,missing);return;}
    Decorate(runtime,destination,interval->name.storage,interval->name.allocator,prefix,")");
}
void DescribeShaderVariantProgram(ShaderVariantValueRuntime& runtime,const ShaderVariantProgram& program,ShaderGlobalText& destination){
    auto* allocator=runtime.program.variants.strings;
    if(!allocator)allocator=runtime.program.variants.fallbackStrings(runtime.program.variants.fallbackContext);
    StringBuffer body(*allocator);
    for(std::int32_t i=0;i<program.parameters.storage.count;++i){
        if(body.Storage().count>1)StringAppendPrintf(body,runtime.formatting,2," ");
        OwnedText parameter(runtime.program.variants.strings);DescribeShaderVariantParameter(runtime,program,parameter.text,i);
        StringAppendPrintf(body,runtime.formatting,64,"%s",Text(parameter.text));
    }
    Decorate(runtime,destination,body.Storage(),allocator,"type=<",">");
}
std::int32_t NormalizeShaderVariantValue(ShaderVariantValueRuntime& runtime,ShaderVariantProgram& program,std::int32_t index,float value){
    // The original keeps its initial array base across diagnostic callbacks.
    auto& parameter=program.parameters[index];
    if(parameter.source==ShaderVariantParameterSource::Builtin){
        // FISTP uses a temporary round-toward-zero control word. NaN, infinity
        // and out-of-range results are integer-indefinite (80000000), whose
        // low signed byte is zero; finite results wrap to the same low byte.
        const auto integer=value>=-2147483648.0f&&value<2147483648.0f?static_cast<std::int32_t>(value):static_cast<std::int32_t>(0x80000000u);
        const auto byte=static_cast<std::int8_t>(integer);
        const auto low=parameter.minimum<parameter.maximum?parameter.minimum:parameter.maximum;
        const auto high=parameter.maximum>parameter.minimum?parameter.maximum:parameter.minimum;
        return byte<low?low:byte>high?high:byte;
    }
    if(!parameter.interval){
        auto& diagnostics=runtime.program.diagnostics;
        if(!diagnostics.setContext || !runtime.fatalNormalization)throw std::logic_error("shader normalization diagnostics are not connected");
        diagnostics.setContext(diagnostics.context,runtime.program.source,65);
        OwnedText description(runtime.program.variants.strings);DescribeShaderVariantProgram(runtime,program,description.text);
        runtime.fatalNormalization(runtime.diagnosticContext,"normalize value %.4f: no interval ptr for interval type #%d in %s",static_cast<double>(value),index,Text(description.text));
    }
    if(!parameter.interval)throw ShaderVariantProgramAllocationFailure(); // original then dereferences NULL
    return static_cast<std::int8_t>(FindShaderVariantRange(*parameter.interval,value));
}
} // namespace dagor_native::shaders
