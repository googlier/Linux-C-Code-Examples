#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int value;
    int index;
} Pair;

void swap(Pair* a, Pair* b) {
    Pair temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(Pair arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j].value > arr[j + 1].value) {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}

void printArray(Pair arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i].value);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Pair arr[SIZE];
    for (int i = 0; i < SIZE; i++) {
        arr[i].value = rand() % 100;
        arr[i].index = i;
    }

    bubbleSort(arr, SIZE);

    printf("Original array: ");
    printArray(arr, SIZE);

    printf("Sorted array: ");
    printArray(arr, SIZE);

    return 0;
}