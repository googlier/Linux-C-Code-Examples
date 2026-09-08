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
    getInstance();
}

Factory* getFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->create = createSingleton;
    return factory;
}

int main() {
    srand(time(0));

    Factory* factory = getFactory();
    factory->create();

    Singleton* instance = getInstance();
    printf("Random data from singleton: %d\n", instance->data);

    free(factory);
    free(instance);

    return 0;
}