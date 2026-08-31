#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int data[MAX_NUM];
    int size;
} Array;

Array* createArray(int size) {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->size = size;
    srand(time(NULL));
    for(int i = 0; i < size; i++) {
        arr->data[i] = rand() % MAX_NUM;
    }
    return arr;
}

void printArray(Array* arr) {
    for(int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

Array* bubbleSort(Array* arr) {
    int temp;
    for(int i = 0; i < arr->size - 1; i++) {
        for(int j = 0; j < arr->size - i - 1; j++) {
            if(arr->data[j] > arr->data[j + 1]) {
                temp = arr->data[j];
                arr->data[j] = arr->data[j + 1];
                arr->data[j + 1] = temp;
            }
        }
    }
    return arr;
}

int main() {
    int size = 10;
    Array* arr = createArray(size);
    printf("Original array:\n");
    printArray(arr);
    Array* sortedArr = bubbleSort(arr);
    printf("Sorted array:\n");
    printArray(sortedArr);
    free(sortedArr);
    free(arr);
    return 0;
}