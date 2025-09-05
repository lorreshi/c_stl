//
// Created by 石立宇 on 25-9-3.
//

#ifndef lvx_vector_H
#define lvx_vector_H
#include <stdbool.h>
#include <stdint.h>

#include <stdint.h>
#include <stdlib.h>

// Dynamic array structure that can hold elements of any type
typedef struct {
    void* data;           // Pointer to stored elements
    uint32_t size;        // Current number of elements
    uint32_t capacity;    // Maximum capacity before reallocation
    uint32_t element_size;// Size of single element in bytes
} lvx_vector_t;

// Initialize vector with specified initial capacity and element size
// Returns 0 on success
int lvx_vector_init(lvx_vector_t* vec, uint32_t initial_capacity, uint32_t element_size);

// Free all memory used by vector
void lvx_vector_destroy(lvx_vector_t* vec);

// Add element to end of vector (automatically resizes if needed)
// Returns 0 on success
int lvx_vector_push_back(lvx_vector_t* vec, const void* element);

// Get pointer to element at specified index (NULL if invalid)
void* lvx_vector_get(const lvx_vector_t* vec, uint32_t index);

// Replace element at specified index with new value
// Returns 0 on success
int lvx_vector_set(lvx_vector_t* vec, uint32_t index, const void* element);

// Remove all elements (does not free underlying memory)
void lvx_vector_clear(lvx_vector_t* vec);

// Get current number of elements
uint32_t lvx_vector_size(const lvx_vector_t* vec);

// Get current capacity
uint32_t lvx_vector_capacity(const lvx_vector_t* vec);

#endif //lvx_vector_H
