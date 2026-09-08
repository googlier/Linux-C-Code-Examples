#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct {
    int (*create)(int);
} Factory;

int createProductA(int value) {
    return value * 2;
}

int createProductB(int value) {
    return value * 3;
}

Factory factoryA = {createProductA};
Factory factoryB = {createProductB};

// Strategy Design Pattern
typedef struct {
    int (*operation)(int);
} Strategy;

int strategyAdd(int a) {
    return a + 5;
}

int strategySubtract(int a) {
    return a - 3;
}

Strategy strategies[] = {strategyAdd, strategySubtract};
int strategyCount = 2;

int main() {
    // Singleton Usage
    Singleton* singleton = getInstance();
    singleton->data = 10;
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Method Usage
    int productA = factoryA.create(5);
    int productB = factoryB.create(5);
    printf("Product A: %d, Product B: %d\n", productA, productB);

    // Strategy Usage
    for (int i = 0; i < strategyCount; i++) {
        printf("Strategy %d Result: %d\n", i + 1, strategies[i].operation(10));
    }

    return 0;
}