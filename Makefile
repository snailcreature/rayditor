ENV ?= release
# Compiler
CC = gcc
# Compiler flags
ifeq (ENV, "develop")
	CFLAGS = -Wall -Wextra -Werror -pedantic -std=c2x -lraylib -lGL -lm -lpthread -ldl -lrt -lX11 -fsanitize=address -g -Og
else
	CFLAGS = -Wall -Wextra -Werror -pedantic -std=c2x -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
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

# Default rule
all: $(TARGET)

$(TARGET): $(OBJS) | $(BIN_DIR)
	@echo "Making $@"
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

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
