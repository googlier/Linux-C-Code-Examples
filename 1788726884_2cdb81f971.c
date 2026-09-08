#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.data = rand();
        initialized = 1;
    }

    return &instance;
}

// Factory Design Pattern
typedef struct Product {
    int id;
} Product;

Product* createProduct(int id) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->id = id;
    return product;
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

// Context Design Pattern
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
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Product* product1 = createProduct(1);
    Product* product2 = createProduct(2);

    Strategy strategyAObj = {strategyA};
    Strategy strategyBObj = {strategyB};

    Context context;
    setStrategy(&context, &strategyAObj);

    executeStrategy(&context, product1->id);

    setStrategy(&context, &strategyBObj);

    executeStrategy(&context, product2->id);

    free(product1);
    free(product2);

    return 0;
}