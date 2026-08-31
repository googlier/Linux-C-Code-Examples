#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int *data;
    int size;
} Array;

void initArray(Array *arr, int size) {
    arr->size = size;
    arr->data = (int *)malloc(arr->size * sizeof(int));
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % MAX;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

Array mergeArrays(Array *arr1, Array *arr2) {
    Array result;
    result.size = arr1->size + arr2->size;
    result.data = (int *)malloc(result.size * sizeof(int));
    int i = 0, j = 0, k = 0;
    while (i < arr1->size && j < arr2->size) {
        if (arr1->data[i] < arr2->data[j]) {
            result.data[k++] = arr1->data[i++];
        } else {
            result.data[k++] = arr2->data[j++];
        }
    }
    while (i < arr1->size) {
        result.data[k++] = arr1->data[i++];
    }
    while (j < arr2->size) {
        result.data[k++] = arr2->data[j++];
    }
    return result;
}

int main() {
    srand(time(0));
    Array arr1, arr2;
    initArray(&arr1, 5);
    initArray(&arr2, 5);
    printf("Array 1: ");
    printArray(&arr1);
    printf("Array 2: ");
    printArray(&arr2);
    Array merged = mergeArrays(&arr1, &arr2);
    printf("Merged Array: ");
    printArray(&merged);
    return 0;
}