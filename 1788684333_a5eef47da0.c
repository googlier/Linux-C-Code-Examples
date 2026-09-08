#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_INSTANCES];
    static int instanceCount = 0;

    if (instanceCount < MAX_INSTANCES) {
        instances[instanceCount].data = rand() % 100;
        instanceCount++;
    }

    return instances;
}

int main() {
    srand(time(0));

    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();

    printf("Data in instance1: %d\n", instance1->data);
    printf("Data in instance2: %d\n", instance2->data);

    return 0;
}