#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int instanceCount = 0;

    if (instanceCount < MAX_INSTANCES) {
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            if (instance != NULL) {
                instance->data = 0;
                instance->count = 1;
            }
        } else {
            instance->count++;
        }
        instanceCount++;
    }
    return instance;
}

void setData(Singleton* instance, int value) {
    if (instance != NULL) {
        instance->data = value;
    }
}

int getData(Singleton* instance) {
    if (instance != NULL) {
        return instance->data;
    }
    return -1;
}

void freeInstance() {
    static Singleton* instance = getInstance();
    if (instance != NULL) {
        free(instance);
        instance = NULL;
        getInstance(); // Reinitialize instance count
    }
}

int main() {
    srand(time(NULL));

    Singleton* instance = getInstance();
    setData(instance, rand() % 100);

    printf("Data: %d\n", getData(instance));

    freeInstance();

    return 0;
}