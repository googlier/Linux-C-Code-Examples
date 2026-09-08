#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*get_value)();
} Singleton;

Singleton* singleton_instance = NULL;

Singleton* get_singleton_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = (Singleton*)malloc(sizeof(Singleton));
        singleton_instance->value = rand() % 100;
        singleton_instance->get_value = &get_singleton_value;
    }
    return singleton_instance;
}

int get_singleton_value() {
    return singleton_instance->value;
}

// Factory Design Pattern
typedef struct {
    int (*create)();
} Factory;

typedef struct {
    int value;
} Product;

Product* create_product(int value) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->value = value;
    return product;
}

Factory* create_factory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->create = &create_product;
    return factory;
}

// Strategy Design Pattern
typedef struct {
    int (*apply)(int);
} Strategy;

int multiply_by_two(int value) {
    return value * 2;
}

int subtract_five(int value) {
    return value - 5;
}

Strategy* create_strategy(int type) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    if (type == 0) {
        strategy->apply = &multiply_by_two;
    } else {
        strategy->apply = &subtract_five;
    }
    return strategy;
}

int apply_strategy(Strategy* strategy, int value) {
    return strategy->apply(value);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = get_singleton_instance();
    printf("Singleton Value: %d\n", singleton->get_value());

    Factory* factory = create_factory();
    Product* product = factory->create(rand() % 100);
    printf("Product Value: %d\n", product->value);

    Strategy* strategy = create_strategy(rand() % 2);
    printf("Strategy Result: %d\n", apply_strategy(strategy, product->value));

    free(singleton);
    free(factory);
    free(product);
    free(strategy);

    return 0;
}