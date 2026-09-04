#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Method Design Pattern

// Base class for products
typedef struct Product {
    void (*use)();
} Product;

// Concrete product A
typedef struct ConcreteProductA {
    Product base;
    int data;
} ConcreteProductA;

void useConcreteProductA(Product *p) {
    ConcreteProductA *cpa = (ConcreteProductA *)p;
    printf("Using ConcreteProductA with data: %d\n", cpa->data);
}

// Concrete product B
typedef struct ConcreteProductB {
    Product base;
    int data;
} ConcreteProductB;

void useConcreteProductB(Product *p) {
    ConcreteProductB *cpb = (ConcreteProductB *)p;
    printf("Using ConcreteProductB with data: %d\n", cpb->data);
}

// Creator class
typedef struct Creator {
    Product *(*factoryMethod)();
} Creator;

// Concrete creator A
ConcreteProductA* createConcreteProductA() {
    ConcreteProductA *cpa = (ConcreteProductA *)malloc(sizeof(ConcreteProductA));
    cpa->base.use = useConcreteProductA;
    cpa->data = rand() % 100;
    return cpa;
}

// Concrete creator B
ConcreteProductB* createConcreteProductB() {
    ConcreteProductB *cpb = (ConcreteProductB *)malloc(sizeof(ConcreteProductB));
    cpb->base.use = useConcreteProductB;
    cpb->data = rand() % 100;
    return cpb;
}

// Creator A
Creator creatorA = {createConcreteProductA};

// Creator B
Creator creatorB = {createConcreteProductB};

int main() {
    srand(time(NULL));
    Creator *creator = rand() % 2 ? &creatorA : &creatorB;
    Product *product = creator->factoryMethod();
    product->use();
    free(product);
    return 0;
}