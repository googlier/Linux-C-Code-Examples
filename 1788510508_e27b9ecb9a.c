#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int instanceCount = 0;

    if (instance == NULL && instanceCount < MAX_INSTANCE) {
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

    printf("Instance 1 data: %d\n", instance1->data);
    printf("Instance 2 data: %d\n", instance2->data);

    if (instance1 == instance2) {
        printf("Both instances are the same\n");
    } else {
        printf("Different instances\n");
    }

    return 0;
}