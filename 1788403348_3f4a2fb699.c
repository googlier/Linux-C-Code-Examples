#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton* instance = NULL;
    static int instanceCount = 0;

    if (instance == NULL && instanceCount < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instanceCount++;
    }

    return instance;
}

int main() {
    srand(time(0));

    Singleton* instance1 = getSingletonInstance();
    Singleton* instance2 = getSingletonInstance();

    printf("Instance 1 value: %d\n", instance1->value);
    printf("Instance 2 value: %d\n", instance2->value);

    if (instance1 == instance2) {
        printf("Singleton pattern enforced!\n");
    } else {
        printf("Singleton pattern violated!\n");
    }

    free(instance1);
    free(instance2);

    return 0;
}