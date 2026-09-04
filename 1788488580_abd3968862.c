#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Method Pattern
typedef struct Product {
    void (*use) (struct Product*);
} Product;

typedef struct Creator {
    Product* (*factoryMethod) (void);
} Creator;

Product* ConcreteProductA(void) {
    Product* product = (Product*) malloc(sizeof(Product));
    product->use = [](Product* p) { printf("Using ConcreteProductA\n"); };
    return product;
}

Product* ConcreteProductB(void) {
    Product* product = (Product*) malloc(sizeof(Product));
    product->use = [](Product* p) { printf("Using ConcreteProductB\n"); };
    return product;
}

Creator* ConcreteCreatorA(void) {
    Creator* creator = (Creator*) malloc(sizeof(Creator));
    creator->factoryMethod = ConcreteProductA;
    return creator;
}

Creator* ConcreteCreatorB(void) {
    Creator* creator = (Creator*) malloc(sizeof(Creator));
    creator->factoryMethod = ConcreteProductB;
    return creator;
}

int main() {
    srand(time(NULL));

    Creator* creator;
    if (rand() % 2 == 0) {
        creator = ConcreteCreatorA();
    } else {
        creator = ConcreteCreatorB();
    }

    Product* product = creator->factoryMethod();
    product->use(product);

    free(product);
    free(creator);

    return 0;
}