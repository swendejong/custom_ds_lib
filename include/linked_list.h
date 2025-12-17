#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <stddef.h>

// Node structure
typedef struct Node {
  void *data;
  struct Node *next;
} Node;

// Linked list structure
typedef struct {
  Node *head;
  size_t size;
} LinkedList;

// Function prototypes
LinkedList *ll_create();
void ll_append(LinkedList *list, void *data);
void ll_prepend(LinkedList *list, void *data);
void *ll_get(LinkedList *list, size_t index);
size_t ll_size(LinkedList *list);
void ll_remove(LinkedList *list, size_t index);
void ll_free(LinkedList *list);

#endif
