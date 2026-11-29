#ifndef LLMC_TOK_DEFINE
#define LLMC_TOK_DEFINE
#include <stdint.h>

typedef struct tokenizer tokenizer;

/* Prototypes */
tokenizer *tokCreate(uint32_t vocabSize);
void tokFree(tokenizer* tok);


#ifdef LLMC_TEST

// Test function for the tokenizer
void tokTest(void);

#endif // LLMC_TEST



#endif // LLMC_TOK


