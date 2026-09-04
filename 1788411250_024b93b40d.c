#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Array;

void initArray(Array *arr) {
    arr->size = 0;
}

void insertArray(Array *arr, int value) {
    if (arr->size < MAX_SIZE) {
        arr->data[arr->size++] = value;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void quickSort(int *arr, int left, int right) {
    if (left < right) {
        int pivot = arr[right];
        int i = left - 1;
        for (int j = left; j < right; j++) {
            if (arr[j] <= pivot) {
                i++;
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
        int temp = arr[i + 1];
        arr[i + 1] = arr[right];
        arr[right] = temp;
        quickSort(arr, left, i);
        quickSort(arr, i + 2, right);
    }
}

int main() {
    srand(time(NULL));
    Array arr;
    initArray(&arr);

    for (int i = 0; i < 20; i++) {
        insertArray(&arr, rand() % 100);
    }

    printf("Original Array: ");
    printArray(&arr);

    quickSort(arr.data, 0, arr.size - 1);

    printf("Sorted Array: ");
    printArray(&arr);

    return 0;
}