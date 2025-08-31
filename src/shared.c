#include "shared.h"

#include <string.h>

void* copy_data(DynamicData data) {
  if (!data.data || data.data_size == 0) return NULL;

  void* dest = malloc(data.data_size);
  if (!dest) return NULL;

  memcpy(dest, data.data, data.data_size);
  return dest;
}

// Hash Prodcedure FNV-1a
size_t create_hash(void* key, size_t key_size) {
  uint8_t* data = (uint8_t*)key;
  size_t hash = 14695981039346656037UL;
  for (size_t i = 0; i < key_size; i++) {
    hash ^= data[i];
    hash *= 1099511628211UL;
  }
  return hash;
}

int is_equal_keys(DynamicData a, DynamicData b) {
  if (a.data_size != b.data_size) return 0;
  return memcmp(a.data, b.data, a.data_size) == 0;
}
