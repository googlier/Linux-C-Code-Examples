#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void fillArrayWithRandomNumbers(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void printArray(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int arr[ARRAY_SIZE];
    fillArrayWithRandomNumbers(arr, ARRAY_SIZE);
    printArray(arr, ARRAY_SIZE);
    return 0;
}