#include "../../include/native_pixel_tokens.h"
#include <cstring>

namespace dagor_native::dx9 {
namespace {
using U32=std::uint32_t;
using I32=std::int32_t;
using Token=PixelToken;
using Error=PixelTokenErrorKind;

[[noreturn]] void Fail(PixelTokenTranslator& parser,Error kind) {
    if(kind!=Error::OutOfInput && parser.report)
        parser.report(parser.diagnosticContext,kind,parser.consumed,parser.current);
    throw PixelTokenError{kind,parser.consumed,parser.current};
}
Token Read(PixelTokenTranslator& parser) {
    return static_cast<Token>(ReadPixelToken(parser));
}
bool AppendWord(PixelWordBuffer& buffer,U32 word) {
    if(buffer.count+1>buffer.capacity) {
        const U32 bytes=static_cast<U32>((buffer.count+256)/256)*1024u;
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

// Identical inlined PS 2.0 destination grammars occur in the unary/binary/
// ternary emitters. Declaration and TEXKILL use the larger public grammar.
U32 ModernDestinationRegister(PixelTokenTranslator& parser,bool allowInputs) {
    switch(Read(parser)) {
    case Token::Register: return ReadPixelToken(parser);
    case Token::OutputColor: return ReadPixelToken(parser)|0x800;
    case Token::OutputDepth: return 0x10000800;
    case Token::Texture:
        if(allowInputs) return ReadPixelToken(parser)|0x30000000;
        break;
    case Token::Sampler:
        if(allowInputs) return ReadPixelToken(parser)|0x20000800;
        break;
    case Token::Color0: if(allowInputs) return 0x10000000; break;
    case Token::Color1: if(allowInputs) return 0x10000001; break;
    default: break;
    }
    Fail(parser,Error::UnknownModernDestination);
}
U32 ModernDestinationModifiers(PixelTokenTranslator& parser,U32 reg) {
    U32 mask=0,modifiers=0;
    for(;;) {
        switch(Read(parser)) {
        case Token::Saturate: modifiers|=0x100000; break;
        case Token::PartialPrecision: modifiers|=0x200000; break;
        case Token::RGB: mask|=0x70000; break;
        case Token::R: mask|=0x10000; break;
        case Token::G: mask|=0x20000; break;
        case Token::B: mask|=0x40000; break;
        case Token::A: mask|=0x80000; break;
        default:
            RewindPixelToken(parser);
            return reg|(mask ? mask : 0xf0000)|modifiers;
        }
    }
}
U32 SourceRegister(PixelTokenTranslator& parser,bool allowTexture) {
    switch(Read(parser)) {
    case Token::Register: return ReadPixelToken(parser);
    case Token::Constant: return ReadPixelToken(parser)|0x20000000;
    case Token::Color0: return 0x10000000;
    case Token::Color1: return 0x10000001;
    case Token::Texture:
        if(allowTexture) return ReadPixelToken(parser)|0x30000000;
        break;
    default: break;
    }
    Fail(parser,Error::UnknownSource);
}
U32 ModernSource(PixelTokenTranslator& parser) {
    const U32 reg=SourceRegister(parser,true);
    U32 swizzle=0xe40000,negative=0;
    for(;;) {
        switch(Read(parser)) {
        case Token::R: swizzle=0; break;
        case Token::G: swizzle=0x550000; break;
        case Token::B: swizzle=0xaa0000; break;
        case Token::A: swizzle=0xff0000; break;
        case Token::Negate: negative=0x1000000; break;
        default: RewindPixelToken(parser); return reg|swizzle|negative;
        }
    }
}
void ModernArithmetic(PixelTokenTranslator& parser,U32 opcode,unsigned sources) {
    EmitPixelWord(parser,opcode|((sources+1)<<24));
    const U32 reg=ModernDestinationRegister(parser,false);
    EmitPixelOperand(parser,ModernDestinationModifiers(parser,reg));
    for(unsigned i=0;i<sources;++i) EmitPixelOperand(parser,ModernSource(parser));
}
void LegacyArithmetic(PixelTokenTranslator& parser,U32 opcode,unsigned sources) {
    EmitPixelOpcode(parser,opcode);
    EmitPixelOperand(parser,ReadPixelLegacyDestination(parser));
    for(unsigned i=0;i<sources;++i)
        EmitPixelOperand(parser,ReadPixelLegacySource(parser));
}
void ConstantBody(PixelTokenTranslator& parser) {
    if(Read(parser)!=Token::Constant) Fail(parser,Error::UnknownConstant);
    EmitPixelOperand(parser,ReadPixelToken(parser)|0x200f0000);
    for(unsigned i=0;i<4;++i) EmitPixelWord(parser,ReadPixelToken(parser));
}
void LegacyConditional(PixelTokenTranslator& parser) {
    EmitPixelOpcode(parser,0x50);
    EmitPixelOperand(parser,ReadPixelLegacyDestination(parser));
    const U32 condition=ReadPixelLegacySource(parser);
    if(condition!=0xff0000) Fail(parser,Error::ConditionalR0AlphaExpected);
    EmitPixelOperand(parser,condition);
    EmitPixelOperand(parser,ReadPixelLegacySource(parser));
    EmitPixelOperand(parser,ReadPixelLegacySource(parser));
}
void DispatchLegacy(PixelTokenTranslator& parser,Token token) {
    switch(token) {
    case Token::Nop: EmitPixelOpcode(parser,0); return;
    case Token::Comment: SkipPixelTokens(parser,static_cast<I32>(ReadPixelToken(parser))); return;
    case Token::Coissue: parser.coissue=1; return;
    case Token::Move: LegacyArithmetic(parser,1,1); return;
    case Token::Add: ParsePixelLegacyBinary(parser,2); return;
    case Token::Subtract: ParsePixelLegacyBinary(parser,3); return;
    case Token::MultiplyAdd: ParsePixelLegacyTernary(parser,4); return;
    case Token::Multiply: ParsePixelLegacyBinary(parser,5); return;
    case Token::Dot3: ParsePixelLegacyBinary(parser,8); return;
    case Token::Dot4:
        if(parser.version!=1) {ParsePixelLegacyBinary(parser,9);return;}
        break;
    case Token::Interpolate: ParsePixelLegacyTernary(parser,0x12); return;
    case Token::Define: ParsePixelLegacyConstant(parser); return;
    case Token::Conditional:
        if(parser.version==3) ParsePixelLegacyTernary(parser,0x50);
        else LegacyConditional(parser);
        return;
    case Token::TextureCoordinate: case Token::TextureKill: case Token::Texture: {
        const U32 opcode=static_cast<U32>(token)-static_cast<U32>(Token::TextureCoordinate)+0x40;
        if(parser.version==3) ParsePixel14Texture(parser,opcode);
        else {
            EmitPixelOpcode(parser,opcode);
            EmitPixelOperand(parser,ReadPixelTextureDestination(parser));
        }
        return;
    }
    case Token::Compare:
        if(parser.version!=1) {ParsePixelLegacyTernary(parser,0x58);return;}
        break;
    case Token::TextureDepth:
        if(parser.version!=3) break;
        EmitPixelOpcode(parser,0x57);
        if(Read(parser)!=Token::Register) Fail(parser,Error::R5Expected);
        if(ReadPixelToken(parser)!=5) Fail(parser,Error::R5Expected);
        EmitPixelOperand(parser,0xf0005); return;
    case Token::Phase:
        if(parser.version==3) {EmitPixelOpcode(parser,0xfffd);return;}
        break;
    default: break;
    }
    if(parser.version!=3) {
        U32 opcode=0;
        switch(token) {
        case Token::TextureBump: opcode=0x43; break;
        case Token::TextureBumpLuminance: opcode=0x44; break;
        case Token::TextureRegister2AR: opcode=0x45; break;
        case Token::TextureRegister2GB: opcode=0x46; break;
        case Token::TextureMatrix32Pad: opcode=0x47; break;
        case Token::TextureMatrix32: opcode=0x48; break;
        case Token::TextureMatrix33Pad: opcode=0x49; break;
        case Token::TextureMatrix33: opcode=0x4a; break;
        case Token::TextureMatrix33Specular: opcode=0x4c; break;
        case Token::TextureMatrix33VSpecular: opcode=0x4d; break;
        case Token::TextureRegister2RGB: if(parser.version==2) opcode=0x52; break;
        case Token::TextureDot3: if(parser.version==2) opcode=0x53; break;
        case Token::TextureMatrix32Depth: if(parser.version==2) opcode=0x54; break;
        case Token::TextureDot: if(parser.version==2) opcode=0x55; break;
        case Token::TextureMatrix: if(parser.version==2) opcode=0x56; break;
        default: break;
        }
        if(opcode) {
            ParsePixelLegacyTexture(parser,opcode);
            if(token==Token::TextureMatrix33Specular) {
                if(Read(parser)!=Token::Constant) Fail(parser,Error::ConstantExpected);
                EmitPixelOperand(parser,ReadPixelToken(parser)|0x20e40000);
            }
            return;
        }
    }
    Fail(parser,Error::UnknownInstruction);
}
void DispatchModern(PixelTokenTranslator& parser,Token token) {
    switch(token) {
    case Token::Nop: EmitPixelOpcode(parser,0); return;
    case Token::Comment: SkipPixelTokens(parser,static_cast<I32>(ReadPixelToken(parser))); return;
    case Token::Move: ParsePixelModernUnary(parser,1); return;
    case Token::Add: ParsePixelModernBinary(parser,2); return;
    case Token::MultiplyAdd: ParsePixelModernTernary(parser,4); return;
    case Token::Multiply: ParsePixelModernBinary(parser,5); return;
    case Token::Dot3: ParsePixelModernBinary(parser,8); return;
    case Token::Dot4: ParsePixelModernBinary(parser,9); return;
    case Token::Interpolate: ParsePixelModernTernary(parser,0x12); return;
    case Token::TextureKill:
        EmitPixelWord(parser,0x1000041);
        EmitPixelOperand(parser,ReadPixelModernDestination(parser,0)); return;
    case Token::Texture: ParsePixelModernTexture(parser); return;
    case Token::Define: ParsePixelModernConstant(parser); return;
    case Token::Compare: ParsePixelModernTernary(parser,0x58); return;
    case Token::Declare: ParsePixelDeclaration(parser); return;
    case Token::Absolute: ParsePixelModernUnary(parser,0x23); return;
    case Token::Dot2Add: ParsePixelModernTernary(parser,0x5a); return;
    case Token::Exp: ParsePixelModernUnary(parser,0xe); return;
    case Token::Fraction: ParsePixelModernUnary(parser,0x13); return;
    case Token::Log: ParsePixelModernUnary(parser,0xf); return;
    case Token::Minimum: ParsePixelModernBinary(parser,0xa); return;
    case Token::Maximum: ParsePixelModernBinary(parser,0xb); return;
    case Token::Reciprocal: ParsePixelModernUnary(parser,6); return;
    case Token::ReciprocalSqrt: ParsePixelModernUnary(parser,7); return;
    default: Fail(parser,Error::UnknownInstruction);
    }
}
} // namespace

U32 ReadPixelToken(PixelTokenTranslator& parser) {
    if(parser.consumed>=parser.inputCount) Fail(parser,Error::OutOfInput);
    parser.current=*parser.cursor++;
    ++parser.consumed;
    return parser.current;
}
void RewindPixelToken(PixelTokenTranslator& parser) {
    if(parser.consumed<=0) Fail(parser,Error::OutOfInput);
    --parser.cursor;
    --parser.consumed;
}
void EmitPixelWord(PixelTokenTranslator& parser,U32 word) {
    AppendWord(parser.output,word); // The native emitter ignores allocation failure.
}
void EmitPixelOperand(PixelTokenTranslator& parser,U32 word) {
    EmitPixelWord(parser,word|0x80000000u);
}
void EmitPixelOpcode(PixelTokenTranslator& parser,U32 opcode) {
    if(parser.coissue) {
        opcode|=0x40000000;
        parser.coissue=0;
    }
    EmitPixelWord(parser,opcode);
}
const char* PixelTokenName(U32 token) {
    static const char* const names[]={
        "NOP","VERSION","COMMENT","END","MOV","ADD","SUB","MAD","MUL",
        "DP3","DP4","LRP","TEXCOORD","TEXKILL","TEX","TEXBEM","TEXBEML",
        "TEXREG2AR","TEXREG2GB","TEXM3x2PAD","TEXM3x2TEX","TEXM3x3PAD",
        "TEXM3x3TEX","TEXM3x3SPEC","TEXM3x3VSPEC","CND","DEF","TEXREG2RGB",
        "TEXDP3TEX","TEXM3x2DEPTH","TEXDP3","TEXM3x3","TEXDEPTH","CMP",
        "BEM","PHASE","REG","CONST","VCOL0","VCOL1","X2","X4","X8",
        "D2","D4","D8","SAT","COMP","BIAS","NEG","R","G","B","A",
        "RGB","XYW","DZ","DW","COISSUE","SMP","OCOL","ODEPTH","PP",
        "2D","CUBE","VOL","LODBIAS","PROJ","DCL","ABS","DP2ADD","EXP",
        "FRC","LOG","MIN","MAX","RCP","RSQ"
    };
    return token<sizeof(names)/sizeof(*names) ? names[token] : "?";
}
void SkipPixelTokens(PixelTokenTranslator& parser,I32 count) {
    if(count<=0) return;
    const I32 next=static_cast<I32>(static_cast<U32>(parser.consumed)+static_cast<U32>(count));
    if(next>parser.inputCount) Fail(parser,Error::OutOfInput);
    parser.cursor+=count;
    parser.consumed=next;
}
U32 ReadPixelTextureDestination(PixelTokenTranslator& parser) {
    if(Read(parser)!=Token::Texture) Fail(parser,Error::UnknownDestination);
    return ReadPixelToken(parser)|0x300f0000;
}
U32 ReadPixelLegacyDestination(PixelTokenTranslator& parser) {
    U32 reg;
    const auto token=Read(parser);
    if(token==Token::Register) reg=ReadPixelToken(parser);
    else if(token==Token::Texture && parser.version!=3) reg=ReadPixelToken(parser)|0x30000000;
    else Fail(parser,Error::UnknownDestination);
    U32 mask=0,scale=0,saturate=0;
    for(;;) {
        switch(Read(parser)) {
        case Token::Saturate: saturate=0x100000; continue;
        case Token::RGB: mask|=0x70000; continue;
        case Token::R: mask|=0x10000; continue;
        case Token::G: mask|=0x20000; continue;
        case Token::B: mask|=0x40000; continue;
        case Token::A: mask|=0x80000; continue;
        case Token::Times2: scale=1; continue;
        case Token::Times4: scale=2; continue;
        case Token::Times8: if(parser.version==3) {scale=4;continue;} break;
        case Token::Divide2: scale=0xffffffff; continue;
        case Token::Divide4: if(parser.version==3) {scale=0xfffffffe;continue;} break;
        case Token::Divide8: if(parser.version==3) {scale=0xfffffffc;continue;} break;
        default: break;
        }
        RewindPixelToken(parser);
        return reg|(mask ? mask : 0xf0000)|((scale<<24)&0xf000000)|saturate;
    }
}
U32 ReadPixelLegacySource(PixelTokenTranslator& parser) {
    const U32 reg=SourceRegister(parser,parser.version!=3);
    U32 swizzle=0xe40000;
    bool negative=false,complement=false,bias=false,scale=false;
    for(;;) {
        switch(Read(parser)) {
        case Token::R: swizzle=0; continue;
        case Token::G: swizzle=0x550000; continue;
        case Token::B: swizzle=0xaa0000; continue;
        case Token::A: swizzle=0xff0000; continue;
        case Token::Negate: negative=true; continue;
        case Token::Complement: complement=true; continue;
        case Token::Bias: bias=true; continue;
        case Token::Times2: scale=true; continue;
        default: break;
        }
        RewindPixelToken(parser);
        U32 modifier;
        if(complement) {
            if(negative||bias||scale) Fail(parser,Error::ComplementConflict);
            modifier=6;
        } else if(scale) {
            if(bias) modifier=negative ? 5 : 4;
            else {
                if(parser.version!=3) Fail(parser,Error::ScaleRequires14);
                modifier=negative ? 8 : 7;
            }
        } else if(bias) modifier=negative ? 3 : 2;
        else modifier=negative ? 1 : 0;
        return reg|swizzle|(modifier<<24);
    }
}
U32 ReadPixelModernDestination(PixelTokenTranslator& parser,std::uint8_t allowInputs) {
    const U32 reg=ModernDestinationRegister(parser,allowInputs!=0);
    return ModernDestinationModifiers(parser,reg);
}
void ParsePixelLegacyTexture(PixelTokenTranslator& parser,U32 opcode) {
    EmitPixelOpcode(parser,opcode);
    EmitPixelOperand(parser,ReadPixelTextureDestination(parser));
    if(Read(parser)!=Token::Texture) Fail(parser,Error::UnknownTextureSource);
    U32 source=ReadPixelToken(parser)|0x30000000;
    bool bias=false,scale=false;
    for(;;) {
        const auto token=Read(parser);
        if(token==Token::Bias) bias=true;
        else if(token==Token::Times2) scale=true;
        else {RewindPixelToken(parser);break;}
    }
    if(bias&&scale) source|=0x4000000;
    else if(bias||scale) Fail(parser,Error::SignedScaleRequired);
    EmitPixelOperand(parser,source|0xe40000);
}
void ParsePixel14Texture(PixelTokenTranslator& parser,U32 opcode) {
    EmitPixelOpcode(parser,opcode);
    const auto destination=Read(parser);
    U32 reg;
    if(destination==Token::Register) reg=ReadPixelToken(parser);
    else if(destination==Token::Texture && opcode==0x41) reg=ReadPixelToken(parser)|0x30000000;
    else Fail(parser,Error::UnknownDestination);
    EmitPixelOperand(parser,reg|(opcode==0x40 ? 0x70000 : 0xf0000));
    if(opcode==0x41) return;
    const auto source=Read(parser);
    if(source==Token::Texture) reg=ReadPixelToken(parser)|0x30000000;
    else if(source==Token::Register && opcode==0x42) reg=ReadPixelToken(parser);
    else Fail(parser,Error::UnknownTextureSource);
    bool divideZ=false,divideW=false,xyw=false;
    for(;;) {
        const auto token=Read(parser);
        if(token==Token::DivideZ) divideZ=true;
        else if(token==Token::DivideW) divideW=true;
        else if(token==Token::XYW) xyw=true;
        else {RewindPixelToken(parser);break;}
    }
    if(divideZ&&divideW) Fail(parser,Error::BothDepthDivisors);
    if(xyw&&divideZ) Fail(parser,Error::DepthDivisorWithXYW);
    EmitPixelOperand(parser,reg|(xyw ? 0xf40000 : 0xe40000)|
        (divideZ ? 0x9000000 : divideW ? 0xa000000 : 0));
}
void ParsePixelModernTernary(PixelTokenTranslator& p,U32 opcode) {ModernArithmetic(p,opcode,3);}
void ParsePixelModernBinary(PixelTokenTranslator& p,U32 opcode) {ModernArithmetic(p,opcode,2);}
void ParsePixelModernUnary(PixelTokenTranslator& p,U32 opcode) {ModernArithmetic(p,opcode,1);}
void ParsePixelModernConstant(PixelTokenTranslator& parser) {
    EmitPixelWord(parser,0x5000051);
    ConstantBody(parser);
}
void ParsePixelLegacyConstant(PixelTokenTranslator& parser) {
    EmitPixelOpcode(parser,0x51);
    ConstantBody(parser);
}
void ParsePixelDeclaration(PixelTokenTranslator& parser) {
    EmitPixelWord(parser,0x200001f);
    U32 dimensions=0;
    switch(Read(parser)) {
    case Token::Texture2D: dimensions=0x10000000; break;
    case Token::Cube: dimensions=0x18000000; break;
    case Token::Volume: dimensions=0x20000000; break;
    default: RewindPixelToken(parser); break;
    }
    EmitPixelOperand(parser,dimensions);
    EmitPixelOperand(parser,ReadPixelModernDestination(parser,1));
}
void ParsePixelModernTexture(PixelTokenTranslator& parser) {
    U32 opcode=0x42;
    switch(Read(parser)) {
    case Token::LodBias: opcode=0x20042; break;
    case Token::Project: opcode=0x10042; break;
    default: RewindPixelToken(parser); break;
    }
    EmitPixelWord(parser,opcode|0x3000000);
    if(Read(parser)!=Token::Register) Fail(parser,Error::RegisterExpected);
    U32 destination=ReadPixelToken(parser)|0xf0000;
    if(Read(parser)==Token::PartialPrecision) destination|=0x200000;
    else RewindPixelToken(parser);
    EmitPixelOperand(parser,destination);
    U32 source;
    switch(Read(parser)) {
    case Token::Register: source=ReadPixelToken(parser); break;
    case Token::Texture: source=ReadPixelToken(parser)|0x30000000; break;
    default: Fail(parser,Error::UnknownSource);
    }
    EmitPixelOperand(parser,source|0xe40000);
    if(Read(parser)!=Token::Sampler) Fail(parser,Error::SamplerExpected);
    EmitPixelOperand(parser,ReadPixelToken(parser)|0x20e40800);
}
void ParsePixelLegacyTernary(PixelTokenTranslator& p,U32 opcode) {LegacyArithmetic(p,opcode,3);}
void ParsePixelLegacyBinary(PixelTokenTranslator& p,U32 opcode) {LegacyArithmetic(p,opcode,2);}

bool TranslatePixelProgram(PixelTokenTranslator& parser,const U32* tokens,I32 count) {
    parser.output.count=0;
    parser.cursor=parser.begin=tokens;
    parser.inputCount=count;
    parser.consumed=0;
    // The original retains current/version/coissue until overwritten below.
    try {
        if(Read(parser)!=Token::Version) Fail(parser,Error::VersionExpected);
        parser.version=ReadPixelToken(parser);
        switch(parser.version) {
        case 1: EmitPixelWord(parser,0xffff0101); break;
        case 2: EmitPixelWord(parser,0xffff0103); break;
        case 3: EmitPixelWord(parser,0xffff0104); break;
        case 4: EmitPixelWord(parser,0xffff0200); break;
        default: Fail(parser,Error::UnknownVersion);
        }
        for(;;) {
            const auto token=Read(parser);
            if(token==Token::End) break;
            if(parser.version==4) DispatchModern(parser,token);
            else DispatchLegacy(parser,token);
        }
        EmitPixelWord(parser,0xffff);
        return true;
    } catch(const PixelTokenError& error) {
        // Native catch landings 007F4F06/007F5446 distinguish buffer exhaustion
        // from already-reported syntax errors. Generic MSVC unwind is external.
        if(error.kind==Error::OutOfInput && parser.report)
            parser.report(parser.diagnosticContext,error.kind,parser.consumed,parser.current);
        return false;
    }
}

} // namespace dagor_native::dx9
