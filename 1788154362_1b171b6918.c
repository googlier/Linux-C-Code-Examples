#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Factory Pattern Implementation
typedef struct {
    int value;
} Product;

Product* createProduct(int value) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->value = value;
    return product;
}

void freeProduct(Product* product) {
    free(product);
}

// Strategy Pattern Implementation
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: Value doubled = %d\n", value * 2);
}

void strategyB(int value) {
    printf("Strategy B: Value incremented by 10 = %d\n", value + 10);
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Pattern Usage
    Product* product = createProduct(singleton->data);
    printf("Product Value: %d\n", product->value);
    freeProduct(product);

    // Strategy Pattern Usage
    Strategy* strategies[] = {strategyA, strategyB};
    int strategyIndex = rand() % 2;
    strategies[strategyIndex](singleton->data);

    return 0;
}