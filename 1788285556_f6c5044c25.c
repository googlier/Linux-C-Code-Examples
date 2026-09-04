#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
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

typedef struct Factory {
    struct Product* (*createProduct)(int id);
} Factory;

Product* createProduct(int id) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->id = id;
    return product;
}

Factory factory = {
    .createProduct = createProduct
};

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int value);
} Observer;

Observer* createObserver(void (*update)(int value)) {
    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->update = update;
    return observer;
}

void notifyObservers(int value) {
    static Observer* observers[100] = {NULL};
    static int count = 0;
    for (int i = 0; i < count; i++) {
        if (observers[i] != NULL) {
            observers[i]->update(value);
        }
    }
}

void addObserver(Observer* observer) {
    static Observer* observers[100] = {NULL};
    static int count = 0;
    observers[count++] = observer;
}

void observerUpdate(int value) {
    printf("Observer received value: %d\n", value);
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;
    Singleton* singleton = getInstance(randomValue);
    printf("Singleton value: %d\n", singleton->value);

    Factory* factory = &factory;
    Product* product = factory->createProduct(randomValue);
    printf("Product ID: %d\n", product->id);

    Observer* observer = createObserver(observerUpdate);
    addObserver(observer);
    notifyObservers(randomValue);

    free(singleton);
    free(product);
    free(observer);

    return 0;
}