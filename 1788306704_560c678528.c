#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

void addElement(DynamicArray* da, int element) {
    da->array[da->size++] = element;
}

int getElement(DynamicArray* da, int index) {
    if (index >= 0 && index < da->size) {
        return da->array[index];
    }
    return -1; // Error value
}

int main() {
    srand(time(NULL));

    DynamicArray* da = createDynamicArray(5);
    for (int i = 0; i < 5; i++) {
        addElement(da, rand() % 100);
    }

    for (int i = 0; i < da->size; i++) {
        printf("%d ", getElement(da, i));
    }
    printf("\n");

    freeDynamicArray(da);

    return 0;
}