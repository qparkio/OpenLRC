#include "GuiClippingTransforms.h"
#include <cstring>
#include <stdexcept>

namespace lrc::gui {
namespace {
using namespace text_arithmetic;

bool Less(float first, float second) {
    return LessOrUnordered(Load(first), Load(second));
}

bool More(float first, float second) {
    return Greater(Load(first), Load(second));
}

bool Equal(float first, float second) {
    return EqualOrUnordered(first, second);
}

void MakeEmpty(GuiTextRectangle& rectangle, const GuiTextPoint& reference) {
    rectangle.left = reference.x;
    rectangle.top = reference.y;
    rectangle.right = reference.x;
    rectangle.bottom = reference.y;
}

bool RectanglesEqual(const GuiTextRectangle& first, const GuiTextRectangle& second) {
    return Equal(first.left, second.left) && Equal(first.top, second.top)
        && Equal(first.right, second.right) && Equal(first.bottom, second.bottom);
}

std::int32_t TruncatePixel(Extended value) {
    unsigned short originalControl, truncateControl;
    std::int32_t result;
    __asm fnstcw originalControl
    truncateControl = static_cast<unsigned short>(originalControl | 0x0c00);
    __asm fldcw truncateControl
    __asm fld tbyte ptr value
    __asm fistp result
    __asm fldcw originalControl
    return result;
}

void ApplyRectangle(GuiClipStackState state, const GuiClipStackBindings& bindings,
    const GuiTextRectangle& rectangle, bool requirePositiveExtent) {
    if (RectanglesEqual(state.clip, rectangle)) {
        return;
    }
    bindings.flush(bindings.context);
    // A flush callback may change the rectangle backing storage and scale.
    // Original keeps the selected element pointer, then reads its words anew.
    state.clip = rectangle;
    const auto width = Subtract(Load(rectangle.right), Load(rectangle.left));
    const auto height = Subtract(Load(rectangle.bottom), Load(rectangle.top));
    if (requirePositiveExtent) {
        if (!LessOrUnordered(Load(0.0f), width) || !Greater(height, Load(0.0f))) {
            return;
        }
    }
    const auto x = Multiply(Load(rectangle.left), Load(state.pixelScale.x));
    const auto y = Multiply(Load(rectangle.top), Load(state.pixelScale.y));
    const auto scaledWidth = Multiply(width, Load(state.pixelScale.x));
    const auto scaledHeight = Multiply(height, Load(state.pixelScale.y));
    bindings.setViewport(bindings.context, TruncatePixel(x), TruncatePixel(y),
        TruncatePixel(scaledWidth), TruncatePixel(scaledHeight), 0, 0);
}
} // namespace

void IntersectGuiClipRectangle(const GuiTextRectangle& clip,
    GuiTextRectangle& rectangle, const GuiTextPoint& reference,
    std::uint32_t& scratch) {
    NormalizeGuiRectangle(rectangle, scratch);
    const bool emptyClip = Equal(clip.right, reference.x)
        && Equal(clip.bottom, reference.y) && Equal(clip.right, clip.left)
        && Equal(clip.top, clip.bottom);
    if (emptyClip || Less(rectangle.right, clip.left)
        || Less(rectangle.bottom, clip.top) || More(rectangle.left, clip.right)
        || More(rectangle.top, clip.bottom)) {
        MakeEmpty(rectangle, reference);
        return;
    }
    if (More(clip.left, rectangle.left)) rectangle.left = clip.left;
    if (More(clip.top, rectangle.top)) rectangle.top = clip.top;
    if (Less(clip.right, rectangle.right)) rectangle.right = clip.right;
    const float bottom = Less(clip.bottom, rectangle.bottom) ? clip.bottom : rectangle.bottom;
    // JAE/JB preserve the original unordered behavior. Do not replace these
    // conditions with a conventional IEEE <= / >= interpretation.
    if (!Less(rectangle.left, rectangle.right) || !Less(rectangle.top, bottom)) {
        MakeEmpty(rectangle, reference);
        return;
    }
    rectangle.bottom = bottom;
}

bool GuiQuadBoundsOverlap(const GuiTextRectangle& clip, const GuiTextPoint& first,
    const GuiTextPoint& second, const GuiTextPoint& third, const GuiTextPoint& fourth) {
    float left = Less(first.x, second.x) ? first.x : second.x;
    left = Less(left, third.x) ? left : third.x;
    left = Less(left, fourth.x) ? left : fourth.x;
    float top = Less(first.y, second.y) ? first.y : second.y;
    top = Less(top, third.y) ? top : third.y;
    top = Less(top, fourth.y) ? top : fourth.y;
    float right = More(first.x, second.x) ? first.x : second.x;
    right = More(right, third.x) ? right : third.x;
    right = More(right, fourth.x) ? right : fourth.x;
    float bottom = More(first.y, second.y) ? first.y : second.y;
    bottom = More(bottom, third.y) ? bottom : third.y;
    bottom = More(bottom, fourth.y) ? bottom : fourth.y;
    return !Less(right, clip.left) && !Less(bottom, clip.top)
        && !More(left, clip.right) && !More(top, clip.bottom);
}

void PushGuiClipRectangle(GuiClipStackState state,
    const GuiClipStackBindings& bindings, const GuiTextRectangle* source) {
    auto& storage = state.rectangles;
    if (storage.count < 0 || storage.count > 0x07ffffff) {
        throw std::invalid_argument("Gui clip stack count outside recovered valid domain");
    }
    if (storage.count + 1 > storage.capacity) {
        const auto capacity = (storage.count + 8) / 8 * 8;
        auto* allocator = state.allocator;
        auto* replacement = allocator->reallocate(allocator->context, storage.data,
            static_cast<std::uint32_t>(capacity) * sizeof(GuiTextRectangle));
        const auto bytes = allocator->getSize(allocator->context, replacement);
        if (!replacement) {
            // Real recovered 00796D70 handles the slow append. The original
            // caller has no local SEH frame; its exceptional transport remains
            // the existing InsertRecords dependency's explicit frontier.
            foundation::InsertRecords(storage, *state.allocator, storage.count,
                1, sizeof(GuiTextRectangle), source, 8);
        } else {
            storage.capacity = static_cast<std::int32_t>(bytes >> 4);
            storage.data = static_cast<unsigned char*>(replacement);
            if (source) {
                auto* elements = reinterpret_cast<GuiTextRectangle*>(storage.data);
                elements[storage.count] = *source;
            }
            ++storage.count;
        }
    } else {
        if (source) {
            auto* elements = reinterpret_cast<GuiTextRectangle*>(storage.data);
            elements[storage.count] = *source;
        }
        ++storage.count;
    }
    if (storage.count <= 0 || !storage.data) {
        throw std::invalid_argument("Gui clip stack append did not provide an element");
    }
    auto* elements = reinterpret_cast<GuiTextRectangle*>(storage.data);
    auto& rectangle = elements[storage.count - 1];
    IntersectGuiClipRectangle(state.clip, rectangle, state.reference, state.swapScratch);
    ApplyRectangle(state, bindings, rectangle, true);
}

bool PopGuiClipRectangle(GuiClipStackState state, const GuiClipStackBindings& bindings) {
    auto& storage = state.rectangles;
    if (storage.count == 1) {
        return false;
    }
    if (storage.count <= 0 || !storage.data) {
        throw std::invalid_argument("Gui clip stack pop outside recovered valid domain");
    }
    --storage.count;
    auto* elements = reinterpret_cast<GuiTextRectangle*>(storage.data);
    ApplyRectangle(state, bindings, elements[storage.count - 1], false);
    return true;
}

} // namespace lrc::gui
