#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

#define MAX_INSTANCE 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instanceCount = 0;

    if (instanceCount < MAX_INSTANCE) {
        instanceCount++;
        instance.data = rand() % 100;
    }

    return &instance;
}

int main() {
    srand(time(NULL));

    Singleton* instance = getInstance();
    printf("Singleton data: %d\n", instance->data);

    Singleton* anotherInstance = getInstance();
    printf("Another instance data: %d\n", anotherInstance->data);

    return 0;
}