#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

void generateRandomNumbers(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % MAX_NUM;
    }
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    int size = 10;
    int arr[size];

    generateRandomNumbers(arr, size);
    printf("Random numbers: ");
    printArray(arr, size);

    return 0;
}