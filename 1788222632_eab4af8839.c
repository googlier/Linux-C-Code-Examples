#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = (Singleton*)malloc(sizeof(Singleton));
        instance.data = rand() % 100;
    }
    return instance.instance;
}

// Factory Design Pattern
typedef struct Product {
    int value;
} Product;

typedef struct Factory {
    Product* (*createProduct)();
} Factory;

Product* createProductA() {
    Product* p = (Product*)malloc(sizeof(Product));
    p->value = rand() % 50;
    return p;
}

Product* createProductB() {
    Product* p = (Product*)malloc(sizeof(Product));
    p->value = rand() % 50 + 50;
    return p;
}

Factory factoryA = {createProductA};
Factory factoryB = {createProductB};

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data);
}

Strategy strategyAObj = {strategyA};
Strategy strategyBObj = {strategyB};

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Factory* factories[] = {&factoryA, &factoryB};
    Strategy* strategies[] = {&strategyAObj, &strategyBObj};
    int choice = rand() % 2;

    Product* product = factories[choice]->createProduct();
    printf("Product Value: %d\n", product->value);

    strategies[choice]->execute(product->value);

    free(product);
    return 0;
}