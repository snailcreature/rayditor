ENV ?= release
# Compiler
CC = gcc
# Compiler flags
CFLAGS = -Wall -Wextra -pedantic -std=c2x -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
ifeq (ENV, "develop")
	CFLAGS += -fsanitize=address -g -Og
endif
# Source directory
SRC_DIR = src
# Object directory
OBJ_DIR = build
# Output directory
BIN_DIR = bin

# Source files list
SRCS = $(wildcard $(SRC_DIR)/*.c)
# For each source file, there will be a matching object file
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
# Name of output
TARGET = $(BIN_DIR)/rayditor

# Default recipe
all: $(TARGET)

$(TARGET): $(OBJS) | $(BIN_DIR)
	@echo "Making $@"
	$(CC) $(OBJS) -o $(TARGET) $(CFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	@echo "Making output $@"
	$(CC) $(CFLAGS) -c $< -o $@

$(BIN_DIR) $(OBJ_DIR):
	@echo "Making directory $@"
	mkdir -p $@

clean:
	@echo "Cleaning up build artifacts..."
	rm -rf $(OBJ_DIR) $(BIN_DIR)

# `all` and `clean` are not proper rules
.PHONY: all clean
