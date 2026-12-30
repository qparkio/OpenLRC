#include "GameLegacyTextureScript.h"
#include "integration/GameActorStorage.h"
#include "recovery/foundation_file_streams.h"
#include <cstring>
#include <memory>
#include <string>

namespace lrc::game {
namespace {
using Parser = NativeLegacyParser;
using Input = NativeLegacyParserInput;
using Source = NativeLegacyParserSource;
using Position = NativeLegacyParserSourcePosition;
using lrc_score_host::defaultAllocator;
using lrc_score_host::stringAllocator;

void __fastcall noMemory(Input*) {
    const auto* file = "../..\\prog/engine/core\\bparser.cpp";
    auto& diagnostics = GameLegacyMaterialTextureServices::Required().foundation.Diagnostics();
    diagnostics.SetContext(file, 0xa2);
    diagnostics.FatalWithShutdown("verify failed in %s:%i,%s() :\n\"%s\"\n", file, 0xa2,
                                  "ParserFileInput::err_nomem", "0");
}
template <bool reading> void __fastcall fileError(Input* in, void*, const char* path) {
    if (!in->parser) return;
    std::string message = reading ? "error reading file " : "can't open file ";
    message += path ? path : "";
    in->parser->methods->error(in->parser, message.c_str());
}
std::uint32_t __fastcall noSource(Input* in) {
    return in->currentSource < 0 || in->currentSource >= in->sources.count;
}
std::uint32_t __fastcall atEnd(Input* in) {
    return noSource(in) || in->endOfSource;
}
void __fastcall bind(Input* in, void*, Parser* parser) {
    in->parser = parser;
    if (parser) {
        parser->methods->setSource(parser, in->currentSource);
        parser->methods->setPosition(parser, in->position);
    }
}
const char* __fastcall sourceName(Input* in, void*, int index) {
    return index >= 0 && index < in->sources.count ? in->sources.entries[index].name : nullptr;
}
int __fastcall findSource(Input* in, void*, const char* name) {
    if (name)
        for (int i = 0; i < in->sources.count; ++i) {
            const auto* existing = in->sources.entries[i].name;
            if (existing && std::strcmp(existing, name) == 0) return i;
        }
    return -1;
}

void releaseBytes(Source& source) {
    if (source.bytes) stringAllocator->methods->release(stringAllocator, source.bytes);
    source.bytes = nullptr;
    source.count = 0;
}
void __fastcall destroyInput(Input* in, void*, std::uint32_t flags) {
    in->savedSources.release();
    for (int i = 0; i < in->sources.count; ++i) {
        auto& src = in->sources.entries[i];
        if (src.name) stringAllocator->methods->release(stringAllocator, src.name);
        releaseBytes(src);
    }
    in->sources.release();
    if (flags & 1) lrc_score_host::releaseAnyMemory(in);
}
void setPosition(Input& in, Position p) {
    in.currentSource = p.source;
    in.position = p.position;
    if (auto* parser = in.parser) {
        const auto& methods = *parser->methods;
        methods.setSource(parser, p.source);
        methods.setLine(parser, p.line);
        methods.setColumn(parser, p.column);
        methods.setPosition(parser, p.position);
    }
}

std::uint32_t __fastcall select(Input* in, void*, int index) {
    if (index < 0 || index >= in->sources.count) return 0;
    if (in->currentSource >= 0) {
        Position current{in->currentSource, 1, 1, in->position};
        if (auto* p = in->parser) {
            current.line = p->methods->line(p);
            current.column = p->methods->column(p);
            // The input position includes bytes already read by the lexer.
            // Re-read that lookahead when returning to the suspended source.
            current.position -= p->methods->bufferedCount(p);
            p->methods->discardBuffer(p);
        }
        if (in->savedSources.append(current) < 0) {
            in->methods->outOfMemory(in);
            return 0;
        }
    }
    setPosition(*in, {index, 1, 1, 0});
    in->endOfSource = 0;
    if (in->parser) in->parser->methods->clearEndOfInput(in->parser);
    return 1;
}

std::uint32_t __fastcall nextCharacter(Input* in) {
    if (noSource(in)) return 0;
    if (in->endOfSource) {
        in->endOfSource = 0;
        bool keep = in->retainSources != 0;
        auto& saved = in->savedSources;
        for (int i = 0; i < saved.count && !keep; ++i)
            keep = saved.entries[i].source == in->currentSource;
        if (!keep) releaseBytes(in->sources.entries[in->currentSource]);
        if (!saved.count) {
            in->currentSource = -1;
            return 0;
        }
        setPosition(*in, saved.entries[--saved.count]);
    }
    auto& source = in->sources.entries[in->currentSource];
    if (in->position >= source.count) {
        in->endOfSource = 1;
        return 0;
    }
    return source.bytes[in->position++];
}

struct FreeBytes {
    void operator()(std::uint8_t* bytes) const { stringAllocator->methods->release(stringAllocator, bytes); }
};
using Bytes = std::unique_ptr<std::uint8_t, FreeBytes>;
Bytes allocate(Input* in, unsigned count) {
    auto* p =
        static_cast<std::uint8_t*>(stringAllocator->methods->allocate(stringAllocator, count ? count : 1));
    if (!p) in->methods->outOfMemory(in);
    return Bytes(p);
}
std::uint32_t useSource(Input* in, int index, const char* name, Bytes bytes, int count) {
    for (int i = 0; i < count; ++i)
        if (!bytes.get()[i] || bytes.get()[i] == 0x1a) bytes.get()[i] = ' ';
    if (index < 0) {
        Bytes label;
        if (name) {
            const auto size = std::strlen(name) + 1;
            label = allocate(in, size);
            if (!label) return 0;
            std::memcpy(label.get(), name, size);
        }
        try {
            index = AppendActorSlot(in->sources, 8);
        } catch (const std::bad_alloc&) {
            in->methods->outOfMemory(in);
            return 0;
        }
        in->sources.entries[index] = {reinterpret_cast<char*>(label.release()), nullptr, 0};
    }
    auto& source = in->sources.entries[index];
    source.bytes = bytes.release();
    source.count = static_cast<std::uint32_t>(count);
    return in->methods->selectSource(in, index);
}

std::uint32_t __fastcall loadBuffer(Input* in, void*, const void* input, int count, const char* name) {
    if (!input || count < 0) return 0;
    int index = in->methods->findSource(in, name);
    if (index >= 0 && in->sources.entries[index].bytes) return in->methods->selectSource(in, index);
    auto bytes = allocate(in, count);
    if (!bytes) return 0;
    std::memcpy(bytes.get(), input, count);
    return useSource(in, index, name, std::move(bytes), count);
}
std::uint32_t __fastcall loadFile(Input* in, void*, const char* path) {
    int index = in->methods->findSource(in, path);
    if (index >= 0 && in->sources.entries[index].bytes) return in->methods->selectSource(in, index);
    auto& fs = GameLegacyMaterialTextureServices::Required().foundation.Files();
    const auto close = [&](foundation::FileHandle* f) { fs.Close(f); };
    std::unique_ptr<foundation::FileHandle, decltype(close)> file(fs.Open(path, 1), close);
    if (!file) {
        in->methods->openError(in, path);
        return 0;
    }
    const int count = fs.GetSize(*file);
    if (count < 0) {
        in->methods->readError(in, path);
        return 0;
    }
    auto bytes = allocate(in, count);
    if (!bytes) return 0;
    if (foundation::ReadFile(*file, bytes.get(), count) != count) {
        in->methods->readError(in, path);
        return 0;
    }
    file.reset();
    return useSource(in, index, path, std::move(bytes), count);
}
} // namespace

const NativeLegacyParserInputMethods& LegacyParserInputMethods() noexcept {
    using M = NativeLegacyParserInputMethods;
    static const M methods{
        reinterpret_cast<decltype(M::endOfSource)>(&atEnd),
        reinterpret_cast<decltype(M::readCharacter)>(&nextCharacter),
        reinterpret_cast<decltype(M::bindParser)>(&bind),
        reinterpret_cast<decltype(M::noSource)>(&noSource),
        reinterpret_cast<decltype(M::sourceName)>(&sourceName),
        reinterpret_cast<decltype(M::destroy)>(&destroyInput),
        reinterpret_cast<decltype(M::findSource)>(&findSource),
        reinterpret_cast<decltype(M::loadBuffer)>(&loadBuffer),
        reinterpret_cast<decltype(M::selectSource)>(&select),
        reinterpret_cast<decltype(M::loadFile)>(&loadFile),
        reinterpret_cast<decltype(M::outOfMemory)>(&noMemory),
        reinterpret_cast<decltype(M::openError)>(&fileError<false>),
        reinterpret_cast<decltype(M::readError)>(&fileError<true>),
    };
    return methods;
}
NativeLegacyParserInput* __fastcall ConstructLegacyParserInput(Input* in, void*, Parser* parser) {
    in->methods = &LegacyParserInputMethods();
    in->parser = parser;
    in->sources.initialize(defaultAllocator);
    in->savedSources.initialize(defaultAllocator);
    in->currentSource = -1;
    in->position = 0;
    in->endOfSource = 0;
    in->retainSources = 0;
    return in;
}
} // namespace lrc::game
