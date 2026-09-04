#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10
typedef struct {
    int data[MAX_OBJECTS];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.count < MAX_OBJECTS) {
        instance.data[instance.count++] = rand() % 100;
        return &instance;
    }
    return NULL;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int x) {
    printf("Executing Strategy A: %d\n", x * 2);
}

void strategyB(int x) {
    printf("Executing Strategy B: %d\n", x + 10);
}

Strategy strategies[] = {strategyA, strategyB};

// Factory Method Design Pattern
typedef struct Product {
    void (*operation)();
} Product;

Product* createProduct(int choice) {
    if (choice == 0) {
        return (Product*)getInstance();
    } else {
        Product* product = (Product*)malloc(sizeof(Product));
        product->operation = strategies[choice - 1];
        return product;
    }
}

int main() {
    srand(time(NULL));

    int choice = rand() % 3 + 1;
    Product* product = createProduct(choice);

    if (product != NULL) {
        product->operation(rand() % 100);
        if (choice == 0) {
            getInstance()->count = 0; // Reset for next run
        }
        free(product);
    }

    return 0;
}