#include <stdio.h>
#include <string.h>
#include "src/c_vector.h"

// Test structure
typedef struct {
    int id;
    char name[20];
    float value;
} TestStruct;

void print_teststruct_vector(lvx_vector_t* vec) {
    if (!vec || vec->size == 0 || vec->element_size != sizeof(TestStruct)) {
        printf("无效的向量或元素类型不匹配\n");
        return;
    }

    printf("向量包含 %u 个元素:\n", vec->size);
    for (uint32_t i = 0; i < vec->size; i++) {
        TestStruct* ts = (TestStruct*)lvx_vector_get(vec, i);
        if (ts) {
            printf("元素 %u: id=%d, name='%s', value=%.2f\n",
                   i, ts->id, ts->name, ts->value);
        }
    }
}

// 增加测试元素
void add_element(lvx_vector_t* vec, uint32_t sum) {
    if (lvx_vector_init(vec, 0, sizeof(TestStruct)) != 0) {
        printf("向量初始化失败\n");
        return;
    }
    for (int i = 0; i < sum; i++) {
        TestStruct t = {
            .id = i,
            .value = (float)i+10
            };
        snprintf(t.name, sizeof(t.name), "Item %d", i);
        if (lvx_vector_push_back(vec, &t) !=0 ) {
            printf("添加元素 %d 失败\n", i);
        }
    }
}

// 拷贝构造
void test01() {
    lvx_vector_t* vec = (lvx_vector_t*)malloc(sizeof(lvx_vector_t));
    if (lvx_vector_init(vec, 0, sizeof(TestStruct)) != 0) {
        printf("向量初始化失败\n");
        return;
    }
    for (int i = 0; i < 3; i++) {
        TestStruct t = {
        .id = i,
        .value = (float)i+10
        };
        snprintf(t.name, sizeof(t.name), "Item %d", i);
        if (lvx_vector_push_back(vec, &t) !=0 ) {
            printf("添加元素 %d 失败\n", i);
        }
    }
    print_teststruct_vector(vec);

    // 测试一下拷贝构造函数
    lvx_vector_t* copy_vec = lvx_vector_create_copy(vec);
    print_teststruct_vector(copy_vec);

    TestStruct t = {
        .id = 123,
        .value = 3.14
        };
    snprintf(t.name, sizeof(t.name), "sly");

    // 更改拷贝函数值
    if (lvx_vector_set(copy_vec, 2, &t) != 0) {
        printf("设置vec失败\n");
    }
    // 拷贝函数更改 拷贝之前的不更改。
    print_teststruct_vector(copy_vec);
    print_teststruct_vector(vec);

    lvx_vector_destroy(copy_vec);
    lvx_vector_destroy(vec);
}

// 移动构造
void test02() {
    lvx_vector_t* vec = (lvx_vector_t*)malloc(sizeof(lvx_vector_t));
    if (lvx_vector_init(vec, 0, sizeof(TestStruct)) != 0) {
        printf("向量初始化失败\n");
        return;
    }
    for (int i = 0; i < 3; i++) {
        TestStruct t = {
            .id = i,
            .value = (float)i+10
            };
        snprintf(t.name, sizeof(t.name), "Item %d", i);
        if (lvx_vector_push_back(vec, &t) !=0 ) {
            printf("添加元素 %d 失败\n", i);
        }
    }
    print_teststruct_vector(vec);
    lvx_vector_t* move_vec = lvx_vector_create_move(vec);
    print_teststruct_vector(move_vec);
    print_teststruct_vector(vec);
}

// 获取函数
void test03() {
    lvx_vector_t* vec = (lvx_vector_t*)malloc(sizeof(lvx_vector_t));
    add_element(vec, 5);
    TestStruct* t = (TestStruct*)lvx_vector_get(vec, 1);
    printf("id = %d, value = %f, name = %s\n",t->id,t->value,t->name);
    lvx_vector_destroy(vec);
}

//移除函数
void test04() {
    lvx_vector_t* vec = (lvx_vector_t*)malloc(sizeof(lvx_vector_t));
    add_element(vec, 3);
    print_teststruct_vector(vec);
    lvx_vector_remove_at(vec, vec->size - 1);
    print_teststruct_vector(vec);
    lvx_vector_destroy(vec);
}

//插入
void test05() {
    lvx_vector_t* vec = (lvx_vector_t*)malloc(sizeof(lvx_vector_t));
    add_element(vec,4);
    print_teststruct_vector(vec);
    TestStruct new_item1 = {10, "Inserted 1"};
    lvx_vector_insert(vec, 0, &new_item1);
    print_teststruct_vector(vec);
    TestStruct new_item2 = {20, "Inserted 2"};
    lvx_vector_insert(vec, 3, &new_item2);
    print_teststruct_vector(vec);
    TestStruct new_item3 = {30, "Inserted 3"};
    lvx_vector_insert(vec, vec->size, &new_item3);
    print_teststruct_vector(vec);
}


int main() {
    test05();
    return 0;
}
