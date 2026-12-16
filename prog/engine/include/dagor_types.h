// ============================================================================
// Dagor Engine 2.0 (Gaijin Entertainment / Lada Racing Club)
// Core Types & Definitions Header
// ============================================================================

#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <cassert>
#include <cstdio>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

// Dagor 32-bit Color (A8R8G8B8 format)
typedef uint32_t E3DCOLOR;

#define E3DCOLOR_ARGB(a, r, g, b) \
    ((E3DCOLOR)((((a) & 0xFF) << 24) | (((r) & 0xFF) << 16) | (((g) & 0xFF) << 8) | ((b) & 0xFF)))
#define E3DCOLOR_RGBA(r, g, b, a) \
    ((E3DCOLOR)((((a) & 0xFF) << 24) | (((r) & 0xFF) << 16) | (((g) & 0xFF) << 8) | ((b) & 0xFF)))
#define E3DCOLOR_RGB(r, g, b) \
    E3DCOLOR_ARGB(255, (r), (g), (b))

#define E3DCOLOR_A(c) (((c) >> 24) & 0xFF)
#define E3DCOLOR_R(c) (((c) >> 16) & 0xFF)
#define E3DCOLOR_G(c) (((c) >> 8) & 0xFF)
#define E3DCOLOR_B(c) ((c) & 0xFF)

// Common Engine Return Codes
enum DagorResult {
    DAGOR_OK = 0,
    DAGOR_FAIL = -1,
    DAGOR_ERR_INVALID_ARG = -2,
    DAGOR_ERR_OUT_OF_MEMORY = -3,
    DAGOR_ERR_NOT_INITIALIZED = -4,
    DAGOR_ERR_FILE_NOT_FOUND = -5,
    DAGOR_ERR_NOT_SUPPORTED = -6
};

// Alignment macros
#if defined(_MSC_VER)
#define DAGOR_ALIGN(n) __declspec(align(n))
#elif defined(__GNUC__)
#define DAGOR_ALIGN(n) __attribute__((aligned(n)))
#else
#define DAGOR_ALIGN(n)
#endif

// Dagor Assertions & Diagnostics
#ifndef G_ASSERT
#define G_ASSERT(expr) assert(expr)
#endif

#ifndef G_VERIFY
#define G_VERIFY(expr) do { if (!(expr)) { \
    fprintf(stderr, "verify failed in %s:%i: \"%s\"\n", __FILE__, __LINE__, #expr); \
    assert(expr); \
} } while (0)
#endif

#define DAGOR_FATAL(msg, ...) do { \
    fprintf(stderr, "[FATAL ERROR] " msg "\n", ##__VA_ARGS__); \
    abort(); \
} while(0)
