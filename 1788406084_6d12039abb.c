#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Array;

void fillArray(Array *arr, int min, int max) {
    srand(time(NULL));
    arr->size = rand() % MAX_SIZE + 1;
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % (max - min + 1) + min;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

Array mergeArrays(Array *arr1, Array *arr2) {
    Array merged;
    merged.size = arr1->size + arr2->size;
    for (int i = 0; i < arr1->size; i++) {
        merged.data[i] = arr1->data[i];
    }
    for (int i = 0; i < arr2->size; i++) {
        merged.data[i + arr1->size] = arr2->data[i];
    }
    return merged;
}

int main() {
    Array arr1, arr2, merged;
    fillArray(&arr1, 1, 100);
    fillArray(&arr2, 101, 200);
    printf("Array 1: ");
    printArray(&arr1);
    printf("Array 2: ");
    printArray(&arr2);
    merged = mergeArrays(&arr1, &arr2);
    printf("Merged Array: ");
    printArray(&merged);
    return 0;
}