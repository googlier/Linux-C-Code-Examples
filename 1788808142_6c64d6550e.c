#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
#define MAX_INSTANCE 1

typedef struct {
    int value;
    int count;
} Singleton;

Singleton *getInstance() {
    static Singleton instance[MAX_INSTANCE];
    static int init = 0;
    if (!init) {
        instance[0].value = rand() % 100;
        instance[0].count = 0;
        init = 1;
    }
    instance[0].count++;
    return &instance[0];
}

// Factory Method Pattern Implementation
typedef struct {
    int (*createInstance)();
} Creator;

typedef struct {
    int data;
} Product;

Product* createProduct() {
    Product *product = (Product*)malloc(sizeof(Product));
    product->data = rand() % 100;
    return product;
}

Creator creator = {createProduct};

// Strategy Pattern Implementation
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A executed with data: %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B executed with data: %d\n", data);
}

Strategy strategies[2] = {strategyA, strategyB};

int main() {
    srand(time(0));

    Singleton *singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);
    printf("Singleton count: %d\n", singleton->count);

    Product *product = creator.createInstance();
    printf("Product data: %d\n", product->data);
    free(product);

    int data = rand() % 2;
    strategies[data](singleton->value);

    return 0;
}