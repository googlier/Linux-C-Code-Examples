#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void setValue(Singleton* instance, int value) {
    instance->value = value;
}

int getValue(Singleton* instance) {
    return instance->value;
}

// Factory Design Pattern
typedef struct {
    void (*operation)();
} Factory;

void operation1() {
    printf("Operation 1\n");
}

void operation2() {
    printf("Operation 2\n");
}

Factory* createFactory(int type) {
    Factory* factory = malloc(sizeof(Factory));
    if (type == 1) {
        factory->operation = operation1;
    } else {
        factory->operation = operation2;
    }
    return factory;
}

int main() {
    srand(time(NULL));

    // Singleton Example
    Singleton* singleton = getInstance();
    setValue(singleton, 42);
    printf("Singleton Value: %d\n", getValue(singleton));

    // Factory Example
    int factoryType = rand() % 2 + 1;
    Factory* factory = createFactory(factoryType);
    factory->operation();

    free(factory);

    return 0;
}