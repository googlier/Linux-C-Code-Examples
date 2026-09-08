#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void* allocate_memory(size_t size) {
    void* ptr = malloc(size);
    if (ptr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    return ptr;
}

void shuffle_array(int* array, size_t size) {
    for (size_t i = size - 1; i > 0; --i) {
        size_t j = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

int find_max(int* array, size_t size) {
    int max = array[0];
    for (size_t i = 1; i < size; ++i) {
        if (array[i] > max) {
            max = array[i];
        }
    }
    return max;
}

int main() {
    srand(time(NULL));

    int* array = (int*)allocate_memory(ARRAY_SIZE * sizeof(int));

    for (size_t i = 0; i < ARRAY_SIZE; ++i) {
        array[i] = rand() % 1000;
    }

    shuffle_array(array, ARRAY_SIZE);

    int max = find_max(array, ARRAY_SIZE);

    printf("Shuffled array: ");
    for (size_t i = 0; i < ARRAY_SIZE; ++i) {
        printf("%d ", array[i]);
    }
    printf("\n");

    printf("Max value: %d\n", max);

    free(array);

    return 0;
}