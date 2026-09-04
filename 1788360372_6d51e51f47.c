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
        instance->value = 0;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Product {
    void (*use)();
} Product;

typedef struct ConcreteProductA {
    void use() {
        printf("Using Product A\n");
    }
} ConcreteProductA;

typedef struct ConcreteProductB {
    void use() {
        printf("Using Product B\n");
    }
} ConcreteProductB;

typedef struct Creator {
    Product* (*factoryMethod)();
} Creator;

Product* createProductA() {
    ConcreteProductA* product = (ConcreteProductA*)malloc(sizeof(ConcreteProductA));
    return (Product*)product;
}

Product* createProductB() {
    ConcreteProductB* product = (ConcreteProductB*)malloc(sizeof(ConcreteProductB));
    return (Product*)product;
}

Creator* getCreator(char type) {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    if (type == 'A') {
        creator->factoryMethod = createProductA;
    } else if (type == 'B') {
        creator->factoryMethod = createProductB;
    }
    return creator;
}

int main() {
    srand(time(NULL));
    char type = 'A' + (rand() % 2);
    Creator* creator = getCreator(type);
    Product* product = creator->factoryMethod();
    product->use();
    free(product);
    free(creator);
    return 0;
}