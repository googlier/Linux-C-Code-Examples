#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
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

// Factory Pattern
typedef struct {
    Singleton* (*createInstance)();
} Factory;

Factory* getFactoryInstance() {
    static Factory* factory = NULL;
    if (factory == NULL) {
        factory = (Factory*)malloc(sizeof(Factory));
        factory->createInstance = getInstance;
    }
    return factory;
}

int main() {
    srand(time(NULL));
    Factory* factory = getFactoryInstance();
    Singleton* singleton = factory->createInstance();
    printf("Random Data: %d\n", singleton->data);
    return 0;
}