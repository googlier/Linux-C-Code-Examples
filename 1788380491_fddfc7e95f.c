#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void printArray(int arr[], int size) {
    for(int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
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

int main() {
    int arr[SIZE] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    printf("Original array: ");
    printArray(arr, SIZE);
    shuffleArray(arr, SIZE);
    printf("Shuffled array: ");
    printArray(arr, SIZE);
    return 0;
}