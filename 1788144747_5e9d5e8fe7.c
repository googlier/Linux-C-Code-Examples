```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Array;

void initArray(Array *arr, int value) {
    arr->size = ARRAY_SIZE;
    for(int i = 0; i < ARRAY_SIZE; i++) {
        arr->data[i] = value;
    }
}

int* bubbleSort(int* arr, int size) {
    for(int i = 0; i < size - 1; i++) {
        for(int j = 0; j < size - i - 1; j++) {
            if(arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
    return arr;
}

int main() {
    srand(time(NULL));
    Array arr;
    initArray(&arr, rand() % 100);

    printf("Original Array:\n");
    for(int i = 0; i < arr.size; i++) {
        printf("%d ", arr.data[i]);
    }
    printf("\n");

    int* sortedArray = bubbleSort(arr.data, arr.size);

    printf("Sorted Array:\n");
    for(int i = 0; i < arr.size; i++) {
        printf("%d ", sortedArray[i]);
    }
    printf("\n");

    return 0;
}
```