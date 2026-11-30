/*
 * Example: Tokenize the string aaabdaaabac
 *
 * 	
 * 	We repeat these three actions:
 * 	- Count the neighbouring pairs
 * 	- Pick the most frequent one
 * 	- Replace it everywhere with a new token
 * 	
 * 	First round: aa is the most common pair
 *		[a a] [a] [b] [d] [a a] [a] [b] [a] [c]
 *		  |    |   |   |    |    |   |   |   | 
 *		  Z    a   b   d    Z    a   b   a   c
 *
 *	Second round: there're two pairs that appear twice, [ab] and [Za].
 *	We use the tie rule: take the pair with the lower token id. Hence
 *		[Z] [a b] [d] [Z] [a b] [a] [c]
 *		 |    |    |   |    |    |   |
 *		 Z    Y    d   Z    Y    a   c
 *	
 *
 */
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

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

void printSeq(uint32_t *seq, size_t ntok) {
	printf("[");
	for (size_t i = 0; i<ntok; ++i)
		printf(" %d ", seq[i]);
	printf("]");
}

/* Replaces the merfed pair specified in `tokm` with the
 * new token ID `newId`. It needs the number of tokens in
 * the original sequence.
 *
 * It modifies the sequence in place using two pointers ((r)ead and (w)rite).
 * By construction, r >= w for any state and therefore the in-place
 * replacement is safe.
 *
 * Returns the index w to the end of the new sequence.
 */
static size_t tokApplyMerge(uint32_t *seq, size_t ntok, tokMerge tokm, uint32_t newId) {
	size_t r = 0;
	size_t w = 0;

	while(r < ntok) {
		if (r+1 < ntok && seq[r] == tokm.l && seq[r+1] == tokm.r) {
			seq[w] = newId;
			r+=2; ++w;
		} else {
			seq[w] = seq[r];	
			++w; ++r;
		}
	}
	return w;
}

#ifdef LLMC_TEST

void tokTest(void) {
	tokenizer *tok = tokCreate(512);
	tokFree(tok);

	uint32_t seq[] = {97, 97, 97, 98, 100, 97, 97, 97, 98, 97, 99}; //  a a a b d a a a b a c
	size_t n = tokApplyMerge(seq, 11, (tokMerge){97,97}, 256);
	ASSERT(n==9);

	uint32_t expected[] = {256, 97, 98, 100, 256, 97, 98, 97, 99}; // Z a b d Z a b a c
	for (size_t i = 0; i < n; ++i)
		ASSERT(seq[i] == expected[i]);
}

#endif
