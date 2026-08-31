#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void* memoryAllocator(size_t size) {
    void* ptr = malloc(size);
    if (!ptr) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    return ptr;
}

int* generateRandomArray(int size) {
    int* array = (int*)memoryAllocator(sizeof(int) * size);
    srand(time(0));
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
    return array;
}

void insertionSort(int* array, int size) {
    for (int i = 1; i < size; i++) {
        int key = array[i];
        int j = i - 1;
        while (j >= 0 && array[j] > key) {
            array[j + 1] = array[j];
            j--;
        }
        array[j + 1] = key;
    }
}

void printArray(int* array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    int* array = generateRandomArray(ARRAY_SIZE);
    printf("Original array: ");
    printArray(array, ARRAY_SIZE);
    insertionSort(array, ARRAY_SIZE);
    printf("Sorted array: ");
    printArray(array, ARRAY_SIZE);
    free(array);
    return 0;
}