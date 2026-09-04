#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instanceCount = 0;

    if (instanceCount < MAX_INSTANCE) {
        instance.value = rand() % 100;
        instanceCount++;
    }

    return &instance;
}

int main() {
    srand(time(0));

    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);

    return 0;
}