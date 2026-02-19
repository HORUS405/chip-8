# =========================
# CHIP-8 Emulator Makefile
# =========================

# Compiler and flags
CC      := gcc
CFLAGS  := -Wall -Wextra -std=c11 -O2
LDFLAGS := -lSDL2

# Project structure
SRC_DIR := src
OBJ_DIR := obj
BIN_DIR := bin

TARGET  := $(BIN_DIR)/chip8

# Find all .c files and map to .o files
SRCS := $(wildcard $(SRC_DIR)/*.c)
OBJS := $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

# Default target
all: $(TARGET)

# Linking
$(TARGET): $(OBJS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(OBJS) -o $@ $(LDFLAGS)
	@echo "✅ Build complete: $(TARGET)"

# Compilation
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Clean up
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)
	@echo "🧹 Cleaned build files."

# Run emulator with a ROM
run: all
	./$(TARGET) roms/pong.ch8

# Debug build (no optimization, with -g)
debug: CFLAGS := -Wall -Wextra -std=c11 -g -DDEBUG
debug: clean all
	@echo "🔍 Built debug version."

# Phony targets
.PHONY: all clean run debug
