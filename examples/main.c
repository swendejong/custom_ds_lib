#include "array.h"
#include "binary_tree.h"
#include "graph.h"
#include "linked_list.h"
#include "map.h"
#include "stack.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --------------- helper functions ---------------
int int_cmp(const void *a, const void *b) { return (*(int *)a - *(int *)b); }

void print_int(void *data) { printf("%d ", *(int *)data); }

int const_str_cmp(const void *a, const void *b) {
  return strcmp((const char *)a, (const char *)b);
}

int str_cmp(void *a, void *b) { return strcmp((char *)a, (char *)b); }

void print_str(void *data) { printf("%s", (char *)data); }

size_t simple_hash(void *key) {
  char *str = (char *)key;
  size_t hash = 0;
  while (*str) {
    hash = hash * 31 + (unsigned char)(*str);
    str++;
  }
  return hash;
}

int main() {
  // ---------------- Array ----------------
  DynamicArray *arr = da_create(2);

  int a = 10, b = 20, c = 30;
  da_append(arr, &a);
  da_append(arr, &b);
  da_append(arr, &c);

  printf("Dynamic Array:\n");
  printf("Array size: %zu\n", da_size(arr));
  for (size_t i = 0; i < da_size(arr); i++) {
    printf("Element %zu: %d\n", i, *(int *)da_get(arr, i));
  }

  da_free(arr);

  // --------------- Linked List ----------------
  LinkedList *list = ll_create();

  int d = 10, e = 20, f = 30;
  ll_append(list, &d);
  ll_append(list, &e);
  ll_prepend(list, &f); // list: 30 -> 10 -> 20

  printf("\nLinked List:\n");
  printf("List size: %zu\n", ll_size(list));
  for (size_t i = 0; i < ll_size(list); i++) {
    printf("Element %zu: %d\n", i, *(int *)ll_get(list, i));
  }

  ll_remove(list, 1); // remove middle element (10)
  printf("After removal, size: %zu\n", ll_size(list));

  ll_free(list);

  // ---------------- Stack ----------------
  Stack *stack = stack_create(2);

  int x = 100, y = 200, z = 300;
  stack_push(stack, &x);
  stack_push(stack, &y);
  stack_push(stack, &z);

  printf("\nStack:\n");
  printf("Stack size: %zu\n", stack_size(stack));
  while (stack_size(stack) > 0) {
    int *val = (int *)stack_pop(stack);
    printf("Popped: %d\n", *val);
  }

  stack_free(stack);

  // -------------- Binary tree ----------------
  BinaryTree *tree = bt_create(int_cmp);

  int nums[] = {50, 30, 70, 20, 40, 60, 80};
  for (int i = 0; i < 7; i++)
    bt_insert(tree, &nums[i]);

  printf("\nBinary Tree Inorder Traversal:\n");
  bt_inorder(tree, print_int);
  printf("\nTree size: %zu\n", bt_size(tree));

  int key = 60;
  int *found = (int *)bt_search(tree, &key);
  if (found)
    printf("Found key %d in tree.\n", *found);
  else
    printf("Key %d not found.\n", key);

  bt_free(tree);

  // ---------------- graph ----------------
  Graph *g = graph_create(0, const_str_cmp); // undirected graph

  char *vertices[] = {"A", "B", "C", "D"};
  for (int i = 0; i < 4; i++)
    graph_add_vertex(g, vertices[i]);

  graph_add_edge(g, "A", "B");
  graph_add_edge(g, "A", "C");
  graph_add_edge(g, "B", "D");
  graph_add_edge(g, "C", "D");

  printf("\nGraph adjacency lists:\n");
  graph_print(g, print_str);

  graph_free(g);

  // ---------------- graph ----------------
  Map *map = map_create(10, simple_hash, str_cmp);

  map_put(map, "apple", "red");
  map_put(map, "banana", "yellow");
  map_put(map, "grape", "purple");

  printf("\nMap contents:\n");
  char *keys[] = {"apple", "banana", "grape", "orange"};
  for (int i = 0; i < 4; i++) {
    char *val = (char *)map_get(map, keys[i]);
    if (val)
      printf("%s -> %s\n", keys[i], val);
    else
      printf("%s not found\n", keys[i]);
  }

  map_remove(map, "banana");
  printf("\nAfter removing 'banana':\n");
  char *val = (char *)map_get(map, "banana");
  if (val)
    printf("banana -> %s\n", val);
  else
    printf("banana not found\n");

  map_free(map);

  return 0;
}
