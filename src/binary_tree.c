#include "binary_tree.h"
#include <stdio.h>
#include <stdlib.h>

static BTNode *bt_create_node(void *data) {
  BTNode *node = malloc(sizeof(BTNode));
  if (!node)
    return NULL;
  node->data = data;
  node->left = node->right = NULL;
  return node;
}

BinaryTree *bt_create(int (*cmp)(const void *, const void *)) {
  BinaryTree *tree = malloc(sizeof(BinaryTree));
  if (!tree)
    return NULL;
  tree->root = NULL;
  tree->size = 0;
  tree->cmp = cmp;
  return tree;
}

static BTNode *bt_insert_node(BTNode *root, void *data,
                              int (*cmp)(const void *, const void *)) {
  if (!root)
    return bt_create_node(data);

  if (cmp(data, root->data) < 0)
    root->left = bt_insert_node(root->left, data, cmp);
  else
    root->right = bt_insert_node(root->right, data, cmp);

  return root;
}

void bt_insert(BinaryTree *tree, void *data) {
  if (!tree)
    return;
  tree->root = bt_insert_node(tree->root, data, tree->cmp);
  tree->size++;
}

static void *bt_search_node(BTNode *root, void *key,
                            int (*cmp)(const void *, const void *)) {
  if (!root)
    return NULL;

  int comparison = cmp(key, root->data);
  if (comparison == 0)
    return root->data;
  if (comparison < 0)
    return bt_search_node(root->left, key, cmp);
  return bt_search_node(root->right, key, cmp);
}

void *bt_search(BinaryTree *tree, void *key) {
  if (!tree)
    return NULL;
  return bt_search_node(tree->root, key, tree->cmp);
}

static void bt_inorder_traverse(BTNode *node, void (*visit)(void *)) {
  if (!node)
    return;
  bt_inorder_traverse(node->left, visit);
  visit(node->data);
  bt_inorder_traverse(node->right, visit);
}

void bt_inorder(BinaryTree *tree, void (*visit)(void *)) {
  if (!tree)
    return;
  bt_inorder_traverse(tree->root, visit);
}

static void bt_free_nodes(BTNode *node) {
  if (!node)
    return;
  bt_free_nodes(node->left);
  bt_free_nodes(node->right);
  free(node);
}

void bt_free(BinaryTree *tree) {
  if (!tree)
    return;
  bt_free_nodes(tree->root);
  free(tree);
}

size_t bt_size(BinaryTree *tree) {
  if (!tree)
    return 0;
  return tree->size;
}
