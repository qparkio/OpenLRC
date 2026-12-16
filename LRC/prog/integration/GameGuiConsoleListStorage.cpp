#include "GameGuiConsoleList.h"
#include "gui/GuiTextArithmetic.h"
#include <algorithm>
#include <climits>
#include <cstring>
#include <limits>
#include <stdexcept>

namespace lrc::game {
namespace {
using Stored=console::ConsoleStoredString;
Stored* lineData(console::ConsoleStringArray& lines) {
    return reinterpret_cast<Stored*>(lines.strings.data);
}
void releaseLine(Stored& line) {
    if(line.bytes.data)line.allocator->release(line.allocator->context,line.bytes.data);
    line.bytes={};
}
void reserveLines(console::ConsoleStringArray& lines,std::int32_t count) {
    if(count<=lines.strings.capacity)return;
    if(count<0||count>INT32_MAX/static_cast<int>(sizeof(Stored)))throw std::length_error("GuiConsoleList capacity overflow");
    //Native Tab<String> grows by eight entries. Its real allocator result is
    //used; the low-byte capacity predicate is never reinterpreted as a pointer.
    const auto wanted=std::max(count,lines.strings.capacity+8);
    auto& allocator=*lines.allocator;
    auto* next=static_cast<unsigned char*>(allocator.reallocate(allocator.context,
        lines.strings.data,static_cast<std::uint32_t>(wanted)*sizeof(Stored)));
    if(!next)throw std::bad_alloc();
    lines.strings.data=next;
    lines.strings.capacity=static_cast<std::int32_t>(allocator.getSize(allocator.context,next)/sizeof(Stored));
    if(lines.strings.capacity<count)throw std::logic_error("GuiConsoleList allocator returned undersized storage");
}
void appendBytes(Stored& line,const char* text,std::size_t length) {
    const auto old=line.bytes.count>0?line.bytes.count-1:0;
    if(length>static_cast<std::size_t>(INT32_MAX-1-old))throw std::length_error("GuiConsoleList line overflow");
    const auto count=old+static_cast<std::int32_t>(length)+1;
    auto& allocator=*line.allocator;
    auto* next=static_cast<unsigned char*>(allocator.reallocate(allocator.context,line.bytes.data,count));
    if(!next)throw std::bad_alloc();
    line.bytes.data=next;line.bytes.capacity=static_cast<std::int32_t>(allocator.getSize(allocator.context,next));
    if(length)std::memcpy(next+old,text,length);
    next[count-1]=0;line.bytes.count=count;
}
void pushLine(console::ConsoleStringArray& lines,foundation::ContainerAllocator& strings,
    const char* text,std::size_t length) {
    reserveLines(lines,lines.strings.count+1);
    Stored line{};line.allocator=&strings;
    try {appendBytes(line,text,length);lineData(lines)[lines.strings.count++]=line;}
    catch(...){releaseLine(line);throw;}
}
}
void AppendGameGuiConsoleText(NativeGameGuiConsoleListRecord& record,
    foundation::ContainerAllocator*& strings,const char* text) {
    //Preserve00610f24's streaming behavior, including the first-newline state
    //when the list initially has no lines. Literal bytes replace its unsafe
    //snprintf(segment-as-format); '%' in command output remains ordinary text.
    bool first=true;
    if(text) {
        const char* segment=text;
        for(const char* scan=text;*scan;++scan)if(*scan=='\n') {
            const auto length=static_cast<std::size_t>(scan-segment);
            if(first&&record.lines.strings.count) {
                first=false;appendBytes(lineData(record.lines)[record.lines.strings.count-1],segment,length);
            } else pushLine(record.lines,*strings,segment,length);
            segment=scan+1;
        }
        const auto length=std::strlen(segment);
        if(first&&record.lines.strings.count)
            appendBytes(lineData(record.lines)[record.lines.strings.count-1],segment,length);
        else pushLine(record.lines,*strings,segment,length);
    }
    record.scroll=0;record.dirty=1;
}
void RemoveFirstGameGuiConsoleLine(NativeGameGuiConsoleListRecord& record) {
    auto& lines=record.lines;if(!lines.strings.count)return;
    auto* data=lineData(lines);releaseLine(data[0]);
    if(--lines.strings.count)std::memmove(data,data+1,static_cast<std::size_t>(lines.strings.count)*sizeof(Stored));
    record.dirty=1;
}
void ClearGameGuiConsoleLines(NativeGameGuiConsoleListRecord& record) {
    auto& lines=record.lines;
    for(std::int32_t i=0;i<lines.strings.count;++i)releaseLine(lineData(lines)[i]);
    if(lines.strings.data)lines.allocator->release(lines.allocator->context,lines.strings.data);
    lines.strings={};record.dirty=1; //0061161c does not reset scroll
}
void ReplaceGameGuiConsoleLines(NativeGameGuiConsoleListRecord& record,
    const console::ConsoleStringArray& source) {
    if(&source==&record.lines)return;
    console::ConsoleStringArray replacement{};replacement.allocator=record.lines.allocator;
    try {
        reserveLines(replacement,source.strings.count);
        auto* data=reinterpret_cast<const Stored*>(source.strings.data);
        for(std::int32_t i=0;i<source.strings.count;++i) {
            Stored value{};value.allocator=data[i].allocator;
            const auto count=data[i].bytes.count;
            if(count) {
                auto& allocator=*value.allocator;
                value.bytes.data=static_cast<unsigned char*>(allocator.allocate(allocator.context,count));
                if(!value.bytes.data)throw std::bad_alloc();
                value.bytes.capacity=static_cast<std::int32_t>(allocator.getSize(allocator.context,value.bytes.data));
                value.bytes.count=count;std::memcpy(value.bytes.data,data[i].bytes.data,count);
            }
            lineData(replacement)[replacement.strings.count++]=value;
        }
    } catch(...) {
        for(std::int32_t i=0;i<replacement.strings.count;++i)releaseLine(lineData(replacement)[i]);
        if(replacement.strings.data)replacement.allocator->release(replacement.allocator->context,replacement.strings.data);
        throw;
    }
    ClearGameGuiConsoleLines(record);record.lines=replacement;record.scroll=0;record.dirty=1;
}
void ScrollGameGuiConsoleLines(NativeGameGuiConsoleListRecord& record,float delta) {
    if(delta!=0){record.scroll+=delta;record.dirty=1;}
}
void RecalculateGameGuiConsoleScroll(NativeGameGuiConsoleListRecord& record,float lineHeight) {
    namespace math=gui::text_arithmetic;
    if(!record.dirty)return;
    record.dirty=0;record.totalHeight=0;
    if(record.lines.strings.count)
        record.totalHeight=math::Store(math::Subtract(math::Multiply(
            math::AddMemory(math::Load(lineHeight),record.textSpacing),math::FromInteger(record.lines.strings.count)),
            math::Load(record.textSpacing)));
    const auto viewport=math::AddMemory(math::Multiply(math::Load(record.borderY),math::Load(-2.f)),record.node.geometry.rectangle.height);
    if(math::LessOrUnordered(math::Load(record.totalHeight),viewport)){record.scroll=0;return;}
    auto scroll=math::Load(record.scroll);
    if(math::Greater(math::Add(viewport,scroll),math::Load(record.totalHeight)))scroll=math::Subtract(math::Load(record.totalHeight),viewport);
    if(math::Greater(math::Load(0),scroll))scroll=math::Load(0);record.scroll=math::Store(scroll);
}
}
