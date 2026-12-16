#include "../../include/native_dxt_encoder.h"
#include <algorithm>
#include <cstring>
#include <limits>

namespace dagor_native::textures {
namespace {
std::int32_t Add(std::int32_t a,std::int32_t b) {return static_cast<std::int32_t>(static_cast<std::uint32_t>(a)+static_cast<std::uint32_t>(b));}
std::int32_t Sub(std::int32_t a,std::int32_t b) {return static_cast<std::int32_t>(static_cast<std::uint32_t>(a)-static_cast<std::uint32_t>(b));}
std::int32_t Multiply(std::int32_t a,std::int32_t b) {return static_cast<std::int32_t>(static_cast<std::uint32_t>(a)*static_cast<std::uint32_t>(b));}
std::int32_t Magnitude(const DxtColor& a) {return Add(Add(Multiply(a.red,a.red),Multiply(a.green,a.green)),Multiply(a.blue,a.blue));}
std::int32_t Distance(const DxtColor& a,const DxtColor& b) {return Magnitude({Sub(a.red,b.red),Sub(a.green,b.green),Sub(a.blue,b.blue),0});}
std::uint16_t Pack(const DxtColor& p) {return static_cast<std::uint16_t>((static_cast<std::uint32_t>(p.red)<<11)|(static_cast<std::uint32_t>(p.green)<<5)|static_cast<std::uint32_t>(p.blue));}
// Separate ordered stores preserve the original behavior for aliased records.
void Copy(DxtColor& out,const DxtColor& in) {out.red=in.red;out.green=in.green;out.blue=in.blue;out.alpha=in.alpha;}
void SortCopies(const DxtColor& maximum,const DxtColor& minimum,DxtColor& first,DxtColor& second) {
    if(Pack(maximum)>Pack(minimum)) {Copy(first,maximum);Copy(second,minimum);}
    else {Copy(first,minimum);Copy(second,maximum);}
}
std::int32_t Blend(std::int32_t a,std::int32_t b) {return Add(Add(a,a),Add(b,1))/3;}
void Store16(std::uint8_t* out,std::uint16_t value) {std::memcpy(out,&value,2);}
void Tick(DxtEncoderRuntime& r) {if(r.sampleClock)r.sampleClock(r.callbackContext);}
void Report(DxtEncoderRuntime& r,DxtEncoderFailure kind,std::int32_t w=0,std::int32_t h=0) {if(r.report)r.report(r.callbackContext,kind,w,h);}
bool IsPowerOfTwo(std::int32_t value) {const auto u=static_cast<std::uint32_t>(value);return u>=1 && (u&(u-1))==0;}
}
void SelectDxtEndpointsByMagnitude(const DxtColor* points,DxtColor& first,DxtColor& second) {
    std::int32_t minimum=std::numeric_limits<std::int32_t>::max(),maximum=-1;
    std::int32_t minimumIndex=-1,maximumIndex=-1;
    for(std::int32_t i=0;i<16;++i) {const auto distance=Magnitude(points[i]);
        if(distance<minimum) {minimum=distance;minimumIndex=i;}
        if(distance>maximum) {maximum=distance;maximumIndex=i;}}
    SortCopies(points[maximumIndex],points[minimumIndex],first,second);
}
void SelectDxtEndpointsByFarthestPair(const DxtColor* points,DxtColor& first,DxtColor& second) {
    std::int32_t maximum=-1,firstIndex=-1,secondIndex=-1;
    for(std::int32_t i=0;i<16;++i)for(std::int32_t j=i+1;j<16;++j) {
        const auto distance=Distance(points[i],points[j]);
        if(distance>maximum) {maximum=distance;firstIndex=i;secondIndex=j;}}
    SortCopies(points[firstIndex],points[secondIndex],first,second);
}
void SelectDxtEndpointsFromMean(const DxtColor* points,DxtColor& first,DxtColor& second) {
    DxtColor mean{};
    for(std::int32_t i=0;i<16;++i) {mean.red=Add(mean.red,points[i].red);mean.green=Add(mean.green,points[i].green);mean.blue=Add(mean.blue,points[i].blue);}
    mean.red/=16;mean.green/=16;mean.blue/=16;
    Copy(first,mean);Copy(second,mean);
    DxtColor selected=mean;std::int32_t farthest=-1;
    for(std::int32_t i=0;i<16;++i) {const auto distance=Distance(mean,points[i]);
        if(distance>farthest && Magnitude(points[i])>Magnitude(mean)) {
            farthest=distance;Copy(second,points[i]);selected.red=second.red;selected.green=second.green;selected.blue=second.blue;}}
    // Assembly saves RGB before the sequential swap, then copies alpha last.
    const auto red=first.red,green=first.green,blue=first.blue;
    if(Pack(first)<Pack(selected)) {
        const auto alpha=first.alpha;first.red=selected.red;first.green=second.green;first.blue=second.blue;first.alpha=second.alpha;
        second.red=red;second.green=green;second.blue=blue;second.alpha=alpha;
    }
}
void EncodeDxtColorBlock(DxtEncoderState& s,void* destination,const DxtColor* points) {
    if(!(s.initialized&1)) {s.initialized|=1;s.first={};}
    if(!(s.initialized&2)) {s.initialized|=2;s.second={};}
    s.selectEndpoints(points,s.first,s.second);
    if(!(s.initialized&4)) {s.initialized|=4;for(auto& p:s.palette)p={};}
    Copy(s.palette[0],s.first);Copy(s.palette[1],s.second);
    s.palette[2]={Blend(s.first.red,s.second.red),Blend(s.first.green,s.second.green),Blend(s.first.blue,s.second.blue),Blend(s.first.alpha,s.second.alpha)};
    s.palette[3]={Blend(s.second.red,s.first.red),Blend(s.second.green,s.first.green),Blend(s.second.blue,s.first.blue),Blend(s.second.alpha,s.first.alpha)};
    auto* out=static_cast<std::uint8_t*>(destination);Store16(out,Pack(s.first));Store16(out+2,Pack(s.palette[1]));
    for(std::int32_t row=0;row<4;++row) {std::uint32_t packed=0;
        for(std::int32_t column=0;column<4;++column) {const auto& point=points[row*4+column];
            std::int32_t choice=0,distance=Distance(point,s.palette[0]);
            for(std::int32_t candidate=1;candidate<4;++candidate) {const auto d=Distance(point,s.palette[candidate]);if(d<distance) {distance=d;choice=candidate;}}
            packed|=static_cast<std::uint32_t>(choice)<<(column*2);}
        out[4+row]=static_cast<std::uint8_t>(packed);}
}
void EncodeDxtImage(DxtEncoderState& state,DxtCompression mode,const void* source,std::int32_t width,std::int32_t height,void* destination) {
    DxtColor block[16]{};
    const auto rows=std::max(height/4,1),columns=std::max(width/4,1);
    const auto pixelRows=std::min(height,4),pixelColumns=std::min(width,4);
    const auto* pixels=static_cast<const std::uint8_t*>(source);auto* output=static_cast<std::uint8_t*>(destination);
    for(std::int32_t row=0;row<rows;++row)for(std::int32_t column=0;column<columns;++column) {
        for(std::int32_t y=0;y<pixelRows;++y)for(std::int32_t x=0;x<pixelColumns;++x) {
            const auto offset=Add(Multiply(Add(Multiply(row,4),y),width),Add(Multiply(column,4),x));
            std::uint32_t value;std::memcpy(&value,pixels+Multiply(offset,4),4);
            block[y*4+x]={static_cast<std::int32_t>((value>>19)&31),static_cast<std::int32_t>((value>>10)&63),static_cast<std::int32_t>((value>>3)&31),static_cast<std::int32_t>(value>>24)};}
        if(mode==DxtCompression::Dxt3) {for(std::int32_t i=0;i<8;++i)output[i]=static_cast<std::uint8_t>((block[2*i].alpha>>4)|(block[2*i+1].alpha&0xf0));output+=8;}
        EncodeDxtColorBlock(state,output,block);output+=8;
    }
}
std::uint32_t* CompressDxtDds(DxtEncoderRuntime& r,DxtCompression mode,const void* pixels,std::int32_t pitch,
    std::int32_t width,std::int32_t height,std::int32_t levels,std::uint32_t* outputSize,DxtQuality quality) {
    (void)pitch;Tick(r);
    if(!IsPowerOfTwo(width)||!IsPowerOfTwo(height))Report(r,DxtEncoderFailure::NonPowerOfTwoDimensions,width,height);
    switch(quality) {
    case DxtQuality::FarthestPair:r.state.selectEndpoints=SelectDxtEndpointsByFarthestPair;break;
    case DxtQuality::Magnitude:r.state.selectEndpoints=SelectDxtEndpointsByMagnitude;break;
    case DxtQuality::MeanAndFarthestBrighter:r.state.selectEndpoints=SelectDxtEndpointsFromMean;break;
    default:Report(r,DxtEncoderFailure::UnsupportedQuality);break;
    }
    const auto pixelCount=Multiply(width,height);
    const auto initialBytes=mode==DxtCompression::Dxt1 ? pixelCount>>1 : pixelCount;
    if(levels==0)for(auto extent=std::min(width,height);extent>0;extent>>=1)++levels;
    auto totalBytes=initialBytes,levelBytes=initialBytes;
    for(std::int32_t level=1;level<levels;++level) {levelBytes=std::max(levelBytes/4,16);totalBytes=Add(totalBytes,levelBytes);}
    totalBytes=Add(totalBytes,128);
    auto* dds=static_cast<std::uint32_t*>(r.temporaryAllocator.allocate(r.temporaryAllocator.context,static_cast<std::uint32_t>(totalBytes)));
    if(!dds)return nullptr;
    dds[0]=0x20534444;std::uint32_t header[31]{};
    header[0]=124;header[1]=0x21007;header[2]=static_cast<std::uint32_t>(height);header[3]=static_cast<std::uint32_t>(width);
    header[6]=static_cast<std::uint32_t>(levels);header[18]=32;header[19]=4;header[26]=0x1000;
    if(mode==DxtCompression::Dxt1)header[20]=0x31545844;
    else if(mode==DxtCompression::Dxt3)header[20]=0x33545844;
    else Report(r,DxtEncoderFailure::UnsupportedCompression);
    std::memcpy(dds+1,header,sizeof(header));Tick(r);
    EncodeDxtImage(r.state,mode,pixels,width,height,dds+32);Tick(r);Tick(r);
    if(levels>1) {
        auto* scratch=static_cast<std::uint8_t*>(r.temporaryAllocator.allocate(r.temporaryAllocator.context,static_cast<std::uint32_t>(Multiply(pixelCount,4))));
        auto* compressed=reinterpret_cast<std::uint8_t*>(dds)+128+initialBytes;
        auto* source=static_cast<const std::uint8_t*>(pixels);std::int32_t scratchOffset=0;
        levelBytes=initialBytes/4;
        for(std::int32_t level=1;level<levels;++level) {
            const auto nextWidth=width/2,nextHeight=height/2;auto* reduced=scratch+Multiply(scratchOffset,4);
            std::int32_t sourcePixel=0;
            for(std::int32_t y=0;y<nextHeight;++y) {
                for(std::int32_t x=0;x<nextWidth;++x) {
                const auto first=Multiply(sourcePixel,4);
                const auto second=Add(first,Multiply(width,4));std::int32_t channels[4];
                // All four sums are evaluated before writing any output byte.
                for(std::int32_t c=0;c<4;++c)channels[c]=source[first+c]+source[first+4+c]+source[second+c]+source[second+4+c];
                auto* out=reduced+(y*nextWidth+x)*4;for(std::int32_t c=0;c<4;++c)out[c]=static_cast<std::uint8_t>(channels[c]/4);
                sourcePixel=Add(sourcePixel,2);
                }
                // Original advances by width after consuming floor(width/2)
                // pairs. For odd widths this is one pixel less than two rows.
                sourcePixel=Add(sourcePixel,width);
            }
            EncodeDxtImage(r.state,mode,reduced,nextWidth,nextHeight,compressed);
            source=reduced;width=nextWidth;height=nextHeight;compressed+=std::max(levelBytes,16);
            scratchOffset=Add(scratchOffset,levelBytes);levelBytes/=4;
        }
        r.temporaryAllocator.release(r.temporaryAllocator.context,scratch);
    }
    Tick(r);*outputSize=static_cast<std::uint32_t>(totalBytes);Tick(r);return dds;
}
const std::uint32_t* DxtImageCompressor(void* context,std::int32_t mode,const void* pixels,std::int32_t pitch,std::int32_t width,
    std::int32_t height,std::int32_t levels,std::uint32_t* bytes,std::int32_t quality) {
    return CompressDxtDds(*static_cast<DxtEncoderRuntime*>(context),static_cast<DxtCompression>(mode),pixels,pitch,width,height,levels,bytes,static_cast<DxtQuality>(quality));
}
} //namespace dagor_native::textures
