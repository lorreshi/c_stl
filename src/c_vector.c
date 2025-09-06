//
// Created by 石立宇 on 25-9-3.
//
#include "c_vector.h"
#include <string.h>

// Initialize vector with initial capacity and element size
int lvx_vector_init(lvx_vector_t* vec, uint32_t initial_capacity, uint32_t element_size) {
    if (!vec || element_size == 0) return -1;

    if (initial_capacity > 0) {
        vec->data = malloc(initial_capacity * element_size);
        if (!vec->data) return -1;
    }

    vec->size = 0;
    vec->capacity = initial_capacity;
    vec->element_size = element_size;
    return 0;
}

// Destroy vector and free allocated memory
void lvx_vector_destroy(lvx_vector_t* vec) {
    if (!vec) return;
    free(vec->data);
    vec->data = NULL;
    vec->size = 0;
    vec->capacity = 0;
    vec->element_size = 0;
}

// copy constructor
int lvx_vector_copy(lvx_vector_t* dest, const lvx_vector_t* src) {
    if (!src) return -1;
    uint32_t size = src->size > src->capacity ? src->size : src->capacity;
    int res = lvx_vector_init(dest, size, src->element_size);
    if (res != 0) return res;
    if (src->size > 0 && src->data) {
        memcpy(dest->data, src->data, src->size * src->element_size);
        dest->size = src->size;
    }
    return 0;
}

lvx_vector_t* lvx_vector_create_copy(lvx_vector_t* src) {
    if (!src) return NULL;
    lvx_vector_t* dest = (lvx_vector_t*)malloc(sizeof(lvx_vector_t));
    if (!dest) return NULL;
    if (lvx_vector_copy(dest, src) != 0) {
        free(dest);
        return NULL;
    }
    return dest;
}

int lvx_vector_move(lvx_vector_t* dest, lvx_vector_t* src) {
    if (!dest || !src || dest == src) return -1;
    if (dest->data) {
        free(dest->data);
    }
    dest->size = src->size;
    dest->capacity = src->capacity;
    dest->element_size = src->element_size;
    dest->data = src->data;

    src->size = 0;
    src->capacity = 0;
    src->element_size = 0;
    src->data = NULL;
    return 0;
}

lvx_vector_t* lvx_vector_create_move(lvx_vector_t* src) {
    if (!src) return NULL;
    lvx_vector_t* dest = (lvx_vector_t*)malloc(sizeof(lvx_vector_t));
    if (!dest) return NULL;
    dest->size = 0;
    dest->capacity = 0;
    dest->element_size = 0;
    dest->data = NULL;

    if (lvx_vector_move(dest, src) != 0) {
        free(dest);
        return NULL;
    }
    return dest;
}

// Helper function to resize vector capacity
static int lvx_vector_resize(lvx_vector_t* vec, uint32_t new_capacity) {
    if (!vec || new_capacity <= vec->size) return 0;

    void* new_data = realloc(vec->data, new_capacity * vec->element_size);
    if (!new_data) return -1;

    vec->data = new_data;
    vec->capacity = new_capacity;
    return 0;
}

// Add element to end of vector
int lvx_vector_push_back(lvx_vector_t* vec, const void* element) {
    if (!vec || !element) return -1;

    // Resize if capacity is reached (double the capacity)
    if (vec->size >= vec->capacity) {
        uint32_t new_capacity = vec->capacity == 0 ? 4 : vec->capacity * 2;
        if (lvx_vector_resize(vec, new_capacity) != 0) return -1;
    }

    // Copy element to end of vector
    char* dest = (char*)vec->data + (vec->size * vec->element_size);
    memcpy(dest, element, vec->element_size);
    vec->size++;
    return 0;
}

// Get element at specified index
void* lvx_vector_get(const lvx_vector_t* vec, uint32_t index) {
    if (!vec || index >= vec->size) return NULL;
    return (char*)vec->data + (index * vec->element_size);
}

// Set element at specified index
int lvx_vector_set(lvx_vector_t* vec, uint32_t index, const void* element) {
    if (!vec || !element || index >= vec->size) return -1;

    char* dest = (char*)vec->data + (index * vec->element_size);
    memcpy(dest, element, vec->element_size);
    return 0;
}

// Clear all elements (keep capacity)
void lvx_vector_clear(lvx_vector_t* vec) {
    if (vec) vec->size = 0;
}

// Get current size
uint32_t lvx_vector_size(const lvx_vector_t* vec) {
    return vec ? vec->size : 0;
}

// Get current capacity
uint32_t lvx_vector_capacity(const lvx_vector_t* vec) {
    return vec ? vec->capacity : 0;
}

int lvx_vector_remove_at(lvx_vector_t* vec, uint32_t index) {
    if (!vec || index >= vec->size) return -1;
    if (index == vec->size - 1) {
        vec->size--;
        return 0;
    }
    uint32_t element_to_move = vec->size - index - 1;
    uint32_t bytes_to_move = element_to_move * vec->element_size;

    char* src = (char*)vec->data + ((index + 1) * vec->element_size);
    char* dest = (char*)vec->data + (index * vec->element_size);
    memmove(dest, src, bytes_to_move);

    vec->size--;
    return 0;
}

int lvx_vector_insert(lvx_vector_t* vec, uint32_t index, const void* element) {
    if (!vec || !element || index >= vec->size) return -1;

    if (vec->size >= vec->capacity) {
        uint32_t new_capacity = vec->capacity == 0 ? 4 : vec->capacity * 2;
        if (lvx_vector_resize(vec, new_capacity) != 0) return -1;
    }

    if (index < vec->size) {
        uint32_t element_to_move = vec->size - index;
        uint32_t bytes_to_move = element_to_move * vec->element_size;
        char* src = (char*)vec->data + (index * vec->element_size);
        char* dest = src + vec->element_size;
        memmove(dest, src, bytes_to_move);
    }

    char* insert_pos = (char*)vec->data + index * vec->element_size;
    memcpy(insert_pos, element, vec->element_size);
    vec->size++;

    return 0;
}
