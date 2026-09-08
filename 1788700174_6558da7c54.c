#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Product {
    void (*use)(struct Product*);
} Product;

typedef struct ConcreteProductA {
    Product base;
    void use(Product* self) {
        printf("Using ConcreteProductA\n");
    }
} ConcreteProductA;

typedef struct ConcreteProductB {
    Product base;
    void use(Product* self) {
        printf("Using ConcreteProductB\n");
    }
} ConcreteProductB;

Product* createProduct(char type) {
    if (type == 'A') {
        ConcreteProductA* product = (ConcreteProductA*)malloc(sizeof(ConcreteProductA));
        product->base.use = (void (*)(Product*))product->use;
        return (Product*)product;
    } else if (type == 'B') {
        ConcreteProductB* product = (ConcreteProductB*)malloc(sizeof(ConcreteProductB));
        product->base.use = (void (*)(Product*))product->use;
        return (Product*)product;
    }
    return NULL;
}

int main() {
    srand(time(0));
    int data = rand() % 100;

    // Singleton Usage
    Singleton* singleton = getInstance(data);
    printf("Singleton data: %d\n", singleton->data);

    // Factory Usage
    char productType = rand() % 2 ? 'A' : 'B';
    Product* product = createProduct(productType);
    product->use(product);

    free(singleton);
    free(product);

    return 0;
}