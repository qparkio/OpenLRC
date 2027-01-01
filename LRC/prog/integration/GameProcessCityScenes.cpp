#include "GameProcessResourceFiles.h"
#include "recovery/foundation_ini.h"
#include <cstdlib>
#include "GameProcessCityScenes.h"
#include "GameShadowPass.h"
#include "LrcLog.h"
#include "GameProcessFoundation.h"
#include "GameProcessShaderLibrary.h"
#include "GameProcessShaderMaterials.h"
#include "GameActorEngine.h"
#include "game/GameRendererRoutines.h"
#include "include/native_shader_script.h"
#include "include/native_shader_globals.h"
#include "include/native_dx9_driver_dispatch.h"
#include <algorithm>
#include <cstring>
#include <exception>
#include <limits>
#include <new>
#include <stdexcept>
#include <utility>
#include <vector>
namespace lrc::game {
namespace sh=dagor_native::shaders;namespace dx=dagor_native::dx9;
namespace {
constexpr std::uint32_t scnTag=0x4e435300u,hdrTag=0x484e4353u,enviTag=0x49564e45u,rscnTag=0x4e435352u;
[[noreturn]]void Fail(const char* text){throw resources::ResourceError(std::string("Actual Moscow ShaderScene owner: ")+text);}
void ValidateRange(const NativeCityDbldBlock& block){
 if((block.tag!=scnTag&&block.tag!=hdrTag&&block.tag!=enviTag)||block.payloadOffset<0||block.payloadBytes<16||
  std::int64_t(block.payloadOffset)+block.payloadBytes>(std::numeric_limits<std::int32_t>::max)())Fail("invalid original scene family or absolute DBLD range");
}
NativeGameShaderScene* NativeView(NativeCityShaderSceneMemberData* data)noexcept{
 static_assert(sizeof(NativeGameShaderScene)==0x7c);static_assert(sizeof(NativeCityShaderSceneMemberData)==0xdc);
 static_assert(sizeof(NativeGameShaderSceneObject)==sizeof(NativeCitySceneObjectData));
 static_assert(offsetof(NativeGameShaderScene,objects)==offsetof(NativeCityShaderSceneMemberData,objects));
 static_assert(offsetof(NativeGameShaderScene,shadowTreeDepth)==offsetof(NativeCityShaderSceneMemberData,shadowTreeDepth));
 //Two verified native layouts of the SAME allocated bytes,never semantic StreamingScene/DObject.
 return reinterpret_cast<NativeGameShaderScene*>(data);
}
sh::ShaderScriptTexture* ScriptTextureView(dx::TextureResourceRecord* texture)noexcept{
 static_assert(offsetof(dx::TextureResourceRecord,methods)==0);static_assert(offsetof(sh::ShaderScriptTexture,methods)==0);
 static_assert(offsetof(dx::TextureResourceMethods,ResourceType)==8);static_assert(offsetof(sh::ShaderScriptTextureMethods,Kind)==8);
 return reinterpret_cast<sh::ShaderScriptTexture*>(texture);
}
struct ShadowBytes final:NativeCityShadowTreeInput {
 const std::vector<std::uint8_t>& bytes;std::size_t position=0;
 explicit ShadowBytes(const std::vector<std::uint8_t>& input):bytes(input){methods=&Methods();}
 static void __fastcall ReadBytes(NativeCityShadowTreeInput* value,void*,void* out,std::int32_t count){
  auto& s=*static_cast<ShadowBytes*>(value);if(count<0||std::size_t(count)>s.bytes.size()-s.position)Fail("native shadow read crosses its validated slice");
  if(count)std::memcpy(out,s.bytes.data()+s.position,count);s.position+=count;
 }
 static void __fastcall SeekRelative(NativeCityShadowTreeInput* value,void*,std::int32_t delta){
  auto& s=*static_cast<ShadowBytes*>(value);const auto to=std::int64_t(s.position)+delta;
  if(to<0||std::uint64_t(to)>s.bytes.size())Fail("native shadow seek crosses its validated slice");s.position=static_cast<std::size_t>(to);
 }
 static const NativeCityShadowTreeInputMethods& Methods(){
  static const NativeCityShadowTreeInputMethods table{0,
   reinterpret_cast<decltype(NativeCityShadowTreeInputMethods::read)>(&ReadBytes),0,0,0,
   reinterpret_cast<decltype(NativeCityShadowTreeInputMethods::seekRelative)>(&SeekRelative)};return table;
 }
};
}
CityDbldSceneInput::CityDbldSceneInput(resources::ResourcePackInput& input,const NativeCityDbldBlock& block,
 sh::MaterialTextureResolver& textures,NativeGameMaterialElementProgress* progress,std::uint8_t flag,const char* name)
 :pack_(input),block_(block),textures_(textures),progress_(progress),readFlag_(flag),name_(name?name:""){
 ValidateRange(block_);if(!name||!*name)Fail("explicit DBLD input requires its genuine diagnostic name");
}
void CityDbldSceneInput::Read(void* out,std::int32_t count){const auto at=pack_.Tell();
 if(count<0||at<block_.payloadOffset||std::int64_t(at)+count>std::int64_t(block_.payloadOffset)+block_.payloadBytes)
  Fail("explicit DBLD ByteInput crosses its real scene payload range");pack_.Read(out,count);
}
resources::ResourcePackInput& CityDbldSceneInput::Pack()const noexcept{return pack_;}
const NativeCityDbldBlock& CityDbldSceneInput::Block()const noexcept{return block_;}
sh::MaterialTextureResolver& CityDbldSceneInput::Textures()const noexcept{return textures_;}
NativeGameMaterialElementProgress* CityDbldSceneInput::Progress()const noexcept{return progress_;}
std::uint8_t CityDbldSceneInput::ReadFlag()const noexcept{return readFlag_;}
const char* CityDbldSceneInput::Name()const noexcept{return name_.c_str();}
struct GameProcessCityScenes::State {
 GameProcessFoundation& foundation;GameProcessShaderLibrary& library;GameProcessShaderMaterials& materials;
 GameProcessSceneMaterialCache& cache;GameNativeVertexDataServices& vertices;GameShaderMeshServices& meshes;
 GameProcessCitySceneConstruction& construction;GameProcessCityDecals& decals;
 GameProcessCitySceneRendering& rendering;GameProcessCityScenePasses& passes;GameProcessCityShadowRenderer& shadows;
 resources::ResourceLoadingRuntime& loading;foundation::ZlibWorkspace& workspace;
 struct Record;
 struct Lease final:NativeCitySceneResolverLease {
  struct Prefix {sh::ShaderTextureResolver native;Lease* owner;} prefix;
  Record& record;sh::ShaderScriptRuntime& script;sh::ShaderTextureResolver* previous;
  const NativeCityShaderSceneMemberData* sceneIdentity;const void* objectIdentity;const void* lightmapIdentity;
  std::int32_t objectCount,lightmapCount;bool published=false;
  explicit Lease(Record&);~Lease();void Validate(const NativeCityShaderSceneMemberData&)const override;
  sh::ShaderTextureResolver& Resolver()const override;void Restore()noexcept;
  static sh::ShaderScriptTexture* __fastcall Resolve(sh::ShaderTextureResolver*,void*,std::int32_t);
  static const sh::ShaderTextureResolverMethods& Methods(){static const sh::ShaderTextureResolverMethods table{
   reinterpret_cast<decltype(sh::ShaderTextureResolverMethods::Resolve)>(&Resolve)};return table;}
 };
 static_assert(sizeof(Lease::Prefix)==8);static_assert(sizeof(sh::ShaderTextureResolverMethods)==4);
 struct Record {
  struct ProgressPrefix {NativeGameMaterialElementProgress native;Record* owner;} progressPrefix;
  static void __fastcall StepProgress(NativeGameMaterialElementProgress* value,void*,const char* file,std::int32_t line){
   auto* self=reinterpret_cast<ProgressPrefix*>(value)->owner;
   auto* actual=self&&self->native?self->native->progress:nullptr;
   if(!actual||actual==value||!actual->methods||!actual->methods->step)Fail("retained scene progress lost its genuine current callback");
   actual->methods->step(actual,file,line);
  }
  static const NativeGameMaterialElementProgressMethods& ProgressMethods(){
   static const NativeGameMaterialElementProgressMethods methods{
    reinterpret_cast<decltype(NativeGameMaterialElementProgressMethods::step)>(&StepProgress)};return methods;
  }
  State& owner;NativeScoreAllocator *score,*defaults,*temporary;NativeCityShaderSceneMemberData* native=nullptr;
  streaming::StreamingScene identity{};std::unique_ptr<GameProcessCitySceneLoader> loader;std::unique_ptr<GameProcessEnvironmentSceneData> environment;
  NativeCityShadowTreeMemberData tree{};NativeCitySceneLoadCallbackMemberData treeBorrow{}; //POD borrowed headers,NO destructor
  NativeCityShadowTreeDataSummary shadowSummary{};
  const NativeCityShaderSceneMemberData* sourceIdentity=nullptr;const NativeCitySceneLoadCallbackMemberData* callbackIdentity=nullptr;
  std::string name;std::int32_t targetMode;std::uint8_t readFlag;bool loadTextures;
  bool ctor=false,read=false,mesh=false,receivers=false,lightmaps=false,warm=false,committed=false;
  bool sharedDecalRefs=false,removedShadows=false,transferredOuter=false;std::uint32_t borrows=0;
  Record(State& s,const char* diagnostic,bool textures,std::int32_t mode,std::uint8_t flag)
   :progressPrefix{{&ProgressMethods()},this},owner(s),score(s.foundation.Bridge().RequiredScoreAllocator()),defaults(s.foundation.Bridge().RequiredDefaultAllocator()),
    temporary(s.foundation.Bridge().TemporaryAllocator()),name(diagnostic),targetMode(mode),readFlag(flag),loadTextures(textures){tree.geometry.initialize(score);}
  ~Record(){try{ClearBody();if(native&&!transferredOuter)score->methods->release(score,native);}catch(...){std::terminate();}}
  const NativeCityShaderSceneMemberData& Source()const{return loader?loader->Members():environment->Members();}
  const NativeCitySceneLoadCallbackMemberData& Callback()const{return loader?loader->LoadCallbackMembers():environment->LoadCallbackMembers();}
  const CityShaderSceneData& Serialized()const{return loader?loader->SerializedData():environment->SerializedData();}
  void Construct(NativeGameMaterialElementProgress* progress, void* storage = nullptr){
   owner.construction.InitializeProgressStorage();
   //0065C884:8 Tabs capture009B6A30;only shadowGroups+40/+4C captures009B6A28.
   native=static_cast<NativeCityShaderSceneMemberData*>(storage ? storage : score->methods->allocate(score,0xdc));if(!native)throw std::bad_alloc();std::memset(native,0,0xdc);
   native->objects.initialize(score);native->lightmaps.initialize(score);native->decalObjects.initialize(score);
   native->shadowGroups.initialize(defaults);native->shadowData50.initialize(score);native->shadowGeometry.initialize(score);
   native->dataAC.initialize(score);native->objectIndicesFlags05.initialize(score);native->objectOpacity.initialize(score);
   native->decalIndices8C[0]=native->decalIndices8C[1]=-1;
   owner.construction.GlobalTransparencyName()=sh::FindMaterialShaderName(owner.library.Names(),"global_transp_r");native->progress=owner.construction.MaterialDefaultProgress();
   //0065CA64 actual bit1 policy. SOLE Decals owns registration/declaration;
   //this scene retains real material/element refs and original empty objectTab.
   if(owner.passes.Cells().rendererFlags&1u){if(!owner.decals.Initialized())owner.decals.Initialize();const auto& from=owner.decals.Data();
    if(!from.material||!from.element||from.declaration<0||from.stride<0||from.textureId<0)Fail("actual mandatory shared Decals ctor did not complete");
    std::memcpy(&native->decalMaterial,&from,sizeof from);AddGameShaderMaterialReference(native->decalMaterial);
    AddGameShaderElementReference(native->decalElement);sharedDecalRefs=true;
   }
   native->unavailableMethods=&owner.construction.Methods();ctor=true;SetNativeCitySceneProgress(native,nullptr,progress);
  }
  void Read(resources::ResourcePackInput& input,const NativeCityDbldBlock& block,sh::MaterialTextureResolver* resolver){
   auto* progress=native->progress;if(!progress||!progress->methods||!progress->methods->step)Fail("actual scene read has no genuine source/line progress callback");
   if(block.tag==enviTag){if(loadTextures)Fail("original ENVI family requires loadTextures=0");
    environment=std::make_unique<GameProcessEnvironmentSceneData>(owner.foundation,owner.library,owner.materials,owner.cache,owner.vertices,owner.meshes,owner.loading,progressPrefix.native,owner.workspace);
    environment->ReadEnviData(input,block,*resolver,name.c_str());
   }else{loader=std::make_unique<GameProcessCitySceneLoader>(owner.foundation,owner.library,owner.materials,owner.cache,owner.vertices,owner.meshes,owner.loading,progressPrefix.native,owner.workspace);
    if (resolver) loader->ReadDbldPayload(input,block,*resolver,name.c_str());
    else loader->ReadStandalone(input,block.payloadBytes,name.c_str());}
   sourceIdentity=&Source();callbackIdentity=&Callback();const auto& source=Source();
   native->objects=source.objects;native->objectIndicesFlags05=source.objectIndicesFlags05;native->objectOpacity=source.objectOpacity;
   native->byte34=readFlag;
   if(loader&&loadTextures)loader->PreloadLocalTextures();read=true;
  }
  void BuildMeshes(){
   if(loader)loader->BuildMeshes();else environment->BuildMeshes();mesh=true;const auto& source=Source();
   native->objects=source.objects;native->objectIndicesFlags05=source.objectIndicesFlags05;native->objectOpacity=source.objectOpacity;
   native->hasReflectionOrRefraction=source.hasReflectionOrRefraction;native->byte34=readFlag; //0089665B/7F exact lowbyte,not mode/HDR
   if(!loadTextures)for(std::int32_t i=0;i<native->objects.count;++i)native->objects.entries[i].shadowRadius=-1.0f; //00897B08..15
   identity.secondRenderGroup=native->hasReflectionOrRefraction!=0;
  }
  void RegisterPortalTags(){
   if(!loadTextures)return;const auto& data=Serialized();if(data.objects.size()!=std::size_t(native->objects.count))Fail("objects do not match serialized Portal geometry");
   for(std::int32_t i=0;i<native->objects.count;++i){auto& object=native->objects.entries[i];const auto& from=data.objects[i];
    if(object.collisionShadowMesh)Fail("ordinary scene already has a foreign PortalTag owner");
    auto* tag=static_cast<NativeGamePortalVisibilityTag*>(temporary->methods->allocate(temporary,8));if(!tag)throw std::bad_alloc();
    tag->methods=&GamePortalVisibilityTagMethods();tag->visibilityCount=0;object.collisionShadowMesh=tag;
    ScoreNativeTable<NativeScoreVector> points{};points.entries=reinterpret_cast<NativeScoreVector*>(const_cast<std::array<float,3>*>(from.shadowVertices.data()));
    points.count=points.capacity=static_cast<std::int32_t>(from.shadowVertices.size());
    ScoreNativeTable<std::array<std::uint32_t,3>> triangles{};triangles.entries=const_cast<std::array<std::uint32_t,3>*>(from.shadowTriangles.data());
    triangles.count=triangles.capacity=static_cast<std::int32_t>(from.shadowTriangles.size());
    static_assert(sizeof(NativeScoreVector)==sizeof(std::array<float,3>));static_assert(sizeof(NativeScoreBoundingBox)==sizeof from.bounds);
    RegisterGamePortalVisibilityTagGeometry(tag,reinterpret_cast<const NativeScoreVector*>(from.center.data()),from.radius,
     reinterpret_cast<const NativeScoreBoundingBox*>(from.bounds.data()),&points,&triangles,from.shadowFlag?1:0);
   }
  }
  void BuildReceivers(){
   if (Serialized().shadowSerialized.empty()) { receivers = true; return; }
   shadowSummary=InspectNativeCityShadowTreeData(Serialized());treeBorrow=Callback();
   if(treeBorrow.vertex.factory.methods!=&NativeCityVertexFactoryMethods(NativeCityVertexFactoryKind::BinaryScene))Fail("receiver requires genuine SAME BinaryScene GVD factory");
   const auto& source=treeBorrow.vertex.sources;const auto& cached=treeBorrow.vertex.vertexData;
   if(source.count!=cached.count||source.count!=std::int32_t(Serialized().vertices.size()))Fail("receiver source/cache counts differ");
   for(const auto index:shadowSummary.sourceIndices){auto* input=source.entries[index];auto* data=cached.entries[index];
    if(!input||input->reference.methods!=&NativeGameGlobalVertexDataSourceMethods().reference||!data||data->reference.methods!=&NativeGameGlobalVertexDataMethods().reference||
     !data->vertices||!data->indices||!data->vertices->vtableIdentity||!data->indices->vtableIdentity)Fail("receiver lacks genuine prepared native GlobalGVD/VB/IB");
    auto& declarations=owner.vertices.declarations.declarations;
    if(data->declaration<0||data->declaration>=declarations.storage.count||declarations[data->declaration].stride<=0||declarations[data->declaration].driverHandle<0)
     Fail("receiver lacks genuine native driver declaration/stride");
   }
   if(shadowSummary.recognized){owner.shadows.Activate();if(!owner.shadows.Active())Fail("shared renderer leaf is inactive");}
   ShadowBytes input(Serialized().shadowSerialized);LoadNativeCitySceneShadowTree(&tree,nullptr,&input,&treeBorrow.objects,&treeBorrow.vertex.factory);
   if(input.position!=shadowSummary.consumedBytes||tree.depth!=std::int32_t(shadowSummary.depth))Fail("actual receiver tree consumed a different serialized range/depth");
   native->shadowRenderer=tree.renderer;native->shadowGeometry=tree.geometry;native->shadowTree=tree.root;native->shadowTreeDepth=tree.depth;receivers=true;
  }
  void LoadLightmaps(){
   if(loader)loader->LoadEmbeddedLightmaps();else if(environment->Members().lightmaps.count)Fail("genuine ENVI DUAL family must have zero raw lightmaps");
   native->lightmaps=Source().lightmaps;lightmaps=true;
  }
  void ValidatePrerequisites()const{
   owner.RequireOwners();
   if(!native||!ctor||!read||!mesh||!receivers||!lightmaps||native->unavailableMethods!=&owner.construction.Methods())
    Fail("native per-scene constructor/read/mesh/receiver/rawLM stages have not completed");
   if((loader&&(!loader->MembersPrepared()||!loader->MeshesBuilt()||!loader->LightmapsLoaded()))||
    (environment&&(!environment->Prepared()||!environment->MeshesBuilt())))Fail("actual retained source stages were invalidated");
   const auto& source=Source();const auto& callback=Callback();
   if(&source!=sourceIdentity||&callback!=callbackIdentity||native->objects.entries!=source.objects.entries||native->objects.count!=source.objects.count||
    native->lightmaps.entries!=source.lightmaps.entries||native->lightmaps.count!=source.lightmaps.count||native->byte34!=readFlag)
    Fail("native per-scene source/headers/readFlag changed during borrow");
   // The draw pass grows shadowGeometry after the receiver tree is installed.
   if(native->shadowRenderer!=tree.renderer||native->shadowTree!=tree.root||native->shadowTreeDepth!=tree.depth)
    Fail("native per-scene receiver headers were replaced outside their owning lifetime");
   if(sharedDecalRefs){const auto& shared=owner.decals.Data();
    if(!owner.decals.Initialized()||native->decalMaterial!=shared.material||native->decalElement!=shared.element||native->decalIndices8C[0]!=shared.declaration||
     std::int32_t(native->unavailableDecalA4[0])!=shared.textureId)Fail("native scene lost actual shared Decals/texture/declaration owner");}
  }
  void ValidateFull()const{ValidatePrerequisites();if(!warm||!committed)Fail("native scene was not warmed and committed to ONE identity map");}
  void RemoveTree(){
   if(borrows)Fail("finish genuine queued scene borrows before removing shadow receivers");if(!native)return;
   // The cache belongs to the live scene after loading. Return its current
   // allocation to the tree before detaching the scene view.
   shadows::clearGroups(native->shadowGroups);
   tree.geometry=native->shadowGeometry;
   native->shadowRenderer=nullptr;native->shadowGeometry.initialize(score);native->shadowTree=nullptr;native->shadowTreeDepth=0;
   auto* root=tree.root;ClearNativeCitySceneShadowTreeMembers(&tree);if(root)temporary->methods->release(temporary,root);
   tree.depth=0;removedShadows=true; //capturedTEMP root omitted by originalClear
  }
  void ClearBody(){
   if(!native||bodyCleared)return;if(borrows)Fail("actual rawLM/mesh/resolver borrows still live at scene destruction");
   //SOLE Decals keeps its registration/declaration. This scene owns original
   //per-instance decal objectTab and retains genuine material/element refs.
   for(std::int32_t i=0;i<native->decalObjects.count;++i){auto* value=static_cast<NativeCityDecalObject*>(native->decalObjects.entries[i]);
    if(value)DestroyNativeCityDecalObject(value,nullptr,1);native->decalObjects.entries[i]=nullptr;}
   native->unavailableMethods=nullptr;committed=false;warm=false;
   for(std::int32_t i=0;i<native->lightmaps.count;++i){auto*& value=native->lightmaps.entries[i];auto* actual=value;value=nullptr;
    if(actual){const auto* methods=reinterpret_cast<const dx::TextureCommonMethods*>(actual->methods);methods->Release(actual);}}
   RemoveTree();native->progress=nullptr;
   //0065CD10..8F original object order. Null every field so retained Loader
   //can release remaining input/source/cache refs/arrays without doublefree.
   for(std::int32_t i=0;i<native->objects.count;++i){auto& object=native->objects.entries[i];
    if(object.mesh){auto* mesh=object.mesh;object.mesh=nullptr;DestroyGameShaderMesh(mesh);owner.foundation.Bridge().ReleaseAnyMemory(mesh);}
    if(object.name){auto* name=object.name;object.name=nullptr;score->methods->release(score,name);}
    if(object.collisionShadowMesh){auto* tag=static_cast<NativeGamePortalVisibilityTag*>(object.collisionShadowMesh);
     UnregisterGamePortalVisibilityTag(tag);tag->methods->destroy(tag,1);object.collisionShadowMesh=nullptr;}
    if(object.renderer){auto* render=object.renderer;object.renderer=nullptr;if(!render->methods||!render->methods->release)Fail("render-owner lacks genuine virtual+0C release");render->methods->release(render);}
    object.renderFlags=0;if(object.primaryMaterial){auto* material=object.primaryMaterial;object.primaryMaterial=nullptr;ReleaseGameShaderMaterial(material);}
   }
   //Detach POD headers before matching owners release them.No raw0065CC0C.
   native->objects.initialize(score);native->lightmaps.initialize(score);native->objectIndicesFlags05.initialize(score);native->objectOpacity.initialize(score);
   if(loader){loader->ClearMembers();loader.reset();}if(environment){environment->ClearData();environment.reset();}
   owner.cache.Collect(rscnTag,true); //original remove-empty RSCN;other held refs survive
   native->objectOpacity.release();native->objectIndicesFlags05.release();native->dataAC.release();
   auto* element=native->decalElement;native->decalElement=nullptr;if(sharedDecalRefs&&element)ReleaseGameShaderElement(element);
   auto* material=native->decalMaterial;native->decalMaterial=nullptr;if(sharedDecalRefs&&material)ReleaseGameShaderMaterial(material);sharedDecalRefs=false;
   native->shadowGeometry.release();native->shadowData50.release();native->shadowGroups.release();
   native->decalObjects.release();native->lightmaps.release();native->objects.release();sourceIdentity=nullptr;callbackIdentity=nullptr;
   ctor=read=mesh=receivers=lightmaps=false;bodyCleared=true;
  }
  bool bodyCleared=false;
 };
 std::vector<std::unique_ptr<Record>> records;std::vector<std::unique_ptr<Lease>> frameLeases;bool frameActive=false,loadingScene=false;
 Record* loadingRecord=nullptr; //the fiber's pending scene, distinct from retired resident scenes
 State(GameProcessFoundation& f,GameProcessShaderLibrary& l,GameProcessShaderMaterials& m,GameProcessSceneMaterialCache& c,
  GameNativeVertexDataServices& v,GameShaderMeshServices& mesh,GameProcessCitySceneConstruction& ctor,GameProcessCityDecals& d,
  GameProcessCitySceneRendering& r,GameProcessCityScenePasses& p,GameProcessCityShadowRenderer& s,resources::ResourceLoadingRuntime& io,foundation::ZlibWorkspace& z)
  :foundation(f),library(l),materials(m),cache(c),vertices(v),meshes(mesh),construction(ctor),decals(d),rendering(r),passes(p),shadows(s),loading(io),workspace(z){}
 void RequireOwners()const{
  rendering.ValidateBorrowedOwners();passes.ValidateBorrowedOwners();
  //Each term is named so a composition mistake reports exactly which owner differs.
  const struct {bool ok;const char* name;} checks[]={
   {&GameFoundationBridge::Required()==&foundation.Bridge(),"GameFoundationBridge::Required == foundation.Bridge"},
   {library.Loaded(),"shader library loaded"},
   {&GameShaderMaterialServices::Required()==&materials.Materials(),"GameShaderMaterialServices::Required == materials"},
   {&GameProcessSceneMaterialCache::Required()==&cache,"SceneMaterialCache::Required == cache"},
   {&GameNativeVertexDataServices::Required()==&vertices,"NativeVertexData::Required == vertices"},
   {&GameShaderMeshServices::Required()==&meshes,"ShaderMesh::Required == meshes"},
   {&rendering.Foundation()==&foundation,"rendering.Foundation == foundation"},
   {&rendering.Materials()==&materials,"rendering.Materials == materials"},
   {&passes.Rendering()==&rendering,"passes.Rendering == rendering"},
   {&vertices.foundation==&foundation.Bridge(),"vertices.foundation == bridge"},
   {&meshes.foundation==&foundation.Bridge(),"meshes.foundation == bridge"},
   {&vertices.declarations==&meshes.declarations,"vertices.declarations == meshes.declarations"},
   {&vertices.declarations==&rendering.RenderCache().declarations,"vertices.declarations == renderCache.declarations"},
   {&vertices.declarations.driver==&materials.Materials().driver,"vertices.declarations.driver == materials.driver"},
   {&passes.Batch().state.driver==&materials.Materials().driver,"passes.Batch.driver == materials.driver"},
   {&shadows.Foundation()==&foundation,"shadows.Foundation == foundation"},
   {&shadows.Materials()==&materials.Materials(),"shadows.Materials == materials"},
   {&shadows.RenderCache()==&rendering.RenderCache(),"shadows.RenderCache == rendering.RenderCache"},
   {shadows.Active(),"shadow renderer active"}};
  for(const auto& check:checks)
   if(!check.ok)Fail((std::string("all SAME canonical owners are required; differing: ")+check.name).c_str());
  if(&construction.GlobalTransparencyName()!=&rendering.Cells().transparencyName)Fail("scene ctor/rendering must borrow ONE global_transp_r cell");
 }
 void RequireDriver()const{
  RequireOwners();auto* driver=materials.Materials().driver;
  if(!driver||!dx::Methods(*driver).GetDriverDevice||!dx::Methods(*driver).GetDriverDevice(driver))Fail("full scene lifecycle requires genuine canonical DX9 before mutation");
  const auto& d=dx::Methods(*driver);
  if(!d.BeginScene||!d.EndScene||!d.SetMatrixTransform||!d.GetMatrixTransform||!d.GetWorldViewProjection||!d.GetPerspective||!d.SetClipPlane||
   !d.SetClipPlaneMask||!d.CreateTextureDds||!d.GetDriverCapabilities||!d.BindPixelProgram||!d.BindVertexProgram||!d.EnableDepthWrite||
   !d.EnableSeparateAlphaBlend||!d.SetFogPipeline||!d.SetFogColor||!rendering.Cells().projectionAxisExtents)Fail("genuine driver/Batch/LM/transform slots are unavailable");
 }
 Record* Find(const NativeGameShaderScene* scene)const noexcept{for(const auto& r:records)if(NativeView(r->native)==scene)return r.get();return nullptr;}
 Record* Find(const streaming::StreamingScene* scene)const noexcept{for(const auto& r:records)if(&r->identity==scene)return r.get();return nullptr;}
 Record& Required(const NativeGameShaderScene* scene)const{auto* r=Find(scene);if(!r)Fail("native scene address has no owned live identity");r->ValidateFull();return *r;}
 Record& Required(const streaming::StreamingScene* scene)const{auto* r=Find(scene);if(!r)Fail("semantic scene address has no owned native payload");r->ValidateFull();return *r;}
 std::unique_ptr<Record> pendingSky;
 NativeGameShaderScene* Complete(std::unique_ptr<Record> pending, resources::ResourcePackInput& input,
     const NativeCityDbldBlock& block, sh::MaterialTextureResolver* textures,
     NativeGameMaterialElementProgress* progress) {
    RequireDriver();
    if (frameActive || loadingScene) Fail("finish render/read scope before another scene load");
    const auto before = input.Tell();
    loadingScene = true;
    loadingRecord = pending.get();
    try {
        if (!pending->ctor) pending->Construct(progress);
        pending->Read(input, block, textures);
        pending->RegisterPortalTags();
        pending->BuildMeshes();
        pending->BuildReceivers();
        pending->LoadLightmaps();
        {
            Lease lease(*pending);
            rendering.Warmup(*pending->native, lease);
        }
        pending->warm = true;
        SetNativeCitySceneProgress(pending->native, nullptr, nullptr);
        pending->committed = true;
        pending->ValidateFull();
        auto* native = NativeView(pending->native);
        records.push_back(std::move(pending));
        loadingRecord = nullptr;
        loadingScene = false;
        return native;
    } catch (...) {
        pending.reset();
        loadingRecord = nullptr;
        loadingScene = false;
        try { input.SeekTo(before); } catch (...) {}
        throw;
    }
 }
 void Submit(Record& record,bool additional){
  RequireDriver();if(!frameActive)Fail("begin SAME genuine Batch lifetime before submitting scene");
  auto scope=std::make_unique<Lease>(record);auto* lease=scope.get();frameLeases.push_back(std::move(scope));
  //Keep prefixes even on failure:already queued rows may borrow them.
  if(additional)passes.Additional(*record.native,*lease);else passes.Render(*record.native,*lease);
 }
};
GameProcessCityScenes::State::Lease::Lease(Record& value)
 :prefix{{&Methods()},this},record(value),script(value.owner.materials.Materials().script),previous(script.textureResolver),
  sceneIdentity(value.native),objectIdentity(value.native->objects.entries),lightmapIdentity(value.native->lightmaps.entries),
  objectCount(value.native->objects.count),lightmapCount(value.native->lightmaps.count){
 record.ValidatePrerequisites();if(record.borrows==(std::numeric_limits<std::uint32_t>::max)())Fail("native scene borrow counter overflow");
 ++record.borrows;script.textureResolver=&prefix.native;published=true;
}
GameProcessCityScenes::State::Lease::~Lease(){Restore();}
void GameProcessCityScenes::State::Lease::Validate(const NativeCityShaderSceneMemberData& scene)const{
 record.ValidatePrerequisites();if(!published||&scene!=sceneIdentity||record.native!=sceneIdentity||scene.objects.entries!=objectIdentity||
  scene.objects.count!=objectCount||scene.lightmaps.entries!=lightmapIdentity||scene.lightmaps.count!=lightmapCount||script.textureResolver!=&prefix.native)
  Fail("actual per-scene rawLM resolver source/identity/current binding changed");
}
sh::ShaderTextureResolver& GameProcessCityScenes::State::Lease::Resolver()const{Validate(*record.native);return const_cast<sh::ShaderTextureResolver&>(prefix.native);}
void GameProcessCityScenes::State::Lease::Restore()noexcept{if(!published)return;published=false;
 if(script.textureResolver==&prefix.native)script.textureResolver=previous;if(record.borrows)--record.borrows;
}
sh::ShaderScriptTexture* __fastcall GameProcessCityScenes::State::Lease::Resolve(sh::ShaderTextureResolver* input,void*,std::int32_t index){
 if(!input||input->methods!=&Methods())Fail("per-scene rawLM callback received foreign prefix");auto* owner=reinterpret_cast<Prefix*>(input)->owner;
 if(!owner)Fail("per-scene rawLM callback lost host lease");owner->Validate(*owner->record.native);
 return ScriptTextureView(GetNativeCitySceneLightmap(owner->record.native,nullptr,index));
}
GameProcessCityScenes::GameProcessCityScenes(GameProcessFoundation& f,GameProcessShaderLibrary& l,GameProcessShaderMaterials& m,
 GameProcessSceneMaterialCache& c,GameNativeVertexDataServices& v,GameShaderMeshServices& mesh,GameProcessCitySceneConstruction& ctor,
 GameProcessCityDecals& d,GameProcessCitySceneRendering& r,GameProcessCityScenePasses& p,GameProcessCityShadowRenderer& s,
 resources::ResourceLoadingRuntime& io,foundation::ZlibWorkspace& z):state_(std::make_unique<State>(f,l,m,c,v,mesh,ctor,d,r,p,s,io,z)){}
GameProcessCityScenes::~GameProcessCityScenes(){try{Clear();}catch(...){std::terminate();}}
void GameProcessCityScenes::ValidateBorrowedOwners(GameProcessFoundation& f,resources::ManagedTextureManager& textures,resources::ResourceLoadingRuntime& loading)const{
 auto& s=*state_;if(&f!=&s.foundation||&textures!=&s.materials.Materials().textures||&loading!=&s.loading)Fail("full provider requires SAME Foundation/textures/loading");s.RequireDriver();
}
NativeGameShaderScene* GameProcessCityScenes::LoadScene(resources::ResourcePackInput& input,const NativeCityDbldBlock& block,sh::MaterialTextureResolver& textures,
 bool loadTextures,std::int32_t targetMode,NativeGameMaterialElementProgress* progress,std::uint8_t readFlag,const char* name){
 auto& s=*state_;ValidateRange(block);if(!name||!*name)Fail("original diagnostic filename is absent");if(block.tag==enviTag&&loadTextures)Fail("actual ENVI loadTextures must remain0");
 auto pending = std::make_unique<State::Record>(s, name, loadTextures, targetMode, readFlag);
 return s.Complete(std::move(pending), input, block, &textures, progress);
}

void GameProcessCityScenes::ConstructFileSky(void* storage) {
    auto& s = *state_;
    if (!storage) throw std::bad_alloc();
    if (s.loadingScene || s.frameActive || s.pendingSky) Fail("unfinished scene before sky construction");
    s.RequireDriver();
    auto sky = std::make_unique<State::Record>(s, "envi", false, 2, 0);
    // Construction failure leaves the outer allocation with the caller.
    sky->transferredOuter = true;
    sky->Construct(nullptr, storage);
    sky->transferredOuter = false;
    s.pendingSky = std::move(sky);
}

NativeGameShaderScene* GameProcessCityScenes::LoadFile(const char* filename, void* sky,
    bool loadTextures, std::int32_t mode) {
    auto& s = *state_;
    if (sky && (!s.pendingSky || s.pendingSky->native != sky)) Fail("sky storage is not the prepared scene");
    auto pending = sky ? std::move(s.pendingSky) :
        std::make_unique<State::Record>(s, "scene", loadTextures, mode, 0);
    if (!filename || !*filename) throw foundation::StreamError("empty static scene name");
    std::string path(filename);
    if (path.size() < 4 || _stricmp(path.c_str() + path.size() - 4, ".scn")) {
        if (path.back() != '/' && path.back() != '\\') path += '/';
        path += "scene.scn";
    }
    GameProcessResourceFiles files(s.foundation.Files());
    std::int32_t size = 0;
    auto input = files.OpenSizedPack(path.c_str(), size);
    if (!input) throw resources::ResourceError("Cannot open scene file " + path);
    if (size < 24) throw foundation::StreamError("static scene header is truncated");
    pending->name = path;
    pending->targetMode = mode;
    pending->loadTextures = loadTextures;
    return s.Complete(std::move(pending), *input, {0x316e6373u, 0, size}, nullptr, nullptr);
}

void ApplySceneTransparency(NativeCityShaderSceneMemberData& data, const foundation::IniSection& section) {
    // The byte at SceneObject+38 is the primary sort key used by the
    // transparent pass. Only the first matching object is changed per key.
    for (const auto& entry : section.entries) {
        if (entry.name.empty() || entry.name.front() != '_') continue;
        for (int i = 0; i < data.objects.count; ++i) {
            auto& obj = data.objects.entries[i];
            if (!obj.name || _stricmp(obj.name, entry.name.c_str() + 1)) continue;
            obj.lod = static_cast<std::uint8_t>(std::strtol(entry.value.c_str(), nullptr, 0));
            break;
        }
    }
}

void GameProcessCityScenes::ConfigureTransparency(streaming::StreamingScene& scene,
    const foundation::IniSection& section) {
    auto& record = state_->Required(&scene);
    if (record.borrows) Fail("cannot change transparency while the render pass is queued");
    ApplySceneTransparency(*record.native, section);
}

void GameProcessCityScenes::RemoveShadows(NativeGameShaderScene& scene){auto& record=state_->Required(&scene);record.RemoveTree();record.ValidateFull();}
streaming::StreamingScene& GameProcessCityScenes::SemanticIdentity(NativeGameShaderScene& scene){return state_->Required(&scene).identity;}
void GameProcessCityScenes::DestroyScene(NativeGameShaderScene* scene,std::uint32_t flags){
 auto& s=*state_;auto* record=s.Find(scene);if(!record)Fail("destroy scene only through genuine owned identity");
 //The loading fiber yields while reading a NEW scene. World may retire an
 //unrelated resident scene between its frame borrows; the global loading
 //flag does not make that old scene part of the active read operation.
 if(record->borrows||s.frameActive||s.loadingRecord==record){
  LrcLog("[CITY_DESTROY_BUSY] scene=%p borrows=%u frameActive=%u loadingScene=%u leases=%u scenes=%u\n",
   scene,record->borrows,s.frameActive?1u:0u,s.loadingScene?1u:0u,
   static_cast<unsigned>(s.frameLeases.size()),static_cast<unsigned>(s.records.size()));
  Fail("finish actual queued/read borrows before scene destruction");
 }
 if(s.loadingScene) LrcLog("[CITY_STREAM_RETIRE] resident='%s' scene=%p borrows=0 frameActive=0 loading='%s'\n",
  record->name.c_str(),scene,s.loadingRecord?s.loadingRecord->name.c_str():"(constructing)");
 auto at=std::find_if(s.records.begin(),s.records.end(),[&](const auto& value){return value.get()==record;});
 record->ClearBody(); //all raw headers/borrowers gone BEFORE map retirement
 if(!(flags&1u))record->transferredOuter=true; //World scalar wrapper frees SAME actual0xDC separately
 s.records.erase(at);
}
bool GameProcessCityScenes::OwnsScene(const NativeGameShaderScene& scene)const noexcept{return state_->Find(&scene)!=nullptr;}
NativeGameShaderScene& GameProcessCityScenes::NativeScene(streaming::StreamingScene& scene){return *NativeView(state_->Required(&scene).native);}
streaming::StreamingScene* GameProcessCityScenes::FindIdentity(const NativeGameShaderScene* scene)const noexcept{auto* record=state_->Find(scene);return record?&record->identity:nullptr;}
streaming::StreamingScene* GameProcessCityScenes::CreateScene(foundation::ByteInput& input,bool textures,int mode){
 auto* actual=dynamic_cast<CityDbldSceneInput*>(&input);if(!actual)Fail("expected CityDbldSceneInput for a binary pack, use LoadFile for a scene directory");
 auto* scene=LoadScene(actual->Pack(),actual->Block(),actual->Textures(),textures,mode,actual->Progress(),actual->ReadFlag(),actual->Name());return &SemanticIdentity(*scene);
}
void GameProcessCityScenes::DestroyScene(streaming::StreamingScene* scene){auto& record=state_->Required(scene);DestroyScene(NativeView(record.native),1);}
void GameProcessCityScenes::BeginRender(){auto& s=*state_;s.RequireDriver();
 //loadingScene is deliberately NOT checked: the streaming fiber (006D2C1C) yields in the middle of LoadScene and the main
 //loop keeps drawing frames while a block loads; the original Batch begin (0064d138) has no such guard.
 if(s.frameActive||!s.frameLeases.empty())Fail("canonical native Batch scope is not reentrant");EngineBeginRenderCall0064d138();s.frameActive=true;
}
void GameProcessCityScenes::EndRender(){auto& s=*state_;if(!s.frameActive)Fail("canonical Batch scope was not begun");s.RequireDriver();
 EngineEndRenderCall0064d7ec(); //failed Flush keeps active+all native prefixes alive
 //Genuine nativeFlush preserves entering resolver.Pop after cached borrows,not submission.
 while(!s.frameLeases.empty())s.frameLeases.pop_back();s.frameActive=false;
}
void GameProcessCityScenes::SetClip(streaming::StreamingScene& scene,const streaming::SceneClip& clip){auto& record=state_->Required(&scene);
 if(record.borrows)Fail("do not mutate clipping during queued scene borrow");state_->passes.Clip(*record.native,clip);
}
void GameProcessCityScenes::Render(streaming::StreamingScene& scene){state_->Submit(state_->Required(&scene),false);}
void GameProcessCityScenes::RenderReflection(streaming::StreamingScene& scene,
 std::int32_t threshold,const dx::MatrixTransform& projection,const float* extents,
 const foundation::PerspectiveFrustum& frustum){
 auto& s=*state_;s.RequireDriver();if(!s.frameActive)Fail("begin SAME Batch before reflection scene submission");
 auto& record=s.Required(&scene);auto scope=std::make_unique<State::Lease>(record);
 auto* lease=scope.get();s.frameLeases.push_back(std::move(scope));
 lease->Validate(*record.native);
 //00435DEA..435DFC: signed comparison against the low32 word of faces*6.
 //This deliberately uses the un-clipped object table, as in the original.
 for(std::int32_t i=0;i<record.native->objects.count;++i){
  auto& object=record.native->objects.entries[i];if(!object.mesh)continue;
  const auto vertices=static_cast<std::int32_t>(object.mesh->totalFaces*6u);
  if(threshold<=vertices)continue;
  SubmitNativeCityReflectionObject(&object,nullptr,&projection,extents,&frustum);
 }
 lease->Validate(*record.native);
}
void GameProcessCityScenes::RenderAdditionalPass(streaming::StreamingScene& scene){state_->Submit(state_->Required(&scene),true);}
const NativeCityShaderSceneMemberData& GameProcessCityScenes::Members(const NativeGameShaderScene& scene)const{return *state_->Required(&scene).native;}
const NativeCityShadowTreeDataSummary& GameProcessCityScenes::ShadowData(const NativeGameShaderScene& scene)const{return state_->Required(&scene).shadowSummary;}
std::size_t GameProcessCityScenes::SceneCount()const noexcept{return state_->records.size();}
bool GameProcessCityScenes::RenderScopeActive()const noexcept{return state_->frameActive;}
void GameProcessCityScenes::Clear(){auto& s=*state_;if(s.frameActive||s.loadingScene||!s.frameLeases.empty())Fail("finish real render/read scopes before scene owner cleanup");
 s.pendingSky.reset();
 while(!s.records.empty())DestroyScene(NativeView(s.records.back()->native),1);
}
}
