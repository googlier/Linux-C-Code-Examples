#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
typedef struct {
    int data;
    int count;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instances[MAX_INSTANCES];
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES) {
        instances[instanceCount].data = value;
        instances[instanceCount].count = 1;
        instanceCount++;
    } else {
        instances[0].count++;
    }
    return &instances[0];
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    Singleton* instance = getInstance(randomValue);
    printf("Random Value: %d\nInstance Count: %d\n", instance->data, instance->count);
    return 0;
}