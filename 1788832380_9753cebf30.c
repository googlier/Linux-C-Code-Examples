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
    Singleton* (*create)();
} Factory;

Factory* createFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->create = getInstance;
    return factory;
}

int main() {
    srand(time(0));

    Factory* factory = createFactory();
    Singleton* instance1 = factory->create();
    Singleton* instance2 = factory->create();

    instance1->data = rand() % 100;
    instance2->data = instance1->data;

    printf("Instance 1 data: %d\n", instance1->data);
    printf("Instance 2 data: %d\n", instance2->data);

    free(factory);

    return 0;
}