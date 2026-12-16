#include "GameGuiRenderer.h"
#include "game/GameRendererRoutines.h"
#include "GameRenderCache.h"
#include "gui/GuiTextArithmetic.h"
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
namespace shaders=dagor_native::shaders;
namespace math=gui::text_arithmetic;
GameGuiRendererServices* activeGuiRenderer;
const char* text(const NativeScoreString& value) {return value.characters&&value.count>0?value.characters:"";}
struct MaterialReference {
    NativeGameShaderMaterial* value;
    ~MaterialReference() noexcept(false) {auto* old=value;value=nullptr;if(old)ReleaseGameShaderMaterial(old);}
    void Clear() {auto* old=value;value=nullptr;if(old)ReleaseGameShaderMaterial(old);}
};
struct ElementReference {
    NativeGameShaderElement* value;
    ~ElementReference() noexcept(false) {auto* old=value;value=nullptr;if(old)ReleaseGameShaderElement(old);}
    void Clear() {auto* old=value;value=nullptr;if(old)ReleaseGameShaderElement(old);}
};
struct StringOwner {
    NativeScoreString& value;bool live=true;
    ~StringOwner() noexcept(false) {Clear();}
    void Clear() {if(!live)return;live=false;if(value.characters)value.allocator->methods->release(value.allocator,value.characters);}
};
void assign(NativeScoreString& value,const char* source) {
    const auto count=source?std::int32_t(std::strlen(source))+1:1;
    auto* destination=value.characters;
    if(count>value.capacity) {
        auto* allocator=value.allocator;
        destination=static_cast<char*>(allocator->methods->reallocate(allocator,value.characters,count));
        const auto bytes=allocator->methods->blockSize(allocator,destination); //even failed allocation
        if(!destination)return;
        value.count=count;value.capacity=bytes;value.characters=destination;
    } else value.count=count;
    if(source)std::memcpy(destination,source,count);else *destination=0;
}
template<class T> void releaseTable(ScoreNativeTable<T>& table) {
    if(table.entries)table.allocator->methods->release(table.allocator,table.entries);
    table.entries=nullptr;table.count=0;table.capacity=0; //captured allocator remains
}
void resetUsed(NativeGameGuiCacheState& cache) { //006122d4
    cache.batches.count=0;cache.usedGeometry=0;cache.usedRegions=0;
}
void clearCurrent(NativeGameGuiCacheState& cache) {
    auto* material=cache.material;cache.material=nullptr;
    if(material)ReleaseGameShaderMaterial(material);
    auto* element=cache.element;cache.element=nullptr;
    if(element)ReleaseGameShaderElement(element);
}
void deleteRegions(NativeGameGuiRegions* value,std::uint32_t flags) { //00611e64
    releaseTable(value->rectangles);
    if(flags&1u)GameGuiRendererServices::Required().foundation.ReleaseAnyMemory(value);
}
template<class T> std::int32_t appendPointer(ScoreNativeTable<T*>& table,T* value) {
    if(table.count+1>table.capacity) {
        auto* allocator=table.allocator;
        const auto bytes=std::uint32_t((table.count+8)/8)*32;
        auto* next=static_cast<T**>(allocator->methods->reallocate(allocator,table.entries,bytes));
        const auto actual=allocator->methods->blockSize(allocator,next);
        if(!next)return lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
            &table.capacity,&table.count,table.allocator,table.count,1,4,&value,8);
        table.capacity=actual/4;table.entries=next;
    }
    const auto at=table.count;table.entries[at]=value;++table.count;return at;
}
void flushBatches(NativeGameGuiCacheState& cache) {
    for(std::int32_t i=0;i<cache.batches.count;++i) {
        auto* batch=cache.batches.entries+i; //base captured before callbacks
        SetGameShaderMaterialInt(cache.material,nullptr,cache.blendId,batch->blend);
        SetGameShaderMaterialTexture(cache.material,nullptr,cache.textureId,batch->texture);
        SetGameShaderMaterialInt(cache.material,nullptr,cache.enabledId,batch->texture!=-1);
        FlushNativeShaderBuffer(batch->geometry);
    }
    resetUsed(cache);
}
bool overlaps(const gui::GuiTextRectangle& incoming,const gui::GuiTextRectangle& previous) {
    //00612360..006123aa: unordered left/right rejects the rectangle;
    //unordered top/bottom does not select the reversed-height branch.
    const auto left=math::Load(incoming.left),right=math::Load(incoming.right);
    if(math::LessOrUnordered(right,left)||math::Greater(math::Load(incoming.top),math::Load(incoming.bottom)))return false;
    return math::LessOrUnordered(left,math::Load(previous.right))&&
        math::Greater(right,math::Load(previous.left))&&
        math::LessOrUnordered(math::Load(incoming.top),math::Load(previous.bottom))&&
        math::Greater(math::Load(incoming.bottom),math::Load(previous.top));
}
template<class T> std::int32_t appendRecord(ScoreNativeTable<T>& table,const T& value) {
    if(table.count+1>table.capacity) {
        auto* allocator=table.allocator;const auto capacity=(table.count+8)/8*8;
        auto* replacement=static_cast<T*>(allocator->methods->reallocate(allocator,table.entries,capacity*sizeof(T)));
        const auto bytes=allocator->methods->blockSize(allocator,replacement); //including NULL
        if(!replacement)return lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
            &table.capacity,&table.count,table.allocator,table.count,1,sizeof(T),&value,8);
        table.capacity=bytes/sizeof(T);table.entries=replacement;
    }
    const auto at=table.count;std::memcpy(table.entries+at,&value,sizeof(T));++table.count;return at;
}
}
GameGuiRendererServices::GameGuiRendererServices(NativeGameGuiRendererState state,
    GameFoundationBridge& foundation,dagor_native::dx9::InitializingDriver*& driver,
    shaders::RenderElementCache& renderCache,shaders::ShaderNameRegistry& names) noexcept
    :state(state),foundation(foundation),driver(driver),renderCache(renderCache),names(names) {}
