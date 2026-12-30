#include "GameGuiPictureCatalog.h"
#include "GameActorEngine.h"
#include "game/GameTrackStorage.h"
#include "include/native_dx9_texture_dispatch.h"
#include "recovery/resource_paths.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <new>
#include <stdexcept>

namespace lrc::game {
namespace {
GameGuiPictureCatalog* activePictures;
constexpr const char* pictureSource="../..\\prog/engine/core\\PictureManager.cpp"; //00a02658
constexpr const char* missingPictureName="Gui/missing"; //00a026a8, twelve bytes

foundation::GlobalNameMap& names() { return *GameGuiPictureCatalog::Required().state.names; }
bool nameCapacity(void* p,void* block,std::uint32_t bytes) {
    auto* a=static_cast<NativeScoreAllocator*>(p);
    return a->methods->hasCapacity(a,block,bytes);
}
void nameContext(void*,const char* source,std::int32_t line) {
    GameGuiPictureCatalog::Required().foundation.Diagnostics().SetContext(source,line);
}
void nameInvalidRelease(void*,std::int32_t count,const char* name,std::int32_t id,const char* label) {
    GameGuiPictureCatalog::Required().foundation.Diagnostics().FatalWithShutdown(
        "attempt to decrement refcount %d of name='%s', id=%d in global name map %s",count,name,id,label);
}
struct LocalString {
    NativeScoreString value;
    LocalString() { track_storage::Initialize(value,true); }
    ~LocalString() noexcept(false) { track_storage::Release(value); }
    const char* Text() const noexcept { return track_storage::Text(value); }
    void Assign(const char* text) { lrc_score_host::assignString(&value,text); }
    void Append(const char* text) { lrc_score_host::appendString(&value,text); }
};
struct NameId {
    std::int32_t value=-1;
    ~NameId() noexcept(false) { if(value!=-1)names().Release(value); }
};
//Raw String Tab insertion before it contains a terminator:006fb33c and
//00795968. Preserve the captured allocator, count and growth8 branches.
void appendRaw(NativeScoreString& s,const char* source,std::int32_t added) {
    if(added<=0)return;
    const auto at=s.count;
    const auto required=at+added;
    if(s.capacity<required) {
        const auto requested=((required+7)/8)*8;
        auto* replacement=static_cast<char*>(s.allocator->methods->reallocate(s.allocator,s.characters,requested));
        const auto bytes=s.allocator->methods->blockSize(s.allocator,replacement);
        if(!replacement) {
            lrc_score_host::insertArray(reinterpret_cast<void**>(&s.characters),&s.capacity,&s.count,
                s.allocator,at,added,1,source,8);
            return;
        }
        s.capacity=bytes;s.characters=replacement;
    }
    if(source)std::memcpy(s.characters+at,source,added);
    s.count=required;
}
void normalize(LocalString& s) { //007a0528 through the existing semantic path owner
    if(s.value.count<=1)return;
    const auto normalized=foundation::paths::Normalize(s.Text());
    //007a0598 changes bytes in place before the wrapper updates String.count.
    const auto required=static_cast<std::int32_t>(normalized.size())+1;
    std::memcpy(s.value.characters,normalized.c_str(),required);
    if(s.value.capacity<required) {
        auto* memory=s.value.allocator;
        auto* replacement=static_cast<char*>(memory->methods->reallocate(memory,s.value.characters,required));
        const auto capacity=memory->methods->blockSize(memory,replacement);
        if(!replacement)return;
        s.value.characters=replacement;s.value.capacity=capacity;
    }
    s.value.count=required;
}
void appendPart(NativeScoreString& s,const char* source,std::int32_t added) { //00795968
    if(s.count==0) {
        if(s.capacity<1) {
            auto* memory=s.allocator;
            auto* data=static_cast<char*>(memory->methods->reallocate(memory,s.characters,1));
            const auto capacity=memory->methods->blockSize(memory,data);
            if(!data)return;
            s.characters=data;s.capacity=capacity;
        }
        s.count=1;*s.characters=0;
    }
    if(added<1)return;
    const auto at=lrc_score_host::insertArray(reinterpret_cast<void**>(&s.characters),&s.capacity,&s.count,
        s.allocator,s.count-1,added,1,source,8);
    if(!source&&at>=0)std::memset(s.characters+at,' ',added);
}
void normalizeSlashes(NativeScoreString& s) { //00795b0c; distinct from lowercase00795e14
    for(auto i=s.count-2;i>=0;--i)if(s.characters[i]=='\\')s.characters[i]='/';
}
void replaceAcquired(std::int32_t& destination,std::int32_t acquired) {
    const auto previous=destination;destination=acquired;
    if(previous!=-1)names().Release(previous);
}
void replaceReferenced(std::int32_t& destination,std::int32_t id) {
    const auto previous=destination;destination=id;names().AddRef(id);
    if(previous!=-1)names().Release(previous);
}
void constructPicture(NativeGuiPictureRecord& r) {
    r.textureIndex=r.packClass=r.nameClass=-1;r.references=0;
    std::memset(r.uv.data(),0,0x20);
}
void constructTexture(NativeGuiPictureTexture& r) {
    r.managedId=r.nameClass=-1;r.pixels={0,0};r.external=1;r.pictureReferences=0;
    //The three bytes after external are never written by the constructor.
}
template<class T> std::int32_t appendDefault(ScoreNativeTable<T>& table,void (*construct)(T&)) {
    auto at=table.count;
    auto required=at+1;
    if(table.capacity<required) {
        const auto requested=std::max(required,table.capacity+8);
        auto* previous=table.entries;
        const auto fits=table.allocator->methods->hasCapacity(table.allocator,previous,requested*sizeof(T));
        const auto bytes=table.allocator->methods->blockSize(table.allocator,previous);
        if(fits) {
            // The original writes the allocator's boolean here, relying on
            // this branch remaining unreachable. The host allocator can
            // report spare capacity, so retain the live allocation address.
            at=table.count;table.capacity=bytes/sizeof(T);
            table.entries=previous;
            required=table.count+1;
        } else {
            at=lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),&table.capacity,
                &table.count,table.allocator,table.count,1,sizeof(T),nullptr,8);
            required=table.count;
            if(at<0)return at;
        }
    }
    table.count=required;
    auto* record=reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(table.entries)+
        static_cast<std::uint32_t>(at)*sizeof(T));
    if(record)construct(*record);
    return at;
}
std::int32_t newPicture() {
    auto& s=GameGuiPictureCatalog::Required().state;
    std::int32_t id;
    if(s.freePictures.count>0) {
        id=s.freePictures.entries[--s.freePictures.count];
        s.pictures.entries[id].uv = {};
    } else {
        id = appendDefault(s.pictures, &constructPicture);
        if (id < 0) throw std::bad_alloc();
    }
    ++s.pictures.entries[id].references;
    return id;
}
std::int32_t findPicture(const std::int32_t* pack,const std::int32_t* picture) {
    auto& s=GameGuiPictureCatalog::Required().state;
    if(*picture==-1)return -2;
    bool havePack=false;
    (void)names().Name(*pack);(void)names().Name(*picture);
    for(std::int32_t i=0;i<s.pictures.count;++i) {
        if(s.pictures.entries[i].references>0&&
            names().Name(s.pictures.entries[i].packClass)==names().Name(*pack)) {
            if(names().Name(s.pictures.entries[i].nameClass)==names().Name(*picture))return i;
            havePack=true;
        }
    }
    return havePack?-2:-1;
}
std::int32_t findPlain(const std::int32_t* picture) {
    auto& table=GameGuiPictureCatalog::Required().state.pictures;
    if(*picture==-1)return -1;
    for(std::int32_t i=0;i<table.count;++i)
        if(table.entries[i].references>0&&names().Name(table.entries[i].nameClass)==names().Name(*picture))return i;
    return -1;
}
struct NewRect { std::int32_t id;NativeGuiPictureRecord* record; };
NewRect newRect(const std::int32_t* pack,const std::int32_t* name,std::int32_t textureIndex) {
    const auto id=newPicture();
    auto& s=GameGuiPictureCatalog::Required().state;
    auto* record=s.pictures.entries+id; //preserve the pointer across name callbacks
    record->textureIndex=textureIndex;++s.textures.entries[textureIndex].pictureReferences;
    replaceReferenced(record->packClass,*pack);replaceReferenced(record->nameClass,*name);
    ++record->references;
    return {id,record};
}
bool zeroOrUnordered(float value) {
    return value == 0 || std::isnan(value);
}

