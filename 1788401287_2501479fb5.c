#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void generateArray(int arr[], int size);
void shuffleArray(int arr[], int size);
void printArray(int arr[], int size);

int main() {
    srand(time(NULL));
    int arr[SIZE];
    generateArray(arr, SIZE);
    shuffleArray(arr, SIZE);
    printArray(arr, SIZE);
    return 0;
}

void generateArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = i + 1;
    }
}

void shuffleArray(int arr[], int size) {
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}