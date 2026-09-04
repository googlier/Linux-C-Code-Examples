#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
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

// Factory Method Pattern
typedef struct {
    void (*create)(int);
} Creator;

void createConcreteProductA(int data) {
    printf("Product A with data: %d\n", data);
}

void createConcreteProductB(int data) {
    printf("Product B with data: %d\n", data);
}

Creator creatorA = {createConcreteProductA};
Creator creatorB = {createConcreteProductB};

// Strategy Pattern
typedef struct {
    void (*execute}(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A applied with data: %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B applied with data: %d\n", data);
}

Strategy strategyAInstance = {strategyA};
Strategy strategyBInstance = {strategyB};

int main() {
    srand(time(0));

    Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    Creator* creator = rand() % 2 == 0 ? &creatorA : &creatorB;
    creator->create(rand());

    Strategy* strategy = rand() % 2 == 0 ? &strategyAInstance : &strategyBInstance;
    strategy->execute(rand());

    return 0;
}