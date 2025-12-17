#include "graph.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Graph *graph_create(int directed, int (*cmp)(const void *, const void *)) {
  Graph *g = malloc(sizeof(Graph));
  if (!g)
    return NULL;
  g->vertices = NULL;
  g->size = 0;
  g->directed = directed;
  g->cmp = cmp;
  return g;
}

static AdjNode *create_adj_node(void *data) {
  AdjNode *node = malloc(sizeof(AdjNode));
  if (!node)
    return NULL;
  node->data = data;
  node->next = NULL;
  return node;
}

void graph_add_vertex(Graph *g, void *data) {
  Vertex *v = malloc(sizeof(Vertex));
  if (!v)
    return;
  v->data = data;
  v->adj = NULL;
  v->next = g->vertices;
  g->vertices = v;
  g->size++;
}

Vertex *graph_find_vertex(Graph *g, void *data) {
  Vertex *v = g->vertices;
  while (v) {
    if (g->cmp(v->data, data) == 0)
      return v;
    v = v->next;
  }
  return NULL;
}

void graph_add_edge(Graph *g, void *from, void *to) {
  Vertex *v_from = graph_find_vertex(g, from);
  Vertex *v_to = graph_find_vertex(g, to);
  if (!v_from || !v_to)
    return;

  // Add to adjacency list
  AdjNode *new_node = create_adj_node(to);
  new_node->next = v_from->adj;
  v_from->adj = new_node;

  if (!g->directed) {
    AdjNode *rev_node = create_adj_node(from);
    rev_node->next = v_to->adj;
    v_to->adj = rev_node;
  }
}

void graph_print(Graph *g, void (*print)(void *)) {
  Vertex *v = g->vertices;
  while (v) {
    print(v->data);
    printf(": ");
    AdjNode *adj = v->adj;
    while (adj) {
      print(adj->data);
      printf(" -> ");
      adj = adj->next;
    }
    printf("NULL\n");
    v = v->next;
  }
}

void graph_free(Graph *g) {
  Vertex *v = g->vertices;
  while (v) {
    AdjNode *adj = v->adj;
    while (adj) {
      AdjNode *next = adj->next;
      free(adj);
      adj = next;
    }
    Vertex *next_v = v->next;
    free(v);
    v = next_v;
  }
  free(g);
}
