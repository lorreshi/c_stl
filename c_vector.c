//
// Created by 石立宇 on 25-9-3.
//
#include "c_vector.h"
#include <string.h>

// Initialize vector with initial capacity and element size
int lvx_vector_init(lvx_vector_t* vec, uint32_t initial_capacity, uint32_t element_size) {
    if (!vec || initial_capacity == 0 || element_size == 0) return -1;

    vec->data = malloc(initial_capacity * element_size);
    if (!vec->data) return -1;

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

// Helper function to resize vector capacity
static int lvx_vector_resize(lvx_vector_t* vec, uint32_t new_capacity) {
    if (!vec || new_capacity <= vec->size) return -1;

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
        if (lvx_vector_resize(vec, vec->capacity * 2)) return -1;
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

