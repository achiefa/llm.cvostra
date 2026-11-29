#ifndef LLMC_ALLOC
#define LLMC_ALLOC

#include <stddef.h>

/* Prototypes */
void *memAlloc(size_t size);
void *memCalloc(size_t count, size_t size);

#endif // LLMC_ALLOC
