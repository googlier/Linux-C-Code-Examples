#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int *data;
    int size;
    int instance_count;
} Singleton;

Singleton *getInstance(int size) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->data = (int *)malloc(size * sizeof(int));
        instance->size = size;
        instance->instance_count = 0;
        srand(time(NULL));
    } else if (instance->instance_count >= MAX_INSTANCES) {
        printf("Cannot create more than %d instances\n", MAX_INSTANCES);
        return NULL;
    }
    instance->instance_count++;
    return instance;
}

void setData(Singleton *instance, int index, int value) {
    if (index < instance->size) {
        instance->data[index] = value;
    }
}

int getData(Singleton *instance, int index) {
    if (index < instance->size) {
        return instance->data[index];
    }
    return -1;
}

void freeSingleton(Singleton *instance) {
    if (instance != NULL) {
        free(instance->data);
        free(instance);
        instance = NULL;
    }
}

int main() {
    Singleton *singleton = getInstance(10);
    if (singleton != NULL) {
        for (int i = 0; i < 10; i++) {
            setData(singleton, i, rand() % 100);
        }
        for (int i = 0; i < 10; i++) {
            printf("Data at index %d: %d\n", i, getData(singleton, i));
        }
        freeSingleton(singleton);
    }
    return 0;
}