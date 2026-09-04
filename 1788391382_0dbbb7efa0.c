#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

int generateRandomNumber() {
    return rand() % (MAX_NUM + 1);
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

    int size = generateRandomNumber();
    int arr[size];

    for (int i = 0; i < size; i++) {
        arr[i] = generateRandomNumber();
    }

    printf("Original array: ");
    printArray(arr, size);

    bubbleSort(arr, size);

    printf("Sorted array: ");
    printArray(arr, size);

    return 0;
}