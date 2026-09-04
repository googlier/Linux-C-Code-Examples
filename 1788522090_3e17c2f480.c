#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int arr[MAX_SIZE];
    int size;
} Array;

void populateArray(Array *array) {
    for (int i = 0; i < array->size; i++) {
        array->arr[i] = rand() % 100;
    }
}

void printArray(Array *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->arr[i]);
    }
    printf("\n");
}

void bubbleSort(Array *array) {
    int i, j;
    for (i = 0; i < array->size-1; i++) {     
        for (j = 0; j < array->size-i-1; j++) { 
            if (array->arr[j] > array->arr[j+1]) {
                int temp = array->arr[j];
                array->arr[j] = array->arr[j+1];
                array->arr[j+1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    Array array;
    array.size = 10;
    populateArray(&array);
    printf("Original array:\n");
    printArray(&array);
    bubbleSort(&array);
    printf("Sorted array:\n");
    printArray(&array);
    return 0;
}