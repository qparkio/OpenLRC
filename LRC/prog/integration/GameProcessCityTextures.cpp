#include "GameProcessCityTextures.h"
#include "GameProcessAsyncFiles.h"
#include "GameProcessFoundation.h"
#include "GameProcessVideo.h"
#include "GameProcessTextureResources.h"
#include "recovery/dtx_async.h"
#include "recovery/foundation_file_streams.h"
#include "recovery/foundation_vfs.h"
#include "include/native_dx9_driver_dispatch.h"
#include <algorithm>
#include <cstring>
#include <limits>
#include <string>

namespace lrc::game {
namespace {
namespace dx=dagor_native::dx9;
namespace hdr=dagor_native::textures;
class IndexInput final : public foundation::ByteInput {
public:
    IndexInput(foundation::FileSystemRegistry& files,foundation::FileHandle* file)
        :files_(files),file_(file),input_(file) {}
    ~IndexInput(){files_.Close(file_);}
    void Read(void* out,std::int32_t bytes)override{input_.Read(out,bytes);}
private:
    foundation::FileSystemRegistry& files_;
    foundation::FileHandle* file_;
    foundation::FileInput input_;
};
struct BusyScope final {
    bool& busy;
    explicit BusyScope(bool& value):busy(value){
        if(busy)throw resources::ResourceError("City texture decoder is already borrowed by a range");
        busy=true;
    }
    ~BusyScope(){busy=false;}
};

//The recovered codec deliberately has no C++ unwind cleanup. This bounded
//host lease still allocates/releases through the captured genuine allocator;
//it owns only allocations made during this call and never another decoder.
class BufferLease final {
public:
    textures::DtxRuntime& runtime;
    GameProcessFoundation& foundation;
    dx::BufferAllocator original;
    resources::ResourceLoadingRuntime originalLoading;
    struct Allocation {void* pointer;std::uint32_t bytes;};
    std::vector<Allocation> allocations;
    BufferLease(textures::DtxRuntime& r,GameProcessFoundation& f)
        :runtime(r),foundation(f),original(r.hdr.temporaryAllocator),originalLoading(r.loading){
        if(!original.allocate||!original.release)
            throw resources::ResourceError("City DTX requires the genuine process temporary allocator");
        runtime.hdr.temporaryAllocator={this,&Allocate,&Size,&Reallocate,&Release};
    }
    ~BufferLease(){
        runtime.hdr.temporaryAllocator=original;runtime.loading=originalLoading;
        for(auto& entry:allocations)original.release(original.context,entry.pointer);
    }
    void Remember(void* p,std::uint32_t bytes){
        if(!p)return;
        try{allocations.push_back({p,bytes});}
        catch(...){original.release(original.context,p);throw;}
    }
    static void* Allocate(void* context,std::uint32_t bytes){
        auto& self=*static_cast<BufferLease*>(context);
        void* p=self.original.allocate(self.original.context,bytes);self.Remember(p,bytes);return p;
    }
    static void* Aligned(void* context,std::uint32_t bytes,std::uint32_t alignment){
        auto& self=*static_cast<BufferLease*>(context);
        void* p=memory::AllocateGlobalAligned(self.foundation.MemoryState(),
            self.foundation.MemoryPlatform(),bytes,alignment);
        self.Remember(p,bytes);return p;
    }
    static std::uint32_t Size(void* context,void* p){
        auto& self=*static_cast<BufferLease*>(context);
        if(!self.original.getSize)throw resources::ResourceError("Missing captured DTX allocation-size method");
        return self.original.getSize(self.original.context,p);
    }
    static void* Reallocate(void* context,void* p,std::uint32_t bytes){
        auto& self=*static_cast<BufferLease*>(context);
        if(!self.original.reallocate)throw resources::ResourceError("Missing captured DTX reallocation method");
        auto found=std::find_if(self.allocations.begin(),self.allocations.end(),
            [p](const Allocation& entry){return entry.pointer==p;});
        void* result=self.original.reallocate(self.original.context,p,bytes);
        if(result){if(found!=self.allocations.end())*found={result,bytes};else self.Remember(result,bytes);}
        return result;
    }
    static void Release(void* context,void* p){
        auto& self=*static_cast<BufferLease*>(context);
        const auto word=reinterpret_cast<std::uintptr_t>(p);
        auto found=std::find_if(self.allocations.begin(),self.allocations.end(),
            [word](const Allocation& entry){const auto base=reinterpret_cast<std::uintptr_t>(entry.pointer);
                return word>=base&&std::uint64_t(word)-base<entry.bytes;});
        if(found==self.allocations.end()){self.original.release(self.original.context,p);return;}
        const bool interior=found->pointer!=p;
        void* base=found->pointer;self.allocations.erase(found);
        self.original.release(self.original.context,base);
        if(interior)throw resources::ResourceError("Original city async read failed before DDS decoding");
    }
};
}
struct GameProcessCityTextures::State final : streaming::TexturePackHost,
    resources::ManagedTextureFactory {
    GameProcessFoundation& foundation;
    GameProcessVideo& video;
    resources::ManagedTextureManager& manager;
    GameProcessTextureResources& textureResources;
    GameProcessAsyncFiles& async;
    resources::ResourceLoadingRuntime& loading;
    std::unique_ptr<streaming::RegisteredTexturePack> pack;
    std::vector<std::int32_t> createdAliases;
    std::vector<streaming::AsyncFileHandle> handles;
    void* registeringFactory=nullptr; //identity only; never an object overlay
    std::string path;
    bool busy=false,shutdown=false;
    State(GameProcessFoundation& f,GameProcessVideo& v,resources::ManagedTextureManager& m,
        GameProcessTextureResources& t,GameProcessAsyncFiles& a,resources::ResourceLoadingRuntime& l)
        :foundation(f),video(v),manager(m),textureResources(t),async(a),loading(l){
        if(&async.Foundation()!=&foundation)
            throw resources::ResourceError("City textures must borrow the canonical Foundation async owner");
    }
    std::unique_ptr<foundation::ByteInput> OpenIndex(const char* name)override{
        auto* file=foundation.Files().Open(name,0x11);
        if(!file)return {};
        try{return std::make_unique<IndexInput>(foundation.Files(),file);}
        catch(...){foundation.Files().Close(file);throw;}
    }
    void ResolvePath(std::string& value)override{
        foundation::StringBuffer name(foundation.StringBackend());name.Assign(value.c_str());
        foundation.Files().ResolvePhysicalPath(name,foundation.StringBackend());value=name.CStr();
    }
    streaming::AsyncFileHandle OpenAsync(const char* name,bool direct)override{
        const auto file=async.Open(name,direct);
        if(file){try{handles.push_back(file);}catch(...){async.Close(file);throw;}}
        return file;
    }
    std::uint32_t SectorSize(const char* name)override{return async.Alignment(name);}
    void CloseAsync(streaming::AsyncFileHandle file)override{
        async.Close(file);auto found=std::find(handles.begin(),handles.end(),file);
        if(found!=handles.end())handles.erase(found);
    }
    void* AllocateAligned(std::uint32_t bytes,std::uint32_t alignment)override{
        return memory::AllocateGlobalAligned(foundation.MemoryState(),foundation.MemoryPlatform(),bytes,alignment);
    }
    void FreeAligned(void* p)override{
        auto& allocator=foundation.TemporaryBackend();allocator.release(allocator.context,p);
    }
    std::int32_t RegisterTexture(const char* name,void* sourceFactory)override{
        if(shutdown)throw resources::ResourceError("Cannot register city aliases after shutdown");
        if(!registeringFactory)registeringFactory=sourceFactory;
        if(!sourceFactory||registeringFactory!=sourceFactory)
            throw resources::ResourceError("City alias registration changed its genuine pack factory");
        const auto existing=manager.FindName(name);
        if(existing!=-1){
            const auto* record=manager.Record(existing);
            if(!record||record->variants[0].factory!=this||record->variants[1].factory!=this)
                throw resources::ResourceError("City texture alias already belongs to another factory: "+std::string(name));
            return existing;
        }
        const auto id=resources::RegisterManagedTextureName(manager,name,this);
        if(id<0)throw resources::ResourceError("Original city managed alias registration failed");
        try{createdAliases.push_back(id);}catch(...){manager.UnregisterTexture(id);throw;}
        return id;
    }
    const char* TextureName(std::int32_t id)override{return resources::ManagedTextureName(manager,id);}
    void RegisterName(const char*,std::int32_t)override{} //0070310C RET8
    resources::RawTexture CreateTexture(std::int32_t id,std::int32_t)override{
        if(shutdown||!pack)throw resources::ResourceError("City pack factory is unavailable");
        return pack->Factory().CreateTexture(id); //native006A6130 ignores variant
    }
    void ReleaseTexture(resources::RawTexture texture,std::int32_t,std::int32_t)override{
        ReleaseTexture(static_cast<streaming::TextureHandle>(texture));
    }
    void ReleaseTexture(streaming::TextureHandle texture)override{
        if(texture){auto* native=reinterpret_cast<dx::TextureResourceRecord*>(texture);native->methods->Release(native);}
    }
    void Synchronize(){
        auto* driver=video.Driver().current;
        if(!driver||!dx::Methods(*driver).GetDriverDevice(driver))
            throw resources::ResourceError("Original city texture decoding requires the live DX9 driver");
        static_assert(offsetof(dx::DriverMethods,CreateTextureDds)==0x4c);
        auto& runtime=textureResources.DecodingRuntime();
        runtime.hdr.driver=reinterpret_cast<hdr::HdrDriver3d*>(driver);
        runtime.defaultQuality=video.Globals().textureQualityLevel;
    }
    static void Source(void* context,const char* file,std::int32_t line){
        auto& self=*static_cast<State*>(context);
        resources::SetResourceLoadingSource(self.loading,file,line);self.async.VerifyCompletedReads();
    }
    static void Wait(void* context,std::int32_t milliseconds){
        auto& self=*static_cast<State*>(context);
        resources::WaitForResourceLoading(self.loading,milliseconds);self.async.VerifyCompletedReads();
    }
    streaming::TextureHandle DecodePackedTexture(streaming::AsyncFileHandle file,
        std::uint32_t alignment,std::uint32_t offset,std::uint32_t bytes,
        std::int32_t quality,std::uint32_t flags,std::int32_t levels,bool fatal,bool software)override{
        BusyScope lease(busy);Synchronize();
        if(!alignment||(alignment&(alignment-1))||bytes<164||
            std::uint64_t(offset)+bytes>async.Size(file))
            throw resources::ResourceError("City texture payload is outside its genuine aligned file range");
        const auto displacement=alignment==1?0:offset&(alignment-1);
        if(std::uint64_t(bytes)+2ull*alignment>std::numeric_limits<std::uint32_t>::max())
            throw resources::ResourceError("City async texture allocation exceeds the original32-bit range");
        // Waiting for the city read can yield to a frame that loads a legacy
        // texture. That loader refreshes the shared runtime's temporary
        // allocator. Keep this call's lease and loading callbacks private so
        // every release still removes the allocation from this lease.
        auto runtime=textureResources.DecodingRuntime();BufferLease memory(runtime,foundation);
        struct LoadingBorrow {
            resources::ResourceLoadingRuntime& record;
            resources::ResourceLoadingRuntime previous;
            ~LoadingBorrow(){record=previous;}
        } loadingBorrow{runtime.loading,runtime.loading};
        runtime.loading=loading;runtime.loading.callbackContext=this;
        runtime.loading.source=&Source;runtime.loading.wait=&Wait;
        //This scope is destroyed before memory. Genuine APCs cannot outlive
        //their buffers even when a source/wait/driver diagnostic throws.
        auto read=async.BeginRead(file,offset-displacement,bytes+displacement);
        textures::DtxAsyncRuntime composition{runtime,async.Requests(),async.FileApi(),&memory,&BufferLease::Aligned};
        textures::DtxLoadResult result{};
        try{
            textures::LoadDtxAsyncRange(result,composition,file,alignment,offset,bytes,
                quality,flags,levels,fatal?1:0,software?1:0);
            async.VerifyCompletedReads();
            if(!result.texture)throw resources::ResourceError("Original city DTX decoder did not create a texture");
            return reinterpret_cast<streaming::TextureHandle>(result.texture);
        }catch(...){if(result.texture)ReleaseTexture(reinterpret_cast<streaming::TextureHandle>(result.texture));throw;}
    }
    void CheckNoReferences()const{
        for(auto id:createdAliases)if(manager.ReferenceCount(id)!=0)
            throw resources::ResourceError("City pack still has live material/element texture references: "+std::to_string(id));
    }
    void RetireAliases(){
        //Explicit host owner retirement, separate from006A5BF0's ID-array clear.
        //Only aliases created by this owner are removed, after their last ref.
        for(auto id:createdAliases)if(manager.Record(id))manager.UnregisterTexture(id);
        createdAliases.clear();registeringFactory=nullptr;
    }
    void CloseConstructorHandles(){
        //A throwing TexturePack constructor has not acquired a C++ destructor.
        //The process owns its real opened handles until this host scope closes.
        while(!handles.empty())CloseAsync(handles.back());
    }
};
GameProcessCityTextures::GameProcessCityTextures(GameProcessFoundation& f,GameProcessVideo& v,
    resources::ManagedTextureManager& m,GameProcessTextureResources& t,GameProcessAsyncFiles& a,
    resources::ResourceLoadingRuntime& l):state_(std::make_unique<State>(f,v,m,t,a,l)){}
GameProcessCityTextures::~GameProcessCityTextures(){try{Shutdown();}catch(...){(void)state_.release();}}
void GameProcessCityTextures::LoadPack(const char* path){
    auto& state=*state_;
    if(state.shutdown)throw resources::ResourceError("Cannot load a city pack after shutdown");
    if(!path||!*path)throw resources::ResourceError("City DTBP filename is missing");
    if(state.pack){if(state.path==path)return;throw resources::ResourceError("City DTBP owner already holds another pack");}
    (void)state.async.Requests(); //canonical active/thread preflight, before names
    try{
        auto pack=std::make_unique<streaming::RegisteredTexturePack>(state,path);
        if(pack->Factory().Status()!=streaming::PackIndexStatus::Loaded||
            pack->Factory().Entries().empty()||!pack->Factory().File())
            throw resources::ResourceError("Original city DTBP index or actual async file is unavailable");
        state.path=path;state.pack=std::move(pack);
    }catch(...){state.CheckNoReferences();state.CloseConstructorHandles();state.RetireAliases();throw;}
}
bool GameProcessCityTextures::Loaded()const noexcept{return state_->pack!=nullptr;}
const std::vector<std::int32_t>& GameProcessCityTextures::TextureIds()const{
    if(!state_->pack)throw resources::ResourceError("City texture ID span is unavailable");
    return state_->pack->TextureIds();
}
std::int32_t GameProcessCityTextures::ResolvePackIndex(std::int32_t index)const{
    if(index==-1)return -1;const auto& ids=TextureIds();
    if(index<0||std::size_t(index)>=ids.size())throw resources::ResourceError("City sTXP index exceeds its real registered pack");
    return ids[index];
}
streaming::TexturePack& GameProcessCityTextures::Factory(){
    if(!state_->pack)throw resources::ResourceError("City texture pack factory is unavailable");
    return state_->pack->Factory();
}
resources::ManagedTextureFactory& GameProcessCityTextures::ManagedFactory()noexcept{return *state_;}
void GameProcessCityTextures::Shutdown(){
    auto& state=*state_;if(state.shutdown)return;
    if(state.busy)throw resources::ResourceError("Cannot shut down a borrowed city DTX decoder");
    state.CheckNoReferences();state.pack.reset();state.CloseConstructorHandles();state.RetireAliases();state.shutdown=true;
}
}
