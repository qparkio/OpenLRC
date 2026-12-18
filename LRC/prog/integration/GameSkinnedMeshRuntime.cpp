#include "GameSkinnedMeshRuntime.h"
#include "game/ScoreAffineTransform.h"
#include "GameFoundationBridge.h"
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
template<class T> NativeActorReferenceObject* Ref(T* p){return reinterpret_cast<NativeActorReferenceObject*>(p);}
template<class T> T* Allocate(){
    auto* a=GameFoundationBridge::Required().TemporaryAllocator();
    auto* p=static_cast<T*>(a->methods->allocate(a,sizeof(T)));
    if(!p)throw std::bad_alloc();
    std::memset(p,0,sizeof(T));return p;
}
template<class T> void Rows(ScoreNativeTable<T>& table,std::int32_t count){
    if(count<0||std::uint32_t(count)>0x7fffffffu/sizeof(T))throw resources::ResourceError("Invalid native skin array size");
    if(!count)return;
    table.entries=static_cast<T*>(table.allocator->methods->allocate(table.allocator,count*sizeof(T)));
    if(!table.entries)throw std::bad_alloc();
    table.capacity=table.allocator->methods->blockSize(table.allocator,table.entries)/sizeof(T);
    if(table.capacity<count)throw resources::ResourceError("Native skin allocation is undersized");
    std::memset(table.entries,0,count*sizeof(T));
}
template<class T> void Copy(ScoreNativeTable<T>& to,const ScoreNativeTable<T>& from){
    to.initialize(from.allocator);Rows(to,from.count);
    if(from.count)std::memcpy(to.entries,from.entries,from.count*sizeof(T));to.count=from.count;
}
void CopyInputRows(ScoreNativeTable<NativeGameShaderMeshDataEntry>& to,
    const ScoreNativeTable<NativeGameShaderMeshDataEntry>& from){
    Copy(to,from);
    for (int i = 0; i < to.count; ++i) {
        const auto& row = to.entries[i];
        if (row.material) AddActorReference(Ref(row.material));
        if (row.source) AddActorReference(Ref(row.source));
    }
}
void CopyGeometry(ScoreNativeTable<NativeGameShaderGeometry>& to,
    const ScoreNativeTable<NativeGameShaderGeometry>& from){
    Copy(to,from);
    for (int i = 0; i < to.count; ++i) {
        const auto& row = to.entries[i];
        if (row.element) AddActorReference(Ref(row.element));
        if (row.material) AddActorReference(Ref(row.material));
        if (row.vertexData) AddActorReference(Ref(row.vertexData));
    }
}
void ReleaseInputContents(NativeSkinnedMeshData& p){
    for(std::int32_t i=0;i<p.palettes.count;++i){
        auto& row=p.palettes.entries[i];
        row.bones.release();
        if(row.material)ReleaseActorReference(Ref(row.material));
    }
    p.palettes.release();
    p.bones.release();
    DestroyGameShaderMeshData(&p.mesh);
}
void ReleaseMeshContents(NativeSkinnedShaderMesh& p){
    for(std::int32_t i=0;i<p.palettes.count;++i){
        auto& row=p.palettes.entries[i];
        row.parameters.release();
        row.bones.release();
        if(row.material)ReleaseActorReference(Ref(row.material));
    }
    p.palettes.release();
    p.bones.release();
    DestroyGameShaderMesh(&p.mesh);
}
void __fastcall DeleteInput(NativeSkinnedMeshData* p,void*,std::uint32_t flags){
    //The scalar deleting destructor always destroys members; bit0 only
    //controls release of the outer allocation (e.g.008984A0).
    ReleaseInputContents(*p);
    if(flags&1u)GameFoundationBridge::Required().ReleaseAnyMemory(p);
}

[[noreturn]] void __fastcall UnsupportedAssetOperation(){
    throw resources::ResourceError("Skinned asset import/save requires its original authoring operation");
}
void* __fastcall InputBones(NativeSkinnedMeshData* p,void*){return &p->bones;}
void* __fastcall InputPalettes(NativeSkinnedMeshData* p,void*){return &p->palettes;}
void* __fastcall InputMesh(NativeSkinnedMeshData* p,void*){return &p->mesh;}
std::uint32_t __fastcall InputFlags(NativeSkinnedMeshData* p,void*){return p->flags;}
const std::uintptr_t inputMethods[]={
    reinterpret_cast<std::uintptr_t>(&DeleteInput),reinterpret_cast<std::uintptr_t>(&CopySkinInput),
    reinterpret_cast<std::uintptr_t>(&UnsupportedAssetOperation),reinterpret_cast<std::uintptr_t>(&UnsupportedAssetOperation),
    reinterpret_cast<std::uintptr_t>(&UnsupportedAssetOperation),reinterpret_cast<std::uintptr_t>(&InputBones),
    reinterpret_cast<std::uintptr_t>(&InputPalettes),reinterpret_cast<std::uintptr_t>(&InputFlags),
    reinterpret_cast<std::uintptr_t>(&InputMesh),reinterpret_cast<std::uintptr_t>(&InputMesh)};
