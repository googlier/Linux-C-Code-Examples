#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int* array;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray(int size) {
    DynamicArray* da = (DynamicArray*)malloc(sizeof(DynamicArray));
    da->array = (int*)malloc(size * sizeof(int));
    da->size = size;
    return da;
}

void freeDynamicArray(DynamicArray* da) {
    free(da->array);
    free(da);
}

void fillArrayWithRandomNumbers(DynamicArray* da) {
    srand(time(NULL));
    for (int i = 0; i < da->size; i++) {
        da->array[i] = rand() % 100;
    }
}

void printArray(DynamicArray* da) {
    for (int i = 0; i < da->size; i++) {
        printf("%d ", da->array[i]);
    }
    printf("\n");
}

void bubbleSort(DynamicArray* da) {
    int swapped;
    for (int i = 0; i < da->size - 1; i++) {
        swapped = 0;
        for (int j = 0; j < da->size - i - 1; j++) {
            if (da->array[j] > da->array[j + 1]) {
                int temp = da->array[j];
                da->array[j] = da->array[j + 1];
                da->array[j + 1] = temp;
                swapped = 1;
            }
        }
        if (swapped == 0) break;
    }
}

int main() {
    DynamicArray* da = createDynamicArray(ARRAY_SIZE);
    fillArrayWithRandomNumbers(da);
    printf("Original array: ");
    printArray(da);
    bubbleSort(da);
    printf("Sorted array: ");
    printArray(da);
    freeDynamicArray(da);
    return 0;
}