#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
    struct Singleton *instance[MAX_INSTANCES];
} Singleton;

Singleton* getInstance(int val) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = val;
        instance->instance[0] = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Product {
    void (*use)();
} Product;

typedef struct ConcreteProduct {
    int number;
    void (*use)() {
        printf("Using product: %d\n", number);
    }
} ConcreteProduct;

Product* createProduct(int num) {
    ConcreteProduct *product = (ConcreteProduct*)malloc(sizeof(ConcreteProduct));
    product->number = num;
    return (Product*)product;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)();
} Strategy;

typedef struct ConcreteStrategyA {
    void (*execute)() {
        printf("Executing strategy A\n");
    }
} ConcreteStrategyA;

typedef struct ConcreteStrategyB {
    void (*execute)() {
        printf("Executing strategy B\n");
    }
} ConcreteStrategyB;

// Context Design Pattern
typedef struct Context {
    Strategy *strategy;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context) {
    context->strategy->execute();
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    Singleton *singletonInstance = getInstance(randomValue);
    printf("Singleton Value: %d\n", singletonInstance->value);

    Product *product = createProduct(randomValue);
    product->use();

    Strategy *strategy = (rand() % 2 == 0) ? (Strategy*)malloc(sizeof(ConcreteStrategyA)) : (Strategy*)malloc(sizeof(ConcreteStrategyB));
    Context *context = (Context*)malloc(sizeof(Context));
    setStrategy(context, strategy);
    executeStrategy(context);

    free(singletonInstance);
    free(product);
    free(strategy);
    free(context);

    return 0;
}