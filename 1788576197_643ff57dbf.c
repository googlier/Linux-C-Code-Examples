#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory method pattern
typedef struct {
    void (*createObject)(void);
} Factory;

void createObjectA() {
    printf("Object A created\n");
}

void createObjectB() {
    printf("Object B created\n");
}

Factory factoryA = {createObjectA};
Factory factoryB = {createObjectB};

// Strategy pattern
typedef void (*Strategy)(int);

void strategyA(int value) {
    printf("Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value);
}

// Decorator pattern
typedef struct {
    void (*originalFunction)(int);
    void (*decoratorFunction)(int);
} Decorator;

void originalFunction(int value) {
    printf("Original function: %d\n", value);
}

void decoratorFunction(int value) {
    printf("Decorator function: %d\n", value);
}

void applyDecorator(Decorator* decorator, int value) {
    decorator->decoratorFunction(value);
    decorator->originalFunction(value);
}

int main() {
    srand(time(0));

    // Singleton
    Singleton* singletonInstance = getSingletonInstance();
    printf("Singleton data: %d\n", singletonInstance->data);

    // Factory
    Factory* factory = (rand() % 2 == 0) ? &factoryA : &factoryB;
    factory->createObject();

    // Strategy
    Strategy strategy = (rand() % 2 == 0) ? strategyA : strategyB;
    strategy(42);

    // Decorator
    Decorator decorator = {originalFunction, decoratorFunction};
    applyDecorator(&decorator, 30);

    return 0;
}