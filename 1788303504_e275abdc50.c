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
    void (*create)(int);
} Factory;

void createObject(int value) {
    getInstance()->data = value;
}

Factory* getFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->create = createObject;
    return factory;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    Factory* factory = getFactory();
    factory->create(randomValue);
    printf("Random value stored in Singleton: %d\n", getInstance()->data);

    free(factory);
    return 0;
}