#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Product {
    int data;
} Product;

typedef struct Creator {
    Product* (*createProduct)(int data);
} Creator;

Product* createConcreteProduct(int data) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->data = data;
    return product;
}

void setFactoryMethod(Creator* creator, Product* (*createProduct)(int data)) {
    creator->createProduct = createProduct;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int a, int b);
} Strategy;

void add(int a, int b) {
    printf("Result: %d\n", a + b);
}

void subtract(int a, int b) {
    printf("Result: %d\n", a - b);
}

void setStrategy(Strategy* strategy, void (*execute)(int a, int b)) {
    strategy->execute = execute;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern
    Singleton* singleton = getInstance(rand() % 100);
    printf("Singleton Value: %d\n", singleton->value);

    // Factory Method Pattern
    Creator creator;
    setFactoryMethod(&creator, createConcreteProduct);
    Product* product = creator.createProduct(rand() % 100);
    printf("Product Data: %d\n", product->data);

    // Strategy Pattern
    Strategy strategy;
    if (rand() % 2 == 0) {
        setStrategy(&strategy, add);
    } else {
        setStrategy(&strategy, subtract);
    }
    strategy.execute(rand() % 100, rand() % 100);

    free(product);
    return 0;
}