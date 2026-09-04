#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern Implementation
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Pattern Implementation
typedef struct {
    int (*create)();
} Factory;

typedef struct {
    Factory factory;
} ConcreteFactory;

int createObject() {
    return rand() % 100;
}

void initializeFactory(ConcreteFactory* factory) {
    factory->factory.create = createObject;
}

// Strategy Pattern Implementation
typedef struct {
    void (*execute)();
} Strategy;

typedef struct {
    Strategy strategy;
    int value;
} Context;

void executeStrategy(Context* context) {
    context->strategy.execute(context);
}

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = *strategy;
}

void simpleStrategy(Context* context) {
    printf("Executing simple strategy with value: %d\n", context->value);
}

void complexStrategy(Context* context) {
    printf("Executing complex strategy with value: %d\n", context->value * 2);
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singletonInstance = getInstance();
    singletonInstance->data = 42;

    // Factory Pattern Usage
    ConcreteFactory factory;
    initializeFactory(&factory);
    int object = factory.factory.create();
    printf("Object created with value: %d\n", object);

    // Strategy Pattern Usage
    Context context;
    context.value = object;
    Strategy strategy1 = {simpleStrategy};
    Strategy strategy2 = {complexStrategy};

    setStrategy(&context, &strategy1);
    executeStrategy(&context);

    setStrategy(&context, &strategy2);
    executeStrategy(&context);

    return 0;
}