#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy pattern for sorting
typedef struct SortStrategy {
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
    int i = (low-1);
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
    return (i+1);
}

// Context for sorting
typedef struct SortContext {
    SortStrategy* strategy;
} SortContext;

void setStrategy(SortContext* context, SortStrategy* strategy) {
    context->strategy = strategy;
}

void sort(SortContext* context, int* arr, int n) {
    context->strategy->sort(arr, n);
}

// Main function to demonstrate strategy pattern in sorting
int main() {
    srand(time(NULL));
    int arr[10], n = 10, choice;

    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100;
    }

    SortStrategy bubbleStrategy = {bubbleSort};
    SortStrategy quickStrategy = {quickSort};

    SortContext context;
    setStrategy(&context, &quickStrategy);

    sort(&context, arr, n);

    printf("Sorted array: \n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}