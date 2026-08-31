#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_INSTANCES 1
typedef struct Singleton {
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
    srand(time(NULL));
    Singleton* instance = getInstance();
    printf("Singleton Data: %d\n", instance->data);
    return 0;
}