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

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value * 2);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value * 3);
}

Strategy strategies[2] = {strategyA, strategyB};

// Factory Method Pattern
typedef struct Product {
    void (*use)(int);
} Product;

typedef Product* (*FactoryMethod)(int);

Product* createProductA(int value) {
    Product* product = (Product*) malloc(sizeof(Product));
    product->use = (void (*)(int)) strategyA;
    return product;
}

Product* createProductB(int value) {
    Product* product = (Product*) malloc(sizeof(Product));
    product->use = (void (*)(int)) strategyB;
    return product;
}

FactoryMethod factoryMethods[2] = {createProductA, createProductB};

int main() {
    Singleton *singleton = getInstance(10);
    printf("Singleton Value: %d\n", singleton->value);

    int choice = rand() % 2;
    Strategy *strategy = &strategies[choice];
    strategy->execute(singleton->value);

    Product *product = factoryMethods[choice](singleton->value);
    product->use(singleton->value);

    free(singleton);
    free(product);

    return 0;
}