GameGuiRendererServices::~GameGuiRendererServices(){Deactivate();}
void GameGuiRendererServices::Activate(){
    if(activeGuiRenderer&&activeGuiRenderer!=this)throw std::logic_error("GUI renderer already composed");
    activeGuiRenderer=this;
}
void GameGuiRendererServices::Deactivate() noexcept {if(activeGuiRenderer==this)activeGuiRenderer=nullptr;}
GameGuiRendererServices& GameGuiRendererServices::Required(){
    if(!activeGuiRenderer)throw std::logic_error("GUI renderer is not composed");return *activeGuiRenderer;
}
void InitializeGameGuiRenderCache() {
    auto& owner=GameGuiRendererServices::Required();auto& cache=owner.state.cache;
    cache.usedGeometry=0;cache.usedRegions=0;clearCurrent(cache);
    cache.textureId=shaders::FindMaterialShaderName(owner.names,"tex"); //009bd62c actual literal in evidence
    cache.blendId=shaders::FindMaterialShaderName(owner.names,"transparent"); //009ee5a0
    cache.enabledId=shaders::FindMaterialShaderName(owner.names,"hasTexture"); //009ee5ac
    releaseTable(cache.channels);
    auto* allocator=cache.channels.allocator;
    auto* channels=static_cast<shaders::ShaderVertexChannel*>(allocator->methods->reallocate(allocator,nullptr,0x60));
    const auto bytes=allocator->methods->blockSize(allocator,channels);
    if(channels) {cache.channels.capacity=bytes/12;cache.channels.entries=channels;cache.channels.count+=3;}
    else lrc_score_host::insertArray(reinterpret_cast<void**>(&cache.channels.entries),
        &cache.channels.capacity,&cache.channels.count,cache.channels.allocator,cache.channels.count,3,12,nullptr,8);
    //Each word reloads the live data pointer after the allocator call.
    reinterpret_cast<std::uint32_t*>(cache.channels.entries)[0]=0x10000;
    reinterpret_cast<std::uint32_t*>(cache.channels.entries)[1]=0;
    reinterpret_cast<std::uint32_t*>(cache.channels.entries)[2]=0;
    reinterpret_cast<std::uint32_t*>(cache.channels.entries)[3]=0x40000;
    reinterpret_cast<std::uint32_t*>(cache.channels.entries)[4]=2;
    reinterpret_cast<std::uint32_t*>(cache.channels.entries)[5]=0;
    reinterpret_cast<std::uint32_t*>(cache.channels.entries)[6]=0x10000;
    reinterpret_cast<std::uint32_t*>(cache.channels.entries)[7]=3;
    reinterpret_cast<std::uint32_t*>(cache.channels.entries)[8]=0;
}
void ClearGameGuiRenderCache() {
    auto& owner=GameGuiRendererServices::Required();auto& cache=owner.state.cache;
    releaseTable(cache.channels);releaseTable(cache.batches);clearCurrent(cache);
    cache.usedGeometry=0;cache.usedRegions=0;
    for(std::int32_t i=0;i<cache.geometry.count;++i)if(cache.geometry.entries[i])DestroyNativeShaderBuffer(cache.geometry.entries[i],1);
    releaseTable(cache.geometry);
    for(std::int32_t i=0;i<cache.regions.count;++i)if(cache.regions.entries[i])deleteRegions(cache.regions.entries[i],1);
    releaseTable(cache.regions);
}
void FlushGameGuiRenderCache() {auto& cache=GameGuiRendererServices::Required().state.cache;if(cache.batches.count!=0)flushBatches(cache);}
void SelectGameGuiCacheMaterial(NativeGameShaderMaterial* requested) {
    auto& owner=GameGuiRendererServices::Required();auto& cache=owner.state.cache;
    if(cache.material==requested)return;
    if(cache.material&&cache.batches.count!=0)flushBatches(cache);
    if(requested)AddGameShaderMaterialReference(requested);
    MaterialReference temporary{requested};
    auto* previous=cache.material;cache.material=requested;
    if(requested)AddGameShaderMaterialReference(requested);
    if(previous)ReleaseGameShaderMaterial(previous);
    temporary.Clear();
    if(!MatchGameShaderMaterialChannels(cache.material,nullptr,nullptr,cache.channels.entries,cache.channels.count)) {
        owner.foundation.Diagnostics().SetContext("../..\\prog/engine/gui\\GuiRenderCache.cpp",169);
        NativeScoreString description;DescribeGameShaderMaterial(requested,nullptr,&description);
        StringOwner descriptionOwner{description};
        owner.foundation.Diagnostics().FatalWithShutdown("StdGuiRender - invalid channels for shader '%s'!",text(description));
        descriptionOwner.Clear();
    }
    auto* element=AcquireGameShaderMaterialElement(cache.material,nullptr,nullptr,nullptr,nullptr);
    if(element)AddGameShaderElementReference(element);
    ElementReference elementTemporary{element};
    auto* oldElement=cache.element;cache.element=element;
    if(element)AddGameShaderElementReference(element);
    if(oldElement)ReleaseGameShaderElement(oldElement);
    elementTemporary.Clear();
    for(std::int32_t i=0;i<cache.geometry.count;++i)SetNativeShaderBufferElement(cache.geometry.entries[i],cache.element);
}
NativeGameShaderBuffer* AcquireGameGuiGeometry() {
    auto& owner=GameGuiRendererServices::Required();auto& cache=owner.state.cache;
    if(cache.usedGeometry>=cache.geometry.count) {
        auto* allocator=owner.foundation.ScoreAllocator(); //009b6a30
        auto* value=static_cast<NativeGameShaderBuffer*>(allocator->methods->allocate(allocator,0x1c));
        if(value)ConstructNativeShaderBuffer(value,cache.channels.entries,cache.channels.count,8192,4096);
        const auto at=appendPointer(cache.geometry,value);
        SetNativeShaderBufferElement(cache.geometry.entries[at],cache.element);
    }
    const auto at=cache.usedGeometry;auto* value=cache.geometry.entries[at];cache.usedGeometry=at+1;return value;
}
NativeGameGuiRegions* AcquireGameGuiRegions() {
    auto& owner=GameGuiRendererServices::Required();auto& cache=owner.state.cache;
    if(cache.usedRegions>=cache.regions.count) {
        auto* allocator=owner.foundation.ScoreAllocator();
        auto* value=static_cast<NativeGameGuiRegions*>(allocator->methods->allocate(allocator,0x10));
        if(value) {value->rectangles.capacity=0;value->rectangles.count=0;value->rectangles.entries=nullptr;
            value->rectangles.allocator=owner.foundation.ScoreAllocator();}
        appendPointer(cache.regions,value);
    }
    const auto at=cache.usedRegions;auto* value=cache.regions.entries[at];cache.usedRegions=at+1;
    value->rectangles.count=0;return value;
}
void __fastcall SubmitGameGuiBatch(const gui::GuiBatchKey* key,const gui::GuiTextRectangle* rectangle,
    const gui::GuiTextVertex* vertices,std::int32_t vertexCount,const std::int32_t* indices,std::int32_t triangles) {
    auto& cache=GameGuiRendererServices::Required().state.cache;NativeGameGuiBatch* selected=nullptr;
    if(cache.batches.count>0) {
        const auto requested=*key;auto* batches=cache.batches.entries;
        for(std::int32_t i=cache.batches.count-1;i>=0;--i) {
            auto& batch=batches[i];const auto& regions=batch.regions->rectangles;
            const auto count=regions.count;const auto* rectangles=regions.entries;bool blocked=false;
            for(std::int32_t j=0;j<count;++j)if(overlaps(*rectangle,rectangles[j])){blocked=true;break;}
            if(blocked)break;
            //Keep replacing the selection while walking backwards. The
            //oldest matching batch before the overlap barrier is retained.
            if(batch.texture==requested.textureIndex&&batch.blend==requested.blendMode)selected=&batch;
        }
    }
    if(!selected) {
        auto* geometry=AcquireGameGuiGeometry();auto* regions=AcquireGameGuiRegions();
        //Key is reread after both pool callbacks, as00612565 does.
        const NativeGameGuiBatch batch{key->textureIndex,key->blendMode,geometry,regions};
        const auto at=appendRecord(cache.batches,batch);selected=cache.batches.entries+at;
    }
    AppendNativeShaderBufferGeometry(selected->geometry,vertices,vertexCount,indices,triangles);
    //Rectangle and selected->regions are reread after geometry submission.
    gui::GuiTextRectangle region;std::memcpy(&region,rectangle,sizeof(region));
    appendRecord(selected->regions->rectangles,region);
}
void __fastcall SelectGameGuiShader(const char* name) {
    auto& owner=GameGuiRendererServices::Required();
    if(!name) {SelectGameGuiShader(text(owner.state.defaultShaderClass));return;}
    if(std::strcmp(text(owner.state.shaderClass),name)==0)return;
    FlushGameGuiRenderCache();
    auto* allocator=owner.foundation.ScoreAllocator();
    auto* storage=static_cast<NativeGameMaterialSource*>(allocator->methods->allocate(allocator,0x8c));
    if(storage) {try {ConstructGameMaterialSource(storage);}catch(...) {owner.foundation.ReleaseAnyMemory(storage);throw;}}
    SetGameMaterialShaderClass(storage,nullptr,name); //native dereference is unchecked after OOM
    auto* material=CreateGameShaderMaterial(storage,0);
    if(material)AddGameShaderMaterialReference(material);
    MaterialReference temporary{material};
    ReleaseGameMaterialSource(storage);
    if(!material) {
        owner.foundation.Diagnostics().SetContext("../..\\prog/engine/gui\\GuiRenderer.cpp",412);
        owner.foundation.Diagnostics().FatalWithShutdown("StdGuiRender - shader '%s' not found!",name);
    }
    SelectGameGuiMaterial(material);temporary.Clear();
}
void SelectGameGuiMaterial(NativeGameShaderMaterial* material) {
    auto& owner=GameGuiRendererServices::Required();NativeScoreString description;
    DescribeGameShaderMaterial(material,nullptr,&description);StringOwner temporary{description};
    assign(owner.state.shaderClass,text(description));temporary.Clear();
    SelectGameGuiCacheMaterial(material);
    gui::SetGuiDrawColor(owner.state.draw,owner.state.draw.color); //ECX points at933a34, preserve color
}
void ClearGameGuiShader() {
    auto& state=GameGuiRendererServices::Required().state;
    ClearGameGuiRenderCache();state.parameters.active=0;assign(state.shaderClass,nullptr);
}
void InitializeGameGuiFontRenderer() {
    auto& owner=GameGuiRendererServices::Required();auto& state=owner.state;
    InitializeGameGuiRenderCache();SelectGameGuiShader(text(state.defaultShaderClass));
    state.cursor.x=0;state.cursor.y=0;
    auto& fonts=GameGuiFontServices::Required().state.fonts;
    fonts.selectedIndex=0;fonts.selected=reinterpret_cast<gui::GuiTextFont*>(fonts.catalog.data);fonts.characterSpacing=0;
    releaseTable(state.clips);
    std::uint32_t widthWord,heightWord;
    dagor_native::dx9::Methods(*owner.driver).GetRenderTargetSize(owner.driver,&widthWord,&heightWord);
    std::int32_t width,height;std::memcpy(&width,&widthWord,4);std::memcpy(&height,&heightWord,4);
    const auto x=math::Load(state.reference.x),y=math::Load(state.reference.y);
    const auto w=math::FromInteger(width),h=math::FromInteger(height);
    state.parameters.viewport.left=state.reference.x;state.parameters.viewport.top=state.reference.y;
    state.parameters.viewport.right=math::Store(w);state.parameters.viewport.bottom=math::Store(h);
    state.parameters.scale.x=math::Store(math::Subtract(w,x));state.parameters.scale.y=math::Store(math::Subtract(h,y));
    state.parameters.projection.left=state.unitUV.x;state.parameters.projection.top=state.unitUV.y;
    state.projectionReference=state.unitUV;
    state.parameters.clip.left=state.reference.x;state.parameters.clip.top=state.reference.y;
    state.parameters.clip.right=math::Store(w);state.parameters.clip.bottom=math::Store(h);
    //64f180 returns the current enable byte. Preserve the other3bytes at6c.
    *reinterpret_cast<std::uint8_t*>(&state.parameters.projection.right)=GameRenderCacheEnabled();
    state.draw.blendMode=0;state.draw.textureIndex=-1;state.parameters.active=0;
}
void __fastcall BeginGameGuiDrawing(std::int32_t width,std::int32_t height) {
    auto& owner=GameGuiRendererServices::Required();auto& state=owner.state;
    if(state.clips.count!=0) {
        owner.foundation.Diagnostics().SetContext("../..\\prog/engine/gui\\GuiRenderer.cpp",570);
        owner.foundation.Diagnostics().FatalWithShutdown("you must call StdGuiRender::end_render() before new StdGuiRender::start_render()!");
    }
    *reinterpret_cast<std::uint8_t*>(&state.parameters.projection.right)=
        SetGameRenderCacheEnabled(0);
    EngineBeginRenderCall0064d138();
    dagor_native::dx9::Methods(*owner.driver).SetFogPipeline(owner.driver,0);
    const auto viewportWidth=math::Subtract(math::Load(state.parameters.viewport.right),math::Load(state.parameters.viewport.left));
    const auto viewportHeight=math::Subtract(math::Load(state.parameters.viewport.bottom),math::Load(state.parameters.viewport.top));
    const auto selectedWidth=width!=0?math::FromInteger(width):viewportWidth;
    const auto selectedHeight=height!=0?math::FromInteger(height):viewportHeight;
    state.parameters.scale.x=math::Store(selectedWidth);state.parameters.scale.y=math::Store(selectedHeight);
    const auto zero=math::Load(0.f);
    const auto equalsZero=[](math::Extended value) {return (math::Compare(value,math::Load(0.f))&0x4000)!=0;};
    const auto projectionX=equalsZero(selectedWidth)?viewportWidth:math::Divide(viewportWidth,selectedWidth);
    const auto projectionY=equalsZero(selectedHeight)?viewportHeight:math::Divide(viewportHeight,selectedHeight);
    state.parameters.projection.left=math::Store(projectionX);state.parameters.projection.top=math::Store(projectionY);
    state.projectionReference.x=math::Store(equalsZero(projectionX)?zero:math::Divide(math::Load(1.f),projectionX));
    state.projectionReference.y=math::Store(equalsZero(projectionY)?zero:math::Divide(math::Load(1.f),projectionY));
    state.parameters.clip.left=state.reference.x;state.parameters.clip.top=state.reference.y;
    state.parameters.clip.right=math::Store(selectedWidth);state.parameters.clip.bottom=math::Store(selectedHeight);
    auto& table=state.clips;
    if(table.count+1>table.capacity) {
        auto* allocator=table.allocator;
        const auto capacity=(table.count+8)/8*8;
        auto* next=static_cast<gui::GuiTextRectangle*>(allocator->methods->reallocate(allocator,table.entries,capacity*16));
        const auto bytes=allocator->methods->blockSize(allocator,next);
        if(next) {table.capacity=bytes/16;table.entries=next;table.entries[table.count]=state.parameters.clip;++table.count;}
        else lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),&table.capacity,
            &table.count,table.allocator,table.count,1,16,&state.parameters.clip,8);
    } else {table.entries[table.count]=state.parameters.clip;++table.count;}
    auto& fonts=GameGuiFontServices::Required().state.fonts;
    fonts.selectedIndex=0;fonts.selected=reinterpret_cast<gui::GuiTextFont*>(fonts.catalog.data);
    fonts.characterSpacing=0;state.parameters.active=1;
}
void EndGameGuiDrawing() {
    auto& owner=GameGuiRendererServices::Required();auto& state=owner.state;
    state.parameters.active=0;FlushGameGuiRenderCache();EngineEndRenderCall0064d7ec();
    SetGameRenderCacheEnabled(
        *reinterpret_cast<std::uint8_t*>(&state.parameters.projection.right));
    if(state.clips.count!=1) {
        owner.foundation.Diagnostics().SetContext("../..\\prog/engine/gui\\GuiRenderer.cpp",627);
        owner.foundation.Diagnostics().FatalWithShutdown("set_viewport/restore_viewport mismatch! left %d viewports in the stack!",state.clips.count-1);
    }
    releaseTable(state.clips);
}
void __fastcall SetGameGuiTextCursor(const gui::GuiTextPoint* point) {
    gui::SetGuiTextCursor(GameGuiRendererServices::Required().state.cursor,*point);
}
void __fastcall SetGameGuiDrawColor(const std::uint32_t* color) {
    gui::SetGuiDrawColor(GameGuiRendererServices::Required().state.draw,*color);
}
}
