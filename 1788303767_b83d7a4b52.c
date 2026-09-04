#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int instanceCount;
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.instanceCount = 0;
        instance.data = rand();
        initialized = 1;
    }

    if (instance.instanceCount >= MAX_INSTANCES) {
        return NULL;
    }

    instance.instanceCount++;
    return &instance;
}

void resetInstance(Singleton* instance) {
    instance->instanceCount--;
    if (instance->instanceCount == 0) {
        srand(time(NULL));
    }
}

int main() {
    srand(time(NULL));
    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();

    if (instance1 != NULL && instance2 != NULL) {
        printf("Instance 1 data: %d\n", instance1->data);
        printf("Instance 2 data: %d\n", instance2->data);
    } else {
        printf("Failed to create instances\n");
    }

    if (instance1 != NULL) {
        resetInstance(instance1);
    }

    if (instance2 != NULL) {
        resetInstance(instance2);
    }

    return 0;
}