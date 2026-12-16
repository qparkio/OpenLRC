#include "foundation_string_format.h"
#include <algorithm>
#include <cstdarg>
#include <cstring>
#include <limits>
#include <stdexcept>
#include <string>

namespace lrc::foundation {
static_assert(sizeof(void*)==4,"native printf argument view requires Win32");
namespace {
std::int32_t Signed(std::uint32_t v){std::int32_t out;std::memcpy(&out,&v,4);return out;}
std::int64_t Signed(std::uint64_t v){std::int64_t out;std::memcpy(&out,&v,8);return out;}
std::string Digits(std::uint64_t value,unsigned base,bool upper=false){
    const char* alphabet=upper?"0123456789ABCDEF":"0123456789abcdef";
    std::string result;do {result.push_back(alphabet[value%base]);value/=base;}while(value);
    std::reverse(result.begin(),result.end());return result;
}
void SaveNumber(FormatWorkspace& workspace,const std::string& bytes){
    if(bytes.size()>=workspace.number.size())throw std::length_error("native formatter scratch overflow");
    std::memcpy(workspace.number.data(),bytes.data(),bytes.size());workspace.number[bytes.size()]=0;
}
std::string Fixed(const detail::LegacyDecimalDigits& converted,bool alternate){
    auto* digits=converted.bytes.data();const int point=converted.decimalPoint;std::string out;
    if(point<=0){
        out+='0';if(*digits || point<0 || alternate)out+='.';
        out.append(static_cast<std::size_t>(-point),'0');out+=digits;
    }else{
        for(int i=0;i<point && *digits;++i)out+=*digits++;
        if(*digits || alternate)out+='.';out+=digits;
    }
    return out;
}
std::string Scientific(const detail::LegacyDecimalDigits& converted,bool alternate,char letter){
    const auto* digits=converted.bytes.data();int point=converted.decimalPoint;
    std::string out(1,*digits);++digits;
    if(*digits || alternate)out+='.';
    if(!*digits && converted.bytes[0]=='0')point=1;
    out+=digits;out+=letter;const int exponent=point-1;
    out+=exponent<0?'-':'+';auto magnitude=Digits(static_cast<unsigned>(exponent<0?-exponent:exponent),10);
    if(magnitude.size()<3)out.append(3-magnitude.size(),'0');out+=magnitude;return out;
}
}
std::uint32_t FormatArguments32::Word(){
    next=reinterpret_cast<const unsigned char*>((reinterpret_cast<std::uintptr_t>(next)+3)&~std::uintptr_t(3));
    std::uint32_t value;std::memcpy(&value,next,4);next+=4;return value;
}
std::uint64_t FormatArguments32::Wide(){const auto low=Word();const auto high=Word();return low|(std::uint64_t(high)<<32);}
std::int32_t FormatTo(FormatSink sink,const char* format,FormatArguments32 arguments,FormatWorkspace& workspace){
    if(!format)throw std::invalid_argument("native printf requires a format string");
    std::int32_t total=0,stop=0;
    auto write=[&](const char* bytes,std::int32_t count){
        const auto n=sink.write(sink.context,bytes,count);if(n<0){stop=n;return false;}
        total+=n;stop=total;return n>=count;
    };
    auto repeat=[&](unsigned char c,std::int32_t count){
        const auto n=sink.repeat(sink.context,c,count);if(n<0){stop=n;return false;}
        total+=n;stop=total;return n>=count;
    };
    while(*format){
        const char* literal=format;while(*format && *format!='%')++format;
        if(format!=literal && !write(literal,static_cast<std::int32_t>(format-literal)))return stop;
        if(!*format)break;
        ++format;bool space=false,plus=false,left=false,zero=false,alternate=false;
        for(;;){
            if(*format==' ')space=true;else if(*format=='+')plus=true;else if(*format=='-')left=true;
            else if(*format=='0')zero=true;else if(*format=='#')alternate=true;else break;++format;
        }
        if(!*format)break;
        std::int32_t width=0,precision=-1;
        if(*format=='*'){
            width=Signed(arguments.Word());++format;if(width<0){width=Signed(0u-static_cast<std::uint32_t>(width));left=true;}
        }else{
            std::uint32_t word=0;while(*format>='0' && *format<='9')word=word*10+static_cast<unsigned>(*format++-'0');width=Signed(word);
        }
        if(*format=='.'){
            ++format;if(*format=='*'){precision=Signed(arguments.Word());++format;}
            else{std::uint32_t word=0;while(*format>='0' && *format<='9')word=word*10+static_cast<unsigned>(*format++-'0');precision=Signed(word);}
        }
        if(!*format)break;
        char modifier=0;
        if(*format=='h' || *format=='l' || *format=='L')modifier=*format++;
        else if(*format=='I' && format[1]=='6' && format[2]=='4'){modifier='i';format+=3;}
        if(!*format)break;
        const char type=*format;unsigned char padding=zero&&!left?'0':' ';
        int length=0,bodyLength=0,zeros=0;char sign=0;const char* body=workspace.number.data();
        bool signedInteger=false,unsignedInteger=false,floating=false,hexadecimal=false;
        auto unsignedArgument=[&](){const auto value=modifier=='i'?arguments.Wide():arguments.Word();return modifier=='h'?std::uint64_t(static_cast<std::uint16_t>(value)):value;};
        if(type=='n'){
            const auto address=arguments.Word();if(address){
                auto* pointer=reinterpret_cast<void*>(static_cast<std::uintptr_t>(address));
                if(modifier=='h'){const auto value=static_cast<std::int16_t>(total);std::memcpy(pointer,&value,2);}
                else if(modifier=='i'){const auto value=std::int64_t(total);std::memcpy(pointer,&value,8);}
                else std::memcpy(pointer,&total,4);
            }
            ++format;continue;
        }else if(type=='s'){
            body=reinterpret_cast<const char*>(static_cast<std::uintptr_t>(arguments.Word()));if(!body)body="(null)";
            length=static_cast<int>(std::strlen(body));if(precision>=0 && precision<length)length=precision;
        }else if(type=='c'){
            workspace.number[0]=static_cast<char>(arguments.Word());length=1;
        }else if(type=='%'){body=format;length=1;}
        else if(type=='d' || type=='i'){
            signedInteger=true;if(precision>=0)padding=' ';
            std::int64_t value;
            if(modifier=='i')value=Signed(arguments.Wide());
            else{const auto word=arguments.Word();value=modifier=='h'?static_cast<std::int16_t>(word):Signed(word);}
            const auto magnitude=value<0?0ull-static_cast<std::uint64_t>(value):static_cast<std::uint64_t>(value);
            sign=value<0?'-':plus?'+':space?' ':0;
            auto digits=Digits(magnitude,10);
            // _i64toa receives the negated signed value: INT64_MIN still has
            // its sign bit and therefore produces a second minus itself.
            if(magnitude==0x8000000000000000ull)digits.insert(digits.begin(),'-');
            SaveNumber(workspace,std::string(1,sign)+digits);
            bodyLength=magnitude==0 && precision==0?0:static_cast<int>(digits.size());
            int digitsWidth=bodyLength;
            if(bodyLength<precision){zeros=precision-bodyLength;digitsWidth=precision;}
            else if(padding=='0'){zeros=width-bodyLength-(sign?1:0);if(zeros>0)digitsWidth+=zeros;}
            length=digitsWidth+(sign?1:0);
        }else if(type=='u' || type=='o' || type=='x' || type=='X' || type=='p'){
            unsignedInteger=true;hexadecimal=type=='x' || type=='X';
            if(precision>=0 || type=='p')padding=' ';
            const auto value=type=='p'?std::uint64_t(arguments.Word()):unsignedArgument();
            const unsigned base=type=='o'?8:type=='u'?10:16;
            const auto digits=Digits(value,base,type=='X' || type=='p');SaveNumber(workspace,digits);
            bodyLength=value==0 && precision==0 && type!='p'?0:static_cast<int>(digits.size());
            if(hexadecimal && value==0 && precision==0)alternate=false;
            if(type=='p'){zeros=std::max(0,8-bodyLength);length=std::max(8,bodyLength);}
            else{
                if(type=='o' && alternate && precision<=bodyLength)precision=bodyLength+1;
                if(bodyLength<precision){zeros=precision-bodyLength;length=precision;}
                else{length=bodyLength;if(padding=='0'){zeros=width-bodyLength-(hexadecimal&&alternate?2:0);if(zeros>0)length+=zeros;}}
                if(hexadecimal && alternate)length+=2;
            }
        }else if(type=='e' || type=='E' || type=='f' || type=='g' || type=='G'){
            floating=true;if(precision<0)precision=6;
            auto bits=arguments.Wide();if((bits&0x7ff0000000000000ull)==0x7ff0000000000000ull && (bits&0xfffffffffffffull))bits|=0x8000000000000ull;
            double value;std::memcpy(&value,&bits,8);
            detail::LegacyConvertDecimal(value,(type=='e'||type=='E')?precision+1:precision,type=='f',workspace.decimal);
            sign=workspace.decimal.negative?'-':plus?'+':space?' ':0;
            std::string digits;
            if(type=='e' || type=='E')digits=Scientific(workspace.decimal,alternate,type);
            else if(type=='f')digits=Fixed(workspace.decimal,alternate);
            else if(workspace.decimal.decimalPoint-1 < -4 || precision<=workspace.decimal.decimalPoint-1)
                digits=Scientific(workspace.decimal,alternate,type=='G'?'E':'e');
            else{
                digits=Fixed(workspace.decimal,alternate);
                // Native g/G writes the untrimmed digits first, then places
                // only the final terminator. Removed trailing bytes survive.
                if(digits.size()>=workspace.number.size())throw std::length_error("native formatter scratch overflow");
                std::memcpy(workspace.number.data(),digits.data(),digits.size());
                if(!alternate){while(!digits.empty() && digits.back()=='0')digits.pop_back();if(!digits.empty() && digits.back()=='.')digits.pop_back();}
            }
            SaveNumber(workspace,digits);bodyLength=static_cast<int>(digits.size());length=bodyLength;
            if(padding=='0'){zeros=width-bodyLength-(sign?1:0);if(zeros>0)length+=zeros;}
            if(sign)++length;
        }else continue; // unknown specifier becomes ordinary text on the next scan
        if(length<width && !left && !repeat(padding,width-length))return stop;
        if(length>0){
            if(floating){
                if(sign && !write(&sign,1))return stop;
                if(zeros>0 && !repeat('0',zeros))return stop;
                if(!write(workspace.number.data(),bodyLength))return stop;
            }else if(signedInteger){
                if(zeros>0){
                    if(workspace.number[0] && !write(workspace.number.data(),1))return stop;
                    if(!repeat('0',zeros) || !write(workspace.number.data()+1,bodyLength))return stop;
                }else if(!write(workspace.number.data()+(workspace.number[0]?0:1),length))return stop;
            }else if(unsignedInteger){
                if(hexadecimal && alternate && !write(type=='x'?"0x":"0X",2))return stop;
                if(zeros>0 && !repeat('0',zeros))return stop;
                if(!write(workspace.number.data(),bodyLength))return stop;
            }else if(!write(body,length))return stop;
        }
        ++format;
        if(left && length<width && !repeat(' ',width-length))return stop;
    }
    return total;
}
void StringFormatOutput::RollBack(){
    if(!inserted_)return;auto& storage=text_.storage_;
    const auto remaining=storage.count-(start_+inserted_);
    if(remaining>0)std::memmove(storage.data+start_,storage.data+start_+inserted_,remaining);
    storage.count-=inserted_;
}
std::int32_t StringFormatOutput::Write(const char* bytes,std::int32_t count){
    if(InsertRecords(text_.storage_,text_.allocator_,position_,count,1,bytes,1024)<0){RollBack();return -1;}
    position_+=count;inserted_+=count;return count;
}
std::int32_t StringFormatOutput::Repeat(unsigned char c,std::int32_t count){
    if(InsertRecords(text_.storage_,text_.allocator_,position_,count,1,nullptr,1024)<0){RollBack();return -1;}
    if(count>0)std::memset(text_.storage_.data+position_,c,count);
    position_+=count;inserted_+=count;return count;
}
FormatSink StringFormatOutput::Sink() noexcept {
    return {this,[](void* self,const char* bytes,std::int32_t n){return static_cast<StringFormatOutput*>(self)->Write(bytes,n);},
        [](void* self,unsigned char c,std::int32_t n){return static_cast<StringFormatOutput*>(self)->Repeat(c,n);}};
}
std::int32_t VStringPrintf(StringBuffer& text,FormatWorkspace& workspace,int,const char* format,FormatArguments32 arguments){
    text.Assign(nullptr);if(text.Storage().count==0)return -1;
    StringFormatOutput output(text,0);return FormatTo(output.Sink(),format,arguments,workspace);
}
std::int32_t VStringInsertPrintf(StringBuffer& text,FormatWorkspace& workspace,std::int32_t position,int,const char* format,FormatArguments32 arguments){
    if(text.Storage().count==0){text.Assign(nullptr);if(text.Storage().count==0)return -1;}
    StringFormatOutput output(text,position);return FormatTo(output.Sink(),format,arguments,workspace);
}
std::int32_t VStringAppendPrintf(StringBuffer& text,FormatWorkspace& workspace,int size,const char* format,FormatArguments32 arguments){
    return VStringInsertPrintf(text,workspace,text.Length(),size,format,arguments);
}
std::int32_t StringPrintf(StringBuffer& text,FormatWorkspace& workspace,int size,const char* format,...){
    va_list args;va_start(args,format);const auto result=VStringPrintf(text,workspace,size,format,{reinterpret_cast<const unsigned char*>(args)});va_end(args);return result;
}
std::int32_t StringAppendPrintf(StringBuffer& text,FormatWorkspace& workspace,int size,const char* format,...){
    va_list args;va_start(args,format);const auto result=VStringAppendPrintf(text,workspace,size,format,{reinterpret_cast<const unsigned char*>(args)});va_end(args);return result;
}
}
