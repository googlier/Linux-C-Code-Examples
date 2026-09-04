#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    int (*createInstance)();
} Factory;

Factory* createFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->createInstance = getInstance;
    return factory;
}

int main() {
    srand(time(NULL));

    Factory* factory = createFactory();
    Singleton* instance1 = factory->createInstance();
    Singleton* instance2 = factory->createInstance();

    printf("Instance1 data: %d\n", instance1->data);
    printf("Instance2 data: %d\n", instance2->data);

    free(factory);
    free(instance1);
    free(instance2);

    return 0;
}