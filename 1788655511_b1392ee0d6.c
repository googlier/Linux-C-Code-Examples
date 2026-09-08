#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int* shuffleArray(int arr[], int size);
void printArray(int arr[], int size);

int main() {
    srand(time(0));
    int arr[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int size = sizeof(arr) / sizeof(arr[0]);

    printf("Original array:\n");
    printArray(arr, size);

    int* shuffled = shuffleArray(arr, size);

    printf("\nShuffled array:\n");
    printArray(shuffled, size);

    free(shuffled);
    return 0;
}

int* shuffleArray(int arr[], int size) {
    int* result = (int*)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        result[i] = arr[i];
    }

    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = result[i];
        result[i] = result[j];
        result[j] = temp;
    }

    return result;
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}