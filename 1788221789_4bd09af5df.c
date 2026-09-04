#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int count;
} Array;

void initialize(Array *arr) {
    arr->count = 0;
}

void addElement(Array *arr, int value) {
    if (arr->count < SIZE) {
        arr->data[arr->count++] = value;
    }
}

int getElement(Array *arr, int index) {
    if (index >= 0 && index < arr->count) {
        return arr->data[index];
    }
    return -1;
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(Array *arr) {
    for (int i = 0; i < arr->count - 1; i++) {
        for (int j = 0; j < arr->count - i - 1; j++) {
            if (arr->data[j] > arr->data[j + 1]) {
                swap(&arr->data[j], &arr->data[j + 1]);
            }
        }
    }
}

int binarySearch(Array *arr, int value) {
    int left = 0, right = arr->count - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr->data[mid] == value) {
            return mid;
        } else if (arr->data[mid] < value) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

int main() {
    srand(time(NULL));
    Array arr;
    initialize(&arr);

    for (int i = 0; i < SIZE; i++) {
        addElement(&arr, rand() % 100);
    }

    bubbleSort(&arr);

    int searchValue = rand() % 100;
    int index = binarySearch(&arr, searchValue);

    if (index != -1) {
        printf("Element %d found at index %d\n", searchValue, index);
    } else {
        printf("Element %d not found\n", searchValue);
    }

    return 0;
}