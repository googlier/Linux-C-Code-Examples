#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

void fillArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int findMax(int arr[], int size) {
    int max = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

int main() {
    srand(time(NULL));
    int array[ARRAY_SIZE];
    fillArray(array, ARRAY_SIZE);
    printArray(array, ARRAY_SIZE);
    int max = findMax(array, ARRAY_SIZE);
    printf("Max value: %d\n", max);
    return 0;
}