#ifndef SHARED_H
#define SHARED_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  void* data;
  size_t data_size;
} DynamicData;

/**
 * @brief
 */
void* copy_data(DynamicData data);

/**
 * @brief
 */
size_t create_hash(void* key, size_t key_size);

/**
 * @brief
 */
int is_equal_keys(DynamicData a, DynamicData b);

#endif
