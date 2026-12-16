#include "ConsoleRenderer.h"
#include <cstring>

namespace lrc::gui {
ConsoleRendererRecord* ConstructConsoleRenderer(ConsoleRendererRecord& state){
    state.handlerVirtualTable=0x009d6228;
    state.rendererVirtualTable=0x009e58a0;
    state.handlerVirtualTable=0x009e58d0;
    state.rendererVirtualTable=0x009e58ec;
    state.luaState=nullptr;
    state.root=nullptr;
    state.handler=nullptr;
    state.editor=nullptr;
    state.previousFocus=nullptr;
    state.list=nullptr;
    // Native array-constructor helper invokes 0048F1E4 for one four-byte ID.
    state.toggleEventClass=-1;
    state.slideDirection=0;
    // +04, +28 and +30 are deliberately not initialized by this constructor.
    return &state;
}
void ShutdownConsoleRenderer(ConsoleRendererRecord& state,const ConsoleRendererBindings& api){
    api.removeShortcut(api.context,state.shortcut);
    if(state.luaState){
        api.closeLua(api.context,state.luaState);
        state.luaState=nullptr;
    }
}
void AppendConsoleRendererText(ConsoleRendererRecord& state,const char* text,const ConsoleRendererBindings& api){
    api.appendListText(api.context,state.list,text);
    while(state.list->lines.strings.count>100)api.removeFirstListLine(api.context,state.list);
}
void ShowConsoleRenderer(ConsoleRendererRecord& state,const ConsoleRendererBindings& api){
    if(!static_cast<std::uint8_t>(api.visibility(api.context,state))){
        auto* child=state.handler;
        if(child->parentFC)api.activateChild(api.context,child->parentFC,child);
        api.setWidgetVisible(api.context,state.root,1);
    }
    state.slideDirection=1;
    state.slidePositionBits=state.root->field48;
    auto* focused=api.focusedWidget(api.context);
    if(focused!=state.editor)
        state.previousFocus=api.focusedWidget(api.context);
    api.setFocusedWidget(api.context,state.editor);
    api.visibility(api.context,state); // observed final virtual call, even though its result is discarded
}
void HideConsoleRenderer(ConsoleRendererRecord& state,const ConsoleRendererBindings& api){
    if(!static_cast<std::uint8_t>(api.visibility(api.context,state)))return;
    state.slideDirection=-1;
    state.slidePositionBits=state.root->field48;
    api.setFocusedWidget(api.context,state.previousFocus);
}
bool IsConsoleRendererVisible(const ConsoleRendererRecord& state){return state.root && !(state.root->flagsF8&1);}
float ConsoleRendererHeight(const ConsoleRendererRecord& state){return state.root?state.root->field50:0.0f;}
void ExportConsoleRendererLines(ConsoleRendererRecord& state,console::ConsoleStringArray& output,const ConsoleRendererBindings& api){
    // The list object is captured before any release/allocation callback.
    auto* list=state.list;
    for(std::int32_t index=0;index<output.strings.count;++index){
        auto& string=reinterpret_cast<console::ConsoleStoredString*>(output.strings.data)[index];
        if(string.bytes.data)string.allocator->release(string.allocator->context,string.bytes.data);
    }
    output.strings.count=0;
    std::int32_t count=list->lines.strings.count;
    if(count>output.strings.capacity){
        auto& allocator=*output.allocator;
        auto* old=output.strings.data;
        const auto fits=api.allocationHasCapacity(api.context,allocator,old,std::uint32_t(count)*16);
        auto size=allocator.getSize(allocator.context,old);
        if(!static_cast<std::uint8_t>(fits)){
            auto& nextAllocator=*output.allocator;
            auto* next=static_cast<unsigned char*>(nextAllocator.allocate(nextAllocator.context,std::uint32_t(list->lines.strings.count)*16));
            size=nextAllocator.getSize(nextAllocator.context,next);
            if(!next)return;
            output.allocator->release(output.allocator->context,output.strings.data);
            output.strings.data=next;
        }
        output.strings.capacity=static_cast<std::int32_t>(size>>4);
        count=list->lines.strings.count;
    }
    for(std::int32_t index=0;index<count;++index){
        auto* destination=reinterpret_cast<console::ConsoleStoredString*>(output.strings.data)+index;
        if(destination){
            auto* source=reinterpret_cast<console::ConsoleStoredString*>(list->lines.strings.data)+index;
            auto* allocator=source->allocator;
            destination->allocator=allocator;
            destination->bytes.count=0;
            destination->bytes.capacity=0;
            auto sourceCount=source->bytes.count;
            unsigned char* bytes=nullptr;
            std::uint32_t size=0;
            if(sourceCount){
                bytes=static_cast<unsigned char*>(allocator->allocate(allocator->context,std::uint32_t(sourceCount)));
                size=allocator->getSize(allocator->context,bytes);
                destination->bytes.data=bytes;
            }else destination->bytes.data=nullptr;
            if(!sourceCount || bytes){
                const auto copyCount=source->bytes.count;
                destination->bytes.count=copyCount;
                destination->bytes.capacity=static_cast<std::int32_t>(size);
                if(copyCount)std::memcpy(bytes,source->bytes.data,std::size_t(copyCount));
            }
            count=list->lines.strings.count;
        }
    }
    output.strings.count=count;
}
void ImportConsoleRendererLines(ConsoleRendererRecord& state,console::ConsoleStringArray& lines,const ConsoleRendererBindings& api){
    api.replaceListLines(api.context,state.list,lines);
}
}
