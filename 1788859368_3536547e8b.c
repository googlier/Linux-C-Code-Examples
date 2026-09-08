#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

// Singleton Design Pattern
typedef struct {
    int* data;
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = (int*)malloc(ARRAY_SIZE * sizeof(int));
        instance->size = ARRAY_SIZE;
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance->data[i] = rand() % 100;
        }
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*sort)(int* array, int size);
} SortingStrategy;

void bubbleSort(int* array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

void quickSort(int* array, int low, int high) {
    if (low < high) {
        int pi = rand() % (high - low + 1) + low;
        int pivot = array[pi];
        int i = low - 1;
        for (int j = low; j < high; j++) {
            if (array[j] < pivot) {
                i++;
                int temp = array[i];
                array[i] = array[j];
                array[j] = temp;
            }
        }
        int temp = array[i + 1];
        array[i + 1] = array[high];
        array[high] = temp;
        quickSort(array, low, i);
        quickSort(array, i + 2, high);
    }
}

void setStrategy(SortingStrategy* strategy, void (*sortFunction)(int*, int)) {
    strategy->sort = sortFunction;
}

int main() {
    Singleton* singleton = getInstance();
    SortingStrategy strategy;
    setStrategy(&strategy, bubbleSort);
    strategy.sort(singleton->data, singleton->size);
    for (int i = 0; i < singleton->size; i++) {
        printf("%d ", singleton->data[i]);
    }
    printf("\n");
    free(singleton->data);
    free(singleton);
    return 0;
}