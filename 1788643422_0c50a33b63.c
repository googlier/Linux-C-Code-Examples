#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define SINGLETON_INSTANCE(type) ((type *)SingletonGetInstance(type))

typedef struct Singleton {
    int value;
} Singleton;

void *SingletonGetInstance(void *type) {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Factory design pattern
typedef struct Product {
    void (*use)(void);
} Product;

typedef struct Creator {
    Product *(*create)(void);
} Creator;

Product *ConcreteProductA(void) {
    Product *product = (Product *)malloc(sizeof(Product));
    product->use = []() { printf("Using Product A\n"); };
    return product;
}

Product *ConcreteProductB(void) {
    Product *product = (Product *)malloc(sizeof(Product));
    product->use = []() { printf("Using Product B\n"); };
    return product;
}

Creator *ConcreteCreatorA(void) {
    Creator *creator = (Creator *)malloc(sizeof(Creator));
    creator->create = ConcreteProductA;
    return creator;
}

Creator *ConcreteCreatorB(void) {
    Creator *creator = (Creator *)malloc(sizeof(Creator));
    creator->create = ConcreteProductB;
    return creator;
}

int main(void) {
    srand(time(NULL));

    Creator *creator = SINGLETON_INSTANCE(Creator);
    Product *product = creator->create();
    product->use();

    return 0;
}