#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

int generateRandomNumber(int min, int max) {
    return min + rand() % (max - min + 1);
}

void fillArrayWithRandomNumbers(int arr[], int size, int min, int max) {
    for (int i = 0; i < size; i++) {
        arr[i] = generateRandomNumber(min, max);
    }
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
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

int main() {
    srand(time(0));

    int arr[ARRAY_SIZE];
    fillArrayWithRandomNumbers(arr, ARRAY_SIZE, 1, 1000);

    printf("Original array: ");
    printArray(arr, ARRAY_SIZE);

    bubbleSort(arr, ARRAY_SIZE);

    printf("Sorted array: ");
    printArray(arr, ARRAY_SIZE);

    return 0;
}