#include "RecoveredLegacyParser.h"
#include "../recovery/foundation.h"
#include "../recovery/foundation_legacy_numeric.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <limits>
#include <stdexcept>
#include <string_view>

namespace lrc::parsing {
namespace {
constexpr const char* Source="../..\\prog/engine/core\\parser.cpp";
[[noreturn]] void Unsafe(const char* operation) {
    // The original resumes after fatal diagnostics and can then perform a
    // null/out-of-bounds write. The host boundary preserves every preceding
    // state change/diagnostic without performing undefined C++ memory access.
    throw std::runtime_error(operation);
}
ContainerAllocator& Required(ContainerAllocator* p) {
    if(!p)Unsafe("native Parser null allocator boundary");return *p;
}
std::int32_t Append(RawStorage& s,ContainerAllocator& a,const void* source,
        std::int32_t count,std::uint32_t stride) {
    const auto index=s.count;
    if(count<=0)return index;
    if(s.count+count>s.capacity) {
        const auto requested=std::uint32_t((s.count+count+7)/8*8)*stride;
        auto* next=static_cast<unsigned char*>(a.reallocate(a.context,s.data,requested));
        const auto bytes=a.getSize(a.context,next);
        if(!next)return foundation::InsertRecords(s,a,index,count,stride,source,8);
        s.data=next;s.capacity=std::int32_t(bytes/stride);
    }
    if(source)std::memmove(s.data+std::uint32_t(s.count)*stride,source,std::uint32_t(count)*stride);
    s.count+=count;return index;
}
void AppendToken(ParserRecord& p,ParserContext& c,const ParserDialect& d,
        const void* source,std::int32_t count) {
    if(Append(p.token,Required(p.tokenAllocator),source,count,1)<0)ReportNoMemory(p,c,d);
}
void ResizeToken(ParserRecord& p,ParserContext& c,const ParserDialect& d,std::int32_t count) {
    auto& s=p.token;
    if(count>s.capacity) {
        auto& a=Required(p.tokenAllocator);
        auto* next=static_cast<unsigned char*>(a.reallocate(a.context,s.data,std::uint32_t(count)));
        const auto bytes=a.getSize(a.context,next);
        if(next){s.data=next;s.capacity=std::int32_t(bytes);s.count=count;return;}
        ReportNoMemory(p,c,d);
        if(!s.data||s.capacity<count)Unsafe("native Parser token overwrite after allocation failure");
        return;
    }
    s.count=count;
}
void SetRawToken(ParserRecord& p,ParserContext& c,const ParserDialect& d,
        const unsigned char* text,std::int32_t length) {
    ResizeToken(p,c,d,length+1);
    if(!p.token.data)Unsafe("native Parser null token write");
    std::memmove(p.token.data,text,std::uint32_t(length));p.token.data[length]=0;
}
bool Digit(unsigned char b){return b>='0'&&b<='9';}
bool Letter(unsigned char b){return (b>='a'&&b<='z')||(b>='A'&&b<='Z')||b=='_';}
int HexDigit(unsigned char b){return Digit(b)?b-'0':b>='a'&&b<='f'?b-'a'+10:b>='A'&&b<='F'?b-'A'+10:-1;}
std::int32_t ReadWord(const unsigned char* p){std::int32_t result;std::memcpy(&result,p,4);return result;}
std::int32_t SourceWord(const ParserRecord& p,std::int32_t offset){
    if(offset<0||offset>p.input.count-4)Unsafe("native Parser source query outside marker storage");
    return ReadWord(p.input.data+offset);
}
void Marker(unsigned char* p,unsigned char kind,std::int32_t value){p[0]=p[5]=kind;std::memcpy(p+1,&value,4);}

// Shared readable implementation of the duplicated, inlined final half of
// InsertMemory and InsertFile. The surrounding I/O/allocation order is kept.
void MarkInsertedSource(ParserRecord& p,ParserContext& c,const ParserDialect& d,
        std::int32_t bytes,const char* filename) {
    std::int32_t file=-1;
    if(filename) {
        file=Append(p.filenames,Required(p.filenameAllocator),nullptr,1,4);
        if(file<0){ReportNoMemory(p,c,d);Unsafe("native Parser filename slot before array");}
        auto& a=Required(c.temporary);
        auto* name=foundation::DuplicateString(filename,{a.context,a.allocate});
        reinterpret_cast<char**>(p.filenames.data)[file]=name;
        if(!name)ReportNoMemory(p,c,d);
    }
    Marker(p.input.data+p.position,2,file);
    Marker(p.input.data+p.position+bytes+6,3,file);
    auto cursor=p.position+6;
    std::int32_t line=2;
    for(std::int32_t consumed=0;consumed<bytes;++consumed,++cursor) {
        auto b=p.input.data[cursor];
        if(!b)p.input.data[cursor]=' ';
        else if(b=='\r'||b=='\n') {
            if(b=='\r'&&cursor+1<p.input.count&&p.input.data[cursor+1]=='\n'){++cursor;++consumed;}
            if(foundation::InsertRecords(p.input,Required(p.inputAllocator),cursor+1,6,1,nullptr,8)<0){
                ReportNoMemory(p,c,d);Unsafe("native Parser line-marker overwrite after allocation failure");
            }
            Marker(p.input.data+cursor+1,1,line++);cursor+=6;
        }
    }
}
void ReserveSource(ParserRecord& p,ParserContext& c,const ParserDialect& d,std::int32_t bytes) {
    if(p.position>p.input.count)p.position=p.input.count;
    if(p.position<0||bytes>std::numeric_limits<std::int32_t>::max()-12)
        Unsafe("native Parser invalid insertion range");
    if(foundation::InsertRecords(p.input,Required(p.inputAllocator),p.position,bytes+12,1,nullptr,8)<0){
        ReportNoMemory(p,c,d);Unsafe("native Parser source overwrite after allocation failure");
    }
}
std::int32_t AdjustSourceOffset(const ParserRecord& p,std::int32_t offset) {
    if(offset>=p.input.count){
        offset=p.input.count-1;
        if(offset<0)return offset;
        if(!p.input.data[offset]){offset=p.input.count-2;if(offset<0)return offset;}
        const auto b=p.input.data[offset];if(b==1||b==2||b==3)offset-=5;
    }
    return offset;
}
}

const char* ParserClassName(){return "Parser";}
const char* TranslatedStringClassName(){return "TSParser";}
std::int32_t ClassifyTranslatedStringName(const char*,std::int32_t&){return 100;}
std::int32_t RejectUnclassifiedName(const char*,std::int32_t&){return -1;}
const ParserDialect& TranslatedStringDialect(){
    static const ParserDialect d{IsWhitespace,MetadataLength,CommentLength,BracketSymbol,
        ReadLiteral,ReadIdentifier,ClassifyTranslatedStringName,TranslatedStringClassName,ReportError,ReportErrorText};return d;
}
void ReportNoMemory(ParserRecord&,ParserContext& c,const ParserDialect& d){
    c.diagnosticContext(c.context,Source,16);c.fatal(c.context,Diagnostic::OutOfMemory,d.className());
}
void ConstructParser(ParserRecord& p,ParserContext& c){
    p.nativeType=0xA09D60;p.input={};p.inputAllocator=c.temporary;
    p.token={};p.tokenAllocator=c.temporary;
    if(!p.tokenAllocator)p.tokenAllocator=&c.defaultTemporary(c.context);
    p.filenames={};p.filenameAllocator=c.main;
    p.position=p.savedPosition=p.tokenType=0;
    const unsigned char zero=0;
    if(Append(p.input,Required(p.inputAllocator),&zero,1,1)<0){
        auto d=TranslatedStringDialect();d.className=ParserClassName;ReportNoMemory(p,c,d);
    }
}
void DestroyParser(ParserRecord& p,ParserContext& c){
    p.nativeType=0xA09D60;
    for(std::int32_t i=0;i<p.filenames.count;++i){
        auto* filename=reinterpret_cast<char**>(p.filenames.data)[i];
        if(filename){auto& a=Required(c.temporary);a.release(a.context,filename);}
    }
    auto release=[](RawStorage& s,ContainerAllocator* allocator){if(s.data){auto& a=Required(allocator);a.release(a.context,s.data);}};
    release(p.filenames,p.filenameAllocator);release(p.token,p.tokenAllocator);release(p.input,p.inputAllocator);
}
void DeleteParser(ParserRecord& p,ParserContext& c,std::uint32_t flags){
    // 00754C34 contains the same destruction sequence inline. Global free is
    // a separate, already recovered memory-manager operation.
    DestroyParser(p,c);
    if(flags&1){if(!c.globalRelease)Unsafe("Parser deleting destructor requires global allocator");c.globalRelease(c.context,&p);}
}
void DeleteTranslatedStringParser(ParserRecord& p,ParserContext& c,std::uint32_t flags){
    // 006DC624 explicitly calls 00754F84 before the same low-byte flag test.
    DestroyParser(p,c);
    if(flags&1){if(!c.globalRelease)Unsafe("TSParser deleting destructor requires global allocator");c.globalRelease(c.context,&p);}
}
bool IsWhitespace(std::uint32_t v){const auto b=static_cast<unsigned char>(v);return b==' '||b=='\r'||b=='\n'||b=='\t'||!b||b==26;}
std::int32_t MetadataLength(const unsigned char* p){return *p==1||*p==2||*p==3?6:0;}
bool SkipSpaceAndComments(ParserRecord& p,const ParserDialect& d){
    bool changed=false;
    while(p.position<p.input.count){
        auto* text=p.input.data+p.position;
        if(d.whitespace(*text)){++p.position;changed=true;continue;}
        auto n=d.metadataLength(text);if(n<=0)n=d.commentLength(text,d);
        if(n<=0)break;p.position+=n;changed=true;
    }
    return changed;
}
void Backtrack(ParserRecord& p){p.position=p.savedPosition;p.tokenType=0;p.token.count=0;}
std::int32_t NextToken(ParserRecord& p,ParserContext& c,const ParserDialect& d){
    p.savedPosition=p.position;
    if(p.position>=p.input.count){p.token.count=0;return p.tokenType=1;}
    while(SkipSpaceAndComments(p,d))if(p.position>=p.input.count){p.token.count=0;return p.tokenType=1;}
    std::int32_t length=0,detail=d.symbol(p.input.data+p.position,length);
    if(detail>=0){SetRawToken(p,c,d,p.input.data+p.position,length);p.position+=length;p.tokenDetail=detail;return p.tokenType=2;}
    auto type=d.literal(p,c,d,p.input.data+p.position,length,detail);
    if(type){p.position+=length;p.tokenDetail=detail;return p.tokenType=type;}
    type=d.identifier(p,c,d,p.input.data+p.position,length,detail);
    if(type){SetRawToken(p,c,d,p.input.data+p.position,length);p.position+=length;p.tokenDetail=detail;return p.tokenType=type;}
    const auto start=p.position++;
    while(p.position<p.input.count){
        auto* text=p.input.data+p.position;
        if(d.whitespace(*text)||d.commentLength(text,d)>0||d.symbol(text,length)>=0||d.literal(p,c,d,text,length,detail))break;
        ++p.position;
    }
    SetRawToken(p,c,d,p.input.data+start,p.position-start);
    return p.tokenType=d.classifyName(reinterpret_cast<const char*>(p.token.data),p.tokenDetail);
}
bool InsertMemory(ParserRecord& p,ParserContext& c,const ParserDialect& d,const void* source,std::int32_t bytes,const char* filename){
    if(bytes<=0)return true;
    ReserveSource(p,c,d,bytes);std::memmove(p.input.data+p.position+6,source,std::uint32_t(bytes));
    MarkInsertedSource(p,c,d,bytes,filename);return true;
}
bool InsertFile(ParserRecord& p,ParserContext& c,const ParserDialect& d,ParserFileInput file,void* handle,const char* filename){
    const auto bytes=file.size(file.context,handle);
    if(bytes<0)return false;if(!bytes)return true;
    ReserveSource(p,c,d,bytes);
    if(file.read(file.context,handle,p.input.data+p.position+6,bytes)!=bytes){
        const auto inserted=bytes+12,tail=p.input.count-p.position-inserted;
        if(tail>0)std::memmove(p.input.data+p.position,p.input.data+p.position+inserted,std::uint32_t(tail));
        p.input.count-=inserted;return false;
    }
    MarkInsertedSource(p,c,d,bytes,filename);return true;
}
std::int32_t CopySourceRange(const ParserRecord& p,const ParserDialect& d,std::int32_t start,std::int32_t end,void* destination){
    if(start>=p.input.count)start=p.input.count-1;if(end>p.input.count)end=p.input.count;if(start<0)start=0;
    auto* output=static_cast<unsigned char*>(destination);std::int32_t copied=0;
    while(start<end){auto n=d.metadataLength(p.input.data+start);if(n>0)start+=n;else{if(output)*output++=p.input.data[start];++start;++copied;}}
    return copied;
}
std::int32_t SourceLine(const ParserRecord& p,std::int32_t offset){
    offset=AdjustSourceOffset(p,offset);if(offset<0)return 0;
    const auto* data=p.input.data;
    if(data[offset]==1)return SourceWord(p,offset+1);if(data[offset]==2)return 1;
    std::int32_t depth=1;
    for(--offset;offset>=0;--offset){
        if(data[offset]==1){if(depth<=1)return SourceWord(p,offset-4);offset-=5;}
        else if(data[offset]==3){++depth;offset-=5;}
        else if(data[offset]==2){if(--depth<=0)return 1;offset-=5;}
    }
    return 0;
}
std::int32_t SourceFileIndex(const ParserRecord& p,std::int32_t offset){
    offset=AdjustSourceOffset(p,offset);if(offset<0)return -1;
    const auto* data=p.input.data;if(data[offset]==2)return SourceWord(p,offset+1);
    std::int32_t depth=1;
    for(--offset;offset>=0;--offset){
        if(data[offset]==1)offset-=5;
        else if(data[offset]==3){++depth;offset-=5;}
        else if(data[offset]==2){offset-=5;if(--depth<=0)return SourceWord(p,offset+1);}
    }
    return -1;
}
std::int32_t CommentLength(const unsigned char* text,const ParserDialect& d){
    if(!*text||text[0]!='/')return 0;
    auto* cursor=text+2;
    if(text[1]=='/'){
        while(*cursor&&*cursor!='\r'&&*cursor!='\n'){const auto n=d.metadataLength(cursor);cursor+=n>0?n:1;}
        return std::int32_t(cursor-text);
    }
    if(text[1]!='*')return 0;
    std::int32_t depth=1;
    while(*cursor){
        const auto n=d.metadataLength(cursor);if(n>0){cursor+=n;continue;}
        if(!cursor[1]){++cursor;break;}
        if(cursor[0]=='/'&&cursor[1]=='*'){++depth;cursor+=2;}
        else if(cursor[0]=='*'&&cursor[1]=='/'){cursor+=2;if(!--depth)break;}
        else ++cursor;
    }
    return std::int32_t(cursor-text);
}
std::int32_t BracketSymbol(const unsigned char* text,std::int32_t& length){
    switch(*text){case '{':length=1;return 0;case '}':length=1;return 1;case '(':length=1;return 2;
        case ')':length=1;return 3;case '[':length=1;return 4;case ']':length=1;return 5;default:return -1;}
}
std::int32_t ReadLiteral(ParserRecord& p,ParserContext& c,const ParserDialect& d,
        const unsigned char* text,std::int32_t& length,std::int32_t& detail){
    const unsigned char zero=0;
    if(Digit(*text)||*text=='+'||*text=='-'||*text=='.'){
        auto* cursor=text;const bool negative=*cursor=='-';if(*cursor=='+'||negative)++cursor;
        if(cursor[0]=='0'&&(cursor[1]=='x'||cursor[1]=='X')){
            const auto* first=cursor;cursor+=2;
            std::uint32_t value=0;bool overflow=false;int digit;
            while((digit=HexDigit(*cursor))>=0){if(value>0x0FFFFFFFu)overflow=true;value=value*16+std::uint32_t(digit);++cursor;}
            p.integer=std::int32_t(overflow?0xFFFFFFFFu:value);
            if(cursor==first+2){p.integer=0;return 0;}
            if(negative)p.integer=std::int32_t(0u-std::uint32_t(p.integer));
            p.real=static_cast<float>(p.integer);detail=0;length=std::int32_t(cursor-text);
        }else{
            bool digits=false;
            while(Digit(*cursor)){++cursor;digits=true;}
            if(*cursor=='.'){++cursor;while(Digit(*cursor)){++cursor;digits=true;}}
            if(!digits){p.real=0;return 0;}
            if(*cursor=='e'||*cursor=='E'||*cursor=='d'||*cursor=='D'){
                auto* exponent=cursor+1;if(*exponent=='+'||*exponent=='-')++exponent;
                if(Digit(*exponent)){do{++exponent;}while(Digit(*exponent));cursor=exponent;}
            }
            length=std::int32_t(cursor-text);
            std::string decimal(reinterpret_cast<const char*>(text),std::size_t(length));
            for(char& ch:decimal)if(ch=='d'||ch=='D')ch='e';
            p.real=foundation::detail::LegacyScalarReal(decimal);
            p.integer=(!std::isfinite(p.real)||p.real>=2147483648.0f||p.real<-2147483648.0f)?
                std::numeric_limits<std::int32_t>::min():static_cast<std::int32_t>(p.real);
            detail=std::isnan(p.real)||static_cast<double>(p.integer)==static_cast<double>(p.real)?0:1;
        }
        p.token.count=0;AppendToken(p,c,d,text,length);AppendToken(p,c,d,&zero,1);return 4;
    }
    if(*text!='"')return 0;
    p.token.count=0;auto* cursor=text+1;
    while(*cursor&&*cursor!='"'){
        unsigned char decoded=*cursor++;
        if(decoded=='~'){
            switch(*cursor){case '"':decoded='"';++cursor;break;case '~':decoded='~';++cursor;break;
                case 'r':decoded='\r';++cursor;break;case 'n':decoded='\n';++cursor;break;case 't':decoded='\t';++cursor;break;default:break;}
        }
        AppendToken(p,c,d,&decoded,1);
    }
    if(*cursor!='"'){c.diagnosticContext(c.context,Source,301);c.fatal(c.context,Diagnostic::UnclosedQuote,d.className());}
    AppendToken(p,c,d,&zero,1);length=std::int32_t(cursor-text)+1;detail=p.token.count>0?p.token.count-1:0;return 3;
}
std::int32_t ReadIdentifier(ParserRecord& p,ParserContext& c,const ParserDialect& d,
        const unsigned char* text,std::int32_t& length,std::int32_t& detail){
    if(!Letter(*text))return 0;
    std::int32_t size=1;while(Letter(text[size])||Digit(text[size]))++size;
    auto* selected=c.temporary;if(!selected)selected=&c.defaultTemporary(c.context);
    auto& a=Required(selected);
    auto* temp=static_cast<char*>(a.reallocate(a.context,nullptr,std::uint32_t(size+1)));
    a.getSize(a.context,temp);
    if(!temp){ReportNoMemory(p,c,d);Unsafe("native Parser identifier write after allocation failure");}
    std::memmove(temp,text,std::uint32_t(size));temp[size]=0;
    const auto result=d.classifyName(temp,detail);if(result>=0)length=size;
    a.release(a.context,temp);return result>=0?result:0;
}
void ReportError(ParserRecord& p,ParserContext& c,const ParserDialect& d,const char* message){
    Backtrack(p);SkipSpaceAndComments(p,d);
    const auto line=SourceLine(p,p.position),file=SourceFileIndex(p,p.position);
    const char* className=d.className();
    const char* filename=file>=0&&file<p.filenames.count?reinterpret_cast<char**>(p.filenames.data)[file]:"<unknown>";
    if(!message)message="syntax error";
    foundation::StringBuffer output(Required(c.temporary));output.Assign(nullptr);
    if(output.Storage().data){
        if(!c.format)Unsafe("Parser error formatter requires explicit workspace");
        foundation::StringPrintf(output,*c.format,1024,"%s: %s\nin line %d in file \"%s\" at words:\n  ",className,message,line,filename);
    }
    auto end=p.position;
    while(end<p.input.count){
        const auto* text=p.input.data+end;
        if(*text=='\r'||*text=='\n'||d.metadataLength(text)>0)break;
        ++end;
    }
    output.AppendBytes(reinterpret_cast<const char*>(p.input.data+p.position),end-p.position);
    d.reportText(c,output.CStr());
}
float ReadReal(ParserRecord& p,ParserContext& c,const ParserDialect& d){
    if(NextToken(p,c,d)!=4)d.error(p,c,d,"number expected");
    return p.real;
}
std::int32_t ReadInteger(ParserRecord& p,ParserContext& c,const ParserDialect& d){
    if(NextToken(p,c,d)!=4)d.error(p,c,d,"integer number expected");
    if(p.tokenDetail!=0)d.error(p,c,d,"integer number expected");
    return p.integer;
}
void SkipCurlyBlock(ParserRecord& p,ParserContext& c,const ParserDialect& d){
    NextToken(p,c,d);
    if(p.tokenType!=2||p.tokenDetail!=0){Backtrack(p);return;}
    std::int32_t depth=1;
    while(NextToken(p,c,d)!=1){
        if(p.tokenType!=2)continue;
        if(p.tokenDetail==0)++depth;
        else if(p.tokenDetail==1&&--depth<=0)break;
    }
}
void ReportErrorText(ParserContext& c,const char* message){
    c.diagnosticContext(c.context,Source,217);c.fatal(c.context,Diagnostic::FormattedError,message);
}
}
