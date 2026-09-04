#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
} Array;

void fillArray(Array *arr) {
    for(int i = 0; i < SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for(int i = 0; i < SIZE; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

Array* sortArray(Array *arr) {
    Array *sorted = (Array *)malloc(sizeof(Array));
    for(int i = 0; i < SIZE; i++) {
        sorted->data[i] = arr->data[i];
    }
    for(int i = 0; i < SIZE; i++) {
        for(int j = i + 1; j < SIZE; j++) {
            if(sorted->data[i] > sorted->data[j]) {
                int temp = sorted->data[i];
                sorted->data[i] = sorted->data[j];
                sorted->data[j] = temp;
            }
        }
    }
    return sorted;
}

int main() {
    srand(time(NULL));
    Array arr;
    fillArray(&arr);
    printf("Original Array: ");
    printArray(&arr);
    Array *sortedArr = sortArray(&arr);
    printf("Sorted Array: ");
    printArray(sortedArr);
    free(sortedArr);
    return 0;
}