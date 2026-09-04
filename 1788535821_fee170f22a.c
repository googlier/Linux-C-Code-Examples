#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory design pattern
typedef struct Factory {
    Singleton* (*createInstance)();
} Factory;

Factory* getFactory() {
    static Factory *factory = NULL;
    if (factory == NULL) {
        factory = (Factory*)malloc(sizeof(Factory));
        factory->createInstance = getInstance;
    }
    return factory;
}

int main() {
    srand(time(NULL));
    Factory* factory = getFactory();
    Singleton* instance1 = factory->createInstance();
    Singleton* instance2 = factory->createInstance();

    printf("Value of instance1: %d\n", instance1->value);
    printf("Value of instance2: %d\n", instance2->value);

    if (instance1 == instance2) {
        printf("Both instances are the same\n");
    } else {
        printf("Both instances are different\n");
    }

    return 0;
}