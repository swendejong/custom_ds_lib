#include "linked_list.h"
#include <stdio.h>
#include <stdlib.h>

LinkedList *ll_create() {
  LinkedList *list = malloc(sizeof(LinkedList));
  if (!list)
    return NULL;
  list->head = NULL;
  list->size = 0;
  return list;
}

void ll_append(LinkedList *list, void *data) {
  Node *node = malloc(sizeof(Node));
  if (!node)
    return;
  node->data = data;
  node->next = NULL;

  if (!list->head) {
    list->head = node;
  } else {
    Node *current = list->head;
    while (current->next)
      current = current->next;
    current->next = node;
  }
  list->size++;
}

void ll_prepend(LinkedList *list, void *data) {
  Node *node = malloc(sizeof(Node));
  if (!node)
    return;
  node->data = data;
  node->next = list->head;
  list->head = node;
  list->size++;
}

void *ll_get(LinkedList *list, size_t index) {
  if (index >= list->size)
    return NULL;
  Node *current = list->head;
  for (size_t i = 0; i < index; i++)
    current = current->next;
  return current->data;
}

size_t ll_size(LinkedList *list) { return list->size; }

void ll_remove(LinkedList *list, size_t index) {
  if (!list->head || index >= list->size)
    return;

  Node *temp;
  if (index == 0) {
    temp = list->head;
    list->head = list->head->next;
  } else {
    Node *current = list->head;
    for (size_t i = 0; i < index - 1; i++)
      current = current->next;
    temp = current->next;
    current->next = temp->next;
  }
  free(temp);
  list->size--;
}

void ll_free(LinkedList *list) {
  Node *current = list->head;
  while (current) {
    Node *next = current->next;
    free(current);
    current = next;
  }
  free(list);
}
