#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int value;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Product {
    int type;
    void (*display)(struct Product*);
} Product;

typedef struct Creator {
    Product* (*createProduct)();
} Creator;

Product* ConcreteProductA() {
    Product *product = (Product*)malloc(sizeof(Product));
    product->type = 1;
    product->display = (void (*)(struct Product*))printf("Product A\n");
    return product;
}

Product* ConcreteProductB() {
    Product *product = (Product*)malloc(sizeof(Product));
    product->type = 2;
    product->display = (void (*)(struct Product*))printf("Product B\n");
    return product;
}

Creator* ConcreteCreatorA() {
    Creator *creator = (Creator*)malloc(sizeof(Creator));
    creator->createProduct = ConcreteProductA;
    return creator;
}

Creator* ConcreteCreatorB() {
    Creator *creator = (Creator*)malloc(sizeof(Creator));
    creator->createProduct = ConcreteProductB;
    return creator;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*algorithm)(int);
} Strategy;

void ConcreteStrategyA(int data) {
    printf("Strategy A: %d\n", data);
}

void ConcreteStrategyB(int data) {
    printf("Strategy B: %d\n", data);
}

// Context
typedef struct Context {
    Strategy *strategy;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context, int data) {
    context->strategy->algorithm(data);
}

int main() {
    srand(time(0));

    // Singleton
    struct Singleton *singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Factory Method
    Creator *creator = ConcreteCreatorA();
    Product *product = creator->createProduct();
    product->display(product);

    // Strategy
    Context *context = (Context*)malloc(sizeof(Context));
    Strategy *strategy = (Strategy*)malloc(sizeof(Strategy));
    if (rand() % 2 == 0) {
        strategy->algorithm = ConcreteStrategyA;
    } else {
        strategy->algorithm = ConcreteStrategyB;
    }
    setStrategy(context, strategy);
    executeStrategy(context, singleton->value);

    free(product);
    free(creator);
    free(context);
    free(strategy);

    return 0;
}