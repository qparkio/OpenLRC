#include "GameLegacyTextureScript.h"
#include "GameTrackStorage.h"
#include "integration/GameActorStorage.h"
#include "integration/GameDataBlockFiles.h"
#include "include/native_dx9_texture_dispatch.h"
#include "recovery/foundation_string_format.h"
#include "recovery/resource_paths.h"
#include <cstring>
#include <memory>
#include <string>

namespace lrc::game {
namespace {
using Script = NativeLegacyTextureScriptParser;
using Parser = NativeLegacyBParser;
using Methods = NativeLegacyBParserMethods;
using Animation = NativeLegacyTextureAnimation;
using Factory = NativeLegacyTextureFactory;
using lrc_score_host::assignString;
using track_storage::Text;
using namespace texture_script;
constexpr const char* animFile = "../..\\prog/engine/core\\animtex.cpp";

struct StopParser {};
GameLegacyMaterialTextureServices& services() {
    return GameLegacyMaterialTextureServices::Required();
}
void loading(int line) {
    resources::SetResourceLoadingSource(services().dtx.textures.loading, animFile, line);
}
int __fastcall scriptKeyword(Parser*, void*, const char* text) {
    static constexpr struct {
        const char* text;
        Token kind;
    } names[] = {{"rate", Rate},       {"tex", Texture},          {"u", U},           {"v", V},
                 {"wrap", Wrap},       {"clamp", Clamp},          {"border", Border}, {"quality", Quality},
                 {"lodbias", LodBias}, {"anisotropy", Anisotropy}};
    for (const auto& name : names)
        if (!_stricmp(text, name.text)) return name.kind;
    return Identifier;
}
void __fastcall scriptDiagnostic(Parser* p, void*, int kind, const char* text, int) {
    auto* script = reinterpret_cast<Script*>(p);
    assignString(&script->diagnosticText, text);
    if (kind == 0 || kind == 1) throw StopParser{};
}
void __fastcall destroyScript(Parser* p, void*, std::uint32_t flags) {
    DestroyLegacyTextureScriptParserMembers(reinterpret_cast<Script*>(p));
    if (flags & 1) lrc_score_host::releaseAnyMemory(p);
}

struct DeleteAnimation {
    void operator()(Animation* a) const { DestroyLegacyTextureAnimation(a, 1); }
};
using AnimationOwner = std::unique_ptr<Animation, DeleteAnimation>;
AnimationOwner newAnimation(bool fromScript, bool required) {
    auto& host = services().foundation;
    const int line = fromScript ? 0x2d2 : 0x300;
    auto* heap = host.RequiredScoreAllocator();
    AnimationOwner a(static_cast<Animation*>(heap->methods->allocate(heap, sizeof(Animation))));
    if (a) {
        a->frames.initialize(heap);
        a->frameIndices.initialize(heap);
        a->framesPerSecond = 25;
    } else if (required) {
        auto& d = host.Diagnostics();
        d.SetContext(animFile, line);
        d.FatalWithShutdown("verify failed in %s:%i,%s() :\n\"%s\"\n", animFile, line,
                            fromScript ? "_load_texture_anim" : "load_texture_anim", "0");
    }
    return a;
}
template <class T> void compact(ScoreNativeTable<T>& table) {
    auto* memory = table.allocator;
    if (!table.entries) return;
    memory->methods->shrink(memory, table.entries, table.count * sizeof(T));
    table.capacity = memory->methods->blockSize(memory, table.entries) / sizeof(T);
}
std::string resolve(const char* name) {
    auto& host = services().foundation;
    return textures::ResolveDtxFilename(name ? name : "", host.Files(), host.StringBackend());
}
void resetQuality(Factory& factory) {
    auto& state = services().state;
    factory.field04 = state.factoryField04;
    factory.field08 = state.factoryField08;
}
void prepareFrame(Script& script, dagor_native::dx9::TextureResourceRecord* frame) {
    const auto& m = *static_cast<const dagor_native::dx9::TextureCommonMethods*>(frame->methods);
    m.SetAddressU(frame, script.addressU);
    m.SetAddressV(frame, script.addressV);
    m.SetBorderColor(frame, script.borderColor);
    if (script.setLodBias) {
        std::uint32_t bits;
        std::memcpy(&bits, &script.lodBias, sizeof(bits));
        m.SetLodBiasBits(frame, bits);
    }
    const double level = double(script.anisotropyMultiplier) * services().video.anisotropy;
    m.SetAnisotropy(frame, level >= INT32_MIN && level < 2147483648.0 ? static_cast<int>(level) : INT32_MIN);
}
void addFrame(Script& script, const std::string& relativeName) {
    std::string path = Text(script.directory);
    path += relativeName;
    path = foundation::paths::Normalize(path.c_str());
    auto& names = script.frameNames;
    auto& animation = *script.animation;
    int index = 0;
    while (index < names.count && _stricmp(Text(names.entries[index]), path.c_str()) != 0)
        ++index;
    if (index == names.count) {
        const int slot = AppendActorSlot(names, 8);
        auto& name = names.entries[slot];
        track_storage::Initialize(name, true);
        assignString(&name, path.c_str());
        auto& frames = animation.frames;
        const int at = AppendActorSlot(frames, 32);
        frames.entries[at] = nullptr;
        loading(0x1fb);
        auto* frame = script.factory->methods->load(script.factory, path.c_str(), script.required);
        frames.entries[at] = frame;
        loading(0x1fd);
        if (frame) prepareFrame(script, frame);
    }
    AppendActorRecord(animation.frameIndices, index, 32);
}

// A frame template receives one Win32 integer. Do not let a malformed
// filename consume further arguments from the formatter's stack.
bool frameFormat(const char* text) {
    bool used = false;
    for (const char* p = text; *p; ++p) {
        if (*p != '%') continue;
        if (*++p == '%') continue;
        if (used) return false;
        used = true;
        while (*p && std::strchr("+- #0", *p))
            ++p;
        for (int i = 0; i < 2; ++i) {
            if (i && *p != '.') break;
            p += i;
            int width = 0;
            while (*p >= '0' && *p <= '9') {
                width = 10 * width + *p++ - '0';
                if (width > 1023) return false;
            }
        }
        if (*p == 'l' || *p == 'h') ++p;
        if (!*p || !std::strchr("diuoxXc", *p)) return false;
    }
    return true;
}

class ScriptReader {
    Script& script;
    Parser& p;
    const Methods& m;
    Factory& factory;
    int next() { return m.readToken(&p); }
    int nextNonEmpty() {
        int token;
        do
            token = next();
        while (token == LineBreak);
        return token;
    }
    const char* text() const { return Text(p.currentText); }
    void fail(const char* reason) {
        m.reportError(&p, reason);
        throw StopParser{};
    }
    void require(int token, const char* reason) {
        if (next() != token) fail(reason);
    }
    int integer() {
        require(Integer, "expected integer number");
        return p.integer;
    }
    std::uint32_t color() {
        std::uint32_t value = 0;
        for (int shift : {16, 8, 0, 24}) {
            const auto component = static_cast<std::uint32_t>(integer());
            if (component > 255) fail("expected number in range 0..255");
            value |= component << shift;
            if (shift != 24) require(Comma, "expected ,");
        }
        return value;
    }
    void textureOptions() {
        for (;;) {
            const int axis = next();
            if (axis == LineBreak || axis == End) {
                m.rollBack(&p);
                return;
            }
            int mode = axis;
            if (axis == U || axis == V) {
                require(Colon, "expected :");
                mode = next();
            }
            int address;
            if (mode == Wrap)
                address = 1;
            else if (mode == Clamp)
                address = 3;
            else if (mode == Border) {
                address = 4;
                script.borderColor = color();
            } else {
                fail(axis == U || axis == V ? "unknown UV parameter" : "unknown texture parameter");
                return;
            }
            if (axis != V) script.addressU = address;
            if (axis != U) script.addressV = address;
        }
    }
    void bias() {
        int token = next();
        const bool negative = token == Minus;
        if (negative) token = next();
        if (token == Quoted && (!_stricmp(text(), "def") || !_stricmp(text(), "default"))) {
            script.setLodBias = 0;
            return;
        }
        if (token != Integer && token != Real) fail("expected 'def' or 'default' or numeric value");
        script.setLodBias = 1;
        script.lodBias = negative ? -p.real : p.real;
    }
    void qualityValue(int token, bool selected, const char* group) {
        if (token == Integer) {
            if (group) {
                const auto& callbacks = *factory.methods;
                auto notify = !_stricmp(group, "low")      ? callbacks.lowQuality
                              : !_stricmp(group, "medium") ? callbacks.mediumQuality
                              : !_stricmp(group, "high")   ? callbacks.highQuality
                                                           : nullptr;
                if (notify) notify(&factory, std::strlen(text()));
            }
            if (selected) factory.field04 = factory.field08 = p.integer;
        } else if (token == LeftParen) {
            // The original grammar reads two integers after '('.
            const auto first = integer();
            const auto second = integer();
            if (selected) {
                factory.field04 = first;
                factory.field08 = second;
            }
        } else
            fail("unexpected directive");
    }
    void quality() {
        int token = next();
        if (token == Integer || token == LeftParen) {
            qualityValue(token, true, nullptr);
            return;
        }
        if (token != LeftBrace) fail("expected '(' or '{' or integer");
        const auto* requested = services().video.textureQuality.CStr();
        while ((token = nextNonEmpty()) != RightBrace) {
            if (token != Identifier && token != Quoted) fail("expected string");
            const std::string first = text();
            bool selected = false;
            do {
                if (!_stricmp(text(), requested)) selected = true;
                token = nextNonEmpty();
            } while (token == Identifier || token == Quoted);
            if (token == RightBrace) return;
            qualityValue(token, selected, first.c_str());
        }
    }
    void directive() {
        switch (next()) {
        case Rate:
            next();
            if (p.kind != Integer && p.kind != Real) fail("expected number");
            script.animation->framesPerSecond = p.real;
            break;
        case Texture:
            textureOptions();
            break;
        case Quality:
            quality();
            break;
        case LodBias:
            bias();
            break;
        case Anisotropy:
            next();
            if (p.kind == Integer || p.kind == Real) script.anisotropyMultiplier = p.real;
            break;
        default:
            fail("unknown directive");
        }
        if (next() != LineBreak && p.kind != End) fail("unexpected parameters");
    }
    void sequence() {
        p.skipLineBreaks = 1;
        require(Quoted, "expected string");
        const std::string format = text();
        if (!frameFormat(format.c_str())) fail("invalid frame format");
        auto& host = services().foundation;
        foundation::StringBuffer frame(host.StringBackend());
        const auto filename = [&](int number) {
            foundation::StringPrintf(frame, host.FormatWorkspace(), 256, format.c_str(), number);
            return std::string(frame.CStr());
        };
        while (next() != Semicolon && p.kind != End) {
            if (p.kind != Integer) fail("expected integer number or ;");
            const int first = p.integer;
            int last = first;
            int step = 1;
            switch (next()) {
            case Minus:
                last = integer();
                if (first > last) step = -1;
                break;
            case Comma:
                step = integer() - first;
                if (!step) fail("frame step can't be zero");
                require(Minus, "expected -");
                last = integer();
                if ((last < first && step > 0) || (last > first && step < 0)) fail("invalid frame step");
                break;
            case Multiply: {
                const int repetitions = integer();
                const auto path = filename(first);
                for (int i = 0; i < repetitions; ++i)
                    addFrame(script, path);
                continue;
            }
            default:
                m.rollBack(&p);
                break;
            }
            for (std::int64_t i = first; step > 0 ? i <= last : i >= last; i += step)
                addFrame(script, filename(static_cast<int>(i)));
        }
        p.skipLineBreaks = 0;
    }
    void literal() {
        p.skipSpace = p.skipComments = 0;
        std::string name = p.kind == LogicalNot ? Text(script.stem) : text();
        while (next() != End && p.kind != LineBreak) {
            if (p.kind == Comment && text()[1] == '/') break;
            if (p.currentText.count > 1) name.append(p.currentText.characters, p.currentText.count - 1);
        }
        p.skipSpace = p.skipComments = 1;
        addFrame(script, foundation::paths::Normalize(name.c_str()));
    }

