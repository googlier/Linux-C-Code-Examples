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
    void (*createInstance)();
} Factory;

void createSingletonInstance() {
    printf("Creating Singleton Instance\n");
    getInstance();
}

Factory factory = { createSingletonInstance };

int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();
    printf("Singleton Data: %d\n", instance->data);

    factory.createInstance();

    return 0;
}