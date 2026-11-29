// #include <assert.h>
#include <stdint.h>
#include <stdlib.h>

#include "llmcassert.h"
#include "alloc.h"
#include "tok.h"

#define TOK_BASE_VOCAB 256

/* Container for merged tokens.
 *
 * A merged token is made of a pair (left and right).
 * Each token id is of type uint32 (4 byte) since it
 * is never negatie.
 */
typedef struct {
	uint32_t l, r; // 4 by
} tokMerge;

/* The main tokenizer.
 *
 * Contains the total (fixed) size of the vovabulary,
 * the number of merges, and the pointer to the merged
 * tokens.
 *
 * The 8-byte pointer starts at a multiple of 8, so no
 * padding is needed.
 *
 * Note that external code cannot create or destroy the
 * fields of this structure. These actions are handled
 * by `tokCreate` and `tokFree`.
 *
 * Note that the basis vocabulary has 256 elements, so the
 * merges can only be V - 256.
 */
struct tokenizer {
	uint32_t vocabSize;	// 4 byte
	uint32_t mergeCount;	// 4 byte
	tokMerge *merges;	// 8 byte
};

/* Create a tokenizer.
 *
 * Returns a pointer to the struct tokenizer and
 * allocates the inner merges array. The size of
 * the vocabulary must be bigger the 256, otherwise
 * the program aborts. This resource must be freed
 * using tokFree.
 */
tokenizer *tokCreate(uint32_t vocabSize) {
	ASSERT(vocabSize > TOK_BASE_VOCAB);
	tokenizer *tok = memAlloc(sizeof(tokenizer));
	tok->vocabSize = vocabSize;
	tok->mergeCount = 0;
	tok->merges = memAlloc(sizeof(tokMerge)*(vocabSize - TOK_BASE_VOCAB));
	return tok;
}

/* Free tokenizer.
 *
 * Frees the tokenizer and its merges array.
 */
void tokFree(tokenizer *tok) {
	free(tok->merges);
	free(tok);
}

#ifdef LLMC_TEST

void tokTest(void) {
	tokenizer *tok = tokCreate(512);
	tokFree(tok);
}

#endif
