#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Design Pattern: Strategy
typedef struct {
    int (*sort)(int arr[], int n);
} SortingStrategy;

int bubbleSort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
    return 0;
}

int quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi-1);
        quickSort(arr, pi+1, high);
    }
    return 0;
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);
    for (int j = low; j <= high-1; j++) {
        if (arr[j] < pivot) {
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

void printArray(int arr[], int size) {
    for (int i=0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    srand(time(0));
    int arr[SIZE];
    for(int i=0;i<SIZE;i++){
        arr[i]=rand()%100;
    }
    printf("Original array: \n");
    printArray(arr, SIZE);

    SortingStrategy strategies[] = {{.sort = bubbleSort}, {.sort = quickSort}};
    int strategyCount = sizeof(strategies) / sizeof(strategies[0]);

    int randomStrategy = rand() % strategyCount;
    strategies[randomStrategy].sort(arr, SIZE);

    printf("Sorted array using randomly selected strategy: \n");
    printArray(arr, SIZE);

    return 0;
}