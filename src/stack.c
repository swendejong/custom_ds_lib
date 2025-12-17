#include "stack.h"
#include <stdio.h>
#include <stdlib.h>

Stack *stack_create(size_t initial_capacity) {
  Stack *stack = malloc(sizeof(Stack));
  if (!stack)
    return NULL;
  stack->data = da_create(initial_capacity);
  if (!stack->data) {
    free(stack);
    return NULL;
  }
  return stack;
}

void stack_push(Stack *stack, void *element) {
  da_append(stack->data, element);
}

void *stack_pop(Stack *stack) {
  size_t size = da_size(stack->data);
  if (size == 0)
    return NULL;
  void *elem = da_get(stack->data, size - 1);
  // Reduce size without reallocating for simplicity
  stack->data->size--;
  return elem;
}

void *stack_peek(Stack *stack) {
  size_t size = da_size(stack->data);
  if (size == 0)
    return NULL;
  return da_get(stack->data, size - 1);
}

size_t stack_size(Stack *stack) { return da_size(stack->data); }

void stack_free(Stack *stack) {
  if (!stack)
    return;
  da_free(stack->data);
  free(stack);
}
