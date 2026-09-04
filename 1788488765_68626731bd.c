#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Factory design pattern
typedef struct Product {
    void (*use)(void);
} Product;

typedef struct ConcreteProductA {
    Product product;
} ConcreteProductA;

typedef struct ConcreteProductB {
    Product product;
} ConcreteProductB;

void useA(void) {
    printf("Using Product A\n");
}

void useB(void) {
    printf("Using Product B\n");
}

Product* createProduct(char type) {
    if (type == 'A') {
        ConcreteProductA *product = (ConcreteProductA*)malloc(sizeof(ConcreteProductA));
        product->product.use = useA;
        return (Product*)product;
    } else if (type == 'B') {
        ConcreteProductB *product = (ConcreteProductB*)malloc(sizeof(ConcreteProductB));
        product->product.use = useB;
        return (Product*)product;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton pattern usage
    Singleton *singletonA = getInstance(42);
    Singleton *singletonB = getInstance(10);

    printf("Singleton A value: %d\n", singletonA->value);
    printf("Singleton B value: %d\n", singletonB->value);

    // Factory pattern usage
    Product *product = createProduct(rand() % 2 == 0 ? 'A' : 'B');
    product->use();

    return 0;
}