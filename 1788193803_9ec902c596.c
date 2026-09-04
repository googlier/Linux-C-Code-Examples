#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int generateRandomNumber() {
    return rand() % 100;
}

void shuffleArray(int arr[], int size) {
    srand(time(0));
    for(int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

void printArray(int arr[], int size) {
    for(int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void bubbleSort(int arr[], int size) {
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

int main() {
    int arr[SIZE];
    for(int i = 0; i < SIZE; i++) {
        arr[i] = generateRandomNumber();
    }

    printf("Original Array: ");
    printArray(arr, SIZE);

    shuffleArray(arr, SIZE);

    printf("Shuffled Array: ");
    printArray(arr, SIZE);

    bubbleSort(arr, SIZE);

    printf("Sorted Array: ");
    printArray(arr, SIZE);

    return 0;
}