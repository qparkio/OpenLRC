#include "GuiVisualListInstantSelection.h"
#include "GuiVisualListLayout.h"
#include "WidgetGeometryExtended.h"
#include <cstring>
#include <limits>
#include <stdexcept>
namespace lrc::gui {
namespace {
using namespace text_arithmetic;
// Tiny shared-arithmetic-style primitive; no endpoint assembly/control flow.
Extended Absolute(Extended value){
    Extended result;
    __asm fld tbyte ptr value
    __asm fabs
    __asm fstp tbyte ptr result
    return result;
}
float Eval(GuiVisualListRecord& r,const WidgetGeometryExpression& e){return Store(EvaluateWidgetVerticalExtended(e,r.node.metrics,&r.node.geometry.rectangle));}
void ResetActivation(GuiVisualListCore& core){
    auto& r=core.record();auto& a=r.activation.storage;const auto count=r.items.storage.count;
    if(count<0||static_cast<std::uint32_t>(count)>UINT32_MAX/sizeof(float))throw std::logic_error("invalid activation array extent");
    if(count<=a.capacity)a.count=count;
    else {
        auto* allocator=r.activation.allocator;
        if(!allocator||!allocator->reallocate||!allocator->getSize)throw std::logic_error("actual activation allocator required");
        auto* next=static_cast<unsigned char*>(allocator->reallocate(allocator->context,a.data,static_cast<std::uint32_t>(count)*sizeof(float)));
        const auto size=allocator->getSize(allocator->context,next); // native queries even null
        if(next){a.data=next;a.count=count;a.capacity=static_cast<std::int32_t>(size/sizeof(float));}
        // Native cold 005F676A reuses old count/data on allocation failure.
    }
    if(a.count<0||a.count>a.capacity||(a.count&&!a.data))throw std::logic_error("unsafe activation allocation/reset boundary");
    if(a.count)std::memset(a.data,0,static_cast<std::size_t>(a.count)*sizeof(float));
    if(core.SelectedIndex()>=0&&core.SelectedIndex()<a.count)
        reinterpret_cast<float*>(a.data)[core.SelectedIndex()]=1.0f;
}
void SelectedEvent(GuiVisualListCore& core,GuiVisualListCoreContext& context,std::int32_t selected){
    auto& r=core.record();auto* visual=core.Item(selected);
    if(!visual)throw std::logic_error("unsafe instant selection raw item index");
    if(!context.eventNames||!context.dispatch)throw std::logic_error("actual instant selected event dispatch required");
    // Native local event-class temporary owns one reference independently of
    // the complete event. Both release through the current live map.
    const auto temporary=context.itemSelected;context.eventNames->AddRef(temporary);
    GuiVisualListItemEventRecord e;e.virtualTable=0x009eb590;e.handler=&r.node;e.propagation=1;
    e.eventClass=temporary;context.eventNames->AddRef(e.eventClass);e.canSelect=1;e.item=visual;e.index=selected;
    if(temporary!=-1)context.eventNames->Release(temporary);
    auto cleanup=[&](){e.virtualTable=0x009d6218;if(e.eventClass!=-1)context.eventNames->Release(e.eventClass);};
    try{context.dispatch(context.services,r,e);}catch(...){cleanup();throw;}cleanup();
}
void Tail(GuiVisualListCore& core){
    auto& r=core.record();const auto item=Eval(r,r.fixedItemHeight),border=Eval(r,r.borderSize),spacing=Eval(r,r.itemSpacing);
    const auto& rect=r.node.geometry.rectangle;
    const auto available=Store(SubtractFromMemory(r.vertical?rect.height:rect.width,Add(Load(border),Load(border))));
    float target;Extended current;
    if(r.centerSelection){
        const auto selected=core.SelectedIndex();
        const auto index=selected<0?0:selected;
        target=Store(Add(Multiply(Subtract(Load(item),Load(available)),Load(0.5f)),
            Multiply(AddMemory(Load(item),spacing),FromInteger(index))));
        r.targetScroll=target;current=core.SelectedIndex()<0?Load(target):Load(r.currentScroll);
    }else{
        const auto extent=GuiVisualListContentExtent(core);
        target=Greater(Load(r.targetScroll),Load(0))?r.targetScroll:0;
        if(LessOrUnordered(extent,Load(available)))target=0;
        else if(Greater(AddMemory(Load(available),target),extent))target=Store(Subtract(extent,Load(available)));
        r.targetScroll=target;current=Load(r.currentScroll);
    }
    if(EqualOrUnordered(r.scrollSpeed,0)){r.currentScroll=target;return;}
    const auto delta=Subtract(Load(target),current);
    // Double literal 00901DA8 = 999.0; exactly representable via float load.
    const auto allowance=Multiply(AddMemory(Multiply(Absolute(delta),Load(r.scrollSpeedRangeFactor)),r.scrollSpeed),Load(999.0f));
    if(Greater(Subtract(Load(0),allowance),delta))r.currentScroll=Store(Subtract(current,allowance));
    else if(Greater(delta,allowance))r.currentScroll=Store(Add(current,allowance));
    else r.currentScroll=target;
}
}
void InstantSelectGuiVisualList(GuiVisualListCore& core,GuiVisualListCoreContext& context,
    void* services,GuiVisualListSelectionDelegate select){
    if(!select)throw std::invalid_argument("actual instant selection delegate required");
    core.UnselectAll();const auto previous=core.SelectedIndex();select(services,core);
    const auto selected=core.SelectedIndex();auto& r=core.record();
    if(selected!=previous&&Greater(AddMemory(Load(r.activationOnTime),r.activationOffTime),Load(0))){
        ResetActivation(core);SelectedEvent(core,context,selected);
    }
    Tail(core);
}
}

