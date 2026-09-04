#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_OBJECTS] = {0};
    static int index = 0;
    if (index >= MAX_OBJECTS) return NULL;
    instances[index].count++;
    return &instances[index];
}

void releaseInstance(Singleton* instance) {
    if (instance) {
        instance->count--;
        if (instance->count <= 0) {
            memset(instance, 0, sizeof(Singleton));
        }
    }
}

int main() {
    srand(time(NULL));
    int numObjects = rand() % MAX_OBJECTS + 1;

    Singleton* instances[numObjects];
    for (int i = 0; i < numObjects; i++) {
        instances[i] = getInstance();
        if (instances[i]) {
            instances[i]->data = rand() % 100;
            printf("Object %d: Data = %d\n", i, instances[i]->data);
        } else {
            printf("Failed to create object %d\n", i);
        }
    }

    for (int i = 0; i < numObjects; i++) {
        releaseInstance(instances[i]);
    }

    return 0;
}