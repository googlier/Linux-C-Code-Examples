#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int *data;
    int size;
} Array;

void initArray(Array *arr, int size) {
    arr->data = (int *)malloc(size * sizeof(int));
    arr->size = size;
    srand(time(0));
    for (int i = 0; i < size; i++) {
        arr->data[i] = rand() % MAX;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

Array *filterEven(Array *arr) {
    Array *result = (Array *)malloc(sizeof(Array));
    result->size = 0;
    for (int i = 0; i < arr->size; i++) {
        if (arr->data[i] % 2 == 0) {
            result->data = (int *)realloc(result->data, (result->size + 1) * sizeof(int));
            result->data[result->size++] = arr->data[i];
        }
    }
    return result;
}

int main() {
    Array arr;
    initArray(&arr, 20);
    printf("Original array: ");
    printArray(&arr);

    Array *evenArr = filterEven(&arr);
    printf("Even numbers: ");
    printArray(evenArr);

    free(evenArr->data);
    free(evenArr);

    free(arr.data);
    return 0;
}