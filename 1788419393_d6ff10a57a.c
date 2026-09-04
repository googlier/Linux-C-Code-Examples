#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} DataContainer;

DataContainer* createDataContainer() {
    DataContainer* container = (DataContainer*)malloc(sizeof(DataContainer));
    if (container) {
        container->size = ARRAY_SIZE;
        srand(time(0));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            container->data[i] = rand() % 100;
        }
    }
    return container;
}

void printArray(DataContainer* container) {
    for (int i = 0; i < container->size; i++) {
        printf("%d ", container->data[i]);
    }
    printf("\n");
}

void bubbleSort(DataContainer* container) {
    for (int i = 0; i < container->size - 1; i++) {
        for (int j = 0; j < container->size - i - 1; j++) {
            if (container->data[j] > container->data[j + 1]) {
                int temp = container->data[j];
                container->data[j] = container->data[j + 1];
                container->data[j + 1] = temp;
            }
        }
    }
}

int main() {
    DataContainer* container = createDataContainer();
    if (container) {
        printf("Original Array: ");
        printArray(container);
        bubbleSort(container);
        printf("Sorted Array: ");
        printArray(container);
        free(container);
    }
    return 0;
}