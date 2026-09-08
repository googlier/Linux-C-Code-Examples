#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
    int instance_count;
    struct Singleton* instances[MAX_INSTANCES];
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instance;
    if (instance.instance_count < MAX_INSTANCES) {
        instance.instances[instance.instance_count] = &instance;
        instance.instance_count++;
    }
    instance.value = value;
    return instance.instances[0];
}

// Strategy Pattern Implementation
typedef struct Strategy {
    void (*execute)();
} Strategy;

void strategy1() {
    printf("Executing Strategy 1\n");
}

void strategy2() {
    printf("Executing Strategy 2\n");
}

Strategy strategies[] = {strategy1, strategy2};
int strategy_index = 0;

void setStrategy(int index) {
    strategy_index = index % 2;
}

void executeStrategy() {
    strategies[strategy_index]();
}

// Factory Pattern Implementation
typedef struct Product {
    void (*use)();
} Product;

typedef struct Factory {
    Product* (*create)();
} Factory;

Product* createProductA() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->use = strategy1;
    return product;
}

Product* createProductB() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->use = strategy2;
    return product;
}

Factory factories[] = {createProductA, createProductB};
int factory_index = 0;

Product* createProduct() {
    return factories[factory_index]();
}

int main() {
    srand(time(0));
    setStrategy(rand() % 2);
    executeStrategy();

    factory_index = rand() % 2;
    Product* product = createProduct();
    product->use();

    getInstance(rand() % 100)->value = 42;

    return 0;
}