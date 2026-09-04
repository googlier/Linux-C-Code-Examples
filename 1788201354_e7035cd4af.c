#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int instanceCount;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instanceCount < MAX_INSTANCE) {
        instance.instanceCount++;
        return &instance;
    }
    return NULL;
}

int main() {
    srand(time(0));
    Singleton* instance = getInstance();
    if (instance) {
        printf("Singleton instance created\n");
    } else {
        printf("Failed to create Singleton instance\n");
    }
    return 0;
}