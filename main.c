#include <stdio.h>
#include <string.h>
#include "c_vector.h"

// Test structure
typedef struct {
    int id;
    char name[20];
    float value;
} TestStruct;

// Helper function to print test results
static void print_test_result(const char* test_name, int result) {
    printf("Test %-30s: %s\n", test_name, result == 0 ? "PASS" : "FAIL");
}

// Test initialization functionality
static int test_initialization() {
    lvx_vector_t vec;
    int result = lvx_vector_init(&vec, 4, sizeof(int));
    if (result == 0) {
        if (lvx_vector_size(&vec) != 0 || lvx_vector_capacity(&vec) != 4) {
            result = -1;
        }
    }
    lvx_vector_destroy(&vec);
    return result;
}

// Test integer operations
static int test_integer_operations() {
    lvx_vector_t vec;
    if (lvx_vector_init(&vec, 2, sizeof(int)) != 0) {
        return -1;
    }

    int values[] = {10, 20, 30, 40, 50};
    for (size_t i = 0; i < 5; i++) {
        if (lvx_vector_push_back(&vec, &values[i]) != 0) {
            lvx_vector_destroy(&vec);
            return -1;
        }
    }

    // Check size and capacity after additions
    if (lvx_vector_size(&vec) != 5 || lvx_vector_capacity(&vec) != 8) {
        lvx_vector_destroy(&vec);
        return -1;
    }

    // Verify element values
    for (size_t i = 0; i < 5; i++) {
        int* val = (int*)lvx_vector_get(&vec, i);
        if (!val || *val != values[i]) {
            lvx_vector_destroy(&vec);
            return -1;
        }
    }

    lvx_vector_destroy(&vec);
    return 0;
}

// Test structure operations
static int test_struct_operations() {
    lvx_vector_t vec;
    if (lvx_vector_init(&vec, 3, sizeof(TestStruct)) != 0) {
        return -1;
    }

    TestStruct s1 = {1, "First", 1.1f};
    TestStruct s2 = {2, "Second", 2.2f};
    TestStruct s3 = {3, "Third", 3.3f};

    if (lvx_vector_push_back(&vec, &s1) != 0 ||
        lvx_vector_push_back(&vec, &s2) != 0 ||
        lvx_vector_push_back(&vec, &s3) != 0) {
        lvx_vector_destroy(&vec);
        return -1;
    }

    // Modify an element
    TestStruct s_modified = {4, "Modified", 4.4f};
    if (lvx_vector_set(&vec, 1, &s_modified) != 0) {
        lvx_vector_destroy(&vec);
        return -1;
    }

    // Verify modification
    TestStruct* elem = (TestStruct*)lvx_vector_get(&vec, 1);
    if (!elem || elem->id != 4 || strcmp(elem->name, "Modified") != 0) {
        lvx_vector_destroy(&vec);
        return -1;
    }

    lvx_vector_destroy(&vec);
    return 0;
}

// Test clear functionality
static int test_clear_operation() {
    lvx_vector_t vec;
    if (lvx_vector_init(&vec, 2, sizeof(float)) != 0) {
        return -1;
    }

    float f1 = 3.14f;
    if (lvx_vector_push_back(&vec, &f1) != 0) {
        lvx_vector_destroy(&vec);
        return -1;
    }

    lvx_vector_clear(&vec);
    if (lvx_vector_size(&vec) != 0 || lvx_vector_capacity(&vec) != 2) {
        lvx_vector_destroy(&vec);
        return -1;
    }

    lvx_vector_destroy(&vec);
    return 0;
}

// Test error handling
static int test_error_handling() {
    lvx_vector_t vec;
    int result = 0;

    // Test invalid initialization
    if (lvx_vector_init(NULL, 4, sizeof(int)) != -1) {
        result = -1;
    }

    // Test initialization with zero capacity
    if (lvx_vector_init(&vec, 0, sizeof(int)) != -1) {
        result = -1;
    }

    // Test push with NULL element
    if (lvx_vector_init(&vec, 4, sizeof(int)) == 0) {
        if (lvx_vector_push_back(&vec, NULL) != -1) {
            result = -1;
        }
        lvx_vector_destroy(&vec);
    }

    return result;
}

int main() {
    printf("Running Vector Tests (0=success, -1=failure)...\n\n");

    print_test_result("Initialization", test_initialization());
    print_test_result("Integer Operations", test_integer_operations());
    print_test_result("Structure Operations", test_struct_operations());
    print_test_result("Clear Operation", test_clear_operation());
    print_test_result("Error Handling", test_error_handling());

    return 0;
}
