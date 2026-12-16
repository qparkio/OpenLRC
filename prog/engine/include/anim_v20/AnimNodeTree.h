#pragma once
#include "../../recovery/foundation.h"
#include <array>
#include <string>
#include <vector>

namespace dagor::animation {

using NodeTransform=std::array<float,12>;
struct GeometryNode {
    std::string name;
    int parent=-1;
    NodeTransform local{},world{};
    // The relocation loader preserves these fields, but the child-list
    // element format is outside the world-transform operations below.
    std::uint32_t childDataOffset=0,childCount=0;
};

// A semantic owner of the original 112-byte geometry nodes. Native nodes use
// parent pointers at +08, local/world matrices at +0C/+3C and a name at +6C.
// Host pointers are not stored in 32-bit fields or treated as serialized data.
class GeometryNodeTree {
public:
    // Host construction adapter. No native constructor address is claimed.
    GeometryNodeTree()=default;
    explicit GeometryNodeTree(std::vector<GeometryNode> nodes):nodes_(std::move(nodes)) {}
    int count() const noexcept {return static_cast<int>(nodes_.size());}
    GeometryNode& node(int index) {return nodes_.at(index);}
    const GeometryNode& node(int index) const {return nodes_.at(index);}
    int find(const char* name) const; // 00703804, first ASCII-CI match
    // The original stores count() as the fully-calculated sentinel; otherwise
    // this is the last calculated index. Negative values require root refresh.
    int validThrough() const noexcept {return validThrough_;}
    void calculateAll(); // 0070385C
    void calculateThrough(int index); // 00703AFC
    void invalidateAfter(int index) noexcept; // 00703E80, keeps index itself
    void invalidateAll() noexcept; // 00703EA0
    void load(lrc::foundation::ByteInput&); // 00703DB0, packed relocation format
    const std::vector<std::uint8_t>& sourcePayload() const noexcept {return payload_;}
private:
    void calculateNode(int index);
    std::vector<GeometryNode> nodes_;
    std::vector<std::uint8_t> payload_;
    int validThrough_=-1;
};
} // namespace dagor::animation
