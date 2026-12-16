#include "GameProcessWheelEffectsGpu.h"
#include "GameProcessWheelEffects.h"
#include "GameProcessFoundation.h"
#include "GameProcessShaderMaterials.h"
#include "game/GameLegacyMaterialTextures.h"
#include "include/native_dx9_texture_dispatch.h"
#include <new>
#include <stdexcept>

namespace lrc::game {
namespace sh=dagor_native::shaders;
namespace dx=dagor_native::dx9;
namespace {
constexpr sh::ShaderVertexChannel nativeChannels[3]={
    {{0x20000,0,0}},{{0x40000,2,0}},{{0x10000,3,0}}
}; //004cd15f..004cd1aa; three native12-byte channels, stride derived by0066578c
constexpr const char* nativeSource="../..\\LRC/prog/car\\TireTracks.cpp";
struct ChannelTable {
    ScoreNativeTable<sh::ShaderVertexChannel> value{};
    explicit ChannelTable(NativeScoreAllocator* allocator) {
        value.initialize(allocator);
        const auto start=value.appendUninitialized(3);
        if(start<0||!value.entries) throw std::bad_alloc();
        for(std::int32_t index=0;index<3;++index) value.entries[start+index]=nativeChannels[index];
    }
    ~ChannelTable(){value.release();}
};
struct TemporarySource {
    NativeGameMaterialSource* value=nullptr;
    ~TemporarySource(){if(value) ReleaseGameMaterialSource(value);}
};
struct DescriptionText {
    NativeScoreString value{0,0,nullptr,lrc_score_host::stringAllocator};
    ~DescriptionText(){if(value.characters)value.allocator->methods->release(value.allocator,value.characters);}
    const char* Text() const noexcept {return value.characters&&value.count>0?value.characters:"";}
};
}
struct GameProcessWheelEffectsGpu::Storage {
    GameProcessFoundation& foundation;
    GameProcessWheelEffects& wheels;
    GameNativeShaderBufferServices& buffers;
    GameLegacyMaterialTextureServices& textures;
    GameProcessShaderMaterials& shaders;
    NativeGameShaderMaterial* material=nullptr; //00931a6c
    NativeGameShaderElement* element=nullptr; //00931a70
    bool initialized=false,exitsRegistered=false;
    Storage(GameProcessFoundation& f,GameProcessWheelEffects& w,
        GameNativeShaderBufferServices& b,GameLegacyMaterialTextureServices& t,
        GameProcessShaderMaterials& m):foundation(f),wheels(w),buffers(b),textures(t),shaders(m) {}
    NativeGameShaderBuffer* Buffer() const noexcept {
        return reinterpret_cast<NativeGameShaderBuffer*>(wheels.Renderer());
    }
    void Check() const {
        if(!wheels.Active()||&GameFoundationBridge::Required()!=&foundation.Bridge()||
            &GameNativeShaderBufferServices::Required()!=&buffers||
            &GameLegacyMaterialTextureServices::Required()!=&textures||
            &GameMaterialSourceServices::Required()!=&shaders.Sources()||
            &GameShaderMaterialServices::Required()!=&shaders.Materials())
            throw std::logic_error("Native wheel GPU preparation requires its canonical WheelEffects/Foundation/buffer/legacy-texture/material owners");
        auto& backend=buffers.backend;
        if(!backend.driver||!backend.wrappers||!backend.deleteWrapper||!backend.driverFailure||!backend.capacityFailure||
            &backend.driver!=&textures.state.driver||&backend.driver!=&shaders.Materials().driver||
            &backend.driver!=&backend.declarations.driver||&textures.foundation!=&foundation.Bridge())
            throw std::logic_error("Native wheel GPU preparation requires the same live driver/declarations and real allocator/delete/diagnostic bindings");
    }
    void RegisterExits() {
        if(exitsRegistered) return;
        const auto exits=foundation.Exits();
        //Original004ccd88/004ccda4 clear the two canonical smart pointers.
        //Their contexts, buffers, DObject/material services and driver must
        //remain alive through Foundation.RunProcessExits, as in other owners.
        exits.add(exits.context,[](void* context){
            auto& s=*static_cast<Storage*>(context);auto* old=s.material;s.material=nullptr;
            if(old)ReleaseGameShaderMaterial(old);
        },this);
        exits.add(exits.context,[](void* context){
            auto& s=*static_cast<Storage*>(context);auto* old=s.element;s.element=nullptr;
            if(old)ReleaseGameShaderElement(old);
        },this);
        exitsRegistered=true;
    }
    void ReleaseGpu() {
        //004cc602 destroys renderer before clearing material and element.
        //Do not release the legacy preload lease here: original004cc518
        //does not call00698780; the sole legacy cache owns its final teardown.
        if(auto* buffer=Buffer()) {
            DestroyNativeShaderBuffer(buffer,1);
            wheels.Renderer()=nullptr;
        }
        auto* oldMaterial=material;material=nullptr;
        if(oldMaterial)ReleaseGameShaderMaterial(oldMaterial);
        auto* oldElement=element;element=nullptr;
        if(oldElement)ReleaseGameShaderElement(oldElement);
        initialized=false;
    }
};
GameProcessWheelEffectsGpu::GameProcessWheelEffectsGpu(GameProcessFoundation& foundation,
    GameProcessWheelEffects& wheels,GameNativeShaderBufferServices& buffers,
    GameLegacyMaterialTextureServices& textures,GameProcessShaderMaterials& materials)
    :storage_(std::make_unique<Storage>(foundation,wheels,buffers,textures,materials)) {
    wheels.BindGpuOwner(*this);
}
GameProcessWheelEffectsGpu::~GameProcessWheelEffectsGpu(){
    Shutdown();storage_->wheels.UnbindGpuOwner(*this);
}
void GameProcessWheelEffectsGpu::InitializeScene(const char* filename) {
    auto& s=*storage_;s.Check();
    if(s.Buffer()||s.material||s.element||s.initialized)
        throw std::logic_error("Native wheel GPU resources must be released before a second scene initialization");
    (void)s.wheels.LoadConfiguration(filename); //004cce54..004cd0cd,original defaults on missing file
    s.RegisterExits();
    try {
        ChannelTable channels(s.foundation.Bridge().RequiredDefaultAllocator()); //007a7e2c
        auto* score=s.foundation.Bridge().RequiredScoreAllocator();
        auto* buffer=static_cast<NativeGameShaderBuffer*>(score->methods->allocate(score,0x1c));
        if(!buffer)throw std::bad_alloc();
        *buffer={}; //constructor first initializes these fields before any external call
        try {
            const auto vertices=s.wheels.Effects().state.vertexLimit;
            ConstructNativeShaderBuffer(buffer,channels.value.entries,channels.value.count,vertices,vertices-2);
        } catch(...) {DestroyNativeShaderBuffer(buffer,1);throw;}
        s.wheels.Renderer()=reinterpret_cast<NativePhysicalWheelRenderOwner*>(buffer); //004cd1d6
        auto* defaults=s.foundation.Bridge().RequiredDefaultAllocator();
        TemporarySource source;
        auto* reservation=static_cast<NativeGameMaterialSource*>(defaults->methods->allocate(defaults,0x8c));
        if(!reservation)throw std::bad_alloc();
        source.value=ConstructGameMaterialSource(reservation); //00698448,refs1,untouched native colors
        SetGameMaterialShaderClass(source.value,nullptr,"tires_default"); //native+28
        if(const auto* filename=s.wheels.TextureName()) {
            const auto token=LegacyMaterialTextureId(filename); //006f9d34,no new name map
            source.value->textureTokens[0]=token; //original direct store004cd234
            if(auto* texture=AcquireLegacyMaterialTexture2D(token,0,1)) { //00697e58,kind0,required1
                const auto& methods=*static_cast<const dx::CompleteTexture2DMethods*>(texture->methods);
                methods.SetAddress(texture,1); //native primary+18,not SetFilter+28
            }
        }
        auto* material=CreateGameShaderMaterial(source.value,0); //00650dd4,original option0
        if(material)AddGameShaderMaterialReference(material);
        s.material=material; //the temporary/global native assignments have this net+1 ownership
        source.value=nullptr;ReleaseGameMaterialSource(reservation); //004cd2ac,source no longer retained
        if(!material) {
            s.foundation.Diagnostics().SetContext(nativeSource,0x287);
            s.foundation.Diagnostics().FatalWithShutdown("StdGuiRender - shader '%s' not found!","tires_default");
            throw std::logic_error("Native tire material diagnostic returned without its required shader");
        }
        if(!(MatchGameShaderMaterialChannels(material,nullptr,nullptr,channels.value.entries,channels.value.count)&0xffu)) {
            s.foundation.Diagnostics().SetContext(nativeSource,0x28c);
            DescriptionText description;DescribeGameShaderMaterial(material,nullptr,&description.value);
            s.foundation.Diagnostics().FatalWithShutdown("TireTracks::init - invalid channels for shader '%s'!",description.Text());
            throw std::logic_error("Native tire channel diagnostic returned without matching channels");
        }
        auto* element=AcquireGameShaderMaterialElement(material,nullptr,nullptr,nullptr,nullptr); //native+5c,borrowed cache
        if(!element)throw std::logic_error("Native tires_default material returned no genuine shader element");
        AddGameShaderElementReference(element);s.element=element; //sole00931a70 net+1
        SetNativeShaderBufferElement(buffer,element); //0064e0ac retains its own canonical element ref
        s.wheels.Effects().state.vertexCount=0; //004cd351
        if(!buffer->vertices||!buffer->vertices->resource||!buffer->indices||!buffer->indices->resource)
            throw std::logic_error("Native tire buffer has no genuine GPU vertex/index resources");
        s.initialized=true;
    } catch(...) {s.ReleaseGpu();throw;}
}
void GameProcessWheelEffectsGpu::Shutdown(){storage_->ReleaseGpu();}
bool GameProcessWheelEffectsGpu::Initialized() const noexcept{return storage_->initialized;}
NativeGameShaderBuffer* GameProcessWheelEffectsGpu::Buffer() const noexcept{return storage_->Buffer();}
NativeGameShaderMaterial*& GameProcessWheelEffectsGpu::Material() noexcept{return storage_->material;}
NativeGameShaderElement*& GameProcessWheelEffectsGpu::Element() noexcept{return storage_->element;}
}
