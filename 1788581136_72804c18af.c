#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton instance[MAX_INSTANCE];
    static int count = 0;
    if (count < MAX_INSTANCE) {
        instance[count].data = data;
        instance[count].instance = &instance[count];
        count++;
    }
    return instance[0].instance;
}

// Factory Method Design Pattern
typedef struct Product {
    void (*use)(void);
} Product;

typedef struct Creator {
    Product* (*factoryMethod)(void);
} Creator;

Product* createProductA(void) {
    static Product productA = { .use = (void (*)(void))printf("Using Product A\n") };
    return &productA;
}

Product* createProductB(void) {
    static Product productB = { .use = (void (*)(void))printf("Using Product B\n") };
    return &productB;
}

Creator* getCreator(int type) {
    static Creator creators[2] = {
        { .factoryMethod = createProductA },
        { .factoryMethod = createProductB }
    };
    return &creators[type];
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Executing Strategy A with data: %d\n", data);
}

void strategyB(int data) {
    printf("Executing Strategy B with data: %d\n", data);
}

// Context Class
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int data) {
    context->strategy->execute(data);
}

int main() {
    srand(time(NULL));

    // Singleton Pattern
    Singleton* singleton = getInstance(42);
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Method Pattern
    Creator* creator = getCreator(rand() % 2);
    Product* product = creator->factoryMethod();
    product->use();

    // Strategy Pattern
    Strategy strategies[] = { { .execute = strategyA }, { .execute = strategyB } };
    Context context;
    setStrategy(&context, &strategies[rand() % 2]);
    executeStrategy(&context, 100);

    return 0;
}