#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* createArray(int size) {
    return malloc(size * sizeof(int));
}

void populateArray(void* array, int size) {
    int* arr = (int*)array;
    for(int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void bubbleSort(void* array, int size) {
    int* arr = (int*)array;
    for(int i = 0; i < size - 1; i++) {
        for(int j = 0; j < size - i - 1; j++) {
            if(arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void printArray(void* array, int size) {
    int* arr = (int*)array;
    for(int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    void* array = createArray(SIZE);
    populateArray(array, SIZE);
    printf("Original array: ");
    printArray(array, SIZE);
    bubbleSort(array, SIZE);
    printf("Sorted array: ");
    printArray(array, SIZE);
    free(array);
    return 0;
}