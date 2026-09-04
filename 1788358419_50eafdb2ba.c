#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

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
    int id;
} Product;

typedef struct Creator {
    Product* (*createProduct)();
} Creator;

Product* createProductA() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->id = 1;
    return product;
}

Product* createProductB() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->id = 2;
    return product;
}

Creator creatorA = {createProductA};
Creator creatorB = {createProductB};

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

Strategy strategyAObj = {strategyA};
Strategy strategyBObj = {strategyB};

int main() {
    srand(time(0));
    int randomData = rand() % 100;
    Singleton* singletonInstance = getInstance(randomData);
    printf("Singleton Data: %d\n", singletonInstance->data);

    int randomChoice = rand() % 2;
    Creator* randomCreator;
    if (randomChoice == 0) {
        randomCreator = &creatorA;
    } else {
        randomCreator = &creatorB;
    }

    Product* randomProduct = randomCreator->createProduct();
    printf("Product ID: %d\n", randomProduct->id);
    free(randomProduct);

    int randomStrategy = rand() % 2;
    Strategy randomStrategyObj;
    if (randomStrategy == 0) {
        randomStrategyObj = strategyAObj;
    } else {
        randomStrategyObj = strategyBObj;
    }

    randomStrategyObj.execute();

    return 0;
}