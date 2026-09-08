#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *data;
    int size;
} DynamicArray;

void initDynamicArray(DynamicArray *array, int size) {
    array->data = (int *)malloc(size * sizeof(int));
    array->size = size;
}

void fillDynamicArray(DynamicArray *array) {
    for (int i = 0; i < array->size; i++) {
        array->data[i] = rand() % 100;
    }
}

void printDynamicArray(DynamicArray *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void destroyDynamicArray(DynamicArray *array) {
    free(array->data);
    array->data = NULL;
    array->size = 0;
}

int main() {
    srand(time(NULL));

    DynamicArray array;
    initDynamicArray(&array, ARRAY_SIZE);
    fillDynamicArray(&array);

    printf("Original array:\n");
    printDynamicArray(&array);

    // Implementing Singleton design pattern to ensure only one instance
    static DynamicArray *singletonArray = NULL;
    if (singletonArray == NULL) {
        singletonArray = &array;
    } else {
        destroyDynamicArray(&array);
    }

    printf("Singleton array:\n");
    printDynamicArray(singletonArray);

    destroyDynamicArray(singletonArray);
    return 0;
}