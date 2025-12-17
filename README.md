# Custom Data Structures Library in C

A fully-featured **C library** implementing common data structures for learning and portfolio purposes.  
This library provides **linear, non-linear, and hashing data structures** with a simple API, ready to use in C projects.

---

## Features

### Linear Structures

- **Dynamic Array (`DynamicArray`)**
  - Resizable array storing `void*` elements
  - Functions: create, append, get, set, size, free
- **Linked List (`LinkedList`)**
  - Singly linked list storing `void*` elements
  - Functions: create, append, prepend, get, remove, size, free
- **Stack (`Stack`)**
  - LIFO stack implemented using Dynamic Array
  - Functions: create, push, pop, peek, size, free

### Non-linear Structures

- **Binary Tree (`BinaryTree`)**
  - Generic Binary Search Tree
  - Supports insertion, search, inorder traversal
- **Graph (`Graph`)**
  - Directed or undirected graph
  - Adjacency list implementation
  - Functions: add vertex, add edge, print, free

### Hashing

- **Map / Hash Table (`Map`)**
  - Key-value store with separate chaining
  - Generic keys and values with custom hash and compare functions
  - Functions: create, put, get, contains, remove, free

---

## Directory Structure

```
custom_ds_lib/
├── include/         # Header files
│   ├── array.h
│   ├── linked_list.h
│   ├── stack.h
│   ├── binary_tree.h
│   ├── graph.h
│   └── map.h
├── src/             # Implementation files
│   ├── array.c
│   ├── linked_list.c
│   ├── stack.c
│   ├── binary_tree.c
│   ├── graph.c
│   └── map.c
├── examples/        # Example usage
│   └── main.c
├── Makefile         # Build system
└── README.md
```

---

## Build Instructions

**Requirements:** `gcc` (or any C compiler), `make`

1. **Build the library and example executable:**

```bash
make
```

2. **Run the example:**

```bash
make run
```

3. **Clean compiled files:**

```bash
make clean
```

---

## Usage Examples

### Dynamic Array

```c
DynamicArray *arr = da_create(2);
int x = 10;
da_append(arr, &x);
printf("Array size: %zu\n", da_size(arr));
da_free(arr);
```

### Linked List

```c
LinkedList *list = ll_create();
int a = 1;
ll_append(list, &a);
ll_free(list);
```

### Stack

```c
Stack *stack = stack_create(2);
stack_push(stack, &x);
int *val = (int*)stack_pop(stack);
stack_free(stack);
```

### Binary Tree

```c
BinaryTree *tree = bt_create(int_cmp);
bt_insert(tree, &x);
bt_inorder(tree, print_int);
bt_free(tree);
```

### Graph

```c
Graph *g = graph_create(0, str_cmp); // undirected
graph_add_vertex(g, "A");
graph_add_vertex(g, "B");
graph_add_edge(g, "A", "B");
graph_free(g);
```

### Map / Hash Table

```c
Map *map = map_create(10, simple_hash, str_cmp);
map_put(map, "apple", "red");
char *val = (char*)map_get(map, "apple");
map_free(map);
```

---

## Portfolio Notes

- Fully **modular and reusable** static library (`libcustomds.a`)
- **Generic structures** using `void*` pointers
- Includes **example usage** and **Makefile** for easy compilation
- Ready to extend with more data structures or algorithms

---

## License

MIT License © [Swen de Jong]