  public:
    explicit ScriptReader(Script& s)
        : script(s), p(s.parser), m(*static_cast<const Methods*>(p.base.methods)), factory(*s.factory) {}
    void read() {
        p.skipLineBreaks = 0;
        resetQuality(factory);
        script.anisotropyMultiplier = 0.5f;
        while (next() != End) {
            switch (p.kind) {
            case LineBreak:
                break;
            case At:
                sequence();
                break;
            case Plus:
                directive();
                break;
            default:
                literal();
                break;
            }
        }
    }
};

struct ScopedParser {
    Script value;
    ScopedParser() { ConstructLegacyTextureScriptParser(&value); }
    ~ScopedParser() { DestroyLegacyTextureScriptParserMembers(&value); }
    ScopedParser(const ScopedParser&) = delete;
    ScopedParser& operator=(const ScopedParser&) = delete;
};
Animation* loadScript(const std::string& filename, Factory& factory, std::uint8_t required) {
    const auto path = resolve(filename.c_str());
    ScopedParser owner;
    Script& script = owner.value;
    loading(0x2c5);
    bool opened = false;
    int errorLine = 0x2c8;
    try {
        opened = script.input.methods->loadFile(&script.input, path.c_str()) != 0;
    } catch (const StopParser&) {
        errorLine = 0x2cc;
    }
    if (!opened) {
        if (required) {
            auto& d = services().foundation.Diagnostics();
            d.SetContext(animFile, errorLine);
            d.FatalWithShutdown("Error loading %s", path.c_str());
        }
        return nullptr;
    }
    const auto leaf = path.find_last_of("/\\:") + 1;
    const auto directory = foundation::paths::WithTrailingSeparator(path.substr(0, leaf).c_str());
    assignString(&script.directory, directory.c_str());
    const char* name = path.c_str() + leaf;
    const char* extension = GameFileExtension(name);
    assignString(&script.stem, std::string(name, extension ? extension - name : std::strlen(name)).c_str());
    auto animation = newAnimation(true, required != 0);
    if (!animation) return nullptr;
    script.animation = animation.get();
    script.factory = &factory;
    script.required = required;
    loading(0x2d5);
    struct RestoreQuality {
        Factory& factory;
        ~RestoreQuality() { resetQuality(factory); }
    };
    {
        RestoreQuality restore{factory};
        try {
            ScriptReader(script).read();
        } catch (const StopParser&) {
            // Optional scripts retain frames read before a syntax error.
            if (required) {
                auto& d = services().foundation.Diagnostics();
                d.SetContext(animFile, 0x2d7);
                d.FatalWithShutdown("Error in animated texture script:\n%s", Text(script.diagnosticText));
            }
        }
        loading(0x2d9);
        if (factory.methods->finishScript) factory.methods->finishScript(&factory, path.c_str());
    }
    compact(animation->frames);
    compact(animation->frameIndices);
    return animation.release();
}
} // namespace

const NativeLegacyBParserMethods& LegacyTextureScriptParserMethods() noexcept {
    static const Methods methods = [] {
        Methods m = LegacyBParserMethods();
        m.destroy = reinterpret_cast<decltype(m.destroy)>(&destroyScript);
        m.keyword = reinterpret_cast<decltype(m.keyword)>(&scriptKeyword);
        m.diagnostic = reinterpret_cast<decltype(m.diagnostic)>(&scriptDiagnostic);
        return m;
    }();
    return methods;
}
NativeLegacyTextureScriptParser* __fastcall ConstructLegacyTextureScriptParser(Script* script) {
    *script = {};
    ConstructLegacyBParser(&script->parser, nullptr, nullptr);
    auto& p = script->parser.base;
    p.methods = &LegacyTextureScriptParserMethods();
    ConstructLegacyParserInput(&script->input, nullptr, nullptr);
    try {
        track_storage::Initialize(script->diagnosticText, true);
        track_storage::Initialize(script->directory, true);
        track_storage::Initialize(script->stem, true);
        script->frameNames.initialize(lrc_score_host::defaultAllocator);
        p.methods->bindInput(&p, &script->input);
        script->required = 1;
        script->addressU = script->addressV = 1;
        return script;
    } catch (...) {
        DestroyLegacyTextureScriptParserMembers(script);
        throw;
    }
}
void __fastcall DestroyLegacyTextureScriptParserMembers(Script* script) {
    track_storage::ClearStrings(script->frameNames);
    track_storage::Release(script->stem);
    track_storage::Release(script->directory);
    track_storage::Release(script->diagnosticText);
    script->input.methods->destroy(&script->input, 0);
    LegacyBParserMethods().destroy(&script->parser, 0);
}

NativeLegacyTextureAnimation* LoadLegacyTextureAnimation(const char* name, Factory* factory,
                                                         std::uint8_t required) {
    const auto path = resolve(name);
    NativeLegacyDdsTextureFactory fallback{};
    fallback.methods = &LegacyDdsTextureFactoryMethods();
    fallback.flags = 0x4c0;
    if (factory)
        resetQuality(*factory);
    else
        factory = &fallback;
    const char* extension = GameFileExtension(path.c_str());
    if (extension && !_stricmp(extension, ".ta")) return loadScript(path, *factory, required);
    const auto scriptName = path.substr(0, extension ? extension - path.c_str() : path.size()) + ".ta";
    loading(extension ? 0x2f2 : 0x2f7);
    if (services().foundation.Files().Exists(scriptName.c_str(), 0))
        return loadScript(scriptName, *factory, required);

    loading(0x2fd);
    auto animation = newAnimation(false, required != 0);
    if (!animation) return nullptr;
    loading(0x303);
    AppendActorRecord(animation->frameIndices, 0, 1);
    auto& frames = animation->frames;
    const int first = AppendActorSlot(frames, 1);
    frames.entries[first] = nullptr;
    frames.entries[first] = factory->methods->load(factory, path.c_str(), required);
    loading(0x305);
    if (!frames.entries[first]) return nullptr;
    return animation.release();
}
} // namespace lrc::game
