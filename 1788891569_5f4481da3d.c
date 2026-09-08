#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand();
    return &instance;
}

// Factory Pattern
typedef struct {
    void (*create)(void);
} Factory;

void createProductA(void) {
    printf("Product A created\n");
}

void createProductB(void) {
    printf("Product B created\n");
}

Factory factoryA = {createProductA};
Factory factoryB = {createProductB};

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A executed with value: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B executed with value: %d\n", value);
}

Strategy strategyAObj = {strategyA};
Strategy strategyBObj = {strategyB};

int main() {
    srand(time(0));

    Singleton* instance = getInstance();
    printf("Singleton data: %d\n", instance->data);

    Factory* factory = (rand() % 2 == 0) ? &factoryA : &factoryB;
    factory->create();

    Strategy* strategy = (rand() % 2 == 0) ? &strategyAObj : &strategyBObj;
    strategy->execute(rand());

    return 0;
}