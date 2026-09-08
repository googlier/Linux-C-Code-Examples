#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Factory Pattern
typedef struct Product {
    int id;
    char* name;
} Product;

Product* createProduct(int id, const char* name) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->id = id;
    product->name = strdup(name);
    return product;
}

void deleteProduct(Product* product) {
    free(product->name);
    free(product);
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data);
}

Strategy* getStrategy(int type) {
    if (type == 1) {
        return (Strategy*)malloc(sizeof(Strategy));
    } else {
        return (Strategy*)malloc(sizeof(Strategy));
    }
}

void executeStrategy(Strategy* strategy, int data) {
    strategy->execute(data);
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    Product* productA = createProduct(1, "Product A");
    Product* productB = createProduct(2, "Product B");

    printf("Product A: ID=%d, Name=%s\n", productA->id, productA->name);
    printf("Product B: ID=%d, Name=%s\n", productB->id, productB->name);

    deleteProduct(productA);
    deleteProduct(productB);

    Strategy* strategy = getStrategy(rand() % 2 + 1);
    strategy->execute = (strategy->execute == strategyA) ? strategyB : strategyA;
    executeStrategy(strategy, singleton->value);

    free(strategy);
    free(singleton);

    return 0;
}