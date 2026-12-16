#include "../../include/native_vertex_tokens.h"
#include <cstring>

namespace dagor_native::dx9 {
namespace {
using U32=std::uint32_t;
using I32=std::int32_t;

[[noreturn]] void Fail(VertexTokenTranslator& parser,VertexTokenErrorKind kind) {
    if(kind!=VertexTokenErrorKind::OutOfInput && parser.report)
        parser.report(parser.diagnosticContext,kind,parser.consumed,parser.instruction);
    throw VertexTokenError{kind,parser.consumed,parser.instruction};
}

// The native Tab append repeats this allocator protocol at each emission.
// 00796D70 is the allocation-only append fallback, not a parser replacement.
bool AppendWord(VertexWordBuffer& buffer,U32 word) {
    if(buffer.count+1>buffer.capacity) {
        const U32 bytes=static_cast<U32>((buffer.count+100)/100)*400u;
        const auto allocator=buffer.allocator;
        auto* replacement=static_cast<U32*>(
            allocator.reallocate(allocator.context,buffer.words,bytes));
        U32 actual=allocator.getSize(allocator.context,replacement);
        if(!replacement) {
            const auto fallback=buffer.allocator;
            replacement=static_cast<U32*>(fallback.allocate(fallback.context,bytes));
            actual=fallback.getSize(fallback.context,replacement);
            if(!replacement) return false;
            if(buffer.count)
                std::memcpy(replacement,buffer.words,static_cast<U32>(buffer.count)*4u);
            replacement[buffer.count]=word;
            if(buffer.words) fallback.release(fallback.context,buffer.words);
            buffer.words=replacement;
            buffer.capacity=static_cast<I32>(actual>>2);
            ++buffer.count;
            return true;
        }
        buffer.words=replacement;
        buffer.capacity=static_cast<I32>(actual>>2);
    }
    buffer.words[buffer.count]=word;
    ++buffer.count;
    return true;
}

U32 ReadVectorSource(VertexTokenTranslator& parser) {
    U32 operand=0;
    if(ReadVertexToken(parser)==static_cast<U32>(VertexToken::Negate))
        operand=0x01000000;
    else
        RewindVertexToken(parser);
    operand|=ReadVertexSourceRegister(parser);

    U32 swizzle=0;
    unsigned components=0;
    for(;components<4;++components) {
        const U32 token=ReadVertexToken(parser);
        if(token<static_cast<U32>(VertexToken::X) ||
            token>static_cast<U32>(VertexToken::W)) break;
        swizzle|=(token-static_cast<U32>(VertexToken::X))<<(16+components*2);
    }
    if(components==4) return operand|swizzle;
    if(components==0) {
        RewindVertexToken(parser);
        return operand|0x00e40000;
    }
    if(components==1) {
        RewindVertexToken(parser);
        return operand|swizzle|(swizzle<<2)|(swizzle<<4)|(swizzle<<6);
    }
    Fail(parser,VertexTokenErrorKind::VectorComponentsExpected);
}

void ParseVectorInstruction(VertexTokenTranslator& parser,U32 opcode,unsigned sources) {
    EmitVertexWord(parser,opcode);
    EmitVertexOperand(parser,ReadVertexDestination(parser));
    for(unsigned i=0;i<sources;++i)
        EmitVertexOperand(parser,ReadVectorSource(parser));
}
void ParseScalarInstruction(VertexTokenTranslator& parser,U32 opcode) {
    EmitVertexWord(parser,opcode);
    EmitVertexOperand(parser,ReadVertexDestination(parser));
    EmitVertexOperand(parser,ReadVertexScalarSource(parser));
}
} // namespace

U32 ReadVertexToken(VertexTokenTranslator& parser) {
    if(parser.consumed>=parser.inputCount)
        Fail(parser,VertexTokenErrorKind::OutOfInput);
    parser.current=*parser.cursor++;
    ++parser.consumed;
    return parser.current;
}
void RewindVertexToken(VertexTokenTranslator& parser) {
    if(parser.consumed<=0) Fail(parser,VertexTokenErrorKind::OutOfInput);
    --parser.cursor;
    --parser.consumed;
}
U32 EmitVertexWord(VertexTokenTranslator& parser,U32 word) {
    AppendWord(parser.output,word); // Native emitter ignores failed append.
    return word;
}
U32 EmitVertexOperand(VertexTokenTranslator& parser,U32 word) {
    return EmitVertexWord(parser,word|0x80000000u);
}
U32 ReadVertexSourceRegister(VertexTokenTranslator& parser) {
    const U32 token=ReadVertexToken(parser);
    if(token==static_cast<U32>(VertexToken::Input))
        return (ReadVertexToken(parser)&0x7ff)|0x10000000;
    if(token==static_cast<U32>(VertexToken::Constant)) {
        U32 result=(ReadVertexToken(parser)&0x7ff)|0x20000000;
        if(ReadVertexToken(parser)==static_cast<U32>(VertexToken::RelativeAddress))
            result|=0x2000;
        else
            RewindVertexToken(parser);
        return result;
    }
    if(token==static_cast<U32>(VertexToken::Temporary))
        return ReadVertexToken(parser)&0x7ff;
    Fail(parser,VertexTokenErrorKind::SourceRegisterExpected);
}
U32 ReadVertexDestination(VertexTokenTranslator& parser) {
    U32 result;
    switch(static_cast<VertexToken>(ReadVertexToken(parser))) {
    case VertexToken::Position: result=0x40000000; break;
    case VertexToken::Fog: result=0x40000001; break;
    case VertexToken::PointSize: result=0x40000002; break;
    case VertexToken::Color0: result=0x50000000; break;
    case VertexToken::Color1: result=0x50000001; break;
    case VertexToken::Texture: result=(ReadVertexToken(parser)&0x7ff)|0x60000000; break;
    case VertexToken::Temporary: result=ReadVertexToken(parser)&0x7ff; break;
    default: Fail(parser,VertexTokenErrorKind::UnknownOutputRegister);
    }
    U32 token=ReadVertexToken(parser);
    U32 mask=0;
    for(U32 component=0;component<4;++component) {
        if(token==static_cast<U32>(VertexToken::X)+component) {
            mask|=0x10000u<<component;
            token=ReadVertexToken(parser);
        }
    }
    RewindVertexToken(parser);
    return result|(mask ? mask : 0xf0000);
}
U32 ReadVertexScalarSource(VertexTokenTranslator& parser) {
    U32 result=0;
    if(ReadVertexToken(parser)==static_cast<U32>(VertexToken::Negate))
        result=0x01000000;
    else
        RewindVertexToken(parser);
    result|=ReadVertexSourceRegister(parser);
    const U32 token=ReadVertexToken(parser);
    if(token<static_cast<U32>(VertexToken::X) || token>static_cast<U32>(VertexToken::W))
        Fail(parser,VertexTokenErrorKind::ComponentExpected);
    return result|((token-static_cast<U32>(VertexToken::X))*0x550000);
}
void ParseVertexMultiplyAdd(VertexTokenTranslator& parser) {
    ParseVectorInstruction(parser,4,3);
}
void ParseVertexUnaryVector(VertexTokenTranslator& parser,U32 d3dOpcode) {
    ParseVectorInstruction(parser,d3dOpcode,1);
}
void ParseVertexAddressMove(VertexTokenTranslator& parser) {
    EmitVertexWord(parser,1);
    EmitVertexWord(parser,0xb0010000);
    EmitVertexOperand(parser,ReadVertexScalarSource(parser));
}
void ParseVertexConstant(VertexTokenTranslator& parser) {
    EmitVertexWord(parser,81);
    if(ReadVertexToken(parser)!=static_cast<U32>(VertexToken::Constant))
        Fail(parser,VertexTokenErrorKind::ConstantRegisterExpected);
    EmitVertexOperand(parser,(ReadVertexToken(parser)&0x7ff)|0x200f0000);
    for(unsigned i=0;i<4;++i) EmitVertexWord(parser,ReadVertexToken(parser));
}
void ParseVertexDeclaration(VertexTokenTranslator& parser) {
    EmitVertexWord(parser,31);
    const U32 usage=ReadVertexToken(parser)&15;
    const U32 usageIndex=(ReadVertexToken(parser)&15)<<16;
    EmitVertexOperand(parser,usage|usageIndex);
    if(ReadVertexToken(parser)!=static_cast<U32>(VertexToken::Input))
        Fail(parser,VertexTokenErrorKind::InputRegisterExpected);
    EmitVertexOperand(parser,(ReadVertexToken(parser)&0x7ff)|0x100f0000);
}
void ParseCurrentVertexInstruction(VertexTokenTranslator& parser) {
    switch(static_cast<VertexToken>(parser.current)) {
    case VertexToken::Declaration: ParseVertexDeclaration(parser); break;
    case VertexToken::DefineConstant: ParseVertexConstant(parser); break;
    case VertexToken::Add: ParseVectorInstruction(parser,2,2); break;
    case VertexToken::MoveAddress: ParseVertexAddressMove(parser); break;
    case VertexToken::Dot3: ParseVectorInstruction(parser,8,2); break;
    case VertexToken::Dot4: ParseVectorInstruction(parser,9,2); break;
    case VertexToken::Distance: ParseVectorInstruction(parser,17,2); break;
    case VertexToken::ExpPartial: ParseScalarInstruction(parser,78); break;
    case VertexToken::Light: ParseVertexUnaryVector(parser,16); break;
    case VertexToken::LogPartial: ParseScalarInstruction(parser,79); break;
    case VertexToken::MultiplyAdd: ParseVertexMultiplyAdd(parser); break;
    case VertexToken::Maximum: ParseVectorInstruction(parser,11,2); break;
    case VertexToken::Minimum: ParseVectorInstruction(parser,10,2); break;
    case VertexToken::Move: ParseVertexUnaryVector(parser,1); break;
    case VertexToken::Multiply: ParseVectorInstruction(parser,5,2); break;
    case VertexToken::Reciprocal: ParseScalarInstruction(parser,6); break;
    case VertexToken::ReciprocalSqrt: ParseScalarInstruction(parser,7); break;
    case VertexToken::SetGreaterEqual: ParseVectorInstruction(parser,13,2); break;
    case VertexToken::SetLessThan: ParseVectorInstruction(parser,12,2); break;
    case VertexToken::Subtract: ParseVectorInstruction(parser,3,2); break;
    default: Fail(parser,VertexTokenErrorKind::UnknownInstruction);
    }
}
void ParseVertexProgram(VertexTokenTranslator& parser) {
    parser.instruction=0;
    if(ReadVertexToken(parser)!=1) Fail(parser,VertexTokenErrorKind::VersionExpected);
    if(ReadVertexToken(parser)!=0x101) Fail(parser,VertexTokenErrorKind::Version11Expected);
    EmitVertexWord(parser,0xfffe0101);
    ++parser.instruction;
    for(;;) {
        if(ReadVertexToken(parser)==static_cast<U32>(VertexToken::End)) break;
        ParseCurrentVertexInstruction(parser);
        ++parser.instruction;
    }
    EmitVertexWord(parser,0xffff);
}
const U32* TranslateVertexProgram(VertexTokenTranslator& parser,const U32* tokens,
    I32 count,I32* outputCount) {
    parser.output.count=0;
    parser.cursor=tokens;
    parser.begin=tokens;
    parser.inputCount=count;
    parser.consumed=0;
    try {
        ParseVertexProgram(parser);
        *outputCount=parser.output.count;
        return parser.output.words;
    } catch(const VertexTokenError& error) {
        if(error.kind==VertexTokenErrorKind::OutOfInput && parser.report)
            parser.report(parser.diagnosticContext,error.kind,parser.consumed,parser.instruction);
        return nullptr;
    }
}
void InitializeVertexTokenTranslator(VertexTokenTranslator& parser,
    const VertexTokenInitialization& host) {
    const auto allocator=host.getAllocator(host.context);
    parser.output.words=nullptr;
    parser.output.count=0;
    parser.output.capacity=0;
    parser.output.allocator=allocator;
    host.registerFinalizer(host.context,&parser);
}
void FinalizeVertexTokenTranslator(VertexTokenTranslator& parser) {
    if(parser.output.words)
        parser.output.allocator.release(parser.output.allocator.context,parser.output.words);
}
} // namespace dagor_native::dx9
