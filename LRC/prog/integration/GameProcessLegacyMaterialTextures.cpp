#include "GameProcessLegacyMaterialTextures.h"
#include "GameProcessFoundation.h"
#include "GameProcessVideo.h"
#include "GameProcessMovies.h"
#include "GameProcessTextureResources.h"
#include "LrcLog.h"
#include "recovery/game_resources.h"
#include "recovery/managed_textures.h"
#include <stdexcept>
#include <string>

namespace lrc::game {
namespace {
template<class T> void ReleaseTable(ScoreNativeTable<T>& table) {
    if(table.entries)table.allocator->methods->release(table.allocator,table.entries);
    table.entries=nullptr;table.capacity=table.count=0;
}
}
struct GameProcessLegacyMaterialTextures::State final : resources::ManagedTextureFactory {
    GameProcessFoundation& foundation;
    GameProcessMovies& movies;
    ScoreNativeTable<char*> names{}; //009a2088..94
    ScoreNativeTable<NativeLegacyMaterialTextureEntry> cache{}; //009a14d0..dc
    NativeLegacyTextureFactory* factory3=nullptr; //009a14e0
    NativeLegacyTextureFactory* factory2=nullptr; //009a14e4
    NativeLegacyTextureFactory* factory1=nullptr; //009a14e8
    NativeLegacyTextureFactory* factory0=nullptr; //009a14ec
    std::uint32_t factoryField04=0,factoryField08=0; //009b24c0/c4 BSS
    NativeScoreAllocator* parserAllocator=nullptr; //009b2f4c BSS; native fallback
    std::uint32_t grayScratch[12]{}; //009b64f0..51c
    dagor_native::dx9::VideoModuleGlobals videoGlobals;
    textures::DtxFileRuntime files;
    math::MathErrorProvider errors;
    GameLegacyMaterialTextureServices services;
    //The original default file factory009a2274 is distinct from the four
    //legacy animation factories. It transfers frame0 into the same manager.
    std::int32_t missingTextureId=-1; //009a2278,constructor007030fc
    dagor_native::dx9::TextureResourceRecord* fallbackTexture=nullptr; //009a227c BSS
    std::size_t liveManagedTextures=0; //diagnostic count, not a native cell
    bool active=false,shutdown=false;

