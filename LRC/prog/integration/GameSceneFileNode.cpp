#include "GameSceneFileServices.h"
#include <cstring>

namespace lrc::game {
namespace {

static_assert(offsetof(NativeGameSectorNode, parent) == 0x10);
static_assert(offsetof(NativeGameSectorNode, local) == 0x14);
static_assert(offsetof(NativeGameSectorNode, world) == 0x44);
static_assert(offsetof(NativeGameSectorNode, flags) == 0x84);

// 006d6fbf..006d7167, the parent branch of UpdateWorld006d6f88.
// ECX is the node, EDX its parent. Keep the original x87 stack operations,
// float scratch stores and final DWORD copies in their original order.
// The caller's floating-point control word is used without modification.
__declspec(naked) void __fastcall EvaluateSectorNodeParentWorld(
    NativeGameSectorNode*, NativeGameSectorNode*) {
    __asm {
        PUSH EBX
        SUB ESP,0x34
        MOV EBX,ECX

        FLD dword ptr [EDX + 0x44]
        FLD ST(0)
        FLD dword ptr [EBX + 0x14]
        FMUL st(0), ST(1)
        FLD dword ptr [EDX + 0x50]
        FLD ST(0)
        FLD dword ptr [EBX + 0x18]
        FMUL st(0), ST(1)
        FXCH
        FADDP ST(4),ST(0)
        FLD dword ptr [EDX + 0x5c]
        FLD ST(0)
        FLD ST(1)
        FXCH
        FMUL dword ptr [EBX + 0x1c]
        FADDP ST(6),ST(0)
        FLD ST(3)
        FXCH ST(6)
        FSTP dword ptr [ESP]
        FLD ST(6)
        FMUL dword ptr [EBX + 0x20]
        FXCH ST(6)
        FMUL dword ptr [EBX + 0x24]
        FADDP ST(6),ST(0)
        FLD ST(1)
        FMUL dword ptr [EBX + 0x28]
        FADDP ST(6),ST(0)
        FLD ST(6)
        FXCH ST(6)
        FSTP dword ptr [ESP + 0xc]
        FLD ST(3)
        FXCH ST(6)
        FMUL dword ptr [EBX + 0x2c]
        FXCH ST(6)
        FMUL dword ptr [EBX + 0x30]
        FADDP ST(6),ST(0)
        FLD dword ptr [EBX + 0x34]
        FMUL st(0), ST(1)
        FXCH
        FADDP ST(6),ST(0)
        FXCH ST(5)
        FSTP dword ptr [ESP + 0x18]
        FLD dword ptr [EBX + 0x38]
        FMUL st(0), ST(6)
        FXCH ST(6)
        FADD dword ptr [EDX + 0x68]
        FXCH ST(3)
        FMUL dword ptr [EBX + 0x3c]
        FADDP ST(3),ST(0)
        FMUL dword ptr [EBX + 0x40]
        FADDP ST(2),ST(0)
        FXCH
        FSTP dword ptr [ESP + 0x24]
        FLD dword ptr [EDX + 0x48]
        FLD ST(0)
        FMULP ST(3),ST(0)
        FLD dword ptr [EDX + 0x54]
        FLD ST(0)
        FMULP ST(3),ST(0)
        FXCH ST(2)
        FADDP ST(3),ST(0)
        FLD ST(1)
        FLD dword ptr [EDX + 0x60]
        FLD ST(0)
        FMUL dword ptr [EBX + 0x1c]
        FADDP ST(5),ST(0)
        FLD ST(3)
        FXCH ST(5)
        FSTP dword ptr [ESP + 0x4]
        FLD ST(2)
        FMUL dword ptr [EBX + 0x20]
        FXCH ST(5)
        FMUL dword ptr [EBX + 0x24]
        FADDP ST(5),ST(0)
        FLD ST(0)
        FMUL dword ptr [EBX + 0x28]
        FADDP ST(5),ST(0)
        FLD ST(2)
        FXCH ST(5)
        FSTP dword ptr [ESP + 0x10]
        FXCH ST(2)
        FMUL st(0), ST(6)
        FXCH ST(4)
        FMUL dword ptr [EBX + 0x2c]
        FLD dword ptr [EBX + 0x30]
        FMUL st(0), ST(2)
        FXCH ST(2)
        FADDP st(1), st(0)
        FLD ST(2)
        FMUL st(0), ST(6)
        FADDP st(1), st(0)
        FSTP dword ptr [ESP + 0x1c]
        FXCH ST(3)
        FADD dword ptr [EDX + 0x6c]
        FXCH ST(2)
        FMUL dword ptr [EBX + 0x3c]
        FADDP ST(2),ST(0)
        FMUL dword ptr [EBX + 0x40]
        FADDP st(1), st(0)
        FSTP dword ptr [ESP + 0x28]
        FLD dword ptr [EDX + 0x4c]
        FLD dword ptr [EDX + 0x58]
        FMUL st(0), ST(2)
        FLD dword ptr [EBX + 0x14]
        FMUL st(0), ST(2)
        FLD dword ptr [EBX + 0x18]
        FMUL st(0), ST(2)
        FADDP st(1), st(0)
        FLD dword ptr [EDX + 0x64]
        FMUL st(0), ST(5)
        FLD dword ptr [EBX + 0x1c]
        FMUL st(0), ST(1)
        FADDP ST(2),ST(0)
        FXCH
        FSTP dword ptr [ESP + 0x8]
        FLD dword ptr [EBX + 0x20]
        FMUL st(0), ST(3)
        FLD dword ptr [EBX + 0x24]
        FMUL st(0), ST(3)
        FADDP st(1), st(0)
        FLD dword ptr [EBX + 0x28]
        FMUL st(0), ST(2)
        FADDP st(1), st(0)
        FSTP dword ptr [ESP + 0x14]
        FLD dword ptr [EBX + 0x2c]
        FMUL st(0), ST(3)
        FADDP ST(4),ST(0)
        FXCH ST(4)
        FADDP ST(3),ST(0)
        FXCH ST(2)
        FSTP dword ptr [ESP + 0x20]
        FMULP ST(3),ST(0)
        FXCH ST(2)
        FADD dword ptr [EDX + 0x70]
        MOV EDX,dword ptr [ESP]
        FXCH ST(2)
        FMUL dword ptr [EBX + 0x3c]
        FADDP ST(2),ST(0)
        FMUL dword ptr [EBX + 0x40]
        FADDP st(1), st(0)
        FSTP dword ptr [ESP + 0x2c]
        MOV dword ptr [EBX + 0x44],EDX
        MOV EDX,dword ptr [ESP + 0x4]
        MOV dword ptr [EBX + 0x48],EDX
        MOV EDX,dword ptr [ESP + 0x8]
        MOV dword ptr [EBX + 0x4c],EDX
        MOV EDX,dword ptr [ESP + 0xc]
        MOV dword ptr [EBX + 0x50],EDX
        MOV EDX,dword ptr [ESP + 0x10]
        MOV dword ptr [EBX + 0x54],EDX
        MOV EDX,dword ptr [ESP + 0x14]
        MOV dword ptr [EBX + 0x58],EDX
        MOV EDX,dword ptr [ESP + 0x18]
        MOV dword ptr [EBX + 0x5c],EDX
        MOV EDX,dword ptr [ESP + 0x1c]
        MOV dword ptr [EBX + 0x60],EDX
        MOV EDX,dword ptr [ESP + 0x20]
        MOV dword ptr [EBX + 0x64],EDX
        MOV EDX,dword ptr [ESP + 0x24]
        MOV dword ptr [EBX + 0x68],EDX
        MOV EDX,dword ptr [ESP + 0x28]
        MOV dword ptr [EBX + 0x6c],EDX
        MOV EDX,dword ptr [ESP + 0x2c]
        MOV dword ptr [EBX + 0x70],EDX

        ADD ESP,0x34
        POP EBX
        RET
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
