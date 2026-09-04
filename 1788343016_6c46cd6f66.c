#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int data[MAX_NUM];
    int size;
} Array;

void fillArray(Array *arr) {
    srand(time(0));
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % MAX_NUM;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

Array* mergeArrays(Array *arr1, Array *arr2) {
    Array *result = (Array*)malloc(sizeof(Array));
    result->size = arr1->size + arr2->size;
    for (int i = 0; i < arr1->size; i++) {
        result->data[i] = arr1->data[i];
    }
    for (int i = 0; i < arr2->size; i++) {
        result->data[arr1->size + i] = arr2->data[i];
    }
    return result;
}

int main() {
    Array arr1, arr2;
    arr1.size = 5;
    arr2.size = 5;

    fillArray(&arr1);
    fillArray(&arr2);

    printf("Array 1: ");
    printArray(&arr1);

    printf("Array 2: ");
    printArray(&arr2);

    Array *mergedArray = mergeArrays(&arr1, &arr2);

    printf("Merged Array: ");
    printArray(mergedArray);

    free(mergedArray);
    return 0;
}