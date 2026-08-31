#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance(void);
void SingletonDestroyInstance(void);

typedef struct {
    int* data;
    size_t size;
} DataContainer;

DataContainer* DataContainerCreate(size_t size);
void DataContainerDestroy(DataContainer* container);
void DataContainerSet(DataContainer* container, size_t index, int value);
int DataContainerGet(DataContainer* container, size_t index);

DataContainer* SingletonGetInstance(void) {
    static DataContainer* instance = NULL;
    if (instance == NULL) {
        instance = DataContainerCreate(10);
    }
    return instance;
}

void SingletonDestroyInstance(void) {
    DataContainer* instance = SingletonGetInstance();
    DataContainerDestroy(instance);
    instance = NULL;
}

DataContainer* DataContainerCreate(size_t size) {
    DataContainer* container = (DataContainer*)malloc(sizeof(DataContainer));
    container->data = (int*)malloc(size * sizeof(int));
    container->size = size;
    for (size_t i = 0; i < size; i++) {
        container->data[i] = rand() % 100;
    }
    return container;
}

void DataContainerDestroy(DataContainer* container) {
    free(container->data);
    free(container);
}

void DataContainerSet(DataContainer* container, size_t index, int value) {
    if (index < container->size) {
        container->data[index] = value;
    }
}

int DataContainerGet(DataContainer* container, size_t index) {
    if (index < container->size) {
        return container->data[index];
    }
    return -1;
}

int main() {
    srand(time(NULL));
    DataContainer* instance = SingletonGetInstance();
    printf("Random number: %d\n", DataContainerGet(instance, rand() % 10));
    SingletonDestroyInstance();
    return 0;
}