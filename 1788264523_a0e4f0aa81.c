#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* allocateMemory(int size) {
    return malloc(size);
}

void freeMemory(void* ptr) {
    free(ptr);
}

void bubbleSort(int* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int* arr = allocateMemory(sizeof(int) * SIZE);

    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    bubbleSort(arr, SIZE);

    printf("Sorted array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    freeMemory(arr);

    return 0;
}