void writePictureUV(NativeGuiPictureRecord& record, const gui::GuiPicturePoint& dimensions,
    const gui::GuiPicturePoint& position, const gui::GuiPicturePoint& extent) {
    if (zeroOrUnordered(extent.x) || zeroOrUnordered(extent.y) ||
        zeroOrUnordered(dimensions.x) || zeroOrUnordered(dimensions.y)) return;
    const double left = double(position.x) / dimensions.x;
    const double top = double(position.y) / dimensions.y;
    const double right = (double(position.x) + extent.x) / dimensions.x;
    const double bottom = (double(position.y) + extent.y) / dimensions.y;
    if (!(left < 1 && top < 1 && right > 0 && bottom > 0)) return;

    const auto& state = GameGuiPictureCatalog::Required().state;
    const auto bounds = (std::minmax)(state.clampLow, state.clampHigh);
    const auto clamp = [&](double value) {
        return float((std::clamp)(value, double(bounds.first), double(bounds.second)));
    };
    const gui::GuiPicturePoint first{clamp(left), clamp(top)};
    const gui::GuiPicturePoint last{clamp(right), clamp(bottom)};
    record.uv = {{first, {first.x, last.y}, last, {last.x, first.y}}};
}

void texturePixels(dagor_native::dx9::TextureResourceRecord* texture,gui::GuiPicturePoint& out) {
    dagor_native::dx9::TextureLevelInfo level;
    const auto* methods=reinterpret_cast<const dagor_native::dx9::CompleteTexture2DMethods*>(texture->methods);
    if(!methods->GetLevelInfo(texture,&level,0))out={0,0};
    else {
        //MOVSX is intentional: native info stores two signed sixteen-bit words.
        out.x=static_cast<float>(static_cast<std::int16_t>(level.width));
        out.y=static_cast<float>(static_cast<std::int16_t>(level.height));
    }
}
void destroyTextures(void* payload) { //006fdd68: names and buffer only
    auto& s=static_cast<GameGuiPictureCatalog*>(payload)->state;
    for(std::int32_t i=0;i<s.textures.count;++i) {
        const auto id=s.textures.entries[i].nameClass;if(id!=-1)s.names->Release(id);
    }
    if(s.textures.entries)s.textures.allocator->methods->release(s.textures.allocator,s.textures.entries);
}
void destroyPictures(void* payload) { //006fde18: name then pack, buffer; no reset
    auto& s=static_cast<GameGuiPictureCatalog*>(payload)->state;
    for(std::int32_t i=0;i<s.pictures.count;++i) {
        auto* record=s.pictures.entries+i;
        if(record->nameClass!=-1)s.names->Release(record->nameClass);
        if(record->packClass!=-1)s.names->Release(record->packClass);
    }
    if(s.pictures.entries)s.pictures.allocator->methods->release(s.pictures.allocator,s.pictures.entries);
}
void destroyFreePictures(void* payload) { //006fdef0
    auto& s=static_cast<GameGuiPictureCatalog*>(payload)->state;
    if(s.freePictures.entries)s.freePictures.allocator->methods->release(s.freePictures.allocator,s.freePictures.entries);
}
void releasePlaceholder(void* payload) { //006fdf08: ID is not cleared
    auto& s=static_cast<GameGuiPictureCatalog*>(payload)->state;
    if(s.placeholderClass!=-1)s.names->Release(s.placeholderClass);
}
void destroyMissingPicture(void* payload) { //006fdf20: String destructor only
    track_storage::Release(static_cast<GameGuiPictureCatalog*>(payload)->state.missingPicture);
}
void emptyPictureExit(void*) {} //00453994
}

