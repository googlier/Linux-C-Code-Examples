#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Creator {
    virtual Singleton* factoryMethod() = 0;
} Creator;

typedef struct ConcreteCreator : Creator {
    Singleton* factoryMethod() override {
        return getInstance();
    }
} ConcreteCreator;

int main() {
    srand(time(0));
    Creator* creator = new ConcreteCreator();
    Singleton* singleton = creator->factoryMethod();
    printf("Singleton value: %d\n", singleton->value);
    delete creator;
    return 0;
}