#include "../../include/native_dx9_buffer_dispatch.h"
#include "../../include/native_dx9_texture_objects.h"
#include <cassert>
#include <cstdlib>
#include <cstring>

namespace dagor_native::dx9 {
void ReleaseBufferResource(BufferRecord* resource) {
    if(resource)static_cast<const BufferResourceMethods*>(resource->vtableIdentity)->Delete(resource,1);
}
namespace {
BufferRuntime* active=nullptr;
BufferRuntime& Active(){assert(active);return *active;}
VertexBufferRecord& Vertex(BufferRecord* p){return *static_cast<VertexBufferRecord*>(p);}
IndexBufferRecord& Index(BufferRecord* p){return *static_cast<IndexBufferRecord*>(p);}
#if defined(_MSC_VER) && defined(_M_IX86)
#define BUFFER_THUNK __fastcall
#define BUFFER_EDX ,void*
#else
#define BUFFER_THUNK LRC_DX9_THISCALL
#define BUFFER_EDX
#endif
void BUFFER_THUNK DeleteVertex(BufferRecord* p BUFFER_EDX,std::uint32_t flags){DeleteVertexBuffer(Vertex(p),flags,Active());}
void BUFFER_THUNK DeleteIndex(BufferRecord* p BUFFER_EDX,std::uint32_t flags){DeleteIndexBuffer(Index(p),flags,Active());}
void BUFFER_THUNK DeleteBase(BufferRecord* p BUFFER_EDX,std::uint32_t flags){
    // The original base method007E79EC is shared by textures and buffers.
    // Its recovered body only touches the leading vptr and delete callback.
    TextureObjectRuntime view;view.deletedResourceMethods=reinterpret_cast<const TextureResourceMethods*>(&RecoveredBufferBaseMethods());
    view.deleteObject=Active().deleteObject;view.deleteContext=Active().deleteContext;
    DeleteTextureResourceBase(*reinterpret_cast<TextureResourceRecord*>(p),flags,view);
}
void BUFFER_THUNK Release(BufferRecord* p BUFFER_EDX){ReleaseBufferResource(p);}
std::uint32_t BUFFER_THUNK VertexType(BufferRecord* BUFFER_EDX){return VertexBufferResourceType();}
std::uint32_t BUFFER_THUNK IndexType(BufferRecord* BUFFER_EDX){return IndexBufferResourceType();}
void BUFFER_THUNK Preload(BufferRecord* p BUFFER_EDX){PreLoadBuffer(*p);}
std::uint32_t BUFFER_THUNK VertexSize(BufferRecord* p BUFFER_EDX){return VertexBufferSize(Vertex(p));}
std::uint32_t BUFFER_THUNK IndexSize(BufferRecord* p BUFFER_EDX){return IndexBufferSize(Index(p));}
std::uint32_t BUFFER_THUNK VertexLock(VertexBufferRecord* p BUFFER_EDX,std::uint32_t offset,std::uint32_t bytes,void** out,std::uint32_t flags){return LockVertexBuffer(*p,offset,bytes,out,flags,Active().errors);}
std::uint32_t BUFFER_THUNK IndexLock16(IndexBufferRecord* p BUFFER_EDX,std::uint32_t offset,std::uint32_t bytes,void** out,std::uint32_t flags){return LockIndexBuffer16(*p,offset,bytes,out,flags,Active().errors);}
std::uint32_t BUFFER_THUNK IndexLock32(IndexBufferRecord* p BUFFER_EDX,std::uint32_t offset,std::uint32_t bytes,void** out,std::uint32_t flags){return LockIndexBuffer32(*p,offset,bytes,out,flags,Active().errors);}
std::uint32_t BUFFER_THUNK VertexUnlock(VertexBufferRecord* p BUFFER_EDX){return UnlockVertexBuffer(*p,Active().errors);}
std::uint32_t BUFFER_THUNK IndexUnlock(IndexBufferRecord* p BUFFER_EDX){return UnlockIndexBuffer(*p,Active().errors);}
void BUFFER_THUNK VertexSwap(VertexBufferRecord* p BUFFER_EDX){SwapVertexBuffer(*p,Active());}
void BUFFER_THUNK IndexSwap(IndexBufferRecord* p BUFFER_EDX){SwapIndexBuffer(*p,Active());}
std::uint32_t BUFFER_THUNK VertexEnable(VertexBufferRecord* p BUFFER_EDX){return EnableVertexBuffer(*p,Active());}
std::uint32_t BUFFER_THUNK IndexEnable(IndexBufferRecord* p BUFFER_EDX){return EnableIndexBuffer(*p,Active());}
std::uint32_t BUFFER_THUNK VertexDisable(VertexBufferRecord* p BUFFER_EDX){return DropVertexGpuCopy(*p);}
std::uint32_t BUFFER_THUNK IndexDisable(IndexBufferRecord* p BUFFER_EDX){return DropIndexGpuCopy(*p);}
std::uint32_t BUFFER_THUNK VertexEnabled(VertexBufferRecord* p BUFFER_EDX){return IsVertexBufferEnabled(*p);}
std::uint32_t BUFFER_THUNK IndexEnabled(IndexBufferRecord* p BUFFER_EDX){return IsIndexBufferEnabled(*p);}
std::uint32_t BUFFER_THUNK IndexFlags(IndexBufferRecord* p BUFFER_EDX){return IndexBufferFlags(*p);}
void BUFFER_THUNK PureVoid(BufferRecord* BUFFER_EDX){std::abort();}
std::uint32_t BUFFER_THUNK PureWord(BufferRecord* BUFFER_EDX){std::abort();}
template<class A,class B>void Connect(A& to,B from){static_assert(sizeof(to)==sizeof(from));std::memcpy(&to,&from,sizeof(to));}
VertexBufferMethods MakeVertex(){VertexBufferMethods m{};Connect(m.Delete,DeleteVertex);Connect(m.Release,Release);Connect(m.ResourceType,VertexType);Connect(m.PreLoad,Preload);Connect(m.SizeBytes,VertexSize);
    Connect(m.Lock,VertexLock);Connect(m.Unlock,VertexUnlock);Connect(m.Swap,VertexSwap);Connect(m.Enable,VertexEnable);Connect(m.Disable,VertexDisable);Connect(m.IsEnabled,VertexEnabled);return m;}
IndexBufferMethods MakeIndex(){IndexBufferMethods m{};Connect(m.Delete,DeleteIndex);Connect(m.Release,Release);Connect(m.ResourceType,IndexType);Connect(m.PreLoad,Preload);Connect(m.SizeBytes,IndexSize);
    Connect(m.Lock16,IndexLock16);Connect(m.Lock32,IndexLock32);Connect(m.Unlock,IndexUnlock);Connect(m.Swap,IndexSwap);Connect(m.Flags,IndexFlags);Connect(m.Enable,IndexEnable);Connect(m.Disable,IndexDisable);Connect(m.IsEnabled,IndexEnabled);return m;}
BufferResourceMethods MakeBase(){BufferResourceMethods m{};Connect(m.Delete,DeleteBase);Connect(m.Release,PureVoid);Connect(m.ResourceType,PureWord);Connect(m.PreLoad,PureVoid);Connect(m.SizeBytes,PureWord);return m;}
} // namespace
const VertexBufferMethods& RecoveredVertexBufferMethods(){static const auto m=MakeVertex();return m;}
const IndexBufferMethods& RecoveredIndexBufferMethods(){static const auto m=MakeIndex();return m;}
const BufferResourceMethods& RecoveredBufferBaseMethods(){static const auto m=MakeBase();return m;}
BufferRuntime* ActivateBufferDispatch(BufferRuntime* runtime){auto* previous=active;active=runtime;if(runtime){runtime->vertexVtable=&RecoveredVertexBufferMethods();runtime->indexVtable=&RecoveredIndexBufferMethods();runtime->baseVtable=&RecoveredBufferBaseMethods();}return previous;}
} // namespace dagor_native::dx9
