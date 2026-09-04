#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory design pattern
typedef struct {
    void (*create)(int);
} Creator;

void createInstance(Creator* creator, int value) {
    creator->create(value);
}

// Strategy design pattern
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
    srand(time(NULL));
    int randomValue = rand() % 100;

    // Singleton pattern usage
    Singleton* singleton = getInstance();
    singleton->value = randomValue;

    // Factory pattern usage
    Creator creator = {strategyA};
    createInstance(&creator, randomValue);

    // Strategy pattern usage
    Strategy* strategy = (rand() % 2) ? &strategyA : &strategyB;
    strategy->execute(randomValue);

    return 0;
}