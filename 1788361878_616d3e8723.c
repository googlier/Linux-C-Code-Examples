#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int* data;
    int size;
} Array;

Array* createArray(int size) {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->data = (int*)malloc(size * sizeof(int));
    arr->size = size;
    for (int i = 0; i < size; i++) {
        arr->data[i] = rand() % 100;
    }
    return arr;
}

void destroyArray(Array* arr) {
    free(arr->data);
    free(arr);
}

void printArray(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

Array* mergeSort(Array* arr) {
    if (arr->size <= 1) {
        return arr;
    }

    int mid = arr->size / 2;
    Array* left = createArray(mid);
    Array* right = createArray(arr->size - mid);

    for (int i = 0; i < mid; i++) {
        left->data[i] = arr->data[i];
    }
    for (int i = mid; i < arr->size; i++) {
        right->data[i - mid] = arr->data[i];
    }

    left = mergeSort(left);
    right = mergeSort(right);

    Array* result = createArray(arr->size);
    int i = 0, j = 0, k = 0;

    while (i < mid && j < arr->size - mid) {
        if (left->data[i] <= right->data[j]) {
            result->data[k++] = left->data[i++];
        } else {
            result->data[k++] = right->data[j++];
        }
    }

    while (i < mid) {
        result->data[k++] = left->data[i++];
    }

    while (j < arr->size - mid) {
        result->data[k++] = right->data[j++];
    }

    destroyArray(left);
    destroyArray(right);

    return result;
}

int main() {
    srand(time(0));
    int size = 10;
    Array* arr = createArray(size);
    printArray(arr);
    Array* sortedArr = mergeSort(arr);
    printArray(sortedArr);
    destroyArray(sortedArr);
    return 0;
}