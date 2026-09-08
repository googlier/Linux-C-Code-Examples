#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

void fillArray(int arr[], int size);
void printArray(int arr[], int size);
void swap(int *a, int *b);
void quickSort(int arr[], int low, int high);
int partition(int arr[], int low, int high);

int main() {
    int arr[SIZE];
    srand(time(0));
    fillArray(arr, SIZE);
    printf("Original array:\n");
    printArray(arr, SIZE);
    quickSort(arr, 0, SIZE - 1);
    printf("Sorted array:\n");
    printArray(arr, SIZE);
    return 0;
}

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

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}