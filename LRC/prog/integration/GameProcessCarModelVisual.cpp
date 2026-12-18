#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include "GameProcessCarModelVisual.h"
#include "GameProcessFoundation.h"
#include "GameProcessActorEngine.h"
#include "GameProcessShaderLibrary.h"
#include "GameProcessShaderMaterials.h"
#include "GameProcessTextureResources.h"
#include "GameProcessPaintResources.h"
#include "GameProcessTunerResources.h"
#include "LrcLog.h"
#include "game/GameTrackStorage.h"
#include "recovery/managed_textures.h"
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstring>
#include <limits>
#include <unordered_map>
#include <vector>

namespace lrc::game {
namespace {
namespace sh = dagor_native::shaders;
//Only actual native prefixes are converted to their common reference view.
//The existing semantic Engine DObject hierarchy is not used in this file.
template<class T> NativeActorReferenceObject* Ref(T* value) {
    return reinterpret_cast<NativeActorReferenceObject*>(value);
}
struct NativeGraphContext;
std::unordered_map<NativeActorReferenceObject*, NativeGraphContext*> graphOwners;
NativeGraphContext& Owner(NativeActorReferenceObject* object) {
    const auto found = graphOwners.find(object);
    if (found == graphOwners.end()) throw resources::ResourceError("Native model graph has no live owner");
    return *found->second;
}
void __fastcall DestroyNode(NativeActorReferenceObject*, void*, std::uint32_t);
void __fastcall DestroyScene(NativeActorReferenceObject*, void*, std::uint32_t);
void __fastcall DestroyVisual(NativeActorReferenceObject*, void*, std::uint32_t);
void __fastcall DestroyLodResource(NativeActorReferenceObject*, void*, std::uint32_t);
std::uint8_t __fastcall NodeIsClass(NativeActorReferenceObject*, void*, std::uint32_t);
std::uint8_t __fastcall SceneIsClass(NativeActorReferenceObject*, void*, std::uint32_t);
std::uint8_t __fastcall VisualIsClass(NativeActorReferenceObject*, void*, std::uint32_t);
std::uint8_t __fastcall LodIsClass(NativeActorReferenceObject*, void*, std::uint32_t);
const char* __fastcall NodeName(NativeActorReferenceObject*, void*) { return "ShaderMeshResource"; } //008930bc
const char* __fastcall SceneName(NativeActorReferenceObject*, void*) { return "DynamicRenderableSceneResource"; } //00688984
const char* __fastcall VisualName(NativeActorReferenceObject*, void*) { return "DynPaintResource"; } //0041b410
const char* __fastcall LodName(NativeActorReferenceObject*, void*) { return "DynamicRenderableSceneLodsResource"; } //0041b398
std::uint32_t __fastcall QueryZero(NativeActorReferenceObject*, void*, std::uint32_t) { return 0; } //0048fda8 RET4
void __fastcall UnusedNodeMethod(NativeActorReferenceObject*, void*, std::uint32_t, std::uint32_t) {} //0070310c RET8
void __fastcall PrepareScene(NativeActorReferenceObject*, void*, NativeActorSceneInstance*) {} //004010c4 RET4
[[noreturn]] void __fastcall UnsupportedNodeMethod(NativeActorReferenceObject*, void*) {
    throw resources::ResourceError("Native static-node clone/read requires its genuine shader-mesh continuation");
}
[[noreturn]] void __fastcall UnsupportedSceneMethod(NativeActorReferenceObject*, void*) {
    throw resources::ResourceError("Native scene mutation/read requires its genuine original continuation");
}
[[noreturn]] void __fastcall UnsupportedVisualMethod(NativeActorReferenceObject*, void*) {
    throw resources::ResourceError("Native DYNP visual requires its original paint/render continuation");
}
void __fastcall SubmitSceneFirst(NativeActorReferenceObject*, void*, NativeActorSceneInstance*, std::uint32_t);
void __fastcall SubmitSceneSecond(NativeActorReferenceObject*, void*, NativeActorSceneInstance*, std::uint32_t);
void __fastcall BuildNode(NativeActorReferenceObject*, void*, NativeGameMaterialElementProgress*, NativeGameMeshVertexFactory*);
NativeActorReferenceObject* __fastcall CloneNode(NativeActorReferenceObject*,void*);
void __fastcall CloneSceneNodes(NativeActorReferenceObject*,void*);
NativeActorReferenceObject* __fastcall CloneScene(NativeActorReferenceObject*,void*);
void __fastcall CloneLodScenes(NativeActorReferenceObject*,void*);
NativeActorReferenceObject* __fastcall CloneLod(NativeActorReferenceObject*,void*);
NativeActorReferenceObject* __fastcall CloneVisual(NativeActorReferenceObject*,void*);
void __fastcall DestroySkinnedNode(NativeActorReferenceObject*,void*,std::uint32_t);
void __fastcall BuildSkinnedNode(NativeActorReferenceObject*,void*,NativeGameMaterialElementProgress*,NativeGameMeshVertexFactory*);
NativeActorReferenceObject* __fastcall CloneSkinnedNode(NativeActorReferenceObject*,void*);

using Dispatch = std::array<std::uintptr_t,18>;
Dispatch Methods(void* destroy, void* isClass, void* name, void* unavailable) {
    Dispatch result{};
    std::memcpy(result.data(), &ActorReferenceMethods(), sizeof(NativeActorReferenceMethods));
    result[0] = reinterpret_cast<std::uintptr_t>(destroy);
    result[4] = reinterpret_cast<std::uintptr_t>(isClass);
    result[5] = reinterpret_cast<std::uintptr_t>(name);
    result[6] = reinterpret_cast<std::uintptr_t>(&QueryZero);
    for (std::size_t slot=7;slot<result.size();++slot) result[slot]=reinterpret_cast<std::uintptr_t>(unavailable);
    return result;
}
const Dispatch& NodeMethods() {
    static const Dispatch methods = [] {
        auto result=Methods(reinterpret_cast<void*>(&DestroyNode),reinterpret_cast<void*>(&NodeIsClass),
            reinterpret_cast<void*>(&NodeName),reinterpret_cast<void*>(&UnsupportedNodeMethod));
        result[7]=reinterpret_cast<std::uintptr_t>(&UnusedNodeMethod);
        result[8]=reinterpret_cast<std::uintptr_t>(&CloneNode);
        result[9]=reinterpret_cast<std::uintptr_t>(&BuildNode);
        return result;
    }();
    return methods;
}
const Dispatch& SkinnedNodeMethods() {
    static const Dispatch methods=[] {
        auto result=Methods(reinterpret_cast<void*>(&DestroySkinnedNode),reinterpret_cast<void*>(&NodeIsClass),
            reinterpret_cast<void*>(&NodeName),reinterpret_cast<void*>(&UnsupportedNodeMethod));
        result[7]=reinterpret_cast<std::uintptr_t>(&UnusedNodeMethod);
        result[8]=reinterpret_cast<std::uintptr_t>(&CloneSkinnedNode);
        result[9]=reinterpret_cast<std::uintptr_t>(&BuildSkinnedNode);
        return result;
    }();
    return methods;
}
const Dispatch& SceneMethods() {
    static const Dispatch methods = [] {
        auto result=Methods(reinterpret_cast<void*>(&DestroyScene),reinterpret_cast<void*>(&SceneIsClass),
            reinterpret_cast<void*>(&SceneName),reinterpret_cast<void*>(&UnsupportedSceneMethod));
        result[9]=reinterpret_cast<std::uintptr_t>(&PrepareScene);
        result[10]=reinterpret_cast<std::uintptr_t>(&SubmitSceneFirst);
        result[11]=reinterpret_cast<std::uintptr_t>(&SubmitSceneSecond);
        result[12]=reinterpret_cast<std::uintptr_t>(&CloneSceneNodes);
        result[13]=reinterpret_cast<std::uintptr_t>(&CloneScene);
        return result;
    }();
    return methods;
}
const Dispatch& VisualMethods() {
    static const Dispatch methods=[] {
        auto result=Methods(reinterpret_cast<void*>(&DestroyVisual),reinterpret_cast<void*>(&VisualIsClass),
            reinterpret_cast<void*>(&VisualName),reinterpret_cast<void*>(&UnsupportedVisualMethod));
        result[10]=reinterpret_cast<std::uintptr_t>(&CloneLodScenes); //0068C9A0, same native base prefix
        result[11]=reinterpret_cast<std::uintptr_t>(&CloneVisual); //0041B468
        return result;
    }();
    return methods;
}
const Dispatch& LodMethods() {
    static const Dispatch methods=[] {
        auto result=Methods(reinterpret_cast<void*>(&DestroyLodResource),reinterpret_cast<void*>(&LodIsClass),
            reinterpret_cast<void*>(&LodName),reinterpret_cast<void*>(&UnsupportedVisualMethod));
        result[10]=reinterpret_cast<std::uintptr_t>(&CloneLodScenes);
        result[11]=reinterpret_cast<std::uintptr_t>(&CloneLod);
        return result;
    }();
    return methods;
}
template<class T> struct HeldRef {
    T* object = nullptr;
    explicit HeldRef(T* value = nullptr) : object(value) { if(object)AddActorReference(Ref(object)); }
    ~HeldRef() {if(object)ReleaseActorReference(Ref(object));}
    HeldRef(const HeldRef&) = delete;
    HeldRef& operator=(const HeldRef&) = delete;
    HeldRef(HeldRef&& previous) noexcept : object(previous.object) {previous.object=nullptr;}
};
template<class T> void ReleaseSlot(T*& slot) {
    auto* old=slot;slot=nullptr;if(old)ReleaseActorReference(Ref(old));
}
void BindController(NativeGarageMaterialController* controller,NativeGarageVisualResource* visual) {
    if(!controller)return;
    using Bind=void(__thiscall*)(NativeGarageMaterialController*,NativeGarageVisualResource*);
    const auto* methods=reinterpret_cast<const std::uintptr_t*>(controller->methods);
    if(!methods||!methods[0x1c/4])throw resources::ResourceError("Original model controller has no native binder+1c");
    reinterpret_cast<Bind>(methods[0x1c/4])(controller,visual);
}
//0055BA28 drops these temporary factory refs by resource ID, after the native
//visual/paint owner has retained its DObject. Additional Texture handles have
//no corresponding ReleaseId in the original loop and do not use this guard.
struct ResourceIdLease {
    resources::GameResources& resources;
    std::int32_t id;
    bool active=true;
    ResourceIdLease(resources::GameResources& owner,std::int32_t value):resources(owner),id(value){}
    ~ResourceIdLease() {
        if(active)try{resources.ReleaseId(id);}catch(...){} //preserve the original failure while unwinding
    }
    void Release() {active=false;resources.ReleaseId(id);}
    ResourceIdLease(const ResourceIdLease&)=delete;
    ResourceIdLease& operator=(const ResourceIdLease&)=delete;
};
struct PartName {
    NativeScoreString value{};
    PartName(const char* text,NativeScoreAllocator& allocator) {
        value.allocator=&allocator;
        if(!text)return; //native unnamed child keeps the fresh String empty
        const auto bytes=std::strlen(text)+1;
        if(bytes>std::size_t(std::numeric_limits<std::int32_t>::max()))
            throw resources::ResourceError("Original paint part name exceeds native String storage");
        const NativeScoreString borrowed{0,static_cast<std::int32_t>(bytes),const_cast<char*>(text),&allocator};
        track_storage::CopyConstruct(value,borrowed);
        if(value.count!=static_cast<std::int32_t>(bytes))throw std::bad_alloc();
    }
    ~PartName(){track_storage::Release(value);}
    PartName(const PartName&)=delete;
    PartName& operator=(const PartName&)=delete;
};
template<class T> T* Reserve(NativeScoreAllocator& allocator) {
    auto* result=static_cast<T*>(allocator.methods->allocate(&allocator,sizeof(T)));
    if(!result)throw std::bad_alloc();
    *result={};return result;
}
template<class T> void ReserveRows(ScoreNativeTable<T>& table,std::size_t count) {
    if(count>0x7fffffffu/sizeof(T))throw resources::ResourceError("Native model table exceeds original x86 allocation");
    if(!count)return;
    table.entries=static_cast<T*>(table.allocator->methods->allocate(table.allocator,static_cast<std::uint32_t>(count*sizeof(T))));
    if(!table.entries)throw std::bad_alloc();
    table.capacity=table.allocator->methods->blockSize(table.allocator,table.entries)/sizeof(T);
    if(table.capacity<static_cast<std::int32_t>(count))throw resources::ResourceError("Captured model allocator returned undersized table");
    std::memset(table.entries,0,count*sizeof(T));
}
struct NativeGraphContext {
    GameProcessFoundation& foundation;
    GameProcessActorEngine& actors;
    GameProcessShaderLibrary& library;
    GameProcessShaderMaterials& materials;
    sh::ShaderMeshDeclarationRuntime& declarations;
    std::int32_t serializedCount=0;
    sh::ShaderMeshPackingValueState packingValues{};
    const sh::ShaderMeshInputFace* sortFaces=nullptr;
    NativeGameMeshColorTransform color{};
    std::uint32_t meshClassWords[2]{};
    //Separate, actual original CRT cells. No invented reuse of ObjectClass1.
    std::uint32_t nodeClass=0xd89b17a4u; //00894c64 ->009b8a48
    std::uint32_t sceneClass=0x7ae6fd70u; //0068d52b ->009a1104
    std::uint32_t visualBaseClass=0xc03e9cc2u,visualClass=0x44594e50u; //0041e717/21
    GameNativeVertexDataServices vertices;
    GameShaderMeshServices meshes;
    GameCarModelSceneRenderer* renderer=nullptr;
    GameProcessPaintResources* paints=nullptr;
    GameProcessTunerResources* tuners=nullptr;
    bool active=false;

