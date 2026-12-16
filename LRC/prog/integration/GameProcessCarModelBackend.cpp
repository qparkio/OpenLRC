#include "GameProcessCarModelBackend.h"
#include "GameProcessCarModelVisual.h"
#include "GameProcessModelSceneRenderer.h"
#include "GameProcessTextureResources.h"
#include "GameProcessPaintResources.h"
#include "GameProcessTunerResources.h"
#include "recovery/managed_textures.h"
#include <algorithm>
#include <array>

namespace lrc::game {
namespace {
class TextureIds final : public dagor_native::shaders::MaterialTextureResolver {
public:
    TextureIds(const CarModelSceneData& data,resources::ManagedTextureManager& managed,
        resources::ManagedTextureFactory& placeholders):data_(data),managed_(managed),placeholders_(placeholders) {}
    std::int32_t Resolve(std::int32_t index) override {
        if(index==-1)return -1;
        if(index<0||std::size_t(index)>=data_.textureNames.size())
            throw resources::ResourceError("Original CarModel material texture index is outside its serialized names");
        const auto& name=data_.textureNames[index];
        if(!name.empty()&&name[0]=='#')
            return resources::RegisterManagedTextureName(managed_,name.c_str(),&placeholders_);
        return resources::RegisterManagedTextureName(managed_,name.c_str());
    }
private:
    const CarModelSceneData& data_;
    resources::ManagedTextureManager& managed_;
    resources::ManagedTextureFactory& placeholders_;
};
}
GameProcessCarModelBackend::GameProcessCarModelBackend(GameProcessCarModelResources& models,
    GameProcessCarModelVisual& graph,GameProcessModelSceneRenderer& renderer,
    resources::GameResources& resources,GameProcessTextureResources& textures,
    GameProcessPaintResources& paints,GameProcessTunerResources& tuners,
    resources::ManagedTextureManager& managed) noexcept
    :models_(models),graph_(graph),renderer_(renderer),resources_(resources),
     textures_(textures),paints_(paints),tuners_(tuners),managed_(managed) {}
void GameProcessCarModelBackend::RequireGraphics() const {
    if(!renderer_.Active()||!graph_.RendererBound()||!graph_.NativeDriverBound())
        throw resources::ResourceError("Original CarModel/WheelModel require the active native scene renderer and live driver");
    const auto& factories=resources_.Factories();
    const std::array<resources::GameResourceFactory*,4> required{
        &textures_.Factory(),&paints_.DiffuseFactory(),&paints_.MaskFactory(),&tuners_.Factory()};
    for(auto* factory:required)
        if(std::find(factories.begin(),factories.end(),factory)==factories.end())
            throw resources::ResourceError("Original CarModel/WheelModel require registered native texture, paint and tuner owners");
}
void GameProcessCarModelBackend::Activate() {
    RequireGraphics();models_.BindVisualBackend(*this);active_=true;
}
NativeGarageVisualResource* GameProcessCarModelBackend::BuildVisual(const CarModelPreparedData& data) {
    if(!active_)throw resources::ResourceError("Original model backend is not active");
    RequireGraphics();
    TextureIds ids(data.scene,managed_,textures_.PlaceholderFactory());
    auto* visual=graph_.PrepareNativeData(data,ids);
    auto* result=reinterpret_cast<NativeGarageVisualResource*>(visual);
    try {
        if(!(data.loadFlags&1u))graph_.BuildMeshes(*result); //native reader flag policy
        return result; //fresh genuine DObject refs0; definition immediately retains
    }catch(...) {
        visual->reference.methods->destroy(&visual->reference,1);
        throw;
    }
}
void GameProcessCarModelBackend::InitializeVisual(NativeGarageVisualResource& visual,
    const CarModelPreparedData& data,resources::GameResources& resources,
    const std::int32_t* references,std::int32_t count) {
    if(!active_||&resources!=&resources_)throw resources::ResourceError("Original model initialization requires its canonical resource owner");
    RequireGraphics();
    graph_.InitializeReferenceData(visual,data,resources,references,count,textures_,paints_,tuners_,managed_);
}
GameCarPhysicalVisualBindings GameProcessCarModelBackend::PhysicalVisualBindings() {
    if(!active_||!models_.GraphicsBound())throw resources::ResourceError("Car/Shassi visuals require the active original model factory backend");
    RequireGraphics();
    return {this,&RequireOwnedVisual};
}
NativeGarageVisualResource& GameProcessCarModelBackend::RequireOwnedVisual(void* context,
    resources::ResourceHandle handle,std::uint32_t classId) {
    auto& owner=*static_cast<GameProcessCarModelBackend*>(context);
    owner.RequireGraphics();
    const auto& model=owner.models_.View(handle);
    if(!model.references||!model.visual||owner.resources_.ClassId(model.resourceId)!=classId)
        throw resources::ResourceError("Car/Shassi reference is not an acquired native model of the required resource class");
    owner.graph_.ValidateBorrowedLod(reinterpret_cast<const NativeCarModelLodResource*>(model.visual));
    return *model.visual;
}
}
