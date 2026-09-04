#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int* shuffleArray(int* arr, int size) {
    srand(time(NULL));
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
    return arr;
}

void printArray(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[SIZE] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    printf("Original Array: ");
    printArray(arr, SIZE);
    
    int* shuffledArray = shuffleArray(arr, SIZE);
    printf("Shuffled Array: ");
    printArray(shuffledArray, SIZE);
    
    return 0;
}