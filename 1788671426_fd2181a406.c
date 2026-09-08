#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_INSTANCES] = {0};
    static int instanceCount = 0;

    if (instanceCount < MAX_INSTANCES) {
        instanceCount++;
        instances[instanceCount - 1].data = rand() % 100;
        return &instances[instanceCount - 1];
    }

    return NULL;
}

void printData(Singleton* instance) {
    if (instance != NULL) {
        printf("Data: %d\n", instance->data);
    } else {
        printf("No instance available\n");
    }
}

int main() {
    srand(time(NULL));

    Singleton* instance = getInstance();
    printData(instance);

    return 0;
}