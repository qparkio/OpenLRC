#include "StdGuiTextEditRenderer.h"
#include "GuiTextArithmetic.h"
#include <cstring>
#include <stdexcept>
namespace lrc::gui {
namespace a=text_arithmetic;
namespace {
float Sum(float x,float y){return a::Store(a::Add(a::Load(x),a::Load(y)));}
float Difference(float x,float y){return a::Store(a::Subtract(a::Load(x),a::Load(y)));}
float FloorExtended(a::Extended value) {
    unsigned short saved,down;float result;
    __asm fnstcw saved
    down=static_cast<unsigned short>((saved&~0x0c00u)|0x0400u);
    __asm fldcw down
    __asm fld tbyte ptr value
    __asm frndint
    __asm fldcw saved
    __asm fstp result
    return result;
}
}
StdGuiTextEditRenderer::StdGuiTextEditRenderer(foundation::DObjectRegistry& objects,
    GuiTextEditRendererServices& services,std::uint8_t cursor)
    :GuiRendererFactory(objects,0x009ecb20),services_(services),cursor_(cursor) {}
const char* StdGuiTextEditRenderer::ClassName() const {return "StdGuiTextEditRenderer";}
GuiRendererFactory* StdGuiTextEditRenderer::Create(WidgetEventFallbackRecord&){return this;}
void StdGuiTextEditRenderer::Draw(WidgetEventFallbackRecord& widget,events::EventRecord& event,
    WidgetEventFallbackContext& visuals) {
    auto& s=services_;
    if(!s.read||!s.setFirstVisible||!s.dispatchCoordinate||!s.focused||!s.text.drawGlyph||!s.text.submit||
       !s.clipping.flush||!s.clipping.setViewport||!visuals.updateVisual||!visuals.drawVisual)
        throw std::logic_error("TextEdit renderer requires live widget/text/clip/visual services");
    if(!s.clip.allocator||s.clip.rectangles.count<1||!s.clip.rectangles.data||
       !s.drawing.fonts.catalog.data)
        throw std::logic_error("TextEdit renderer requires initialized clip stack and font catalog");
    const auto& r=s.read(s.context,widget);
    if(&r.node!=&widget||r.node.virtualTable!=0x009ecac0)
        throw std::invalid_argument("TextEdit renderer requires validated actual TextEdit record");
    auto visual=[&](void* value,bool update){if(value){
        if(update)visuals.updateVisual(visuals.context,value,widget.metrics,widget.geometry);
        visuals.drawVisual(visuals.context,value,event);}};
    visual(BackVisual(),true);visual(widget.firstVisual,false);
    s.dispatchCoordinate(s.context,r); // native dispatch occurs before font selection
    SelectGuiTextFont(s.drawing.fonts,r.font220,0);
    if(!s.drawing.fonts.selected||s.drawing.fonts.selectedIndex<0||
       s.drawing.fonts.selectedIndex>=s.drawing.fonts.catalog.count)
        throw std::logic_error("TextEdit renderer selected font is unavailable");
    const auto* parent=widget.parent?&widget.parent->geometry.rectangle:nullptr;
    const float borderX=static_cast<float>(EvaluateWidgetHorizontal(r.borderX,widget.metrics,parent));
    const float borderY=static_cast<float>(EvaluateWidgetVertical(r.borderY,widget.metrics,parent));
    const auto& rect=widget.geometry.rectangle;
    GuiTextPoint origin{Sum(rect.x,borderX),Sum(rect.y,borderY)};
    const float width=a::Store(a::Subtract(a::Load(rect.width),a::Multiply(a::Load(borderX),a::Load(2))));
    const float height=a::Store(a::Subtract(a::Load(rect.height),a::Multiply(a::Load(borderY),a::Load(2))));
    // Reject corrupt host storage before native pointer arithmetic; ordinary
    // native states contain a terminating NUL included in text20C.count.
    const auto count=r.text20C.count;
    const char* bytes=count>0?reinterpret_cast<const char*>(r.text20C.data):"";
    if(count<0||(count==0&&(r.firstVisible1AC!=0||r.caret21C!=0))||
       (count>0&&!bytes)||r.firstVisible1AC<0||r.caret21C<0||
       (count>0&&(r.firstVisible1AC>=count||r.caret21C>=count||bytes[count-1]!=0)))
        throw std::invalid_argument("TextEdit renderer text/caret storage is invalid");
    auto font=s.drawing.fonts.selected;
    if(font->font.glyphs.count<256||!font->font.glyphs.data)
        throw std::logic_error("TextEdit renderer needs actual 256-glyph font");
    const auto* glyphs=reinterpret_cast<const fonts::Glyph*>(font->font.glyphs.data);
    // 005CF66C: byte glyph bounds [0,-fontHeight,advance,0], plus scratch flag.
    std::int32_t fontHeight;std::memcpy(&fontHeight,&font->font.metrics[2],4);
    const float glyphTop=a::Store(a::FromInteger(static_cast<std::int32_t>(0u-static_cast<std::uint32_t>(fontHeight))));
    s.measurement.scratchFlags|=1;
    s.measurement.scratch={0,glyphTop,a::Store(a::FromInteger(glyphs[cursor_].advance)),0};
    const auto cursorBounds=s.measurement.scratch;
    std::int32_t first=r.firstVisible1AC;float caretWidth=0;
    auto commit=[&](std::int32_t value){first=value;s.setFirstVisible(s.context,r,value);};
    if(r.caret21C<first){while(r.caret21C<first)first=first>=4?first-4:0;commit(first);}
    if(count>1&&!a::EqualOrUnordered(width,0)) {
        for(;;){
            if(r.caret21C==first)caretWidth=0;
            else {const auto measured=MeasureGuiText(s.measurement,bytes+first,r.caret21C-first);
                caretWidth=Difference(measured.right,measured.left);}
            const auto required=a::Add(a::Subtract(a::Load(cursorBounds.right),a::Load(cursorBounds.left)),a::Load(caretWidth));
            // Native jae exits for available width >= required; unordered continues.
            if(!(a::Compare(a::Load(width),required)&0x0100)||first>=count-2)break;
            const auto next=first+4;
            commit(next<count-1?next:count-2);
        }
    }
    GuiTextRectangle clip{origin.x,origin.y,Sum(origin.x,width),Sum(origin.y,height)};
    NormalizeGuiRectangle(clip,s.clip.swapScratch);
    PushGuiClipRectangle(s.clip,s.clipping,&clip);
    try {
        std::uint32_t color;std::memcpy(&color,r.textColor224.data(),4);SetGuiDrawColor(s.drawing.draw,color);
        origin.y=FloorExtended(a::Add(a::Subtract(a::Load(origin.y),a::Load(borderY)),
            a::Add(a::Load(borderY),a::Multiply(a::Add(a::Load(height),a::Load(r.height22C)),a::Load(0.5f)))));
        if(r.flag1B1){const float extra=a::Store(a::Multiply(a::Subtract(
            a::Subtract(a::Load(width),a::Load(caretWidth)),
            a::Subtract(a::Load(cursorBounds.right),a::Load(cursorBounds.left))),a::Load(0.5f)));
            if(a::Greater(a::Load(extra),a::Load(0)))origin.x=Sum(origin.x,extra);}
        SetGuiTextCursor(s.drawing.cursor,origin);
        DrawGuiText(s.drawing,s.text,bytes+first,count>0?count-1-first:-first);
        if(r.cursorVisible1B0&&s.focused(s.context)==&widget){
            SetGuiTextCursor(s.drawing.cursor,{Sum(origin.x,caretWidth),origin.y});
            DrawGuiSingleCharacter(s.text,cursor_);
        }
    }catch(...){PopGuiClipRectangle(s.clip,s.clipping);throw;}
    PopGuiClipRectangle(s.clip,s.clipping);
    visual(FrontVisual(),true);visual(widget.secondVisual,false);
}
}
