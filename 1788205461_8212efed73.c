#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void fillArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % MAX;
    }
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void bubbleSort(int arr[], int size) {
    int temp;
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    int size = 10;
    int arr[MAX];

    fillArray(arr, size);
    printf("Original Array: ");
    printArray(arr, size);

    bubbleSort(arr, size);
    printf("Sorted Array: ");
    printArray(arr, size);

    return 0;
}