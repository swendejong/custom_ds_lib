#ifndef STACK_H
#define STACK_H

#include "array.h"
#include <stddef.h>

// Stack structure
typedef struct {
  DynamicArray *data;
} Stack;

// Function prototypes
Stack *stack_create(size_t initial_capacity);
void stack_push(Stack *stack, void *element);
void *stack_pop(Stack *stack);
void *stack_peek(Stack *stack);
size_t stack_size(Stack *stack);
void stack_free(Stack *stack);

#endif
