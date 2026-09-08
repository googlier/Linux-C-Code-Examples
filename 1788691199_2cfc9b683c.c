#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCE) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instanceCount++;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();

    printf("Data in instance1: %d\n", instance1->data);
    printf("Data in instance2: %d\n", instance2->data);

    if (instance1 == instance2) {
        printf("Both instances are the same\n");
    } else {
        printf("Both instances are different\n");
    }

    free(instance1);
    return 0;
}