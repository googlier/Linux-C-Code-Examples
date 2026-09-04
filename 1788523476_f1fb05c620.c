#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int *data;
    size_t size;
} DataContainer;

DataContainer* instance = NULL;

DataContainer* getInstance() {
    if (instance == NULL) {
        instance = (DataContainer*)malloc(sizeof(DataContainer));
        instance->data = NULL;
        instance->size = 0;
    }
    return instance;
}

void addData(int value) {
    DataContainer* container = getInstance();
    container->data = realloc(container->data, (container->size + 1) * sizeof(int));
    container->data[container->size++] = value;
}

int fetchData(size_t index) {
    DataContainer* container = getInstance();
    if (index >= container->size) {
        return -1; // Invalid index
    }
    return container->data[index];
}

void freeInstance() {
    if (instance != NULL) {
        free(instance->data);
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        addData(rand() % 100);
    }

    printf("Data: ");
    for (int i = 0; i < 10; i++) {
        printf("%d ", fetchData(i));
    }
    printf("\n");

    freeInstance();
    return 0;
}