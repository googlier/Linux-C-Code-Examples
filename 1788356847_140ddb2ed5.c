#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int *data;
    int size;
} DataHolder;

DataHolder *instance = NULL;

DataHolder* getInstance() {
    if (instance == NULL) {
        instance = (DataHolder*) malloc(sizeof(DataHolder));
        instance->data = (int*) malloc(ARRAY_SIZE * sizeof(int));
        instance->size = ARRAY_SIZE;
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance->data[i] = rand() % 100;
        }
    }
    return instance;
}

void destroyInstance() {
    if (instance != NULL) {
        free(instance->data);
        free(instance);
        instance = NULL;
    }
}

// Strategy Design Pattern
typedef struct {
    void (*sort)(int*, int);
} SortStrategy;

void bubbleSort(int* arr, int size) {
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

void quickSort(int* arr, int low, int high) {
    if (low < high) {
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
        int temp = arr[i + 1];
        arr[i + 1] = arr[high];
        arr[high] = temp;
        int pi = i + 1;
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void applySort(SortStrategy* strategy, int* arr, int size) {
    strategy->sort(arr, size);
}

int main() {
    SortStrategy* strategy = (SortStrategy*) malloc(sizeof(SortStrategy));
    strategy->sort = bubbleSort;

    DataHolder* dataHolder = getInstance();
    int* data = dataHolder->data;
    int size = dataHolder->size;

    applySort(strategy, data, size);

    printf("Sorted data: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");

    destroyInstance();

    free(strategy);

    return 0;
}