#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
    int instanceCount;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton instance;
    if (instance.instanceCount < MAX_INSTANCE) {
        instance.data = data;
        instance.instanceCount++;
    }
    return &instance;
}

int main() {
    srand(time(0));
    int randomData = rand() % 100;
    Singleton* instance = getInstance(randomData);
    printf("Singleton Data: %d\n", instance->data);
    return 0;
}