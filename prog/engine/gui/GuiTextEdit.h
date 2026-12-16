#pragma once
#include "GuiTextEditControl.h"
#include "GuiTextEditProperties.h"
#include "WidgetConstruction.h"
#include "WidgetDestruction.h"
#include <memory>

namespace lrc::gui {
struct GuiTextEditClasses {
    std::int32_t &timeStep,&processKeyboard,&processMouse,&hidden,&shown;
    std::int32_t &keyboardDown,&keyboardUp,&changed,&enter;
};
struct GuiTextEditContext {
    events::EventHubRuntime& events;
    foundation::GlobalNameMap*& names;
    foundation::ContainerAllocator*& strings;
    GuiTextEditPropertiesContext& properties;
    GuiTextEditControlContext& controls;
    WidgetEventFallbackContext& fallback;
    WidgetDestructionContext& destruction;
    GuiTextEditClasses classes;
    void* services;
    input::TextInputDriver* (*currentTextDriver)(void*); // SelectedTextDriver006CA2F8
};
// Typed native lifecycle/edit/control family, without inventing Lua exports.
// Context/providers and genuine graph dispatch adapters must outlive the owner.
class GuiTextEdit {
public:
    explicit GuiTextEdit(GuiTextEditContext&);
    ~GuiTextEdit() noexcept(false);
    GuiTextEdit(const GuiTextEdit&)=delete;
    GuiTextEdit& operator=(const GuiTextEdit&)=delete;
    GuiTextEditRecord& record() noexcept {return *record_;}
    GuiTextEditProperties& properties() noexcept {return *properties_;}
    void SetText(const char*); // 00606674, silent property replacement
    void SetMaxCharCount(std::int32_t); // 00606644, reassign current text
    std::int32_t EditKey(); // 00605A00
    std::int32_t Keyboard(input::InputEvent&); // 00605938
    std::int32_t Repeat(float delta,std::int32_t eventClass); // 00605F88
    std::int32_t Blink(float delta); // 006058D4
    void InitializeControlHandlers(); // 006073A0, six actual callbacks
    std::int32_t Dispatch(events::EventRecord&);
private:
    GuiTextEditContext& context_;
    GuiTextEditRecord* record_=nullptr;
    std::unique_ptr<GuiTextEditProperties> properties_;
    std::unique_ptr<GuiTextEditControl> controls_;
    void RequireLive() const;
    void Emit(std::int32_t);
    events::EventHubRuntime Runtime();
    static bool Capacity(void*,void*,std::uint32_t);
    static std::int32_t Fallback(void*,events::EventHubStorage&,events::EventRecord&);
    static std::int32_t RepeatCallback(void*,events::EventRecord&,events::EventHubStorage&);
    static std::int32_t BlinkCallback(void*,events::EventRecord&,events::EventHubStorage&);
    static std::int32_t KeyboardCallback(void*,events::EventRecord&,events::EventHubStorage&);
    static std::int32_t MouseCallback(void*,events::EventRecord&,events::EventHubStorage&);
    static std::int32_t CancelCallback(void*,events::EventRecord&,events::EventHubStorage&);
};
}
