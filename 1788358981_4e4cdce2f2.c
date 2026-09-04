#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int count;
} DataContainer;

DataContainer* getInstance() {
    static DataContainer* instance = NULL;
    if (instance == NULL) {
        instance = (DataContainer*)malloc(sizeof(DataContainer));
        instance->count = 0;
    }
    return instance;
}

void addData(int value) {
    DataContainer* container = getInstance();
    if (container->count < MAX_SIZE) {
        container->data[container->count] = value;
        container->count++;
    }
}

int getData(int index) {
    DataContainer* container = getInstance();
    if (index >= 0 && index < container->count) {
        return container->data[index];
    }
    return -1;
}

int main() {
    srand(time(NULL));
    int value = rand() % 100;

    addData(value);

    printf("Added value: %d\n", value);
    printf("Retrieved value: %d\n", getData(0));

    return 0;
}