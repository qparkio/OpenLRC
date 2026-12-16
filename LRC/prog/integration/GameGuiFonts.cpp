#include "GameGuiFonts.h"
#include "GameActorEngine.h"
#include "game/GameTrackStorage.h"
#include <cstring>
#include <map>
#include <stdexcept>

namespace lrc::game {
namespace {
GameGuiFontServices* activeFonts;
const char* name(const foundation::RawStorage& value) noexcept {
    return value.data&&value.count>0?reinterpret_cast<const char*>(value.data):"";
}
foundation::ContainerAllocator* captured(NativeScoreAllocator* allocator) {
    return allocator?&GameGuiFontServices::Required().foundation.CapturedAllocator(allocator):nullptr;
}
void constructEntry(gui::GuiTextFont& entry) {
    auto& self=GameGuiFontServices::Required();
    fonts::ConstructTexturedFont(entry.font,self.textures.allocators); //007058b8
    entry.textureIndices={};
    entry.textureIndexAllocator=captured(self.foundation.ScoreAllocator()); //direct009b6a30
    entry.name={};
    entry.nameAllocator=captured(self.foundation.StringAllocator()); //direct009b6a34
    if(!entry.nameAllocator)entry.nameAllocator=captured(self.foundation.RequiredStringAllocator());
    //field44 and TexturedFont.metrics are not initialized by these constructors.
}
void appendEntry() {
    auto& self=GameGuiFontServices::Required();
    auto& table=self.state.fonts.catalog;
    auto at=table.count;
    if(table.capacity<at+1) {
        auto& allocator=*self.state.catalogAllocator;
        const auto requested=(at+1>table.capacity+8?at+1:table.capacity+8)*0x58;
        const auto fits=self.textures.allocationHasCapacity(self.textures.capacityContext,
            allocator,table.data,requested);
        const auto bytes=allocator.getSize(allocator.context,table.data); //even false
        if(fits) {
            at=table.count;
            table.capacity=bytes/0x58;
            table.data=reinterpret_cast<unsigned char*>(std::uintptr_t(1));
            ++table.count; //native publishes low-byte bool as pointer
        } else {
            at=foundation::InsertRecords(table,allocator,table.count,1,0x58,nullptr,8);
            if(at<0)return; //005d0fcc still loads its selected entry afterwards
        }
    } else ++table.count;
    auto* entry=reinterpret_cast<gui::GuiTextFont*>(table.data)+at;
    if(entry)constructEntry(*entry);
}
void appendTextureId(gui::GuiTextFont& entry,std::int32_t id) {
    auto& table=entry.textureIndices;
    auto& allocator=*entry.textureIndexAllocator;
    if(table.capacity<table.count+1) {
        const auto bytes=std::uint32_t((table.count+8)/8)*32;
        auto* next=static_cast<unsigned char*>(allocator.reallocate(allocator.context,table.data,bytes));
        const auto actual=allocator.getSize(allocator.context,next);
        if(!next) {
            foundation::InsertRecords(table,allocator,table.count,1,4,&id,8);
            return;
        }
        table.capacity=actual/4;table.data=next;
    }
    reinterpret_cast<std::int32_t*>(table.data)[table.count]=id;
    ++table.count;
}
// Engine's public00705a20 takes a real owning StringBuffer. Transfer the raw
// header through its public storage view; never reinterpret a native String as
// that C++ owner. This creates no extra allocation or string copy. Publication
// occurs on return/unwind rather than midway through Engine texture callbacks;
// reentrant observation of the output header remains an explicit boundary.
class LoadedName {
public:
    explicit LoadedName(gui::GuiTextFont& entry):entry_(entry),buffer_(*entry.nameAllocator) {
        const_cast<foundation::RawStorage&>(buffer_.Storage())=entry.name;
    }
    ~LoadedName() {
        entry_.name=buffer_.Storage();
        const_cast<foundation::RawStorage&>(buffer_.Storage())={};
    }
    foundation::StringBuffer& buffer() noexcept {return buffer_;}
private:
    gui::GuiTextFont& entry_;
    foundation::StringBuffer buffer_;
};
void loadEntry(std::int32_t index,const char* base,std::int32_t width,std::int32_t height) {
    auto& self=GameGuiFontServices::Required();
    auto* storage=self.state.fonts.catalog.data; //005d0fcc captures base before calls
    auto& entry=reinterpret_cast<gui::GuiTextFont*>(storage)[index];
    {
        LoadedName output(entry);
        fonts::LoadFontTextures(entry.font,self.textures,base,width,height,&output.buffer());
    }
    entry.field44=index;
    for(std::int32_t i=0;i<entry.font.textures.count;++i) {
        auto* strings=self.foundation.StringAllocator(); //captured without lazy getter
        NativeScoreString managedName{0,0,nullptr,strings};
        try {
            lrc_score_host::assignString(&managedName,nullptr); //native formatted ctor ensures one NUL
            if(managedName.count) {
                const std::int32_t arguments[]{static_cast<std::int32_t>(
                    reinterpret_cast<std::uintptr_t>(name(entry.name))),
                    static_cast<std::int32_t>(entry.field44),i};
                lrc_score_host::formatString(&managedName,260,"font_%s_%d_%d",arguments);
            }
            const auto texture=reinterpret_cast<dagor_native::dx9::TextureResourceRecord**>(
                entry.font.textures.data)[i];
            const auto id=resources::RegisterManagedTexture(self.managedTextures,
                track_storage::Text(managedName),reinterpret_cast<resources::RawTexture>(texture));
            appendTextureId(entry,id);
        } catch(...) {track_storage::Release(managedName);throw;}
        track_storage::Release(managedName);
    }
}
const char* moduleName(foundation::InitializationModule&) {return "GUIbase";} //009ed4f4
void initializeModule(foundation::InitializationModule& module) {
    GameGuiFontServices::Required().InitializeConfiguration(
        *static_cast<NativeGameGuiFontConfiguration*>(module.context));
}
void shutdownModule(foundation::InitializationModule&) {
    GameGuiFontServices::Required().ShutdownConfiguration();
}
}
struct GameGuiFontServices::Bindings {
    //The native ModuleRecord remains in its actual0x24 owner. Engine's module
    //registry uses this explicit callback sidecar, not its native vtable word.
    std::map<NativeGameGuiFontConfiguration*,std::unique_ptr<foundation::InitializationModule>> modules;
    foundation::InitializationModule& Get(NativeGameGuiFontConfiguration& value) {
        auto& bound=modules[&value];
        if(!bound)bound=std::make_unique<foundation::InitializationModule>(
            foundation::InitializationModule{value.module,&value,moduleName,initializeModule,shutdownModule});
        return *bound;
    }
};
GameGuiFontServices::GameGuiFontServices(GameGuiFontCatalogState value,GameFoundationBridge& foundation,
    fonts::FontTextureContext& textures,resources::ManagedTextureManager& managed,
    input::TextDriverSelection& driver,foundation::ModuleRegistry& modules)
    :state(value),foundation(foundation),textures(textures),managedTextures(managed),
     textDriver(driver),modules(modules),bindings_(std::make_unique<Bindings>()) {}
GameGuiFontServices::~GameGuiFontServices() {Deactivate();}
void GameGuiFontServices::Activate() {
    if(activeFonts&&activeFonts!=this)throw std::logic_error("Game GUI font owner already composed");
    if(!textures.allocationHasCapacity)throw std::logic_error("Game GUI font allocator capacity owner is missing");
    activeFonts=this;
}
void GameGuiFontServices::Deactivate() noexcept {if(activeFonts==this)activeFonts=nullptr;}
GameGuiFontServices& GameGuiFontServices::Required() {
    if(!activeFonts)throw std::logic_error("Game GUI font owner is not composed");return *activeFonts;
}
void GameGuiFontServices::RegisterConfiguration(const char* filename) { //0060a62c
    auto* configuration=state.configuration;
    if(!configuration) {
        auto* allocator=foundation.Manager2Allocator(); //direct009b6a2c
        configuration=static_cast<NativeGameGuiFontConfiguration*>(allocator->methods->allocate(allocator,0x24));
        if(configuration) {
            foundation::ConstructMaskedModule(configuration->module,0x21,100);
            configuration->module.virtualTable=0x009ed4d8;
            track_storage::Initialize(configuration->filename,true);
        }
    }
    state.configuration=configuration;
    if(!filename)configuration->enabled=0; //native dereference persists after failed owner allocation
    else {
        configuration->enabled=1;
        lrc_score_host::assignString(&configuration->filename,filename);
    }
    modules.Register(&bindings_->Get(*configuration));
}
void GameGuiFontServices::InitializeConfiguration(NativeGameGuiFontConfiguration& configuration) { //0060a584
    input::InstallTextDriverLookup(textDriver); //006ca274 ignores native"gui/keyb.drv"
    input::SelectTextDriver(textDriver,"Win32Drv");
    if(configuration.enabled) {
        foundation::DataBlock settings;
        LoadActorDataBlock(settings,track_storage::Text(configuration.filename)); //00682000
        LoadGameGuiFontCatalog(settings);
    }
    InitializeGameGuiFontRenderer();
}
void GameGuiFontServices::ShutdownConfiguration() { //0060a61c
    ClearGameGuiShader();
    ClearGameGuiFontCatalog();
    input::ResetTextDriverSelection(textDriver);
}
void __fastcall RegisterGameGuiFontConfiguration(const char* filename) {
    GameGuiFontServices::Required().RegisterConfiguration(filename);
}
void __fastcall RegisterGameGuiFonts(const char* filename) { //005cb2d4
    RegisterGameGuiFontConfiguration(filename);
    RegisterGameGuiRuntimeModule();
    RegisterGameGuiSimpleFontInput();
}
void DestroyGameGuiFontConfiguration(NativeGameGuiFontConfiguration* configuration,std::uint32_t flags) { //0060a4dc
    track_storage::Release(configuration->filename);
    foundation::DestroyModuleBase(configuration->module);
    if(flags&1u)GameGuiFontServices::Required().foundation.ReleaseAnyMemory(configuration);
}
void LoadGameGuiFontCatalog(const foundation::DataBlock& settings) { //005d0fcc
    auto& self=GameGuiFontServices::Required();
    auto* driver=self.textures.driver;
    auto& methods=*reinterpret_cast<const dagor_native::dx9::DriverMethods*>(driver->methods);
    std::uint32_t widthWord,heightWord;
    methods.GetRenderTargetSize(driver,&widthWord,&heightWord); //+ec, once before reading fontbins
    std::int32_t width,height;
    std::memcpy(&width,&widthWord,4);std::memcpy(&height,&heightWord,4);
    const auto nameId=settings.FindName("fontbins");
    const auto* bins=settings.FindNextBlock(nameId,-1);
    if(!bins) {
        appendEntry();
        loadEntry(0,"gui/system",width,height); //native writes first entry even if already nonempty
        return;
    }
    for(std::int32_t i=0;i<bins->ParamCount();++i) {
        const auto index=self.state.fonts.catalog.count;
        appendEntry();
        loadEntry(index,bins->GetStr(i),width,height);
    }
}
void ClearGameGuiFontManagedTextures(gui::GuiTextFont& entry) { //005ccd8c
    auto& self=GameGuiFontServices::Required();
    for(std::int32_t i=0;i<entry.textureIndices.count;++i) {
        //Native supplies source009e5ce0/line167 in ECX/EDX, but wrapper0068e124
        //never reads them; it forwards only the stack managed-texture ID.
        resources::UnregisterManagedTexture(self.managedTextures,
            reinterpret_cast<std::int32_t*>(entry.textureIndices.data)[i]);
    }
}
void ClearGameGuiFontCatalog() { //005cce2c
    auto& self=GameGuiFontServices::Required();
    auto& table=self.state.fonts.catalog;
    for(std::int32_t i=0;i<table.count;++i)
        ClearGameGuiFontManagedTextures(reinterpret_cast<gui::GuiTextFont*>(table.data)[i]);
    for(std::int32_t i=0;i<table.count;++i) {
        auto& entry=reinterpret_cast<gui::GuiTextFont*>(table.data)[i];
        if(entry.name.data)entry.nameAllocator->release(entry.nameAllocator->context,entry.name.data);
        if(entry.textureIndices.data)entry.textureIndexAllocator->release(
            entry.textureIndexAllocator->context,entry.textureIndices.data);
        fonts::DestroyTexturedFont(entry.font);
    }
    if(table.data)self.state.catalogAllocator->release(self.state.catalogAllocator->context,table.data);
    table={}; //selected pointer/index and entry headers are not reset by native body
}
}
