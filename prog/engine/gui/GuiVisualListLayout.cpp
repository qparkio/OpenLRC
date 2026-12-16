#include "GuiVisualListLayout.h"
#include "GuiVisualLua.h"
#include "GuiRendererFactory.h"
#include <algorithm>
#include <cstring>
#include <stdexcept>

namespace lrc::gui {
namespace {
using namespace text_arithmetic;
// Small rounding primitives only; layout/ownership/control flow stays C++.
std::int32_t FloorInteger(Extended value) {
    std::uint16_t saved,down;std::int32_t result;
    __asm fnstcw saved
    down=static_cast<std::uint16_t>((saved&~0x0c00)|0x0400);
    __asm fld tbyte ptr value
    __asm fldcw down
    __asm fistp result
    __asm fldcw saved
    return result;
}
float RoundRectangle(float value) {
    auto extended=AddMemory(Load(value),0.5f);
    std::uint16_t saved,down;
    __asm fnstcw saved
    down=static_cast<std::uint16_t>((saved&~0x0c00)|0x0400);
    __asm fld tbyte ptr extended
    __asm fldcw down
    __asm frndint
    __asm fldcw saved
    __asm fstp value
    return value;
}
float Eval(GuiVisualListRecord& r,const WidgetGeometryExpression& e) {
    // 005D904C and 005D90D0 have the same term order; both divisors are 100.
    return Store(EvaluateWidgetVerticalExtended(e,r.node.metrics,&r.node.geometry.rectangle));
}
struct Measures {float item,border,spacing,available;};
Measures Measure(GuiVisualListRecord& r) {
    Measures m{Eval(r,r.fixedItemHeight),Eval(r,r.borderSize),Eval(r,r.itemSpacing),0};
    const auto& rect=r.node.geometry.rectangle;
    m.available=Store(SubtractFromMemory(r.vertical?rect.height:rect.width,Add(Load(m.border),Load(m.border))));
    return m;
}
float Target(GuiVisualListCore& core,const Measures& m) {
    auto& r=core.record();
    if(r.centerSelection) {
        const auto selected=core.SelectedIndex();
        auto centered=Multiply(Subtract(Load(m.item),Load(m.available)),Load(0.5f));
        auto indexed=Multiply(AddMemory(Load(m.item),m.spacing),FromInteger(std::max(selected,0)));
        const auto value=Store(Add(centered,indexed));r.targetScroll=value;
        if(core.SelectedIndex()<0)r.currentScroll=value;
        return value;
    }
    const auto extent=GuiVisualListContentExtent(core);
    float value=Greater(Load(r.targetScroll),Load(0))?r.targetScroll:0;
    if(LessOrUnordered(extent,Load(m.available)))value=r.targetScroll=0;
    else if(Greater(AddMemory(Load(m.available),value),extent))value=r.targetScroll=Store(Subtract(extent,Load(m.available)));
    else r.targetScroll=value;
    return value;
}
void AssignExpression(WidgetGeometryExpression& to,const WidgetGeometryExpression& from) {
    foundation::DObject *old=nullptr,*next=nullptr;
    std::memcpy(&old,to.opaque20.data(),4);std::memcpy(&next,from.opaque20.data(),4);
    // Native copies values before replacing the actual cache pointer, then
    // retains new/releases old, and copies ONLY marker byte +24.
    std::memcpy(reinterpret_cast<unsigned char*>(&to)+4,reinterpret_cast<const unsigned char*>(&from)+4,0x20);
    if(next)next->AddRef();if(old)old->Release();to.opaque20[4]=from.opaque20[4];
}
void AssignGeometry(WidgetGeometryRecord& to,const WidgetGeometryRecord& from) {
    to.rectangle=from.rectangle;to.anchorFlags=from.anchorFlags;
    AssignExpression(to.x,from.x);AssignExpression(to.y,from.y);
    AssignExpression(to.width,from.width);AssignExpression(to.height,from.height);
}
}
void UpdateGuiVisualListRange(GuiVisualListCore& core,float extent,float available,float item,float spacing) {
    auto& r=core.record();
    // extent is the native first stack argument; it is intentionally not used
    // after 005EFA08 reevaluates/clamps through its 005EF954 helper.
    (void)extent;
    if(!(r.node.flagsF8&1)) {
        const auto m=Measure(r);const float target=Target(core,m);
        if(EqualOrUnordered(r.scrollSpeed,0))r.currentScroll=target;
    }
    const auto stride=AddMemory(Load(item),spacing);
    auto first=FloorInteger(AddMemory(Divide(Load(r.currentScroll),stride),-0.5f));
    auto last=FloorInteger(AddMemory(Divide(AddMemory(Load(r.currentScroll),available),stride),0.5f));
    r.firstVisible=std::max(first,0);
    r.lastVisible=std::min(std::max(last,0),r.items.storage.count-1);
}
Extended GuiVisualListContentExtent(GuiVisualListCore& core) {
    auto& r=core.record();const auto item=Eval(r,r.fixedItemHeight);
    (void)EvaluateWidgetVerticalExtended(r.borderSize,r.node.metrics,&r.node.geometry.rectangle);
    const auto spacing=EvaluateWidgetVerticalExtended(r.itemSpacing,r.node.metrics,&r.node.geometry.rectangle);
    const auto extent=Subtract(Multiply(AddMemory(spacing,item),FromInteger(r.items.storage.count)),spacing);
    // Native max(0,extent): ordered 0>extent substitutes zero, NaN keeps extent.
    return Greater(Load(0),extent)?Load(0):extent;
}
void UpdateGuiVisualListLayout(GuiVisualListCore& core) {
    auto& r=core.record();
    if(r.items.storage.count==0)return; // actual 005EF10E..005EF118
    if(!(r.node.flagsF8&1)) {
        const auto m=Measure(r);const auto target=Target(core,m);
        if(EqualOrUnordered(r.scrollSpeed,0))r.currentScroll=target;
    }
    auto m=Measure(r);const auto twiceBorder=Store(Add(Load(m.border),Load(m.border)));
    UpdateGuiVisualListRange(core,Store(GuiVisualListContentExtent(core)),m.available,m.item,m.spacing);
    WidgetGeometryRecord geometry{};ConstructWidgetGeometry(geometry,0,0,5);
    geometry.anchorFlags=0;
    geometry.width.constant=r.vertical?Store(SubtractFromMemory(r.node.geometry.rectangle.width,Load(twiceBorder))):m.item;
    geometry.height.constant=r.vertical?m.item:Store(SubtractFromMemory(r.node.geometry.rectangle.height,Load(twiceBorder)));
    geometry.x.constant=r.vertical?m.border:Store(Subtract(Load(m.border),Load(r.currentScroll)));
    geometry.y.constant=r.vertical?Store(Subtract(Load(m.border),Load(r.currentScroll))):m.border;
    // This temporary has only constant expressions and zero anchors. Native
    // computes/stores coordinates before rounding floor(value+0.5).
    float width=geometry.width.constant,height=geometry.height.constant;
    if(LessOrUnordered(Load(width),Load(0)))width=0;
    if(Greater(Load(0),Load(height)))height=0;
    geometry.rectangle={RoundRectangle(Store(AddMemory(Load(geometry.x.constant),r.node.geometry.rectangle.x))),
        RoundRectangle(Store(AddMemory(Load(geometry.y.constant),r.node.geometry.rectangle.y))),RoundRectangle(width),RoundRectangle(height)};
    const auto origin=r.vertical?geometry.rectangle.y:geometry.rectangle.x;
    const auto stride=Store(AddMemory(Load(m.item),m.spacing));
    auto& coordinate=r.vertical?geometry.rectangle.y:geometry.rectangle.x;
    coordinate=Store(AddMemory(Multiply(FromInteger(r.firstVisible),Load(stride)),coordinate));
    for(auto index=r.firstVisible;index<=r.lastVisible;++index) {
        auto* item=core.Item(index);if(!item)throw std::logic_error("invalid live list visible item during layout");
        item->update(r.node.metrics,&geometry.rectangle);
        coordinate=Store(AddMemory(Load(coordinate),stride));
    }
    for(std::int32_t index=0;index<r.selection.storage.count;++index) {
        auto& array=r.selectionGeometry.storage;
        if(index>=array.count||!array.data)throw std::logic_error("missing actual list selection geometry");
        auto& selected=reinterpret_cast<GuiVisualListSelectionGeometry*>(array.data)[index];
        selected.visible=selected.itemIndex>=std::min(r.firstVisible,r.lastVisible)&&selected.itemIndex<=std::max(r.firstVisible,r.lastVisible);
        if(selected.visible) {
            AssignGeometry(selected.geometry,geometry);
            auto& position=r.vertical?selected.geometry.rectangle.y:selected.geometry.rectangle.x;
            position=Store(AddMemory(Multiply(FromInteger(selected.itemIndex),Load(stride)),origin));
        }
    }
}
void UpdateGuiVisualListLayoutForRenderer(void* services,GuiVisualListRecord& record) {
    auto* core=static_cast<GuiVisualListCore*>(services);
    if(!core||&core->record()!=&record)throw std::invalid_argument("layout requires the matching live GuiVisualListCore");
    UpdateGuiVisualListLayout(*core);
}
}

