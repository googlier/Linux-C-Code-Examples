#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Product {
    void (*use)(struct Product*);
} Product;

typedef struct ConcreteProductA {
    Product product;
} ConcreteProductA;

typedef struct ConcreteProductB {
    Product product;
} ConcreteProductB;

void useProductA(Product* product) {
    printf("Using Product A\n");
}

void useProductB(Product* product) {
    printf("Using Product B\n");
}

Product* createProduct(char type) {
    if (type == 'A') {
        ConcreteProductA* product = (ConcreteProductA*)malloc(sizeof(ConcreteProductA));
        product->product.use = useProductA;
        return (Product*)product;
    } else if (type == 'B') {
        ConcreteProductB* product = (ConcreteProductB*)malloc(sizeof(ConcreteProductB));
        product->product.use = useProductB;
        return (Product*)product;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    char type = rand() % 2 == 0 ? 'A' : 'B';
    Product* product = createProduct(type);
    product->use(product);

    free(product);
    free(singleton);

    return 0;
}