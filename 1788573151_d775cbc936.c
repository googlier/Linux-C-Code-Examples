#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstTime = 1;
    if (firstTime) {
        instance.data = rand();
        firstTime = 0;
    }
    return &instance;
}

// Factory Pattern Implementation
typedef struct {
    void (*create) (void);
} Product;

typedef struct {
    Product* products;
    int count;
} Factory;

void createProductA(void) {
    printf("Product A Created\n");
}

void createProductB(void) {
    printf("Product B Created\n");
}

Factory* createFactory(void) {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->products = (Product*)malloc(2 * sizeof(Product));
    factory->products[0].create = createProductA;
    factory->products[1].create = createProductB;
    factory->count = 2;
    return factory;
}

int main() {
    srand(time(NULL));
    Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    Factory* factory = createFactory();
    int choice = rand() % factory->count;
    factory->products[choice].create();

    free(factory->products);
    free(factory);

    return 0;
}