#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    void (*createInstance)(int data);
} Factory;

void createSingletonInstance(int data) {
    getInstance(data);
}

Factory* createFactory() {
    Factory *factory = (Factory*)malloc(sizeof(Factory));
    factory->createInstance = createSingletonInstance;
    return factory;
}

int main() {
    srand(time(NULL));

    Factory *factory = createFactory();
    int randomData = rand() % 100;

    factory->createInstance(randomData);
    factory->createInstance(randomData); // Should return the same instance

    Singleton *instance = getInstance(randomData);
    printf("Singleton data: %d\n", instance->data);

    free(factory);
    free(instance);

    return 0;
}