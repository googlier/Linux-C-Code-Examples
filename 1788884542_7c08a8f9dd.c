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

// Strategy Design Pattern
typedef struct {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

void executeStrategy(Strategy *strategy) {
    strategy->execute();
}

int main() {
    srand(time(0));

    // Singleton Pattern Usage
    Singleton* instance = getInstance();
    instance->data = 42;
    printf("Singleton Data: %d\n", instance->data);

    // Strategy Pattern Usage
    Strategy* strategy = (rand() % 2 == 0) ? (Strategy*)&strategyA : (Strategy*)&strategyB;
    executeStrategy(strategy);

    return 0;
}