#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

int generateRandomNumber(int min, int max) {
    return min + rand() % (max - min + 1);
}

void initializeArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = generateRandomNumber(1, MAX_SIZE);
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

int main() {
    srand(time(NULL));
    int size = generateRandomNumber(5, 20);
    int arr[MAX_SIZE];

    initializeArray(arr, size);

    bubbleSort(arr, size);

    printf("Sorted array:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}