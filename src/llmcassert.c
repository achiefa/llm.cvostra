#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "llmcassert.h"

#define BUFFER_SIZE 256

void reportAssertionFailure(const char *expression, const char *file, uint32_t line) {
	// Print the assertion failure message
	fprintf(stderr, "%sAssertion failed%s\n", RED, RESET);
	fprintf(stderr, "%sExpression%s: %s\n", BLUE, RESET, expression);
	fprintf(stderr, "%sFile%s: %s\n", BLUE, RESET, file);
	fprintf(stderr, "%sLine%s: %d\n\n", BLUE, RESET, line);

	// Print surroinding code
	FILE *sourceFile = fopen(file, "r");
	if (sourceFile) {
		char buffer[BUFFER_SIZE];
		char lines[11][BUFFER_SIZE];
		uint32_t start = (line > 5) ? line - 5 : 1;
		uint32_t end = line + 5;
		uint32_t currentLine = 0;
		size_t count = 0;
		size_t longest = 0;
		
		// Collect the lines
		while (fgets(buffer, sizeof(buffer), sourceFile)) {
			++currentLine;
			if (currentLine < start) continue;
			if (currentLine > end) break;
			
			buffer[strcspn(buffer, "\n")] = '\0';
			strcpy(lines[count], buffer);

			size_t len = strlen(buffer);
			if (len > longest) longest = len;
			++count;	
		}

		// Print the delimiters
		char delim[BUFFER_SIZE+10];
		size_t n = longest + 10;
                memset(delim, '#', n);
                delim[n] = '\0';
                fprintf(stderr, "%s\n", delim);

		for (size_t i = 0; i < count; ++i) {
			uint32_t nl = start + i;
			if (nl == line) 
				fprintf(stderr, "  %s%d: %s	<-------%s\n", RED, nl, lines[i], RESET);
			else 
				fprintf(stderr, "  %d: %s\n", nl, lines[i]);
		}

		fprintf(stderr, "%s\n", delim);
		fclose(sourceFile);
	}
	else {
		fprintf(stderr, "Unable to open source file to display code context.\n");
	}
	fprintf(stderr, "%sExiting program due to assertion failure.%s\n", RED, RESET);
}
