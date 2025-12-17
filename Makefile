# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -Iinclude
AR = ar
ARFLAGS = rcs

# Library name
LIB = libcustomds.a

# Source files
SRC = src/array.c \
      src/linked_list.c \
      src/stack.c \
      src/binary_tree.c \
      src/graph.c \
      src/map.c

# Object files
OBJ = $(SRC:.c=.o)

# Example executable
EXAMPLE = examples/main

.PHONY: all clean run

# Default target: build library and example
all: $(LIB) $(EXAMPLE)

# Build static library
$(LIB): $(OBJ)
	$(AR) $(ARFLAGS) $@ $^

# Compile object files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Build example
$(EXAMPLE): examples/main.c $(LIB)
	$(CC) $(CFLAGS) $< -L. -lcustomds -o $@

# Run example (build if needed)
run: $(EXAMPLE)
	./$(EXAMPLE)

# Clean compiled files
clean:
	rm -f $(OBJ) $(LIB) $(EXAMPLE)

