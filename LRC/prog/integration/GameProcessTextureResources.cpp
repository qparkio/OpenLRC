#include "GameProcessTextureResources.h"
#include "GameProcessFoundation.h"
#include "GameProcessVideo.h"
#include "LrcLog.h"
#include "recovery/dtx_resource_codec.h"
#include "recovery/managed_textures.h"
#include "include/native_dxt_encoder.h"
#include <cstring>
#include <stdexcept>
#include <string>

namespace lrc::game {
namespace {
namespace dx = dagor_native::dx9;
namespace hdr = dagor_native::textures;
//CRT0070323C installs00A02F30 at009A2280. Its exact three native slots are
//0070310C RET8,0049627C XOR EAX,EAX/RET8,004010C0 RET12. Missing placeholder
//textures therefore legitimately return null while retaining no manager ref.
class PlaceholderTextureFactory final : public resources::ManagedTextureFactory {
public:
    void RegisterName(const char*,std::int32_t) override {}
    resources::RawTexture CreateTexture(std::int32_t,std::int32_t) override {return 0;}
    void ReleaseTexture(resources::RawTexture,std::int32_t,std::int32_t) override {}
};
dx::BufferAllocator Buffer(foundation::ContainerAllocator& allocator) {
    return {allocator.context, allocator.allocate, allocator.getSize,
        allocator.reallocate, allocator.release};
}
}
struct GameProcessTextureResources::State final : resources::ResourceTextureCodec {
    GameProcessFoundation& foundation;
    resources::GameResources& resources;
    GameProcessVideo& video;
    textures::DtxRuntime dtx{};
    resources::ResourceLoadingRuntime& loading;
    resources::DtxResourceTextureCodec decoder;
    resources::ManagedResourceTextureHost host;
    resources::TextureResourceFactory factory;
    PlaceholderTextureFactory placeholder;
    bool registered = false, shutdown = false;

    void BindLoadingCallbacks() noexcept {
        //DTX consumers retain this record between decode calls. Borrow the
        //canonical callback at invocation time, rather than copying a scene
        //fiber's transient Source/Wait pointers into a process texture owner.
        dtx.loading=loading;
        dtx.loading.callbackContext=this;
        dtx.loading.source=[](void* context,const char* file,std::int32_t line) {
            auto& self=*static_cast<State*>(context);
            resources::SetResourceLoadingSource(self.loading,file,line);
        };
        dtx.loading.wait=[](void* context,std::int32_t milliseconds) {
            auto& self=*static_cast<State*>(context);
            resources::WaitForResourceLoading(self.loading,milliseconds);
        };
    }

    State(GameProcessFoundation& f, resources::GameResources& r, GameProcessVideo& v,
        resources::ManagedTextureManager& manager, hdr::DxtEncoderRuntime& compressor,
        resources::ResourceLoadingRuntime& callbacks)
        : foundation(f), resources(r), video(v), loading(callbacks), decoder(dtx),
          host(manager,*this), factory(r,host) {
        BindLoadingCallbacks();
        dtx.hdr.temporaryAllocator = Buffer(f.TemporaryBackend());
        dtx.hdr.codecContext = &compressor;
        dtx.hdr.compressDxt = &hdr::DxtImageCompressor;
        dtx.hdr.diagnostics.context = this;
        dtx.hdr.diagnostics.report = [](void*,hdr::HdrTextureFailure failure,
            const char* name,const char* error,std::int32_t,std::int32_t,std::int32_t,std::int32_t) {
            throw resources::ResourceError("Original HDR texture stage " +
                std::to_string(static_cast<int>(failure)) + ": " + (name?name:"") +
                " " + (error?error:""));
        };
        dtx.diagnosticContext = this;
        dtx.report = [](void*,textures::DtxFailure failure,std::uint32_t detail,const char* error) {
            throw resources::ResourceError("Original DTX texture stage " +
                std::to_string(static_cast<int>(failure)) + " detail=" +
                std::to_string(detail) + " " + (error?error:""));
        };
    }
    void Synchronize() {
        auto* driver = video.Driver().current;
        if (!driver || !dx::Methods(*driver).GetDriverDevice(driver))
            throw resources::ResourceError("Original Texture factory requires the live process DX9 device");
        //HdrDriver3d is the exact same original Driver3d prefix and slots.
        //No host object, alternative method table or semantic overlay is used.
        static_assert(offsetof(dx::DriverMethods,CreateTextureImage)==0x48);
        static_assert(offsetof(dx::DriverMethods,CreateTextureDds)==0x4c);
        dtx.hdr.driver = reinterpret_cast<hdr::HdrDriver3d*>(driver);
        dtx.defaultQuality = video.Globals().textureQualityLevel;
        //This runtime's legacy interface stores values. Refresh the existing
        //process callback record at every entry, rather than owning a second
        //loading callback or a second mutable texture-quality setting.
        BindLoadingCallbacks();
    }
    resources::RawTexture DecodeTexture(resources::ResourcePackInput& input,
        std::int32_t bytes,std::int32_t quality,std::uint32_t flags,
        std::int32_t levels,std::int32_t fatal,std::int32_t software) override {
        if (shutdown) throw resources::ResourceError("Original Texture factory was shut down");
        Synchronize();
        return decoder.DecodeTexture(input,bytes,quality,flags,levels,fatal,software);
    }
    void DestroyTexture(resources::RawTexture texture) override {
        decoder.DestroyTexture(texture);
    }
};
GameProcessTextureResources::GameProcessTextureResources(GameProcessFoundation& f,
    resources::GameResources& r,GameProcessVideo& v,resources::ManagedTextureManager& m,
    hdr::DxtEncoderRuntime& compressor,resources::ResourceLoadingRuntime& callbacks)
    :state_(std::make_unique<State>(f,r,v,m,compressor,callbacks)) {}
GameProcessTextureResources::~GameProcessTextureResources() {
    try { Shutdown(); } catch (...) { (void)state_.release(); } //retain live borrowers
}
void GameProcessTextureResources::Register() {
    auto& state=*state_;
    if (state.shutdown) throw resources::ResourceError("Cannot register a shut-down Texture factory");
    state.Synchronize();
    state.resources.RegisterFactory(&state.factory);
    state.registered=true;
}
resources::TextureResourceFactory& GameProcessTextureResources::Factory() noexcept {
    return state_->factory;
}
resources::ManagedTextureFactory& GameProcessTextureResources::PlaceholderFactory() noexcept {
    return state_->placeholder;
}
textures::DtxRuntime& GameProcessTextureResources::DecodingRuntime() noexcept {
    return state_->dtx;
}
std::int32_t GameProcessTextureResources::AcquireId(std::int32_t id) {
    if (!state_->registered || state_->shutdown)
        throw resources::ResourceError("Original Texture factory is not registered");
    if (state_->resources.ClassId(id)!=0xfa2d34b4u)
        throw resources::ResourceError("Texture resource does not have its original FA2D34B4 class");
    const auto word=static_cast<std::uint32_t>(state_->factory.Acquire(id));
    std::int32_t result;
    std::memcpy(&result,&word,sizeof(result));
    return result;
}
void GameProcessTextureResources::FreeUnused() { state_->factory.FreeUnused(); }
void GameProcessTextureResources::Shutdown() {
    auto& state=*state_;
    if (state.shutdown) return;
    state.factory.FreeUnused();
    if (!state.factory.Entries().empty())
        throw resources::ResourceError("Native Texture resources still have live material/scene references");
    state.shutdown=true;
    LrcLog("[TEXTURE_RESOURCES] Native GRP/DTX texture cache released\n");
}
}