    State(GameProcessFoundation& f,GameProcessVideo& v,GameProcessMovies& m,
        GameProcessTextureResources& textureResources)
        :foundation(f),movies(m),videoGlobals(v.Globals()),
        files{textureResources.DecodingRuntime(),f.Files(),f.StringBackend()},
        errors{nullptr,[](void*,const math::MathErrorRequest& request){
            //The recovered arithmetic supplies the result for ordinary
            //inputs. Its exceptional native CRT policy is not composed yet.
            throw resources::ResourceError("Legacy texture native CRT math-error continuation is not composed; code="+
                std::to_string(request.code));
        }},
        services({v.Driver().current,names,cache,factory3,factory2,factory1,factory0,
            factoryField04,factoryField08,parserAllocator,grayScratch},
            f.Bridge(),v.ImageCodecs(),files,videoGlobals,f.MathCpuClassification(),errors) {
        files.report=[](void*,textures::DtxFileFailure failure,const char* name,
            std::uint32_t bytes,const char* error){
            if(failure==textures::DtxFileFailure::HighPrecisionDds){
                LrcLog("[LEGACY_TEXTURES] Native DDS precision warning: %s\n",name?name:"");
                return;
            }
            throw resources::ResourceError("Original legacy texture file stage "+
                std::to_string(static_cast<int>(failure))+": "+(name?name:"")+" bytes="+
                std::to_string(bytes)+" "+(error?error:""));
        };
    }
    std::size_t Live() const noexcept {
        std::size_t count=0;
        for(std::int32_t at=0;at<cache.count;++at)
            for(auto* animation:cache.entries[at].animations)count+=animation?1u:0u;
        return count;
    }
    void Source(std::int32_t line) {
        resources::SetResourceLoadingSource(files.textures.loading,
            "../..\\prog/engine/core\\filetexturefactory.cpp",line);
    }
    void RegisterName(const char*,std::int32_t) override {} //0070310c RET8
    resources::RawTexture CreateTexture(std::int32_t id,std::int32_t variant) override {
        if(!active||shutdown)throw resources::ResourceError("Original file texture factory is not active");
        auto& manager=movies.Textures();Source(0x25);
        const auto& name=manager.Name(id);
        if(name.empty())return 0;
        Source(0x28);
        auto* animation=LoadLegacyTextureAnimation(name.c_str(),nullptr,0); //00710194
        Source(0x2a);
        if(animation){
            dagor_native::dx9::TextureResourceRecord* texture=nullptr;
            if(animation->frames.count){
                texture=animation->frames.entries[0];
                animation->frames.entries[0]=nullptr; //0070318c transfers ownership
            }
            Source(0x43);DestroyLegacyTextureAnimation(animation,1);
            if(texture)++liveManagedTextures;
            return reinterpret_cast<resources::RawTexture>(texture);
        }
        if(missingTextureId==-1){
            Source(0x30);missingTextureId=manager.RegisterName("tex/missing",this);
        }
        if(missingTextureId==id)return 0; //original fallback recursion guard
        Source(0x37);
        fallbackTexture=reinterpret_cast<dagor_native::dx9::TextureResourceRecord*>(
            manager.Acquire(missingTextureId,variant));
        return reinterpret_cast<resources::RawTexture>(fallbackTexture);
    }
    void ReleaseTexture(resources::RawTexture raw,std::int32_t id,std::int32_t variant) override {
        auto* texture=reinterpret_cast<dagor_native::dx9::TextureResourceRecord*>(raw);
        //007031ec distinguishes a borrowed fallback from its own record.
        if(texture==fallbackTexture&&id!=missingTextureId){
            Source(0x50);movies.Textures().Release(missingTextureId,variant);
            return;
        }
        if(texture){texture->methods->Release(texture);if(liveManagedTextures)--liveManagedTextures;}
        if(texture==fallbackTexture)fallbackTexture=nullptr;
    }
};
GameProcessLegacyMaterialTextures::GameProcessLegacyMaterialTextures(GameProcessFoundation& f,
    GameProcessVideo& v,GameProcessMovies& m,GameProcessTextureResources& t)
    :state_(std::make_unique<State>(f,v,m,t)) {}
GameProcessLegacyMaterialTextures::~GameProcessLegacyMaterialTextures(){
    try{Shutdown();}catch(...){(void)state_.release();} //retain outstanding native borrowers
}
void GameProcessLegacyMaterialTextures::Activate(){
    auto& s=*state_;
    if(s.shutdown)throw std::logic_error("Legacy material texture owner was shut down");
    if(s.active)return;
    //The CRT Tab headers capture the same score allocator as the native
    //name/cache functions; no independent filename registry is introduced.
    auto* allocator=s.foundation.Bridge().ScoreAllocator();
    s.names.initialize(allocator);s.cache.initialize(allocator);
    s.services.Activate();s.active=true;
    s.movies.SetTextureNameResolver(&s,[](void*,std::uint32_t token)->const char*{
        //Native token fields are16-bit. FFFF is the original missing name.
        return token<=0xffffu?LegacyMaterialTextureName(static_cast<std::uint16_t>(token)):nullptr;
    });
}
void GameProcessLegacyMaterialTextures::Shutdown(){
    auto& s=*state_;if(s.shutdown)return;
    if(s.liveManagedTextures) {
        LrcLog("[LEGACY_TEXTURES] Shutdown has %u live file textures\n",
            static_cast<unsigned>(s.liveManagedTextures));
        for(const auto& record:s.movies.Textures().Records()) if(record)
            for(const auto& variant:record->variants)
                if(variant.factory==&s && variant.texture && variant.references)
                    LrcLog("[LEGACY_TEXTURES] Live name=%s variant=%d refs=%u raw=%08X\n",
                        record->name.c_str(),variant.variant,variant.references,
                        static_cast<unsigned>(variant.texture));
        throw resources::ResourceError("Original file textures still have live managed material/GUI references");
    }
    if(s.active){
        //Wheel's preload lease remains in the original global cache until
        //renderer shutdown. Destroy each genuine animation exactly once.
        for(std::int32_t at=0;at<s.cache.count;++at)
            for(std::int32_t kind=0;kind<4;++kind){
                auto& entry=s.cache.entries[at];
                if(entry.animations[kind])DestroyLegacyTextureAnimation(entry.animations[kind],1);
                entry.animations[kind]=nullptr;entry.references[kind]=0;
            }
        ReleaseTable(s.cache);
        for(std::int32_t at=0;at<s.names.count;++at)
            if(s.names.entries[at])s.foundation.Bridge().ReleaseAnyMemory(s.names.entries[at]);
        ReleaseTable(s.names);
        NativeLegacyTextureFactory** factories[]={&s.factory0,&s.factory1,&s.factory2,&s.factory3};
        for(auto** factory:factories){
            if(*factory)s.foundation.Bridge().ReleaseAnyMemory(*factory);
            *factory=nullptr;
        }
        s.movies.SetTextureNameResolver(nullptr,nullptr);
        s.services.Deactivate();s.active=false;
    }
    s.shutdown=true;
    LrcLog("[LEGACY_TEXTURES] Original native name/cache/factory resources released\n");
}
GameLegacyMaterialTextureServices& GameProcessLegacyMaterialTextures::Services()noexcept{return state_->services;}
resources::ManagedTextureFactory& GameProcessLegacyMaterialTextures::ManagedFileFactory()noexcept{return *state_;}
std::size_t GameProcessLegacyMaterialTextures::LiveAnimations()const noexcept{return state_->Live();}
std::size_t GameProcessLegacyMaterialTextures::LiveManagedTextures()const noexcept{return state_->liveManagedTextures;}
}
