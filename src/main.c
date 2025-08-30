#include <stdio.h>
#include <string.h>

#include "datastructures.h"

int main() {
  // Create a map with default capacity and default hash/equals
  Map* map = map_create(16, NULL, NULL);  // small capacity to force collisions
  if (!map) {
    fprintf(stderr, "Failed to create map!\n");
    return 1;
  }

  // Keys and values
  DynamicData keys[] = {{.data = "apple", .data_size = strlen("apple") + 1},
                        {.data = "banana", .data_size = strlen("banana") + 1},
                        {.data = "orange", .data_size = strlen("orange") + 1},
                        {.data = "grape", .data_size = strlen("grape") + 1},
                        {.data = "melon", .data_size = strlen("melon") + 1},
                        {.data = "kiwi", .data_size = strlen("kiwi") + 1},
                        {.data = "peach", .data_size = strlen("peach") + 1},
                        {.data = "plum", .data_size = strlen("plum") + 1}};

  DynamicData values[] = {
      {.data = "red", .data_size = strlen("red") + 1},
      {.data = "yellow", .data_size = strlen("yellow") + 1},
      {.data = "orange", .data_size = strlen("orange") + 1},
      {.data = "purple", .data_size = strlen("purple") + 1},
      {.data = "green", .data_size = strlen("green") + 1},
      {.data = "brown", .data_size = strlen("brown") + 1},
      {.data = "pink", .data_size = strlen("pink") + 1},
      {.data = "dark purple", .data_size = strlen("dark purple") + 1}};

  int n = sizeof(keys) / sizeof(keys[0]);

  // Insert all key-value pairs
  for (int i = 0; i < n; i++) {
    int rc = map_put(map, keys[i], values[i]);
    printf("Inserted key '%s' (return %d)\n", (char*)keys[i].data, rc);
    print_map(map, 1);
    printf("\n");
  }

  // Try retrieving all keys
  for (int i = 0; i < n; i++) {
    DynamicData* got = map_get(map, keys[i]);
    if (got)
      printf("Key: %s, Value: %s\n", (char*)keys[i].data, (char*)got->data);
    else
      printf("Key %s NOT FOUND!\n", (char*)keys[i].data);
  }

  // Remove a few keys
  printf("\nRemoving keys 'apple' and 'kiwi'...\n");
  map_remove(map, keys[0]);  // apple
  map_remove(map, keys[5]);  // kiwi
  print_map(map, 1);

  // Check existence after removal
  for (int i = 0; i < n; i++) {
    DynamicData* got = map_get(map, keys[i]);
    printf("Key '%s' exists? %s\n", (char*)keys[i].data, got ? "Yes" : "No");
  }

  // Clean up
  map_destroy(map);

  return 0;
}
