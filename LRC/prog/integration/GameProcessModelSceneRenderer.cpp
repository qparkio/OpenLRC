#include "game/GameVehicleSceneServices.h"
#include <windows.h>
#include <cstdio>
#include "GameProcessModelSceneRenderer.h"
#include <cstring>
#include <cmath>
#include <stdexcept>

namespace lrc::game {
namespace {
namespace sh=dagor_native::shaders;
constexpr std::uint32_t sceneClass=0x7ae6fd70u,staticNodeClass=0xd89b17a4u;
const char* const harmonicNames[9]={
    "light_sphharm_00","light_sphharm_1m1","light_sphharm_10",
    "light_sphharm_1p1","light_sphharm_2m2","light_sphharm_2m1",
    "light_sphharm_20","light_sphharm_2p1","light_sphharm_2p2"};
const float redWeight=0.299f,greenWeight=0.587f;
const double blueWeight=0.114; //009040E8/F0 is double, not a rounded float
struct GroupBounds {
    NativeScoreVector center;
    float radius;
    std::uint32_t flags;
};
struct BoundsArgument {
    NativeActorSceneBounds sphere;
    float squaredRadius;
};
static_assert(sizeof(GroupBounds)==0x14);
static_assert(sizeof(BoundsArgument)==0x14);
static_assert(offsetof(NativeGarageSceneLod,unknown24)==0x24);
static_assert(sizeof(NativeActorSceneInstanceNode::world)==0x30);
static_assert(offsetof(NativeActorSceneInstanceNode,presentationWords)==0x60);

GroupBounds ReadBounds(const NativeGarageSceneLod& group) noexcept {
    GroupBounds bounds;
    std::memcpy(&bounds,group.unknown24,sizeof bounds);
    return bounds;
}
void MarkBounds(NativeGarageSceneLod& group) noexcept {
    auto bounds=ReadBounds(group);bounds.flags|=1u;
    std::memcpy(group.unknown24,&bounds,sizeof bounds);
}
float Opacity(std::uint32_t bits) noexcept {float result;std::memcpy(&result,&bits,4);return result;}

//00646B18: lookup only.0068DF5C does not intern absent shader names.
std::int32_t FindName(const sh::ShaderNameRegistry& registry,const char* name) {
    const auto* entries=reinterpret_cast<const sh::ShaderGlobalText*>(registry.storage.data);
    for(std::int32_t at=0;at<registry.storage.count;++at) {
        const auto& value=entries[at].storage;
        const auto* text=value.data&&value.count>0?reinterpret_cast<const char*>(value.data):"";
        if(!std::strcmp(text,name))return at;
    }
    return -1;
}
void RequireGlobal(const sh::ShaderGlobalRuntime& globals,std::int32_t name,
    sh::ShaderGlobalType type,const char* text) {
    const auto at=sh::FindShaderGlobal(globals,name);
    if(at<0||globals.variables.entries[at].type!=type)
        throw resources::ResourceError(std::string("Original model shader global is absent or has a different type: ")+text);
}
template<class T> void ValidateTable(const ScoreNativeTable<T>& table,const char* label) {
    if(table.count<0||(table.count&&!table.entries))
        throw resources::ResourceError(std::string("Invalid native model table: ")+label);
}
void ValidateGeometry(const ScoreNativeTable<NativeGameShaderGeometry>& table) {
    ValidateTable(table,"built shader geometry");
    for(std::int32_t at=0;at<table.count;++at) {
        const auto& row=table.entries[at];
        if(!row.element||!row.vertexData||!row.material)
            throw resources::ResourceError("Original static model submission requires built native element/material/vertex references");
    }
}
NativeCarModelStaticNode* Node(const NativeGarageSceneEntry& entry) noexcept {
    return reinterpret_cast<NativeCarModelStaticNode*>(entry.node);
}
}

bool BeginModelSceneBounds(NativeGarageSceneLod& group,NativeActorSceneInstance& instance,
    const NativeScoreTransform& world) {
    const auto computed=TransformNativeModelSceneBounds(world,group);
    //The original stack argument is20 bytes. The existing interface declares
    //its16-byte sphere prefix; the trailing squared radius remains contiguous.
    const BoundsArgument argument{{computed.center,computed.radius},computed.squaredRadius};
    if(static_cast<std::uint8_t>(instance.methods->dispatch00(&instance,&argument.sphere,0)))return false;
    MarkBounds(group);instance.methods->flag04(&instance,1);return true;
}

void ReadNativeModelLighting(const NativeActorPresentationData& lighting,
    std::uint32_t (&harmonics)[9][4], std::uint32_t (&direction)[4]) {
    for (int i = 0; i < 9; ++i) {
        std::memcpy(harmonics[i], lighting.words + i*3, 12);
        harmonics[i][3] = 0x3f800000u;
    }
    // First-order terms are stored in Y, Z, X order. The blue weight was
    // stored as a double, the other two weights as floats.
    auto luminance = [&](int row) {
        float rgb[3];
        std::memcpy(rgb, harmonics[row], sizeof rgb);
        return -(double(rgb[0])*redWeight + double(rgb[1])*greenWeight + rgb[2]*blueWeight);
    };
    const double x = luminance(3), y = luminance(1), z = luminance(2);
    const double length = std::sqrt(x*x + y*y + z*z);
    NativeScoreVector axis{};
    if (length > 0) axis = {float(x/length), float(y/length), float(z/length)};
    std::memcpy(direction, &axis, sizeof axis);
    direction[3] = 0;
}

void ReadNativeModelSceneLighting(const NativeActorSceneInstanceNode& node,
    std::uint32_t (&harmonics)[9][4], std::uint32_t (&direction)[4]) {
    NativeActorPresentationData lighting;
    std::memcpy(lighting.words, node.world.columns, sizeof node.world.columns);
    std::memcpy(lighting.words+12, node.presentationWords, sizeof node.presentationWords);
    ReadNativeModelLighting(lighting, harmonics, direction);
}

NativeActorBoundsResult TransformNativeModelSceneBounds(
    const NativeScoreTransform& world, const NativeGarageSceneLod& group) {
    const auto bounds = ReadBounds(group);
    const auto& c = bounds.center;
    const auto* m = world.columns;
    auto component = [&](int i) {
        return float(double(m[i])*c.x + m[i+9] + double(m[i+3])*c.y + double(m[i+6])*c.z);
    };
    return {{component(0), component(1), component(2)}, bounds.radius, bounds.radius*bounds.radius};
}

GameProcessModelSceneRenderer::GameProcessModelSceneRenderer(GameProcessCarModelVisual& visual,
    GameProcessShaderLibrary& library,GameRenderBatchServices& batch,GameRenderCacheServices& cache) noexcept
    :visual_(visual),library_(library),batch_(batch),cache_(cache) {}
GameProcessModelSceneRenderer::~GameProcessModelSceneRenderer(){Shutdown();}
void GameProcessModelSceneRenderer::ValidateOwners() const {
    if(&GameRenderBatchServices::Required()!=&batch_||&GameRenderCacheServices::Required()!=&cache_||
        &GameShaderMeshServices::Required()!=&visual_.MeshServices()||
        &batch_.cache!=&cache_.state.scalar||&batch_.script!=&cache_.script||&batch_.matrices!=&cache_.matrices)
        throw resources::ResourceError("Original scene submission requires the canonical shared batch/cache/mesh owners");
    if(!batch_.state.driver||batch_.state.driver!=cache_.declarations.driver||!library_.Loaded())
        throw resources::ResourceError("Original scene submission requires its real driver and loaded shader globals");
}
void GameProcessModelSceneRenderer::ValidateGlobals() const {
    for(std::size_t row=0;row<9;++row)RequireGlobal(library_.Globals(),harmonics_[row],sh::ShaderGlobalType::Vector,harmonicNames[row]);
    RequireGlobal(library_.Globals(),opacity_,sh::ShaderGlobalType::Real,"global_transp_r");
    RequireGlobal(library_.Globals(),direction_,sh::ShaderGlobalType::Vector,"light_dir");
}
void GameProcessModelSceneRenderer::Activate() {
    ValidateOwners();
    for(std::size_t row=0;row<9;++row)harmonics_[row]=FindName(library_.Names(),harmonicNames[row]);
    opacity_=FindName(library_.Names(),"global_transp_r");direction_=FindName(library_.Names(),"light_dir");
    ValidateGlobals();visual_.BindSceneRenderer(*this);active_=true;
}
void GameProcessModelSceneRenderer::Shutdown() noexcept {active_=false;}
bool GameProcessModelSceneRenderer::Active() const noexcept {return active_;}
NativeModelSceneSubmitCounts GameProcessModelSceneRenderer::ValidateStaticScene(
    const NativeCarModelScene& scene,const NativeActorSceneInstance& instance) const {
    if(!active_)throw resources::ResourceError("Original static model scene renderer is not active");
    ValidateOwners();ValidateGlobals();
    return ValidateNativeModelStaticScene(scene,instance);
}
NativeModelSceneSubmitCounts ValidateNativeModelStaticScene(
    const NativeCarModelScene& scene,const NativeActorSceneInstance& instance) {
    if(!scene.reference.methods||!scene.reference.methods->isClass||
        !scene.reference.methods->isClass(const_cast<NativeActorReferenceObject*>(&scene.reference),sceneClass))
        throw resources::ResourceError("Original static renderer received a different native scene class");
    ValidateTable(scene.groups,"scene groups");ValidateTable(scene.auxiliary,"auxiliary nodes");
    //The garage 0xd4 placement instance shares the base constructor 0068cc84 but owns a derived method table, so
    //only the accessors this renderer actually calls must be the canonical ones.
    const auto& canonical=ActorSceneInstanceMethods();
    //The placement table overrides localMatrix/destroy/setLocalMatrix (own placement matrix) and keeps the
    //canonical nodeMatrix, which the submit paths verify against the node's presentation storage.
    const bool accessorsMatch=instance.methods&&instance.methods->localMatrix&&
        instance.methods->nodeMatrix==canonical.nodeMatrix;
    if(!accessorsMatch||instance.nodeCount<0||(instance.nodeCount&&!instance.nodes)) {
        throw resources::ResourceError("Original static renderer requires the genuine native scene instance");
    }
    NativeModelSceneSubmitCounts counts;counts.groups=scene.groups.count;
    for(std::int32_t at=0;at<scene.groups.count;++at) {
        const auto& group=scene.groups.entries[at];
        ValidateTable(group.nodes,"primary nodes");ValidateTable(group.secondaryNodes,"secondary nodes");
        if(group.secondaryNodes.count)throw resources::ResourceError("Original secondary skinned/morph submission00895DAC is not composed");
        if(group.transformIndex<0||group.transformIndex>=instance.nodeCount)
            throw resources::ResourceError("Original static scene has no genuine instance transform/presentation record");
        for(std::int32_t nodeAt=0;nodeAt<group.nodes.count;++nodeAt) {
            const auto& entry=group.nodes.entries[nodeAt];if(entry.excluded||!entry.node)continue;
            auto* node=Node(entry);
            if(!node->reference.methods||!node->reference.methods->isClass||
                !node->reference.methods->isClass(&node->reference,staticNodeClass))
                throw resources::ResourceError("Original primary render node is not a genuine static ShaderMeshResource");
            if(!node->mesh)throw resources::ResourceError("Original static node must BuildMeshes before scene submission");
            ValidateGeometry(node->mesh->first);ValidateGeometry(node->mesh->second);
            ++counts.visibleNodes;counts.firstRows+=node->mesh->first.count;counts.secondRows+=node->mesh->second.count;
        }
    }
    for(std::int32_t at=0;at<scene.auxiliary.count;++at) {
        auto* reference=scene.auxiliary.entries[at];if(!reference)continue;
        auto& node=RequireNativeCarModelSkinnedNode(*reference);
        if(!node.mesh)throw resources::ResourceError("Native auxiliary skinned mesh must be built before submission");
        ValidateGameSkinnedShaderMesh(*node.mesh,instance);
        ValidateGeometry(node.mesh->mesh.first);ValidateGeometry(node.mesh->mesh.second);
        ++counts.visibleNodes;counts.firstRows+=node.mesh->mesh.first.count;counts.secondRows+=node.mesh->mesh.second.count;
    }
    return counts;
}
void GameProcessModelSceneRenderer::SetOpacity(float opacity) {
    if(!sh::SetShaderGlobalReal(library_.Globals(),opacity_,opacity))
        throw resources::ResourceError("Original model opacity global changed during scene submission");
}
void GameProcessModelSceneRenderer::SetLighting(const NativeActorSceneInstanceNode& node) {
    std::uint32_t harmonics[9][4],direction[4];ReadNativeModelSceneLighting(node,harmonics,direction);
    for(std::size_t row=0;row<9;++row)
        if(!sh::SetShaderGlobalVector(library_.Globals(),harmonics_[row],harmonics[row]))
            throw resources::ResourceError("Original model harmonic global changed during scene submission");
    if(!sh::SetShaderGlobalVector(library_.Globals(),direction_,direction))
        throw resources::ResourceError("Original model light direction global changed during scene submission");
}
void GameProcessModelSceneRenderer::SetWorld(const NativeScoreTransform& native) {
    sh::ShaderAffineMatrix matrix;std::memcpy(matrix.value,native.columns,sizeof matrix.value);
    SetGameShaderWorldTransform(&matrix);
}
void GameProcessModelSceneRenderer::SetIdentityWorld(){SetGameShaderWorldTransform(&batch_.matrices.identity);}
void GameProcessModelSceneRenderer::SubmitAuxiliary(NativeCarModelScene& scene,NativeActorSceneInstance& instance,bool transparent,bool second) {
    //0068A604..738 /0068ACxx: skinning already produces world coordinates.
    //Use the instance's global presentation, not a primary node's local SH.
    for(std::int32_t at=0;at<scene.auxiliary.count;++at) {
        auto* reference=scene.auxiliary.entries[at];if(!reference)continue;
        auto& node=RequireNativeCarModelSkinnedNode(*reference);
        PrepareGameSkinnedShaderMesh(node.mesh,nullptr,&instance);
        const auto* presentation=instance.methods->presentation(&instance);
        if(!presentation)throw resources::ResourceError("Native skinned instance has no global lighting presentation");
        NativeActorSceneInstanceNode lighting{};
        std::memcpy(&lighting.world,presentation->words,48);
        std::memcpy(lighting.presentationWords,presentation->words+12,60);
        SetLighting(lighting);
        if(!second||transparent)SubmitFirstGameSkinnedShaderMesh(*node.mesh);
        if(second)SubmitSecondGameSkinnedShaderMesh(*node.mesh);
    }
}
void GameProcessModelSceneRenderer::SubmitFirst(NativeCarModelScene& scene,
    NativeActorSceneInstance& instance,std::uint32_t opacityBits) {
    const auto opacity=Opacity(opacityBits);
    //FCOMP/JAE: NaN, just like values below1, returns before any mutation.
    if(!(opacity>=1.0f))return;
    (void)ValidateStaticScene(scene,instance);SetOpacity(opacity);bool boundsActive=false;
    for(std::int32_t at=0;at<scene.groups.count;++at) {
        auto& group=scene.groups.entries[at];
        const auto* world=instance.methods->localMatrix(&instance,group.transformIndex);
        if(!boundsActive)boundsActive=BeginModelSceneBounds(group,instance,*world);
        //Canonical+14 returns node.world and following presentation storage.
        const auto* lighting=instance.methods->nodeMatrix(&instance,group.transformIndex);
        if(lighting!=&instance.nodes[group.transformIndex].world)
            throw resources::ResourceError("Native scene presentation accessor returned another owner");
        SetLighting(instance.nodes[group.transformIndex]);SetWorld(*world);
        for(std::int32_t nodeAt=0;nodeAt<group.nodes.count;++nodeAt) {
            auto& entry=group.nodes.entries[nodeAt];
            if(!entry.excluded&&entry.node)SubmitFirstGameShaderMesh(Node(entry)->mesh);
        }
    }
    SetOpacity(opacity);SetIdentityWorld();
    SubmitAuxiliary(scene,instance,false,false);
    if(boundsActive)instance.methods->flag08(&instance,1);
}
void GameProcessModelSceneRenderer::SubmitSecond(NativeCarModelScene& scene,
    NativeActorSceneInstance& instance,std::uint32_t opacityBits) {
    const auto opacity=Opacity(opacityBits);const bool transparent=!(opacity>=1.0f);
    (void)ValidateStaticScene(scene,instance);SetOpacity(opacity);bool boundsActive=false;
    for(std::int32_t at=0;at<scene.groups.count;++at) {
        auto& group=scene.groups.entries[at];
        const auto* world=instance.methods->localMatrix(&instance,group.transformIndex);
        const auto* lighting=instance.methods->nodeMatrix(&instance,group.transformIndex);
        if(lighting!=&instance.nodes[group.transformIndex].world)
            throw resources::ResourceError("Native scene presentation accessor returned another owner");
        SetLighting(instance.nodes[group.transformIndex]);SetWorld(*world);
        if(transparent&&!boundsActive)boundsActive=BeginModelSceneBounds(group,instance,*world);
        for(std::int32_t nodeAt=0;nodeAt<group.nodes.count;++nodeAt) {
            auto& entry=group.nodes.entries[nodeAt];if(entry.excluded||!entry.node)continue;
            if(transparent)SubmitFirstGameShaderMesh(Node(entry)->mesh);
            SubmitSecondGameShaderMesh(Node(entry)->mesh);
        }
    }
    SetIdentityWorld();SubmitAuxiliary(scene,instance,transparent,true);
    if(boundsActive)instance.methods->flag08(&instance,1);
}

}
