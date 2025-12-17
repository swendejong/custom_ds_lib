#include "array.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

DynamicArray *da_create(size_t initial_capacity) {
  DynamicArray *arr = malloc(sizeof(DynamicArray));
  if (!arr)
    return NULL;

  arr->data = malloc(initial_capacity * sizeof(void *));
  if (!arr->data) {
    free(arr);
    return NULL;
  }

  arr->size = 0;
  arr->capacity = initial_capacity;
  return arr;
}

void da_append(DynamicArray *arr, void *element) {
  if (arr->size >= arr->capacity) {
    size_t new_capacity = arr->capacity * 2;
    void **new_data = realloc(arr->data, new_capacity * sizeof(void *));
    if (!new_data) {
      fprintf(stderr, "Failed to resize array\n");
      return;
    }
    arr->data = new_data;
    arr->capacity = new_capacity;
  }
  arr->data[arr->size++] = element;
}

void *da_get(DynamicArray *arr, size_t index) {
  if (index >= arr->size)
    return NULL;
  return arr->data[index];
}

void da_set(DynamicArray *arr, size_t index, void *element) {
  if (index >= arr->size)
    return;
  arr->data[index] = element;
}

size_t da_size(DynamicArray *arr) { return arr->size; }

void da_free(DynamicArray *arr) {
  if (!arr)
    return;
  free(arr->data);
  free(arr);
}
