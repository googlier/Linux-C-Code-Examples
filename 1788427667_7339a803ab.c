#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Product {
    int id;
} Product;

typedef struct ProductFactory {
    Product* (*createProduct)(int id);
} ProductFactory;

Product* createProductImpl(int id) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->id = id;
    return product;
}

ProductFactory* createProductFactory() {
    ProductFactory* factory = (ProductFactory*)malloc(sizeof(ProductFactory));
    factory->createProduct = createProductImpl;
    return factory;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int value);
} Observer;

void updateImpl(Observer* observer, int value) {
    printf("Observer updated with value: %d\n", value);
}

Observer* createObserver() {
    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->update = updateImpl;
    return observer;
}

void addObserver(Singleton* singleton, Observer* observer) {
    observer->update(singleton->value);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance(rand() % 100);
    ProductFactory* factory = createProductFactory();
    Observer* observer = createObserver();

    addObserver(singleton, observer);

    singleton->value = rand() % 100;
    observer->update(singleton->value);

    free(singleton);
    free(factory);
    free(observer);

    return 0;
}