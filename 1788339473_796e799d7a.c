#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int data[MAX_NUM];
    int size;
} Array;

Array* createArray(int size) {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->size = size;
    for (int i = 0; i < size; i++) {
        arr->data[i] = rand() % MAX_NUM;
    }
    return arr;
}

void displayArray(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    return i + 1;
}

int main() {
    srand(time(NULL));
    int size = rand() % 10 + 5;
    Array* arr = createArray(size);
    printf("Original Array: ");
    displayArray(arr);
    quickSort(arr->data, 0, arr->size - 1);
    printf("Sorted Array: ");
    displayArray(arr);
    free(arr);
    return 0;
}