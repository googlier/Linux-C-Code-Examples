#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *array;
    int size;
} ArrayContainer;

void initializeArray(ArrayContainer *container, int size) {
    container->array = (int *)malloc(size * sizeof(int));
    container->size = size;
    for (int i = 0; i < size; i++) {
        container->array[i] = rand() % 1000;
    }
}

void printArray(ArrayContainer *container) {
    for (int i = 0; i < container->size; i++) {
        printf("%d ", container->array[i]);
    }
    printf("\n");
}

void swap(int *xp, int *yp) {
    int temp = *xp;
    *xp = *yp;
    *yp = temp;
}

void bubbleSort(ArrayContainer *container) {
    for (int i = 0; i < container->size - 1; i++) {
        for (int j = 0; j < container->size - i - 1; j++) {
            if (container->array[j] > container->array[j + 1]) {
                swap(&container->array[j], &container->array[j + 1]);
            }
        }
    }
}

int main() {
    srand(time(0));
    ArrayContainer container;
    initializeArray(&container, ARRAY_SIZE);
    printf("Original array: ");
    printArray(&container);
    bubbleSort(&container);
    printf("Sorted array: ");
    printArray(&container);
    free(container.array);
    return 0;
}