#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* custom_malloc(size_t size) {
    void* ptr = malloc(size);
    if (ptr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    return ptr;
}

void shuffle(int* array, size_t n) {
    srand(time(NULL));
    for (size_t i = n - 1; i > 0; --i) {
        size_t j = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

int main() {
    int* array = custom_malloc(SIZE * sizeof(int));
    for (size_t i = 0; i < SIZE; ++i) {
        array[i] = i + 1;
    }
    shuffle(array, SIZE);
    for (size_t i = 0; i < SIZE; ++i) {
        printf("%d ", array[i]);
    }
    printf("\n");
    free(array);
    return 0;
}