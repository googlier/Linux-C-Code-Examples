#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int newData) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = newData;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Product {
    void (*use)(struct Product*);
} Product;

void useProduct(Product* p) {
    p->use(p);
}

typedef struct ConcreteProductA {
    Product base;
} ConcreteProductA;

void useConcreteProductA(Product* p) {
    printf("Using ConcreteProductA\n");
}

ConcreteProductA* createConcreteProductA() {
    ConcreteProductA* product = (ConcreteProductA*)malloc(sizeof(ConcreteProductA));
    product->base.use = useConcreteProductA;
    return product;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance(42);
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Pattern Usage
    Product* product = (Product*)createConcreteProductA();
    useProduct(product);

    free(product);
    return 0;
}