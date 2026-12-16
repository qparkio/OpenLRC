#include "../include/native_shader_script.h"
#include "../include/native_shader_state.h"
#include <algorithm>
#include <cmath>
#include <cstring>

namespace dagor_native::shaders {
namespace {
std::uint32_t Word(const void* at){std::uint32_t v;std::memcpy(&v,at,4);return v;}
void PutWord(void* at,std::uint32_t v){std::memcpy(at,&v,4);}
float Real(const void* at){float v;std::memcpy(&v,at,4);return v;}
void PutReal(void* at,float v){std::memcpy(at,&v,4);}
std::int32_t Signed(std::uint32_t v){std::int32_t s;std::memcpy(&s,&v,4);return s;}
std::uint8_t* At(std::uint8_t* base,std::uint32_t offset){return base+offset;}
ShaderScriptTexture* Texture(const void* at){return reinterpret_cast<ShaderScriptTexture*>(static_cast<std::uintptr_t>(Word(at)));}
void Report(ShaderScriptRuntime& r,ShaderScriptFailure failure,std::uint32_t a=0,std::uint32_t b=0,const char* text=nullptr){
    if(r.diagnostics.report)r.diagnostics.report(r.diagnostics.context,failure,a,b,text);
}
void CopyVector(void* destination,const void* source){
    auto* d=static_cast<std::uint8_t*>(destination);auto* s=static_cast<const std::uint8_t*>(source);
    const auto a=Word(s),b=Word(s+4),c=Word(s+8);
    PutWord(d,a);const auto fourth=Word(s+12);PutWord(d+4,b);PutWord(d+8,c);PutWord(d+12,fourth);
}
void CopyVectorSequential(void* destination,const void* source){
    auto* d=static_cast<std::uint8_t*>(destination);auto* s=static_cast<const std::uint8_t*>(source);
    for(unsigned i=0;i<4;++i)PutWord(d+i*4,Word(s+i*4));
}
float NegateLoaded(float value){volatile double loaded=value;return static_cast<float>(-loaded);}
void ExpandAffine(const ShaderAffineMatrix& affine,ShaderMatrix& matrix){
    for(unsigned column=0;column<4;++column){
        std::memcpy(matrix.value+column*4,affine.value+column*3,12);
        matrix.value[column*4+3]=column==3?1.0f:0.0f;
    }
}
ShaderAffineMatrix InvertWorldView(const ShaderAffineMatrix& input){
    // Inline668ED5..6690DB. Three minor products and four cofactors are stored
    // to float before reuse; other translation terms retain extended precision.
    const double a=input.value[0],b=input.value[1],c=input.value[2],d=input.value[3],e=input.value[4],f=input.value[5];
    const double g=input.value[6],h=input.value[7],i=input.value[8],j=input.value[9],k=input.value[10],l=input.value[11];
    const double ae=a*e,bf=b*f,dh=d*h;
    const double determinant=(((((ae*i)+(bf*g))+(dh*c))-(g*(c*e)))-((d*b)*i))-((f*h)*a);
    const float inverse0=static_cast<float>((e*i-h*f)/determinant);
    const float inverse1=static_cast<float>(((-b)*i+h*c)/determinant);
    const float inverse2=static_cast<float>((static_cast<float>(bf)-e*c)/determinant);
    const float inverse3=static_cast<float>(((-d)*i+g*f)/determinant);
    const double inverse4=(i*a-g*c)/determinant;
    const double inverse5=(f*(-a)+c*d)/determinant;
    const double inverse6=(static_cast<float>(dh)-e*g)/determinant;
    const double inverse7=((-a)*h+g*b)/determinant;
    const double inverse8=(static_cast<float>(ae)-d*b)/determinant;
    return {{inverse0,inverse1,inverse2,inverse3,static_cast<float>(inverse4),static_cast<float>(inverse5),
        static_cast<float>(inverse6),static_cast<float>(inverse7),static_cast<float>(inverse8),
        static_cast<float>(((-static_cast<double>(inverse0)*j)-inverse3*k)-inverse6*l),
        static_cast<float>(((-static_cast<double>(inverse1)*j)-inverse4*k)-inverse7*l),
        static_cast<float>(((-static_cast<double>(inverse2)*j)-k*inverse5)-inverse8*l)}};
}
void AppendFunctionOffset(ShaderScriptRuntime& r,const std::uint32_t* source){
    auto& storage=r.functionOffsets;
    const auto next=storage.count+1;
    if(next<=storage.capacity){PutWord(storage.data+storage.count*4,*source);++storage.count;return;}
    const auto requested=static_cast<std::uint32_t>(((next+7)/8)*8)*4;
    const auto allocator=r.functionOffsetsAllocator;
    auto* memory=static_cast<unsigned char*>(allocator.reallocate(allocator.context,storage.data,requested));
    const auto actual=allocator.getSize(allocator.context,memory);
    if(memory){storage.capacity=static_cast<std::int32_t>(actual>>2);storage.data=memory;PutWord(memory+storage.count*4,*source);++storage.count;}
    else {
        lrc::foundation::ContainerAllocator a{allocator.context,allocator.allocate,allocator.getSize,allocator.reallocate,allocator.release};
        lrc::foundation::InsertRecords(storage,a,storage.count,1,4,source,8);
    }
}
struct ArgumentCleanup {
    ShaderFunctionArguments& args;
    ~ArgumentCleanup(){if(args.entries)args.allocator.release(args.allocator.context,args.entries);}
};
}

const char* ShaderScriptOpcodeName(std::uint32_t opcode){
    static constexpr const char* names[]={
        "ATEST","ABLEND","BLEND","CULL","DIFFUSE","EMISSIVE",
        "SPECULAR","AMBIENT","FOGCOLOR","FSH_CONST","FOGMODE","FOGDENS",
        "GET_INT","GET_REAL","GET_TEX","GET_VEC","GET_GINT","GET_GREAL",
        "GET_GTEX","GET_GVEC","SHCOD_SET_LREAL","SHCOD_SET_LVEC","SHCOD_GET_LREAL","SHCOD_GET_LVEC",
        "SHCOD_ADD_REAL","SHCOD_SUB_REAL","SHCOD_MUL_REAL","SHCOD_DIV_REAL","SHCOD_ADD_VEC","SHCOD_SUB_VEC",
        "SHCOD_MUL_VEC","SHCOD_DIV_VEC","SHCOD_INVERSE_REAL","SHCOD_INVERSE_VEC","SHCOD_GET_CHANNEL","?",
        "?","SHCOD_CALL_FUNCTION","GLOBTM","HALF_INV_SIZE","IMM_INT","IMM_REAL",
        "IMM_VEC","LVIEW_X","LVIEW_Y","LVIEW_Z","LVIEW_POS","?",
        "?","?","?","MAKE_VEC","NOABLEND","NOBLEND",
        "SAMPLE_CONSTS","SLOPEZBIAS","TCPROJ","TEXTURE","VPR_CONST","ZBIAS",
        "ZWRITE","ATESTFUNC","COLORWRITE","ZTEST","STENCIL","VPR_ARRAY",
        "COLOROP","COLORARG1","COLORARG2","ALPHAOP","ALPHAARG1","ALPHAARG2",
        "TEXTUREFACTOR"};
    return opcode==0?"NOP":opcode<=73?names[opcode-1]:"?";
}

std::uint8_t CachedShaderRenderingMode(const ShaderScriptRuntime& r){return r.cachedRenderingMode;}
ShaderGlobalRecord* GetShaderGlobalRecord(const ShaderScriptRuntime& r,std::uint32_t index){
    return reinterpret_cast<ShaderGlobalRecord*>(reinterpret_cast<std::uintptr_t>(r.globals)+static_cast<std::uint32_t>(index*40u));
}
ShaderScriptTexture* ResolveShaderTextureParameter(ShaderScriptRuntime& r,std::int32_t token){
    auto* resolver=r.textureResolver;return resolver?resolver->methods->Resolve(resolver,token):nullptr;
}
std::uint32_t ShaderColorWriteMask(const ShaderScriptRuntime& r){return r.colorWriteMask;}
void EnableShaderDepth(ShaderScriptRuntime& r,std::uint32_t value){auto* driver=r.driver;driver->methods->EnableDepth(driver,value&255u);}
void SetShaderVertexConstants(ShaderScriptRuntime& r,std::uint32_t first,const float* values,std::uint32_t count){
    auto* driver=r.driver;driver->methods->SetVertexConstants(driver,first,values,count);
}
void SetShaderPixelConstants(ShaderScriptRuntime& r,std::uint32_t first,const float* values,std::uint32_t count){
    auto* driver=r.driver;driver->methods->SetPixelConstants(driver,first,values,count);
}
const ShaderAffineMatrix* CachedShaderWorldTransform(const ShaderScriptRuntime& r){return r.cachedWorld;}
void FinalizeShaderFunctionOffsets(ShaderScriptRuntime& r){
    if(r.functionOffsets.data)r.functionOffsetsAllocator.release(r.functionOffsetsAllocator.context,r.functionOffsets.data);
}

void ExecuteShaderScript(ShaderScriptRuntime& r,ShaderScriptElement& element,ShaderScriptWords& script,
    std::uint8_t uploadVertexParameters,ShaderScriptBytes* overrideValues){
    using Code=ShaderScriptOpcode;
    std::int32_t cursor=0;
    // Native -124..-118 is invocation-local scratch, reused across BF calls.
    // WIND writes just x/y; its first-call z/w bytes are indeterminate, exactly
    // as in the original. Do not fabricate zeroes for those unwritten lanes.
    float functionResult[4];
    while(cursor<script.count){
        auto* words=script.data;const auto opcode=words[cursor++];
        auto operand=[&](){return words[cursor++];};
        switch(static_cast<Code>(opcode)){
        case Code::AlphaTest:{
            const auto value=Word(At(element.dynamicValues.data,operand()));auto* d=r.driver;
            if(value)d->methods->SetAlphaTest(d,7,value);else d->methods->EnableAlphaTest(d,0);break;
        }
        case Code::SeparateAlphaBlend:{
            const auto source=operand(),destination=operand();auto* d=r.driver;
            if(d->methods->GetCaps(d)->flags&0x400){d=r.driver;d->methods->SetSeparateAlphaBlend(d,source,destination);}break;
        }
        case Code::AlphaBlend:{const auto a=operand(),b=operand();auto* d=r.driver;d->methods->SetAlphaBlend(d,a,b);break;}
        case Code::Cull:{const auto mode=operand();auto* d=r.driver;d->methods->SetCullMode(d,mode);break;}
        case Code::FogColor:{
            const auto value=operand();auto* d=r.driver;
            const auto color=Signed(value)<0?r.defaultFogColor:(value&255u)*0x01010101u;
            d->methods->SetFogColor(d,color);break;
        }
        case Code::PixelConstant:{const auto first=operand(),offset=operand();SetShaderPixelConstants(r,first,reinterpret_cast<float*>(At(element.dynamicValues.data,offset)),1);break;}
        case Code::FogMode:{const auto mode=operand();auto* d=r.driver;d->methods->SetFogPipeline(d,Signed(mode)<0?r.defaultFogMode:mode);break;}
        case Code::FogDensity:{
            const float value=Real(At(element.dynamicValues.data,operand()));auto* d=r.driver;
            d->methods->SetFogDensity(d,value>=0.0f?value:r.defaultFogDensity);break;
        }
        case Code::GetInteger:case Code::GetReal:{const auto to=operand(),from=operand();PutWord(At(element.dynamicValues.data,to),Word(At(element.staticValues,from)));break;}
        case Code::GetTexture:{
            const auto to=operand(),from=operand();auto* destination=At(element.dynamicValues.data,to);
            if(Signed(from)==element.shaderClass->specialTextureOffset){
                std::int16_t token;std::memcpy(&token,At(element.staticValues,from),2);
                PutWord(destination,static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(ResolveShaderTextureParameter(r,token))));
            }else PutWord(destination,Word(At(element.staticValues,from+4)));break;
        }
        case Code::GetVector:case Code::GetLocalVector:{const auto to=operand(),from=operand();CopyVector(At(element.dynamicValues.data,to),At(element.staticValues,from));break;}
        case Code::GetGlobalInteger:case Code::GetGlobalReal:case Code::GetGlobalTexture:case Code::GetGlobalVector:{
            const auto to=operand(),global=operand();auto* textureDestination=element.dynamicValues.data;
            const std::uint8_t* source;
            if(overrideValues&&element.overrides)source=At(overrideValues->data,FindShaderOverrideOffset(*element.overrides,Signed(global)));
            else {auto* record=GetShaderGlobalRecord(r,global);source=reinterpret_cast<const std::uint8_t*>(record->value)+(opcode==0x13?4:0);}
            auto* destination=At(opcode==0x13?textureDestination:element.dynamicValues.data,to);
            if(opcode==0x14)CopyVectorSequential(destination,source);else PutWord(destination,Word(source));break;
        }
        case Code::SetLocalReal:case Code::GetLocalReal:cursor+=2;break; // original reserved scalar assignment operations
        case Code::SetLocalVector:{const auto from=operand(),to=operand();CopyVector(At(element.staticValues,to),At(element.dynamicValues.data,from));break;}
        case Code::AddReal:case Code::SubtractReal:case Code::MultiplyReal:case Code::DivideReal:
        case Code::AddVector:case Code::SubtractVector:case Code::MultiplyVector:case Code::DivideVector:{
            const auto to=operand(),left=operand(),right=operand();const unsigned count=opcode<0x1d?1:4;
            const auto operation=(opcode-0x19)%4;float denominator[4];
            if(operation==3){
                for(unsigned i=0;i<count;++i)denominator[i]=Real(At(element.dynamicValues.data,right+i*4));
                for(unsigned i=0;i<count;++i)if(denominator[i]==0.0f||std::isnan(denominator[i]))
                    Report(r,count==1?ShaderScriptFailure::ScalarDivideByZero:ShaderScriptFailure::VectorDivideByZero,count==1?cursor:i,count==1?0:cursor);
            }
            auto* memory=element.dynamicValues.data;float result[4];
            for(unsigned i=0;i<count;++i){
                const double a=Real(At(memory,left+i*4)),b=operation==3?denominator[i]:Real(At(memory,right+i*4));
                result[i]=static_cast<float>(operation==0?a+b:operation==1?a-b:operation==2?a*b:a/b);
            }
            for(unsigned i=0;i<count;++i)PutReal(At(memory,to+i*4),result[i]);break;
        }
        case Code::NegateReal:case Code::NegateVector:{
            auto* destination=At(element.dynamicValues.data,operand());const unsigned count=opcode==0x21?1:4;float result[4];
            for(unsigned i=0;i<count;++i)result[i]=NegateLoaded(Real(destination+i*4));
            for(unsigned i=0;i<count;++i)PutReal(destination+i*4,result[i]);break;
        }
        case Code::GetChannel:{const auto to=operand(),from=operand(),index=operand();auto* memory=element.dynamicValues.data;PutWord(At(memory,to),Word(At(memory,from+index*4)));break;}
        case Code::CallFunction:{
            const auto function=operand(),destination=operand();const auto declared=Signed(operand());
            if(!(r.functionOffsetsInitialized&1)){
                r.functionOffsetsInitialized|=1;r.functionOffsets={};r.functionOffsetsAllocator=r.generalAllocator;
                if(r.registerOffsetFinalizer)r.registerOffsetFinalizer(r.finalizerContext,&r);
            }
            r.functionOffsets.count=0;
            for(std::int32_t i=0;i<declared;++i){const auto* source=script.data+cursor++;AppendFunctionOffset(r,source);}
            ShaderFunctionArguments arguments;arguments.allocator=r.argumentAllocator;
            ArgumentCleanup cleanup{arguments};PrepareShaderFunctionArguments(Signed(function),arguments);
            for(std::int32_t i=0;i<arguments.count;++i){
                const auto offset=Word(r.functionOffsets.data+i*4);auto* source=At(element.dynamicValues.data,offset);
                if(arguments.entries[i].kind==ShaderValueKind::Vector)CopyVectorSequential(arguments.entries[i].value,source);
                else PutWord(arguments.entries[i].value,Word(source));
            }
            EvaluateShaderFunction(*r.functions,Signed(function),functionResult,arguments);
            const auto bytes=ShaderFunctionResultKind(Signed(function))==ShaderValueKind::Vector?16:4;
            std::memcpy(At(element.dynamicValues.data,destination),functionResult,bytes);break;
        }
        case Code::WorldViewProjection:{
            auto* destination=At(element.dynamicValues.data,operand());ShaderMatrix matrix;
            if(CachedShaderRenderingMode(r))matrix=*r.cachedWorldViewProjection(r.matrixContext);
            else {auto* d=r.driver;d->methods->GetWorldViewProjection(d,&matrix,0);}
            for(unsigned row=0;row<4;++row)for(unsigned column=0;column<4;++column)
                PutWord(destination+(row*4+column)*4,Word(matrix.value+column*4+row));break;
        }
        case Code::HalfInverseTextureSize:case Code::SampleConstants:{
            const auto to=operand(),from=operand();auto* memory=element.dynamicValues.data;auto* texture=Texture(At(memory,from));
            dx9::TextureLevelInfo info;
            if(!texture){if(opcode==0x28)break;info.width=info.height=1;}
            else {
                if(texture->methods->Kind(texture)!=0)break;
                if(texture->methods->GetInformation(texture,&info,0)==0){
                    auto* d=r.driver;const auto* error=d->methods->LastError(d);
                    Report(r,ShaderScriptFailure::TextureInformation,opcode,0,error);
                }
            }
            const auto width=static_cast<std::int16_t>(info.width),height=static_cast<std::int16_t>(info.height);
            auto* destination=At(memory,to);
            if(opcode==0x28){PutReal(destination,static_cast<float>(0.5/width));PutReal(destination+4,static_cast<float>(0.5/height));PutWord(destination+8,0);PutWord(destination+12,0);}
            else {
                const float x=static_cast<float>(1.0/width),y=static_cast<float>(1.0/height);
                const float values[]={x,0,0,0,0,y,0,0,x,y,0,0,static_cast<float>(width),static_cast<float>(height),255,-128};
                std::memcpy(destination,values,sizeof(values));
            }break;
        }
        case Code::ImmediateInteger:case Code::ImmediateReal:{const auto to=operand(),value=operand();PutWord(At(element.dynamicValues.data,to),value);break;}
        case Code::ImmediateVector:{
            const auto start=cursor;const auto to=operand();auto* destination=At(element.dynamicValues.data,to);
            PutWord(destination,words[cursor++]);
            for(unsigned i=1;i<4;++i)PutWord(destination+i*4,script.data[start+1+i]);cursor=start+5;break;
        }
        case Code::LocalViewX:case Code::LocalViewY:case Code::LocalViewZ:case Code::LocalViewPosition:{
            auto* destination=At(element.dynamicValues.data,operand());
            if(!r.inverseWorldViewValid){
                ShaderAffineMatrix inverse;
                if(CachedShaderRenderingMode(r))inverse=*r.cachedInverseWorldView(r.matrixContext);
                else {ShaderAffineMatrix transform;auto* d=r.driver;d->methods->GetWorldView(d,&transform);inverse=InvertWorldView(transform);}
                ExpandAffine(inverse,r.inverseWorldView);r.inverseWorldViewValid=1;
            }
            CopyVectorSequential(destination,r.inverseWorldView.value+(opcode-0x2c)*4);break;
        }
        case Code::WorldX:case Code::WorldY:case Code::WorldZ:case Code::WorldPosition:{
            auto* destination=At(element.dynamicValues.data,operand());
            if(!r.worldValid){
                ShaderAffineMatrix world;
                if(CachedShaderRenderingMode(r))world=*CachedShaderWorldTransform(r);
                else {auto* d=r.driver;d->methods->GetAffineTransform(d,0x100,&world);}
                ExpandAffine(world,r.world);r.worldValid=1;
            }
            CopyVectorSequential(destination,r.world.value+(opcode-0x30)*4);break;
        }
        case Code::MakeVector:{
            const auto to=operand();std::uint32_t from[4];for(auto& offset:from)offset=operand();auto* destination=At(element.dynamicValues.data,to);
            for(unsigned i=0;i<4;++i)PutWord(destination+i*4,Word(At(element.dynamicValues.data,from[i])));break;
        }
        case Code::DisableSeparateAlphaBlend:{auto* d=r.driver;if(d->methods->GetCaps(d)->flags&0x400){d=r.driver;d->methods->EnableSeparateAlphaBlend(d,0);}break;}
        case Code::DisableAlphaBlend:{auto* d=r.driver;d->methods->EnableAlphaBlend(d,0);break;}
        case Code::SlopeDepthBias:case Code::DepthBias:{
            const float input=Real(At(element.dynamicValues.data,operand()));auto* d=r.driver;
            if(opcode==0x38)d->methods->SetSlopeDepthBias(d,NegateLoaded(input));
            else d->methods->SetDepthBias(d,static_cast<float>(-static_cast<double>(input)/1000.0));break;
        }
        case Code::TextureProjection:{const auto stage=operand(),enable=operand();auto* d=r.driver;d->methods->SetTextureTransformFlags(d,stage,enable?0x100:0);break;}
        case Code::Texture:{const auto stage=operand(),offset=operand();auto* d=r.driver;d->methods->SetTexture(d,stage,Texture(At(element.dynamicValues.data,offset)));break;}
        case Code::VertexConstant:{const auto first=operand(),offset=operand();SetShaderVertexConstants(r,first,reinterpret_cast<float*>(At(element.dynamicValues.data,offset)),1);break;}
        case Code::DepthWrite:{const auto value=Word(At(element.dynamicValues.data,operand()));auto* d=r.driver;d->methods->EnableDepthWrite(d,value);break;}
        case Code::AlphaFunction:{const auto value=operand();if(value!=0xffffffffu){auto* d=r.driver;d->methods->SetAlphaFunction(d,value);}break;}
        case Code::ColorWrite:{const auto enable=operand();auto* d=r.driver;const auto mask=enable?ShaderColorWriteMask(r):0;d->methods->SetColorWrite(d,mask);break;}
        case Code::DepthTest:EnableShaderDepth(r,operand()!=0);break;
        case Code::Stencil:{
            const auto enable=operand();if(!enable){cursor+=5;auto* d=r.driver;d->methods->EnableStencil(d,0);break;}
            const auto function=operand(),reference=operand(),fail=operand(),depthFail=operand(),pass=operand();
            auto* d=r.driver;d->methods->SetStencilFunction(d,function,reference);d=r.driver;d->methods->SetStencilOperations(d,fail,depthFail,pass);break;
        }
        case Code::VertexArray:{
            const auto first=operand();auto count=Signed(operand());
            if(count<=0){
                auto* d=r.driver;const auto maximum=std::min(d->methods->GetCaps(d)->vertexConstants,256);
                count=Signed(static_cast<std::uint32_t>(maximum)-first);
                if(count<0)Report(r,ShaderScriptFailure::VertexConstantRange,first,maximum,element.name&&element.nameCount>0?element.name:"");
                script.data[cursor-1]=static_cast<std::uint32_t>(count);
            }
            if(!uploadVertexParameters||element.vertexParametersUploaded)break;
            element.vertexParametersUploaded=1;
            if(CachedShaderRenderingMode(r)){
                const auto offset=FindShaderOverrideOffset(*element.overrides,-512);
                auto* source=At(overrideValues->data,offset);SetShaderVertexConstants(r,first,reinterpret_cast<float*>(source+4),Word(source));
            }else if(auto* parameters=element.vertexParameters)SetShaderVertexConstants(r,first,parameters->data,static_cast<std::uint32_t>(std::min(count,parameters->count)));
            break;
        }
        case Code::TextureColorOperation:case Code::TextureColorArgument1:case Code::TextureColorArgument2:case Code::TextureAlphaOperation:case Code::TextureAlphaArgument1:case Code::TextureAlphaArgument2:{
            const auto stage=operand(),value=operand();auto* d=r.driver;
            switch(static_cast<Code>(opcode)){
            case Code::TextureColorOperation:d->methods->SetTextureColorOperation(d,stage,value);break;
            case Code::TextureColorArgument1:d->methods->SetTextureColorArgument1(d,stage,value);break;
            case Code::TextureColorArgument2:d->methods->SetTextureColorArgument2(d,stage,value);break;
            case Code::TextureAlphaOperation:d->methods->SetTextureAlphaOperation(d,stage,value);break;
            case Code::TextureAlphaArgument1:d->methods->SetTextureAlphaArgument1(d,stage,value);break;
            case Code::TextureAlphaArgument2:d->methods->SetTextureAlphaArgument2(d,stage,value);break;
            }break;
        }
        case Code::TextureFactor:{const auto factor=operand();auto* d=r.driver;d->methods->SetTextureFactor(d,factor);break;}
        default:Report(r,ShaderScriptFailure::UnknownOpcode,opcode,cursor,ShaderScriptOpcodeName(opcode));break;
        }
    }
    // The two453994 calls at the native epilogue are verified empty RETs.
}
void ConnectShaderScriptExecutor(ShaderStateRuntime& state,ShaderScriptRuntime& script){
    state.executorContext=&script;
    state.executeScript=[](void* context,void* element,const void* words,std::uint32_t upload,std::uint32_t overrides){
        ExecuteShaderScript(*static_cast<ShaderScriptRuntime*>(context),*static_cast<ShaderScriptElement*>(element),
            *const_cast<ShaderScriptWords*>(static_cast<const ShaderScriptWords*>(words)),static_cast<std::uint8_t>(upload),
            reinterpret_cast<ShaderScriptBytes*>(static_cast<std::uintptr_t>(overrides)));
    };
}
} // namespace dagor_native::shaders
