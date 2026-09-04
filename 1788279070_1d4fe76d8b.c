#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Product {
    void (*use)(void);
} Product;

typedef struct ConcreteProductA {
    void use() {
        printf("Using ConcreteProductA\n");
    }
} ConcreteProductA;

typedef struct ConcreteProductB {
    void use() {
        printf("Using ConcreteProductB\n");
    }
} ConcreteProductB;

typedef struct Creator {
    Product* (*factoryMethod)(void);
} Creator;

Product* createProductA() {
    return (Product*)malloc(sizeof(ConcreteProductA));
}

Product* createProductB() {
    return (Product*)malloc(sizeof(ConcreteProductB));
}

Creator* getCreator(char type) {
    static Creator* creatorA = NULL;
    static Creator* creatorB = NULL;
    if (creatorA == NULL) {
        creatorA = (Creator*)malloc(sizeof(Creator));
        creatorA->factoryMethod = createProductA;
    }
    if (creatorB == NULL) {
        creatorB = (Creator*)malloc(sizeof(Creator));
        creatorB->factoryMethod = createProductB;
    }
    if (type == 'A') {
        return creatorA;
    } else {
        return creatorB;
    }
}

int main() {
    srand(time(0));
    char type = rand() % 2 == 0 ? 'A' : 'B';
    Creator* creator = getCreator(type);
    Product* product = creator->factoryMethod();
    product->use();
    free(product);
    return 0;
}