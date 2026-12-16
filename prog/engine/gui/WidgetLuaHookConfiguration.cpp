#include "WidgetLuaHookConfiguration.h"

extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lua.h"
}

namespace lrc::gui {
namespace {

int Configure(WidgetEventFallbackRecord& widget, void*& slot, lua_State* state,
    foundation::RawStorage& registry, WidgetLuaHookConfigurationContext& context) {
    const auto name = context.names->Acquire(lua_tostring(state, 1));
    foundation::DObject* replacement = nullptr;
    const auto count = registry.count;
    for (std::int32_t index = 0; index < count; ++index) {
        auto* entries = reinterpret_cast<WidgetHookFactoryEntry*>(registry.data);
        auto& entry = entries[index];
        if (entry.name == name && entry.factory) {
            // A null result terminates this search; a later equal name is not
            // considered after invoking the first matching non-null factory.
            replacement = context.create(context.context, *entry.factory, widget);
            break;
        }
    }

    if (replacement) {
        replacement->AddRef(); // temporary ownership, native 006880EC
    }
    // Factory and reference-trace callbacks may have changed the current slot.
    auto* previous = static_cast<foundation::DObject*>(slot);
    slot = replacement;
    if (replacement) {
        replacement->AddRef(); // ownership retained by the widget
    }
    if (previous) {
        previous->Release(); // native 00688104
    }
    if (replacement) {
        replacement->Release(); // relinquish temporary ownership
    }
    if (name != -1) {
        context.names->Release(name); // current provider after callbacks
    }
    return 0;
}

} // namespace

int ConfigureWidgetLuaDrawDelegate(WidgetEventFallbackRecord& widget,
    lua_State* state, WidgetLuaHookConfigurationContext& context) {
    return Configure(widget, widget.drawDelegate, state, context.drawFactories, context);
}

int ConfigureWidgetLuaHitTester(WidgetEventFallbackRecord& widget,
    lua_State* state, WidgetLuaHookConfigurationContext& context) {
    return Configure(widget, widget.hitTester, state, context.hitFactories, context);
}

} // namespace lrc::gui
