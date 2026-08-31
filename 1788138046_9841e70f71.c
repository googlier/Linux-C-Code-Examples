```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int *elements;
    int size;
} Array;

void initializeArray(Array *arr, int size) {
    arr->elements = (int *)malloc(size * sizeof(int));
    arr->size = size;
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr->elements[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->elements[i]);
    }
    printf("\n");
}

Array *mergeArray(Array *arr1, Array *arr2) {
    Array *result = (Array *)malloc(sizeof(Array));
    result->size = arr1->size + arr2->size;
    result->elements = (int *)malloc(result->size * sizeof(int));
    int i = 0, j = 0, k = 0;
    while (i < arr1->size && j < arr2->size) {
        if (arr1->elements[i] < arr2->elements[j]) {
            result->elements[k++] = arr1->elements[i++];
        } else {
            result->elements[k++] = arr2->elements[j++];
        }
    }
    while (i < arr1->size) {
        result->elements[k++] = arr1->elements[i++];
    }
    while (j < arr2->size) {
        result->elements[k++] = arr2->elements[j++];
    }
    return result;
}

int main() {
    Array arr1, arr2;
    initializeArray(&arr1, SIZE / 2);
    initializeArray(&arr2, SIZE / 2);
    printf("Array 1: ");
    printArray(&arr1);
    printf("Array 2: ");
    printArray(&arr2);
    Array *mergedArray = mergeArray(&arr1, &arr2);
    printf("Merged Array: ");
    printArray(mergedArray);
    free(arr1.elements);
    free(arr2.elements);
    free(mergedArray->elements);
    free(mergedArray);
    return 0;
}
```