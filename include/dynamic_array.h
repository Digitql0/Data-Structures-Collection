#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <stddef.h>
#include <stdio.h>

#include "shared.h"

typedef struct {
  DynamicData *data;
  size_t size;
  size_t capacity;
} dynamic_array;

dynamic_array *make_dynamic_array(size_t capacity);
void destroy_dynamic_array(dynamic_array *arr);
size_t get_size(const dynamic_array *arr);
size_t get_capacity(const dynamic_array *arr);
void resize_dynamic_array(dynamic_array *arr, size_t capacity);
DynamicData *get_index(const dynamic_array *arr, size_t index);
void set_index(dynamic_array *arr, size_t index, DynamicData value);
void push_back_dynamic_array(dynamic_array *arr, DynamicData value);
void insert_dynamic_array(dynamic_array *arr, size_t index, DynamicData value);
void pop_back_dynamic_array(dynamic_array *arr);
void remove_dynamic_array(dynamic_array *arr, size_t index);
void clear_dynamic_array(dynamic_array *arr);
int dynamic_array_is_empty(const dynamic_array *arr);
ssize_t dynamic_array_find(const dynamic_array *arr, DynamicData value);
int dynamic_array_contains(const dynamic_array *arr, DynamicData value);
dynamic_array *copy_dynamic_array(const dynamic_array *arr);

#endif
