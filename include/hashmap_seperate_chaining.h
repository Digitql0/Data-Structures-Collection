#ifndef HASHMAP_SEPARATE_CHAINING_H
#define HASHMAP_SEPARATE_CHAINING_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
  void* data;
  size_t data_size;
} DynamicData;

typedef struct KeyValuePair {
  DynamicData key;
  DynamicData value;
  struct KeyValuePair* next;
} KeyValuePair;

typedef struct Map {
  KeyValuePair** buckets;                       // array of linked list heads
  size_t capacity;                              // number of buckets
  size_t size;                                  // number of key-value pairs
  size_t (*hash)(void* key, size_t key_size);   // hash function
  int (*equals)(DynamicData a, DynamicData b);  // equality function
} Map;

// -----------------
// Utility Functions
// -----------------

/**
 * @brief
 */
size_t createHash(void* key, size_t key_size);

/**
 * @brief
 */
int isEqualKeys(DynamicData a, DynamicData b);

/**
 * @brief
 */
void* copy_data(DynamicData data);

// --------------
// User Functions
// --------------

/**
 * @brief
 *
 * If you want the default hashing and equality function then pass NULL for each
 *
 */
Map* map_create(size_t capacity, size_t (*hash)(void*, size_t),
                int (*equals)(DynamicData, DynamicData));

/**
 * @brief adds or overwrites the value belonging to the key.
 *
 * @param map Object the Data should be added to.
 * @param key Given Key, the value should be saved under.
 * @param value Given value, the key should belong to.
 * @return Return Code, 1 for added, 0 for overwritten, -1 for error.
 */
int map_put(Map* map, DynamicData key, DynamicData value);

/**
 * @brief get the value of the given key.
 */
DynamicData* map_get(Map* map, DynamicData key);

/**
 * @brief remove the value of the given key and free the memory it takes up.
 */
int map_remove(Map* map, DynamicData key);

/**
 * @brief destroy all values/keys of the map and free all memory it takes up.
 */
void map_destroy(Map* map);

/**
 * DEBUGGING
 */

void print_map(Map* map, int print_data);

#ifdef __cplusplus
}
#endif

#endif
