#include "../include/native_shader_matrices.h"
#include <cmath>
#include "../include/native_matrix_arithmetic.h"

namespace dagor_native::shaders {
namespace {
ShaderMatrixDriver* Driver(ShaderMatrixRuntime& runtime) {
    return reinterpret_cast<ShaderMatrixDriver*>(runtime.script->driver);
}
using matrix_detail::X87Intermediate;
using matrix_detail::RoundFloat;
using matrix_detail::Absolute;
void Multiply(ShaderMatrix& output,const ShaderMatrix& left,const ShaderMatrix& right) {
    ShaderMatrix temporary;
    for(unsigned column=0;column<4;++column)
        for(unsigned row=0;row<4;++row) {
            X87Intermediate sum=0.0;
            for(unsigned component=0;component<4;++component)
                sum=sum+X87Intermediate(left.value[component*4+row])*X87Intermediate(right.value[column*4+component]);
            temporary.value[column*4+row]=static_cast<float>(sum);
        }
    output=temporary;
}
const ShaderAffineMatrix* InverseGetter(void* context) {
    return GetCachedShaderInverseWorldView(*static_cast<ShaderMatrixRuntime*>(context));
}
const ShaderMatrix* ProjectionGetter(void* context) {
    return GetCachedShaderWorldViewProjection(*static_cast<ShaderMatrixRuntime*>(context));
}
} // namespace

//0066E2C0. Calls are deliberately separate: a driver callback may replace the
// process-global driver. Native return values are ignored, including failure.
void ResetShaderMatrixState(ShaderMatrixRuntime& runtime) {
    runtime.shadersBound=0;
    runtime.stateBlock=0xffffffffu;
    ClearShaderConstantCache(runtime.vertexConstants);
    ClearShaderConstantCache(runtime.pixelConstants);
    runtime.inverseValid=runtime.projectionValid=0;
    auto* driver=Driver(runtime);
    driver->methods->GetAffineTransform(driver,2,&runtime.affineView);
    driver=Driver(runtime);
    driver->methods->GetMatrixTransform(driver,2,&runtime.view);
    driver=Driver(runtime);
    driver->methods->GetMatrixTransform(driver,3,&runtime.projection);
    runtime.worldKey=0;
    runtime.script->cachedWorld=&runtime.identity;
}

//0066E348.
void ClearShaderConstantCache(ShaderConstantCacheStorage& cache) {cache.count=0;}
//0066E370.
void SetShaderBindingsActive(ShaderMatrixRuntime& runtime,std::uint32_t value) {
    runtime.shadersBound=static_cast<std::uint8_t>(value);
}
//0066E378. Cache write precedes the virtual call, even if it fails.
bool ApplyCachedShaderStateBlock(ShaderMatrixRuntime& runtime,std::uint32_t state) {
    if(state==runtime.stateBlock)return false;
    runtime.stateBlock=state;
    if(state!=0xffffffffu) {
        auto* driver=Driver(runtime);driver->methods->ApplyStateBlock(driver,state);
    }
    return true;
}
//0066E3A8. A current state block alone is sufficient to require both unbinds.
void ClearShaderBindings(ShaderMatrixRuntime& runtime) {
    if(!runtime.shadersBound && runtime.stateBlock==0xffffffffu)return;
    auto* driver=Driver(runtime);driver->methods->SetPixelShader(driver,0xffffffffu);
    driver=Driver(runtime);driver->methods->SetVertexDeclaration(driver,0xffffffffu);
    runtime.stateBlock=0xffffffffu;
    runtime.shadersBound=0;
}

//0066E428. Key equality, not pointer or matrix equality, controls invalidation.
bool SetCachedShaderWorldTransform(ShaderMatrixRuntime& runtime,std::uint32_t key,const ShaderAffineMatrix* matrix) {
    if(key==runtime.worldKey)return false;
    runtime.worldKey=key;
    runtime.script->cachedWorld=key?matrix:&runtime.identity;
    runtime.inverseValid=runtime.projectionValid=0;
    return true;
}

//0066E46C. The algebra and FST32 points follow the original x87 body. In
// particular m9 and three cofactors retain a wide register value after FST,
// while other expressions reload their rounded float. General 80-bit x87
// precision is not represented by MSVC double; the oracle bounds this limit.
const ShaderAffineMatrix* GetCachedShaderInverseWorldView(ShaderMatrixRuntime& runtime) {
    if(runtime.inverseValid)return &runtime.inverseWorldView;
    X87Intermediate view[12],world[12];
    for(unsigned i=0;i<12;++i) {
        view[i]=runtime.affineView.value[i];
        world[i]=runtime.script->cachedWorld->value[i];
    }
    const X87Intermediate m0=RoundFloat((view[0]*world[0]+view[3]*world[1])+view[6]*world[2]);
    const X87Intermediate m1=RoundFloat((view[0]*world[3]+view[3]*world[4])+view[6]*world[5]);
    const X87Intermediate m2=RoundFloat((view[0]*world[6]+view[3]*world[7])+view[6]*world[8]);
    const X87Intermediate m3=RoundFloat(((view[0]*world[9]+view[9])+view[3]*world[10])+view[6]*world[11]);
    const X87Intermediate m4=RoundFloat((world[0]*view[1]+world[1]*view[4])+view[7]*world[2]);
    const X87Intermediate m5=RoundFloat((view[1]*world[3]+view[4]*world[4])+view[7]*world[5]);
    const X87Intermediate m6=RoundFloat((view[1]*world[6]+view[4]*world[7])+view[7]*world[8]);
    const X87Intermediate m7=RoundFloat(((view[1]*world[9]+view[10])+view[4]*world[10])+view[7]*world[11]);
    const X87Intermediate m8=RoundFloat((world[0]*view[2]+world[1]*view[5])+world[2]*view[8]);
    const X87Intermediate m9Wide=(world[3]*view[2]+world[4]*view[5])+world[5]*view[8];
    const X87Intermediate m9=RoundFloat(m9Wide);
    const X87Intermediate m10=RoundFloat((world[7]*view[5]+world[6]*view[2])+world[8]*view[8]);
    const X87Intermediate m11=RoundFloat(((view[2]*world[9]+view[11])+view[5]*world[10])+view[8]*world[11]);
    const X87Intermediate minor13Wide=m9Wide*m4,minor13=RoundFloat(minor13Wide);
    const X87Intermediate minor14Wide=m1*m6,minor14=RoundFloat(minor14Wide);
    const X87Intermediate minor15=RoundFloat(m0*m5);
    const X87Intermediate determinant=(((((minor13Wide*m2-m2*(m8*m5))+minor14Wide*m8)-(m4*m1)*m10)+m10*minor15)-(m9*m6)*m0);
    const X87Intermediate inv0=RoundFloat((m5*m10-m6*m9)/determinant);
    const X87Intermediate inv1=RoundFloat((m6*m8+(-m4)*m10)/determinant);
    const X87Intermediate inv2=RoundFloat((minor13-m5*m8)/determinant);
    const X87Intermediate inv3=RoundFloat((m2*m9+(-m1)*m10)/determinant);
    const X87Intermediate inv4Wide=(m10*m0-m2*m8)/determinant,inv4=RoundFloat(inv4Wide);
    const X87Intermediate inv5=RoundFloat((m8*m1+m9*(-m0))/determinant);
    const X87Intermediate inv6Wide=(minor14-m5*m2)/determinant,inv6=RoundFloat(inv6Wide);
    const X87Intermediate inv7Wide=(m2*m4+(-m0)*m6)/determinant,inv7=RoundFloat(inv7Wide);
    const X87Intermediate inv8Wide=(minor15-m1*m4)/determinant,inv8=RoundFloat(inv8Wide);
    auto& out=runtime.inverseWorldView.value;
    out[0]=static_cast<float>(inv0);out[1]=static_cast<float>(inv1);out[2]=static_cast<float>(inv2);
    out[3]=static_cast<float>(inv3);out[4]=static_cast<float>(inv4);out[5]=static_cast<float>(inv5);
    out[6]=static_cast<float>(inv6);out[7]=static_cast<float>(inv7);out[8]=static_cast<float>(inv8);
    out[9]=static_cast<float>(((-inv6Wide*m11)+(-inv3)*m7)+(-inv0)*m3);
    out[10]=static_cast<float>(((-inv7Wide*m11)+(-inv4Wide)*m7)+(-inv1)*m3);
    out[11]=static_cast<float>((m7*(-inv5)+(-inv8Wide)*m11)+m3*(-inv2));
    runtime.inverseValid=1;
    return &runtime.inverseWorldView;
}

//0066E7F0. The extents share the world-view-projection validity byte.
const float* GetCachedShaderProjectionAxisExtents(ShaderMatrixRuntime& runtime) {
    if(!runtime.projectionValid)GetCachedShaderWorldViewProjection(runtime);
    return runtime.projectionAxisExtents;
}
//0066E808. Column-major projection * view * world, with a complete float
// materialization between the two products. Extents exclude translation.
const ShaderMatrix* GetCachedShaderWorldViewProjection(ShaderMatrixRuntime& runtime) {
    if(runtime.projectionValid)return &runtime.worldViewProjection;
    auto& matrix=runtime.worldViewProjection;
    for(unsigned column=0;column<4;++column) {
        for(unsigned row=0;row<3;++row)
            matrix.value[column*4+row]=runtime.script->cachedWorld->value[column*3+row];
        matrix.value[column*4+3]=column==3?1.0f:0.0f;
    }
    Multiply(matrix,runtime.view,matrix);
    Multiply(matrix,runtime.projection,matrix);
    for(unsigned row=0;row<4;++row)
        runtime.projectionAxisExtents[row]=static_cast<float>((Absolute(matrix.value[row])+Absolute(matrix.value[4+row]))+Absolute(matrix.value[8+row]));
    runtime.projectionValid=1;
    return &matrix;
}

void ConnectShaderScriptMatrices(ShaderScriptRuntime& script,ShaderMatrixRuntime& matrices) {
    matrices.script=&script;
    script.matrixContext=&matrices;
    script.cachedInverseWorldView=InverseGetter;
    script.cachedWorldViewProjection=ProjectionGetter;
}
} // namespace dagor_native::shaders
