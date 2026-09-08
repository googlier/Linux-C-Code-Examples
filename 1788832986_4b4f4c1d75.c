#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    int (*create)(int);
} FactoryMethod;

int createObject(int value) {
    return value * 2;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value);
}

int main() {
    srand(time(0));
    int choice = rand() % 3;

    FactoryMethod factory = {createObject};
    int result = factory.create(5);

    Strategy* strategy;
    if (choice == 0) {
        strategy = (Strategy*)strategyA;
    } else {
        strategy = (Strategy*)strategyB;
    }

    strategy->execute(result);

    Singleton* instance = getInstance();
    instance->data = result;

    printf("Singleton Data: %d\n", instance->data);

    return 0;
}