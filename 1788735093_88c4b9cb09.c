#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

typedef struct {
    int data[SIZE];
    int length;
} Array;

typedef struct {
    int (*function)(int, int);
} Strategy;

int bubbleSort(int arr[], int n) {
    int i, j, temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
    return 0;
}

int insertionSort(int arr[], int n) {
    int i, key, j;
    for (i = 1; i < n; i++) {
        key = arr[i];
        j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
    return 0;
}

int sortArray(Array *arr, Strategy *strategy) {
    return strategy->function(arr->data, arr->length);
}

int main() {
    srand(time(0));
    Array arr = {0};
    arr.length = 10;

    for (int i = 0; i < arr.length; i++) {
        arr.data[i] = rand() % 100;
    }

    Strategy strategy;
    if (rand() % 2 == 0) {
        strategy.function = bubbleSort;
    } else {
        strategy.function = insertionSort;
    }

    printf("Original array:\n");
    for (int i = 0; i < arr.length; i++) {
        printf("%d ", arr.data[i]);
    }
    printf("\n");

    sortArray(&arr, &strategy);

    printf("Sorted array:\n");
    for (int i = 0; i < arr.length; i++) {
        printf("%d ", arr.data[i]);
    }
    printf("\n");

    return 0;
}