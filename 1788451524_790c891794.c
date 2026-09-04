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
    void (*create)();
} Factory;

void createSingleton() {
    Singleton* instance = getInstance();
    printf("Singleton Data: %d\n", instance->data);
}

Factory* getFactory() {
    static Factory* factory = NULL;
    if (factory == NULL) {
        factory = (Factory*)malloc(sizeof(Factory));
        factory->create = createSingleton;
    }
    return factory;
}

int main() {
    srand(time(NULL));
    Factory* factory = getFactory();
    factory->create();
    return 0;
}