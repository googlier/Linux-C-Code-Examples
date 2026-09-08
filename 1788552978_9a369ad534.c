#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    void (*create)();
} Factory;

void createSingletonInstance() {
    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);
}

Factory* getFactory() {
    static Factory* factory = NULL;
    if (factory == NULL) {
        factory = (Factory*)malloc(sizeof(Factory));
        factory->create = createSingletonInstance;
    }
    return factory;
}

int main() {
    srand(time(NULL));
    Factory* factory = getFactory();
    factory->create();
    factory->create();
    return 0;
}