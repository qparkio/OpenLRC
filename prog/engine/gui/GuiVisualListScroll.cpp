#include "GuiVisualListScroll.h"
#include "WidgetGeometry.h"
#include "GuiTextArithmetic.h"
#include "GuiVisualListLayout.h"
#include <cstring>
#include <stdexcept>
namespace lrc::gui {
namespace {
using namespace text_arithmetic;
float Eval(GuiVisualListRecord& r,const WidgetGeometryExpression& e){return Store(EvaluateWidgetVertical(e,r.node.metrics,&r.node.geometry.rectangle));}
}
GuiVisualListScroll::GuiVisualListScroll(GuiVisualListCore& core,GuiVisualListScrollContext& context):core_(core),context_(context){
    if(!context_.eventNames||!context_.dispatch)throw std::invalid_argument("actual list scroll event services required");
}
void GuiVisualListScroll::Emit(){
    auto& r=core_.record();events::PassUpEventRecord event;
    event.virtualTable=0x009e7a20;event.handler=&r.node;event.propagation=1;event.eventClass=context_.scrolled;
    context_.eventNames->AddRef(event.eventClass);
    auto release=[&](){event.virtualTable=0x009d6218;if(event.eventClass!=-1)context_.eventNames->Release(event.eventClass);};
    try{context_.dispatch(context_.services,r,event);}catch(...){release();throw;}release();
}
void GuiVisualListScroll::Backward(float value){auto& r=core_.record();r.targetScroll=Store(Subtract(Load(r.targetScroll),Load(value)));Emit();}
void GuiVisualListScroll::Forward(float value){auto& r=core_.record();r.targetScroll=Store(AddMemory(Load(r.targetScroll),value));Emit();}
void GuiVisualListScroll::BackwardDistance(const WidgetGeometryExpression& value){Backward(Eval(core_.record(),value));}
void GuiVisualListScroll::ForwardDistance(const WidgetGeometryExpression& value){Forward(Eval(core_.record(),value));}
void GuiVisualListScroll::Set(float value,std::uint8_t notify){core_.record().targetScroll=value;if(notify)Emit();}
void GuiVisualListScroll::Begin(){core_.record().targetScroll=0;Emit();}
void GuiVisualListScroll::End(){std::uint32_t bits=0x7effffff;std::memcpy(&core_.record().targetScroll,&bits,4);Emit();}
void GuiVisualListScroll::Item(std::int32_t index){
    auto& r=core_.record();if(!r.node.metrics)return; // 005EFCE7..005EFCE9
    const auto item=Eval(r,r.fixedItemHeight),border=Eval(r,r.borderSize),spacing=Eval(r,r.itemSpacing);
    const auto twiceBorder=Store(Add(Load(border),Load(border)));
    const auto& rect=r.node.geometry.rectangle;
    const auto available=Store(SubtractFromMemory(r.vertical?rect.height:rect.width,Load(twiceBorder)));
    // Evaluate actual helper BEFORE count/negative branch, retaining its x87
    // result until the original float argument store or discarded return.
    const auto extent=GuiVisualListContentExtent(core_);(void)extent;
    if(index>=r.items.storage.count)r.index218=r.items.storage.count-1;
    // Native does NOT replace the local index with this out-of-range marker.
    if(index<0)return; // cold 008C8480 pops retained extent, no event
    auto position=Multiply(FromInteger(index),AddMemory(Load(item),spacing));
    if(Greater(Load(0),position))position=Load(0);
    if(!r.centerSelection) {
        if(Greater(Load(r.targetScroll),position))r.targetScroll=Store(position);
        else if(LessOrUnordered(AddMemory(Load(r.targetScroll),available),AddMemory(position,item)))
            r.targetScroll=Store(Add(Subtract(Load(item),Load(available)),position));
    }
    UpdateGuiVisualListRange(core_,Store(extent),available,item,spacing);Emit(); // 005EFE46 float store preserved
}
void ScrollGuiVisualListItem(void* owner,GuiVisualListRecord& record,std::int32_t index){
    auto* scroll=static_cast<GuiVisualListScroll*>(owner);
    if(!scroll||&scroll->core().record()!=&record)throw std::invalid_argument("matching live list scroll owner required");
    scroll->Item(index);
}
}




