#include "GameShopLua.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <d3d9.h>
#include "GameProcessGuiDrawing.h"
#include "gui/StdGuiGraphVisualLua.h"
#include "GameActorEngine.h"
#include "GameState.h"
#include "LrcLog.h"
#include "core/RecoveredBinaryFontVfs.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

namespace lrc::game {
namespace {
namespace dx=dagor_native::dx9;
struct Vertex {float x,y,z,rhw;std::uint32_t color;float u,v;};
struct BinaryLifetime {
    fonts::BinaryFont font{}; fonts::BinaryFontAllocators& allocators;
    explicit BinaryLifetime(fonts::BinaryFontAllocators& a):allocators(a) {fonts::ConstructBinaryFont(font,a);}
    ~BinaryLifetime() {fonts::DestroyBinaryFont(font,allocators);}
};
std::string extension(const std::string& name,const char* next) {
    auto dot=name.find_last_of('.');auto slash=name.find_last_of("/\\");
    return name.substr(0,dot!=std::string::npos&&(slash==std::string::npos||dot>slash)?dot:name.size())+next;
}
}

struct GameProcessGuiDrawing::State final : resources::ManagedTextureFactory,gui::GuiPictureDrawing {
    GameProcessGuiDrawing& owner;
    GameProcessFoundation& foundation; GameProcessVideo& video; GameProcessMovies& movies;
    foundation::RawStorage fontCatalog{},vertices{},indices{},clips{};
    foundation::ContainerAllocator *fontAllocator=nullptr,*vertexAllocator=nullptr,*indexAllocator=nullptr,
        *clipAllocator=nullptr,*pixelAllocator=nullptr,*stringAllocator=nullptr;
    std::int32_t selectedIndex=0,spacing=0,textureIndex=-1,blendMode=0;
    gui::GuiTextFont* selectedFont=nullptr;
    std::uint32_t color=0xffffffff,swapScratch=0;
    std::uint8_t textureBlend=0,active=0,boundsFlags=0,measurementFlags=0,scratchFlags=0;
    gui::GuiTextRectangle clip{},projection{},viewport{},bounds{},measurementOutput{},measurementScratch{};
    gui::GuiTextPoint scale{1,1},cursor{},reference{},pixelScale{1,1};
    gui::GuiTextVertex scratchQuad[4]{};
    gui::GuiTextFontState fonts;
    gui::GuiDrawState draw;
    gui::GuiTextDrawingState textDrawing;
    gui::GuiTextDrawingBindings textBindings;
    gui::GuiGlyphDrawingBindings glyphBindings;
    gui::GuiTextNameComparison nameComparison;
    gui::GuiTextMeasurementState measurement;
    gui::GuiTextFontNameCache fontNames;
    gui::GuiSimpleTextLuaContext text;
    gui::GuiTextSizeLuaContext textSize;
    gui::GuiRendererParameters parameters;
    gui::GuiClipStackState clipState;
    gui::GuiClipStackBindings clipBindings;
    foundation::GlobalNameMap* layoutNames=nullptr;
    gui::WidgetLayoutContext layout;
    gui::ScreenLogDrawBindings drawing;
    ScoreNativeTable<NativeGuiPictureRecord> pictures{};
    ScoreNativeTable<NativeGuiPictureTexture> pictureTextures{};
    ScoreNativeTable<std::int32_t> freePictures{};
    std::int32_t placeholderClass=-1;
    std::array<gui::GuiPicturePoint,4> defaultUV{};
    NativeScoreString missingPicture{};
    std::uint32_t pictureInit0=0,pictureInit1=0;
    foundation::GlobalNameMap* pictureNames=nullptr;
    float clampLow=0,clampHigh=1;
    struct Exit {void (*callback)(void*);void* context;};
    std::vector<Exit> pictureExits;
    GameGuiPictureCatalog pictureCatalog;
    struct TexturePixels {std::vector<std::uint32_t> pixels;};
    struct DecodedImage {
        std::int32_t width,height;
        std::vector<std::uint32_t> pixels;
    };
    std::map<dx::Texture2DRecord*,TexturePixels> retained;
    std::map<resources::ManagedTextureId,std::string> imageNames;
    std::vector<foundation::FileHandle*> fontFiles;
    fonts::BinaryFontAllocators binaryAllocators;
    fonts::BinaryFontFiles binaryFiles;
    bool initialized=false,firstDraw=true;