struct GameGuiPictureCatalog::NameMapBinding {
    GameFoundationBridge& bridge;
    foundation::ContainerAllocator records;
    foundation::GlobalNameStorage* storage;
    std::unique_ptr<foundation::GlobalNameMap> owner;
    NameMapBinding(GameFoundationBridge& f,foundation::GlobalNameStorage* data,NativeScoreAllocator* allocator)
        :bridge(f),records(BorrowGameNativeAllocator(allocator)),storage(data) {
        ::new(storage)foundation::GlobalNameStorage;
        foundation::ConstructGlobalNameStorage(*storage,"PictureGlobalNameMap",records);
        owner=std::make_unique<foundation::GlobalNameMap>(*storage,f.StringBackend(),
            foundation::GlobalNameCallbacks{allocator,&nameCapacity,&nameContext,&nameInvalidRelease});
    }
    ~NameMapBinding(){owner.reset();bridge.ReleaseAnyMemory(storage);}
};
GameGuiPictureCatalog::GameGuiPictureCatalog(GameGuiPictureCatalogState s,GameFoundationBridge& f,
    resources::ManagedTextureManager& textures,foundation::LifecycleExitRegistration exits)
    :state(s),foundation(f),managedTextures(textures),atExit(exits) {}
GameGuiPictureCatalog::~GameGuiPictureCatalog() {
    if(ownedNames_) {state.names=nullptr;ownedNames_.reset();}
    Deactivate();
}
void GameGuiPictureCatalog::Activate() {
    if(activePictures&&activePictures!=this)throw std::logic_error("GUI picture catalog already composed");
    activePictures=this;
}
void GameGuiPictureCatalog::Deactivate() noexcept {
    if (activePictures == this) activePictures = nullptr;
}
GameGuiPictureCatalog& GameGuiPictureCatalog::Required() {
    if(!activePictures)throw std::logic_error("Native GUI picture catalog must be composed");
    return *activePictures;
}
void GameGuiPictureCatalog::Initialize() {
    state.initializedWord0=0;state.initializedWord1=1;state.clampLow=0;state.clampHigh=1;
    atExit.add(atExit.context,&emptyPictureExit,this);
    state.textures.initialize(foundation.RequiredScoreAllocator());
    atExit.add(atExit.context,&destroyTextures,this);
    state.pictures.initialize(foundation.RequiredScoreAllocator());
    atExit.add(atExit.context,&destroyPictures,this);
    state.freePictures.initialize(foundation.RequiredScoreAllocator());
    atExit.add(atExit.context,&destroyFreePictures,this);
    state.defaultUV={{{0,0},{0,1},{1,1},{1,0}}};
    if(!state.names) {
        auto* memory=foundation.RequiredManager2Allocator();
        auto* storage=static_cast<foundation::GlobalNameStorage*>(memory->methods->allocate(memory,0x24));
        if(storage) {
            //The native constructor obtains manager2 again after allocation.
            ownedNames_=std::make_unique<NameMapBinding>(foundation,storage,foundation.RequiredManager2Allocator());
            state.names=ownedNames_->owner.get();
        } else state.names=nullptr;
    }
    state.placeholderClass=state.names->Acquire("");
    atExit.add(atExit.context,&releasePlaceholder,this);
    //Global String constructor captures009b6a34 directly; no lazy getter here.
    auto& text=state.missingPicture;track_storage::Initialize(text,false);
    auto* memory=text.allocator;
    auto* data=static_cast<char*>(memory->methods->reallocate(memory,nullptr,12));
    const auto capacity=memory->methods->blockSize(memory,data);
    if(data) {text.characters=data;text.capacity=capacity;text.count=12;std::memcpy(data,missingPictureName,12);}
    atExit.add(atExit.context,&destroyMissingPicture,this);
}
void InitializeGameGuiPictureCatalog(){GameGuiPictureCatalog::Required().Initialize();}
gui::GuiPictureResource GameGuiPictureCatalog::acquire(const char* name) {
    gui::GuiPictureResource result;
    result.id=AcquireGameGuiPicture(name,&result.texture,result.uv.data());
    return result; //host-interface initialized outputs; native failed outputs stay untouched
}
void GameGuiPictureCatalog::release(std::int32_t id) noexcept {ReleaseGameGuiPicture(id);}
bool GameGuiPictureCatalog::dimensions(std::int32_t id,gui::GuiPicturePoint& pixels,
    gui::GuiPicturePoint& extent) {return GetGameGuiPictureDimensions(id,&pixels,&extent)!=0;}

