#include "GameOggVideo.h"
#include "GameFoundationBridge.h"
#include "GameLuaStrings.h"
#include "LrcLog.h"
#include <cerrno>
#include <cstring>
#include <limits>
#include <new>
#include <stdexcept>
#include <string>

namespace lrc::game {
namespace {
GameOggVideoServices* oggVideo;
using Texture=dagor_native::dx9::Texture2DRecord;
const dagor_native::dx9::CompleteTexture2DMethods& textureMethods(const Texture& texture) {
    return *reinterpret_cast<const dagor_native::dx9::CompleteTexture2DMethods*>(texture.methods);
}
std::int32_t wrappedAdd(std::int32_t a,std::int32_t b) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a)+static_cast<std::uint32_t>(b));
}
std::int32_t elapsed(const NativeOggVideo& video) { return GameVideoElapsedMicroseconds(video.referenceTicks); }
[[noreturn]] void codecFailure(const char* operation,std::int32_t result) {
    throw std::runtime_error(std::string("Original Ogg ")+operation+" failed ("+std::to_string(result)+")");
}
[[noreturn]] void textureFailure(const char* operation) {
    auto* driver=GameOggVideoServices::Required().driver;
    const char* error=driver?dagor_native::dx9::Methods(*driver).GetDriverDiagnostic(driver):"driver is absent";
    throw std::runtime_error(std::string("Original Ogg frame ")+operation+" failed: "+
        (error?error:"unknown DirectX error"));
}
std::size_t readSyncBuffer(NativeOggVideo& video) {
    const bool checked=GameOggVideoServices::Required().failClosedOnLoadError;
    auto* data=ogg_sync_buffer(&video.sync,0x1000);
    if (!data && checked) throw std::bad_alloc();
    const auto bytes=std::fread(data,1,0x1000,video.file);
    if (checked && std::ferror(video.file))
        throw std::runtime_error(std::string("Original Ogg file read failed: ")+std::strerror(errno));
    const auto result=ogg_sync_wrote(&video.sync,static_cast<long>(bytes));
    if (result<0 && checked) codecFailure("sync write",result);
    return bytes;
}
// The decoder and texture use complete macroblocks at the right and bottom edges.
int paddedFrameWidth(int width) { return (width+15)&~15; }
int paddedFrameHeight(int height) { return (height+1)&~1; }

bool validPlane(const unsigned char* data, int stride, int width, int height) {
    // Theora may return bottom-up data. Keep offsets representable on 32-bit hosts.
    const std::int64_t step = stride < 0 ? -std::int64_t(stride) : stride;
    return data && width > 0 && height > 0 && step >= width &&
        step * (height-1) + width <= (std::numeric_limits<std::ptrdiff_t>::max)();
}

bool validYuv(const yuv_buffer& yuv, int width, int height) {
    return yuv.y_width >= width && yuv.y_height >= height &&
        yuv.uv_width >= width/2 && yuv.uv_height >= height/2 &&
        validPlane(yuv.y, yuv.y_stride, width, height) &&
        validPlane(yuv.u, yuv.uv_stride, width/2, height/2) && yuv.v;
}

unsigned char channel(int value) {
    return static_cast<unsigned char>(value < 0 ? 0 : value >= 256*64 ? 255 : value >> 6);
}

void convertYuv420(const yuv_buffer& frame, int width, int height, unsigned char* pixels, int pitch) {
    // One chroma sample covers four luma samples. Preserve the six fractional
    // bits of the original converter until saturation to the BGRX8 texture.
    for (int row = 0; row < height; row += 2) {
        const auto* y = frame.y + row * frame.y_stride;
        const auto* u = frame.u + (row/2) * frame.uv_stride;
        const auto* v = frame.v + (row/2) * frame.uv_stride;
        auto* output = pixels + row * pitch;
        for (int x = 0; x < width; x += 2) {
            const int cb = u[x/2] - 128, cr = v[x/2] - 128;
            const int blue = 129*cb, green = -25*cb - 52*cr, red = 102*cr;
            const auto writePixel = [&](int sample, unsigned char* pixel) {
                const int luma = 74 * (sample - 16);
                pixel[0] = channel(luma + blue);
                pixel[1] = channel(luma + green);
                pixel[2] = channel(luma + red);
                pixel[3] = 0;
            };
            writePixel(y[x], output + 4*x);
            writePixel(y[x+1], output + 4*x + 4);
            writePixel(y[x+frame.y_stride], output + pitch + 4*x);
            writePixel(y[x+frame.y_stride+1], output + pitch + 4*x + 4);
        }
    }
}

