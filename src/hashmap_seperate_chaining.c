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
  return memcmp(a.data, b.data, a.data_size);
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
  // Copy Data so the data is really stored in the Heap and not in the stack
  // which will most likely be destroyed soon
  key.data = copy_data(key);
  value.data = copy_data(value);

  // Create Hash and let it wrap around the capacity to get to a certain index
  size_t hash = createHash(key.data, key.data_size);
  size_t index = hash % map->capacity;

  // If the Head of the Linked List points to an empty linked list we create the
  // first Element
  if (!map->buckets[index]) {
    map->buckets[index] = malloc(sizeof(KeyValuePair));
    if (!map->buckets[index]) {
      fprintf(stderr, "ERROR: BUCKET FOR KEY COULD NOT BE ALLOCATED!\n");
      return -1;
    }
    map->buckets[index]->key.data = NULL;
    map->buckets[index]->key.data_size = 0;
    map->buckets[index]->value.data = NULL;
    map->buckets[index]->value.data_size = 0;
    map->buckets[index]->next = NULL;
  }

  // Follow the Linked List until we are at the very last Element or we have hit
  // the element with the same Key
  KeyValuePair* pair = map->buckets[index];
  while (!map->equals(key, pair->key) && pair->next) pair = pair->next;

  int new_key = !map->equals(key, pair->key);

  // If the current pair still doesnt have the key we are looking for
  if (new_key) {
    // we allocate for the next pair of the hashmap
    pair->next = malloc(sizeof(KeyValuePair));
    if (!pair->next) {
      fprintf(stderr,
              "ERROR: NEXT LINKED LIST ELEMENT COULD NOT BE ALLOCATED!\n");
      return -1;
    }
    // go into the pair
    pair = pair->next;
  } else {
    if (pair->key.data) free(pair->key.data);
    if (pair->value.data) free(pair->value.data);
  }

  // and we initialize the variables of the current pair
  pair->key = key;
  pair->value = value;
  pair->next = NULL;

  return new_key ? 1 : 0;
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

void map_destroy(Map* map) {}
