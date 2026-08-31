#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int *data;
    size_t size;
    int (*add)(int, int);
    int (*get)(int);
} DataContainer;

DataContainer* DataContainer_init() {
    DataContainer *container = (DataContainer*)malloc(sizeof(DataContainer));
    container->data = (int*)malloc(ARRAY_SIZE * sizeof(int));
    container->size = 0;
    container->add = DataContainer_add;
    container->get = DataContainer_get;
    return container;
}

int DataContainer_add(DataContainer *container, int value) {
    if (container->size >= ARRAY_SIZE) {
        fprintf(stderr, "Array is full\n");
        return -1;
    }
    container->data[container->size++] = value;
    return 0;
}

int DataContainer_get(DataContainer *container, int index) {
    if (index < 0 || index >= container->size) {
        fprintf(stderr, "Index out of bounds\n");
        return -1;
    }
    return container->data[index];
}

void DataContainer_free(DataContainer *container) {
    free(container->data);
    free(container);
}

int main() {
    srand(time(NULL));
    DataContainer *container = DataContainer_init();

    for (int i = 0; i < ARRAY_SIZE; i++) {
        int random_value = rand() % 100;
        container->add(container, random_value);
    }

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("Value at index %d: %d\n", i, container->get(container, i));
    }

    DataContainer_free(container);
    return 0;
}