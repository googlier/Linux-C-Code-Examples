#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100; // Random value between 0 and 99
    }
    return instance;
}

// Factory design pattern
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
    srand(time(0));

    Factory* factory = getFactory();
    Singleton* instance = factory->createInstance();

    printf("Random value: %d\n", instance->value);

    free(instance);
    free(factory);

    return 0;
}