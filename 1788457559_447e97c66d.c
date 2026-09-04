#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void* cloneArray(void* array, size_t size) {
    void* newArray = malloc(size);
    if (newArray == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    memcpy(newArray, array, size);
    return newArray;
}

int main() {
    srand(time(NULL));
    int array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    void* clonedArray = cloneArray(array, ARRAY_SIZE * sizeof(int));

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", ((int*)clonedArray)[i]);
    }
    printf("\n");

    free(clonedArray);
    return 0;
}