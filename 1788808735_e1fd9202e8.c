#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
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
    srand(time(NULL));
    int randomNumber = rand() % 100;

    Singleton* singleton = getInstance();
    if (singleton != NULL) {
        singleton->data = randomNumber;
        printf("Singleton instance created with data: %d\n", singleton->data);
    } else {
        printf("Failed to create Singleton instance\n");
    }

    return 0;
}