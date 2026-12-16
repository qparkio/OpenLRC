#include "GameSceneFileServices.h"
#include <cstring>

namespace lrc::game {
namespace {

static_assert(offsetof(NativeGameSectorNode, parent) == 0x10);
static_assert(offsetof(NativeGameSectorNode, local) == 0x14);
static_assert(offsetof(NativeGameSectorNode, world) == 0x44);
static_assert(offsetof(NativeGameSectorNode, flags) == 0x84);

// Matrices store three basis columns followed by translation.
void EvaluateSectorNodeParentWorld(NativeGameSectorNode* node, const NativeGameSectorNode* parent) {
    const auto& m = parent->world.columns;
    const auto& local = node->local.columns;
    for (int column = 0; column < 4; ++column) {
        const int base = 3 * column;
        for (int row = 0; row < 3; ++row) {
            const double translation = column == 3 ? m[9 + row] : 0;
            node->world.columns[base + row] = static_cast<float>(
                static_cast<double>(m[row]) * local[base] +
                static_cast<double>(m[3 + row]) * local[base + 1] +
                static_cast<double>(m[6 + row]) * local[base + 2] + translation);
        }
    }
}

} // namespace

void __fastcall UpdateGameSectorTree(NativeGameSectorNode* node) {
    std::uint32_t flags = node->flags;
    if ((flags & 1u) == 0) {
        if (auto* controller = node->controller) {
            controller->methods->evaluateNode(controller, node);
            flags = node->flags; //006d6fa9, after the callback.
        } else if (auto* parent = node->parent) {
            EvaluateSectorNodeParentWorld(node, parent);
        } else {
            //006d716c..006d71b1 copies all twelve DWORDs without arithmetic.
            std::memcpy(&node->world, &node->local, sizeof(node->world));
        }
        node->flags = flags | 1u;
    }

    // Both branches visit the children. The callback may alter the parent's
    // live Tab, so do not retain its count or entries across a recursive call.
    volatile auto& children = node->children;
    std::int32_t index = 0;
    if (children.count > 0) {
        do {
            NativeGameSectorNode** entries = children.entries;
            UpdateGameSectorTree(entries[index]);
            ++index;
        } while (index < children.count);
    }
}

NativeGameSectorNode* __fastcall ConstructGameSectorNode(
    NativeGameSectorNode* node) {
    //006d76e0 captures the current score allocator, without invoking its
    // initialization getter or initializing the separate world matrix.
    NativeScoreAllocator* allocator = lrc_score_host::scoreAllocator;
    node->children.entries = nullptr;
    node->children.count = 0;
    node->children.capacity = 0;
    node->children.allocator = allocator;
    node->parent = nullptr;
    node->object = nullptr;
    node->material = nullptr;
    node->name = nullptr;
    node->script = nullptr;
    node->animation = nullptr;
    node->controller = nullptr;
    node->flags = 0;
    node->identifier = -1;
    std::memset(&node->local, 0, sizeof(node->local));
    node->local.columns[8] = 1.0f;
    node->local.columns[4] = 1.0f;
    node->local.columns[0] = 1.0f;
    node->sceneRowsIndex = -1;
    return node;
}

NativeGameSectorNode* __fastcall FindGameSectorNode(
    NativeGameSectorNode* node, void*, const char* name) {
    //007ce5cd is the already recovered CRT _stricmp boundary.
    if (node->name && ::_stricmp(node->name, name) == 0) return node;

    volatile auto& children = node->children;
    std::int32_t index = 0;
    if (children.count > 0) {
        do {
            NativeGameSectorNode** entries = children.entries;
            if (auto* found = FindGameSectorNode(entries[index], nullptr, name))
                return found;
            ++index;
        } while (index < children.count);
    }
    return nullptr;
}

std::uint8_t __fastcall VisitGameSectorNodes(NativeGameSectorNode* node,
    void*, NativeGameSceneNodeVisitor* visitor, NativeGameSectorNode** result) {
    //006d7255 returns the whole EAX; -1 stops, whereas 1 records this node
    // and continues. The returned traversal byte is separate from that value.
    const std::int32_t disposition = visitor->methods->visit(visitor, node);
    if (result) *result = nullptr;
    if (disposition == -1) {
        if (result) *result = node;
        return 1;
    }
    if (disposition == 1 && result) *result = node;

    volatile auto& children = node->children;
    std::int32_t count = children.count;
    std::int32_t index = 0;
    if (count > 0) {
        do {
            NativeGameSectorNode** entries = children.entries;
            NativeGameSectorNode* child = entries[index];
            if (child) {
                NativeGameSectorNode* childResult;
                if (VisitGameSectorNodes(child, nullptr, visitor, &childResult)) {
                    if (result) *result = childResult;
                    return 1;
                }
                count = children.count; //006d7291, after a non-stopping call.
            }
            ++index;
        } while (index < count);
    }
    return 0;
}

} // namespace lrc::game
