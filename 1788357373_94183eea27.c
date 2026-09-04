#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

void freeInstance() {
    Singleton* instance = getInstance();
    free(instance);
}

// Factory Pattern
typedef struct {
    void (*create)();
} Factory;

void createProductA() {
    printf("Product A created\n");
}

void createProductB() {
    printf("Product B created\n");
}

Factory productAFactory = {createProductA};
Factory productBFactory = {createProductB};

Factory* getFactory(char type) {
    if (type == 'A') return &productAFactory;
    if (type == 'B') return &productBFactory;
    return NULL;
}

// Strategy Pattern
typedef struct {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

Strategy strategyAInstance = {strategyA};
Strategy strategyBInstance = {strategyB};

Strategy* getStrategy(char type) {
    if (type == 'A') return &strategyAInstance;
    if (type == 'B') return &strategyBInstance;
    return NULL;
}

int main() {
    srand(time(0));
    Factory* factory = getFactory(rand() % 2 + 'A');
    factory->create();

    Strategy* strategy = getStrategy(rand() % 2 + 'A');
    strategy->execute();

    freeInstance();
    return 0;
}