#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*create)();
} Factory;

typedef struct {
    void (*create)();
} ConcreteFactory;

void createProductA() {
    printf("Product A created\n");
}

void createProductB() {
    printf("Product B created\n");
}

void ConcreteFactory_create(Factory* factory) {
    ConcreteFactory* cFactory = (ConcreteFactory*)factory;
    if (rand() % 2 == 0) {
        cFactory->create = createProductA;
    } else {
        cFactory->create = createProductB;
    }
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Factory Method Pattern Usage
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    ConcreteFactory_create(factory);
    ((ConcreteFactory*)factory)->create();

    free(factory);
    free(singleton);

    return 0;
}