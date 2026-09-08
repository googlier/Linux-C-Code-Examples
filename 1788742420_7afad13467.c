#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *array;
    int size;
} Array;

void initializeArray(Array *arr, int size) {
    arr->array = (int *)malloc(size * sizeof(int));
    arr->size = size;
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr->array[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

void sortArray(Array *arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = 0; j < arr->size - i - 1; j++) {
            if (arr->array[j] > arr->array[j + 1]) {
                int temp = arr->array[j];
                arr->array[j] = arr->array[j + 1];
                arr->array[j + 1] = temp;
            }
        }
    }
}

int binarySearch(Array *arr, int target) {
    int left = 0, right = arr->size - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr->array[mid] == target) {
            return mid;
        } else if (arr->array[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

int main() {
    Array arr;
    initializeArray(&arr, 10);
    printf("Original array: ");
    printArray(&arr);
    sortArray(&arr);
    printf("Sorted array: ");
    printArray(&arr);
    int target = arr.array[rand() % arr.size];
    int result = binarySearch(&arr, target);
    if (result != -1) {
        printf("Element %d found at index %d\n", target, result);
    } else {
        printf("Element %d not found in array\n", target);
    }
    free(arr.array);
    return 0;
}