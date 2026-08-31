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
        instance->data = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Product {
    void (*use)();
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
    Product* (*factoryMethod)();
} Creator;

Creator* createCreatorA() {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    creator->factoryMethod = (Product* (*)())malloc(sizeof(Product*));
    *creator->factoryMethod = (Product*)malloc(sizeof(ConcreteProductA));
    return creator;
}

Creator* createCreatorB() {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    creator->factoryMethod = (Product* (*)())malloc(sizeof(Product*));
    *creator->factoryMethod = (Product*)malloc(sizeof(ConcreteProductB));
    return creator;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    Creator* creatorA = createCreatorA();
    Product* productA = creatorA->factoryMethod();
    productA->use();
    free(productA);
    free(creatorA);

    Creator* creatorB = createCreatorB();
    Product* productB = creatorB->factoryMethod();
    productB->use();
    free(productB);
    free(creatorB);

    return 0;
}