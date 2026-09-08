#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int newData) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = newData;
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*createInstance)(int);
} Factory;

void createSingletonInstance(int newData) {
    getInstance(newData);
}

Factory* getFactory() {
    static Factory* factory = NULL;
    if (factory == NULL) {
        factory = (Factory*)malloc(sizeof(Factory));
        factory->createInstance = createSingletonInstance;
    }
    return factory;
}

int main() {
    srand(time(NULL));
    int data = rand() % 100;

    Factory* factory = getFactory();
    factory->createInstance(data);

    Singleton* singleton = getInstance(0);
    printf("Singleton data: %d\n", singleton->data);

    free(factory);
    free(singleton);

    return 0;
}