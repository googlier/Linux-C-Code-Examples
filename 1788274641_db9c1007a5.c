#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int *array;
    int size;
} Array;

typedef struct {
    Array array;
} ArrayContainer;

ArrayContainer* createArrayContainer(int size) {
    ArrayContainer *container = (ArrayContainer*)malloc(sizeof(ArrayContainer));
    container->array.array = (int*)malloc(size * sizeof(int));
    container->array.size = size;
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        container->array.array[i] = rand() % 100;
    }
    return container;
}

void printArray(Array array) {
    for (int i = 0; i < array.size; i++) {
        printf("%d ", array.array[i]);
    }
    printf("\n");
}

void bubbleSort(Array *array) {
    int n = array->size;
    int swapped;
    for (int i = 0; i < n - 1; i++) {
        swapped = 0;
        for (int j = 0; j < n - i - 1; j++) {
            if (array->array[j] > array->array[j + 1]) {
                int temp = array->array[j];
                array->array[j] = array->array[j + 1];
                array->array[j + 1] = temp;
                swapped = 1;
            }
        }
        if (!swapped) break;
    }
}

int main() {
    int size = rand() % MAX_SIZE + 1;
    ArrayContainer *container = createArrayContainer(size);
    printf("Original array: ");
    printArray(container->array);
    bubbleSort(&container->array);
    printf("Sorted array: ");
    printArray(container->array);
    free(container->array.array);
    free(container);
    return 0;
}