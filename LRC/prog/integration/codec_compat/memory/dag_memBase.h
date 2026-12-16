#pragma once
#include <stddef.h>

// Ogg's legacy C headers require only these declarations. Keep the same C
// signatures without importing the modern Dagor C++ allocator/new templates
// into the extern-C codec include block. Implementations remain external.
#ifdef __cplusplus
extern "C" {
#endif
void* memalloc_default(size_t);
void* memcalloc_default(size_t, size_t);
void* memrealloc_default(void*, size_t);
void memfree_default(void*);
#ifdef __cplusplus
}
#endif
