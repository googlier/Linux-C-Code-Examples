#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Factory design pattern
typedef struct {
    int data;
    void (*process)(int);
} Product;

typedef struct {
    Product** products;
    int count;
} Factory;

void processData(int data) {
    printf("Processed data: %d\n", data);
}

Product* createProduct(int data) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->data = data;
    product->process = processData;
    return product;
}

Factory* createFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->products = (Product**)malloc(10 * sizeof(Product*));
    factory->count = 0;
    return factory;
}

void addProduct(Factory* factory, Product* product) {
    factory->products[factory->count++] = product;
}

void factoryProcess(Factory* factory) {
    for (int i = 0; i < factory->count; i++) {
        factory->products[i]->process(factory->products[i]->data);
    }
}

int main() {
    srand(time(0));

    Factory* factory = createFactory();
    for (int i = 0; i < 10; i++) {
        Product* product = createProduct(rand() % 100);
        addProduct(factory, product);
    }

    factoryProcess(factory);

    for (int i = 0; i < factory->count; i++) {
        free(factory->products[i]);
    }
    free(factory->products);
    free(factory);

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    return 0;
}