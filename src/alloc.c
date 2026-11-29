#include <stdlib.h>
#include <stdio.h>
#include "alloc.h"

/* Memory allocator of the library.
 *
 * Allocates memory with malloc and checks if the
 * pointer is NULL. Aborts on allocation failure. The
 * returned pointer is never NULL, so the caller doesn't
 * need to check.
 *
 * The caller must not try to allocate 0 byte. malloc(0)
 * might return NULL even if memory is available.
 */
void *memAlloc(size_t size) {
	void *ptr = malloc(size);
	if (ptr == NULL) {
		fprintf(stderr, "Allocation of memory failed; aborting.\n");
		abort();
	}
	return ptr;
}

/* Same as memAlloc, but with clear allocation.
 * Aborts on allocation failure.
 */
void *memCalloc(size_t count, size_t size) {
	void *ptr = calloc(count, size);
	if (ptr == NULL) {
		fprintf(stderr, "Allocation of memory failed; aborting.\n");
		abort();
	}
	return ptr;
}
