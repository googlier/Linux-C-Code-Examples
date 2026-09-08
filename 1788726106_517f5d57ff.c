#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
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

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void executeStrategyA() {
    printf("Executing Strategy A\n");
}

void executeStrategyB() {
    printf("Executing Strategy B\n");
}

Strategy* getStrategy(char* strategyType) {
    if (strcmp(strategyType, "A") == 0) {
        return (Strategy*)malloc(sizeof(Strategy));
    } else if (strcmp(strategyType, "B") == 0) {
        return (Strategy*)malloc(sizeof(Strategy));
    }
    return NULL;
}

void setStrategyExecute(Strategy* strategy, void (*execute)(void)) {
    strategy->execute = execute;
}

// Factory Design Pattern
typedef struct Product {
    void (*useProduct)(void);
} Product;

Product* createProduct(char* productType) {
    if (strcmp(productType, "A") == 0) {
        Product* product = (Product*)malloc(sizeof(Product));
        product->useProduct = executeStrategyA;
        return product;
    } else if (strcmp(productType, "B") == 0) {
        Product* product = (Product*)malloc(sizeof(Product));
        product->useProduct = executeStrategyB;
        return product;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern
    Singleton* singleton = getInstance(rand() % 100);
    printf("Singleton Data: %d\n", singleton->data);

    // Strategy Pattern
    Strategy* strategy = getStrategy(rand() % 2 ? "A" : "B");
    setStrategyExecute(strategy, strategy->execute);
    strategy->execute();
    free(strategy);

    // Factory Pattern
    Product* product = createProduct(rand() % 2 ? "A" : "B");
    product->useProduct();
    free(product);

    return 0;
}