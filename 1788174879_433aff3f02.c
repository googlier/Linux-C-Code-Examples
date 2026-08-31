#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int id;
    void (*action)();
} Product;

typedef struct {
    Product** products;
    int count;
} Factory;

Factory* createFactory(int count) {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->products = (Product**)malloc(count * sizeof(Product*));
    factory->count = count;
    for (int i = 0; i < count; i++) {
        factory->products[i] = (Product*)malloc(sizeof(Product));
        factory->products[i]->id = i;
        factory->products[i]->action = NULL;
    }
    return factory;
}

void setAction(Factory* factory, int id, void (*action)()) {
    factory->products[id]->action = action;
}

void performAction(Factory* factory, int id) {
    if (factory->products[id]->action != NULL) {
        factory->products[id]->action();
    }
}

// Strategy Design Pattern
typedef struct {
    void (*operation)();
} Strategy;

void operationA() {
    printf("Operation A\n");
}

void operationB() {
    printf("Operation B\n");
}

// Usage
int main() {
    srand(time(NULL));

    // Singleton
    Singleton* singleton = getInstance();
    singleton->data = rand() % 100;
    printf("Singleton data: %d\n", singleton->data);

    // Factory
    Factory* factory = createFactory(2);
    setAction(factory, 0, operationA);
    setAction(factory, 1, operationB);

    int randomID = rand() % factory->count;
    printf("Performing action for product %d\n", randomID);
    performAction(factory, randomID);

    // Strategy
    Strategy* strategy;
    if (randomID == 0) {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->operation = operationA;
    } else {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->operation = operationB;
    }

    strategy->operation();
    free(strategy);

    free(factory->products);
    free(factory);

    return 0;
}