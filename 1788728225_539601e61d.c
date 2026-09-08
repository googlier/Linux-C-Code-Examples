#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void fillArrayWithRandomValues(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void bubbleSort(int arr[], int size) {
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

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    int array[ARRAY_SIZE];
    fillArrayWithRandomValues(array, ARRAY_SIZE);
    printf("Original Array: ");
    printArray(array, ARRAY_SIZE);
    bubbleSort(array, ARRAY_SIZE);
    printf("Sorted Array: ");
    printArray(array, ARRAY_SIZE);
    return 0;
}