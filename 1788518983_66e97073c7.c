#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int *instances[MAX_INSTANCES];
    int count;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
        instance->count = 0;
    }
    return instance;
}

void addInstance(Singleton* instance, int value) {
    if (instance->count < MAX_INSTANCES) {
        instance->instances[instance->count++] = (int*)malloc(sizeof(int));
        *(instance->instances[instance->count - 1]) = value;
    }
}

void displayInstances(Singleton* instance) {
    for (int i = 0; i < instance->count; i++) {
        printf("Instance %d: %d\n", i, *(instance->instances[i]));
    }
}

int main() {
    srand(time(NULL));
    int value = rand() % 100;
    Singleton* instance = getInstance(value);
    addInstance(instance, value + 10);
    addInstance(instance, value + 20);
    displayInstances(instance);
    return 0;
}