#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void generateRandomArray(int arr[], int size) {
    srand(time(0));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

int* findMax(int arr[], int size, int *maxIndex) {
    int *max = &arr[0];
    *maxIndex = 0;
    for (int i = 1; i < size; i++) {
        if (arr[i] > *max) {
            *max = &arr[i];
            *maxIndex = i;
        }
    }
    return max;
}

int main() {
    int arr[SIZE];
    generateRandomArray(arr, SIZE);

    int maxIndex;
    int *max = findMax(arr, SIZE, &maxIndex);

    printf("Random Array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    printf("Maximum element: %d at index %d\n", *max, maxIndex);

    return 0;
}