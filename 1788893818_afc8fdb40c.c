#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand();
    }
    return instance;
}

// Factory Pattern
typedef int (*FactoryFunc)();

typedef struct {
    FactoryFunc create;
} Factory;

Factory* createFactory(FactoryFunc func) {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->create = func;
    return factory;
}

// Abstract Factory Pattern
typedef struct {
    void (*createProductA)();
    void (*createProductB)();
} AbstractFactory;

void createProductAImpl() {
    printf("Product A created\n");
}

void createProductBImpl() {
    printf("Product B created\n");
}

AbstractFactory* createConcreteFactory() {
    AbstractFactory* factory = (AbstractFactory*)malloc(sizeof(AbstractFactory));
    factory->createProductA = createProductAImpl;
    factory->createProductB = createProductBImpl;
    return factory;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    int* singletonInstance = getInstance();
    printf("Singleton Instance Value: %d\n", *singletonInstance);

    // Factory Pattern Usage
    Factory* factory = createFactory(getInstance);
    int* factoryInstance = factory->create();
    printf("Factory Instance Value: %d\n", *factoryInstance);

    // Abstract Factory Pattern Usage
    AbstractFactory* abstractFactory = createConcreteFactory();
    abstractFactory->createProductA();
    abstractFactory->createProductB();

    free(instance);
    free(factory);
    free(abstractFactory);

    return 0;
}