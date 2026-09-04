#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* getConnectionPool() {
    static ConnectionPool pool;
    if (pool.count == 0) {
        srand(time(NULL));
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            pool.connections[i] = rand() % 100;
        }
        pool.count = MAX_CONNECTIONS;
    }
    return &pool;
}

// Factory Design Pattern
typedef struct {
    int data;
} Product;

typedef struct {
    Product* (*createProduct)();
} Factory;

Product* createProductA() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->data = 10;
    return product;
}

Product* createProductB() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->data = 20;
    return product;
}

Factory factoryA = {createProductA};
Factory factoryB = {createProductB};

// Observer Design Pattern
typedef struct {
    void (*update)(int);
} Observer;

void notifyObservers(int value) {
    static Observer observers[2];
    for (int i = 0; i < 2; i++) {
        if (observers[i].update) {
            observers[i].update(value);
        }
    }
}

void add_observer(Observer* observer) {
    static Observer observers[2] = {0};
    for (int i = 0; i < 2; i++) {
        if (!observers[i].update) {
            observers[i] = *observer;
            break;
        }
    }
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing strategy A with value: %d\n", value);
    notifyObservers(value);
}

void strategyB(int value) {
    printf("Executing strategy B with value: %d\n", value);
    notifyObservers(value);
}

Strategy strategy = {strategyA};

int main() {
    ConnectionPool* pool = getConnectionPool();
    Factory* factory = &factoryA;
    Observer observer = {strategy.execute};
    add_observer(&observer);

    int value = pool->connections[rand() % pool->count];
    strategy.execute(value);

    free(factory->createProduct());
    free(pool);

    return 0;
}