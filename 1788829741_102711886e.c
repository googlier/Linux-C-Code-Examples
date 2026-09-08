#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Pattern
typedef struct {
    int data;
} Product;

typedef struct {
    Product* (*createProduct)();
} Factory;

Factory* createFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->createProduct = (Product* (*)())getInstance;
    return factory;
}

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100;

    printf("Random Number: %d\n", randomNumber);

    Factory* factory = createFactory();
    Singleton* singleton = factory->createProduct();
    singleton->value = randomNumber;

    printf("Singleton Value: %d\n", singleton->value);

    free(factory);
    return 0;
}