#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

void swap(int *xp, int *yp) {
    int temp = *xp;
    *xp = *yp;
    *yp = temp;
}

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1])
                swap(&arr[j], &arr[j+1]);
        }
    }
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void printArray(int arr[], int size) {
    int i;
    for (i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    srand(time(0));
    int arr[SIZE];
    for(int i=0;i<SIZE;i++){
        arr[i] = rand() % 1000;
    }
    printf("Original array: \n");
    printArray(arr, SIZE);
    clock_t t;
    t = clock();
    bubbleSort(arr, SIZE);
    t = clock() - t;
    printf("Bubble Sort Time : %f seconds \n", ((float)t)/CLOCKS_PER_SEC);
    t = clock();
    quickSort(arr, 0, SIZE - 1);
    t = clock() - t;
    printf("Quick Sort Time : %f seconds \n", ((float)t)/CLOCKS_PER_SEC);
    printf("Sorted array: \n");
    printArray(arr, SIZE);
    return 0;
}