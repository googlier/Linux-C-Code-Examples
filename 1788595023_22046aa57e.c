#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int array[ARRAY_SIZE];
} ArrayContainer;

ArrayContainer* createArrayContainer() {
    ArrayContainer* container = (ArrayContainer*)malloc(sizeof(ArrayContainer));
    if (container == NULL) {
        return NULL;
    }
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        container->array[i] = rand() % 100;
    }
    return container;
}

void printArray(ArrayContainer* container) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", container->array[i]);
    }
    printf("\n");
}

void bubbleSort(int* arr, int size) {
    for (int i = 0; i < size-1; i++) {
        for (int j = 0; j < size-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

void sortArrayContainer(ArrayContainer* container) {
    bubbleSort(container->array, ARRAY_SIZE);
}

int main() {
    ArrayContainer* container = createArrayContainer();
    if (container == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }
    printf("Original array: ");
    printArray(container);
    sortArrayContainer(container);
    printf("Sorted array: ");
    printArray(container);
    free(container);
    return 0;
}