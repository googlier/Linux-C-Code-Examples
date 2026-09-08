#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation in C
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100; // Initialize with a random number
    }
    return instance;
}

// Factory design pattern implementation in C
typedef struct {
    int type;
} Product;

Product* createProduct(int type) {
    if (type == 1) {
        Product* product = (Product*)malloc(sizeof(Product));
        product->type = type;
        return product;
    } else {
        return NULL;
    }
}

// Strategy design pattern implementation in C
typedef struct {
    void (*operation)(int);
} Strategy;

void operationA(int x) {
    printf("Operation A: %d\n", x);
}

void operationB(int x) {
    printf("Operation B: %d\n", x);
}

void executeStrategy(Strategy* strategy, int x) {
    strategy->operation(x);
}

int main() {
    srand(time(NULL));

    // Singleton pattern usage
    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    // Factory pattern usage
    Product* product = createProduct(rand() % 2 + 1);
    if (product != NULL) {
        printf("Product type: %d\n", product->type);
        free(product);
    } else {
        printf("Invalid product type\n");
    }

    // Strategy pattern usage
    Strategy strategy;
    if (rand() % 2 == 0) {
        strategy.operation = operationA;
    } else {
        strategy.operation = operationB;
    }
    executeStrategy(&strategy, rand() % 100);

    return 0;
}