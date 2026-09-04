#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A executed with value: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B executed with value: %d\n", value);
}

void executeStrategy(Strategy* strategy, int value) {
    strategy->execute(value);
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    Singleton* singleton = getInstance();
    singleton->value = randomValue;

    Strategy* strategy = (rand() % 2 == 0) ? (Strategy*)strategyA : (Strategy*)strategyB;

    executeStrategy(strategy, singleton->value);

    return 0;
}