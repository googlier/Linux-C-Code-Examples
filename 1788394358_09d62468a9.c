#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int instance_count;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton instances[MAX_INSTANCES];
    static int instance_index = 0;

    if (instance_index >= MAX_INSTANCES) {
        printf("Cannot create more instances!\n");
        exit(1);
    }

    instances[instance_index].data = data;
    instances[instance_index].instance_count = 1;
    instance_index++;

    return instances;
}

// Factory Pattern
typedef struct {
    int value;
} Product;

Product* createProduct(int value) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->value = value;
    return product;
}

void destroyProduct(Product* product) {
    free(product);
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value * 2);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value + 10);
}

// Context Pattern
typedef struct {
    Strategy* strategy;
    int value;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    if (context->strategy != NULL) {
        context->strategy->execute(context->value);
    } else {
        printf("No strategy set!\n");
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance(rand() % 100);
    printf("Singleton data: %d\n", singleton->data);

    Product* product = createProduct(rand() % 100);
    printf("Product value: %d\n", product->value);
    destroyProduct(product);

    Strategy* strategy = (rand() % 2 == 0) ? (Strategy*)&strategyA : (Strategy*)&strategyB;
    Context context;
    setStrategy(&context, strategy);
    context.value = rand() % 100;
    executeStrategy(&context);

    return 0;
}