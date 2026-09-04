#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    Singleton* (*createInstance)()();
} Factory;

Factory* createFactory() {
    Factory* factory = malloc(sizeof(Factory));
    factory->createInstance = getInstance;
    return factory;
}

int main() {
    srand(time(NULL));
    Factory* factory = createFactory();
    Singleton* instance = factory->createInstance();
    instance->data = rand() % 100;
    printf("Random data: %d\n", instance->data);
    free(factory);
    return 0;
}