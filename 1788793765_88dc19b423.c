#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
    int instance_count;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instances[MAX_INSTANCES] = {{0, 0}};
    if (instances[0].instance_count < MAX_INSTANCES) {
        instances[0].value = value;
        instances[0].instance_count++;
        return &instances[0];
    }
    return NULL;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

Strategy strategies[] = {strategyA, strategyB};

// Factory Method Pattern
typedef struct Product {
    void (*use)();
} Product;

typedef struct Creator {
    Product* (*createProduct)();
} Creator;

Product* concreteProductA() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->use = strategyA;
    return product;
}

Product* concreteProductB() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->use = strategyB;
    return product;
}

Creator creators[] = {concreteProductA, concreteProductB};

// Factory Function
Product* createProduct(int type) {
    return creators[type]();
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singletonInstance = getInstance(42);
    if (singletonInstance) {
        printf("Singleton Value: %d\n", singletonInstance->value);
    } else {
        printf("Failed to create singleton instance\n");
    }

    // Strategy Pattern Usage
    int strategyType = rand() % 2;
    strategies[strategyType]();

    // Factory Method Pattern Usage
    Product* product = createProduct(strategyType);
    product->use();
    free(product);

    return 0;
}