void __fastcall DeleteMesh(NativeSkinnedShaderMesh* p,void*,std::uint32_t flags){
    ReleaseMeshContents(*p);
    if(flags&1u)GameFoundationBridge::Required().ReleaseAnyMemory(p);
}
}

// Keep the caller's full method table. The scene loader and the stand-alone
// runtime share the same records, but expose different optional operations.
NativeSkinnedMeshData* __fastcall CopySkinInput(NativeSkinnedMeshData* source, void*) {
    auto* copy = CloneGameSkinnedMeshData(*source);
    copy->methods = source->methods;
    return copy;
}
NativeSkinnedShaderMesh* __fastcall CopySkinGeometry(NativeSkinnedShaderMesh* source, void*) {
    auto* copy = CloneGameSkinnedShaderMesh(*source);
    copy->methods = source->methods;
    return copy;
}
std::int32_t __fastcall BuildSkinGeometry(NativeSkinnedShaderMesh* p, void*,
    const NativeSkinnedMeshData* source,NativeGameMeshVertexFactory* factory){
    //00898DF0 builds into this existing0x48 owner and returns EAX=1, RET8.
    //The allocation convenience entry below uses this same virtual method.
    ReleaseMeshContents(*p);
    auto* arrays=GameFoundationBridge::Required().RequiredDefaultAllocator();
    p->bones.initialize(arrays);
    p->palettes.initialize(arrays);
    p->mesh.first.initialize(arrays);
    p->mesh.second.initialize(arrays);
    p->mesh.totalFaces=0;
    Rows(p->bones,source->bones.count);
    for(std::int32_t i=0;i<source->bones.count;++i){
        auto& to=p->bones.entries[p->bones.count++];
        const auto& from=source->bones.entries[i];
        to.bind=from.bind;
        to.transformId=from.transformId;
    }
    Rows(p->palettes,source->palettes.count);
    for(std::int32_t i=0;i<source->palettes.count;++i){
        auto& to=p->palettes.entries[p->palettes.count++];
        const auto& from=source->palettes.entries[i];
        to.material=from.material;
        if(to.material)AddActorReference(Ref(to.material));
        Copy(to.bones,from.bones);
        to.parameters.initialize(arrays);
        if(to.bones.count>0x7fffffff/3)
            throw resources::ResourceError("Native skin palette exceeds its parameter array");
        const auto count=to.bones.count*3;
        Rows(to.parameters,count);
        to.parameters.count=count;
    }
    BuildGameShaderMeshWithFactory(&p->mesh,nullptr,&source->mesh,nullptr,nullptr,factory,nullptr);
    return 1;
}
namespace {
void __fastcall DrawFirst(NativeSkinnedShaderMesh* p,void*){SubmitFirstGameSkinnedShaderMesh(*p);}
void __fastcall DrawSecond(NativeSkinnedShaderMesh* p,void*){SubmitSecondGameSkinnedShaderMesh(*p);}
const std::uintptr_t meshMethods[]={reinterpret_cast<std::uintptr_t>(&DeleteMesh),reinterpret_cast<std::uintptr_t>(&CopySkinGeometry),
    reinterpret_cast<std::uintptr_t>(&BuildSkinGeometry),reinterpret_cast<std::uintptr_t>(&DrawFirst),reinterpret_cast<std::uintptr_t>(&DrawSecond),
    reinterpret_cast<std::uintptr_t>(&PrepareGameSkinnedShaderMesh)};
void BindPalettes(NativeSkinnedShaderMesh& mesh){
    //008993CE: native ShaderMaterial+78 borrows the actual Tab<float4>, and
    //invalidates cached element uploads. It does not copy a semantic array.
    using Set=void(__thiscall*)(NativeGameShaderMaterial*,const void*);
    for(std::int32_t i=0;i<mesh.palettes.count;++i){
        auto& row=mesh.palettes.entries[i];
        auto table=reinterpret_cast<const std::uintptr_t*>(row.material->reference.methods);
        reinterpret_cast<Set>(table[0x78/4])(row.material,&row.parameters);
    }
}
}
NativeSkinnedMeshData* CreateGameSkinnedMeshData(){
    auto* p=Allocate<NativeSkinnedMeshData>();p->methods=inputMethods;
    ConstructGameShaderMeshData(&p->mesh);
    auto* arrays=GameFoundationBridge::Required().RequiredDefaultAllocator();
    p->bones.initialize(arrays);p->palettes.initialize(arrays);p->map44=p->map48=-1;return p;
}
void DestroyGameSkinnedMeshData(NativeSkinnedMeshData* p){
    if(!p)return;
    ReleaseInputContents(*p);
    GameFoundationBridge::Required().ReleaseAnyMemory(p);
}
NativeSkinnedMeshData* CloneGameSkinnedMeshData(const NativeSkinnedMeshData& source){
    auto* p=CreateGameSkinnedMeshData();
    try{
        CopyInputRows(p->mesh.first,source.mesh.first);CopyInputRows(p->mesh.second,source.mesh.second);
        Copy(p->bones,source.bones);Rows(p->palettes,source.palettes.count);
        for(std::int32_t i=0;i<source.palettes.count;++i){auto& to=p->palettes.entries[p->palettes.count++];auto& from=source.palettes.entries[i];
            to.material=from.material;if(to.material)AddActorReference(Ref(to.material));Copy(to.bones,from.bones);}
        p->map44=source.map44;p->map48=source.map48;p->flags=source.flags;return p;
    }catch(...){DestroyGameSkinnedMeshData(p);throw;}
}
NativeSkinnedShaderMesh* BuildGameSkinnedShaderMesh(const NativeSkinnedMeshData& source,NativeGameMeshVertexFactory* factory){
    auto* p=Allocate<NativeSkinnedShaderMesh>();p->methods=meshMethods;
    auto* arrays=GameFoundationBridge::Required().RequiredDefaultAllocator();
    p->bones.initialize(arrays);p->palettes.initialize(arrays);
    p->mesh.first.initialize(arrays);p->mesh.second.initialize(arrays);
    try{
        BuildSkinGeometry(p,nullptr,&source,factory);
        return p;
    }catch(...){DestroyGameSkinnedShaderMesh(p);throw;}
}
NativeSkinnedShaderMesh* CloneGameSkinnedShaderMesh(const NativeSkinnedShaderMesh& source){
    auto* p=Allocate<NativeSkinnedShaderMesh>();p->methods=meshMethods;
    auto* arrays=GameFoundationBridge::Required().RequiredDefaultAllocator();
    p->bones.initialize(arrays);p->palettes.initialize(arrays);p->mesh.first.initialize(arrays);p->mesh.second.initialize(arrays);
    try{
        Copy(p->bones,source.bones);Rows(p->palettes,source.palettes.count);
        for(std::int32_t i=0;i<source.palettes.count;++i){auto& to=p->palettes.entries[p->palettes.count++];auto& from=source.palettes.entries[i];
            to.material=from.material;if(to.material)AddActorReference(Ref(to.material));Copy(to.bones,from.bones);Copy(to.parameters,from.parameters);}
        CopyGeometry(p->mesh.first,source.mesh.first);CopyGeometry(p->mesh.second,source.mesh.second);p->mesh.totalFaces=source.mesh.totalFaces;return p;
    }catch(...){DestroyGameSkinnedShaderMesh(p);throw;}
}
void DestroyGameSkinnedShaderMesh(NativeSkinnedShaderMesh* p){
    if(!p)return;
    ReleaseMeshContents(*p);
    GameFoundationBridge::Required().ReleaseAnyMemory(p);
}
void __fastcall PrepareGameSkinnedShaderMesh(NativeSkinnedShaderMesh* mesh, void*, NativeActorSceneInstance* instance) {
    for (int i = 0; i < mesh->bones.count; ++i) {
        auto& bone = mesh->bones.entries[i];
        const auto* local = instance->methods->localMatrix(instance, bone.transformId);
        bone.posed = ComposeLocalTransform(*local, bone.bind);
    }
    for (int i = 0; i < mesh->palettes.count; ++i) {
        auto& palette = mesh->palettes.entries[i];
        for (int j = 0; j < palette.bones.count; ++j) {
            const auto* m = mesh->bones.entries[palette.bones.entries[j]].posed.columns;
            for (int row = 0; row < 3; ++row)
                palette.parameters.entries[3 * j + row] = {m[row], m[3 + row], m[6 + row], m[9 + row]};
        }
    }
}
void SubmitFirstGameSkinnedShaderMesh(NativeSkinnedShaderMesh& p){BindPalettes(p);SubmitFirstGameShaderMesh(&p.mesh);}
void SubmitSecondGameSkinnedShaderMesh(NativeSkinnedShaderMesh& p){BindPalettes(p);SubmitSecondGameShaderMesh(&p.mesh);}
void ValidateGameSkinnedShaderMesh(const NativeSkinnedShaderMesh& p,const NativeActorSceneInstance& instance){
    if(p.bones.count<0||p.palettes.count<0||(p.bones.count&&!p.bones.entries)||(p.palettes.count&&!p.palettes.entries))
        throw resources::ResourceError("Invalid native skinned mesh storage");
    //0068D09C deliberately accepts missing/sentinel bone IDs and returns the
    //same process-owned invalidLocalMatrix used by the original pose loop.
    if(!instance.methods||!instance.methods->localMatrix)
        throw resources::ResourceError("Native skinned instance has no local-matrix accessor");
    for(std::int32_t i=0;i<p.palettes.count;++i){auto& row=p.palettes.entries[i];
        if(!row.material||row.bones.count<0||row.bones.count>0x7fffffff/3||row.parameters.count!=row.bones.count*3||(row.bones.count&&(!row.bones.entries||!row.parameters.entries)))
            throw resources::ResourceError("Invalid native skinned material palette");
        for(std::int32_t j=0;j<row.bones.count;++j)if(row.bones.entries[j]>=p.bones.count)
            throw resources::ResourceError("Native skinned palette references an absent bind matrix");
    }
}
}
