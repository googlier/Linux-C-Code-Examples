#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void fillArray(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void printArray(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void sortArray(int *arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    int arr[ARRAY_SIZE];
    fillArray(arr, ARRAY_SIZE);
    printf("Original Array:\n");
    printArray(arr, ARRAY_SIZE);
    sortArray(arr, ARRAY_SIZE);
    printf("Sorted Array:\n");
    printArray(arr, ARRAY_SIZE);
    return 0;
}