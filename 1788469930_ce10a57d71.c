#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Factory {
    void* (*create)(int);
} Factory;

void* createSingleton(int value) {
    return (void*)getInstance(value);
}

Factory* createFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->create = createSingleton;
    return factory;
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;

    Factory* factory = createFactory();
    void* singletonInstance = factory->create(randomValue);

    Singleton* singleton = (Singleton*)singletonInstance;
    printf("Singleton Value: %d\n", singleton->value);

    free(factory);
    free(singletonInstance);
    return 0;
}