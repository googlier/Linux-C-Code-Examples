#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = NULL;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Factory {
    Singleton* (*createInstance)();
} Factory;

Factory* getFactory() {
    static Factory* factory = NULL;
    if (factory == NULL) {
        factory = (Factory*)malloc(sizeof(Factory));
        factory->createInstance = getInstance;
    }
    return factory;
}

int main() {
    srand(time(NULL));
    Factory* factory = getFactory();
    Singleton* singleton = factory->createInstance();
    printf("Data: %d\n", singleton->data);
    return 0;
}