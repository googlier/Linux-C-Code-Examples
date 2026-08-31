```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Array;

void initializeArray(Array *arr) {
    srand(time(0));
    arr->size = 0;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr->data[i] = rand() % 100;
        arr->size++;
    }
}

int binarySearch(Array *arr, int key) {
    int left = 0, right = arr->size - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr->data[mid] == key) return mid;
        else if (arr->data[mid] < key) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

int main() {
    Array arr;
    initializeArray(&arr);
    int key = arr.data[rand() % arr.size];
    int index = binarySearch(&arr, key);
    printf("Key %d found at index %d\n", key, index);
    return 0;
}
```