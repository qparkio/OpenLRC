#pragma once
#include "native_dx9_blocks.h"

namespace dagor_native::dx9 {
struct BufferResourceMethods {
    void (LRC_DX9_THISCALL* Delete)(BufferRecord*,std::uint32_t); //+00
    void (LRC_DX9_THISCALL* Release)(BufferRecord*); //+04,004B3F04
    std::uint32_t (LRC_DX9_THISCALL* ResourceType)(BufferRecord*); //+08
    void (LRC_DX9_THISCALL* PreLoad)(BufferRecord*); //+0C
    std::uint32_t (LRC_DX9_THISCALL* SizeBytes)(BufferRecord*); //+10
};
struct VertexBufferMethods:BufferResourceMethods {
    std::uint32_t (LRC_DX9_THISCALL* Lock)(VertexBufferRecord*,std::uint32_t,std::uint32_t,void**,std::uint32_t); //+14
    std::uint32_t (LRC_DX9_THISCALL* Unlock)(VertexBufferRecord*); //+18
    void (LRC_DX9_THISCALL* Swap)(VertexBufferRecord*); //+1C
    std::uint32_t (LRC_DX9_THISCALL* Enable)(VertexBufferRecord*); //+20
    std::uint32_t (LRC_DX9_THISCALL* Disable)(VertexBufferRecord*); //+24
    std::uint32_t (LRC_DX9_THISCALL* IsEnabled)(VertexBufferRecord*); //+28
};
struct IndexBufferMethods:BufferResourceMethods {
    std::uint32_t (LRC_DX9_THISCALL* Lock16)(IndexBufferRecord*,std::uint32_t,std::uint32_t,void**,std::uint32_t); //+14
    std::uint32_t (LRC_DX9_THISCALL* Lock32)(IndexBufferRecord*,std::uint32_t,std::uint32_t,void**,std::uint32_t); //+18
    std::uint32_t (LRC_DX9_THISCALL* Unlock)(IndexBufferRecord*); //+1C
    void (LRC_DX9_THISCALL* Swap)(IndexBufferRecord*); //+20
    std::uint32_t (LRC_DX9_THISCALL* Flags)(IndexBufferRecord*); //+24
    std::uint32_t (LRC_DX9_THISCALL* Enable)(IndexBufferRecord*); //+28
    std::uint32_t (LRC_DX9_THISCALL* Disable)(IndexBufferRecord*); //+2C
    std::uint32_t (LRC_DX9_THISCALL* IsEnabled)(IndexBufferRecord*); //+30
};
const VertexBufferMethods& RecoveredVertexBufferMethods(); //00A120E4
const IndexBufferMethods& RecoveredIndexBufferMethods(); //00A120B0
const BufferResourceMethods& RecoveredBufferBaseMethods(); //00A111A0, shared resource base
// One relocated module-global runtime. Its device pointer is published by
// PublishDevicePointer together with the other typed views of009B7DC8.
BufferRuntime* ActivateBufferDispatch(BufferRuntime*);
// Shared original virtual-release thunk; a null receiver is an explicit no-op.
void ReleaseBufferResource(BufferRecord*); //004B3F04
// Runtime overloads reload the original mutable device global after callbacks.
void SwapVertexBuffer(VertexBufferRecord&,BufferRuntime&);
void SwapIndexBuffer(IndexBufferRecord&,BufferRuntime&);
bool EnableVertexBuffer(VertexBufferRecord&,BufferRuntime&);
bool EnableIndexBuffer(IndexBufferRecord&,BufferRuntime&);
#if UINTPTR_MAX==0xffffffffu
static_assert(sizeof(BufferResourceMethods)==0x14);
static_assert(sizeof(VertexBufferMethods)==0x2c && sizeof(IndexBufferMethods)==0x34);
static_assert(offsetof(VertexBufferMethods,Swap)==0x1c && offsetof(IndexBufferMethods,Swap)==0x20);
#endif
} // namespace dagor_native::dx9
