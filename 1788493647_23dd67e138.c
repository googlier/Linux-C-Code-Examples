#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCE 1

typedef struct {
    int *data;
    int size;
    int count;
} Singleton;

Singleton *singletonInstance = NULL;

Singleton* getInstance() {
    if (singletonInstance == NULL) {
        singletonInstance = (Singleton*)malloc(sizeof(Singleton));
        singletonInstance->data = (int*)malloc(MAX_INSTANCE * sizeof(int));
        singletonInstance->size = MAX_INSTANCE;
        singletonInstance->count = 0;
        srand(time(0));
    }
    return singletonInstance;
}

int addData(int value) {
    if (singletonInstance->count < singletonInstance->size) {
        singletonInstance->data[singletonInstance->count++] = value;
        return 1;
    }
    return 0;
}

int getData(int index) {
    if (index >= 0 && index < singletonInstance->count) {
        return singletonInstance->data[index];
    }
    return -1;
}

void freeSingleton() {
    if (singletonInstance != NULL) {
        free(singletonInstance->data);
        free(singletonInstance);
        singletonInstance = NULL;
    }
}

int main() {
    Singleton *singleton = getInstance();
    addData(10);
    addData(20);
    printf("Data at index 0: %d\n", getData(0));
    printf("Data at index 1: %d\n", getData(1));
    printf("Data at index 2: %d\n", getData(2));
    freeSingleton();
    return 0;
}