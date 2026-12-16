#pragma once
#include "memory/MathCpuDispatch.h"
#include <cstdint>

namespace lrc::game {
//Process-wide libm dispatch provider for owners that call math::ExpFloat/SinFloat/...
//(PostFX gaussian kernels, CarViewer, scene effects). The original resolves each call to
//one of 21 CPU-specific algorithms at 007ABC00..007B4A84 and only PowDouble has been
//restored. Until the other 20 are restored this provider evaluates them with the host
//CRT, selected by the SAME original target address, so results can differ from the
//original in the last bit. PowDouble keeps the restored original algorithm.
math::MathDispatchProvider& ComposeHostMathProvider(std::uint32_t& classification);
}
