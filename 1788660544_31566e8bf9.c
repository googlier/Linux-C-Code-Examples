#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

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

int main() {
    srand(time(0));
    int array[SIZE];
    fillArray(array, SIZE);
    printf("Original array:\n");
    printArray(array, SIZE);
    printf("Reversed array:\n");
    for (int i = SIZE - 1; i >= 0; i--) {
        printf("%d ", array[i]);
    }
    printf("\n");
    return 0;
}