#ifndef MAP_H
#define MAP_H

#include <stddef.h>

// Hash table entry
typedef struct MapEntry {
  void *key;
  void *value;
  struct MapEntry *next;
} MapEntry;

// Hash map structure
typedef struct {
  MapEntry **buckets;
  size_t capacity;
  size_t size;
  size_t (*hash_func)(void *key);
  int (*key_cmp)(void *a, void *b);
} Map;

// Function prototypes
Map *map_create(size_t capacity, size_t (*hash_func)(void *),
                int (*key_cmp)(void *, void *));
void map_put(Map *map, void *key, void *value);
void *map_get(Map *map, void *key);
int map_contains(Map *map, void *key);
void map_remove(Map *map, void *key);
void map_free(Map *map);

#endif
