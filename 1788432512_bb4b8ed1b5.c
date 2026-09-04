#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern
typedef struct {
    void (*operation)();
} Product;

typedef struct {
    Product** products;
    int size;
} Factory;

Factory* createFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->products = (Product**)malloc(10 * sizeof(Product*));
    factory->size = 0;
    return factory;
}

void addProduct(Factory* factory, Product* product) {
    factory->products[factory->size++] = product;
}

Product* getProduct(Factory* factory, int index) {
    return factory->products[index];
}

// Strategy Design Pattern
typedef struct {
    void (*execute)();
} Strategy;

typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    context->strategy->execute();
}

// Concrete Products and Strategies
void concreteProduct1() {
    printf("Executing Product 1\n");
}

void concreteProduct2() {
    printf("Executing Product 2\n");
}

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

int main() {
    srand(time(NULL));

    Factory* factory = createFactory();
    addProduct(factory, (Product*)&concreteProduct1);
    addProduct(factory, (Product*)&concreteProduct2);

    Context* context = (Context*)malloc(sizeof(Context));
    context->strategy = NULL;

    int choice = rand() % 2;

    if (choice == 0) {
        setStrategy(context, (Strategy*)&strategyA);
    } else {
        setStrategy(context, (Strategy*)&strategyB);
    }

    executeStrategy(context);

    free(factory->products);
    free(factory);
    free(context);

    return 0;
}