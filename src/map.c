#include "map.h"
#include <stdio.h>
#include <stdlib.h>

Map *map_create(size_t capacity, size_t (*hash_func)(void *),
                int (*key_cmp)(void *, void *)) {
  Map *map = malloc(sizeof(Map));
  if (!map)
    return NULL;

  map->buckets = calloc(capacity, sizeof(MapEntry *));
  if (!map->buckets) {
    free(map);
    return NULL;
  }

  map->capacity = capacity;
  map->size = 0;
  map->hash_func = hash_func;
  map->key_cmp = key_cmp;

  return map;
}

void map_put(Map *map, void *key, void *value) {
  size_t idx = map->hash_func(key) % map->capacity;
  MapEntry *entry = map->buckets[idx];

  // Check if key exists
  while (entry) {
    if (map->key_cmp(entry->key, key) == 0) {
      entry->value = value;
      return;
    }
    entry = entry->next;
  }

  // Insert new entry at head
  MapEntry *new_entry = malloc(sizeof(MapEntry));
  if (!new_entry)
    return;
  new_entry->key = key;
  new_entry->value = value;
  new_entry->next = map->buckets[idx];
  map->buckets[idx] = new_entry;
  map->size++;
}

void *map_get(Map *map, void *key) {
  size_t idx = map->hash_func(key) % map->capacity;
  MapEntry *entry = map->buckets[idx];
  while (entry) {
    if (map->key_cmp(entry->key, key) == 0)
      return entry->value;
    entry = entry->next;
  }
  return NULL;
}

int map_contains(Map *map, void *key) { return map_get(map, key) != NULL; }

void map_remove(Map *map, void *key) {
  size_t idx = map->hash_func(key) % map->capacity;
  MapEntry *entry = map->buckets[idx];
  MapEntry *prev = NULL;

  while (entry) {
    if (map->key_cmp(entry->key, key) == 0) {
      if (prev)
        prev->next = entry->next;
      else
        map->buckets[idx] = entry->next;
      free(entry);
      map->size--;
      return;
    }
    prev = entry;
    entry = entry->next;
  }
}

void map_free(Map *map) {
  if (!map)
    return;
  for (size_t i = 0; i < map->capacity; i++) {
    MapEntry *entry = map->buckets[i];
    while (entry) {
      MapEntry *next = entry->next;
      free(entry);
      entry = next;
    }
  }
  free(map->buckets);
  free(map);
}
