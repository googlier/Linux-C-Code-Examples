#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int* generateArray(int size) {
    int* array = (int*)malloc(size * sizeof(int));
    srand(time(0));
    for(int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
    return array;
}

void printArray(int* array, int size) {
    for(int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(int* array, int size) {
    for(int i = 0; i < size - 1; i++) {
        for(int j = 0; j < size - i - 1; j++) {
            if(array[j] > array[j + 1]) {
                swap(&array[j], &array[j + 1]);
            }
        }
    }
}

int main() {
    int size = SIZE;
    int* array = generateArray(size);
    printf("Original array: ");
    printArray(array, size);
    bubbleSort(array, size);
    printf("Sorted array: ");
    printArray(array, size);
    free(array);
    return 0;
}