void __fastcall ReleaseGameGuiPicture(std::int32_t id,void*) {
    auto& s=GameGuiPictureCatalog::Required().state;
    auto* pictures=s.pictures.entries;
    if(id<0||id>=s.pictures.count||pictures[id].references<=0)return;
    if(--pictures[id].references!=0)return;
    auto* textures=s.textures.entries;
    auto* texture=textures+pictures[id].textureIndex;
    if(texture->pictureReferences>0&&--texture->pictureReferences==0) {
        auto& manager=GameGuiPictureCatalog::Required().managedTextures;
        resources::ReleaseManagedTexture(manager,texture->managedId,0);
        if(!texture->external)resources::UnregisterManagedTexture(manager,texture->managedId);
        texture->managedId=-1;texture->external=1;
    }
    replaceReferenced(pictures[id].nameClass,s.placeholderClass); //packClass is retained
    s.freePictures.append(id);
}
void __fastcall ReleaseGameGuiPictureId(std::int32_t* id,void*) {ReleaseGameGuiPicture(*id);}
std::uint8_t __fastcall GetGameGuiPictureDimensions(std::int32_t id,
    gui::GuiPicturePoint* pixels,gui::GuiPicturePoint* extent) {
    auto& s=GameGuiPictureCatalog::Required().state;
    if(id<0||id>=s.pictures.count||s.pictures.entries[id].references<=0)return 0;
    auto* record=s.pictures.entries+id;
    *extent = {record->uv[2].x - record->uv[0].x, record->uv[2].y - record->uv[0].y};
    std::memcpy(pixels,&s.textures.entries[record->textureIndex].pixels,sizeof(*pixels));
    return 1;
}
std::uint8_t __fastcall GetGameGuiPictureDimensionsByName(const char* name,
    gui::GuiPicturePoint* pixels,gui::GuiPicturePoint* extent) {
    std::int32_t texture;
    const auto id=AcquireGameGuiPicture(name,&texture,nullptr);
    if(id<0)return 0;
    const auto result=GetGameGuiPictureDimensions(id,pixels,extent);
    ReleaseGameGuiPicture(id);
    return result;
}
gui::GuiPicturePoint* __fastcall GetGameGuiPictureCachedExtent(NativeGuiPictureSlot* slot, void*) {
    auto& size = slot->cachedExtent;
    if (zeroOrUnordered(size.x) && zeroOrUnordered(size.y)) {
        gui::GuiPicturePoint pixels{}, uv{};
        if (GetGameGuiPictureDimensions(slot->id, &pixels, &uv))
            size = {pixels.x * uv.x, pixels.y * uv.y};
        else size = {};
    }
    return &size;
}
std::int32_t __fastcall WriteGameGuiPictureSlot(const char* name,NativeGuiPictureSlot* slot) {
    slot->cachedExtent = {};
    return slot->id=AcquireGameGuiPicture(name,&slot->texture,slot->uv.data());
}
void GameGuiPictureCatalog::Clear() {
    for(std::int32_t i=0;i<state.textures.count;++i) {
        resources::ReleaseManagedTexture(managedTextures,state.textures.entries[i].managedId,0);
        //Clear reloads entries after Release, unlike006fa74c's captured pointer.
        auto* record=state.textures.entries+i;
        if(!record->external)resources::UnregisterManagedTexture(managedTextures,record->managedId);
    }
    for(std::int32_t i=0;i<state.textures.count;++i) {
        const auto id=state.textures.entries[i].nameClass;if(id!=-1)state.names->Release(id);
    }
    state.textures.release();
    for(std::int32_t i=0;i<state.pictures.count;++i) {
        auto* record=state.pictures.entries+i;
        if(record->nameClass!=-1)state.names->Release(record->nameClass);
        if(record->packClass!=-1)state.names->Release(record->packClass);
    }
    state.pictures.release();state.freePictures.release();
}
void ClearGameGuiPictureCatalog(){GameGuiPictureCatalog::Required().Clear();}

