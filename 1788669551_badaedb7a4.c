#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* SingletonGetInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL && instanceCount < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instanceCount++;
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    void (*createInstance)();
} Factory;

void createSingletonInstance() {
    Singleton* singleton = SingletonGetInstance();
    printf("Singleton Value: %d\n", singleton->value);
}

Factory factories[1] = { {createSingletonInstance} };

int main() {
    srand(time(0));
    factories[0].createInstance();
    return 0;
}