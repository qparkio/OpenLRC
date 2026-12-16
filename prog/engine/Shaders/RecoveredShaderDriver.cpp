#include "../include/native_shader_driver.h"
#include <cstring>

#if defined(_MSC_VER)
#define LRC_SHADER_FASTCALL __fastcall
#else
#define LRC_SHADER_FASTCALL __attribute__((fastcall))
#endif

namespace dagor_native::shaders {
namespace {
// A free x86 fastcall thunk with an unused EDX argument has the same register
// and callee-cleanup contract as these thiscall slots. This is ABI adaptation,
// not a replacement shader implementation.
ShaderDriverBindings& Context(Driver3d* p) {return *static_cast<ShaderDriverBindings*>(p);}
const char* LRC_SHADER_FASTCALL LastError(Driver3d* p,void*) {
    auto& b=Context(p);return b.lastError(b.errorContext);
}
std::int32_t LRC_SHADER_FASTCALL CreateVertex(Driver3d* p,void*,const void* words,std::int32_t count) {
    return dx9::CreateVertexProgram(*Context(p).vertex,static_cast<const std::uint32_t*>(words),count);
}
void LRC_SHADER_FASTCALL ReleaseVertex(Driver3d* p,void*,std::int32_t handle) {
    dx9::ReleaseVertexProgram(*Context(p).vertex,handle);
}
std::uint32_t LRC_SHADER_FASTCALL BindVertex(Driver3d* p,void*,std::int32_t handle) {
    return dx9::BindVertexProgram(*Context(p).vertex,handle);
}
std::uint32_t LRC_SHADER_FASTCALL VertexConstants(Driver3d* p,void*,std::uint32_t first,const float* values,std::uint32_t count) {
    return dx9::SetVertexProgramConstants(*Context(p).vertex,first,values,count);
}
std::int32_t LRC_SHADER_FASTCALL CreatePixel(Driver3d* p,void*,const void* words,std::int32_t count) {
    return dx9::CreatePixelProgram(*Context(p).pixel,static_cast<const std::uint32_t*>(words),count);
}
void LRC_SHADER_FASTCALL ReleasePixel(Driver3d* p,void*,std::int32_t handle) {
    dx9::ReleasePixelProgram(*Context(p).pixel,handle);
}
std::uint32_t LRC_SHADER_FASTCALL BindPixel(Driver3d* p,void*,std::int32_t handle) {
    return dx9::BindPixelProgram(*Context(p).pixel,handle);
}
std::uint32_t LRC_SHADER_FASTCALL PixelConstants(Driver3d* p,void*,std::uint32_t first,const float* values,std::uint32_t count) {
    return dx9::SetPixelProgramConstants(*Context(p).pixel,first,values,count);
}
std::uint32_t LRC_SHADER_FASTCALL PixelConstant(Driver3d* p,void*,std::uint32_t first,float r,float g,float b,float a) {
    // The verified +C4 body reloads and calls +C8 through this exact pointer.
    return dx9::SetPixelProgramConstant(reinterpret_cast<dx9::PixelConstantDriver*>(p),first,r,g,b,a);
}
std::uint32_t LRC_SHADER_FASTCALL Begin(Driver3d* p,void*) {return dx9::BeginStateBlock(*Context(p).blocks);}
std::int32_t LRC_SHADER_FASTCALL End(Driver3d* p,void*) {return dx9::EndStateBlock(*Context(p).blocks);}
std::uint32_t LRC_SHADER_FASTCALL Apply(Driver3d* p,void*,std::int32_t handle) {return dx9::ApplyStateBlock(*Context(p).blocks,handle);}
void LRC_SHADER_FASTCALL ReleaseBlock(Driver3d* p,void*,std::int32_t handle) {dx9::ReleaseStateBlock(*Context(p).blocks,handle);}

template<class Native,class Thunk> void Slot(Native& destination,Thunk thunk) {
    static_assert(sizeof(destination)==sizeof(thunk),"x86 native function pointer");
    std::memcpy(&destination,&thunk,sizeof(destination));
}
const Driver3dShaderMethods& Methods() {
    static const auto table=[] {
        Driver3dShaderMethods t{};
        Slot(t.LastError,LastError);
        Slot(t.CreateVertexProgram,CreateVertex);Slot(t.ReleaseVertexProgram,ReleaseVertex);
        Slot(t.BindVertexProgram,BindVertex);Slot(t.SetVertexProgramConstants,VertexConstants);
        Slot(t.CreatePixelProgram,CreatePixel);Slot(t.ReleasePixelProgram,ReleasePixel);
        Slot(t.BindPixelProgram,BindPixel);Slot(t.SetPixelProgramConstants,PixelConstants);
        Slot(t.SetPixelProgramConstant,PixelConstant);
        Slot(t.BeginStateBlock,Begin);Slot(t.EndStateBlock,End);
        Slot(t.ApplyStateBlock,Apply);Slot(t.ReleaseStateBlock,ReleaseBlock);
        return t;
    }();
    return table;
}
}
void ConnectShaderDriver(ShaderDriverBindings& binding,dx9::VertexRuntime& vertex,
    dx9::PixelRuntime& pixel,dx9::StateBlockRuntime& blocks,void* context,
    const char* (*lastError)(void*)) {
    binding.methods=&Methods();binding.vertex=&vertex;binding.pixel=&pixel;
    binding.blocks=&blocks;binding.errorContext=context;binding.lastError=lastError;
}
} // namespace dagor_native::shaders
