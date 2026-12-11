#pragma once
#include <stdlib.h>
#define MALLOC_CAP_SPIRAM 0
#define MALLOC_CAP_INTERNAL 0
#define MALLOC_CAP_DMA 0
static inline void *heap_caps_malloc(size_t n, int caps) { (void)caps; return malloc(n); }
static inline void *heap_caps_calloc(size_t c, size_t n, int caps) { (void)caps; return calloc(c, n); }
static inline size_t heap_caps_get_free_size(int caps) { (void)caps; return 100000; }
