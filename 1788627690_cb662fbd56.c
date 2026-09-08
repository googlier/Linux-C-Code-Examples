#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int* generateArray(int size);
void bubbleSort(int* arr, int size);
void printArray(int* arr, int size);

int main() {
    srand(time(0));
    int size = rand() % (MAX - 10 + 1) + 10;
    int* arr = generateArray(size);
    bubbleSort(arr, size);
    printArray(arr, size);
    free(arr);
    return 0;
}

int* generateArray(int size) {
    int* arr = (int*)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
    return arr;
}

void bubbleSort(int* arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void printArray(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}