#ifndef LLMC_ASSERT
#define LLMC_ASSERT

#include <stdint.h>
#include <stdlib.h>

#define RED "\033[1;31m"
#define BLUE "\033[1;34m"
#define GREEN "\033[1;32m"
#define RESET "\033[0m"

#define ASSERT(expr)                                           \
    do {                                                       \
        if (expr) {                                            \
        } else {                                               \
            reportAssertionFailure(#expr, __FILE__, __LINE__); \
            abort();                                           \
        }                                                      \
    } while (0)

void reportAssertionFailure(const char *expression, const char *file, uint32_t line);

#endif // LLMC_ASSERT
