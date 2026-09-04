#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES) {
        instance.data = rand() % 100;
        instanceCount++;
        return &instance;
    } else {
        return NULL;
    }
}

// Problem: Generate a random number and store it in a singleton instance
int main() {
    srand(time(NULL));
    Singleton* singletonInstance = getInstance();
    if (singletonInstance != NULL) {
        printf("Singleton Data: %d\n", singletonInstance->data);
    } else {
        printf("Cannot create more than one instance\n");
    }
    return 0;
}