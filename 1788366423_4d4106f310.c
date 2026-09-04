#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int *data;
    size_t size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = (int*)malloc(ARRAY_SIZE * sizeof(int));
        instance.size = ARRAY_SIZE;
        srand(time(NULL));
        for (size_t i = 0; i < instance.size; ++i) {
            instance.data[i] = rand() % 100;
        }
        initialized = 1;
    }
    return &instance;
}

// Strategy Design Pattern
typedef void (*SortStrategy)(int*, size_t);

void bubbleSort(int* arr, size_t size) {
    for (size_t i = 0; i < size - 1; ++i) {
        for (size_t j = 0; j < size - i - 1; ++j) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void quickSort(int* arr, size_t size) {
    if (size <= 1) return;
    int pivot = arr[size / 2];
    int i = -1, j = size;
    while (1) {
        do ++i; while (arr[i] < pivot);
        do --j; while (arr[j] > pivot);
        if (i >= j) break;
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
    quickSort(arr, j);
    quickSort(arr + j + 1, size - j - 1);
}

int main() {
    Singleton* singleton = getInstance();
    int* data = singleton->data;
    size_t size = singleton->size;

    printf("Original Array:\n");
    for (size_t i = 0; i < size; ++i) {
        printf("%d ", data[i]);
    }
    printf("\n");

    SortStrategy strategy = quickSort;
    strategy(data, size);

    printf("Sorted Array:\n");
    for (size_t i = 0; i < size; ++i) {
        printf("%d ", data[i]);
    }
    printf("\n");

    free(data);
    return 0;
}