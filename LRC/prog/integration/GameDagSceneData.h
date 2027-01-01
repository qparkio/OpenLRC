#pragma once
#include "GameStaticScene.h"
#include "GameSceneFileServices.h"
#include <algorithm>
#include <array>
#include <memory>
#include <string>
#include <vector>

namespace lrc::game::dag_scene {
using foundation::StreamError;

struct Chunk {
    foundation::ByteInput& input;
    std::uint32_t remaining;
    void read(void* data, std::uint32_t bytes) {
        if (bytes > remaining) throw StreamError("Truncated DAG field");
        if (bytes) input.Read(data, static_cast<std::int32_t>(bytes));
        remaining -= bytes;
    }
    template<class T> T take() {
        T result;
        read(&result, sizeof result);
        return result;
    }
    void skip(std::uint32_t bytes) {
        std::uint8_t buffer[1024];
        while (bytes) {
            const auto part = (std::min)(bytes, static_cast<std::uint32_t>(sizeof buffer));
            read(buffer, part);
            bytes -= part;
        }
    }
    std::string text(std::uint32_t length) {
        if (length > remaining) throw StreamError("Truncated DAG string");
        std::string value(length, '\0');
        read(value.data(), length);
        return value;
    }
    std::string name() { return text(take<std::uint8_t>()); }
    template<class Callback> void visit(Callback callback) {
        while (remaining) {
            const auto length = take<std::uint32_t>() & 0x3fffffffu;
            if (length < 4 || length > remaining) throw StreamError("Invalid DAG block");
            Chunk part{input, length};
            remaining -= length;
            const auto tag = part.take<std::uint32_t>();
            callback(tag, part);
            part.skip(part.remaining);
        }
    }
};

template<class T> void borrow(ScoreNativeTable<T>& view, std::vector<T>& source) {
    view.count = view.capacity = static_cast<std::int32_t>(source.size());
    view.entries = source.empty() ? nullptr : source.data();
}

struct Animation {
    template<int N> struct Key {
        std::int32_t time;
        std::array<float, N> value, incoming, outgoing;
    };
    NativeScoreTransform base{};
    NativeGameSceneAnimationLinks links{};
    std::array<NativeGameSceneAnimationKeys, 3> samples{};
    std::vector<NativeGameSceneAnimationChannel> channels;
    std::vector<Key<3>> position, scale;
    std::vector<Key<4>> orientation;

    void load(Chunk& data);
    void sample(NativeScoreTransform&, std::int32_t time) const;
};

// DAG materials are borrowed views into the lifetime of a single file.
// Legacy DAGs store eight texture indices followed by eight float options.
// The 16-texture variant instead stores sixteen indices and reserved words.
struct Material : NativeGameMaterialSource {
    std::string label, properties, shader;
    std::array<std::uint16_t, 16> textureIndices;
    std::array<std::uint16_t, 8> extraTokens;
    bool extended;

    explicit Material(Chunk&);
    void resolve(const std::vector<std::uint16_t>& tokens);
};

struct Document {
    using Notes = std::vector<NativeGameSceneRow>;
    std::vector<std::unique_ptr<Material>> materials;
    std::vector<std::string> textures, labels;
    std::vector<std::int32_t> labelIds;
    std::vector<Notes> notes;
    std::vector<NativeGameSceneRows> rows;
    std::vector<NativeGameSceneRows*> rowPointers;

    void load(std::uint32_t tag, Chunk&, StaticSceneOptions);
    void resolve(StaticSceneOptions);
};
}