void __fastcall SplitGameGuiPictureName(const char* name,std::int32_t* pack,
    std::int32_t* picture) {
    const auto* hash=std::strchr(name,'#'); //native happens before either String construction
    LocalString pictureText;
    if(hash) {
        LocalString packText;
        const auto prefix=static_cast<std::int32_t>(hash-name);
        appendRaw(packText.value,name,prefix+1);
        packText.value.characters[prefix]=0;
        if(!foundation::paths::ExtensionOffset(packText.Text()))packText.Append(".blk");
        const auto* suffix=hash+1;
        appendRaw(pictureText.value,suffix,static_cast<std::int32_t>(std::strlen(suffix))+1);
        normalize(packText);
        normalizeSlashes(packText.value);normalizeSlashes(pictureText.value);
        replaceAcquired(*pack,names().Acquire(packText.Text()));
        replaceAcquired(*picture,names().Acquire(pictureText.Text()));
    } else {
        replaceAcquired(*pack,names().Acquire(""));
        //The no-hash branch assigns with exact byte count, rather than growth8.
        pictureText.Assign(name);
        normalize(pictureText);normalizeSlashes(pictureText.value);
        replaceAcquired(*picture,names().Acquire(pictureText.Text()));
    }
}
std::int32_t __fastcall AcquireGameGuiPicture(const char* name,std::int32_t* texture,
    gui::GuiPicturePoint* uv) {
    NameId pack,picture;
    SplitGameGuiPictureName(name,&pack.value,&picture.value);
    (void)names().Name(pack.value);(void)names().Name(picture.value);
    auto& s=GameGuiPictureCatalog::Required().state;
    std::int32_t id=-1;
    if(!*names().Name(pack.value)) {
        if(*names().Name(picture.value)) {
            id=findPlain(&picture.value);
            (void)names().Name(picture.value);
            if(id==-1) {
                (void)names().Name(picture.value);
                id=newPicture();
                auto* record=s.pictures.entries+id;
                std::memcpy(record->uv.data(),s.defaultUV.data(),0x20);
                record->textureIndex=LoadGameGuiPictureTexture(&picture.value);
                ++s.textures.entries[record->textureIndex].pictureReferences;
                //The original does NOT assign picture.nameClass/packClass here.
            }
        }
    } else {
        id=findPicture(&pack.value,&picture.value);
        (void)names().Name(picture.value);
        if(id==-2)id=-1; //known pack, missing picture: do not load the pack again
        else if(id==-1) {
            id=LoadGameGuiPicturePack(&pack.value,&picture.value);
            (void)names().Name(pack.value);(void)names().Name(picture.value);
        }
    }
    if(id==-1) {
        const auto* fallback=track_storage::Text(s.missingPicture);
        if(std::strcmp(name,fallback)!=0) {
            LocalString unused; //006fae49..006faf17, empty but captures required allocator
            emptyPictureExit(nullptr); //00453994
            return AcquireGameGuiPicture(fallback,texture,uv);
        }
        return -1;
    }
    auto* record=s.pictures.entries+id;++record->references;
    *texture=s.textures.entries[record->textureIndex].managedId;
    if(uv)std::memcpy(uv,record->uv.data(),0x20);
    return id;
}

