#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *data;
    int size;
} Array;

Array createArray() {
    Array arr;
    arr.size = ARRAY_SIZE;
    arr.data = (int *)malloc(arr.size * sizeof(int));
    for(int i = 0; i < arr.size; i++) {
        arr.data[i] = rand() % 100;
    }
    return arr;
}

void printArray(Array arr) {
    for(int i = 0; i < arr.size; i++) {
        printf("%d ", arr.data[i]);
    }
    printf("\n");
}

void bubbleSort(Array arr) {
    int i, j;
    for(i = 0; i < arr.size-1; i++) {
        for(j = 0; j < arr.size-i-1; j++) {
            if(arr.data[j] > arr.data[j+1]) {
                int temp = arr.data[j];
                arr.data[j] = arr.data[j+1];
                arr.data[j+1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    Array arr = createArray();
    printf("Original array:\n");
    printArray(arr);
    bubbleSort(arr);
    printf("Sorted array:\n");
    printArray(arr);
    free(arr.data);
    return 0;
}