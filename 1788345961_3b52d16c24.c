#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Product {
    void (*use)(void);
} Product;

typedef struct Creator {
    Product* (*factoryMethod)(void);
} Creator;

Product* createProductA(void) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->use = NULL;
    return product;
}

Product* createProductB(void) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->use = NULL;
    return product;
}

Creator* createCreatorA(void) {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    creator->factoryMethod = createProductA;
    return creator;
}

Creator* createCreatorB(void) {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    creator->factoryMethod = createProductB;
    return creator;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Executing strategy A with data: %d\n", data);
}

void strategyB(int data) {
    printf("Executing strategy B with data: %d\n", data);
}

Strategy* getStrategy(int choice) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    if (choice == 1) {
        strategy->execute = strategyA;
    } else {
        strategy->execute = strategyB;
    }
    return strategy;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance(42);
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Method Pattern Usage
    Creator* creator = (rand() % 2 == 0) ? createCreatorA() : createCreatorB();
    Product* product = creator->factoryMethod();
    product->use = NULL;

    // Strategy Pattern Usage
    Strategy* strategy = getStrategy(rand() % 2 + 1);
    strategy->execute(100);

    return 0;
}