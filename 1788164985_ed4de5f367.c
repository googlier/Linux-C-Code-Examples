#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = NULL;
    }
    return instance;
}

// Factory Method Pattern
typedef struct Product {
    int value;
    void (*use)();
} Product;

typedef struct Creator {
    Product* (*factoryMethod)();
} Creator;

Product* ConcreteProduct() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->value = rand() % 100;
    product->use = NULL;
    return product;
}

Product* ConcreteProductFactory() {
    Product* product = ConcreteProduct();
    product->use = []() {
        printf("Using product with value: %d\n", product->value);
    };
    return product;
}

Creator creator = {ConcreteProductFactory};

// Strategy Pattern
typedef struct Strategy {
    void (*execute)();
} Strategy;

void StrategyA() {
    printf("Executing Strategy A\n");
}

void StrategyB() {
    printf("Executing Strategy B\n");
}

Strategy strategies[2] = {StrategyA, StrategyB};

// Template Method Pattern
void TemplateMethod() {
    printf("Template Method\n");
    strategies[rand() % 2]();
    printf("End of Template Method\n");
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Product* product = creator.factoryMethod();
    product->use();

    TemplateMethod();

    free(singleton);
    free(product);
    return 0;
}