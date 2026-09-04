#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray(int size) {
    DynamicArray *array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->data = (int*)malloc(size * sizeof(int));
    array->size = size;
    return array;
}

void insert(DynamicArray *array, int value) {
    array->data[array->size++] = value;
}

int removeLast(DynamicArray *array) {
    return array->data[--array->size];
}

void destroyDynamicArray(DynamicArray *array) {
    free(array->data);
    free(array);
}

void bubbleSort(int *arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void printArray(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    int size = 10;
    DynamicArray *array = createDynamicArray(size);

    for (int i = 0; i < size; i++) {
        insert(array, rand() % MAX_NUM);
    }

    printf("Original Array: ");
    printArray(array->data, array->size);

    bubbleSort(array->data, array->size);

    printf("Sorted Array: ");
    printArray(array->data, array->size);

    destroyDynamicArray(array);

    return 0;
}