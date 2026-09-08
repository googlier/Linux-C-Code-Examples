#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int value;
    struct Singleton* (*getInstance)();
    void (*setValue)(int);
    int (*getValue)();
};

struct Singleton* Singleton_getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = 0;
        instance->getInstance = Singleton_getInstance;
        instance->setValue = Singleton_setValue;
        instance->getValue = Singleton_getValue;
    }
    return instance;
}

void Singleton_setValue(int val) {
    instance->value = val;
}

int Singleton_getValue() {
    return instance->value;
}

// Factory design pattern
typedef struct Product {
    void (*use)();
} Product;

typedef struct Creator {
    struct Product* (*factoryMethod)();
} Creator;

struct ConcreteProductA {
    void use() {
        printf("Using Product A\n");
    }
};

struct ConcreteProductB {
    void use() {
        printf("Using Product B\n");
    }
};

struct ConcreteCreatorA {
    struct Product* factoryMethod() {
        return (struct Product*)malloc(sizeof(struct ConcreteProductA));
    }
};

struct ConcreteCreatorB {
    struct Product* factoryMethod() {
        return (struct Product*)malloc(sizeof(struct ConcreteProductB));
    }
};

int main() {
    srand(time(NULL));

    Creator* creator;
    if (rand() % 2 == 0) {
        creator = (Creator*)malloc(sizeof(struct ConcreteCreatorA));
    } else {
        creator = (Creator*)malloc(sizeof(struct ConcreteCreatorB));
    }

    struct Product* product = creator->factoryMethod();
    product->use();

    if (product != NULL) {
        free(product);
    }
    if (creator != NULL) {
        free(creator);
    }

    struct Singleton* singleton = Singleton_getInstance();
    singleton->setValue(42);
    printf("Singleton value: %d\n", singleton->getValue());

    return 0;
}