bool uploadFrame(NativeOggFrame& frame, const NativeOggVideo& video, const yuv_buffer& yuv, bool checked) {
    const int width = paddedFrameWidth(video.width);
    const int height = paddedFrameHeight(video.height);
    if (!validYuv(yuv, width, height)) {
        if (checked) throw std::runtime_error("Invalid 4:2:0 planes returned by Theora");
        return false;
    }
    auto* texture = frame.texture;
    if (!texture || texture->width < width || texture->height < height) {
        if (checked) textureFailure("frame size");
        return false;
    }
    void* pixels = nullptr;
    std::int32_t pitch = 0;
    const auto& methods = textureMethods(*texture);
    if (!methods.Lock(texture, &pixels, &pitch, 0)) {
        if (checked) textureFailure("Lock");
        return false;
    }
    auto* output = static_cast<unsigned char*>(pixels);
    const bool valid = pitch > 0 && validPlane(output, pitch, width*4, height);
    if (valid) convertYuv420(yuv, width, height, output, pitch);
    const auto unlocked = methods.Unlock(texture);
    if (!valid && checked) textureFailure("locked frame size");
    if (checked && unlocked != 1) textureFailure("Unlock");
    return valid;
}

void discardOldFrame(NativeOggVideo& video,std::int32_t now) {
    if (video.frames[video.readFrame].timeMicroseconds < wrappedAdd(now,video.frameInterval/2)
        && video.frameCount>1 && video.frameCount!=0) {
        const auto next=video.readFrame+1;
        video.readFrame=next==4?0:next;
        --video.frameCount;
    }
}
void __fastcall startVideo(NativeGameVideo* prefix,void*,std::int32_t priority) { //00582818,RET4
    auto& video=*static_cast<NativeOggVideo*>(prefix);
    if (!video.playing) {
        video.referenceTicks=GameVideoReferenceTicks();
        video.lastFrameTime=static_cast<std::int32_t>(static_cast<std::uint32_t>(priority)*1000u);
    }
    video.playing=1;
}
void __fastcall stopVideo(NativeGameVideo* prefix,void*,std::uint8_t) { //00583944,RET4
    static_cast<NativeOggVideo*>(prefix)->playing=0;
}
void __fastcall releaseVideo(NativeGameVideo* prefix) { //00582868
    DestroyGameOggVideo(static_cast<NativeOggVideo*>(prefix),1);
}
void __fastcall setAutoRewind(NativeGameVideo* prefix,void*,std::uint8_t enabled) { //00582d08,RET4
    static_cast<NativeOggVideo*>(prefix)->autoRewind=enabled;
}
void __fastcall rewindVideo(NativeGameVideo* prefix) { //00582d18
    auto& video=*static_cast<NativeOggVideo*>(prefix);
    if (video.file) {
        video.videoBufferReady=0;
        const auto seekResult=std::fseek(video.file,0,SEEK_SET);
        const auto streamResult=ogg_stream_reset(&video.stream);
        if (GameOggVideoServices::Required().failClosedOnLoadError) {
            if (seekResult!=0) codecFailure("rewind file",seekResult);
            if (streamResult!=0) codecFailure("rewind stream",streamResult);
        }
    }
}
std::uint8_t __fastcall finishedVideo(NativeGameVideo* prefix) { //00582d74
    const auto& video=*static_cast<NativeOggVideo*>(prefix);
    //Original reads FILE->_flag&0x10. FILE is an explicit host CRT boundary;
    //feof queries that state without treating a host FILE as the old record.
    return video.headers==0 || !video.file || std::feof(video.file)!=0;
}
void __fastcall sizeVideo(NativeGameVideo* prefix,void*,std::int32_t* size) { //00582d44,RET4
    auto& video=*static_cast<NativeOggVideo*>(prefix);
    size[0]=video.width; size[1]=video.height;
}
std::int32_t __fastcall positionVideo(NativeGameVideo* prefix) { //00582d5c
    return static_cast<NativeOggVideo*>(prefix)->lastFrameTime/1000;
}
Texture* __fastcall frameVideo(NativeGameVideo* prefix,void*,std::int32_t* id) { //00582c5c,RET4
    auto& video=*static_cast<NativeOggVideo*>(prefix);
    if (video.frameCount<=0) return nullptr;
    discardOldFrame(video,elapsed(video));
    auto& frame=video.frames[video.readFrame];
    if (id) *id=frame.textureId;
    return frame.texture;
}
void readPages(NativeOggVideo& video) {
    readSyncBuffer(video);
    while (ogg_sync_pageout(&video.sync,&video.page)>0)
        if (video.headers!=0) ogg_stream_pagein(&video.stream,&video.page);
}
void __fastcall advanceVideo(NativeGameVideo* prefix,void*,std::int32_t budget) { //00582874,RET4
    auto& video=*static_cast<NativeOggVideo*>(prefix);
    if (!video.playing || video.headers==0 || !video.file) return;
    const bool checked=GameOggVideoServices::Required().failClosedOnLoadError;
    const auto deadline=wrappedAdd(elapsed(video),budget);
    discardOldFrame(video,elapsed(video));
    do {
        while (!video.videoBufferReady && ogg_stream_packetout(&video.stream,&video.packet)>0) {
            //Native rewind resets the stream and rereads its three headers.
            //The original ignored their BADPACKET result; the live vendor
            //decoder must not mistake these expected packets for a bad frame.
            if (checked && theora_packet_isheader(&video.packet)) {
                if (deadline<=elapsed(video)) return;
                continue;
            }
            //Late frames may skip presentation, but every compressed packet
            //must update the decoder's previous/golden reference frames.
            //Dropping inter-frame packets corrupts later images until a keyframe.
            const auto result=theora_decode_packetin(&video.decoder,&video.packet);
            if (result<0 && checked) codecFailure("packet decode",result);
            video.videoBufferGranule=video.decoder.granulepos;
            //Actual0058791c is FLD double008fce20(-1);RET8. The original
            //does not calculate a real Theora granule timestamp here.
            video.videoBufferTime=-1.0;
            video.videoBufferReady=1;
            if (deadline<=elapsed(video)) return;
        }
        if (deadline<=elapsed(video)) return;
        if (!video.videoBufferReady && std::feof(video.file)) {
            if (!video.autoRewind) { video.playing=0; return; }
            if (!video.file) return;
            rewindVideo(prefix);
            return;
        }
        if (!video.videoBufferReady) readPages(video);
        else {
            if (4-video.frameCount<2) return;
            const auto now=elapsed(video);
            const auto next=wrappedAdd(video.lastFrameTime,video.frameInterval);
            if (!video.skipping) {
                if (next<=wrappedAdd(now,-4000)) video.skipping=1;
                else if (4-video.frameCount>1) {
                    auto& frame=video.frames[video.writeFrame];
                    frame.timeMicroseconds=next;
                    yuv_buffer yuv{};
                    const auto decoded=theora_decode_YUVout(&video.decoder,&yuv);
                    if (checked && decoded < 0) codecFailure("YUV decode", decoded);
                    if (decoded >= 0 && uploadFrame(frame, video, yuv, checked)) {
                        ++video.writeFrame;
                        if (video.writeFrame>=4) video.writeFrame=0;
                        if (video.writeFrame!=video.readFrame) ++video.frameCount;
                    }
                }
            }
            video.lastFrameTime=next;
            if (next>wrappedAdd(now,-40000)) video.skipping=0;
            video.videoBufferReady=0;
        }
    } while (elapsed(video)<deadline);
}
const NativeGameVideoMethods oggMethods={
    reinterpret_cast<decltype(NativeGameVideoMethods::start)>(&startVideo),
    reinterpret_cast<decltype(NativeGameVideoMethods::stop)>(&stopVideo),
    reinterpret_cast<decltype(NativeGameVideoMethods::release)>(&releaseVideo),
    reinterpret_cast<decltype(NativeGameVideoMethods::setAutoRewind)>(&setAutoRewind),
    reinterpret_cast<decltype(NativeGameVideoMethods::rewind)>(&rewindVideo),
    reinterpret_cast<decltype(NativeGameVideoMethods::isFinished)>(&finishedVideo),
    reinterpret_cast<decltype(NativeGameVideoMethods::advance)>(&advanceVideo),
    reinterpret_cast<decltype(NativeGameVideoMethods::frame)>(&frameVideo),
    reinterpret_cast<decltype(NativeGameVideoMethods::frameSize)>(&sizeVideo),
    reinterpret_cast<decltype(NativeGameVideoMethods::positionMilliseconds)>(&positionVideo)
};
bool readStreamHeaders(NativeOggVideo& video) {
    ogg_sync_init(&video.sync);
    InitializeNativeTheoraInfo(video.info);
    theora_comment_init(&video.comment);
    while (video.streamState==0) {
        const auto bytes=readSyncBuffer(video);
        if (bytes==0) break;
        while (ogg_sync_pageout(&video.sync,&video.page)>0) {
            if (!ogg_page_bos(&video.page)) {
                if (video.headers) ogg_stream_pagein(&video.stream,&video.page);
                video.streamState=1;
                break;
            }
            ogg_stream_state temporary{};
            const auto initialized=ogg_stream_init(&temporary,ogg_page_serialno(&video.page));
            if (initialized!=0 && GameOggVideoServices::Required().failClosedOnLoadError)
                codecFailure("stream initialization",initialized);
            ogg_stream_pagein(&temporary,&video.page);
            ogg_stream_packetout(&temporary,&video.packet);
            if (!video.headers && DecodeNativeTheoraHeader(video.info,video.comment,video.packet)>=0) {
                //BOS branch transfers this original0x168 stream allocation
                //by memcpy. Clearing temporary after transfer would free it.
                std::memcpy(&video.stream,&temporary,sizeof(video.stream));
                video.headers=1;
            } else ogg_stream_clear(&temporary);
        }
    }
    while (video.headers!=0 && video.headers<3) {
        auto packet=ogg_stream_packetout(&video.stream,&video.packet);
        while (packet!=0) {
            if (packet<0 || DecodeNativeTheoraHeader(video.info,video.comment,video.packet)!=0) return false;
            ++video.headers;
            if (video.headers==3 || video.headers==0 || video.headers>2) break;
            packet=ogg_stream_packetout(&video.stream,&video.packet);
        }
        //Even when the last packet made headers3, the native body still
        //consumes/reads a page before checking the outer condition again.
        if (ogg_sync_pageout(&video.sync,&video.page)<1) {
            const auto bytes=readSyncBuffer(video);
            if (!bytes) return false;
        } else if (video.headers!=0) ogg_stream_pagein(&video.stream,&video.page);
    }
    if (video.headers==0) {
        ClearNativeTheoraInfo(video.info);
        theora_comment_clear(&video.comment);
        return false;
    }
    return true;
}
std::int32_t roundedTextureSize(std::int32_t value) {
    std::uint8_t shifts=0;
    for (auto remainder=value;remainder>1;remainder>>=1) ++shifts;
    const auto lower=std::uint32_t{1}<<(shifts&31);
    return static_cast<std::int32_t>(lower==static_cast<std::uint32_t>(value)?lower:lower*2);
}
bool createFrameTextures(NativeOggVideo& video,GameOggVideoServices& services) {
    const bool checked=services.failClosedOnLoadError;
    if (video.headers!=3 || !video.info.codecSetup || !video.info.fpsDenominator ||
        !video.info.frameWidth || !video.info.frameHeight ||
        video.info.frameWidth>65520 || video.info.frameHeight>65534) {
        LrcLog("[MOVIE] Invalid original Theora header: count=%d, size=%ux%u, fps=%u/%u\n",
            video.headers,video.info.frameWidth,video.info.frameHeight,
            video.info.fpsNumerator,video.info.fpsDenominator);
        return false;
    }
    const auto fps=static_cast<std::uint64_t>(video.info.fpsNumerator)/video.info.fpsDenominator;
    if (!fps || fps>1000000) {
        LrcLog("[MOVIE] Invalid original Theora frame rate: %u/%u\n",
            video.info.fpsNumerator,video.info.fpsDenominator);
        return false;
    }
    const auto decoded=InitializeNativeTheoraDecoder(video.decoder,video.info);
    if (decoded!=0) {
        LrcLog("[MOVIE] Original Theora decoder initialization failed: %d\n",decoded);
        return false;
    }
    video.frameInterval=static_cast<std::int32_t>(1000000u/fps);
    const auto width=static_cast<std::int32_t>(video.info.frameWidth);
    const auto height=static_cast<std::int32_t>(video.info.frameHeight);
    auto* driver=services.driver;
    if (checked && !driver) textureFailure("driver");
    const auto& methods=dagor_native::dx9::Methods(*driver);
    const auto* capabilities=methods.GetDriverCapabilities(driver);
    if (checked && !capabilities) textureFailure("capabilities");
    const bool nonPowerOfTwo=(capabilities->flags2&0x40)!=0; //native capabilities+04
    const auto paddedWidth=paddedFrameWidth(width);
    const auto paddedHeight=paddedFrameHeight(height);
    const auto textureWidth=nonPowerOfTwo?paddedWidth:roundedTextureSize(paddedWidth);
    const auto textureHeight=nonPowerOfTwo?paddedHeight:roundedTextureSize(paddedHeight);
    const auto flags=nonPowerOfTwo?0x2030u:0x30u;
    video.width=width; video.height=height;
    for (auto& frame:video.frames) {
        frame.texture=services.createFrameTexture ?
            services.createFrameTexture(services.frameTextureContext,textureWidth,textureHeight,flags,1) :
            methods.CreateTextureImage(driver,nullptr,textureWidth,textureHeight,flags,1);
        if (!frame.texture) return false;
        textureMethods(*frame.texture).SetAddress(frame.texture,3);
        const auto serial=services.state.textureSerial;
        services.state.textureSerial=wrappedAdd(serial,1);
        GameLuaString name;
        name.Assign(nullptr); //native alloc1 and terminator before format00795b54
        if (name.value.characters) lrc_score_host::formatString(&name.value,0x20,"oggv_04%d",&serial);
        if (checked && name.Empty()) throw std::bad_alloc();
        frame.textureId=resources::RegisterManagedTexture(services.textures,name.CStr(),
            reinterpret_cast<resources::RawTexture>(frame.texture));
        const auto acquired=resources::AcquireManagedTexture(services.textures,frame.textureId,0);
        if (checked && acquired!=reinterpret_cast<resources::RawTexture>(frame.texture))
            throw std::runtime_error("Cannot register the original Ogg frame texture");
        dagor_native::dx9::TextureLevelInfo info{};
        if (!textureMethods(*frame.texture).GetLevelInfo(frame.texture,&info,0)) {
            if (checked) textureFailure("GetLevelInfo");
            services.foundation.Diagnostics().SetContext("../..\\prog/engine/video\\ogg_video.cpp",0xc2);
            services.foundation.Diagnostics().FatalWithShutdown("Driver3d error:\n%s",methods.GetDriverDiagnostic(driver));
        }
        const auto actualWidth=checked?static_cast<std::int32_t>(info.width):static_cast<std::int16_t>(info.width);
        const auto actualHeight=checked?static_cast<std::int32_t>(info.height):static_cast<std::int16_t>(info.height);
        if (actualWidth<paddedWidth || actualHeight<paddedHeight) return false;
        const auto requested=static_cast<std::uint64_t>(actualWidth)*4u*static_cast<std::uint32_t>(actualHeight);
        if (checked && requested>(std::numeric_limits<std::uint32_t>::max)()) throw std::bad_alloc();
        const auto bytes=static_cast<std::uint32_t>(requested);
        auto* allocator=services.foundation.DefaultAllocator();
        auto* initial=allocator->methods->allocate(allocator,bytes);
        if (initial) {
            std::memset(initial,0xff,bytes);
            const auto uploaded=textureMethods(*frame.texture).UploadPixels(frame.texture,initial,actualWidth*4,0,1);
            allocator->methods->release(allocator,initial);
            if(!uploaded&&services.failClosedOnLoadError) {
                const char* error=methods.GetDriverDiagnostic(driver);
                LrcLog("[MOVIE] Initial texture UploadPixels failed: %s\n",error?error:"unknown DirectX error");
                return false; // CreateGameOggVideo releases the partial decoder and frames
            }
        } else if(services.failClosedOnLoadError) {
            LrcLog("[MOVIE] Cannot allocate %u bytes for initial frame pixels\n",bytes);
            return false;
        }
    }
    return true;
}
} //namespace
GameOggVideoServices::GameOggVideoServices(GameOggVideoState value,GameFoundationBridge& memory,
        GameVideoClockServices& videoTimer,dagor_native::dx9::InitializingDriver*& graphics,
        resources::ManagedTextureManager& managed):state(value),foundation(memory),clock(videoTimer),
        driver(graphics),textures(managed) {}
