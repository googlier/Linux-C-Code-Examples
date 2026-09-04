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
    getInstance();
}

Factory factory = {createSingletonInstance};

int main() {
    srand(time(NULL));
    factory.createInstance();
    Singleton* instance = getInstance();
    printf("Singleton data: %d\n", instance->data);
    return 0;
}