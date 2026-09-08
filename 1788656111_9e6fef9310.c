#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES) {
        instanceCount++;
        instance.value = rand() % 100;
    }
    return &instance;
}

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);
    return 0;
}