#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int instanceCount;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instanceCount < MAX_INSTANCES) {
        instance.data = rand();
        instance.instanceCount++;
        return &instance;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();

    if (instance1 != NULL && instance2 != NULL) {
        printf("Instance 1 data: %d\n", instance1->data);
        printf("Instance 2 data: %d\n", instance2->data);
    } else {
        printf("Only one instance can be created\n");
    }

    return 0;
}