#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    struct Singleton *instance[MAX_INSTANCES];
} Singleton;

Singleton* getInstance(int data) {
    static Singleton *instance[MAX_INSTANCES] = {NULL};
    static int count = 0;

    if (count >= MAX_INSTANCES) {
        printf("Cannot create more than %d instances\n", MAX_INSTANCES);
        return NULL;
    }

    if (instance[count] == NULL) {
        instance[count] = (Singleton*)malloc(sizeof(Singleton));
        instance[count]->data = data;
        instance[count]->instance[count] = instance[count];
    }

    count++;
    return instance[0];
}

// Factory Method Design Pattern
typedef struct Product {
    void (*use)(struct Product*);
} Product;

typedef struct Creator {
    Product* (*factoryMethod)();
} Creator;

void ConcreteProduct1_use(Product* product) {
    printf("Using ConcreteProduct1\n");
}

Product* ConcreteProduct1_factoryMethod() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->use = ConcreteProduct1_use;
    return product;
}

void ConcreteProduct2_use(Product* product) {
    printf("Using ConcreteProduct2\n");
}

Product* ConcreteProduct2_factoryMethod() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->use = ConcreteProduct2_use;
    return product;
}

Creator* ConcreteCreator1() {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    creator->factoryMethod = ConcreteProduct1_factoryMethod;
    return creator;
}

Creator* ConcreteCreator2() {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    creator->factoryMethod = ConcreteProduct2_factoryMethod;
    return creator;
}

int main() {
    srand(time(NULL));

    int data = rand() % 100;
    Singleton* singleton = getInstance(data);
    printf("Singleton data: %d\n", singleton->data);

    Creator* creator = ConcreteCreator1();
    Product* product = creator->factoryMethod();
    product->use(product);

    return 0;
}