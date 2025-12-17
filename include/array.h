#ifndef ARRAY_H
#define ARRAY_H

#include <stddef.h>

// Dynamic array structure
typedef struct {
  void **data;     // Pointer to an array of void* elements
  size_t size;     // Current number of elements
  size_t capacity; // Current capacity
} DynamicArray;

// Function prototypes
DynamicArray *da_create(size_t initial_capacity);
void da_append(DynamicArray *arr, void *element);
void *da_get(DynamicArray *arr, size_t index);
void da_set(DynamicArray *arr, size_t index, void *element);
size_t da_size(DynamicArray *arr);
void da_free(DynamicArray *arr);

#endif
