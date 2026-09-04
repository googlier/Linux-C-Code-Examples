#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCES];
    static int count = 0;

    if (count < MAX_INSTANCES) {
        instance[count].data = rand() % 100;
        count++;
    }

    return instance;
}

// Factory Design Pattern
typedef struct {
    int id;
} Product;

Product* createProduct(int id) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->id = id;
    return product;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: %d\n", data * 2);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data + 10);
}

Strategy* chooseStrategy(int choice) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    if (choice == 1) {
        strategy->execute = strategyA;
    } else {
        strategy->execute = strategyB;
    }
    return strategy;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Product* product = createProduct(rand() % 10);
    printf("Product ID: %d\n", product->id);

    int choice = rand() % 2 + 1;
    Strategy* strategy = chooseStrategy(choice);
    strategy->execute(product->id);

    free(product);
    free(strategy);

    return 0;
}