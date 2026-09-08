#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation
#define MAX_INSTANCES 1
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance[MAX_INSTANCES] = {NULL};
    static int count = 0;

    if (count < MAX_INSTANCES) {
        instance[count] = (Singleton*)malloc(sizeof(Singleton));
        instance[count]->data = rand() % 100;
        count++;
    }

    return instance[0];
}

// Factory method implementation
typedef struct {
    int id;
} Product;

typedef struct {
    Product* (*createProduct)();
} Factory;

Factory* createFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->createProduct = getInstance;
    return factory;
}

// Usage
int main() {
    srand(time(NULL));

    Factory* factory = createFactory();
    Singleton* singleton = factory->createProduct();

    printf("Singleton data: %d\n", singleton->data);

    free(singleton);
    free(factory);

    return 0;
}