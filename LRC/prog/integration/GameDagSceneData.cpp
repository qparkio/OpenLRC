#include "GameDagSceneData.h"
#include <cstring>

namespace lrc::game::dag_scene {
namespace {
using Source = NativeGameMaterialSource;
using Methods = NativeGameMaterialSourceMethods;

// A scene owns the strings. The ordinary material methods would attempt to
// free these through the process heap when changing the class name.
void __fastcall releaseView(Source*, void*, std::uint32_t) {}
void __fastcall setShader(Source* source, void*, const char* text) {
    auto& material = *static_cast<Material*>(source);
    material.shader = text ? text : "";
    source->shaderClass = material.shader.data();
}
int __fastcall slotCount(Source* source, void*) {
    return static_cast<Material*>(source)->extended ? 16 : 8;
}
std::uint32_t __fastcall texture(Source* source, void*, int slot) {
    if (slot < 0 || slot >= slotCount(source, nullptr)) return 0xffff;
    return slot < 8 ? source->textureTokens[slot] : static_cast<Material*>(source)->extraTokens[slot - 8];
}
void __fastcall setTexture(Source* source, void*, int slot, std::uint16_t token) {
    if (slot < 0 || slot >= slotCount(source, nullptr)) return;
    if (slot < 8) source->textureTokens[slot] = token;
    else static_cast<Material*>(source)->extraTokens[slot - 8] = token;
}

Methods materialMethods(Methods methods) {
    methods.destroy = reinterpret_cast<decltype(methods.destroy)>(&releaseView);
    methods.setShaderClass = reinterpret_cast<decltype(methods.setShaderClass)>(&setShader);
    methods.textureCount = reinterpret_cast<decltype(methods.textureCount)>(&slotCount);
    methods.textureToken = reinterpret_cast<decltype(methods.textureToken)>(&texture);
    methods.setTextureToken = reinterpret_cast<decltype(methods.setTextureToken)>(&setTexture);
    return methods;
}

void readNames(Chunk& data, std::vector<std::string>& names) {
    const auto count = data.take<std::uint16_t>();
    if (count > data.remaining) throw StreamError("Invalid DAG name count");
    names.reserve(names.size() + count);
    for (unsigned i = 0; i < count; ++i) names.emplace_back(data.name());
}
}

Material::Material(Chunk& data) : NativeGameMaterialSource{} {
    ConstructGameMaterialSource(this);
    static const auto viewMethods = materialMethods(*methods);
    methods = &viewMethods;
    label = data.name();
    name = label.data();

    float values[17]{};
    // File order: BGR ambient, diffuse, specular, emissive. Engine order:
    // RGBA diffuse, ambient, specular, emissive followed by specular power.
    for (const int offset : {4, 0, 8, 12}) {
        for (int c = 2; c >= 0; --c) values[offset + c] = data.take<std::uint8_t>() / 255.0f;
        values[offset + 3] = 1.0f;
    }
    values[16] = data.take<float>();
    std::memcpy(parameterWords, values, sizeof values);
    const auto flags = data.take<std::uint32_t>();
    extended = (flags & 0x80000000u) != 0;
    if (flags & 1u) sourceFlags |= 0x20; // two-sided
    textureIndices.fill(0xffff);
    extraTokens.fill(0xffff);
    if (extended) {
        data.read(textureIndices.data(), 32);
        data.skip(16);
    } else {
        data.read(textureIndices.data(), 16);
        data.read(textureOptions, sizeof textureOptions);
    }
    shader = data.name();
    shaderClass = shader.data();
    properties = data.text(data.remaining);
    script = properties.empty() ? nullptr : properties.data();
}

void Material::resolve(const std::vector<std::uint16_t>& tokens) {
    for (int slot = 0; slot < slotCount(this, nullptr); ++slot) {
        const auto id = textureIndices[slot];
        if (id == 0xffff) continue;
        if (id >= tokens.size()) throw StreamError("Invalid DAG texture index");
        setTexture(this, nullptr, slot, tokens[id]);
    }
}

void Document::load(std::uint32_t tag, Chunk& data, StaticSceneOptions options) {
    switch (tag) {
    case 2:
        if (!options.skipMaterials) materials.push_back(std::make_unique<Material>(data));
        break;
    case 3:
        if (!options.skipMaterials) readNames(data, textures);
        break;
    case 4:
        readNames(data, labels);
        break;
    case 5: {
        if (data.remaining % 6) throw StreamError("Invalid DAG note track");
        auto& track = notes.emplace_back();
        track.resize(data.remaining / 6);
        for (auto& note : track) {
            note.keyLabelId = data.take<std::uint16_t>();
            note.fileWord = data.take<std::uint32_t>();
        }
        break;
    }
    }
}

void Document::resolve(StaticSceneOptions options) {
    if (labels.size() > 0xffff || textures.size() > 0xffff)
        throw StreamError("Too many DAG names");
    for (int i = 0; i < int(labels.size()); ++i) labelIds.push_back(i);
    rows.resize(notes.size());
    for (std::size_t i = 0; i < rows.size(); ++i) {
        for (auto& note : notes[i]) {
            if (note.keyLabelId >= labelIds.size()) throw StreamError("Invalid DAG key label");
            note.keyLabelId = labelIds[note.keyLabelId];
        }
        std::stable_sort(notes[i].begin(), notes[i].end(), [](const auto& a, const auto& b) {
            return std::int32_t(a.fileWord) < std::int32_t(b.fileWord);
        });
        borrow(rows[i], notes[i]);
        rowPointers.push_back(&rows[i]);
    }

    std::vector<std::uint16_t> tokens;
    tokens.reserve(textures.size());
    for (const auto& name : textures) {
        const auto token = options.textureId ? options.textureId(name.c_str()) : std::uint16_t(tokens.size());
        tokens.push_back(token);
    }
    for (auto& source : materials) source->resolve(tokens);
}
}
