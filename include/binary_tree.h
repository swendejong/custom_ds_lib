#ifndef BINARY_TREE_H
#define BINARY_TREE_H

#include <stddef.h>

// Node structure
typedef struct BTNode {
  void *data;
  struct BTNode *left;
  struct BTNode *right;
} BTNode;

// Binary Tree structure
typedef struct {
  BTNode *root;
  size_t size;
  int (*cmp)(const void *, const void *); // comparison function
} BinaryTree;

// Function prototypes
BinaryTree *bt_create(int (*cmp)(const void *, const void *));
void bt_insert(BinaryTree *tree, void *data);
void *bt_search(BinaryTree *tree, void *key);
void bt_inorder(BinaryTree *tree, void (*visit)(void *));
size_t bt_size(BinaryTree *tree);
void bt_free(BinaryTree *tree);

#endif
