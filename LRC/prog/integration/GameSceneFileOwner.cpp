#include "GameSceneFileDependencies.h"
#include "GameActorStorage.h"
#include "GameShaderStorage.h"
#include "memory/MemoryManagers.h"
#include <algorithm>
#include <new>
#include <utility>

namespace lrc::game {
namespace {
using Node = NativeGameSectorNode;
using Tree = NativeGameSectorTree;
using Builder = NativeGameSceneBuilder;
using Rows = NativeGameSceneRows;
using lrc_score_host::releaseAnyMemory;

GameSceneFileNativeDependencies& reader() {
    return GameSceneFileServices::Required().native;
}

// The DAG reader stores file identifiers in the mesh until the entire tree
// has loaded. Only class 2 has these two lists. A missing target becomes null.
struct MeshTarget {
    std::uint32_t parameters[4];
    std::uintptr_t node;
};
struct Mesh : NativeGameSectorObject {
    ScoreNativeTable<std::uintptr_t>* bones;
    ScoreNativeTable<MeshTarget> targets;
};
static_assert(sizeof(MeshTarget) == 20 && sizeof(Mesh) == 28);

Node* findNode(Node* node, std::int32_t identifier) {
    if (!node || node->identifier == identifier) return node;
    for (int i = 0; i < node->children.count; ++i)
        if (auto* found = findNode(node->children.entries[i], identifier)) return found;
    return nullptr;
}

void linkMeshes(Node* node, Node* root) {
    if (!node) return;
    if (node->object && node->object->methods->isClass(node->object, 2)) {
        auto* mesh = static_cast<Mesh*>(node->object);
        auto resolve = [root](std::uintptr_t& id) {
            id = reinterpret_cast<std::uintptr_t>(findNode(root, std::int32_t(id)));
        };
        for (int i = 0; i < mesh->targets.count; ++i)
            resolve(mesh->targets.entries[i].node);
        if (auto* bones = mesh->bones)
            for (int i = 0; i < bones->count; ++i)
                resolve(bones->entries[i]);
    }
    for (int i = 0; i < node->children.count; ++i)
        linkMeshes(node->children.entries[i], root);
}

int builderError(Builder& builder) {
    using ErrorCallback = void(__thiscall*)(Builder*, const char*);
    reinterpret_cast<ErrorCallback>(builder.methods[0])(&builder, builder.filename);
    return 0;
}

Node* newNode() {
    auto* heap = lrc_score_host::scoreAllocator;
    auto* storage = heap->methods->allocate(heap, sizeof(Node));
    return storage ? ConstructGameSectorNode(new (storage) Node) : nullptr;
}

void freeText(const char* text) {
    auto* heap = lrc_score_host::stringAllocator;
    if (text) heap->methods->release(heap, const_cast<char*>(text));
}

struct SceneBuilder : Builder {
    SceneBuilder(const char* file, Tree* destination, std::uint32_t flags, std::uint32_t fatal) {
        ConstructGameSceneBuilder(this, nullptr, file, destination, flags, fatal);
    }
    ~SceneBuilder() { DestroyGameSceneBuilder(this); }
};
} // namespace

int __fastcall LoadGameSectorTree(const char* file, Tree* tree, std::uint32_t flags, std::uint32_t fatal) {
    SceneBuilder builder(file, tree, flags, fatal);
    if (!reader().ParseSceneFile(file, builder)) return 0;
    if (!builder.root) {
        if (builder.fatal) {
            auto& diagnostic = GameSceneFileServices::Required().foundation.Diagnostics();
            diagnostic.SetContext("../..\\prog/engine/core\\loadnode.cpp", 0x24f);
            diagnostic.FatalWithShutdown("invalid scene <%s>: no root node", file);
        }
        return 0;
    }
    tree->root = std::exchange(builder.root, nullptr);
    linkMeshes(tree->root, tree->root);
    for (int i = 0; i < tree->sceneRows.count; ++i)
        if (auto* rows = tree->sceneRows.entries[i]) SortGameSceneRows(rows);
    return 1;
}

void __fastcall DestroyGameSectorNode(Node* node) {
    for (int i = 0; i < node->children.count; ++i)
        if (auto* child = node->children.entries[i]) DeleteGameSectorNode(child, nullptr, 1);
    if (auto* object = node->object) object->methods->destroy(object, 1);
    ReleaseGameMaterialSource(node->material);
    freeText(node->name);
    freeText(node->script);
    if (node->animation) DeleteGameSceneAnimationLinks(node->animation, nullptr, 1);
    if (auto* controller = node->controller) controller->methods->deleteOwned(controller, 1);
    node->children.release();
}

void __fastcall DeleteGameSectorNode(Node* node, void*, std::uint32_t flags) {
    DestroyGameSectorNode(node);
    if (flags & 1) releaseAnyMemory(node);
}

void __fastcall DeleteGameSceneAnimationLinks(NativeGameSceneAnimationLinks* links, void*,
                                              std::uint32_t flags) {
    reader().DestroyAnimationLinks(*links);
    if (flags & 1) releaseAnyMemory(links);
}

void __fastcall DeleteGameSceneRows(Rows* rows, void*, std::uint32_t flags) {
    rows->release();
    if (flags & 1) releaseAnyMemory(rows);
}

void __fastcall DestroyGameSectorTree(Tree* tree) {
    tree->methods = &GameSectorTreeMethods();
    if (tree->root) DeleteGameSectorNode(tree->root, nullptr, 1);
    tree->root = nullptr;
    for (int i = 0; i < tree->nameIds.count; ++i)
        if (tree->nameIds.entries[i] != -1) reader().ReleaseKeyLabel(tree->nameIds.entries[i]);
    for (int i = 0; i < tree->sceneRows.count; ++i)
        if (auto* rows = tree->sceneRows.entries[i]) DeleteGameSceneRows(rows, nullptr, 1);
    tree->sceneRows.release();
    tree->nameIds.release();
}

Builder* __fastcall ConstructGameSceneBuilder(Builder* builder, void*, const char* filename, Tree* tree,
                                              std::uint32_t flags, std::uint32_t fatal) {
    builder->methods = GameSceneBuilderMethods();
    builder->textures.initialize(lrc_score_host::defaultAllocator);
    builder->materials.initialize(lrc_score_host::defaultAllocator);
    builder->stack.initialize(lrc_score_host::defaultAllocator);
    builder->root = builder->current = nullptr;
    builder->destination = tree;
    builder->itemCount = builder->keyCount = 0;
    builder->itemName = nullptr;
    builder->rawKeys = nullptr;
    builder->filename = filename;
    builder->flags = flags;
    builder->fatal = std::uint8_t(fatal);
    return builder;
}

void __fastcall DestroyGameSceneBuilder(Builder* builder) {
    if (builder->root) DeleteGameSectorNode(builder->root, nullptr, 1);
    for (int i = 0; i < builder->materials.count; ++i)
        ReleaseGameMaterialSource(builder->materials.entries[i]);
    builder->stack.release();
    builder->materials.release();
    builder->textures.release();
}

int __fastcall BeginGameSceneBuilderNode(Builder* builder) {
    if (!builder->root) {
        builder->root = builder->current = newNode();
        return builder->root ? 1 : builderError(*builder);
    }

    // Children are allocated before their data arrives. Index -1 means the
    // next node is the first child. Climb past every exhausted sibling list.
    auto& stack = builder->stack;
    while (stack.count) {
        int index = ++stack.entries[stack.count - 1];
        auto* parent = index == 0 ? builder->current : builder->current->parent;
        if (!parent) return builderError(*builder);
        if (index < parent->children.count) {
            builder->current = parent->children.entries[index];
            return 1;
        }
        builder->current = parent;
        --stack.count;
    }
    return 1;
}

int __fastcall CreateGameSceneBuilderChildren(Builder* builder) {
    auto* parent = builder->current;
    try {
        AppendActorRecord(builder->stack, -1, 8);
    } catch (const std::bad_alloc&) {
        return builderError(*builder);
    }
    for (int i = 0; i < parent->children.count; ++i) {
        auto* child = newNode();
        if (!child) return builderError(*builder);
        parent->children.entries[i] = child;
        child->parent = parent;
    }
    return 1;
}

int __fastcall SetGameSceneBuilderNodeInfo(Builder* builder, void*, const char* name,
                                           std::uint16_t identifier, int childCount,
                                           std::uint32_t fileFlags) {
    auto& node = *builder->current;
    if (childCount) {
        try {
            ResizeGameShaderTable(node.children, childCount);
        } catch (const std::bad_alloc&) {
            return builderError(*builder);
        }
        std::fill_n(node.children.entries, childCount, nullptr);
    }
    node.identifier = identifier;
    if (name && *name) {
        auto& foundation = GameSceneFileServices::Required().foundation;
        node.name =
            memory::DuplicateString(name, foundation.CapturedAllocator(lrc_score_host::stringAllocator));
        if (!node.name) return builderError(*builder);
    }
    node.flags |= (fileFlags & 7) << 1;
    return 1;
}

int __fastcall SetGameSceneBuilderLocalMatrix(Builder* builder, void*, const NativeScoreTransform* local) {
    builder->current->local = *local;
    return 1;
}

int __fastcall SetGameSceneBuilderKeyLabel(Builder* builder, void*, int index, const char* label) {
    auto& ids = builder->destination->nameIds;
    if (index == 0) {
        try {
            ResizeGameShaderTable(ids, builder->itemCount);
        } catch (const std::bad_alloc&) {
            return builderError(*builder);
        }
        std::fill_n(ids.entries, ids.count, -1);
    }
    if (index < 0 || index >= ids.count) return builderError(*builder);
    ids.entries[index] = reader().RegisterKeyLabel(label);
    return 1;
}

int __fastcall SetGameSceneBuilderRawRow(Builder* builder, void*, int index, std::uint16_t label,
                                         std::uint32_t fileWord) {
    auto& tree = *builder->destination;
    auto& groups = tree.sceneRows;
    if (index == 0) {
        if (builder->itemCount <= 0) return builderError(*builder);
        auto* heap = lrc_score_host::scoreAllocator;
        auto* storage = heap->methods->allocate(heap, sizeof(Rows));
        if (!storage) return builderError(*builder);
        auto* rows = new (storage) Rows;
        rows->initialize(heap);
        try {
            ResizeGameShaderTable(*rows, builder->itemCount);
            AppendActorRecord(groups, rows, 8);
        } catch (const std::bad_alloc&) {
            DeleteGameSceneRows(rows, nullptr, 1);
            return builderError(*builder);
        }
    }
    if (!groups.count) return builderError(*builder);
    auto& rows = *groups.entries[groups.count - 1];
    if (index < 0 || index >= rows.count) return builderError(*builder);
    const auto id = label < tree.nameIds.count ? tree.nameIds.entries[label] : 0;
    rows.entries[index] = {std::uint32_t(id), fileWord};
    return 1;
}

int __fastcall SetGameSceneBuilderRowsIndex(Builder* builder, void*, std::uint16_t index) {
    builder->current->sceneRowsIndex = index;
    return 1;
}
} // namespace lrc::game
