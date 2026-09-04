#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Method Design Pattern
typedef struct Product {
    void (*use)(void);
} Product;

typedef struct Creator {
    Product* (*factoryMethod)(void);
} Creator;

Product* ConcreteProduct1() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->use = []() {
        printf("Using Product 1\n");
    };
    return product;
}

Product* ConcreteProduct2() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->use = []() {
        printf("Using Product 2\n");
    };
    return product;
}

Creator* ConcreteCreator1() {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    creator->factoryMethod = ConcreteProduct1;
    return creator;
}

Creator* ConcreteCreator2() {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    creator->factoryMethod = ConcreteProduct2;
    return creator;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    singleton->value = 42;
    printf("Singleton Value: %d\n", singleton->value);

    // Factory Method Pattern Usage
    Creator* creator = (rand() % 2) ? ConcreteCreator1() : ConcreteCreator2();
    Product* product = creator->factoryMethod();
    product->use();

    return 0;
}