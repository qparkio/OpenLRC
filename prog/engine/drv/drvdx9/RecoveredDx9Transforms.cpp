#include "../../include/native_dx9_transforms.h"
#include "../../include/native_matrix_arithmetic.h"
#include <cstring>

#if defined(_MSC_VER)
#define LRC_TRANSFORM_FASTCALL __fastcall
#else
#define LRC_TRANSFORM_FASTCALL __attribute__((fastcall))
#endif

namespace dagor_native::dx9 {
namespace {
using matrix_detail::X87Intermediate;
using matrix_detail::Absolute;
void Report(TransformRuntime& runtime,TransformFailure failure,Result result,std::uint32_t line) {
    if(runtime.diagnostics.report)runtime.diagnostics.report(runtime.diagnostics.context,failure,result,line);
}
TransformDevice9* Device(TransformRuntime& runtime) {return reinterpret_cast<TransformDevice9*>(runtime.render->device);}
void Invalidate(TransformRuntime& runtime,std::uint32_t which) {
    if(which==3){runtime.perspectiveValid=0;runtime.projectionValid=0;}
    else if(which==0x100 || which==2){runtime.worldViewValid=0;runtime.projectionValid=0;}
}
void Identity(AffineTransform& matrix) {
    for(float& value:matrix.value)value=0;matrix.value[0]=matrix.value[4]=matrix.value[8]=1;
}
void Identity(MatrixTransform& matrix) {
    for(float& value:matrix.value)value=0;matrix.value[0]=matrix.value[5]=matrix.value[10]=matrix.value[15]=1;
}
void Multiply(MatrixTransform& output,const MatrixTransform& left,const MatrixTransform& right) {
    MatrixTransform temporary;
    for(unsigned column=0;column<4;++column)for(unsigned row=0;row<4;++row) {
        X87Intermediate sum=0;
        for(unsigned component=0;component<4;++component)
            sum=sum+X87Intermediate(left.value[component*4+row])*X87Intermediate(right.value[column*4+component]);
        temporary.value[column*4+row]=static_cast<float>(sum);
    }
    output=temporary;
}
} // namespace

//007E66BC. Native HRESULT success is exactly zero, not SUCCEEDED(hr).
bool SetMatrixTransform(TransformRuntime& runtime,std::uint32_t which,const MatrixTransform* matrix) {
    auto* device=Device(runtime);const auto result=device->methods->SetTransform(device,which,matrix);
    if(result!=0){Report(runtime,TransformFailure::SetTransform,result,0x87);return false;}
    Invalidate(runtime,which);return true;
}
//007E6738. A failed COM call may still have written its output buffer.
bool GetMatrixTransform(TransformRuntime& runtime,std::uint32_t which,MatrixTransform* matrix) {
    if(!matrix){Report(runtime,TransformFailure::NullOutput,0,0x8e);return false;}
    auto* device=Device(runtime);const auto result=device->methods->GetTransform(device,which,matrix);
    if(result!=0){Report(runtime,TransformFailure::GetTransform,result,0x90);return false;}
    return true;
}
//007E67A8. Affine columns are copied verbatim; the fourth row is0001.
bool SetAffineTransform(TransformRuntime& runtime,std::uint32_t which,const AffineTransform* matrix) {
    MatrixTransform full;
    for(unsigned column=0;column<4;++column) {
        for(unsigned row=0;row<3;++row)full.value[column*4+row]=matrix->value[column*3+row];
        full.value[column*4+3]=column==3?1.f:0.f;
    }
    auto* device=Device(runtime);const auto result=device->methods->SetTransform(device,which,&full);
    if(result!=0){Report(runtime,TransformFailure::SetTransform,result,0x9a);return false;}
    Invalidate(runtime,which);return true;
}
//007E6868. Unlike the full-matrix getter, failure leaves caller output intact.
bool GetAffineTransform(TransformRuntime& runtime,std::uint32_t which,AffineTransform* matrix) {
    if(!matrix){Report(runtime,TransformFailure::NullOutput,0,0xa2);return false;}
    MatrixTransform full;
    auto* device=Device(runtime);const auto result=device->methods->GetTransform(device,which,&full);
    if(result!=0){Report(runtime,TransformFailure::GetTransform,result,0xa4);return false;}
    for(unsigned column=0;column<4;++column)
        for(unsigned row=0;row<3;++row)matrix->value[column*3+row]=full.value[column*4+row];
    return true;
}

//007E690C. The original returns void, not an HRESULT or success flag.
void GetWorldView(TransformRuntime& runtime,TransformDriver* driver,AffineTransform* output) {
    if(!runtime.worldViewValid)UpdateWorldView(runtime,driver);
    for(unsigned i=0;i<12;++i)output->value[i]=runtime.worldView.value[i];
}
//007E6990. World failure substitutes identity; view failure retains world.
// The native calls are virtual on the original receiver and reload its table.
void UpdateWorldView(TransformRuntime& runtime,TransformDriver* driver) {
    if(!driver->methods->GetAffineTransform(driver,0x100,&runtime.worldView))Identity(runtime.worldView);
    AffineTransform affineView;
    if(driver->methods->GetAffineTransform(driver,2,&affineView)) {
        X87Intermediate w[12],v[12];for(unsigned i=0;i<12;++i){w[i]=runtime.worldView.value[i];v[i]=affineView.value[i];}
        AffineTransform product;
        for(unsigned row=0;row<3;++row) {
            for(unsigned column=0;column<3;++column)
                product.value[column*3+row]=static_cast<float>((v[row]*w[column*3]+v[3+row]*w[column*3+1])+v[6+row]*w[column*3+2]);
            product.value[9+row]=static_cast<float>(((v[row]*w[9]+v[9+row])+v[3+row]*w[10])+v[6+row]*w[11]);
        }
        runtime.worldView=product;
    }
    runtime.worldViewValid=1;
}
//007E6C3C. Optional second output is four axis extents, not a transpose flag.
void GetWorldViewProjection(TransformRuntime& runtime,TransformDriver* driver,MatrixTransform* output,float* extents) {
    if(!runtime.projectionValid)UpdateWorldViewProjection(runtime,driver);
    for(unsigned i=0;i<16;++i)output->value[i]=runtime.worldViewProjection.value[i];
    if(extents)for(unsigned i=0;i<4;++i)extents[i]=runtime.projectionAxisExtents[i];
}
//007E6D08. Each failed transform is handled independently, then the resulting
// cache is marked valid even if every device getter failed.
void UpdateWorldViewProjection(TransformRuntime& runtime,TransformDriver* driver) {
    if(!driver->methods->GetMatrixTransform(driver,0x100,&runtime.worldViewProjection))Identity(runtime.worldViewProjection);
    MatrixTransform matrix;
    if(driver->methods->GetMatrixTransform(driver,2,&matrix))Multiply(runtime.worldViewProjection,matrix,runtime.worldViewProjection);
    if(driver->methods->GetMatrixTransform(driver,3,&matrix))Multiply(runtime.worldViewProjection,matrix,runtime.worldViewProjection);
    const auto& output=runtime.worldViewProjection.value;
    for(unsigned row=0;row<4;++row)
        runtime.projectionAxisExtents[row]=static_cast<float>((Absolute(output[row])+Absolute(output[4+row]))+Absolute(output[8+row]));
    runtime.projectionValid=1;
}

//007E7028. Parameter cache and its valid byte are written before the COM call.
// Failure preserves them and leaves the old world-view-projection validity.
bool SetPerspective(TransformRuntime& runtime,float scaleX,float scaleY,float nearPlane,float farPlane) {
    const X87Intermediate depth=X87Intermediate(farPlane)/(X87Intermediate(farPlane)-X87Intermediate(nearPlane));
    runtime.perspective[0]=scaleX;runtime.perspective[1]=scaleY;
    runtime.perspective[2]=nearPlane;runtime.perspective[3]=farPlane;runtime.perspectiveValid=1;
    MatrixTransform matrix{{scaleX,0,0,0,0,scaleY,0,0,0,0,static_cast<float>(depth),1,0,0,static_cast<float>(-depth*X87Intermediate(nearPlane)),0}};
    auto* device=Device(runtime);const auto result=device->methods->SetTransform(device,3,&matrix);
    if(result!=0){Report(runtime,TransformFailure::SetTransform,result,0xb5);return false;}
    runtime.projectionValid=0;return true;
}
//007E7104.
bool GetPerspective(TransformRuntime& runtime,float* scaleX,float* scaleY,float* nearPlane,float* farPlane) {
    if(!runtime.perspectiveValid){Report(runtime,TransformFailure::PerspectiveUnavailable,0,0xbc);return false;}
    *scaleX=runtime.perspective[0];*scaleY=runtime.perspective[1];*nearPlane=runtime.perspective[2];*farPlane=runtime.perspective[3];return true;
}

namespace {
TransformRuntime& Runtime(TransformDriver* driver){return *static_cast<TransformDriverBindings*>(driver)->runtime;}
std::uint32_t LRC_TRANSFORM_FASTCALL SetAffine(TransformDriver* d,void*,std::uint32_t n,const AffineTransform* m){return SetAffineTransform(Runtime(d),n,m);}
std::uint32_t LRC_TRANSFORM_FASTCALL SetMatrix(TransformDriver* d,void*,std::uint32_t n,const MatrixTransform* m){return SetMatrixTransform(Runtime(d),n,m);}
std::uint32_t LRC_TRANSFORM_FASTCALL GetAffine(TransformDriver* d,void*,std::uint32_t n,AffineTransform* m){return GetAffineTransform(Runtime(d),n,m);}
std::uint32_t LRC_TRANSFORM_FASTCALL GetMatrix(TransformDriver* d,void*,std::uint32_t n,MatrixTransform* m){return GetMatrixTransform(Runtime(d),n,m);}
void LRC_TRANSFORM_FASTCALL WorldView(TransformDriver* d,void*,AffineTransform* m){GetWorldView(Runtime(d),d,m);}
void LRC_TRANSFORM_FASTCALL Projection(TransformDriver* d,void*,MatrixTransform* m,float* e){GetWorldViewProjection(Runtime(d),d,m,e);}
std::uint32_t LRC_TRANSFORM_FASTCALL Perspective(TransformDriver* d,void*,float x,float y,float n,float f){return SetPerspective(Runtime(d),x,y,n,f);}
std::uint32_t LRC_TRANSFORM_FASTCALL PerspectiveParameters(TransformDriver* d,void*,float* x,float* y,float* n,float* f){return GetPerspective(Runtime(d),x,y,n,f);}
template<class Native,class Host>void Slot(Native& destination,Host thunk){static_assert(sizeof(destination)==sizeof(thunk));std::memcpy(&destination,&thunk,sizeof(destination));}
const TransformDriverMethods& Methods(){
    static const auto methods=[] {
        TransformDriverMethods table{};Slot(table.SetAffineTransform,SetAffine);Slot(table.SetMatrixTransform,SetMatrix);
        Slot(table.GetAffineTransform,GetAffine);Slot(table.GetMatrixTransform,GetMatrix);Slot(table.GetWorldView,WorldView);
        Slot(table.GetWorldViewProjection,Projection);Slot(table.SetPerspective,Perspective);Slot(table.GetPerspective,PerspectiveParameters);return table;
    }();return methods;
}
}
void ConnectTransformDriver(TransformDriverBindings& binding,TransformRuntime& runtime){binding.methods=&Methods();binding.runtime=&runtime;}
} // namespace dagor_native::dx9
