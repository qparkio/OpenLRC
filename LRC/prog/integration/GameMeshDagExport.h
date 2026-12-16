#pragma once
#include "GameShaderMeshPackingBindings.h"
#include "GameProcessFoundation.h"
#include "native_shader_script.h"

namespace lrc::game {
//0067e514 forwards the mesh and three real arguments to0067e528. This is a
//DAG file export used by portal diagnostics, with the same captured mesh data.
std::uint32_t __fastcall ExportGameMeshDag(const char* filename,NativeGameMeshPacking*,
    const dagor_native::shaders::ShaderAffineMatrix*,const char* nodeName); //RET08
}
