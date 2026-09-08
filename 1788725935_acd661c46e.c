#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

void* malloc_and_fill(int size, int value) {
    void* ptr = malloc(size * sizeof(int));
    if (ptr == NULL) {
        exit(1);
    }
    int* int_ptr = (int*)ptr;
    for (int i = 0; i < size; i++) {
        int_ptr[i] = value;
    }
    return ptr;
}

void* apply_strategy(void* data, int size, int (*strategy)(int)) {
    int* int_data = (int*)data;
    for (int i = 0; i < size; i++) {
        int_data[i] = strategy(int_data[i]);
    }
    return data;
}

int square(int x) {
    return x * x;
}

int main() {
    srand(time(NULL));
    int size = rand() % SIZE + 1;
    int value = rand() % 100;
    void* data = malloc_and_fill(size, value);
    apply_strategy(data, size, square);
    for (int i = 0; i < size; i++) {
        printf("%d ", ((int*)data)[i]);
    }
    printf("\n");
    free(data);
    return 0;
}