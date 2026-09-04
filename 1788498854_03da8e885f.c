#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Method Design Pattern

// Product Interface
typedef struct Product {
    void (*use)(struct Product*);
} Product;

// Concrete Product A
typedef struct ConcreteProductA {
    Product base;
    void (*use)(struct Product*);
} ConcreteProductA;

// Concrete Product B
typedef struct ConcreteProductB {
    Product base;
    void (*use)(struct Product*);
} ConcreteProductB;

// Creator Interface
typedef struct Creator {
    Product* (*factoryMethod)(void);
} Creator;

// Concrete Creator A
typedef struct ConcreteCreatorA {
    Creator base;
    Product* (*factoryMethod)(void);
} ConcreteCreatorA;

// Concrete Creator B
typedef struct ConcreteCreatorB {
    Creator base;
    Product* (*factoryMethod)(void);
} ConcreteCreatorB;

// Product A Implementation
void useConcreteProductA(Product* product) {
    printf("Using Concrete Product A\n");
}

// Product B Implementation
void useConcreteProductB(Product* product) {
    printf("Using Concrete Product B\n");
}

// Creator A Implementation
Product* factoryMethodA(void) {
    ConcreteProductA* product = (ConcreteProductA*)malloc(sizeof(ConcreteProductA));
    product->base.use = useConcreteProductA;
    return (Product*)product;
}

// Creator B Implementation
Product* factoryMethodB(void) {
    ConcreteProductB* product = (ConcreteProductB*)malloc(sizeof(ConcreteProductB));
    product->base.use = useConcreteProductB;
    return (Product*)product;
}

// Factory Creator Implementation
Creator* createCreatorA(void) {
    ConcreteCreatorA* creator = (ConcreteCreatorA*)malloc(sizeof(ConcreteCreatorA));
    creator->base.factoryMethod = factoryMethodA;
    return (Creator*)creator;
}

Creator* createCreatorB(void) {
    ConcreteCreatorB* creator = (ConcreteCreatorB*)malloc(sizeof(ConcreteCreatorB));
    creator->base.factoryMethod = factoryMethodB;
    return (Creator*)creator;
}

int main() {
    srand(time(NULL));
    Creator* creator;
    Product* product;

    int choice = rand() % 2;
    if (choice == 0) {
        creator = createCreatorA();
    } else {
        creator = createCreatorB();
    }

    product = creator->base.factoryMethod();
    product->use(product);

    free(product);
    free(creator);

    return 0;
}