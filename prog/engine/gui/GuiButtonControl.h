#pragma once
#include "WidgetEventFallback.h"
#include "WidgetCapture.h"
#include "GuiButtonPropertyFields.h"
#include "../core/UserInputEvents.h"
#include <cstddef>

namespace lrc::gui {
// Real 0x1D4 Widget-derived record; never append tail bytes to GuiNode's
// separately allocated 0x1AC record. Semantic owners may embed this complete
// record and expose its node member through a reviewed polymorphic facade.
struct GuiButtonControlRecord {
    WidgetEventFallbackRecord node;
    void* upVisual;                       // +1AC
    void* downVisual;                     // +1B0
    void* hiliteVisual;                   // +1B4
    void* grayedVisual;                   // +1B8
    GuiButtonPropertyFields properties;   // +1BC..+1CB
    std::int32_t clickSound;              // +1CC
    std::uint32_t untouchedScriptWord;    // +1D0, only low byte is marker
};
static_assert(offsetof(GuiButtonControlRecord,upVisual)==0x1ac);
static_assert(offsetof(GuiButtonControlRecord,properties)==0x1bc);
static_assert(offsetof(GuiButtonControlRecord,properties)+offsetof(GuiButtonPropertyFields,checked)==0x1c8);
static_assert(offsetof(GuiButtonControlRecord,clickSound)==0x1cc);
static_assert(sizeof(GuiButtonControlRecord)==0x1d4);

struct GuiButtonControlClasses {
    std::int32_t& rootPc;       // 009A1DF0
    std::int32_t& hidden;       // 009A1DE4
    std::int32_t& captureLost;  // 009A1DF8
    std::int32_t& pressed;     // 00933BF8
    std::int32_t& released;    // 00933BFC
    std::int32_t& hilited;     // 009A1E10
    std::int32_t& unhilited;   // 009A1E14
};
struct GuiButtonControlContext {
    foundation::GlobalNameMap*& eventNames; // live 009A1E24
    foundation::GlobalNameMap*& soundNames; // live 00933424, distinct map
    events::EventHubRuntime& handlers;
    input::InputEventTypes& inputClasses;   // real acquired mouse action IDs
    WidgetCaptureContext& capture;
    GuiButtonControlClasses classes;
    void* services;
    // Genuine native snapshot +08 aggregate, not Button(code) guessed twice.
    std::uint32_t (*mouseButtons)(void*,input::ButtonState&);
    // Actual installed hit delegate +1C; called only for event.from != button
    // and a non-null node.hitTester. Position comes from real snapshot +14.
    bool (*hitTest)(void*,void* tester,GuiButtonControlRecord&,
                    const std::array<float,2>&,std::int32_t recursive);
    std::int32_t (*dispatch)(void*,GuiButtonControlRecord&,events::EventRecord&,
                             events::EventHandlerNodeRecord* incomingSender);
    // 005C77FC consumes one acquired sound ID, performs actual GUI sound lookup
    // and playback. A missing host sound service is an explicit failure.
    void (*playSound)(void*,std::int32_t consumedSoundId);
};

// Borrowed stable control object, not a Lua class or native vtable overlay.
// Callback records hold this semantic endpoint object; it must outlive all
// three node hub lists. Neither this adapter nor list removal owns the record.
class GuiButtonControl {
public:
    GuiButtonControl(GuiButtonControlRecord&,GuiButtonControlContext&);
    GuiButtonControl(const GuiButtonControl&)=delete;
    GuiButtonControl& operator=(const GuiButtonControl&)=delete;
    void InitializeHandlers(); // 00604F6C: append all three, repeats duplicate
    std::int32_t HandleInput(input::InputEvent&); // 006008DC
    std::int32_t HandleHidden(events::EventRecord&); // 00600C50
    std::int32_t HandleCaptureLost(events::EventRecord&); // 00600C78
    void SetPressed(std::uint32_t requested,std::uint32_t notify); // +60 00600CA4
    void SetHilited(std::uint32_t requested,std::uint32_t notify); // +3C 005DAA2C
    GuiButtonControlRecord& record() noexcept {return record_;}
private:
    GuiButtonControlRecord& record_;
    GuiButtonControlContext& context_;
    bool IsAction(const input::InputEvent&,input::InputEventName) const;
    void Emit(std::int32_t);
    void SetState(std::uint32_t,std::uint32_t,std::uint32_t,
                  std::int32_t&,std::int32_t&);
    static std::int32_t InputCallback(void*,events::EventRecord&,events::EventHubStorage&);
    static std::int32_t HiddenCallback(void*,events::EventRecord&,events::EventHubStorage&);
    static std::int32_t CaptureLostCallback(void*,events::EventRecord&,events::EventHubStorage&);
};
}
