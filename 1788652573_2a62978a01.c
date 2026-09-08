#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int *array;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray() {
    DynamicArray *arr = (DynamicArray*)malloc(sizeof(DynamicArray));
    arr->array = (int*)malloc(sizeof(int) * MAX_SIZE);
    arr->size = 0;
    return arr;
}

void insert(DynamicArray *arr, int value) {
    arr->array[arr->size++] = value;
}

void shuffle(DynamicArray *arr) {
    srand(time(NULL));
    for (int i = arr->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr->array[i];
        arr->array[i] = arr->array[j];
        arr->array[j] = temp;
    }
}

void printArray(DynamicArray *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

int main() {
    DynamicArray *arr = createDynamicArray();
    for (int i = 0; i < 20; i++) {
        insert(arr, i);
    }
    shuffle(arr);
    printArray(arr);
    free(arr->array);
    free(arr);
    return 0;
}