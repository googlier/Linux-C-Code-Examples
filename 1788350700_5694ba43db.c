#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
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

// Factory Design Pattern
typedef struct {
    Singleton* (*createSingleton)();
} Factory;

Factory factory = {getInstance};

int main() {
    srand(time(NULL));
    Singleton* instance1 = factory.createSingleton();
    Singleton* instance2 = factory.createSingleton();

    printf("Data from instance1: %d\n", instance1->data);
    printf("Data from instance2: %d\n", instance2->data);

    if (instance1 == instance2) {
        printf("Both instances are the same\n");
    } else {
        printf("Both instances are different\n");
    }

    free(instance1);
    free(instance2);

    return 0;
}