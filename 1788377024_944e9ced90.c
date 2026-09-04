#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

void* mem_pool[MAX_SIZE];
int pool_index = 0;

void* my_malloc(size_t size) {
    if (pool_index < MAX_SIZE) {
        mem_pool[pool_index++] = malloc(size);
        return mem_pool[pool_index-1];
    }
    return NULL;
}

void my_free(void* ptr) {
    for (int i = 0; i < pool_index; i++) {
        if (mem_pool[i] == ptr) {
            free(ptr);
            mem_pool[i] = NULL;
            return;
        }
    }
}

int main() {
    srand(time(NULL));
    int count = rand() % 10 + 1;
    int* arr = (int*)my_malloc(count * sizeof(int));

    for (int i = 0; i < count; i++) {
        arr[i] = rand() % 100;
    }

    printf("Array elements: ");
    for (int i = 0; i < count; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    my_free(arr);
    return 0;
}