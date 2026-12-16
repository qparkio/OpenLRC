#include <windows.h>
#include <intrin.h>
#include <cstdio>
#include "GameGarageTextureCapture.h"
#include "gui/GameMenuController.h"
#include "gui/GameMenuGuiServices.h"
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
GameGarageTextureCaptureServices* active;
foundation::GlobalNameMap& currentNames(events::EventHubRuntime& owner) {
    return owner.currentNames ? **owner.currentNames : owner.names;
}
struct DrawEvent {
    events::EventRecord value;
    events::EventHubRuntime& owner;
    explicit DrawEvent(events::EventHubRuntime& events, std::int32_t type) : owner(events) {
        events::InitializeEvent(value, type, currentNames(owner));
    }
    ~DrawEvent() noexcept(false) {
        value.virtualTable = 0x009d6218;
        if (value.eventClass != -1) currentNames(owner).Release(value.eventClass);
    }
};
}
GameGarageTextureCaptureServices::GameGarageTextureCaptureServices(
    NativeGarageTextureCaptureState state, GameFoundationBridge& foundation,
    dagor_native::dx9::InitializingDriver*& driver, fonts::GuiFontState& font,
    fonts::GuiFontDrawState& fontDrawing, fonts::GuiFontDrawContext& fontContext,
    const gui::ScreenLogDrawBindings& renderer, foundation::EngineTimeState& time,
    foundation::EngineClock& clock)
    : state(state), foundation(foundation), driver(driver), font(font),
      fontDrawing(fontDrawing), fontContext(fontContext), renderer(renderer), time(time), clock(clock) {
    if (!renderer.beginDrawing || !renderer.endDrawing)
        throw std::invalid_argument("Native GUI begin/end drawing providers are required");
}
GameGarageTextureCaptureServices::~GameGarageTextureCaptureServices() { Deactivate(); }
void GameGarageTextureCaptureServices::Activate() {
    if (active && active != this) throw std::logic_error("Garage texture capture is already active");
    active = this;
}
void GameGarageTextureCaptureServices::Deactivate() noexcept { if (active == this) active = nullptr; }
GameGarageTextureCaptureServices& GameGarageTextureCaptureServices::Required() {
    if (!active) throw std::logic_error("Garage texture capture owner is required");
    return *active;
}
void GameGarageTextureCaptureServices::RenderModules(bool before) {
    if(before) BeforeDrawGameRenderModules(state.renderModules);
    else DrawGameRenderModulePass(state.renderModules);
}
void DrawGameMenu() {
    auto& capture = GameGarageTextureCaptureServices::Required();
    auto& menu = GameMenuServices::Required();
    if (auto* root = menu.state.controller.root) {
        const auto* metrics = root->metrics;
        capture.renderer.beginDrawing(capture.renderer.context, metrics->values[0], metrics->values[1]);
        root = menu.state.controller.root; //callback can replace the root
        DrawEvent event(menu.events, capture.state.drawEventClass);
        GameMenuGuiServices::Required().nodes.dispatch.DispatchWidget(*root, event.value);
    }
    //Unconditional in005309b8, including the branch with no menu root.
    capture.renderer.endDrawing(capture.renderer.context);
}
std::int32_t __fastcall CompareGameRenderModules(NativeGameRenderModule* const* left,
    NativeGameRenderModule* const* right) { //00696a18,ECX/EDX point to array items
    const auto* first=*left;
    if (!first) return *right ? 1 : 0;
    const auto* second=*right;
    if (!second) return -1;
    std::uint32_t firstPriority,secondPriority;
    std::memcpy(&firstPriority,first->unknown04,4);
    std::memcpy(&secondPriority,second->unknown04,4);
    return static_cast<std::int32_t>(firstPriority-secondPriority); //native SUB wraps
}
void InitializeGameRenderModules(NativeGameRenderModules& modules,NativeScoreAllocator* scoreAllocator) { //00696f4c
    modules.entries.initialize(scoreAllocator); //+00/+04/+08 zero, +0c allocator
    modules.unknown1c=0;
    modules.pipeline=nullptr;
    modules.unknown24=0x3f800000u; //1.0f bit pattern
    modules.drawMask=1;
    modules.field2c=0;
    modules.field30=0;
    modules.registration.compare=&CompareGameRenderModules;
    modules.registration.nextIdentifier=0;
    modules.removalPending=0;
    modules.timeScale=1.0f;
}
void RegisterGameRenderModule(NativeGameRenderModules& modules,NativeGameRenderModule* module) { //00696a40
    if (!module) return;
    auto& table=modules.entries;
    const auto count=table.count;
    for (std::int32_t i=0;i<count;++i)
        if (table.entries[i]==module) return;

    //007948a8 uses its optional ECX/EDX comparator to select the insertion
    //point, then the existing allocate/copy/free Tab insertion path. Equal
    //first/last entries follow its distinct prepend/append branches.
    auto insertion=table.count;
    auto compare=modules.registration.compare;
    if (table.entries && table.count>0 && compare) {
        auto low=0;
        auto high=table.count-1;
        if (compare(&module,table.entries)<=0) insertion=0;
        else if (compare(table.entries+table.count-1,&module)<=0) insertion=table.count;
        else {
            while (low<high) {
                const auto middle=(low+high)/2;
                if (middle==low) { insertion=low+1; break; }
                const auto result=compare(&module,table.entries+middle);
                if (result==0) { insertion=middle; break; }
                if (result<0) high=middle;
                else low=middle;
            }
            if (low>=high) insertion=low+1;
        }
    }
    auto allocator=BorrowGameNativeAllocator(table.allocator);
    foundation::RawStorage borrowed{table.capacity,table.count,reinterpret_cast<unsigned char*>(table.entries)};
    foundation::InsertRecords(borrowed,allocator,insertion,1,4,&module,8);
    table.capacity=borrowed.capacity;
    table.count=borrowed.count;
    table.entries=reinterpret_cast<NativeGameRenderModule**>(borrowed.data);

    const auto assigned=modules.registration.nextIdentifier;
    ++modules.registration.nextIdentifier;
    std::memcpy(module->unknown04+4,&assigned,2); //module+08,leaves the upper half-word unchanged
    for (;;) {
        auto found=false;
        for (std::int32_t i=0;i<table.count;++i) {
            const auto* current=table.entries[i];
            if (!current || current==module) continue;
            std::uint16_t identifier;
            std::memcpy(&identifier,current->unknown04+4,2);
            if (identifier==modules.registration.nextIdentifier) { found=true; break; }
        }
        if (!found) break;
        ++modules.registration.nextIdentifier;
    }
    std::uint32_t flags;
    std::memcpy(&flags,&module->flags,4);
    flags|=3u; //native writes all four bytes at+10
    std::memcpy(&module->flags,&flags,4);
}
void RemoveGameRenderModule(NativeGameRenderModules& modules, NativeGameRenderModule* module) {
    std::int32_t index = 0;
    const auto count = modules.entries.count;
    for (; index < count; ++index)
        if (modules.entries.entries[index] == module) break;
    if (index >= count) return;
    modules.entries.entries[index] = nullptr;
    modules.removalPending = 1;
}
void BeginGarageTextureCapture() {
    namespace dx9 = dagor_native::dx9;
    auto& owner = GameGarageTextureCaptureServices::Required();
    owner.state.fieldA8 = 0;
    auto* capabilities = dx9::Methods(*owner.driver).GetDriverCapabilities(owner.driver);
    dx9::SavedRenderTarget saved;
    dx9::Methods(*owner.driver).SaveRenderTarget(owner.driver, &saved);
    std::uint32_t width, height;
    dx9::Methods(*owner.driver).GetRenderTargetSize(owner.driver, &width, &height);
    const auto flags = ((capabilities->flags2 & 0x40u) ? 0x2000u : 0u) | 0x1036u;
    auto* texture = dx9::Methods(*owner.driver).CreateTextureImage(owner.driver, nullptr,
        static_cast<std::int32_t>(width), static_cast<std::int32_t>(height), flags, 1);
    const auto report = [&owner](std::int32_t line) {
        owner.foundation.Diagnostics().SetContext("../..\\LRC/prog\\DynScenePaintRes.cpp", line);
        owner.foundation.Diagnostics().FatalWithShutdown("Driver3d error:\n%s",
            dx9::Methods(*owner.driver).GetDriverDiagnostic(owner.driver));
    };
    if (!texture) report(0x211);
    const auto& methods = dx9::RecoveredTexture2DMethods();
    methods.SetAddress(texture, 3);
    dx9::TextureLevelInfo information;
    if (!methods.GetLevelInfo(texture, &information, 0)) report(0x215);
    owner.state.width = static_cast<std::int16_t>(information.width);
    owner.state.height = static_cast<std::int16_t>(information.height);
    dx9::Methods(*owner.driver).SetPrimaryTextureRenderTarget(owner.driver, texture, 0, 1);
    owner.RenderModules(true);
    owner.RenderModules(false);
    fonts::PrepareGuiFontDrawing(owner.font, owner.fontDrawing, owner.fontContext);
    DrawGameMenu();
    dx9::Methods(*owner.driver).ApplySavedRenderTarget(owner.driver, &saved);
    owner.state.texture = texture;
    owner.state.active = 1;
}
void EndGarageTextureCapture() {
    auto& owner = GameGarageTextureCaptureServices::Required();
    if (owner.state.texture) {
        dagor_native::dx9::RecoveredTexture2DMethods().Release(owner.state.texture);
        owner.state.texture = nullptr;
    }
    foundation::ResetEngineTime(owner.time, owner.clock);
    owner.state.active = 0;
}
}
