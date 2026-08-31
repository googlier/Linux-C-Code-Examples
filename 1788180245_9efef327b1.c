#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

void freeInstance(Singleton* instance) {
    free(instance);
}

int main() {
    srand(time(NULL));

    Singleton* instance1 = getInstance();
    printf("Data in instance1: %d\n", instance1->data);

    Singleton* instance2 = getInstance();
    printf("Data in instance2: %d\n", instance2->data);

    if (instance1 == instance2) {
        printf("Both instances are the same\n");
    } else {
        printf("Instances are different\n");
    }

    freeInstance(instance1);
    freeInstance(instance2);

    return 0;
}