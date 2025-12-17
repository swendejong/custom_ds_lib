#ifndef GRAPH_H
#define GRAPH_H

#include <stddef.h>

// Adjacency list node
typedef struct AdjNode {
  void *data;
  struct AdjNode *next;
} AdjNode;

// Vertex in the graph
typedef struct Vertex {
  void *data;
  AdjNode *adj; // adjacency list
  struct Vertex *next;
} Vertex;

// Graph structure
typedef struct {
  Vertex *vertices;
  size_t size;
  int directed;                           // 0 = undirected, 1 = directed
  int (*cmp)(const void *, const void *); // comparison function
} Graph;

// Function prototypes
Graph *graph_create(int directed, int (*cmp)(const void *, const void *));
void graph_add_vertex(Graph *g, void *data);
void graph_add_edge(Graph *g, void *from, void *to);
Vertex *graph_find_vertex(Graph *g, void *data);
void graph_print(Graph *g, void (*print)(void *));
void graph_free(Graph *g);

#endif
