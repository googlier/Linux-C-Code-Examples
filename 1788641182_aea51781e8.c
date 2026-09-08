#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void bubbleSort(int arr[], int n);
int partition(int arr[], int low, int high);
void quickSort(int arr[], int low, int high);

int main() {
    srand(time(0));
    int n = rand() % MAX + 1;
    int arr[n];

    for(int i = 0; i < n; i++) {
        arr[i] = rand() % MAX + 1;
    }

    bubbleSort(arr, n);
    printf("Sorted array using Bubble Sort:\n");
    for(int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    n = rand() % MAX + 1;
    for(int i = 0; i < n; i++) {
        arr[i] = rand() % MAX + 1;
    }

    quickSort(arr, 0, n-1);
    printf("Sorted array using Quick Sort:\n");
    for(int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}

void bubbleSort(int arr[], int n) {
    for(int i = 0; i < n-1; i++) {
        for(int j = 0; j < n-i-1; j++) {
            if(arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);
    for(int j = low; j <= high - 1; j++) {
        if(arr[j] < pivot) {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    int temp = arr[i+1];
    arr[i+1] = arr[high];
    arr[high] = temp;
    return (i + 1);
}

void quickSort(int arr[], int low, int high) {
    if(low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}