std::int32_t __fastcall LoadGameGuiPictureTexture(const std::int32_t* name,void*) {
    auto& service=GameGuiPictureCatalog::Required();auto& s=service.state;
    std::int32_t free=-1;
    for(std::int32_t i=0;i<s.textures.count;++i) {
        auto* entries=s.textures.entries; //saved before the Name calls
        if(names().Name(entries[i].nameClass)==names().Name(*name))return i;
        if(entries[i].pictureReferences==0)free=i;
    }
    if(free==-1)free=appendDefault(s.textures,&constructTexture);
    auto* record=s.textures.entries+free;
    replaceReferenced(record->nameClass,*name);
    service.foundation.Diagnostics().SetContext(pictureSource,0xcd);
    record->managedId=resources::RegisterManagedTextureName(service.managedTextures,names().Name(*name));
    service.foundation.Diagnostics().SetContext(pictureSource,0xce);
    auto* texture=reinterpret_cast<dagor_native::dx9::TextureResourceRecord*>(
        resources::AcquireManagedTexture(service.managedTextures,record->managedId,0));
    (void)names().Name(*name);
    if(!texture)record->pixels={0,0};
    else {
        texturePixels(texture,record->pixels);
        const auto* methods=reinterpret_cast<const dagor_native::dx9::CompleteTexture2DMethods*>(texture->methods);
        methods->SetAddress(texture,3);
    }
    return free; //ordinary-file load leaves external unchanged (default1)
}
std::int32_t __fastcall RegisterGameGuiPictureTexture(dagor_native::dx9::TextureResourceRecord* texture,
    const std::int32_t* name) {
    auto& service=GameGuiPictureCatalog::Required();auto& s=service.state;
    std::int32_t free=-1;
    for(std::int32_t i=0;i<s.textures.count;++i) {
        auto* entries=s.textures.entries;
        if(names().Name(entries[i].nameClass)==names().Name(*name)&&entries[i].pictureReferences!=0)return i;
        if(entries[i].pictureReferences==0)free=i;
    }
    if(free<0)free=appendDefault(s.textures,&constructTexture);
    auto* record=s.textures.entries+free;
    replaceReferenced(record->nameClass,*name);
    record->managedId=resources::RegisterManagedTexture(service.managedTextures,names().Name(*name),
        reinterpret_cast<resources::RawTexture>(texture));
    record->external=0;
    (void)resources::AcquireManagedTexture(service.managedTextures,record->managedId,0);
    texturePixels(texture,record->pixels); //supplied pointer, not Acquire's return value
    return free;
}
std::int32_t __fastcall RegisterGameGuiPicture(dagor_native::dx9::TextureResourceRecord* texture,
    const char* name) {
    {NameId discarded;discarded.value=names().Acquire(name);(void)findPlain(&discarded.value);}
    const auto id=newPicture();auto& s=GameGuiPictureCatalog::Required().state;
    auto* record=s.pictures.entries+id;
    replaceAcquired(record->packClass,names().Acquire(name));
    replaceAcquired(record->nameClass,names().Acquire(name));
    record->references=0;std::memcpy(record->uv.data(),s.defaultUV.data(),0x20);
    {
        NameId textureName;textureName.value=names().Acquire(name);
        record->textureIndex=RegisterGameGuiPictureTexture(texture,&textureName.value);
    }
    ++record->references;++s.textures.entries[record->textureIndex].pictureReferences;
    return id;
}
std::int32_t __fastcall RegisterGameGuiPictureRect(const std::int32_t* pack,const std::int32_t* name,
    const gui::GuiPicturePoint* dimensions,const gui::GuiPicturePoint* position,
    const gui::GuiPicturePoint* extent,std::int32_t textureIndex) {
    (void)names().Name(*pack);(void)names().Name(*name);
    const auto existing=findPicture(pack,name);
    if(existing>=0)return existing;
    const auto created=newRect(pack,name,textureIndex);
    writePictureUV(*created.record, *dimensions, *position, *extent);
    return created.id;
}

