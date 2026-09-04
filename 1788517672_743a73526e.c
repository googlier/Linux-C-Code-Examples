#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int size;
    int *data;
} Array;

Array createArray(int size) {
    Array arr;
    arr.size = size;
    arr.data = (int *)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        arr.data[i] = rand() % 100;
    }
    return arr;
}

void shuffleArray(Array *arr) {
    for (int i = arr->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr->data[i];
        arr->data[i] = arr->data[j];
        arr->data[j] = temp;
    }
}

void printArray(Array arr) {
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Array arr = createArray(10);
    printf("Original Array:\n");
    printArray(arr);
    shuffleArray(&arr);
    printf("Shuffled Array:\n");
    printArray(arr);
    free(arr.data);
    return 0;
}