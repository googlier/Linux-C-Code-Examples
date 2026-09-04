#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        srand(time(NULL));
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*method)();
} Product;

typedef struct {
    Product* createProduct();
} Factory;

Factory* getFactory() {
    static Factory factory;
    static int initialized = 0;
    if (!initialized) {
        factory.createProduct = getInstance;
        initialized = 1;
    }
    return &factory;
}

int main() {
    Factory* factory = getFactory();
    Product* product = factory->createProduct();
    printf("Random Value: %d\n", product->value);
    return 0;
}