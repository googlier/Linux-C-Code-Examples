#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->value = value;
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

Product* ConcreteProduct(void) {
    Product *product = (Product*) malloc(sizeof(Product));
    product->use = (void*) puts("Using Concrete Product");
    return product;
}

Creator* ConcreteCreator(void) {
    Creator *creator = (Creator*) malloc(sizeof(Creator));
    creator->factoryMethod = ConcreteProduct;
    return creator;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void StrategyA(int value) {
    printf("Strategy A: %d\n", value);
}

void StrategyB(int value) {
    printf("Strategy B: %d\n", value);
}

Strategy* CreateStrategyA(void) {
    Strategy *strategy = (Strategy*) malloc(sizeof(Strategy));
    strategy->execute = StrategyA;
    return strategy;
}

Strategy* CreateStrategyB(void) {
    Strategy *strategy = (Strategy*) malloc(sizeof(Strategy));
    strategy->execute = StrategyB;
    return strategy;
}

int main() {
    Singleton* singleton = getInstance(42);
    printf("Singleton Value: %d\n", singleton->value);

    Creator* creator = ConcreteCreator();
    Product* product = creator->factoryMethod();
    product->use();

    Strategy* strategy = CreateStrategyA();
    strategy->execute(10);

    strategy = CreateStrategyB();
    strategy->execute(20);

    free(singleton);
    free(creator);
    free(product);
    free(strategy);

    return 0;
}