#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int count;
} Singleton;

Singleton* SingletonGetInstance() {
    static Singleton instance[MAX_INSTANCES] = {0};
    static int instanceCount = 0;
    if (instanceCount >= MAX_INSTANCES) {
        return NULL;
    }
    return &instance[instanceCount++];
}

void SingletonSetData(Singleton* instance, int data) {
    if (instance != NULL) {
        instance->data = data;
        instance->count++;
    }
}

int SingletonGetData(Singleton* instance) {
    if (instance != NULL) {
        return instance->data;
    }
    return -1;
}

int main() {
    Singleton* singleton = SingletonGetInstance();
    if (singleton != NULL) {
        SingletonSetData(singleton, 42);
        printf("Data: %d\n", SingletonGetData(singleton));
    } else {
        printf("Singleton instance limit reached\n");
    }
    return 0;
}