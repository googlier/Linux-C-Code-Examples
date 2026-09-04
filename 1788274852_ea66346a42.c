#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *array;
    int size;
} Array;

void shuffleArray(Array *arr) {
    srand(time(0));
    for (int i = arr->size - 1; i > 0; --i) {
        int j = rand() % (i + 1);
        int temp = arr->array[i];
        arr->array[i] = arr->array[j];
        arr->array[j] = temp;
    }
}

void printArray(Array arr) {
    for (int i = 0; i < arr.size; ++i) {
        printf("%d ", arr.array[i]);
    }
    printf("\n");
}

int main() {
    Array arr = { .array = malloc(10 * sizeof(int)), .size = 10 };
    for (int i = 0; i < arr.size; ++i) {
        arr.array[i] = i + 1;
    }
    shuffleArray(&arr);
    printArray(arr);
    free(arr.array);
    return 0;
}