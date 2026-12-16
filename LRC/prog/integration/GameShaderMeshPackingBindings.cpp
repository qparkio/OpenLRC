#include "GameShaderMeshPackingBindings.h"
#include "GameFoundationBridge.h"
#include "../GamePostFXNativeDependencies.h"
#include "Shaders/ShaderMeshFaceNormals.h"
#include "Shaders/ShaderMeshNormalGroups.h"
#include "game/GameVehicleNativeException.h"
#include <cstring>
#include <exception>
#include <list>
#include <vector>

namespace lrc::game {
namespace {
namespace sh=dagor_native::shaders;
using lrc_score_host::defaultAllocator;
using lrc_score_host::temporaryAllocator;
using lrc_score_host::insertArray;
using postfx_native_bindings::postfxSource00428c7c;
using RawHeader=ScoreNativeTable<std::uint8_t>;

// A scoped view owns no mesh memory. Native headers are published before an
// allocator callback and read back after it, including reentrant mutations.
class PackingView {
    struct Slot {
        RawHeader* native;
        foundation::RawStorage* semantic;
        foundation::ContainerAllocator** allocator;
    };
    struct Allocator {
        PackingView* owner;
        NativeScoreAllocator* native;
        foundation::ContainerAllocator semantic;
    };
    std::vector<Slot> slots;
    std::list<Allocator> allocators;
    NativeScoreAllocator** currentNative=nullptr;
    foundation::ContainerAllocator** currentSemantic=nullptr;
public:
    ~PackingView() { Publish(); }
    foundation::ContainerAllocator& Resolve(NativeScoreAllocator* native) {
        for(auto& value:allocators) if(value.native==native) return value.semantic;
        allocators.push_back({this,native,{}});
        auto& value=allocators.back();
        value.semantic={&value,
            [](void* context,std::uint32_t bytes)->void* {
                auto& a=*static_cast<Allocator*>(context);
                a.owner->Publish();
                try {
                    void* block=a.native->methods->allocate(a.native,bytes);
                    a.owner->Refresh(); return block;
                } catch(...) { a.owner->Refresh(); throw; }
            },
            [](void* context,void* block) {
                auto& a=*static_cast<Allocator*>(context);
                a.owner->Publish();
                try {
                    auto bytes=a.native->methods->blockSize(a.native,block);
                    a.owner->Refresh(); return bytes;
                } catch(...) { a.owner->Refresh(); throw; }
            },
            [](void* context,void* block,std::uint32_t bytes)->void* {
                auto& a=*static_cast<Allocator*>(context);
                a.owner->Publish();
                try {
                    void* result=a.native->methods->reallocate(a.native,block,bytes);
                    a.owner->Refresh(); return result;
                } catch(...) { a.owner->Refresh(); throw; }
            },
            [](void* context,void* block) {
                auto& a=*static_cast<Allocator*>(context);
                a.owner->Publish();
                try {
                    a.native->methods->release(a.native,block);
                    a.owner->Refresh();
                } catch(...) { a.owner->Refresh(); throw; }
            }};
        return value.semantic;
    }
    template<class T> void Bind(ScoreNativeTable<T>& native,sh::ShaderValueTable<T>& semantic) {
        slots.push_back({reinterpret_cast<RawHeader*>(&native),&semantic.storage,&semantic.allocator});
        RefreshSlot(slots.back());
    }
    void BindVertices(ScoreNativeTable<sh::ShaderMeshPoint3>& native,
        foundation::RawStorage& storage,foundation::ContainerAllocator*& allocator) {
        slots.push_back({reinterpret_cast<RawHeader*>(&native),&storage,&allocator});
        RefreshSlot(slots.back());
    }
    void Publish() noexcept {
        for(auto& slot:slots) {
            slot.native->capacity=slot.semantic->capacity;
            slot.native->count=slot.semantic->count;
            slot.native->entries=slot.semantic->data;
        }
    }
    void TrackCurrent(NativeScoreAllocator*& native,foundation::ContainerAllocator*& semantic) {
        currentNative=&native; currentSemantic=&semantic;
        semantic=&Resolve(native);
    }
    void Refresh() {
        for(auto& slot:slots) RefreshSlot(slot);
        if(currentNative) *currentSemantic=&Resolve(*currentNative);
    }
private:
    void RefreshSlot(Slot& slot) {
        *slot.semantic={slot.native->capacity,slot.native->count,slot.native->entries};
        *slot.allocator=&Resolve(slot.native->allocator);
    }
};

void* __cdecl packingFillBytes(void* destination,std::int32_t value,std::uint32_t bytes) {
    return std::memset(destination,value,bytes);
}
void* __cdecl packingCopyBytes(void* destination,const void* source,std::uint32_t bytes) {
    return std::memmove(destination,source,bytes);
}
void __fastcall packingFreeMemory(void* memory) {GameFoundationBridge::Required().ReleaseAnyMemory(memory);}
void __cdecl packingDeleteMemory(void* memory) {GameFoundationBridge::Required().ReleaseAnyMemory(memory);}
void __fastcall packingReleaseCaptured(const RawHeader* table) {
    if(table->entries)table->allocator->methods->release(table->allocator,table->entries);
}
std::uint8_t __fastcall packingBuildFaceNormals(NativeGameMeshPacking* mesh) {
    sh::ShaderMeshFaceNormalsInput input;
    PackingView view;
    view.Bind(mesh->vertices,input.vertices);
    view.Bind(mesh->faces,input.faces);
    view.Bind(mesh->faceNormals,input.faceNormals);
    return sh::BuildShaderMeshFaceNormals(input);
}
#include "GameShaderMeshPackingBodies.inc"
#include "GameShaderMeshPackingUnwindActions.inc"
#include "GameShaderMeshPackingUnwindInfo.inc"
}

NativeGameMeshPacking* __fastcall ConstructGameMeshPacking(NativeGameMeshPacking* mesh) {
    auto* headers=reinterpret_cast<RawHeader*>(mesh);
    std::int32_t completed=0;
    try {
        for(;completed<31;++completed) {
            auto* allocator=GameFoundationBridge::Required().RequiredDefaultAllocator();
            headers[completed].initialize(allocator);
        }
    } catch(...) {
        // Native vector/outer FH3 unwinds completed headers backwards. A second
        // exception during cleanup terminates through the CRT boundary.
        try {
            while(completed) {
                auto& header=headers[--completed];
                if(header.entries) header.allocator->methods->release(header.allocator,header.entries);
            }
        } catch(...) { std::terminate(); }
        throw;
    }
    return mesh;
}
__declspec(naked) std::uint8_t __fastcall ResizeGameMeshFaces(NativeGameMeshPacking*,void*,std::int32_t) {
    __asm { jmp meshPackingNative0069a968 }
}
__declspec(naked) void __fastcall DestroyGameMeshPacking(NativeGameMeshPacking*) {
    __asm {jmp postfxSource00428c7c}
}
__declspec(naked) std::uint32_t __fastcall ReorderGameMeshFaces(NativeGameMeshPacking*,void*,
    const std::int32_t*,std::int32_t,std::int32_t) {__asm {jmp meshPackingNative0069b4cc}}
__declspec(naked) std::uint32_t __fastcall BuildGameMeshVertexFaceMap(NativeGameMeshPacking*,void*,
    NativeGameVertexFaceMap*,std::int32_t,std::int32_t) {__asm {jmp meshPackingNative0069f48c}}
__declspec(naked) void __fastcall DestroyGameMeshVertexFaceMap(NativeGameVertexFaceMap*) {
    __asm {jmp meshPackingNative0069f3e8}
}
__declspec(naked) std::uint8_t __fastcall BuildGameMeshNormals(NativeGameMeshPacking*) {
    __asm { jmp meshPackingNative0069ae14 }
}
std::uint8_t __fastcall BuildGameMeshNormalGroups(NativeGameMeshPacking* mesh) {
    sh::ShaderMeshNormalGroupsInput input;
    PackingView view;
    view.BindVertices(mesh->vertices,input.vertices,input.vertexAllocator);
    view.Bind(mesh->faces,input.faces);
    view.Bind(mesh->faceWords,input.faceWords);
    view.Bind(mesh->groupOffsets,input.groupOffsets);
    view.Bind(mesh->groupCorners,input.corners);
    view.Bind(mesh->faceNormals,input.faceNormals);
    view.Bind(mesh->groupNormals,input.groupNormals);
    auto* temporary=&view.Resolve(lrc_score_host::defaultAllocator);
    view.TrackCurrent(lrc_score_host::defaultAllocator,temporary);
    return sh::BuildShaderMeshNormalGroups(input,temporary);
}
namespace postfx_native_bindings {
__declspec(naked) void postfxDependency0069a740() { __asm { jmp ConstructGameMeshPacking } }
__declspec(naked) void postfxDependency0069a968() { __asm { jmp ResizeGameMeshFaces } }
__declspec(naked) void postfxDependency0069ae14() { __asm { jmp BuildGameMeshNormals } }
__declspec(naked) void postfxDependency0069e7f8() { __asm { jmp BuildGameMeshNormalGroups } }
}
}
#include "GameShaderMeshPackingBindings.lifted_thunks.inc"
