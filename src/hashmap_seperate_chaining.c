#include "hashmap_seperate_chaining.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const size_t DEFAULT_CAPACITY = 16;

// Hash Prodcedure FNV-1a
size_t createHash(void* key, size_t key_size) {
  uint8_t* data = (uint8_t*)key;
  size_t hash = 14695981039346656037UL;
  for (size_t i = 0; i < key_size; i++) {
    hash ^= data[i];
    hash *= 1099511628211UL;
  }
  return hash;
}

int isEqualKeys(DynamicData a, DynamicData b) {
  if (a.data_size != b.data_size) return 0;
  return memcmp(a.data, b.data, a.data_size) == 0;
}

void* copy_data(DynamicData data) {
  if (!data.data || data.data_size == 0) return NULL;

  void* dest = malloc(data.data_size);
  if (!dest) return NULL;

  memcpy(dest, data.data, data.data_size);
  return dest;
}

Map* map_create(size_t capacity, size_t (*hash)(void*, size_t),
                int (*equals)(DynamicData, DynamicData)) {
  if (capacity == 0) capacity = DEFAULT_CAPACITY;
  if (hash == NULL) hash = createHash;
  if (equals == NULL) equals = isEqualKeys;

  // Allocate a Pointer to memory which holds the Map data
  Map* map_ptr = malloc(sizeof(Map));
  if (!map_ptr) {
    fprintf(stderr, "ERROR: MAP COULD NOT BE ALLOCATED!\n");
    return NULL;
  }

  // Set the Number of Buckets
  map_ptr->capacity = capacity;

  // map_ptr->size = 0
  map_ptr->hash = hash;
  map_ptr->equals = equals;

  // Create array of heads for each linked list
  map_ptr->buckets = calloc(map_ptr->capacity, sizeof(KeyValuePair*));
  if (!map_ptr->buckets) {
    fprintf(stderr, "ERROR: MAP BUCKETS COULD NOT BE ALLOCATED!\n");
    free(map_ptr);
    return NULL;
  }

  return map_ptr;
}

int map_put(Map* map, DynamicData key, DynamicData value) {
  key.data = copy_data(key);
  value.data = copy_data(value);

  size_t hash = createHash(key.data, key.data_size);
  size_t index = hash % map->capacity;

  if (!map->buckets[index]) {
    KeyValuePair* new_pair;
    new_pair = malloc(sizeof(KeyValuePair));
    if (!new_pair) {
      fprintf(stderr, "ERROR: NEXT IN LIST COULD NOT BE ALLOCATED\n");
      return -1;
    }
    new_pair->next = NULL;
    new_pair->key.data = NULL;
    new_pair->key.data_size = 0;
    new_pair->value.data = NULL;
    new_pair->value.data_size = 0;
    map->buckets[index] = new_pair;
  }

  KeyValuePair* pair = map->buckets[index];

  while (pair) {
    int key_unset = pair->key.data == NULL || pair->key.data_size == 0;
    int value_unset = pair->value.data == NULL || pair->value.data_size == 0;
    int pair_unset = key_unset && value_unset;

    int matching_key = map->equals(key, pair->key);

    if (matching_key) {
      if (pair->key.data) free(pair->key.data);
      if (pair->value.data) free(pair->value.data);
      pair->key = key;
      pair->value = value;
      return 0;
    } else if (pair_unset) {
      pair->key = key;
      pair->value = value;
      pair->next = NULL;
      return 1;
    }

    if (!pair->next) {
      KeyValuePair* new_pair;
      new_pair = malloc(sizeof(KeyValuePair));
      if (!new_pair) {
        fprintf(stderr, "ERROR: NEXT IN LIST COULD NOT BE ALLOCATED\n");
        return -1;
      }
      new_pair->next = NULL;
      new_pair->key.data = NULL;
      new_pair->key.data_size = 0;
      new_pair->value.data = NULL;
      new_pair->value.data_size = 0;
      pair->next = new_pair;
    }

    pair = pair->next;
  }

  return -1;
}

DynamicData* map_get(Map* map, DynamicData key) {
  size_t hash = createHash(key.data, key.data_size);
  size_t index = hash % map->capacity;

  KeyValuePair* pair = map->buckets[index];
  while (pair) {
    if (map->equals(key, pair->key)) {
      return &pair->value;
    }
    pair = pair->next;
  }

  return NULL;
}

int map_remove(Map* map, DynamicData key) {
  size_t hash = createHash(key.data, key.data_size);
  size_t index = hash % map->capacity;

  KeyValuePair* pair = map->buckets[index];
  if (!pair) return 0;
  // case 1: first element is key -> overwrite first element with the next one.
  if (map->equals(key, pair->key)) {
    map->buckets[index] = pair->next;
    free(pair->key.data);
    free(pair->value.data);
    free(pair);
    return 1;
  }

  KeyValuePair* prev = pair;
  // if (pair) pair->next else NULL
  pair = pair ? pair->next : NULL;
  // case 2 & 3: middle or last element is key -> overwrite previous with next.
  while (pair) {
    if (map->equals(key, pair->key)) {
      prev->next = pair->next;
      free(pair->key.data);
      free(pair->value.data);
      free(pair);
      return 1;
    }
    prev = pair;
    pair = pair->next;
  }

  return 0;
}

void map_destroy(Map* map) {
  if (!map) return;

  for (size_t i = 0; i < map->capacity; i++) {
    KeyValuePair* pair = map->buckets[i];
    while (pair) {
      if (pair->key.data) free(pair->key.data);
      if (pair->value.data) free(pair->value.data);

      KeyValuePair* prev = pair;
      pair = pair->next;

      free(prev);
    }
  }
  if (map->buckets) free(map->buckets);
  free(map);
}

void print_map(Map* map, int print_data) {
  for (size_t i = 0; i < map->capacity; i++) {
    printf("BUCKET [%zu]: ", i);

    KeyValuePair* pair = map->buckets[i];

    while (pair) {
      if (print_data == 0)
        printf("{ [%zu] : [%zu] } ", pair->key.data_size,
               pair->value.data_size);
      else {
        printf("{ %s : %s }", pair->key.data ? (char*)pair->key.data : "NULL",
               pair->value.data ? (char*)pair->value.data : "NULL");
      }
      pair = pair->next;
    }

    printf("[NULL]\n");
  }
}
