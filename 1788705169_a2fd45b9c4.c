#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
    int instanceCount;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instanceCount < MAX_INSTANCES) {
        instance.instanceCount++;
        instance.value = rand() % 100;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct Product {
    void (*use)();
} Product;

void productAUse() {
    printf("Using Product A\n");
}

void productBUse() {
    printf("Using Product B\n");
}

Product* createProduct(int type) {
    if (type == 1) {
        Product* product = (Product*)malloc(sizeof(Product));
        product->use = productAUse;
        return product;
    } else if (type == 2) {
        Product* product = (Product*)malloc(sizeof(Product));
        product->use = productBUse;
        return product;
    }
    return NULL;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)();
} Strategy;

void strategyAExecute() {
    printf("Executing Strategy A\n");
}

void strategyBExecute() {
    printf("Executing Strategy B\n");
}

Strategy* createStrategy(int type) {
    if (type == 1) {
        Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyAExecute;
        return strategy;
    } else if (type == 2) {
        Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyBExecute;
        return strategy;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singletonInstance = getInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    // Factory Pattern Usage
    int productType = rand() % 2 + 1;
    Product* product = createProduct(productType);
    product->use();

    // Strategy Pattern Usage
    int strategyType = rand() % 2 + 1;
    Strategy* strategy = createStrategy(strategyType);
    strategy->execute();

    free(product);
    free(strategy);

    return 0;
}