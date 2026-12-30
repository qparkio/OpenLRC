#include "GuiFontDrawing.h"
namespace lrc::fonts {
namespace {
const dagor_native::dx9::DriverMethods& Driver(GuiFontDrawContext& c){
    return *reinterpret_cast<const dagor_native::dx9::DriverMethods*>(c.driver->methods);
}
}
void PrepareGuiFontDrawing(GuiFontState& s,GuiFontDrawState& draw,GuiFontDrawContext& c){
    if(!c.driver||!s.vertexBuffer)return;
    std::uint32_t width=640,height=480;
    Driver(c).GetRenderTargetSize(c.driver,&width,&height);
    SetGuiFontScale(s,std::int32_t(width),std::int32_t(height));UpdateFontPixelClip(s);
    draw.texture=nullptr;
    Driver(c).BindTexture(c.driver,0,nullptr);
    draw.blendingDisabled=0;
    Driver(c).SetAlphaBlend(c.driver,2,6);
    Driver(c).EnableAlphaTest(c.driver,0);
    Driver(c).SetTextureCoordinateIndex(c.driver,0,0);
    Driver(c).SetTextureColorOperation(c.driver,0,4);
    Driver(c).SetTextureColorArgument1(c.driver,0,2);
    Driver(c).SetTextureColorArgument2(c.driver,0,0);
    Driver(c).SetTextureAlphaOperation(c.driver,0,4);
    Driver(c).SetTextureAlphaArgument1(c.driver,0,2);
    Driver(c).SetTextureAlphaArgument2(c.driver,0,0);
    Driver(c).SetTextureColorOperation(c.driver,1,1);
    Driver(c).SetTextureCoordinateIndex(c.driver,0,0);
    Driver(c).SetTextureTransformFlags(c.driver,0,0);
    Driver(c).SetCullMode(c.driver,1);
    Driver(c).EnableDepth(c.driver,0);
    Driver(c).SetFogPipeline(c.driver,0);
    Driver(c).SetFixedVertexFormat(c.driver,0x144);
    Driver(c).SetVertexSource(c.driver,0,s.vertexBuffer,28);
}
void SetGuiFontColor(GuiFontDrawState& s,GuiFontDrawContext& c,std::uint32_t color){
    if(s.color==color)return;
    if(s.blendingDisabled&&(color&0xff000000)!=0xff000000){
        Driver(c).EnableAlphaBlend(c.driver,1);s.blendingDisabled=0;
    }
    s.color=color;
    if(c.swapColorBytes)color=(color&0xff00ff00)|((color&0xff)<<16)|((color>>16)&0xff);
    s.vertexColor=color;
}
void BindGuiFontTexture(GuiFontDrawState& s,GuiFontDrawContext& c,
        dagor_native::dx9::TextureResourceRecord* texture){
    if(s.texture==texture)return;
    std::uint8_t disable=0;
    if((s.color&0xff000000)==0xff000000){
        if(!texture)disable=1;
        else{
            dagor_native::dx9::TextureLevelInfo info;
            auto* methods=static_cast<const dagor_native::dx9::CompleteTexture2DMethods*>(texture->methods);
            if(methods->GetLevelInfo(texture,&info,0)&&!(info.flags&0xc0))disable=1;
        }
    }
    if(s.blendingDisabled!=disable){
        s.blendingDisabled=disable;Driver(c).EnableAlphaBlend(c.driver,disable==0);
    }
    s.texture=texture;Driver(c).BindTexture(c.driver,0,texture);
}
}
