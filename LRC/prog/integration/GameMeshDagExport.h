#pragma once
#include "GameShaderMeshPackingBindings.h"
#include "GameProcessFoundation.h"
#include "include/native_dx9_driver_dispatch.h"

namespace lrc::game {
//0067e514 forwards the mesh and three real arguments to0067e528. This is a
//DAG file export used by portal diagnostics, with the same captured mesh data.
std::uint32_t __fastcall ExportGameMeshDag(const char* filename,NativeGameMeshPacking*,
    const dagor_native::dx9::MatrixTransform*,const char* nodeName); //RET08
}
