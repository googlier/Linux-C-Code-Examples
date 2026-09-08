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
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Product {
    int id;
    struct Product *next;
} Product;

typedef struct Factory {
    Product *createProduct(int id);
} Factory;

typedef struct ConcreteFactory {
    Product* createProduct(int id) {
        Product *product = (Product*)malloc(sizeof(Product));
        product->id = id;
        product->next = NULL;
        return product;
    }
} ConcreteFactory;

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void execute1(int value) {
    printf("Executing strategy 1 with value: %d\n", value);
}

void execute2(int value) {
    printf("Executing strategy 2 with value: %d\n", value);
}

Strategy strategy1 = {execute1};
Strategy strategy2 = {execute2};

int main() {
    srand(time(NULL));

    // Singleton
    Singleton *singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    // Factory Method
    Factory *factory = (Factory*)malloc(sizeof(ConcreteFactory));
    Product *product1 = factory->createProduct(1);
    Product *product2 = factory->createProduct(2);

    // Strategy
    Strategy *currentStrategy = &strategy1;
    currentStrategy->execute(singleton->value);

    currentStrategy = &strategy2;
    currentStrategy->execute(product1->id);

    free(singleton);
    free(product1);
    free(product2);
    free(factory);

    return 0;
}