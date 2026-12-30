#include "../include/native_hdr_decoder.h"
#include "../recovery/foundation_legacy_numeric.h"
#include <cmath>
#include <cstring>
#include <string_view>

namespace dagor_native::textures {
namespace {
bool Space(unsigned char c) {return c==' '||(c>='\t'&&c<='\r');}
void SkipSpace(const char*& p) {while(Space(static_cast<unsigned char>(*p)))++p;}
void ReadLine(HdrInput& input,char (&line)[129]) {
    std::int32_t count=0;
    do {
        input.methods->Read(&input,line+count,1);
        if(line[count]=='\r'||line[count]=='\n')break;
        ++count;
    } while(count<127);
    line[count+1]=0; // Deliberately includes the CR/LF byte in the string.
}
bool ScanFloat(const char* text,const char* prefix,float& result) {
    const auto prefixSize=std::strlen(prefix);if(std::strncmp(text,prefix,prefixSize)!=0)return false;
    const char* p=text+prefixSize;SkipSpace(p);const auto* begin=p;
    if(*p=='+'||*p=='-')++p;
    unsigned digits=0;while(*p>='0'&&*p<='9') {++digits;++p;}
    if(*p=='.') {++p;while(*p>='0'&&*p<='9') {++digits;++p;}}
    if(!digits)return false;
    if(*p=='e'||*p=='E') {++p;if(*p=='+'||*p=='-')++p;while(*p>='0'&&*p<='9')++p;}
    result=lrc::foundation::detail::LegacyScannedFloat(std::string_view(begin,static_cast<std::size_t>(p-begin)));return true;
}
bool ScanInteger(const char*& p,std::int32_t& output) {
    SkipSpace(p);bool negative=false;if(*p=='+'||*p=='-') {negative=*p=='-';++p;}
    if(*p<'0'||*p>'9')return false;
    std::uint32_t value=0;do {value=value*10+static_cast<unsigned>(*p-'0');++p;}while(*p>='0'&&*p<='9');
    output=static_cast<std::int32_t>(negative ? 0u-value : value);return true;
}
bool Resolution(const char* p,std::int32_t& width,std::int32_t& height) {
    if(*p++!='-')return false;if(*p++!='Y')return false;
    if(!ScanInteger(p,height))return false;SkipSpace(p);
    if(*p++!='+')return false;if(*p++!='X')return false;
    return ScanInteger(p,width);
}
void Decode(const std::uint8_t* rgbe,float* rgb) {
    if(!rgbe[3]) {rgb[2]=rgb[1]=rgb[0]=0;return;}
    const double scale=std::ldexp(1.0,static_cast<int>(rgbe[3])-136);
    rgb[0]=static_cast<float>(rgbe[0]*scale);rgb[1]=static_cast<float>(rgbe[1]*scale);rgb[2]=static_cast<float>(rgbe[2]*scale);
}
void RawPixels(HdrInput& input,float* output,std::int32_t count) {
    for(std::int32_t i=0;i<count;++i,output+=3) {std::uint8_t value[4];input.methods->Read(&input,value,4);Decode(value,output);}
}
}
std::int32_t ReadRadianceHeader(HdrInput& input,std::int32_t& width,std::int32_t& height,RadianceHeader* info) {
    if(info) {info->valid=0;info->program[0]=0;info->gamma=info->exposure=1;}
    char line[129];ReadLine(input,line);
    if(line[0]=='#'&&line[1]=='?'&&info) {
        info->valid|=1;unsigned n=0;
        while(n<15&&line[n+2]&&!Space(static_cast<unsigned char>(line[n+2]))) {info->program[n]=line[n+2];++n;}
        info->program[n]=0;ReadLine(input,line);
    }
    bool formatFound=false;
    while(line[0]&&line[0]!='\n') {
        if(std::strcmp(line,"FORMAT=32-bit_rle_rgbe\n")==0)formatFound=true;
        else if(info) {
            float value;
            if(ScanFloat(line,"GAMMA=",value)) {info->gamma=value;info->valid|=2;}
            else if(ScanFloat(line,"EXPOSURE=",value)) {info->exposure=value;info->valid|=4;}
        }
        ReadLine(input,line);
    }
    if(!formatFound)return -1;
    ReadLine(input,line);return Resolution(line,width,height) ? 0 : -1;
}
std::int32_t ReadRadiancePixels(HdrInput& input,float* rgb,std::int32_t width,std::int32_t height,const dx9::BufferAllocator& allocator) {
    if(width<8||width>32767) {
        const auto count=static_cast<std::int32_t>(static_cast<std::uint32_t>(width)*static_cast<std::uint32_t>(height));
        RawPixels(input,rgb,count);return 0;
    }
    std::uint8_t* scanline=nullptr;
    struct LineOwner {
        const dx9::BufferAllocator& allocator;
        std::uint8_t*& line;
        ~LineOwner() { if (line) allocator.release(allocator.context, line); }
    } owner{allocator,scanline};
    for(auto remaining=height;remaining>0;--remaining) {
        std::uint8_t marker[4];input.methods->Read(&input,marker,4);
        if(marker[0]!=2||marker[1]!=2||(marker[2]&128)) {
            Decode(marker,rgb);rgb+=3;
            const auto count=static_cast<std::int32_t>(static_cast<std::uint32_t>(remaining)*static_cast<std::uint32_t>(width)-1);
            RawPixels(input,rgb,count);return 0;
        }
        if((static_cast<std::uint32_t>(marker[2])*256+marker[3])!=static_cast<std::uint32_t>(width)) {return -1;}
        if(!scanline) {scanline=static_cast<std::uint8_t*>(allocator.allocate(allocator.context,static_cast<std::uint32_t>(width)*4));if(!scanline)return -1;}
        auto* output=scanline;
        for(unsigned channel=0;channel<4;++channel) {
            auto* end=scanline+(channel+1)*width;
            while(output<end) {
                std::uint8_t pair[2];input.methods->Read(&input,pair,2);
                if(pair[0]>128) {
                    const auto count=pair[0]-128;
                    if(count>end-output) {return -1;}
                    for(int n=0;n<count;++n)*output++=pair[1];
                } else {
                    const auto count=pair[0];
                    if(!count||count>end-output) {return -1;}
                    *output++=pair[1];
                    if(count>1) {input.methods->Read(&input,output,count-1);output+=count-1;}
                }
            }
        }
        for(std::int32_t x=0;x<width;++x,rgb+=3) {
            const std::uint8_t value[]={scanline[x],scanline[width+x],scanline[width*2+x],scanline[width*3+x]};Decode(value,rgb);
        }
    }
    return 0;
}
HdrImageHeader* ReadRadianceImage(HdrInput& input,std::int32_t bytes,const dx9::BufferAllocator& imageAllocator,
    const dx9::BufferAllocator& temporary,float exposureGamma[2]) {
    const auto start=input.methods->Tell(&input);std::int32_t width,height;RadianceHeader info;
    HdrImageHeader* image=nullptr;
    if(ReadRadianceHeader(input,width,height,&info)!=-1 && width>0 && height>0 &&
       width<=INT16_MAX && height<=INT16_MAX && std::uint64_t(width)*height<=(INT32_MAX-4)/12) {
        const auto count=static_cast<std::uint32_t>(width)*12*static_cast<std::uint32_t>(height)+4;
        image=static_cast<HdrImageHeader*>(imageAllocator.allocate(imageAllocator.context,count));
        if(image) {
            image->width=static_cast<std::int16_t>(width);image->height=static_cast<std::int16_t>(height);
            int result;
            try {
                result=ReadRadiancePixels(input,reinterpret_cast<float*>(image+1),width,height,temporary);
            } catch (...) {
                imageAllocator.release(imageAllocator.context,image);
                throw;
            }
            if(result==-1) {imageAllocator.release(imageAllocator.context,image);image=nullptr;}
            else {
                if(exposureGamma) {exposureGamma[0]=(info.valid&4) ? info.exposure : 1;exposureGamma[1]=(info.valid&2) ? info.gamma : 1;}
                input.methods->Tell(&input); // Original redundant Tell remains observable.
            }
        }
    }
    input.methods->SeekTo(&input,static_cast<std::int32_t>(static_cast<std::uint32_t>(start)+static_cast<std::uint32_t>(bytes)));return image;
}
HdrImageHeader* RadianceImageReader(void* temporaryAllocator,void* input,std::int32_t bytes,const dx9::BufferAllocator& imageAllocator,float exposureGamma[2]) {
    return ReadRadianceImage(*static_cast<HdrInput*>(input),bytes,imageAllocator,*static_cast<dx9::BufferAllocator*>(temporaryAllocator),exposureGamma);
}
} // namespace dagor_native::textures
