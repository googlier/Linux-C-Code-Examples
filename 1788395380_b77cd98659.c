#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int *data;
    int size;
} DataContainer;

DataContainer* DataContainer getInstance() {
    static DataContainer *instance = NULL;
    if (instance == NULL) {
        instance = (DataContainer*)malloc(sizeof(DataContainer));
        instance->data = (int*)malloc(MAX_OBJECTS * sizeof(int));
        instance->size = 0;
    }
    return instance;
}

void setData(DataContainer* container, int index, int value) {
    if (index >= 0 && index < MAX_OBJECTS) {
        container->data[index] = value;
        container->size = index + 1;
    }
}

int getData(DataContainer* container, int index) {
    if (index >= 0 && index < container->size) {
        return container->data[index];
    }
    return -1;
}

void freeInstance(DataContainer* container) {
    if (container) {
        free(container->data);
        free(container);
    }
}

// Problem: Generate a list of random integers, sort them using bubble sort, and find the k-th largest element

int main() {
    srand(time(0));
    DataContainer* container = getInstance();
    int n = 10;
    int k = 3;

    for (int i = 0; i < n; i++) {
        setData(container, i, rand() % 100);
    }

    // Bubble Sort
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (getData(container, j) < getData(container, j + 1)) {
                int temp = getData(container, j);
                setData(container, j, getData(container, j + 1));
                setData(container, j + 1, temp);
            }
        }
    }

    int kthLargest = getData(container, k - 1);
    printf("The %d-th largest element is: %d\n", k, kthLargest);

    freeInstance(container);
    return 0;
}