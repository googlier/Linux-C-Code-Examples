#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int *array;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray(int initialSize) {
    DynamicArray *da = (DynamicArray*)malloc(sizeof(DynamicArray));
    da->array = (int*)malloc(initialSize * sizeof(int));
    da->size = initialSize;
    return da;
}

void addElement(DynamicArray *da, int element) {
    if (da->size == MAX_SIZE) {
        fprintf(stderr, "Array is full!\n");
        exit(1);
    }
    da->array[da->size] = element;
    da->size++;
}

void printArray(DynamicArray *da) {
    for (int i = 0; i < da->size; i++) {
        printf("%d ", da->array[i]);
    }
    printf("\n");
}

void freeDynamicArray(DynamicArray *da) {
    free(da->array);
    free(da);
}

int main() {
    srand(time(NULL));
    DynamicArray *da = createDynamicArray(10);
    for (int i = 0; i < 15; i++) {
        addElement(da, rand() % 100);
    }
    printArray(da);
    freeDynamicArray(da);
    return 0;
}