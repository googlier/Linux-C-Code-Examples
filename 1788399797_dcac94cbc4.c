#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int id;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instanceCount = 0;

    if (instanceCount < MAX_INSTANCE) {
        instance.id = rand() % 100;
        instanceCount++;
        return &instance;
    } else {
        return NULL;
    }
}

int main() {
    srand(time(0));
    
    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();

    if (instance1 == instance2) {
        printf("Singleton pattern works! Both instances have the same ID: %d\n", instance1->id);
    } else {
        printf("Singleton pattern failed! Instance IDs are different.\n");
    }

    return 0;
}