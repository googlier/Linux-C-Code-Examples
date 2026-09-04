#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Array;

void initializeArray(Array *arr) {
    arr->size = 0;
}

void insertElement(Array *arr, int element) {
    if (arr->size < MAX_SIZE) {
        arr->data[arr->size++] = element;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int binarySearch(Array *arr, int target) {
    int low = 0, high = arr->size - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr->data[mid] == target) {
            return mid;
        } else if (arr->data[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

int main() {
    srand(time(0));
    Array arr;
    initializeArray(&arr);

    for (int i = 0; i < 10; i++) {
        insertElement(&arr, rand() % 100);
    }

    printf("Original Array: ");
    printArray(&arr);

    int target = rand() % 100;
    int result = binarySearch(&arr, target);

    if (result != -1) {
        printf("Element %d found at index %d\n", target, result);
    } else {
        printf("Element %d not found in array\n", target);
    }

    return 0;
}