    NativeGraphContext(GameProcessFoundation& f,GameProcessActorEngine& a,GameProcessShaderLibrary& l,
        GameProcessShaderMaterials& m,sh::ShaderMeshDeclarationRuntime& d)
        :foundation(f),actors(a),library(l),materials(m),declarations(d),
          vertices({serializedCount},f.Bridge(),a.Services(),d),
          meshes(f.Bridge(),d,packingValues,sortFaces,color,meshClassWords){}
    std::size_t Live() const {
        return std::count_if(graphOwners.begin(),graphOwners.end(),[this](const auto& p){return p.second==this;});
    }
    template<class T> T* NewObject(NativeScoreAllocator& memory,const Dispatch& methods) {
        auto* value=Reserve<T>(memory);
        try {ConstructActorReference(*Ref(value));}
        catch(...){foundation.Bridge().ReleaseAnyMemory(value);throw;}
        try {graphOwners.emplace(Ref(value),this);}
        catch(...){DestroyActorReference(*Ref(value));foundation.Bridge().ReleaseAnyMemory(value);throw;}
        Ref(value)->methods=reinterpret_cast<const NativeActorReferenceMethods*>(methods.data());
        return value;
    }
    //0068CA80 and0068B410 copy the DObject flags without calling00687ED4.
    //Only the host ownership map records these copies; the native registry
    //retains the original unregistered-copy behavior.
    template<class T> T* NewCopyObject(NativeScoreAllocator& memory,const Dispatch& methods,
        const NativeActorReferenceObject& source) {
        auto* value=Reserve<T>(memory);
        Ref(value)->flags=source.flags;
        Ref(value)->methods=reinterpret_cast<const NativeActorReferenceMethods*>(methods.data());
        try{graphOwners.emplace(Ref(value),this);}
        catch(...){foundation.Bridge().ReleaseAnyMemory(value);throw;}
        return value;
    }
    void FillLods(const CarModelSceneData&,std::uint32_t,sh::MaterialTextureResolver&,
        ScoreNativeTable<NativeGarageLodChoice>&,foundation::NameMap32* (&)[3]);
    foundation::NameMap32* Names(const std::vector<std::string>& strings) {
        auto* value=Reserve<foundation::NameMap32>(*foundation.Bridge().RequiredScoreAllocator());
        try {InitializeActorNameMap(*value,foundation.Bridge().RequiredScoreAllocator(),0);}
        catch(...){foundation.Bridge().ReleaseAnyMemory(value);throw;}
        HeldRef<foundation::NameMap32> held(value);
        if(!strings.empty()) {
            auto* array=foundation.Bridge().RequiredScoreAllocator();
            auto* names=static_cast<char**>(array->methods->allocate(array,strings.size()*4));
            if(!names)throw std::bad_alloc();
            value->names=reinterpret_cast<std::uint32_t>(names);
            value->capacity=array->methods->blockSize(array,names)/4;
            std::memset(names,0,strings.size()*4);
            //00698B98 loads every string directly, preserving duplicate IDs.
            //AddNativeGameName would deduplicate and is deliberately not used.
            for(const auto& text:strings) {
                auto* stringsAllocator=foundation.Bridge().RequiredStringAllocator();
                auto* copy=static_cast<char*>(stringsAllocator->methods->allocate(stringsAllocator,text.size()+1));
                if(!copy)throw std::bad_alloc();
                std::memcpy(copy,text.c_str(),text.size()+1);
                names[value->count++]=copy;
            }
        }
        //Transfer a retained reference to the native visual's field.
        AddActorReference(Ref(value));
        return value;
    }
    NativeGameShaderMeshData* Input(const CarModelMeshData& source,
        const std::vector<HeldRef<NativeGameShaderMaterial>>& materialObjects,
        const std::vector<HeldRef<NativeGameGlobalVertexDataSource>>& sourceObjects) {
        auto* result=Reserve<NativeGameShaderMeshData>(*foundation.Bridge().RequiredScoreAllocator());
        ConstructGameShaderMeshData(result);
        try {
            auto fill=[&](ScoreNativeTable<NativeGameShaderMeshDataEntry>& table,const std::vector<CarModelMeshRow>& rows) {
                ReserveRows(table,rows.size());
                for(const auto& row:rows) {
                    auto& entry=table.entries[table.count];
                    entry.material=materialObjects.at(row.materialIndex).object;
                    entry.flags=0; //native row+04 is not serialized
                    entry.source=sourceObjects.at(row.vertexSourceIndex).object;
                    entry.sourceIndex=row.vertexSourceIndex;
                    entry.sequence=row.sourcePart;
                    entry.firstVertex=row.firstVertex;entry.vertexCount=row.vertexCount;
                    entry.firstFace=row.firstIndex;entry.faceCount=row.faceCount;
                    AddActorReference(Ref(entry.material));AddActorReference(Ref(entry.source));
                    ++table.count;
                }
            };
            fill(result->first,source.opaque);fill(result->second,source.transparent);
            return result;
        }catch(...){DestroyGameShaderMeshData(result);foundation.Bridge().ReleaseAnyMemory(result);throw;}
    }
};
std::uint8_t __fastcall NodeIsClass(NativeActorReferenceObject* object,void*,std::uint32_t id) {
    const auto& owner=Owner(object);return id==owner.nodeClass||id==owner.actors.ObjectClass();
}
std::uint8_t __fastcall SceneIsClass(NativeActorReferenceObject* object,void*,std::uint32_t id) {
    const auto& owner=Owner(object);return id==owner.sceneClass||id==owner.actors.ObjectClass();
}
std::uint8_t __fastcall VisualIsClass(NativeActorReferenceObject* object,void*,std::uint32_t id) {
    const auto& owner=Owner(object);return id==owner.visualClass||id==owner.visualBaseClass||id==owner.actors.ObjectClass();
}
std::uint8_t __fastcall LodIsClass(NativeActorReferenceObject* object,void*,std::uint32_t id) {
    const auto& owner=Owner(object);return id==owner.visualBaseClass||id==owner.actors.ObjectClass();
}
void UnregisterAndFree(NativeActorReferenceObject* object,std::uint32_t flags) {
    DestroyActorReference(*object);graphOwners.erase(object);
    if(flags&1)lrc_score_host::releaseAnyMemory(object);
}
void __fastcall DestroyNode(NativeActorReferenceObject* object,void*,std::uint32_t flags) {
    auto* node=reinterpret_cast<NativeCarModelStaticNode*>(object);
    if(node->input){DestroyGameShaderMeshData(node->input);lrc_score_host::releaseAnyMemory(node->input);node->input=nullptr;}
    if(node->mesh){DestroyGameShaderMesh(node->mesh);lrc_score_host::releaseAnyMemory(node->mesh);node->mesh=nullptr;}
    UnregisterAndFree(object,flags);
}
void __fastcall DestroySkinnedNode(NativeActorReferenceObject* object,void*,std::uint32_t flags) {
    auto* node=reinterpret_cast<NativeCarModelSkinnedNode*>(object);
    DestroyGameSkinnedShaderMesh(node->mesh);node->mesh=nullptr;
    DestroyGameSkinnedMeshData(node->input);node->input=nullptr;
    UnregisterAndFree(object,flags);
}
void __fastcall DestroyScene(NativeActorReferenceObject* object,void*,std::uint32_t flags) {
    auto* scene=reinterpret_cast<NativeCarModelScene*>(object);
    for(std::int32_t group=0;group<scene->groups.count;++group) {
        auto& current=scene->groups.entries[group];
        for(auto* nodes:{&current.nodes,&current.secondaryNodes}) {
            for(std::int32_t at=0;at<nodes->count;++at)ReleaseSlot(nodes->entries[at].node);
            nodes->release();
        }
    }
    scene->groups.release();
    for(std::int32_t at=0;at<scene->auxiliary.count;++at)ReleaseSlot(scene->auxiliary.entries[at]);
    scene->auxiliary.release();
    for(auto*& map:scene->names)ReleaseSlot(map);
    UnregisterAndFree(object,flags);
}
void __fastcall DestroyVisual(NativeActorReferenceObject* object,void*,std::uint32_t flags) {
    auto* visual=reinterpret_cast<NativeCarModelVisual*>(object);
    //0041ADA5..0041ADB0 releases borrowed model/node links before LODs/maps.
    BindController(visual->controller,nullptr);
    for(std::int32_t at=0;at<visual->lods.count;++at)ReleaseSlot(visual->lods.entries[at].resource);
    visual->lods.release();
    for(auto*& map:visual->names)ReleaseSlot(map);
    ReleaseSlot(visual->controller);ReleaseSlot(visual->paint);
    //0041C7CC rows0x74 contain only node/rotation indices, two affine matrices
    //and three angles. No nested strings or reference owners are present;
    //0041AD28 therefore frees the captured POD array directly.
    visual->parameters.release();visual->exclusions.release();
    if(visual->resourceName.characters)visual->resourceName.allocator->methods->release(visual->resourceName.allocator,visual->resourceName.characters);
    UnregisterAndFree(object,flags);
}
void __fastcall DestroyLodResource(NativeActorReferenceObject* object,void*,std::uint32_t flags) {
    auto* resource=reinterpret_cast<NativeCarModelLodResource*>(object);
    //0041AADC: NameMaps+24,+20,+1c first, then the native Ptr LOD array.
    for(std::int32_t map=2;map>=0;--map)ReleaseSlot(resource->names[map]);
    for(std::int32_t at=0;at<resource->lods.count;++at)ReleaseSlot(resource->lods.entries[at].resource);
    resource->lods.release();UnregisterAndFree(object,flags);
}
void RequireStaticClone(const NativeCarModelScene& scene,NativeGraphContext& owner) {
    for(std::int32_t i=0;i<scene.auxiliary.count;++i) {
        auto* node=scene.auxiliary.entries[i];
        if(node&&(&Owner(node)!=&owner||node->methods!=reinterpret_cast<const NativeActorReferenceMethods*>(SkinnedNodeMethods().data())))
            throw resources::ResourceError("Original auxiliary Clone requires its actual skinned-node owner");
    }
    for(std::int32_t group=0;group<scene.groups.count;++group)
        for(const auto* nodes:{&scene.groups.entries[group].nodes,&scene.groups.entries[group].secondaryNodes})
            for(std::int32_t at=0;at<nodes->count;++at) {
                const auto* node=nodes->entries[at].node;if(!node)continue;
                auto* reference=Ref(const_cast<NativeGarageSceneNode*>(node));
                if(&Owner(reference)!=&owner||!reference->methods->isClass(reference,owner.nodeClass))
                    throw resources::ResourceError("Original static node Clone requires its actual ShaderMeshResource owner");
            }
}
NativeActorReferenceObject* __fastcall CloneNode(NativeActorReferenceObject* object,void*) {
    auto& owner=Owner(object);auto& source=*reinterpret_cast<NativeCarModelStaticNode*>(object);
    if(!object->methods->isClass(object,owner.nodeClass))throw resources::ResourceError("Cannot copy a non-static native node as ShaderMeshResource");
    //00893C00/00893C8C calls00687ED4, unlike the two outer copy constructors.
    auto* result=owner.NewObject<NativeCarModelStaticNode>(*owner.foundation.Bridge().TemporaryAllocator(),NodeMethods());
    try {
        if(source.input) {
            result->input=Reserve<NativeGameShaderMeshData>(*owner.foundation.Bridge().RequiredDefaultAllocator());
            const std::array<ScoreNativeTable<NativeGameShaderMeshDataEntry>*,2> output{&result->input->first,&result->input->second};
            const std::array<const ScoreNativeTable<NativeGameShaderMeshDataEntry>*,2> input{&source.input->first,&source.input->second};
            for(std::size_t table=0;table<2;++table) {
                output[table]->initialize(input[table]->allocator);ReserveRows(*output[table],input[table]->count);
                for(std::int32_t at=0;at<input[table]->count;++at) {
                    auto& row=output[table]->entries[output[table]->count++];row=input[table]->entries[at];
                    if(row.material)AddActorReference(Ref(row.material));
                    if(row.source)AddActorReference(Ref(row.source));
                }
            }
        }
        if(source.mesh) {
            result->mesh=Reserve<NativeGameShaderMesh>(*owner.foundation.Bridge().RequiredScoreAllocator());
            const std::array<ScoreNativeTable<NativeGameShaderGeometry>*,2> output{&result->mesh->first,&result->mesh->second};
            const std::array<const ScoreNativeTable<NativeGameShaderGeometry>*,2> input{&source.mesh->first,&source.mesh->second};
            for(std::size_t table=0;table<2;++table) {
                output[table]->initialize(input[table]->allocator);ReserveRows(*output[table],input[table]->count);
                for(std::int32_t at=0;at<input[table]->count;++at) {
                    auto& row=output[table]->entries[output[table]->count++];row=input[table]->entries[at];
                    if(row.element)AddActorReference(Ref(row.element));
                    if(row.material)AddActorReference(Ref(row.material));
                    if(row.vertexData)AddActorReference(Ref(row.vertexData));
                }
            }
            result->mesh->totalFaces=source.mesh->totalFaces; //008942DB
        }
        return Ref(result);
    }catch(...){DestroyNode(Ref(result),nullptr,1);throw;}
}
void __fastcall CloneSceneNodes(NativeActorReferenceObject* object,void*) {
    auto& owner=Owner(object);auto& scene=*reinterpret_cast<NativeCarModelScene*>(object);
    RequireStaticClone(scene,owner); //host boundary before any unknown node mutation
    for(std::int32_t group=0;group<scene.groups.count;++group)
        for(auto* nodes:{&scene.groups.entries[group].nodes,&scene.groups.entries[group].secondaryNodes})
            for(std::int32_t at=0;at<nodes->count;++at) {
                auto& slot=nodes->entries[at].node;if(!slot)continue;
                HeldRef<NativeActorReferenceObject> copy(CloneNode(Ref(slot),nullptr));
                auto* old=slot;slot=reinterpret_cast<NativeGarageSceneNode*>(copy.object);
                AddActorReference(copy.object);ReleaseActorReference(Ref(old));
            }
    for(std::int32_t at=0;at<scene.auxiliary.count;++at) {
        auto*& slot=scene.auxiliary.entries[at];if(!slot)continue;
        HeldRef<NativeActorReferenceObject> copy(CloneSkinnedNode(slot,nullptr));
        auto* old=slot;slot=copy.object;AddActorReference(slot);ReleaseActorReference(old);
    }
}
NativeActorReferenceObject* __fastcall CloneScene(NativeActorReferenceObject* object,void*) {
    auto& owner=Owner(object);auto& source=*reinterpret_cast<NativeCarModelScene*>(object);
    RequireStaticClone(source,owner);
    auto* result=owner.NewCopyObject<NativeCarModelScene>(*owner.foundation.Bridge().RequiredScoreAllocator(),SceneMethods(),*object);
    try {
        for(std::size_t map=0;map<3;++map){result->names[map]=source.names[map];if(result->names[map])AddActorReference(Ref(result->names[map]));}
        result->groups.initialize(source.groups.allocator);result->auxiliary.initialize(source.auxiliary.allocator);
        ReserveRows(result->groups,source.groups.count);
        for(std::int32_t group=0;group<source.groups.count;++group) {
            const auto& from=source.groups.entries[group];auto& to=result->groups.entries[result->groups.count++];
            to.transformIndex=from.transformIndex;std::memcpy(to.unknown24,from.unknown24,sizeof to.unknown24);
            const std::array<ScoreNativeTable<NativeGarageSceneEntry>*,2> output{&to.nodes,&to.secondaryNodes};
            const std::array<const ScoreNativeTable<NativeGarageSceneEntry>*,2> input{&from.nodes,&from.secondaryNodes};
            for(std::size_t table=0;table<2;++table) {
                output[table]->initialize(input[table]->allocator);ReserveRows(*output[table],input[table]->count);
                for(std::int32_t at=0;at<input[table]->count;++at) {
                    auto& row=output[table]->entries[output[table]->count++];row=input[table]->entries[at];
                    if(row.node)AddActorReference(Ref(row.node));
                }
            }
        }
        ReserveRows(result->auxiliary,source.auxiliary.count);
        for(std::int32_t at=0;at<source.auxiliary.count;++at) {
            auto* node=source.auxiliary.entries[at];result->auxiliary.entries[result->auxiliary.count++]=node;
            if(node)AddActorReference(node);
        }
        CloneSceneNodes(Ref(result),nullptr); //the mandatory0068B6D0 tail
        return Ref(result);
    }catch(...){DestroyScene(Ref(result),nullptr,1);throw;}
}
void __fastcall CloneLodScenes(NativeActorReferenceObject* object,void*) {
    auto& resource=*reinterpret_cast<NativeCarModelLodResource*>(object);
    auto& owner=Owner(object);
    for(std::int32_t at=0;at<resource.lods.count;++at)if(resource.lods.entries[at].resource)
        RequireStaticClone(*reinterpret_cast<NativeCarModelScene*>(resource.lods.entries[at].resource),owner);
    for(std::int32_t at=0;at<resource.lods.count;++at) {
        auto& slot=resource.lods.entries[at].resource;if(!slot)continue;
        HeldRef<NativeActorReferenceObject> copy(CloneScene(Ref(slot),nullptr));
        auto* old=slot;slot=reinterpret_cast<NativeGarageSceneResource*>(copy.object);
        AddActorReference(copy.object);ReleaseActorReference(Ref(old));
    }
}
NativeActorReferenceObject* __fastcall CloneLod(NativeActorReferenceObject* object,void*) {
    auto& owner=Owner(object);auto& source=*reinterpret_cast<NativeCarModelLodResource*>(object);
    for(std::int32_t at=0;at<source.lods.count;++at)if(source.lods.entries[at].resource)
        RequireStaticClone(*reinterpret_cast<NativeCarModelScene*>(source.lods.entries[at].resource),owner);
    auto* result=owner.NewCopyObject<NativeCarModelLodResource>(*owner.foundation.Bridge().RequiredScoreAllocator(),LodMethods(),*object);
    try {
        result->lods.initialize(source.lods.allocator);ReserveRows(result->lods,source.lods.count);
        for(std::int32_t at=0;at<source.lods.count;++at) {
            auto& row=result->lods.entries[result->lods.count++];row=source.lods.entries[at];
            if(row.resource)AddActorReference(Ref(row.resource));
        }
        for(std::size_t map=0;map<3;++map){result->names[map]=source.names[map];if(result->names[map])AddActorReference(Ref(result->names[map]));}
        CloneLodScenes(Ref(result),nullptr); //the mandatory0068CBFC tail
        return Ref(result);
    }catch(...){DestroyLodResource(Ref(result),nullptr,1);throw;}
}
void __fastcall SubmitSceneFirst(NativeActorReferenceObject* object,void*,NativeActorSceneInstance* instance,std::uint32_t flags) {
    auto& owner=Owner(object);
    if(!owner.renderer||!instance)throw resources::ResourceError("Original model scene submission0068A290 is not composed");
    owner.renderer->SubmitFirst(*reinterpret_cast<NativeCarModelScene*>(object),*instance,flags);
}
void __fastcall SubmitSceneSecond(NativeActorReferenceObject* object,void*,NativeActorSceneInstance* instance,std::uint32_t flags) {
    auto& owner=Owner(object);
    if(!owner.renderer||!instance)throw resources::ResourceError("Original model scene submission0068A7E8 is not composed");
    owner.renderer->SubmitSecond(*reinterpret_cast<NativeCarModelScene*>(object),*instance,flags);
}
// Native virtual+24 receives progress first, factory second (0041DC64..67:
// PUSH factory; PUSH 0; CALL [vtable+24]). Both interfaces have a first slot,
// so reversing them calls vertex acquisition with a diagnostic filename.
void __fastcall BuildNode(NativeActorReferenceObject* object,void*,NativeGameMaterialElementProgress* progress,NativeGameMeshVertexFactory* factory) {
    auto& owner=Owner(object);auto* node=reinterpret_cast<NativeCarModelStaticNode*>(object);
    if(!node->input)return; //original repeat guard after input has been consumed
    if(!owner.declarations.driver)throw resources::ResourceError("Original model mesh requires a live native GPU driver");
    auto* mesh=Reserve<NativeGameShaderMesh>(*owner.foundation.Bridge().RequiredScoreAllocator());
    mesh->first.initialize(owner.foundation.Bridge().RequiredDefaultAllocator());
    mesh->second.initialize(owner.foundation.Bridge().RequiredDefaultAllocator());
    try {BuildGameShaderMeshWithFactory(mesh,nullptr,node->input,nullptr,nullptr,factory,progress);}
    catch(...){DestroyGameShaderMesh(mesh);owner.foundation.Bridge().ReleaseAnyMemory(mesh);throw;}
    if(node->mesh){DestroyGameShaderMesh(node->mesh);owner.foundation.Bridge().ReleaseAnyMemory(node->mesh);}
    node->mesh=mesh;
    DestroyGameShaderMeshData(node->input);owner.foundation.Bridge().ReleaseAnyMemory(node->input);node->input=nullptr;
}
void __fastcall BuildSkinnedNode(NativeActorReferenceObject* object,void*,NativeGameMaterialElementProgress*,NativeGameMeshVertexFactory* factory) {
    auto& owner=Owner(object);auto* node=reinterpret_cast<NativeCarModelSkinnedNode*>(object);
    if(!node->input)return;
    if(!owner.declarations.driver)throw resources::ResourceError("Native skinned mesh requires its live GPU owner");
    auto* built=BuildGameSkinnedShaderMesh(*node->input,factory);
    DestroyGameSkinnedShaderMesh(node->mesh);node->mesh=built;
    DestroyGameSkinnedMeshData(node->input);node->input=nullptr;
    LrcLog("[SKINNED_MODEL] Built bones=%d palettes=%d first=%d second=%d\n",built->bones.count,built->palettes.count,built->mesh.first.count,built->mesh.second.count);
}
NativeActorReferenceObject* __fastcall CloneSkinnedNode(NativeActorReferenceObject* object,void*) {
    auto& owner=Owner(object);auto& source=*reinterpret_cast<NativeCarModelSkinnedNode*>(object);
    auto* node=owner.NewObject<NativeCarModelSkinnedNode>(*owner.foundation.Bridge().TemporaryAllocator(),SkinnedNodeMethods());
    try{if(source.input)node->input=CloneGameSkinnedMeshData(*source.input);
        if(source.mesh)node->mesh=CloneGameSkinnedShaderMesh(*source.mesh);return Ref(node);
    }catch(...){DestroySkinnedNode(Ref(node),nullptr,1);throw;}
}
bool RemapMaterial(NativeGameShaderMaterial* material,std::int32_t oldId,std::int32_t newId) {
    if(!material)return false;
    //0064B84C and0064D090 both dispatch native slot+70. In particular +7c
    //is a different method. This invokes the genuine material body, including
    //its texture-valued static variables and any already-created elements.
    using Remap=std::uint8_t(__thiscall*)(NativeGameShaderMaterial*,std::int32_t,std::int32_t);
    const auto* methods=reinterpret_cast<const std::uintptr_t*>(material->reference.methods);
    return reinterpret_cast<Remap>(methods[0x70/4])(material,oldId,newId)!=0;
}
bool RemapNode(NativeCarModelStaticNode& node,std::int32_t oldId,std::int32_t newId) {
    bool changed=false;
    if(node.input)for(const auto* rows:{&node.input->first,&node.input->second})
        for(std::int32_t at=0;at<rows->count;++at)
            changed=RemapMaterial(rows->entries[at].material,oldId,newId)||changed;
    if(node.mesh)for(const auto* rows:{&node.mesh->first,&node.mesh->second})
        for(std::int32_t at=0;at<rows->count;++at)
            changed=RemapMaterial(rows->entries[at].material,oldId,newId)||changed;
    return changed;
}
NativeCarModelVisual* CopyVisualData(NativeActorReferenceObject* object) {
    auto& owner=Owner(object);auto& source=*reinterpret_cast<NativeCarModelVisual*>(object);
    if(!object->methods->isClass(object,owner.visualClass))
        throw resources::ResourceError("Original DynPaint copy requires its genuine0x60 native visual");
    for(std::int32_t at=0;at<source.lods.count;++at)if(source.lods.entries[at].resource)
        RequireStaticClone(*reinterpret_cast<NativeCarModelScene*>(source.lods.entries[at].resource),owner);
    auto* result=owner.NewCopyObject<NativeCarModelVisual>(*owner.foundation.Bridge().RequiredScoreAllocator(),VisualMethods(),*object);
    try {
        result->lods.initialize(source.lods.allocator);ReserveRows(result->lods,source.lods.count);
        for(std::int32_t at=0;at<source.lods.count;++at) {
            auto& row=result->lods.entries[result->lods.count++];row=source.lods.entries[at];
            if(row.resource)AddActorReference(Ref(row.resource));
        }
        for(std::size_t map=0;map<3;++map){result->names[map]=source.names[map];if(result->names[map])AddActorReference(Ref(result->names[map]));}
        result->parameters.initialize(source.parameters.allocator);ReserveRows(result->parameters,source.parameters.count);
        if(source.parameters.count)std::memcpy(result->parameters.entries,source.parameters.entries,std::size_t(source.parameters.count)*sizeof(NativeCarModelParameter));
        result->parameters.count=source.parameters.count;
        result->exclusions.initialize(source.exclusions.allocator);ReserveRows(result->exclusions,source.exclusions.count);
        if(source.exclusions.count)std::memcpy(result->exclusions.entries,source.exclusions.entries,std::size_t(source.exclusions.count)*4);
        result->exclusions.count=source.exclusions.count;
        result->resourceName.allocator=source.resourceName.allocator;
        track_storage::CopyConstruct(result->resourceName,source.resourceName);
        if(result->resourceName.count!=source.resourceName.count)throw std::bad_alloc();
        CloneLodScenes(Ref(result),nullptr); //0041B8E6 virtual+28/0068C9A0
        return result;
    }catch(...){DestroyVisual(Ref(result),nullptr,1);throw;}
}
struct MaterialCopies {
    //0064D8C8 uses parallel old/new pointer tables to reuse one copy across
    //both geometry arrays and every LOD. Temporary strong refs merely protect
    //the C++ unwind path until the actual geometry Ptrs have retained copies.
    std::vector<NativeGameShaderMaterial*> old;
    std::vector<HeldRef<NativeGameShaderMaterial>> copied;
    NativeGameShaderMaterial* Copy(NativeGameShaderMaterial* material) {
        const auto found=std::find(old.begin(),old.end(),material);
        if(found!=old.end())return copied[found-old.begin()].object;
        using Clone=NativeGameShaderMaterial*(__thiscall*)(NativeGameShaderMaterial*);
        const auto* methods=reinterpret_cast<const std::uintptr_t*>(material->reference.methods);
        HeldRef<NativeGameShaderMaterial> next(reinterpret_cast<Clone>(methods[0x1c/4])(material)); //00651C78/00651D08
        if(!next.object)throw std::bad_alloc();
        old.push_back(material);
        try{copied.push_back(std::move(next));}catch(...){old.pop_back();throw;}
        return copied.back().object;
    }
};
void CopyPaintMaterialRows(ScoreNativeTable<NativeGameShaderGeometry>& rows,
    std::int32_t paintId,MaterialCopies& copies) {
    for(std::int32_t at=0;at<rows.count;++at) {
        auto& row=rows.entries[at];
        if(!RemapMaterial(row.material,paintId,paintId))continue; //0064D919 real texture-presence probe
        auto* replacement=copies.Copy(row.material);
        AddActorReference(Ref(replacement));ReleaseSlot(row.material);row.material=replacement;
        HeldRef<NativeGameShaderElement> element(AcquireGameShaderMaterialElement(replacement,nullptr,nullptr,nullptr,nullptr)); //native+5c, three null arguments
        if(!element.object)throw resources::ResourceError("Original paint material copy has no genuine shader element");
        AddActorReference(Ref(element.object));ReleaseSlot(row.element);row.element=element.object;
    }
}
void DetachPaintMaterials(NativeCarModelVisual& visual,std::int32_t paintId) {
    MaterialCopies copies;
    for(std::int32_t lod=0;lod<visual.lods.count;++lod) {
        auto* scene=reinterpret_cast<NativeCarModelScene*>(visual.lods.entries[lod].resource);if(!scene)continue;
        //0068AD04 visits primary nodes only. The prior clone preflight rejects
        //secondary/morph and auxiliary nodes rather than silently omitting them.
        for(std::int32_t group=0;group<scene->groups.count;++group) {
            auto& nodes=scene->groups.entries[group].nodes;
            for(std::int32_t at=0;at<nodes.count;++at) {
                auto* node=reinterpret_cast<NativeCarModelStaticNode*>(nodes.entries[at].node);
                if(!node||!RemapNode(*node,paintId,paintId)||!node->mesh)continue;
                CopyPaintMaterialRows(node->mesh->first,paintId,copies);
                CopyPaintMaterialRows(node->mesh->second,paintId,copies);
            }
        }
    }
}
void RequireVisualClone(NativeActorReferenceObject* object,NativeGraphContext& owner) {
    if(!owner.active||!owner.paints||!owner.tuners||!owner.declarations.driver)
        throw resources::ResourceError("Original DynPaint clone requires its real material/driver/paint/tuner owners");
    if(!object->methods->isClass(object,owner.visualClass))
        throw resources::ResourceError("Original DynPaint clone received a different native visual class");
    auto& source=*reinterpret_cast<NativeCarModelVisual*>(object);
    owner.paints->ValidateBorrowedDiffuse(source.paint);
    if(!source.paint->texture||source.paint->textureId<0)
        throw resources::ResourceError("Original DynPaint clone requires a genuinely created source paint texture");
    if(source.controller)owner.tuners->ValidateBorrowedTuner(reinterpret_cast<NativePaintModelTuner*>(source.controller));
    for(std::int32_t lod=0;lod<source.lods.count;++lod) {
        auto* scene=reinterpret_cast<NativeCarModelScene*>(source.lods.entries[lod].resource);if(!scene)continue;
        RequireStaticClone(*scene,owner);
        for(std::int32_t group=0;group<scene->groups.count;++group) {
            auto& entry=scene->groups.entries[group];
            if(entry.secondaryNodes.count)throw resources::ResourceError("Original DynPaint clone secondary skinned/morph continuation is not composed");
            for(std::int32_t at=0;at<entry.nodes.count;++at) {
                auto* node=reinterpret_cast<NativeCarModelStaticNode*>(entry.nodes.entries[at].node);
                if(node&&!node->mesh)throw resources::ResourceError("Original DynPaint clone requires BuildMeshes before paint-material detachment");
            }
        }
    }
}
NativeActorReferenceObject* __fastcall CloneVisual(NativeActorReferenceObject* object,void*) {
    auto& owner=Owner(object);RequireVisualClone(object,owner);
    const auto& source=*reinterpret_cast<NativeCarModelVisual*>(object);
    auto* result=CopyVisualData(object);
    try {
        DetachPaintMaterials(*result,source.paint->textureId); //0068AD04/0064D8C8
        if(source.controller) {
            using Clone=NativeGarageMaterialController*(__thiscall*)(NativeGarageMaterialController*);
            const auto* methods=reinterpret_cast<const std::uintptr_t*>(source.controller->methods);
            HeldRef<NativeGarageMaterialController> controller(reinterpret_cast<Clone>(methods[0x3c/4])(source.controller)); //00554818
            if(!controller.object)throw std::bad_alloc();
            AddActorReference(Ref(controller.object));result->controller=controller.object;
            BindController(controller.object,reinterpret_cast<NativeGarageVisualResource*>(result)); //0041BAA4
        }
        HeldRef<NativeGaragePaintableTexture> paint(owner.paints->CloneDiffuse(*source.paint)); //0041F5E4, creates genuine new texture
        if(!paint.object)throw std::bad_alloc();
        AddActorReference(Ref(paint.object));result->paint=paint.object;
        for(std::int32_t lod=0;lod<result->lods.count;++lod) {
            auto* scene=reinterpret_cast<NativeCarModelScene*>(result->lods.entries[lod].resource);if(!scene)continue;
            for(std::int32_t group=0;group<scene->groups.count;++group)
                for(std::int32_t at=0;at<scene->groups.entries[group].nodes.count;++at) {
                    auto* node=reinterpret_cast<NativeCarModelStaticNode*>(scene->groups.entries[group].nodes.entries[at].node);
                    if(node)(void)RemapNode(*node,source.paint->textureId,paint.object->textureId); //0068C62C
                }
        }
        return Ref(result);
    }catch(...){DestroyVisual(Ref(result),nullptr,1);throw;}
}
void NativeGraphContext::FillLods(const CarModelSceneData& data,std::uint32_t flags,
    sh::MaterialTextureResolver& textureResolver,ScoreNativeTable<NativeGarageLodChoice>& lods,
    foundation::NameMap32* (&names)[3]) {
    auto& owner=*this;
    data.Validate();
    std::vector<HeldRef<NativeGameShaderMaterial>> materials;materials.reserve(data.materials.size());
    for(const auto& source:data.materials){
        sh::MaterialDescription description{};
        try {
            if(!source.ReadDescription(owner.library.MaterialReader(),textureResolver,description))throw resources::ResourceError("Original model shader-class description is unavailable");
            auto* material=owner.materials.Construct(description);
            materials.emplace_back(material);
            sh::DestroyMaterialDescription(owner.library.MaterialReader(),description);
        }catch(...){sh::DestroyMaterialDescription(owner.library.MaterialReader(),description);throw;}
    }
    std::vector<HeldRef<NativeGameGlobalVertexDataSource>> sources;sources.reserve(data.vertices.size());
    for(const auto& source:data.vertices){
        auto* native=Reserve<NativeGameGlobalVertexDataSource>(*owner.foundation.Bridge().RequiredScoreAllocator());
        try{ConstructGameGlobalVertexDataSourceAt(native);}catch(...){owner.foundation.Bridge().ReleaseAnyMemory(native);throw;}
        HeldRef<NativeGameGlobalVertexDataSource> held(native);
        foundation::MemoryInput bytes(source.serialized.data(),static_cast<std::int32_t>(source.serialized.size()));
        LoadGameGlobalVertexDataSource(*native,bytes);
        if(bytes.Tell()!=static_cast<std::int32_t>(source.serialized.size()))throw resources::ResourceError("Native vertex source did not consume the original exact bytes");
        sources.push_back(std::move(held));
    }
    for(std::size_t map=0;map<3;++map)names[map]=owner.Names(data.nameMaps[map]);
    const auto selected=data.SelectedLods(flags);ReserveRows(lods,selected.size());
    for(const auto at:selected){
        const auto& source=data.lods[at];
        auto* scene=owner.NewObject<NativeCarModelScene>(*owner.foundation.Bridge().RequiredScoreAllocator(),SceneMethods());
        HeldRef<NativeCarModelScene> sceneGuard(scene);
        scene->groups.initialize(owner.foundation.Bridge().RequiredScoreAllocator());
        scene->auxiliary.initialize(owner.foundation.Bridge().RequiredScoreAllocator());
        for(std::size_t map=0;map<3;++map){scene->names[map]=names[map];AddActorReference(Ref(scene->names[map]));}
        ReserveRows(scene->groups,source.groups.size());
        for(const auto& group:source.groups){
            auto& nativeGroup=scene->groups.entries[scene->groups.count++];
            nativeGroup.nodes.initialize(owner.foundation.Bridge().RequiredScoreAllocator());
            nativeGroup.secondaryNodes.initialize(owner.foundation.Bridge().RequiredScoreAllocator());
            nativeGroup.transformIndex=group.transformId;
            ReserveRows(nativeGroup.nodes,group.nodes.size());
            for(const auto& sourceNode:group.nodes){
                auto* node=owner.NewObject<NativeCarModelStaticNode>(*owner.foundation.Bridge().TemporaryAllocator(),NodeMethods());
                HeldRef<NativeCarModelStaticNode> nodeGuard(node);
                node->input=owner.Input(sourceNode.mesh,materials,sources);
                auto& entry=nativeGroup.nodes.entries[nativeGroup.nodes.count++];
                entry.node=reinterpret_cast<NativeGarageSceneNode*>(node);entry.nameId=sourceNode.nameId;entry.excluded=0;
                AddActorReference(Ref(node));
            }
        }
        ReserveRows(scene->auxiliary,source.auxiliary.size());
        for(const auto& sourceNode:source.auxiliary) {
            if(!owner.declarations.driver)throw resources::ResourceError("Native skin selection requires the live driver capabilities");
            const auto limit=dagor_native::dx9::Methods(*owner.declarations.driver)
                .GetDriverCapabilities(owner.declarations.driver)->maxVertexShaderConstants;
            const CarModelSkinVariant* variant=nullptr;
            for(const auto& candidate:sourceNode.variants) {
                if(static_cast<std::int32_t>(limit)<candidate.vertexConstantLimit)break;
                variant=&candidate;
            }
            if(!variant)throw resources::ResourceError("Original skinned resource has no supported vertex-constant variant");
            auto* node=owner.NewObject<NativeCarModelSkinnedNode>(*owner.foundation.Bridge().TemporaryAllocator(),SkinnedNodeMethods());
            HeldRef<NativeCarModelSkinnedNode> nodeGuard(node);
            node->input=CreateGameSkinnedMeshData();
            auto* mesh=owner.Input(variant->mesh,materials,sources);
            node->input->mesh=*mesh;owner.foundation.Bridge().ReleaseAnyMemory(mesh); //transfer actual native row ownership
            auto& bones=node->input->bones;ReserveRows(bones,variant->bones.size());
            for(const auto& bone:variant->bones) {
                auto& row=bones.entries[bones.count++];std::memcpy(&row.bind,bone.bindMatrix.data(),48);row.transformId=bone.transformId;
            }
            auto& palettes=node->input->palettes;ReserveRows(palettes,variant->palettes.size());
            for(const auto& palette:variant->palettes) {
                auto& row=palettes.entries[palettes.count++];row.material=materials.at(palette.materialIndex).object;AddActorReference(Ref(row.material));
                row.bones.initialize(owner.foundation.Bridge().RequiredDefaultAllocator());ReserveRows(row.bones,palette.bones.size());
                if(!palette.bones.empty())std::memcpy(row.bones.entries,palette.bones.data(),palette.bones.size());row.bones.count=palette.bones.size();
            }
            node->input->flags=variant->flags;
            scene->auxiliary.entries[scene->auxiliary.count++]=Ref(node);AddActorReference(Ref(node));
            LrcLog("[SKINNED_MODEL] Selected constants=%d driver=%u bones=%zu palettes=%zu\n",variant->vertexConstantLimit,limit,variant->bones.size(),variant->palettes.size());
        }
        auto& choice=lods.entries[lods.count++];
        choice.resource=reinterpret_cast<NativeGarageSceneResource*>(scene);
        choice.maximumDistance=data.SelectedDistance(at,flags);AddActorReference(Ref(scene));
    }
}

}
struct GameProcessCarModelVisual::State { NativeGraphContext context;
    State(GameProcessFoundation& f,GameProcessActorEngine& a,GameProcessShaderLibrary& l,
        GameProcessShaderMaterials& m,sh::ShaderMeshDeclarationRuntime& d):context(f,a,l,m,d){} };
bool IsNativeCarModelSkinnedNode(const NativeActorReferenceObject* node) noexcept {
    return node&&node->methods==reinterpret_cast<const NativeActorReferenceMethods*>(SkinnedNodeMethods().data());
}
NativeCarModelSkinnedNode& RequireNativeCarModelSkinnedNode(NativeActorReferenceObject& node) {
    (void)Owner(&node);
    if(!IsNativeCarModelSkinnedNode(&node))throw resources::ResourceError("Auxiliary node is not the actual native skinned owner");
    return *reinterpret_cast<NativeCarModelSkinnedNode*>(&node);
}
GameProcessCarModelVisual::GameProcessCarModelVisual(GameProcessFoundation& f,GameProcessActorEngine& a,
    GameProcessShaderLibrary& l,GameProcessShaderMaterials& m,sh::ShaderMeshDeclarationRuntime& d)
    :state_(std::make_unique<State>(f,a,l,m,d)){}
GameProcessCarModelVisual::~GameProcessCarModelVisual(){try{Shutdown();}catch(...){(void)state_.release();}}
void GameProcessCarModelVisual::Activate(){
    auto& owner=state_->context;if(owner.active)return;
    (void)owner.actors.Objects();
    if(&GameShaderMaterialServices::Required()!=&owner.materials.Materials())throw resources::ResourceError("Native model requires the canonical material owner");
    owner.vertices.Activate();owner.meshes.Activate();InitializeGameShaderMeshClassState();owner.active=true;
}
void GameProcessCarModelVisual::Shutdown(){
    auto& owner=state_->context;
    if(owner.Live())throw resources::ResourceError("Native model graph must be released before its scene/mesh owner");
    if(owner.active){owner.meshes.Deactivate();owner.vertices.Deactivate();owner.active=false;}
}
void GameProcessCarModelVisual::BindSceneRenderer(GameCarModelSceneRenderer& renderer){
    auto& owner=state_->context;
    if(owner.renderer&&owner.renderer!=&renderer)throw resources::ResourceError("Native model renderer cannot be replaced while borrowed");
    owner.renderer=&renderer;
}
bool GameProcessCarModelVisual::RendererBound()const noexcept{return state_->context.renderer!=nullptr;}
std::uint32_t& GameProcessCarModelVisual::ParameterResourceClass()noexcept{return state_->context.visualClass;}
void GameProcessCarModelVisual::BindCloneOwners(GameProcessPaintResources& paints,GameProcessTunerResources& tuners){
    auto& owner=state_->context;
    if((owner.paints&&owner.paints!=&paints)||(owner.tuners&&owner.tuners!=&tuners))
        throw resources::ResourceError("Original DynPaint clone owners cannot be replaced while graph borrowers live");
    owner.paints=&paints;owner.tuners=&tuners;
}
bool GameProcessCarModelVisual::NativeDriverBound()const noexcept{return state_->context.declarations.driver!=nullptr;}
std::size_t GameProcessCarModelVisual::LiveGraphObjects()const noexcept{return state_->context.Live();}
GameNativeVertexDataServices& GameProcessCarModelVisual::VertexServices()noexcept{return state_->context.vertices;}
GameShaderMeshServices& GameProcessCarModelVisual::MeshServices()noexcept{return state_->context.meshes;}
NativeCarModelVisual* GameProcessCarModelVisual::PrepareNativeData(const CarModelPreparedData& data,sh::MaterialTextureResolver& textureResolver){
    auto& owner=state_->context;
    if(!owner.active||!owner.library.Loaded())throw resources::ResourceError("Native model data requires active canonical scene/material/source owners");
    data.scene.Validate();
    auto* visual=owner.NewObject<NativeCarModelVisual>(*owner.foundation.Bridge().RequiredScoreAllocator(),VisualMethods());
    try {
        visual->lods.initialize(owner.foundation.Bridge().RequiredScoreAllocator());
        visual->parameters.initialize(owner.foundation.Bridge().RequiredScoreAllocator());
        visual->exclusions.initialize(owner.foundation.Bridge().RequiredScoreAllocator());
        visual->resourceName={0,0,nullptr,owner.foundation.Bridge().RequiredStringAllocator()};
        owner.FillLods(data.scene,data.loadFlags,textureResolver,visual->lods,visual->names);
        return visual;
    }catch(...){DestroyVisual(Ref(visual),nullptr,1);throw;}
}
NativeCarModelLodResource* GameProcessCarModelVisual::PrepareNativeLodData(const CarModelSceneData& data,
    std::uint32_t flags,sh::MaterialTextureResolver& textures) {
    auto& owner=state_->context;
    if(!owner.active||!owner.library.Loaded())throw resources::ResourceError("Native LOD data requires active canonical scene/material/source owners");
    data.Validate();
    auto* result=owner.NewObject<NativeCarModelLodResource>(*owner.foundation.Bridge().RequiredScoreAllocator(),LodMethods());
    try {
        result->lods.initialize(owner.foundation.Bridge().RequiredScoreAllocator());
        owner.FillLods(data,flags,textures,result->lods,result->names);
        return result;
    }catch(...){DestroyLodResource(Ref(result),nullptr,1);throw;}
}
void GameProcessCarModelVisual::ValidateBorrowedLod(const NativeCarModelLodResource* resource)const {
    auto& owner=state_->context;
    auto* reference=Ref(const_cast<NativeCarModelLodResource*>(resource));
    if(!resource||&Owner(reference)!=&owner||!reference->methods->isClass(reference,owner.visualBaseClass))
        throw resources::ResourceError("Native LOD resource requires its actual live canonical scene owner");
}
NativeCarModelLodResource* GameProcessCarModelVisual::CloneNativeLodData(const NativeCarModelLodResource& resource) {
    ValidateBorrowedLod(&resource);
    return reinterpret_cast<NativeCarModelLodResource*>(CloneLod(Ref(const_cast<NativeCarModelLodResource*>(&resource)),nullptr));
}
NativeCarModelVisual* GameProcessCarModelVisual::PrepareNativeVisualCopyData(const NativeCarModelVisual& resource) {
    if(&Owner(Ref(const_cast<NativeCarModelVisual*>(&resource)))!=&state_->context)
        throw resources::ResourceError("Original DynPaint DATA copy belongs to another native model owner");
    return CopyVisualData(Ref(const_cast<NativeCarModelVisual*>(&resource)));
}
NativeCarModelVisual* GameProcessCarModelVisual::CloneNativeVisual(const NativeCarModelVisual& resource) {
    if(&Owner(Ref(const_cast<NativeCarModelVisual*>(&resource)))!=&state_->context)
        throw resources::ResourceError("Original DynPaint copy belongs to another native model owner");
    return reinterpret_cast<NativeCarModelVisual*>(CloneVisual(Ref(const_cast<NativeCarModelVisual*>(&resource)),nullptr));
}
NativeActorSceneResource& GameProcessCarModelVisual::LodSceneResource(NativeCarModelLodResource& resource)const {
    ValidateBorrowedLod(&resource);
    static_assert(offsetof(NativeActorSceneResource,levelCount)==offsetof(NativeCarModelLodResource,lods)+4);
    static_assert(offsetof(NativeActorSceneResource,sceneLevels)==offsetof(NativeCarModelLodResource,lods)+8);
    static_assert(offsetof(NativeActorSceneResource,names)==offsetof(NativeCarModelLodResource,names));
    return *reinterpret_cast<NativeActorSceneResource*>(&resource); //only the genuine native0x28 prefix
}
void GameProcessCarModelVisual::BuildMeshes(NativeGarageVisualResource& resource,NativeGameMaterialElementProgress* progress){
    BuildLodMeshes(*reinterpret_cast<NativeCarModelLodResource*>(&resource),progress);
}
void GameProcessCarModelVisual::BuildLodMeshes(NativeCarModelLodResource& resource,NativeGameMaterialElementProgress* progress){
    auto& owner=state_->context;
    ValidateBorrowedLod(&resource);
    if(!owner.declarations.driver)throw resources::ResourceError("Original DYNP mesh build requires a live native GPU driver");
    auto* visual=&resource;
    for(std::int32_t at=0;at<visual->lods.count;++at){
        auto* scene=reinterpret_cast<NativeCarModelScene*>(visual->lods.entries[at].resource);
        for(std::int32_t group=0;group<scene->groups.count;++group){
            auto& nodes=scene->groups.entries[group].nodes;
            for(std::int32_t node=0;node<nodes.count;++node)BuildNode(Ref(nodes.entries[node].node),nullptr,progress,nullptr);
        }
        for(std::int32_t node=0;node<scene->auxiliary.count;++node)
            BuildSkinnedNode(scene->auxiliary.entries[node],nullptr,progress,nullptr);
    }
}
bool GameProcessCarModelVisual::ReplaceTexture(NativeGarageVisualResource& resource,std::int32_t oldId,std::int32_t newId){
    return ReplaceLodTexture(*reinterpret_cast<NativeCarModelLodResource*>(&resource),oldId,newId);
}
bool GameProcessCarModelVisual::ReplaceLodTexture(NativeCarModelLodResource& resource,std::int32_t oldId,std::int32_t newId){
    auto& owner=state_->context;
    ValidateBorrowedLod(&resource);
    auto* visual=&resource;
    //Preflight the separate008948DC skinned texture-remap route.
    for(std::int32_t at=0;at<visual->lods.count;++at){
        auto* scene=reinterpret_cast<NativeCarModelScene*>(visual->lods.entries[at].resource);
        if(scene)for(std::int32_t i=0;i<scene->auxiliary.count;++i)
            if(scene->auxiliary.entries[i])(void)RequireNativeCarModelSkinnedNode(*scene->auxiliary.entries[i]);
    }
    bool changed=false;
    for(std::int32_t at=0;at<visual->lods.count;++at){
        auto* scene=reinterpret_cast<NativeCarModelScene*>(visual->lods.entries[at].resource);
        if(!scene)continue;
        for(std::int32_t group=0;group<scene->groups.count;++group){
            auto& nativeGroup=scene->groups.entries[group];
            for(const auto* nodes:{&nativeGroup.nodes,&nativeGroup.secondaryNodes})
                for(std::int32_t node=0;node<nodes->count;++node){
                    auto* item=nodes->entries[node].node;if(!item)continue;
                    if(&Owner(Ref(item))!=&owner)throw resources::ResourceError("DYNP texture-remap node belongs to another native scene owner");
                    changed=RemapNode(*reinterpret_cast<NativeCarModelStaticNode*>(item),oldId,newId)||changed;
                }
        }
        for(std::int32_t i=0;i<scene->auxiliary.count;++i) {
            auto* item=scene->auxiliary.entries[i];if(!item)continue;
            auto& node=RequireNativeCarModelSkinnedNode(*item);
            if(node.input) {
                for(const auto* rows:{&node.input->mesh.first,&node.input->mesh.second})
                    for(std::int32_t j=0;j<rows->count;++j)changed=RemapMaterial(rows->entries[j].material,oldId,newId)||changed;
            }
            if(node.mesh) {
                for(const auto* rows:{&node.mesh->mesh.first,&node.mesh->mesh.second})
                    for(std::int32_t j=0;j<rows->count;++j)changed=RemapMaterial(rows->entries[j].material,oldId,newId)||changed;
            }
        }
    }
    return changed;
}
std::int32_t FindCarModelMeshNameId(NativeGarageVisualResource& resource,const char* text){
    auto& owner=Owner(Ref(&resource));
    if(!Ref(&resource)->methods->isClass(Ref(&resource),owner.visualClass))
        throw resources::ResourceError("Original mesh-name lookup requires a genuine native model visual");
    auto* visual=reinterpret_cast<NativeCarModelVisual*>(&resource);
    return FindNativeGameName(*visual->names[1],text); //00698C88, exact case/first match
}
void SetCarModelNodeExcluded(NativeGarageVisualResource& resource,std::int32_t nameId,bool excluded){
    auto& owner=Owner(Ref(&resource));
    if(!Ref(&resource)->methods->isClass(Ref(&resource),owner.visualClass))
        throw resources::ResourceError("Original node exclusion requires a genuine native model visual");
    if(nameId<0)return; //0068C845/0068C98F: original negative-ID guard
    auto* visual=reinterpret_cast<NativeCarModelVisual*>(&resource);
    for(std::int32_t at=0;at<visual->lods.count;++at){
        auto* scene=reinterpret_cast<NativeCarModelScene*>(visual->lods.entries[at].resource);
        if(!scene)continue;
        if(&Owner(Ref(scene))!=&owner)throw resources::ResourceError("Original node exclusion belongs to another native scene owner");
        for(unsigned category=0;category<2;++category){
            bool found=false;
            for(std::int32_t group=0;group<scene->groups.count&&!found;++group){
                auto& value=scene->groups.entries[group];
                auto& nodes=category?value.secondaryNodes:value.nodes;
                for(std::int32_t node=0;node<nodes.count;++node)
                    if(nodes.entries[node].nameId==nameId){
                        nodes.entries[node].excluded=static_cast<std::uint8_t>(excluded);
                        found=true;break;
                    }
            }
        }
    }
}
void GameProcessCarModelVisual::AttachPaint(NativeGarageVisualResource& resource,
    std::int32_t sourceTextureId,NativeGaragePaintableTexture* paint){
    auto& owner=state_->context;
    if(&Owner(Ref(&resource))!=&owner)throw resources::ResourceError("Original paint attachment belongs to another native model owner");
    if(!paint||!Ref(paint)->methods||paint->textureId<0)
        throw resources::ResourceError("Original paint attachment requires a genuine created diffuse texture");
    auto* visual=reinterpret_cast<NativeCarModelVisual*>(&resource);
    HeldRef<NativeGaragePaintableTexture> incoming(paint),previous(visual->paint);
    AddActorReference(Ref(paint));ReleaseSlot(visual->paint);visual->paint=paint;
    try{(void)ReplaceTexture(resource,sourceTextureId,paint->textureId);}
    catch(...){
        ReleaseSlot(visual->paint);visual->paint=previous.object;
        if(visual->paint)AddActorReference(Ref(visual->paint));
        throw;
    }
}
void GameProcessCarModelVisual::AttachController(NativeGarageVisualResource& resource,
    NativeGarageMaterialController* controller){
    auto& owner=state_->context;
    if(&Owner(Ref(&resource))!=&owner)throw resources::ResourceError("Original tuner attachment belongs to another native model owner");
    auto* visual=reinterpret_cast<NativeCarModelVisual*>(&resource);
    HeldRef<NativeGarageMaterialController> incoming(controller),previous(visual->controller);
    BindController(previous.object,nullptr);
    if(controller)AddActorReference(Ref(controller));
    ReleaseSlot(visual->controller);visual->controller=controller;
    try{BindController(controller,&resource);}
    catch(...){
        //Original binders normally do not throw. Explicit unsupported host
        //slots must not remain attached and throw again during model unwind.
        try{BindController(controller,nullptr);}catch(...){}
        ReleaseSlot(visual->controller);visual->controller=previous.object;
        if(visual->controller)AddActorReference(Ref(visual->controller));
        BindController(previous.object,&resource);
        throw;
    }
}
void GameProcessCarModelVisual::InitializeReferenceData(NativeGarageVisualResource& resource,
    const CarModelPreparedData& data,resources::GameResources& resources,
    const std::int32_t* references,std::int32_t referenceCount,
    GameProcessTextureResources& textureResources,GameProcessPaintResources& paints,
    GameProcessTunerResources& tuners,resources::ManagedTextureManager& textures){
    BindCloneOwners(paints,tuners);
    auto& owner=state_->context;
    if(!owner.active||&Owner(Ref(&resource))!=&owner)
        throw resources::ResourceError("Original model initialization requires its live canonical visual owner");
    // TrafficWheel (0055C9D4) has the same numbered texture slots and
    // PaintDiffuse as WheelModel, without paint masks or a trailing tuner.
    const bool trafficWheel = data.classId == 0x9fdf60fbu;
    const auto* dynpaint=trafficWheel ? nullptr : data.Properties().GetBlockByName("dynpaint"); //009DC7EC
    const auto* parts=dynpaint?dynpaint->GetBlockByName("parts"):nullptr; //009DC79C
    const auto partCount=parts?parts->BlockCount():0;
    const auto required = std::uint64_t(data.extraWord) + partCount + (trafficWheel ? 0u : 1u);
    if(!references || referenceCount<=0 || required>std::uint32_t(referenceCount))
        throw resources::ResourceError("Original model GRP references do not cover texture/paint-mask/tuner slots");
    auto requireClass=[&](std::int32_t id,std::uint32_t cls,const char* role,bool optional){
        if(id==-1&&optional)return;
        if(id<0||resources.ClassId(id)!=cls)
            throw resources::ResourceError(std::string("Original model ")+role+" reference has the wrong native resource class");
    };
    //Typed ownership is checked before mutation; optional -1 entries are the
    //original missing resource sentinel, never manufactured mask objects.
    requireClass(references[0],0xcaacad1bu,"PaintDiffuse",false);
    if(!trafficWheel)requireClass(references[referenceCount-1],0x13bc4dbeu,"PaintModelTuner",true);
    for(std::int32_t at=0;at<partCount;++at)
        requireClass(references[data.extraWord+at],0x0e2ec768u,"PaintMask",true);
    auto* visual=reinterpret_cast<NativeCarModelVisual*>(&resource);
    std::int32_t primary=-1;
    for(std::uint32_t at=0;at<data.extraWord;++at){
        char name[32];std::snprintf(name,sizeof(name),"#%d",static_cast<std::int32_t>(at)); //009DC7E8
        const auto placeholder=resources::RegisterManagedTextureName(textures,name,&textureResources.PlaceholderFactory());
        if(references[at]==-1)continue;
        if(at==0){primary=placeholder;continue;}
        //0068C62C(old,old) is the original material-use probe. Unused optional
        //references are not acquired, and returned handles are signed IDs.
        if(ReplaceTexture(resource,placeholder,placeholder)){
            requireClass(references[at],0xfa2d34b4u,"Texture",false);
            const auto replacement=textureResources.AcquireId(references[at]);
            (void)ReplaceTexture(resource,placeholder,replacement);
        }
    }
    {
        const auto acquired=resources.Acquire(references[0]);
        ResourceIdLease lease(resources,references[0]);
        auto* diffuse=paints.ViewDiffuse(acquired);
        AttachPaint(resource,primary,diffuse);
        lease.Release(); //0055BC04..0055BC09, 0055CBAE..0055CBB6
    }
    if(trafficWheel)return;
    {
        const auto id=references[referenceCount-1];
        const auto acquired=resources.Acquire(id);
        ResourceIdLease lease(resources,id);
        //Only the genuine validated tuner prefix is converted to its common
        //native controller prefix. No semantic DObject or integer ID is cast.
        auto* tuner=acquired?const_cast<NativePaintModelTuner*>(&tuners.View(acquired)):nullptr;
        AttachController(resource,reinterpret_cast<NativeGarageMaterialController*>(tuner));
        lease.Release(); //0055BC2B..0055BC35
    }
    for(std::int32_t at=0;at<partCount;++at){
        const auto* child=parts->GetBlock(at);
        if(!child)break; //00686C5C returns null to finish the native traversal
        PartName name(child->BlockName(),*owner.foundation.Bridge().RequiredStringAllocator());
        const auto id=references[data.extraWord+at];
        const auto acquired=resources.Acquire(id);
        ResourceIdLease lease(resources,id);
        auto* mask=acquired?paints.ViewMask(acquired):nullptr;
        paints.AddPart(*visual->paint,name.value,mask);
        lease.Release(); //0055BDB1..0055BDC1
    }
    paints.Finalize(*visual->paint); //0055BDF2..0055BDFB, including empty parts
    LoadRenderParameters(resource,data); //0055BE00..0055BE0C
}
void GameProcessCarModelVisual::LoadRenderParameters(NativeGarageVisualResource& resource,const CarModelPreparedData& data){
    auto& owner=state_->context;
    if(&Owner(Ref(&resource))!=&owner)throw resources::ResourceError("DYNP parameters belong to another canonical scene owner");
    foundation::AffineMatrix identity;
    std::memcpy(identity.m,owner.foundation.MathTables().IdentityAffine().data(),sizeof(identity));
    const auto rows=ReadCarModelRenderParameters(data.Properties(),data.scene.nameMaps[0],identity);
    ScoreNativeTable<NativeCarModelParameter> next{};
    next.initialize(owner.foundation.Bridge().RequiredScoreAllocator());
    try{
        ReserveRows(next,rows.size());
        if(!rows.empty())std::memcpy(next.entries,rows.data(),rows.size()*sizeof(NativeCarModelParameter));
        next.count=static_cast<std::int32_t>(rows.size());
    }catch(...){next.release();throw;}
    auto* visual=reinterpret_cast<NativeCarModelVisual*>(&resource);
    visual->parameters.release();visual->parameters=next;
}
}
