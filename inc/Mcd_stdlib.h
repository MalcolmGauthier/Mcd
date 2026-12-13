#pragma once

#include <limits.h>

#include "Mcd_include.h"

static inline void* Mcd_malloc(size_t size)
{
	return HeapAlloc(GetProcessHeap(), 0, size);
}

static inline void* Mcd_calloc(size_t count, size_t size)
{
	// overflow check
	if (!size || count > SIZE_MAX / size)
		return NULL;

	return HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, count * size);
}

static inline void* Mcd_realloc(void* ptr, size_t size)
{
	// HeapReAlloc doesn't support null pointers for allocations, unlike realloc
	return ptr ?
		HeapReAlloc(GetProcessHeap(), 0, ptr, size) :
		Mcd_malloc(size);
}

static inline void Mcd_free(void* ptr)
{
	// HeapFree doesn't support null pointers, unlike free
	if (ptr)
		HeapFree(GetProcessHeap(), 0, ptr);
}