GameOggVideoServices::~GameOggVideoServices() { Deactivate(); }
void GameOggVideoServices::Activate() {
    if (oggVideo && oggVideo!=this) throw std::logic_error("The native Ogg video owner is already active");
    oggVideo=this;
}
void GameOggVideoServices::Deactivate() noexcept {
    if (oggVideo==this) oggVideo=nullptr;
}
GameOggVideoServices& GameOggVideoServices::Required() {
    if (!oggVideo) throw std::logic_error("The native Ogg video owner must be composed");
    return *oggVideo;
}
const NativeOggVideoMethods& OggVideoMethods() { return oggMethods; }
NativeOggVideo* __fastcall CreateGameOggVideo(const char* filename) { //00582d98
    auto& services=GameOggVideoServices::Required();
    auto* allocator=services.foundation.ScoreAllocator();
    auto* video=static_cast<NativeOggVideo*>(allocator->methods->allocate(allocator,0x2c8));
    if (!video) return nullptr;
    video->methods=&oggMethods;
    std::memset(&video->sync,0,sizeof(video->sync));
    std::memset(&video->page,0,sizeof(video->page));
    std::memset(&video->stream,0,sizeof(video->stream));
    std::memset(&video->info,0,sizeof(video->info));
    std::memset(&video->comment,0,sizeof(video->comment));
    std::memset(&video->decoder,0,sizeof(video->decoder));
    std::memset(&video->packet,0,sizeof(video->packet));
    video->headers=video->streamState=video->videoBufferReady=0;
    video->videoBufferGranule=-1; video->videoBufferTime=0;
    video->playing=video->skipping=0; video->width=video->height=0;
    video->readFrame=video->writeFrame=video->frameCount=0;
    std::memset(video->frames,0,sizeof(video->frames));
    video->file=nullptr;
    if (services.failClosedOnLoadError) {
        for (auto& frame:video->frames) frame.textureId=-1;
        video->autoRewind=0;
        video->referenceTicks=0;
        video->frameInterval=video->lastFrameTime=0;
    }
    //Native leaves6c/24c/294, referenceTicks, interval/lastTime and loop2c2
    //untouched here. Later methods initialize only their observed fields.
    bool loaded=false;
    try {
        CalibrateGameVideoClock();
        video->file=filename?std::fopen(filename,"rb"):nullptr;
        if (!video->file && services.failClosedOnLoadError)
            LrcLog("[MOVIE] Cannot open original Ogg '%s': %s\n",filename?filename:"<null>",
                filename?std::strerror(errno):"filename is null");
        if (video->file) {
            loaded=readStreamHeaders(*video);
            if (loaded) {
                loaded=createFrameTextures(*video,services);
                if (loaded) {
                    video->streamState=0;
                    while (ogg_sync_pageout(&video->sync,&video->page)>0)
                        if (video->headers) ogg_stream_pagein(&video->stream,&video->page);
                } else if (!services.failClosedOnLoadError) {
                    ClearNativeTheoraInfo(video->info);
                    theora_comment_clear(&video->comment);
                    video->headers=0;
                }
            }
            if (!loaded && !services.failClosedOnLoadError) {
                video->headers=0;
                std::fclose(video->file);
                //Literal00583281 closes but leaves2c4 non-null. Retain this
                //native failure branch; the CRT lifetime is a comparison boundary.
            }
        }
        if (loaded || !services.failClosedOnLoadError) {
            const auto inserted=services.state.players.append(video); //native growth8
            if (services.failClosedOnLoadError && (inserted<0 || inserted>=services.state.players.count ||
                services.state.players.entries[inserted]!=video)) throw std::bad_alloc();
        }
    } catch (...) {
        if (services.failClosedOnLoadError) DestroyGameOggVideo(video,1);
        throw;
    }
    if (!loaded && services.failClosedOnLoadError) {
        //No allocation or registry insertion is needed to dispose a failed load.
        //The same path also releases decoder/frame allocations made before an exception.
        DestroyGameOggVideo(video,1);
        return nullptr;
    }
    return video;
}
void DestroyGameOggVideo(NativeOggVideo* video,std::uint32_t flags) { //005826c8,RET4
    auto& services=GameOggVideoServices::Required();
    video->methods=&oggMethods;
    if (video->file || services.failClosedOnLoadError) {
        for (auto& frame:video->frames) if (frame.texture) {
            auto* registered=services.textures.Record(frame.textureId);
            if (!services.failClosedOnLoadError || (registered &&
                registered->variants[0].texture==reinterpret_cast<resources::RawTexture>(frame.texture))) {
                if (!services.failClosedOnLoadError || registered->variants[0].references)
                    resources::ReleaseManagedTexture(services.textures,frame.textureId,0);
                resources::UnregisterManagedTexture(services.textures,frame.textureId);
            }
            if (frame.texture) frame.texture->methods->Release(frame.texture);
            frame.texture=nullptr;
        }
        video->readFrame=video->writeFrame=video->frameCount=0;
        std::memset(video->frames,0,sizeof(video->frames));
        if (video->headers || services.failClosedOnLoadError) {
            ogg_stream_clear(&video->stream);
            theora_clear(&video->decoder);
            theora_comment_clear(&video->comment);
            ClearNativeTheoraInfo(video->info);
        }
        ogg_sync_clear(&video->sync);
        if (video->file) std::fclose(video->file);
        if (services.failClosedOnLoadError) {
            video->file=nullptr;
            video->headers=0;
            video->playing=0;
        }
    }
    for (std::int32_t n=0;n<services.state.players.count;++n)
        if (services.state.players.entries[n]==video) { services.state.players.erase(n); break; }
    if (flags&1) services.foundation.ReleaseAnyMemory(video);
}
void __fastcall WaitVideoMicroseconds(std::int32_t budget) {
    auto& state = GameOggVideoServices::Required().state;
    auto& weights = state.weights;
    auto& players = state.players;
    const int count = players.count;
    if (count <= 0) return;
    if (count > weights.capacity) {
        auto* heap = weights.allocator;
        auto* data = heap->methods->reallocate(heap, weights.entries, count * sizeof(float));
        if (!data) throw std::bad_alloc();
        weights.entries = static_cast<float*>(data);
        weights.capacity = heap->methods->blockSize(heap, data) / sizeof(float);
    }
    weights.count = count;
    double pixels = 0;
    for (int i = 0; i < count; ++i) {
        const auto& player = *players.entries[i];
        const int area = player.playing ? player.width * player.height : 0;
        weights.entries[i] = float(area);
        pixels += area;
    }
    if (pixels <= 0) return;
    const float total = float(pixels);
    // New players created during advance have no weight until the next frame.
    for (int i = 0; i < count && i < players.count; ++i) {
        if (weights.entries[i] <= 0) continue;
        auto* player = players.entries[i];
        const int share = int(double(weights.entries[i]) / total * budget);
        player->methods->advance(player, share);
    }
}
} //namespace lrc::game