std::int32_t __fastcall LoadGameGuiPicturePack(const std::int32_t* pack,const std::int32_t* requested) {
    foundation::DataBlock block;
    if(!LoadActorDataBlock(block,names().Name(*pack))) {
        (void)names().Name(*pack);(void)names().Name(*requested);return -1;
    }
    const auto textureBlockName=block.FindName("tex");
    std::int32_t result=-1;
    for(std::int32_t i=0;i<block.BlockCount();++i) {
        const auto* textureBlock=block.GetBlock(i);
        //Semantic DataBlock exposes names through its shared pool. Preserve
        //the original name-ID selection and ordered child iteration.
        if(block.FindNextBlock(textureBlockName,i-1)!=textureBlock)continue;
        const auto* textureName=textureBlock->GetStr("name",nullptr);
        if(!textureName) {(void)names().Name(*pack);continue;}
        LocalString texturePath;
        if(*textureName=='/'||*textureName=='\\')texturePath.Assign(textureName+1);
        else {
            const auto* packName=names().Name(*pack);
            const auto* slash=std::strrchr(packName,'/');
            if(!slash)texturePath.Assign(names().Name(*pack)); //native uses pack name itself
            else {
                const auto* source=names().Name(*pack);
                const auto* start=names().Name(*pack);
                appendPart(texturePath.value,source,static_cast<std::int32_t>(slash+1-start));
                texturePath.Append(textureName);
            }
        }
        std::int32_t textureIndex;
        {NameId textureClass;textureClass.value=names().Acquire(texturePath.Text());
            textureIndex=LoadGameGuiPictureTexture(&textureClass.value);}
        const gui::GuiPicturePoint dimensions{textureBlock->GetReal("wd",0),textureBlock->GetReal("ht",0)};
        if(zeroOrUnordered(dimensions.x)||zeroOrUnordered(dimensions.y)) {
            (void)names().Name(*pack);continue;
        }
        const auto pictureBlockName=textureBlock->FindName("pic");
        const auto stripeBlockName=textureBlock->FindName("stripe");
        for(std::int32_t j=0;j<textureBlock->BlockCount();++j) {
            const auto* child=textureBlock->GetBlock(j);
            const bool isPicture=textureBlock->FindNextBlock(pictureBlockName,j-1)==child;
            const bool isStripe=textureBlock->FindNextBlock(stripeBlockName,j-1)==child;
            if(!isPicture&&!isStripe)continue;
            gui::GuiPicturePoint position{child->GetReal("left",0),child->GetReal("top",0)};
            const gui::GuiPicturePoint extent{child->GetReal("wd",0),child->GetReal("ht",0)};
            if(isPicture) {
                NameId picture;picture.value=names().Acquire(child->GetStr("name",nullptr));
                if(names().Name(picture.value)==names().Name(GameGuiPictureCatalog::Required().state.placeholderClass))
                    (void)names().Name(*pack);
                else {
                    const auto id=RegisterGameGuiPictureRect(pack,&picture.value,&dimensions,&position,&extent,textureIndex);
                    if(names().Name(picture.value)==names().Name(*requested))result=id;
                }
            } else {
                const auto count=child->GetInt("count",0);
                if(!count) {(void)names().Name(*pack);continue;}
                const auto* prefix=child->GetStr("prefix",nullptr);
                if(!prefix||!*prefix) {(void)names().Name(*pack);continue;}
                const auto base=child->GetInt("base",0);
                LocalString formatted;
                for(std::int32_t k=0;k<count;++k) {
                    const std::int32_t arguments[]{static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(prefix)),
                        static_cast<std::int32_t>(static_cast<std::uint32_t>(base)+static_cast<std::uint32_t>(k))};
                    lrc_score_host::formatString(&formatted.value,0x80,"%s%d",arguments);
                    NameId picture;picture.value=names().Acquire(formatted.Text());
                    (void)names().Name(*pack);(void)names().Name(picture.value);
                    auto id=findPicture(pack,&picture.value);
                    if(id<0) {
                        const auto created=newRect(pack,&picture.value,textureIndex);id=created.id;
                        writePictureUV(*created.record, dimensions, position, extent);
                    }
                    if(names().Name(picture.value)==names().Name(*requested))result=id;
                    position.x += extent.x;
                }
            }
        }
    }
    return result; //all blocks load, including those following the requested picture
}
}
