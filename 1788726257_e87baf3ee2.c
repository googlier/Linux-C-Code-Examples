#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton pattern
typedef struct {
    int* data;
    int length;
} DataHolder;

DataHolder* getInstance() {
    static DataHolder instance;
    if (instance.data == NULL) {
        instance.data = (int*)malloc(SIZE * sizeof(int));
        instance.length = SIZE;
        for (int i = 0; i < SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
    }
    return &instance;
}

// Strategy pattern
typedef struct {
    void (*sort)(int*, int);
} SortStrategy;

void bubbleSort(int* arr, int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

void quickSort(int* arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi-1);
        quickSort(arr, pi+1, high);
    }
}

int partition(int* arr, int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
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

void sortData(DataHolder* holder, SortStrategy* strategy) {
    strategy->sort(holder->data, holder->length);
}

int main() {
    srand(time(NULL));
    DataHolder* holder = getInstance();
    SortStrategy* strategy = (SortStrategy*)malloc(sizeof(SortStrategy));
    strategy->sort = quickSort;

    sortData(holder, strategy);

    printf("Sorted Data: ");
    for (int i = 0; i < holder->length; i++) {
        printf("%d ", holder->data[i]);
    }
    printf("\n");

    free(holder->data);
    free(strategy);

    return 0;
}