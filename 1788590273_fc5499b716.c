#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Singleton Design Pattern
typedef struct {
    int *data;
    int size;
    int capacity;
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {NULL, 0, 0};
    if (instance.data == NULL) {
        instance.capacity = MAX_SIZE;
        instance.data = (int*)malloc(instance.capacity * sizeof(int));
        instance.size = 0;
        srand(time(NULL));
        for (int i = 0; i < instance.capacity; i++) {
            instance.data[i] = rand() % 100;
        }
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*sort)(int*, int);
} SortStrategy;

void bubbleSort(int *arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void quickSort(int *arr, int low, int high) {
    if (low < high) {
        int pi = low + rand() % (high - low + 1);
        int temp = arr[pi];
        arr[pi] = arr[high];
        arr[high] = temp;

        int i = low - 1;
        for (int j = low; j <= high - 1; j++) {
            if (arr[j] < arr[high]) {
                i++;
                temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
        temp = arr[i + 1];
        arr[i + 1] = arr[high];
        arr[high] = temp;

        int pi1 = i + 1;
        quickSort(arr, low, pi1 - 1);
        quickSort(arr, pi1 + 1, high);
    }
}

// Context
void context(SortStrategy *strategy, int *arr, int size) {
    strategy->sort(arr, size);
}

int main() {
    Singleton *singleton = getInstance();
    int *data = singleton->data;
    int size = singleton->size;

    SortStrategy *strategy = (SortStrategy*)malloc(sizeof(SortStrategy));
    strategy->sort = quickSort;

    context(strategy, data, size);

    for (int i = 0; i < size; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");

    free(strategy);
    free(singleton->data);
    return 0;
}