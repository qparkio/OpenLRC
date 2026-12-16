#include "GuiVisualListControl.h"
#include "GuiVisualListLayout.h"
#include "GuiVisualListEventLua.h"
#include "GuiVisualLua.h"
#include "StdGuiBoxVisualLua.h"
#include <algorithm>
#include <cstring>
#include <stdexcept>

namespace lrc::gui {
namespace {
using namespace text_arithmetic;
void RequireList(const GuiVisualListRecord& r) {
    if (r.node.virtualTable != 0x009eb5c0)
        throw std::invalid_argument("GuiVisualListControl requires live complete 009EB5C0 record");
}
Extended Evaluate(GuiVisualListRecord& r, const WidgetGeometryExpression& expression) {
    // 005D904C/005D90D0 share term order and the verified 100 divisor.
    return EvaluateWidgetVerticalExtended(expression, r.node.metrics, &r.node.geometry.rectangle);
}
bool NavigationKey(std::uint32_t key) {
    switch (key) {
    case 0xc7: case 0xc8: case 0xc9: case 0xcb:
    case 0xcd: case 0xcf: case 0xd0: case 0xd1: return true;
    default: return false;
    }
}
bool CrossAxis(const GuiVisualListRecord& r, std::uint32_t key) {
    return r.vertical ? (key == 0xcb || key == 0xcd) : (key == 0xc8 || key == 0xd0);
}
float RepeatTime(const GuiVisualListRecord& r) {
    float value; std::memcpy(&value, &r.state364, sizeof(value)); return value;
}
void SetRepeatTime(GuiVisualListRecord& r, float value) {
    std::memcpy(&r.state364, &value, sizeof(value));
}
Extended Absolute(Extended value) {
    Extended result;
    __asm fld tbyte ptr value
    __asm fabs
    __asm fstp tbyte ptr result
    return result;
}
std::int32_t Truncate(Extended value) {
    std::uint16_t saved, towardZero; std::int32_t result;
    __asm fnstcw saved
    towardZero = static_cast<std::uint16_t>(saved | 0x0c00);
    __asm fldcw towardZero
    __asm fld tbyte ptr value
    __asm fistp result
    __asm fldcw saved
    return result;
}
bool ValidIndex(const GuiVisualListRecord& r, std::int32_t index) {
    return index >= 0 && index < r.items.storage.count;
}
}
GuiVisualListControl::GuiVisualListControl(GuiVisualListCore& core,
    GuiVisualListControlContext& context)
    : core_(core), record_(core.record()), context_(context) {
    RequireList(record_);
    if (!context_.events.eventNames || !context_.events.dispatch ||
        !context_.events.lifecycle.hubs.bindings.allocationHasCapacity)
        throw std::invalid_argument("List control requires real event/name/allocation services");
}
bool GuiVisualListControl::IsAction(const input::InputEvent& event,
    input::InputEventName name) const {
    return context_.events.eventNames->Name(event.action) ==
        context_.events.eventNames->Name(context_.inputClasses[name]);
}
std::uint32_t GuiVisualListControl::KeyboardButtons(input::InputEvent& event) {
    if (!event.data.pc.keyboard || !context_.keyboardButtons)
        throw std::logic_error("List keyboard aggregate snapshot service is not bound");
    return context_.keyboardButtons(context_.services, *event.data.pc.keyboard);
}
bool GuiVisualListControl::Hit(input::InputEvent& event) {
    auto* tester = record_.node.hitTester; // retained across Position, native +40
    if (!event.data.pc.mouse || !tester || !context_.hitTest)
        throw std::logic_error("List mouse position/hit delegate service is not bound");
    std::array<float, 2> position;
    event.data.pc.mouse->Position(position[0], position[1]);
    return context_.hitTest(context_.services, tester, record_, position, 1);
}
void GuiVisualListControl::Emit(std::int32_t id, GuiVisual* item, std::int32_t index) {
    GuiVisualListEventRecord event; // complete 36 bytes, including untouched Lua word
    context_.events.eventNames->AddRef(id); // native temporary event-name argument
    InitializeGuiVisualListEvent(event, id, &record_.node, item, index,
        *context_.events.eventNames);
    if (id != -1) context_.events.eventNames->Release(id);
    auto release = [&] {
        event.virtualTable = 0x009d6218;
        if (event.eventClass != -1) context_.events.eventNames->Release(event.eventClass);
    };
    try { context_.events.dispatch(context_.events.services, record_, event); }
    catch (...) { release(); throw; }
    release(); // current provider/class reread; no borrowed item deletion
}
void GuiVisualListControl::SelectRange(std::int32_t first, std::int32_t last) {
    RequireList(record_);
    core_.UnselectAll(); // native precedes all index/direction branches
    if (first == last) {
        core_.SelectIndex(first, true);
        // 005EE5AF..005EE5B4 explicitly scrolls a SECOND time after +98.
        if (!context_.events.scrollItem)
            throw std::logic_error("List range-selection actual +C8 scroll endpoint is not bound");
        context_.events.scrollItem(context_.events.services, record_, first);
        return;
    }
    const auto step = first < last ? 1 : -1;
    // Valid nonoverflowing index intervals are the original native domain.
    // Individual +98 calls retain native bounds behavior and event ordering.
    for (auto index = first;; index += step) {
        core_.SelectIndex(index, true);
        if (index == last) break;
    }
}
void GuiVisualListControl::Scroll(bool up, float amount) {
    auto endpoint = up ? context_.scrollUp : context_.scrollDown;
    if (!endpoint) throw std::logic_error("List actual +60/+64 scroll endpoint is not bound");
    endpoint(context_.services, record_, amount);
}
std::int32_t GuiVisualListControl::HandleHidden(events::EventRecord&) {
    RequireList(record_);
    core_.SetMouseIndex(-1);
    SetCapturedWidget(nullptr, context_.capture); // unconditional native 005F21B7
    return 0;
}
std::int32_t GuiVisualListControl::HandleKeyboard(input::InputEvent& event) {
    RequireList(record_);
    record_.state378 = KeyboardButtons(event);
    record_.state374 = event.data.pc.button;
    if (IsAction(event, input::InputEventName::KeyboardDown) && NavigationKey(event.data.pc.button)) {
        if (!record_.disableSelection) {
            record_.state364 = 0; // precedes cross-axis rejection
            if (CrossAxis(record_, event.data.pc.button)) return 0;
            record_.state360 = 1;
        }
        return 1;
    }
    if (IsAction(event, input::InputEventName::KeyboardUp) && NavigationKey(event.data.pc.button)) {
        if (!record_.disableSelection) {
            if (CrossAxis(record_, event.data.pc.button)) return 0;
            record_.state360 = record_.state36C = 0;
            ExecuteKey();
        }
        return 1;
    }
    return 0;
}
void GuiVisualListControl::ExecuteKey() {
    RequireList(record_);
    const auto old = core_.SelectedIndex();
    const auto key = record_.state374;
    auto replaceOrRange = [&](std::int32_t candidate) {
        if (record_.multiselect && (record_.state378 & 3)) SelectRange(old, candidate);
        else { core_.UnselectAll(); core_.SelectIndex(candidate, true); }
    };
    // Actual jump table 00901C80: Home, arrows, PageUp, End, PageDown.
    if (key == 0xc7) replaceOrRange(0);
    else if (key == 0xcf) replaceOrRange(record_.items.storage.count - 1);
    else if (key == 0xc9 || key == 0xd1) {
        std::int32_t candidate;
        if (key == 0xd1) {
            candidate = record_.lastVisible - 1;
            if (record_.lastVisible >= record_.items.storage.count - 1)
                candidate = record_.items.storage.count - 1;
            if (core_.IsSelected(candidate) && candidate < record_.items.storage.count - 1)
                candidate += record_.lastVisible - record_.firstVisible - 1;
        } else {
            candidate = record_.firstVisible == 0 ? 0 : record_.firstVisible + 1;
            if (core_.IsSelected(candidate))
                candidate -= record_.lastVisible - record_.firstVisible - 1;
        }
        candidate = std::max(candidate, 0);
        if (candidate >= record_.items.storage.count) candidate = record_.items.storage.count - 1;
        replaceOrRange(candidate);
    } else if (key == 0xc8 || key == 0xcb || key == 0xcd || key == 0xd0) {
        const bool backward = record_.vertical ? key == 0xc8 : key == 0xcb;
        const auto step = backward ? -1 : 1;
        if (record_.state378 & 0x0c) {
            Scroll(backward, Store(Evaluate(record_, record_.fixedItemHeight)));
        } else if (!record_.multiselect || record_.selection.storage.count == 0) {
            const auto candidate = old + step;
            core_.SelectIndex(ValidIndex(record_, candidate) ? candidate : old, true);
        } else {
            auto** selected = reinterpret_cast<GuiVisual**>(record_.selection.storage.data);
            const auto last = core_.ItemIndex(selected[record_.selection.storage.count - 1]);
            const auto candidate = last + step;
            if (ValidIndex(record_, candidate)) replaceOrRange(candidate);
            else if (!(record_.state378 & 3)) {
                core_.UnselectAll();
                core_.SelectIndex(backward ? 0 : record_.items.storage.count - 1, true);
            }
        }
    }
    const auto current = core_.SelectedIndex();
    if (current != old && ValidIndex(record_, current)) {
        auto** selected = reinterpret_cast<GuiVisual**>(record_.selection.storage.data);
        Emit(context_.classes.itemChosen, selected[0], -1);
    }
}
float GuiVisualListControl::ScrollTarget() {
    const auto item = Store(Evaluate(record_, record_.fixedItemHeight));
    const auto border = Store(Evaluate(record_, record_.borderSize));
    const auto spacing = Store(Evaluate(record_, record_.itemSpacing));
    const auto& rect = record_.node.geometry.rectangle;
    const auto available = Store(SubtractFromMemory(record_.vertical ? rect.height : rect.width,
        Add(Load(border), Load(border))));
    if (record_.centerSelection) {
        const auto index = std::max(core_.SelectedIndex(), 0);
        const auto centered = Multiply(Subtract(Load(item), Load(available)), Load(0.5f));
        const auto indexed = Multiply(AddMemory(Load(item), spacing), FromInteger(index));
        record_.targetScroll = Store(Add(centered, indexed));
        if (core_.SelectedIndex() < 0) record_.currentScroll = record_.targetScroll;
    } else {
        const auto extent = GuiVisualListContentExtent(core_);
        const auto target = Greater(Load(record_.targetScroll), Load(0)) ? record_.targetScroll : 0;
        if (LessOrUnordered(extent, Load(available))) record_.targetScroll = 0;
        else if (Greater(AddMemory(Load(available), target), extent))
            record_.targetScroll = Store(Subtract(extent, Load(available)));
        else record_.targetScroll = target;
    }
    return record_.targetScroll;
}
void GuiVisualListControl::UpdateScroll(float dt) {
    if (record_.node.flagsF8 & 1) return;
    const auto target = ScrollTarget();
    if (EqualOrUnordered(record_.scrollSpeed, 0)) { record_.currentScroll = target; return; }
    if (EqualOrUnordered(dt, 0)) return; // native cold 008C8791
    const auto difference = Subtract(Load(target), Load(record_.currentScroll));
    const auto rate = AddMemory(Multiply(Absolute(difference), Load(record_.scrollSpeedRangeFactor)),
        record_.scrollSpeed);
    const auto step = Multiply(rate, Load(dt));
    const auto negative = Subtract(Load(0), step);
    if (Greater(negative, difference))
        record_.currentScroll = Store(Subtract(Load(record_.currentScroll), step));
    else if (Greater(difference, step))
        record_.currentScroll = Store(Add(Load(record_.currentScroll), step));
    else record_.currentScroll = target;
}
std::int32_t GuiVisualListControl::HandleTimeStep(events::TimeStepEventRecord& event) {
    RequireList(record_);
    bool crossed = false; std::int32_t crossedIndex = -1;
    if (Greater(Add(Load(record_.activationOnTime), Load(record_.activationOffTime)), Load(0))) {
        core_.refreshActivationState();
        const auto selected = core_.SelectedIndex();
        for (std::int32_t i = 0; i < record_.items.storage.count; ++i) {
            // Native allocation failure continues with the previous float header.
            // Reject an unavailable element instead of fabricating an activation.
            if (i >= record_.activation.storage.count || !record_.activation.storage.data)
                throw std::logic_error("List activation OOM leaves no valid per-item float storage");
            auto* values = reinterpret_cast<float*>(record_.activation.storage.data);
            if (i == selected) {
                if (Greater(Load(record_.activationOnTime), Load(0))) {
                    const auto old = values[i];
                    values[i] = Store(Add(Load(old), Divide(Load(event.dt), Load(record_.activationOnTime))));
                    if (LessOrUnordered(Load(old), Load(record_.slowSelectThreshold)) &&
                        !LessOrUnordered(Load(values[i]), Load(record_.slowSelectThreshold))) {
                        crossed = true; crossedIndex = i;
                    }
                    if (Greater(Load(values[i]), Load(1))) values[i] = 1;
                } else values[i] = 1;
            } else {
                if (Greater(Load(record_.activationOffTime), Load(0))) {
                    values[i] = Store(Subtract(Load(values[i]),
                        Divide(Load(event.dt), Load(record_.activationOffTime))));
                    if (LessOrUnordered(Load(values[i]), Load(0))) values[i] = 0;
                } else values[i] = 0;
            }
            const auto value = values[i];
            auto* visual = core_.Item(i);
            if (!visual || !context_.setActivation)
                throw std::logic_error("List real visual +20 activation operation is not bound");
            context_.setActivation(context_.services, *visual, value);
            // Count and pointers reread on the next iteration after host reentry.
        }
    }
    UpdateScroll(event.dt);
    if (context_.events.eventNames->Name(event.eventClass) ==
        context_.events.eventNames->Name(context_.classes.timeStep) && record_.state360) {
        const auto elapsed = AddMemory(Load(event.dt), RepeatTime(record_));
        if (Greater(elapsed, Load(record_.delayTime)) || record_.state36C) {
            record_.state36C = 1;
            if (Greater(elapsed, Load(record_.stepScroll))) {
                record_.state364 = 0; ExecuteKey();
            } else SetRepeatTime(record_, Store(elapsed));
        } else SetRepeatTime(record_, Store(elapsed));
    }
    if (crossed) Emit(context_.events.itemSelected, core_.Item(crossedIndex), crossedIndex);
    return 0;
}
std::int32_t GuiVisualListControl::HandleMouse(input::InputEvent& event) {
    RequireList(record_);
    if (record_.disableSelection) return 0;
    record_.state37C = 0;
    std::int32_t wheelResult = 0;
    if (IsAction(event, input::InputEventName::MouseWheelDown)) {
        if (!record_.centerSelection)
            Scroll(false, Store(Multiply(Evaluate(record_, record_.fixedItemHeight), Load(0.5f))));
        else {
            const auto selected = core_.SelectedIndex();
            if (selected < record_.items.storage.count - 1) core_.SelectIndex(selected + 1, true);
        }
        wheelResult = 1;
    } else if (IsAction(event, input::InputEventName::MouseWheelUp)) {
        if (!record_.centerSelection)
            Scroll(true, Store(Multiply(Evaluate(record_, record_.fixedItemHeight), Load(0.5f))));
        else {
            const auto selected = core_.SelectedIndex();
            if (selected > 0) core_.SelectIndex(selected - 1, true);
        }
        wheelResult = 1;
    }
    if (!IsAction(event, input::InputEventName::MouseMove) && Hit(event))
        SetFocusedWidget(reinterpret_cast<ConsoleWidgetRecord*>(&record_), context_.focus);
    if (!event.data.pc.mouse)
        throw std::logic_error("List actual mouse snapshot is not bound");
    std::array<float, 2> position;
    event.data.pc.mouse->Position(position[0], position[1]);
    const auto& rect = record_.node.geometry.rectangle;
    auto coordinate = Store(Subtract(Load(record_.vertical ? position[1] : position[0]),
        Load(record_.vertical ? rect.y : rect.x)));
    coordinate = Store(Subtract(Load(coordinate), Evaluate(record_, record_.borderSize)));
    if (!(record_.node.flagsF8 & 1)) {
        const auto target = ScrollTarget();
        if (EqualOrUnordered(record_.scrollSpeed, 0)) record_.currentScroll = target;
    }
    coordinate = Store(AddMemory(Load(record_.currentScroll), coordinate));
    // Native stores item evaluation to float, retains spacing evaluation until
    // division, then explicitly changes RC to truncation at 005F0AE5/0B32.
    const auto item = Store(Evaluate(record_, record_.fixedItemHeight));
    auto index = Truncate(Divide(Load(coordinate), AddMemory(Evaluate(record_, record_.itemSpacing), item)));
    if (record_.index35C >= 0 && index != record_.index35C) {
        auto replacement = std::max(index, 0);
        if (replacement >= record_.items.storage.count) replacement = record_.items.storage.count - 1;
        if (!ValidIndex(record_, record_.index35C) || !ValidIndex(record_, replacement))
            throw std::logic_error("List drag ordering requires valid native item slots");
        auto** items = reinterpret_cast<GuiVisual**>(record_.items.storage.data);
        std::swap(items[replacement], items[record_.index35C]);
        record_.index35C = replacement; // no fabricated items-changed notification
    }
    if (record_.centerSelection && !ValidIndex(record_, index)) index = core_.SelectedIndex();
    if (record_.multiselect && record_.selectionAnchor >= 0 &&
        IsAction(event, input::InputEventName::MouseLeftUp)) {
        SelectRange(record_.selectionAnchor, index);
        SetCapturedWidget(nullptr, context_.capture);
        record_.selectionAnchor = -1; return 1;
    }
    if (record_.index35C >= 0 && IsAction(event, input::InputEventName::MouseLeftUp))
        record_.index35C = -1;
    if (record_.multiselect && record_.selectionAnchor >= 0) {
        if (static_cast<std::uint8_t>(event.data.pc.mouse->Button(0)) == 0)
            record_.selectionAnchor = -1;
        else SelectRange(record_.selectionAnchor, index);
    }
    if (!Hit(event)) {
        core_.SetMouseIndex(-1);
        if (record_.selectionAnchor < 0) SetCapturedWidget(nullptr, context_.capture);
        return 0;
    }
    core_.SetMouseIndex(index);
    if (record_.selectionAnchor < 0)
        SetCapturedWidget(reinterpret_cast<ConsoleWidgetRecord*>(&record_), context_.capture);
    if (wheelResult == 1) return 1;
    if (IsAction(event, input::InputEventName::MouseLeftDown)) {
        if (record_.multiselect && !(KeyboardButtons(event) & 0x0c) && !(KeyboardButtons(event) & 3)) {
            if (record_.selectionAnchor < 0) {
                record_.selectionAnchor = index;
                SetCapturedWidget(reinterpret_cast<ConsoleWidgetRecord*>(&record_), context_.capture);
            }
        } else record_.selectionAnchor = -1;
        if (record_.enableDragOrdering && record_.index35C < 0) record_.index35C = index;
        return 0;
    }
    if (!IsAction(event, input::InputEventName::MouseLeftUp) &&
        !IsAction(event, input::InputEventName::MouseLeftDoubleUp)) return 0;
    const auto old = core_.SelectedIndex();
    if (index >= 0) {
        if (IsAction(event, input::InputEventName::MouseLeftDoubleUp))
            Emit(context_.classes.itemDoubleClicked, core_.Item(index), index);
        else if (IsAction(event, input::InputEventName::MouseLeftUp))
            Emit(context_.classes.itemClicked, core_.Item(index), index);
    }
    if (record_.state37C) return 0; // callback clear/reentry cancellation
    if (!record_.multiselect) {
        if (old != index && (!record_.keepSelection || ValidIndex(record_, index))) {
            core_.UnselectAll(); core_.SelectIndex(index, true);
        }
        record_.selectionAnchor = -1;
    } else if (KeyboardButtons(event) & 0x0c) {
        if (core_.IsSelected(index)) core_.UnselectIndex(index);
        else core_.SelectIndex(index, true);
    } else if (!(KeyboardButtons(event) & 3)) {
        if (!record_.keepSelection || ValidIndex(record_, index)) {
            core_.UnselectAll(); core_.SelectIndex(index, true);
        }
    } else SelectRange(old, index);
    const auto current = core_.SelectedIndex();
    if (old != current) {
        GuiVisual* chosen = nullptr;
        if (ValidIndex(record_, current))
            chosen = reinterpret_cast<GuiVisual**>(record_.selection.storage.data)[0];
        Emit(context_.classes.itemChosen, chosen, -1);
    }
    return 0;
}
std::int32_t GuiVisualListControl::TimeCallback(void* self, events::EventRecord& event,
    events::EventHubStorage&) {
    if (event.virtualTable != 0x00a02db8)
        throw std::invalid_argument("List time callback requires complete TimeStepEvent");
    return static_cast<GuiVisualListControl*>(self)->HandleTimeStep(static_cast<events::TimeStepEventRecord&>(event));
}
std::int32_t GuiVisualListControl::KeyboardCallback(void* self, events::EventRecord& event,
    events::EventHubStorage&) {
    if (event.virtualTable != 0x009e5500)
        throw std::invalid_argument("List keyboard callback requires complete PC InputEvent");
    return static_cast<GuiVisualListControl*>(self)->HandleKeyboard(static_cast<input::InputEvent&>(event));
}
std::int32_t GuiVisualListControl::MouseCallback(void* self, events::EventRecord& event,
    events::EventHubStorage&) {
    if (event.virtualTable != 0x009e5500)
        throw std::invalid_argument("List mouse callback requires complete PC InputEvent");
    return static_cast<GuiVisualListControl*>(self)->HandleMouse(static_cast<input::InputEvent&>(event));
}
std::int32_t GuiVisualListControl::HiddenCallback(void* self, events::EventRecord& event,
    events::EventHubStorage&) {
    return static_cast<GuiVisualListControl*>(self)->HandleHidden(event);
}
void GuiVisualListControl::InitializeHandlers() {
    RequireList(record_);
    auto install = [&](std::int32_t id, events::EventCallback callback) {
        context_.events.eventNames->AddRef(id);
        auto& shared = context_.events.lifecycle.hubs;
        events::EventHubRuntime runtime{*context_.events.eventNames, shared.defaultRecords,
            shared.globalDelete, shared.bindings};
        runtime.currentNames = &context_.events.eventNames;
        auto& list = events::EnsureEventHandlers(reinterpret_cast<events::EventHubStorage&>(record_), id, runtime);
        events::AppendEventHandler(list, this, callback, 8, runtime.bindings);
    };
    install(context_.classes.timeStep, TimeCallback);
    install(context_.classes.keyboard, KeyboardCallback);
    install(context_.classes.mouse, MouseCallback);
    install(context_.classes.hidden, HiddenCallback);
}
void ApplyGuiVisualListBoxActivation(void*, GuiVisual& visual, float) {
    if (!visual.alive() || !dynamic_cast<StdGuiBoxVisual*>(&visual))
        throw std::invalid_argument("only live StdGuiBoxVisual has the proven 004010C4 activation RET");
    // Native 009E9080 contains 004010C4; that body is exactly RET 4.
}
}
