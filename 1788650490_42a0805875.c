#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *array;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray(int size) {
    DynamicArray *da = (DynamicArray*)malloc(sizeof(DynamicArray));
    da->array = (int*)malloc(size * sizeof(int));
    da->size = size;
    return da;
}

void fillArray(DynamicArray *da) {
    srand(time(NULL));
    for (int i = 0; i < da->size; i++) {
        da->array[i] = rand() % 100;
    }
}

void printArray(DynamicArray *da) {
    for (int i = 0; i < da->size; i++) {
        printf("%d ", da->array[i]);
    }
    printf("\n");
}

void bubbleSort(DynamicArray *da) {
    for (int i = 0; i < da->size - 1; i++) {
        for (int j = 0; j < da->size - 1 - i; j++) {
            if (da->array[j] > da->array[j + 1]) {
                int temp = da->array[j];
                da->array[j] = da->array[j + 1];
                da->array[j + 1] = temp;
            }
        }
    }
}

int main() {
    DynamicArray *da = createDynamicArray(ARRAY_SIZE);
    fillArray(da);
    printf("Original Array: ");
    printArray(da);
    bubbleSort(da);
    printf("Sorted Array: ");
    printArray(da);
    free(da->array);
    free(da);
    return 0;
}