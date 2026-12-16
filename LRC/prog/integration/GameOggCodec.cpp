#include "GameOggCodec.h"
#include <cstring>

namespace lrc::game {
namespace {
theora_info expandedInfo(const NativeTheoraInfo& native) {
    theora_info expanded;
    std::memcpy(&expanded, &native, sizeof(native));
    //Native587600 reads five trailing bits without a separate pixel-format
    //word. The available vendor decoder has the newer0x68 info; its use here
    //is an explicit4:2:0 ABI adapter, not recovered original decoder internals.
    expanded.pixelformat = OC_PF_420;
    return expanded;
}
}
void InitializeNativeTheoraInfo(NativeTheoraInfo& info) { std::memset(&info, 0, sizeof(info)); }
void ClearNativeTheoraInfo(NativeTheoraInfo& info) {
    auto expanded = expandedInfo(info);
    theora_info_clear(&expanded);
    std::memset(&info, 0, sizeof(info));
}
std::int32_t DecodeNativeTheoraHeader(NativeTheoraInfo& info, theora_comment& comment, ogg_packet& packet) {
    auto expanded = expandedInfo(info);
    const auto result = theora_decode_header(&expanded, &comment, &packet);
    std::memcpy(&info, &expanded, sizeof(info));
    return result;
}
std::int32_t InitializeNativeTheoraDecoder(theora_state& decoder, NativeTheoraInfo& info) {
    auto expanded = expandedInfo(info);
    //The vendor decoder copies info into its own allocation; it does not
    //retain the temporary expanded record. There is one decoder state.
    const auto result = theora_decode_init(&decoder, &expanded);
    std::memcpy(&info, &expanded, sizeof(info));
    return result;
}
} //namespace lrc::game
