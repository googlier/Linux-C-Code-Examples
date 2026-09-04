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
    int (*create)();
} Factory;

Factory* createFactory(int (*createFunc)()) {
    Factory* factory = malloc(sizeof(Factory));
    factory->create = createFunc;
    return factory;
}

int createSingleton() {
    getInstance()->data = rand() % 100;
    return getInstance()->data;
}

int main() {
    srand(time(0));
    Factory* factory = createFactory(createSingleton);
    int result = factory->create();
    printf("Singleton Data: %d\n", result);
    free(factory);
    return 0;
}