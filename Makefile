# llm.covstra - pure C LLM
# Makefile

# -----------------------------------------
#  Directories
# -----------------------------------------
SRC_FOLDER = src
HEADER_FILES := $(wildcard $(SRC_FOLDER)/*.h)
SRC_FILES := $(wildcard $(SRC_FOLDER)/*.c)

# --------------------------------------------------
# Platform detection
# --------------------------------------------------
UNAME_S := $(shell uname -s)

ifeq ($(UNAME_S), Darwin)
	# macOS specific flags
	CC := clang
	PLATFORM := macos
else ifeq ($(UNAME_S), Linux)
	# Linux specific flags
	CC := gcc
	PLATFORM := linux
endif

# -------------------------------------------------------
# Compiler flags
# -------------------------------------------------------
CFLAGS := -Wall -Wextra -march=native -I$(SRC_FOLDER) $(PLATFORM_CFLAGS)
DEBUG_FLAGS := -g -O0 -std=c11 -DLLMC_TEST -fsanitize=address,undefined

# --------------------------------------------------
# Targets
# --------------------------------------------------
.PHONY: test clean info compdb

test: llm_test
	./llm_test

llm_test: $(SRC_FOLDER)/test.c $(SRC_FILES) $(HEADER_FILES)
	$(CC) $(CFLAGS) $(DEBUG_FLAGS) $(SRC_FILES) -o $@ 

# Editor support
compdb:
	bear -- $(MAKE) -B test

clean:
	rm -rf llm_test llm_test.dSYM

info:
	@echo "Platform: $(PLATFORM)"
	@echo "Compiler: $(CC)"
	@echo "CFLAGS: $(CFLAGS)"


