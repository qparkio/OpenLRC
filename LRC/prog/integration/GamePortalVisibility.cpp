#include "GamePortalVisibility.h"
#include "GameApplicationWorld.h"
#include <stdexcept>

namespace lrc::game {
namespace {
GamePortalVisibilityServices* activeVisibility;
struct PortalInput : NativeCameraInput {
    foundation::ByteInput* source;
    foundation::FileInput* framed;
};
void __fastcall readPortalInput(NativeCameraInput* input,void*,void* target,std::int32_t bytes) {
    static_cast<PortalInput*>(input)->source->Read(target,bytes);
}
void __fastcall seekPortalInput(NativeCameraInput* input,void*,std::int32_t bytes) {
    auto& adapter=*static_cast<PortalInput*>(input);
    if(adapter.framed) adapter.framed->SeekRelative(bytes);
    else GameApplicationWorldServices::Required().engine.SeekInputRelative(*adapter.source,bytes);
}
const NativeCameraInputMethods portalInputMethods{0,
    reinterpret_cast<decltype(NativeCameraInputMethods::read)>(&readPortalInput),{0,0,0},
    reinterpret_cast<decltype(NativeCameraInputMethods::seekRelative)>(&seekPortalInput)};
}
GamePortalVisibilityServices::GamePortalVisibilityServices(NativeGamePortalVisibilityState state,
    GameProcessFoundation& process,console::ConsoleDisplayState& console,
    console::ConsoleFormatApi consoleFormatting,GamePhysicalMaterialViews& materials) noexcept
    :state(state),process(process),console(console),consoleFormatting(consoleFormatting),materials(materials){}
GamePortalVisibilityServices::~GamePortalVisibilityServices(){Deactivate();}
void GamePortalVisibilityServices::Activate() {
    if(activeVisibility&&activeVisibility!=this)throw std::logic_error("Portal visibility owner already active");
    activeVisibility=this;
}
void GamePortalVisibilityServices::Deactivate() noexcept {
    if(activeVisibility!=this)return;
    activeVisibility=nullptr;
}
GamePortalVisibilityServices& GamePortalVisibilityServices::Required() {
    if(!activeVisibility)throw std::logic_error("Portal visibility owner is not active");return *activeVisibility;
}
void GamePortalVisibilityServices::RegisterExit(void (__cdecl* callback)()) {
    exits_.push_back(callback);
    const auto registration=process.Exits();
    registration.add(registration.context,[](void* value) {
        (*static_cast<void (__cdecl**)()>(value))();
    },&exits_.back());
}
NativeGamePortalComplex* LoadGamePortalVisibility(foundation::ByteInput& input) {
    PortalInput adapter{{&portalInputMethods},&input,nullptr};return LoadNativeGamePortalVisibility(&adapter);
}
NativeGamePortalComplex* LoadGamePortalVisibility(foundation::FileInput& input) {
    PortalInput adapter{{&portalInputMethods},&input,&input};return LoadNativeGamePortalVisibility(&adapter);
}
} // namespace lrc::game