    State(GameProcessGuiDrawing& o,GameProcessFoundation& f,GameProcessVideo& v,GameProcessMovies& m)
        :owner(o),foundation(f),video(v),movies(m),
        fonts{fontCatalog,selectedIndex,selectedFont,spacing},draw{color,textureIndex,blendMode,textureBlend},
        textDrawing{fonts,draw,cursor,clip,reference,vertices,indices,boundsFlags,bounds},
        textBindings{this,
            [](void* p,std::uint32_t c,std::uint32_t buffered) {auto& s=*static_cast<State*>(p);
                gui::DrawGuiGlyph({s.textDrawing,s.scratchQuad,s.vertexAllocator,s.indexAllocator},s.glyphBindings,c,buffered);},
            [](void* p,gui::GuiDrawState state,gui::GuiTextRectangle&,gui::GuiTextVertex* vertices,
                std::int32_t count,std::int32_t* indices,std::int32_t triangles) {
                static_cast<State*>(p)->SubmitText(state,vertices,count,indices,triangles);}},
        glyphBindings{this,
            [](void* p,std::int32_t id,dx::TextureResourceRecord* resource) {
                auto& s=*static_cast<State*>(p);if(id!=s.textureIndex)s.FlushText();gui::SelectGuiDrawTexture(s.draw,id,resource);},
            textBindings.submit},
        nameComparison{nullptr,[](void*,const char* a,const char* b) {return _stricmp(a,b);}},
        measurement{fonts,reference,measurementFlags,measurementOutput,scratchFlags,measurementScratch},
        text{measurement,fontNames,nameComparison,textDrawing,textBindings},textSize{measurement,nameComparison},
        parameters{clip,projection,viewport,scale,active},
        clipState{clips,clipAllocator,clip,pixelScale,reference,swapScratch},
        clipBindings{this,[](void* p) {static_cast<State*>(p)->FlushText();},
            [](void* p,std::int32_t x,std::int32_t y,std::int32_t width,std::int32_t height,std::int32_t,std::int32_t) {
                auto& s=*static_cast<State*>(p);auto* d=s.Device();if(!d||width<=0||height<=0)return;
                D3DVIEWPORT9 vp{static_cast<DWORD>(std::max(0,x)),static_cast<DWORD>(std::max(0,y)),
                    static_cast<DWORD>(width),static_cast<DWORD>(height),0,1};d->SetViewport(&vp);}},
        layout{layoutNames,parameters,this,nullptr,nullptr,nullptr,nullptr,nullptr,
            [](void* p) {static_cast<State*>(p)->owner.End();},
            [](void* p,std::int32_t width,std::int32_t height) {static_cast<State*>(p)->owner.Begin(width,height);},
            [](void* p,const char* source,std::int32_t line) {static_cast<State*>(p)->foundation.Diagnostics().SetContext(source,line);},
            [](void* p,const char* a,const char* b,const char* c) {static_cast<State*>(p)->foundation.Diagnostics().FatalWithShutdown("%s %s %s",a,b,c);}},
        drawing{this,
            [](void* p)->std::uint32_t {return static_cast<State*>(p)->active;},layout.beginDrawing,layout.endDrawing,
            [](void* p,std::int32_t font,std::int32_t flags) {gui::SelectGuiTextFont(static_cast<State*>(p)->fonts,font,flags);},
            [](void* p,std::int32_t font) {gui::GuiTextPoint out;gui::GetGuiTextFontMetrics(static_cast<State*>(p)->fonts,out,font);return gui::ScreenLogPoint{out.x,out.y};},
            [](void* p,gui::ScreenLogPoint point) {static_cast<State*>(p)->cursor={point.x,point.y};},
            [](void* p,std::uint32_t color) {gui::SetGuiDrawColor(static_cast<State*>(p)->draw,color);},
            [](void* p,const char* text,std::int32_t length) {auto& s=*static_cast<State*>(p);gui::DrawGuiText(s.textDrawing,s.textBindings,text,length);},
            [](void* p,const char* name) {auto& s=*static_cast<State*>(p);return gui::FindGuiTextFont(s.fonts,s.nameComparison,name);}},
        pictureCatalog({pictures,pictureTextures,placeholderClass,freePictures,defaultUV,missingPicture,
            pictureInit0,pictureInit1,pictureNames,clampLow,clampHigh},f.Bridge(),m.Textures(),
            {this,[](void* p,void (*fn)(void*),void* q) {static_cast<State*>(p)->pictureExits.push_back({fn,q});}}),
        binaryAllocators{this,[](void* p)->foundation::ContainerAllocator& {return static_cast<State*>(p)->foundation.ScoreBackend();},
            pixelAllocator,stringAllocator,[](void* p)->foundation::ContainerAllocator& {return static_cast<State*>(p)->foundation.StringBackend();}},
        binaryFiles{this,
            [](void* p,const char* name,std::uint32_t flags) {auto& s=*static_cast<State*>(p);auto* handle=s.foundation.Files().Open(name,flags);
                if(handle)s.fontFiles.push_back(handle);return handle;},
            [](void* p,foundation::FileHandle& h) {return static_cast<State*>(p)->foundation.Files().GetSize(h);},
            [](void* p,foundation::FileHandle* h) {auto& s=*static_cast<State*>(p);s.fontFiles.erase(std::remove(s.fontFiles.begin(),s.fontFiles.end(),h),s.fontFiles.end());return s.foundation.Files().Close(h);}} {}
    IDirect3DDevice9* Device() const {auto* driver=video.Driver().current;return driver?
        reinterpret_cast<IDirect3DDevice9*>(dx::Methods(*driver).GetDriverDevice(driver)):nullptr;}
    dx::Texture2DRecord* Upload(std::int32_t width,std::int32_t height,std::vector<std::uint32_t> pixels,std::uint32_t flags) {
        auto* resource=movies.CreateTexture(width,height,flags);if(!resource)throw std::runtime_error("Cannot create original GUI texture");
        try {
            const auto& methods=*reinterpret_cast<const dx::CompleteTexture2DMethods*>(resource->methods);
            if(!methods.UploadPixels(resource,pixels.data(),width*4,0,0))throw std::runtime_error("Cannot upload original GUI texture");
            retained.emplace(resource,TexturePixels{std::move(pixels)});return resource;
        } catch(...) {resource->methods->Release(resource);throw;}
    }
    std::vector<unsigned char> ReadFile(const std::string& path) {
        auto& files=foundation.Files();auto* handle=files.Open(path.c_str(),0);if(!handle)throw std::runtime_error("Cannot open GUI image: "+path);
        try {auto size=files.GetSize(*handle);if(size<0)throw std::runtime_error("Invalid GUI image size: "+path);
            std::vector<unsigned char> bytes(static_cast<std::size_t>(size));foundation::FileInput input(handle);input.Read(bytes.data(),size);
            files.Close(handle);return bytes;
        } catch(...) {files.Close(handle);throw;}
    }
    DecodedImage DecodeImage(const char* requested) {
        std::string path=requested?requested:"";auto& files=foundation.Files();
        const auto dds=extension(path,".dds");
        if(files.Exists(dds.c_str(),0)) {
            auto bytes=ReadFile(dds);if(bytes.size()<128)throw std::runtime_error("Truncated GUI DDS: "+dds);
            std::uint32_t header[32];std::memcpy(header,bytes.data(),128);
            if(header[0]!=0x20534444||header[1]!=124||header[19]!=32||header[21]!=0||header[22]!=32||
               header[23]!=0xff0000||header[24]!=0xff00||header[25]!=0xff||header[26]!=0xff000000)
                throw std::runtime_error("GUI DDS format is not the installed ARGB32 atlas: "+dds);
            const auto width=header[4],height=header[3];
            if(!width||!height||std::uint64_t(width)*height>0x10000000||std::uint64_t(width)*height*4>bytes.size()-128)
                throw std::runtime_error("Invalid GUI DDS dimensions: "+dds);
            std::vector<std::uint32_t> pixels(static_cast<std::size_t>(width)*height);
            std::memcpy(pixels.data(),bytes.data()+128,pixels.size()*4);
            LrcLog("[GUI IMAGE] %s -> %s (%u x %u)\n",requested,dds.c_str(),width,height);
            return {static_cast<std::int32_t>(width),static_cast<std::int32_t>(height),std::move(pixels)};
        }
        if(!files.Exists(path.c_str(),0)) {
            for(const char* ext:{".tga",".jpg",".bmp"}) {auto candidate=extension(path,ext);if(files.Exists(candidate.c_str(),0)){path=candidate;break;}}
        }
        auto& images=video.Images();auto* image=dx::LoadRendererImage(images.readers,path.c_str(),*images.temporary);
        if(!image)throw std::runtime_error("Original GUI image unavailable: "+path);
        try {
            std::vector<std::uint32_t> pixels(reinterpret_cast<const std::uint32_t*>(image+1),
                reinterpret_cast<const std::uint32_t*>(image+1)+std::size_t(image->width)*image->height);
            const auto width=image->width,height=image->height;auto* memory=images.temporary;memory->release(memory->context,image);image=nullptr;
            LrcLog("[GUI IMAGE] %s -> %s (%d x %d)\n",requested,path.c_str(),width,height);
            return {width,height,std::move(pixels)};
        } catch(...) {if(image){auto* memory=images.temporary;memory->release(memory->context,image);}throw;}
    }
    void RegisterName(const char* name,resources::ManagedTextureId id) override {
        if(!name||!*name||id<0)throw std::invalid_argument("GUI image registration needs a name and valid texture ID");
        imageNames[id]=name;
    }
    resources::RawTexture CreateTexture(resources::ManagedTextureId id,std::int32_t) override {
        const auto name=imageNames.find(id);
        if(name==imageNames.end())throw std::logic_error("GUI image texture ID has not been registered");
        auto image=DecodeImage(name->second.c_str());
        return reinterpret_cast<resources::RawTexture>(Upload(image.width,image.height,std::move(image.pixels),0x481));
    }
    void ReleaseTexture(resources::RawTexture value,resources::ManagedTextureId,std::int32_t) override {
        auto* texture=reinterpret_cast<dx::Texture2DRecord*>(value);retained.erase(texture);texture->methods->Release(texture);
    }
    void FlushText() {
        if(!vertices.count)return;
        if(!selectedFont)throw std::logic_error("Buffered GUI glyphs require their live font");
        if(!(clip.right>clip.left)||!(clip.bottom>clip.top)) {vertices.count=indices.count=0;return;}
        // DrawGuiText rejects an origin beyond the right edge before flushing.
        // A glyph at that edge can switch its atlas after advancing the cursor.
        // Give the real flush a safe origin, preserving the caller's cursor.
        const auto saved=cursor;cursor={clip.left,clip.top};
        try{gui::DrawGuiText(textDrawing,textBindings,nullptr,0);}catch(...){cursor=saved;throw;}
        cursor=saved;
    }
    void DrawTriangles(const Vertex* points,std::int32_t count,const std::int32_t* indices,
        std::int32_t triangles,dx::TextureResourceRecord* texture,bool blend,
        D3DBLEND sourceBlend = D3DBLEND_SRCALPHA) {
        auto* device=Device();if(!device||count<=0||triangles<=0)return;
        IDirect3DStateBlock9* saved=nullptr;auto result=device->CreateStateBlock(D3DSBT_ALL,&saved);
        if(FAILED(result))throw std::runtime_error("Cannot save GUI render state");
        result=saved->Capture();if(FAILED(result)){saved->Release();throw std::runtime_error("Cannot capture GUI render state");}
        auto set=[&result](HRESULT next){if(FAILED(next)&&SUCCEEDED(result))result=next;};
        set(device->SetVertexShader(nullptr));set(device->SetPixelShader(nullptr));set(device->SetFVF(D3DFVF_XYZRHW|D3DFVF_DIFFUSE|D3DFVF_TEX1));
        set(device->SetRenderState(D3DRS_ZENABLE,FALSE));set(device->SetRenderState(D3DRS_ZWRITEENABLE,FALSE));
        set(device->SetRenderState(D3DRS_LIGHTING,FALSE));set(device->SetRenderState(D3DRS_FOGENABLE,FALSE));
        set(device->SetRenderState(D3DRS_CULLMODE,D3DCULL_NONE));set(device->SetRenderState(D3DRS_ALPHATESTENABLE,FALSE));
        set(device->SetRenderState(D3DRS_ALPHABLENDENABLE,blend));set(device->SetRenderState(D3DRS_SRCBLEND,sourceBlend));
        set(device->SetRenderState(D3DRS_DESTBLEND,D3DBLEND_INVSRCALPHA));set(device->SetRenderState(D3DRS_COLORWRITEENABLE,15));
        set(device->SetRenderState(D3DRS_SRGBWRITEENABLE,FALSE));
        set(device->SetTexture(0,texture?reinterpret_cast<IDirect3DTexture9*>(texture->texture):nullptr));
        set(device->SetTextureStageState(0,D3DTSS_COLOROP,texture?D3DTOP_MODULATE:D3DTOP_SELECTARG1));
        set(device->SetTextureStageState(0,D3DTSS_COLORARG1,texture?D3DTA_TEXTURE:D3DTA_DIFFUSE));
        set(device->SetTextureStageState(0,D3DTSS_COLORARG2,D3DTA_DIFFUSE));
        set(device->SetTextureStageState(0,D3DTSS_ALPHAOP,texture?D3DTOP_MODULATE:D3DTOP_SELECTARG1));
        set(device->SetTextureStageState(0,D3DTSS_ALPHAARG1,texture?D3DTA_TEXTURE:D3DTA_DIFFUSE));
        set(device->SetTextureStageState(0,D3DTSS_ALPHAARG2,D3DTA_DIFFUSE));
        set(device->SetTextureStageState(0,D3DTSS_TEXCOORDINDEX,0));set(device->SetTextureStageState(0,D3DTSS_TEXTURETRANSFORMFLAGS,D3DTTFF_DISABLE));
        set(device->SetTextureStageState(1,D3DTSS_COLOROP,D3DTOP_DISABLE));set(device->SetTextureStageState(1,D3DTSS_ALPHAOP,D3DTOP_DISABLE));
        set(device->SetSamplerState(0,D3DSAMP_ADDRESSU,D3DTADDRESS_CLAMP));set(device->SetSamplerState(0,D3DSAMP_ADDRESSV,D3DTADDRESS_CLAMP));
        set(device->SetSamplerState(0,D3DSAMP_MINFILTER,D3DTEXF_LINEAR));set(device->SetSamplerState(0,D3DSAMP_MAGFILTER,D3DTEXF_LINEAR));
        set(device->SetSamplerState(0,D3DSAMP_MIPFILTER,D3DTEXF_NONE));set(device->SetSamplerState(0,D3DSAMP_SRGBTEXTURE,FALSE));
        const RECT scissor{static_cast<LONG>(std::floor(clip.left*pixelScale.x)),static_cast<LONG>(std::floor(clip.top*pixelScale.y)),
            static_cast<LONG>(std::ceil(clip.right*pixelScale.x)),static_cast<LONG>(std::ceil(clip.bottom*pixelScale.y))};
        set(device->SetScissorRect(&scissor));set(device->SetRenderState(D3DRS_SCISSORTESTENABLE,TRUE));
        if(SUCCEEDED(result))result=device->DrawIndexedPrimitiveUP(D3DPT_TRIANGLELIST,0,count,triangles,indices,D3DFMT_INDEX32,points,sizeof(Vertex));
        const auto restored=saved->Apply();saved->Release();if(SUCCEEDED(result))result=restored;
        if(FAILED(result))throw std::runtime_error("Original GUI geometry draw failed: "+std::to_string(static_cast<unsigned>(result)));
        if(firstDraw){LrcLog("[GUI DRAW] First native geometry batch: %d vertices/%d triangles\n",count,triangles);firstDraw=false;}
    }
    void SubmitText(gui::GuiDrawState state,const gui::GuiTextVertex* source,std::int32_t count,
        const std::int32_t* indices,std::int32_t triangles) {
        auto* device=Device();if(!device)return;D3DVIEWPORT9 vp{};device->GetViewport(&vp);
        //GuiTextArithmetic::Project already includes the native -0.5 pixel.
        //Unproject its NDC verbatim; another offset shifts atlas sampling twice.
        std::vector<Vertex> points(static_cast<std::size_t>(count));
        for(std::int32_t n=0;n<count;++n){const auto& v=source[n];points[n]={vp.X+(v.x+1)*.5f*vp.Width,
            vp.Y+(1-v.y)*.5f*vp.Height,0,1,v.color,v.u,v.v};}
        auto* texture=reinterpret_cast<dx::TextureResourceRecord*>(movies.Textures().GetTexture(state.textureIndex,0));
        // The original gui_default font pass uses premultiplied atlas luminance.
        const auto sourceBlend = texture && texture->texture ? D3DBLEND_ONE : D3DBLEND_SRCALPHA;
        DrawTriangles(points.data(),count,indices,triangles,texture,state.blendMode!=0,sourceBlend);
    }
    void submit(const gui::GuiPictureQuad& quad) override {
        FlushText();const std::int32_t order[]{0,2,1,2,0,3};Vertex points[4];
        for(std::size_t n=0;n<4;++n)points[n]={quad.position[n].x*pixelScale.x-.5f,quad.position[n].y*pixelScale.y-.5f,
            0,1,quad.color,quad.uv[n].x,quad.uv[n].y};
        auto* texture=reinterpret_cast<dx::TextureResourceRecord*>(movies.Textures().GetTexture(quad.texture,0));
        DrawTriangles(points,4,order,2,texture,true);
    }
    void ReleaseFonts() {
        CloseFontFiles();
        auto* entries=reinterpret_cast<gui::GuiTextFont*>(fontCatalog.data);
        for(std::int32_t n=0;n<fontCatalog.count;++n) {
            auto& font=entries[n];auto* ids=reinterpret_cast<std::int32_t*>(font.textureIndices.data);
            for(std::int32_t t=0;t<font.textureIndices.count;++t)movies.Textures().UnregisterTexture(ids[t]);
            auto** raw=reinterpret_cast<dx::Texture2DRecord**>(font.font.textures.data);
            for(std::int32_t t=0;t<font.font.textures.count;++t)retained.erase(raw[t]);
            if(font.name.data)font.nameAllocator->release(font.nameAllocator->context,font.name.data);
            if(font.textureIndices.data)font.textureIndexAllocator->release(font.textureIndexAllocator->context,font.textureIndices.data);
            fonts::DestroyTexturedFont(font.font);
        }
        if(fontCatalog.data)fontAllocator->release(fontAllocator->context,fontCatalog.data);
        fontCatalog={};selectedFont=nullptr;selectedIndex=0;
    }
    void CloseFontFiles() {
        for(auto* handle:fontFiles)foundation.Files().Close(handle);
        fontFiles.clear();
    }
    void LoadFont(const char* base,std::int32_t width,std::int32_t height) {
        struct FilesLifetime {State& state;~FilesLifetime(){state.CloseFontFiles();}} filesLifetime{*this};
        BinaryLifetime binary(binaryAllocators);
        // Original 00705A20 uses the physical target resolution exactly,
        // followed only by the unsuffixed file. It does not choose a nearby mode.
        const std::string exact=std::string(base)+"."+std::to_string(width)+"."+std::to_string(height)+".bin";
        const std::string fallback=std::string(base)+".bin";
        std::string filename=exact;
        LrcLog("[GUI FONT] Target %d x %d, trying %s\n",width,height,exact.c_str());
        if(!fonts::LoadBinaryFont(binary.font,binaryAllocators,binaryFiles,filename.c_str())) {
            fonts::ClearBinaryFont(binary.font,binaryAllocators);filename=fallback;
            LrcLog("[GUI FONT] Exact file unavailable or invalid, trying %s\n",fallback.c_str());
            if(!fonts::LoadBinaryFont(binary.font,binaryAllocators,binaryFiles,filename.c_str()))
                throw std::runtime_error("Original GUI font missing for "+std::to_string(width)+"x"+std::to_string(height)+
                    ": "+exact+"; fallback: "+fallback);
        }
        CloseFontFiles();
        const auto index=foundation::InsertRecords(fontCatalog,*fontAllocator,fontCatalog.count,1,sizeof(gui::GuiTextFont),nullptr,8);
        if(index<0)throw std::runtime_error("Cannot allocate native GUI font catalog");
        auto& entry=reinterpret_cast<gui::GuiTextFont*>(fontCatalog.data)[index];std::memset(&entry,0,sizeof(entry));
        fonts::ConstructTexturedFont(entry.font,binaryAllocators);entry.font.metrics=binary.font.metrics;
        entry.textureIndexAllocator=fontAllocator;entry.nameAllocator=stringAllocator;entry.field44=index;
        entry.name.count=binary.font.name.count;entry.name.capacity=entry.name.count;
        if(entry.name.count) {entry.name.data=static_cast<unsigned char*>(stringAllocator->allocate(stringAllocator->context,entry.name.count));
            if(!entry.name.data)throw std::bad_alloc();std::memcpy(entry.name.data,binary.font.name.data,entry.name.count);}
        foundation::InsertRecords(entry.font.glyphs,*entry.font.glyphAllocator,0,binary.font.glyphs.count,sizeof(fonts::Glyph),binary.font.glyphs.data,8);
        auto** pairPixels=reinterpret_cast<const unsigned char**>(binary.font.pixels.data);
        auto* widths=reinterpret_cast<std::int32_t*>(binary.font.widths.data);auto* heights=reinterpret_cast<std::int32_t*>(binary.font.heights.data);
        for(std::int32_t n=0;n<binary.font.pixels.count;++n) {
            const auto w=widths[n],h=heights[n];std::vector<std::uint32_t> pixels(static_cast<std::size_t>(w)*h);
            for(std::size_t pixel=0;pixel<pixels.size();++pixel){auto l=pairPixels[n][pixel*2],a=pairPixels[n][pixel*2+1];pixels[pixel]=(std::uint32_t(a)<<24)|std::uint32_t(l)*0x010101;}
            auto* resource=Upload(w,h,std::move(pixels),0x481);
            foundation::InsertRecords(entry.font.textures,*entry.font.textureArrayAllocator,entry.font.textures.count,1,sizeof(void*),&resource,8);
            auto name=std::string("font_")+(entry.name.data?reinterpret_cast<const char*>(entry.name.data):"")+"_"+std::to_string(index)+"_"+std::to_string(n);
            auto id=movies.Textures().RegisterTexture(name.c_str(),reinterpret_cast<resources::RawTexture>(resource));
            foundation::InsertRecords(entry.textureIndices,*entry.textureIndexAllocator,entry.textureIndices.count,1,sizeof(id),&id,8);
        }
        LrcLog("[GUI FONT] Loaded %s (%d glyphs/%d textures)\n",filename.c_str(),entry.font.glyphs.count,entry.font.textures.count);
    }
};

GameProcessGuiDrawing::GameProcessGuiDrawing(GameProcessFoundation& f,GameProcessVideo& v,GameProcessMovies& m)
    :state_(std::make_unique<State>(*this,f,v,m)) {}
GameProcessGuiDrawing::~GameProcessGuiDrawing() {Shutdown();}
void GameProcessGuiDrawing::Activate() {
    auto& s=*state_;if(s.initialized)return;
    s.fontAllocator=&s.foundation.ScoreBackend();s.vertexAllocator=s.indexAllocator=s.clipAllocator=s.fontAllocator;
    s.pixelAllocator=&s.foundation.DefaultBackend();s.stringAllocator=&s.foundation.StringBackend();
    s.movies.SetTextureFactories(&s);s.pictureCatalog.Activate();s.pictureCatalog.Initialize();s.initialized=true;
}
void GameProcessGuiDrawing::Shutdown() {
    auto& s=*state_;if(!s.initialized)return;
    End();s.ReleaseFonts();ReleaseGaragePreview();s.pictureCatalog.Clear();
    for(auto i=s.pictureExits.rbegin();i!=s.pictureExits.rend();++i)i->callback(i->context);s.pictureExits.clear();
    s.pictures={};s.pictureTextures={};s.freePictures={};s.missingPicture={};
    for(auto i=s.retained.begin();i!=s.retained.end();) {auto* raw=i->first;i=s.retained.erase(i);raw->methods->Release(raw);}
    for(auto* storage:{&s.vertices,&s.indices,&s.clips}) {if(storage->data)s.fontAllocator->release(s.fontAllocator->context,storage->data);*storage={};}
    s.imageNames.clear();s.pictureCatalog.Deactivate();s.movies.SetTextureFactories(nullptr);s.initialized=false;
}
void GameProcessGuiDrawing::LoadFonts(const char* path) {
    auto& s=*state_;if(!s.initialized)Activate();if(s.fontCatalog.count)return;
    foundation::DataBlock settings;if(!LoadActorDataBlock(settings,path))throw std::runtime_error(std::string("Cannot read original GUI font settings: ")+path);
    std::uint32_t width=0,height=0;auto* driver=s.video.Driver().current;
    if(!driver)throw std::logic_error("Create the renderer before loading GUI fonts");dx::Methods(*driver).GetRenderTargetSize(driver,&width,&height);
    auto* bins=settings.GetBlockByName("fontbins");
    if(!bins)s.LoadFont("gui/system",width,height);else for(std::int32_t n=0;n<bins->ParamCount();++n)s.LoadFont(bins->GetStr(n),width,height);
    gui::SelectGuiTextFont(s.fonts,0,0);
}
gui::GuiTextFontState GameProcessGuiDrawing::Fonts() noexcept {return state_->fonts;}
gui::GuiSimpleTextLuaContext& GameProcessGuiDrawing::Text() noexcept {return state_->text;}
gui::GuiTextSizeLuaContext& GameProcessGuiDrawing::TextSize() noexcept {return state_->textSize;}
gui::GuiPictureResources& GameProcessGuiDrawing::Pictures() noexcept {return state_->pictureCatalog;}
gui::GuiPictureDrawing& GameProcessGuiDrawing::PicturesDrawing() noexcept {return *state_;}
gui::GuiRendererParameters GameProcessGuiDrawing::Parameters() noexcept {return state_->parameters;}
gui::WidgetLayoutContext& GameProcessGuiDrawing::Layout() noexcept {return state_->layout;}
gui::ScreenLogDrawBindings& GameProcessGuiDrawing::Drawing() noexcept {return state_->drawing;}
gui::GuiTextDrawingState& GameProcessGuiDrawing::TextDrawing() noexcept {return state_->textDrawing;}
gui::GuiTextDrawingBindings& GameProcessGuiDrawing::TextBindings() noexcept {return state_->textBindings;}
gui::GuiTextMeasurementState GameProcessGuiDrawing::Measurement() noexcept {return state_->measurement;}
gui::GuiClipStackState GameProcessGuiDrawing::Clips() noexcept {return state_->clipState;}
gui::GuiClipStackBindings& GameProcessGuiDrawing::ClipBindings() noexcept {return state_->clipBindings;}
gui::GuiDrawState GameProcessGuiDrawing::DrawGlobals() noexcept {return state_->draw;}
gui::GuiQuadPrimitiveState GameProcessGuiDrawing::QuadPrimitives() noexcept {
    auto& s=*state_;
    return {s.draw,s.clip,s.reference,s.boundsFlags,s.bounds,reinterpret_cast<std::array<gui::GuiTextVertex,4>&>(s.scratchQuad),s.swapScratch};
}
void GameProcessGuiDrawing::Begin(std::int32_t width,std::int32_t height) {
    auto& s=*state_;s.FlushText();auto* driver=s.video.Driver().current;if(!driver)return;
    std::uint32_t physicalWidth=0,physicalHeight=0;dx::Methods(*driver).GetRenderTargetSize(driver,&physicalWidth,&physicalHeight);
    if(!physicalWidth||!physicalHeight)return;
    if(!width)width=physicalWidth;if(!height)height=physicalHeight;
    s.viewport={0,0,static_cast<float>(physicalWidth),static_cast<float>(physicalHeight)};
    s.scale={static_cast<float>(width),static_cast<float>(height)};
    s.pixelScale={static_cast<float>(physicalWidth)/width,static_cast<float>(physicalHeight)/height};
    s.projection={s.pixelScale.x,s.pixelScale.y,0,0};s.clip={0,0,static_cast<float>(width),static_cast<float>(height)};
    s.clips.count=0;foundation::InsertRecords(s.clips,*s.clipAllocator,0,1,sizeof(s.clip),&s.clip,8);
    const D3DVIEWPORT9 viewport{0,0,physicalWidth,physicalHeight,0,1};s.Device()->SetViewport(&viewport);
    s.active=1;s.textureIndex=-1;s.textureBlend=0;if(s.fontCatalog.count)gui::SelectGuiTextFont(s.fonts,0,0);
}
void GameProcessGuiDrawing::End() {auto& s=*state_;if(s.active)s.FlushText();s.active=0;s.clips.count=0;}
void GameProcessGuiDrawing::DrawMovie(dx::Texture2DRecord* frame,const gui::WidgetGeometryRectangle& rectangle) {
    auto& s=*state_;s.FlushText();
    if(!frame||!frame->texture||rectangle.width<=0||rectangle.height<=0||
       !(s.clip.right>s.clip.left)||!(s.clip.bottom>s.clip.top))return;
    const auto left=rectangle.x*s.pixelScale.x-.5f,top=rectangle.y*s.pixelScale.y-.5f;
    const auto right=(rectangle.x+rectangle.width)*s.pixelScale.x-.5f;
    const auto bottom=(rectangle.y+rectangle.height)*s.pixelScale.y-.5f;
    const Vertex points[]{{left,top,0,1,0xffffffff,0,0},{left,bottom,0,1,0xffffffff,0,1},
        {right,bottom,0,1,0xffffffff,1,1},{right,top,0,1,0xffffffff,1,0}};
    const std::int32_t order[]{0,2,1,2,0,3};
    // Shared geometry submission applies the current GUI clip and restores
    // the DX9 state after drawing the native movie texture.
    s.DrawTriangles(points,4,order,2,static_cast<dx::TextureResourceRecord*>(frame),false);
}
void GameProcessGuiDrawing::DrawGraph(const gui::WidgetGeometryRectangle& r,
    const gui::GuiGraph& graph) {
    auto& s = *state_;
    if (!s.active || graph.samples.empty() || !(r.width >= 1 && r.height >= 1) ||
        !(graph.thickness > 0) || !(graph.color >> 24)) return;
    const int width = static_cast<int>(std::min(r.width, 16384.0f));
    std::vector<float> columns;
    graph.normalizedColumns(width, columns);
    std::vector<Vertex> vertices;
    std::vector<std::int32_t> indices;
    const auto capacity = columns.size() + graph.markers.size();
    vertices.reserve(capacity * 4);
    indices.reserve(capacity * 6);
    auto segment = [&](float x0, float y0, float x1, float y1, float thickness, std::uint32_t color) {
        const float dx = x1 - x0, dy = y1 - y0;
        const float length = std::sqrt(dx*dx + dy*dy);
        if (!(length > 0)) return;
        const auto nx = -dy * (thickness * 0.5f / length);
        const auto ny = dx * (thickness * 0.5f / length);
        const auto start = static_cast<std::int32_t>(vertices.size());
        const auto point = [&](float x, float y) {
            vertices.push_back({(r.x + std::clamp(x, 0.0f, r.width)) * s.pixelScale.x - 0.5f,
                (r.y + std::clamp(y, 0.0f, r.height)) * s.pixelScale.y - 0.5f, 0, 1, color, 0, 0});
        };
        point(x0 + nx, y0 + ny);
        point(x0 - nx, y0 - ny);
        point(x1 - nx, y1 - ny);
        point(x1 + nx, y1 + ny);
        indices.insert(indices.end(), {start, start+2, start+1, start+2, start, start+3});
    };
    const auto markerColor = (graph.color & 0x00ffffff) | (((graph.color >> 24) / 3) << 24);
    for (int marker : graph.markers) {
        if (marker < 0 || static_cast<std::size_t>(marker) >= graph.samples.size()) continue;
        const float x = 0.5f + marker * (r.width - 1) / std::max<std::size_t>(1, graph.samples.size() - 1);
        segment(x, 0, x, r.height, 1.0f, markerColor);
    }
    const auto y = [&](int i) { return 0.5f + (r.height - 1) * (1 - columns[i]); };
    if (width == 1) segment(0, y(0), r.width, y(0), graph.thickness, graph.color);
    for (int i = 1; i < width; ++i) {
        const float step = (r.width - 1) / (width - 1);
        segment(0.5f + (i - 1) * step, y(i-1), 0.5f + i * step, y(i), graph.thickness, graph.color);
    }
    if (!vertices.empty()) {
        s.FlushText();
        s.DrawTriangles(vertices.data(), static_cast<int>(vertices.size()), indices.data(),
            static_cast<int>(indices.size() / 3), nullptr, true);
    }
}
void GameProcessGuiDrawing::DrawBox(const gui::WidgetGeometryRectangle& rectangle,std::uint32_t color,
    std::uint32_t border,float thickness) {
    auto& s=*state_;s.FlushText();const std::int32_t order[]{0,2,1,2,0,3};
    const auto draw=[&](float x,float y,float w,float h,std::uint32_t shade) {if(w<=0||h<=0||(shade>>24)==0)return;
        const auto left=x*s.pixelScale.x-.5f,top=y*s.pixelScale.y-.5f,right=(x+w)*s.pixelScale.x-.5f,bottom=(y+h)*s.pixelScale.y-.5f;
        const Vertex points[]{{left,top,0,1,shade,0,0},{left,bottom,0,1,shade,0,1},{right,bottom,0,1,shade,1,1},{right,top,0,1,shade,1,0}};
        s.DrawTriangles(points,4,order,2,nullptr,(shade>>24)!=255);};
    draw(rectangle.x,rectangle.y,rectangle.width,rectangle.height,color);
    if(thickness>0){draw(rectangle.x,rectangle.y,rectangle.width,thickness,border);draw(rectangle.x,rectangle.y+rectangle.height-thickness,rectangle.width,thickness,border);
        draw(rectangle.x,rectangle.y,thickness,rectangle.height,border);draw(rectangle.x+rectangle.width-thickness,rectangle.y,thickness,rectangle.height,border);}
}
void GameProcessGuiDrawing::DrawTextureQuad(dx::Texture2DRecord* texture,float left,float top,
    float right,float bottom,float baseU,float baseV,float axisXU,float axisXV,float axisYU,float axisYV) {
    auto& s=*state_;s.FlushText();
    if(!texture||!texture->texture||left==right||top==bottom||
       !(s.clip.right>s.clip.left)||!(s.clip.bottom>s.clip.top))return;
    //00694CA0 affine UVs, including reversed axes. The existing submission
    //shares the GUI clip and captures/restores every DX9 render state.
    //00693810 writes the native draw-color cell. Lua's last glyph color belongs
    //to a different drawing frame and must not tint the saved scene image.
    const auto color=raceScene.get<std::uint32_t, 0x380>();
    left=left*s.pixelScale.x-.5f;right=right*s.pixelScale.x-.5f;
    top=top*s.pixelScale.y-.5f;bottom=bottom*s.pixelScale.y-.5f;
    const Vertex points[]{{left,top,0,1,color,baseU,baseV},
        {left,bottom,0,1,color,baseU+axisYU,baseV+axisYV},
        {right,bottom,0,1,color,baseU+axisXU+axisYU,baseV+axisXV+axisYV},
        {right,top,0,1,color,baseU+axisXU,baseV+axisXV}};
    const std::int32_t order[]{0,2,1,2,0,3};
    s.DrawTriangles(points,4,order,2,static_cast<dx::TextureResourceRecord*>(texture),(color>>24)!=255);
}
void GameProcessGuiDrawing::BeforeReset() {for(auto& item:state_->retained)dx::DropTexture2DForReset(item.first->sampler);}
void GameProcessGuiDrawing::AfterReset() {for(auto& item:state_->retained) {auto* texture=item.first;
    if(!state_->movies.RestoreTexture(*texture))throw std::runtime_error("Cannot restore GUI texture");
    const auto& methods=*reinterpret_cast<const dx::CompleteTexture2DMethods*>(texture->methods);
    if(!methods.UploadPixels(texture,item.second.pixels.data(),texture->width*4,0,0))throw std::runtime_error("Cannot restore original GUI atlas pixels");}}
GameProcessGuiDrawing::ImageReloadResult GameProcessGuiDrawing::ReloadFileImages() {
    auto& s=*state_;
    ImageReloadResult result;
    for(const auto& record:s.movies.Textures().Records()) {
        if(!record)continue;
        const auto name=s.imageNames.find(record->id);
        if(name==s.imageNames.end())continue;
        dx::Texture2DRecord* previous=nullptr;
        for(const auto& variant:record->variants) {
            if(variant.factory!=&s||!variant.texture)continue;
            auto* texture=reinterpret_cast<dx::Texture2DRecord*>(variant.texture);
            if(texture==previous)continue;
            previous=texture;
            const auto retained=s.retained.find(texture);
            if(retained==s.retained.end())continue;
            try {
                auto image=s.DecodeImage(name->second.c_str());
                if(image.width!=texture->width||image.height!=texture->height) {
                    // The managed picture records retain dimensions and UVs for this atlas.
                    ++result.resized;
                    continue;
                }
                const auto& methods=*reinterpret_cast<const dx::CompleteTexture2DMethods*>(texture->methods);
                if(methods.UploadPixels(texture,image.pixels.data(),image.width*4,0,0)) {
                    retained->second.pixels=std::move(image.pixels);
                    ++result.reloaded;
                } else {
                    ++result.failed;
                }
            } catch(const std::exception& error) {
                LrcLog("[GUI RELOAD] %s: %s\n",name->second.c_str(),error.what());
                ++result.failed;
            }
        }
    }
    return result;
}
}
