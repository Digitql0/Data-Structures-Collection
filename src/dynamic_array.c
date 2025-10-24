#include "dynamic_array.h"

#include <stdlib.h>
#include <string.h>

#include "shared.h"

static const size_t DEFAULT_CAPACITY = 4;

dynamic_array *make_dynamic_array(size_t capacity) {
    if (capacity == 0) capacity = DEFAULT_CAPACITY;

    dynamic_array *arr = malloc(sizeof(dynamic_array));
    if (!arr) {
        fprintf(stderr, "DYNAMIC ARRAY COULD NOT BE ALLOCATED IN MEMORY!\n");
        return NULL;
    }

    arr->data = malloc(sizeof(DynamicData) * capacity);
    if (!arr->data) {
        fprintf(stderr, "DYNAMIC ARRAY COULD NOT ALLOCATE DATA IN MEMORY\n");
        free(arr);
        return NULL;
    }

    arr->capacity = capacity;
    arr->size = 0;

    return arr;
}

void destroy_dynamic_array(dynamic_array *arr) {
    if (!arr) return;
    clear_dynamic_array(arr);
    if (arr->data) free(arr->data);
    free(arr);
}

size_t get_size(const dynamic_array *arr) { return arr->size; }

size_t get_capacity(const dynamic_array *arr) { return arr->capacity; }

void resize_dynamic_array(dynamic_array *arr, size_t size) {
    while (size < arr->size) {
        pop_back_dynamic_array(arr);
    }

    if (size > arr->capacity) {
        DynamicData *new_data = malloc(size * sizeof(DynamicData));
        if (!new_data) {
            fprintf(stderr, "DYNAMIC ARRAY COULD NOT BE RESIZED\n");
            return;
        }

        memcpy(new_data, arr->data, arr->size * sizeof(DynamicData));

        free(arr->data);
        arr->data = new_data;
        arr->capacity = size;
    }
}

DynamicData *get_index(const dynamic_array *arr, size_t index) {
    if (index < 0 || index >= arr->size) return NULL;
    return &arr->data[index];
}

void set_index(dynamic_array *arr, size_t index, DynamicData value) {
    if (index < 0 || index >= arr->size) return;
    free(arr->data[index].data);
    arr->data[index].data = copy_data(value);
    arr->data[index].data_size = value.data_size;
}

void push_back_dynamic_array(dynamic_array *arr, DynamicData value) {
    while (arr->size + 1 > arr->capacity) {
        DynamicData *new_data = malloc(arr->capacity * 2 * sizeof(DynamicData));
        if (!new_data) {
            fprintf(stderr, "DYNAMIC ARRAY DATA COULD NOT EXPAND!\n");
            return;
        }
        memcpy(new_data, arr->data, arr->size * sizeof(DynamicData));
        arr->capacity *= 2;
        free(arr->data);
        arr->data = new_data;
    }
    arr->data[arr->size].data = copy_data(value);
    arr->data[arr->size].data_size = value.data_size;
    arr->size++;
}

void insert_dynamic_array(dynamic_array *arr, size_t index, DynamicData value) {
    if (index < 0 || index >= arr->size) return;

    if (arr->size + 1 > arr->capacity) resize_dynamic_array(arr, arr->size + 1);

    for (ssize_t i = arr->size - 1; i >= (ssize_t)index; i--) {
        arr->data[i + 1] = arr->data[i];
    }

    arr->size++;

    arr->data[index].data = copy_data(value);
    arr->data[index].data_size = value.data_size;
}

void pop_back_dynamic_array(dynamic_array *arr) {
    if (arr->size > 0) {
        free(arr->data[arr->size - 1].data);
        arr->size -= 1;
    }
}

void remove_dynamic_array(dynamic_array *arr, size_t index) {
    if (index < 0 || index >= arr->size) return;
    if (arr->size <= 0) return;

    for (size_t i = index; i < arr->size - 1; i++) {
        arr->data[i] = arr->data[i + 1];
    }

    arr->size--;
}

void clear_dynamic_array(dynamic_array *arr) {
    for (size_t i = 0; i < arr->size; i++) {
        free(arr->data[i].data);
    }
    arr->size = 0;
}

int dynamic_array_is_empty(const dynamic_array *arr) { return arr->size <= 0; }

ssize_t dynamic_array_find(const dynamic_array *arr, DynamicData value) {
    for (size_t i = 0; i < arr->size; i++) {
        if (is_equal_keys(arr->data[i], value)) {
            return i;
        }
    }

    return -1;
}

int dynamic_array_contains(const dynamic_array *arr, DynamicData value) {
    return dynamic_array_find(arr, value) != -1;
}

dynamic_array *copy_dynamic_array(const dynamic_array *arr) {
    dynamic_array *new_arr = make_dynamic_array(arr->capacity);
    if (!new_arr) {
        fprintf(stderr, "CLONE ARRAY COULD NOT BE ALLOCATED\n");
        return NULL;
    }

    new_arr->capacity = arr->capacity;
    new_arr->size = arr->size;

    for (size_t i = 0; i < arr->size; i++) {
        new_arr->data[i].data_size = arr->data[i].data_size;
        new_arr->data[i].data = copy_data(arr->data[i]);
        if (!new_arr->data[i].data) {
            // Cleanup on failure
            for (size_t j = 0; j < i; j++) {
                free(new_arr->data[j].data);
            }
            free(new_arr->data);
            free(new_arr);
            return NULL;
        }
    }

    return new_arr;
}
