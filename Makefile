# Makefile for building the language-pen project

# Compiler and flags
CC      := gcc
CSTD    := -std=c99
WARN    := -Wall -Wextra -Werror
INCLUDE := -Isrc/pipeline

RELEASE_FLAGS := -O2
DEBUG_FLAGS   := -O0 -g -fsanitize=address,undefined -fno-omit-frame-pointer

# Source files
SRCS := $(wildcard src/pipeline/*.c) $(wildcard src/host/*.c)

# Output directories for object files
REL_DIR := build/release
DBG_DIR := build/debug

REL_OBJS := $(patsubst src/%.c,$(REL_DIR)/%.o,$(SRCS))
DBG_OBJS := $(patsubst src/%.c,$(DBG_DIR)/%.o,$(SRCS))

# Targets you type
.PHONY: all release debug clean

all: release
release: $(REL_DIR)/pen
debug:   $(DBG_DIR)/pen

# Rules for linking the final executables
$(REL_DIR)/pen: $(REL_OBJS)
	$(CC) $(RELEASE_FLAGS) $^ -o $@

$(DBG_DIR)/pen: $(DBG_OBJS)
	$(CC) $(DEBUG_FLAGS) $^ -o $@

# Rules for compiling individual source files into object files
$(REL_DIR)/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CSTD) $(WARN) $(INCLUDE) $(RELEASE_FLAGS) -MMD -MP -c $< -o $@

$(DBG_DIR)/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CSTD) $(WARN) $(INCLUDE) $(DEBUG_FLAGS) -MMD -MP -c $< -o $@


# Clean
clean:
	rm -rf build

-include $(REL_OBJS:.o=.d) $(DBG_OBJS:.o=.d)