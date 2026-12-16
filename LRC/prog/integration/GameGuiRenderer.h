#pragma once
#include "GameNativeShaderBuffer.h"
#include "GameGuiFonts.h"
#include "gui/GuiRendererParameters.h"
#include "gui/GuiBatchSubmission.h"
#include "Shaders/RenderElementCache.h"

namespace lrc::game {
struct NativeGameGuiRegions {ScoreNativeTable<gui::GuiTextRectangle> rectangles;};
struct NativeGameGuiBatch {
    std::int32_t texture,blend;
    NativeGameShaderBuffer* geometry;
    NativeGameGuiRegions* regions;
};
struct NativeGameGuiCacheState {
    ScoreNativeTable<dagor_native::shaders::ShaderVertexChannel>& channels; //934480..8c
    ScoreNativeTable<NativeGameGuiBatch>& batches; //934490..9c
    NativeGameShaderMaterial*& material; //9344a0
    NativeGameShaderElement*& element; //9344a4
    std::int32_t& usedGeometry; //9344a8
    std::int32_t& usedRegions; //9344ac
    ScoreNativeTable<NativeGameShaderBuffer*>& geometry; //9344b0..bc
    ScoreNativeTable<NativeGameGuiRegions*>& regions; //9344c0..cc
    std::int32_t& blendId; //92b550
    std::int32_t& textureId; //92b554
    std::int32_t& enabledId; //92b558
};
struct NativeGameGuiRendererState {
    NativeGameGuiCacheState cache;
    gui::GuiRendererParameters parameters; //saved enable byte933a6c inside projection
    gui::GuiDrawState draw;
    ScoreNativeTable<gui::GuiTextRectangle>& clips; //933a44..50
    gui::GuiTextPoint& reference; //933af0/f4
    gui::GuiTextPoint& unitUV; //933af8/fc
    gui::GuiTextPoint& projectionReference; //933a88/8c
    gui::GuiTextPoint& cursor; //933ab8/bc
    NativeScoreString& shaderClass; //933a14..20
    NativeScoreString& defaultShaderClass; //933a24..30
};
class GameGuiRendererServices {
public:
    GameGuiRendererServices(NativeGameGuiRendererState,GameFoundationBridge&,
        dagor_native::dx9::InitializingDriver*&,
        dagor_native::shaders::RenderElementCache&,
        dagor_native::shaders::ShaderNameRegistry&) noexcept;
    ~GameGuiRendererServices();
    void Activate();
    void Deactivate() noexcept;
    static GameGuiRendererServices& Required();
    NativeGameGuiRendererState state;
    GameFoundationBridge& foundation;
    dagor_native::dx9::InitializingDriver*& driver; //009b560c
    dagor_native::shaders::RenderElementCache& renderCache; //same owner as common renderer
    dagor_native::shaders::ShaderNameRegistry& names; //00934548, Find, not intern
};
void InitializeGameGuiFontRenderer(); //005d0e8c
void ClearGameGuiShader(); //005ccf70
void InitializeGameGuiRenderCache(); //00612ba0
void ClearGameGuiRenderCache(); //00611e90
void FlushGameGuiRenderCache(); //00612978
void SelectGameGuiCacheMaterial(NativeGameShaderMaterial*); //00612078
void __fastcall SelectGameGuiShader(const char*); //005cd048
void SelectGameGuiMaterial(NativeGameShaderMaterial*); //005cd204
void __fastcall BeginGameGuiDrawing(std::int32_t width,std::int32_t height); //005cdb28
void EndGameGuiDrawing(); //005cddc4
void __fastcall SetGameGuiTextCursor(const gui::GuiTextPoint*); //005cf650
void __fastcall SetGameGuiDrawColor(const std::uint32_t*); //005cefc0
NativeGameShaderBuffer* AcquireGameGuiGeometry(); //006126cc
NativeGameGuiRegions* AcquireGameGuiRegions(); //00612824
void __fastcall SubmitGameGuiBatch(const gui::GuiBatchKey* key,
    const gui::GuiTextRectangle* rectangle,const gui::GuiTextVertex*,
    std::int32_t vertices,const std::int32_t* indices,std::int32_t triangles); //006122e8,RET10
}
static_assert(sizeof(lrc::game::NativeGameGuiBatch)==0x10);
static_assert(sizeof(lrc::game::NativeGameGuiRegions)==0x10);
