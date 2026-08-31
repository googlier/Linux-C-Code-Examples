```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int value;
} Item;

void* create_pool(int size) {
    return malloc(size * sizeof(Item));
}

void destroy_pool(void* pool) {
    free(pool);
}

Item* get_item(void* pool, int index) {
    return (Item*)((char*)pool + index * sizeof(Item));
}

void set_item(void* pool, int index, int value) {
    get_item(pool, index)->value = value;
}

void initialize_pool(void* pool, int size) {
    for (int i = 0; i < size; i++) {
        set_item(pool, i, rand() % 100);
    }
}

void print_pool(void* pool, int size) {
    for (int i = 0; i < size; i++) {
        printf("Item %d: %d\n", i, get_item(pool, i)->value);
    }
}

int main() {
    srand(time(0));

    int pool_size = ARRAY_SIZE;
    void* pool = create_pool(pool_size);

    initialize_pool(pool, pool_size);
    print_pool(pool, pool_size);

    destroy_pool(pool);

    return 0;
}
```