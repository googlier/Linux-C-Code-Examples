#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }

    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void printValue(int value) {
    printf("Value: %d\n", value);
}

void incrementValue(int value) {
    printf("Incremented Value: %d\n", value + 1);
}

Strategy strategies[] = {
    {printValue},
    {incrementValue}
};

void executeStrategy(Strategy strategy, int value) {
    strategy.execute(value);
}

int main() {
    srand(time(NULL));

    Singleton* singletonInstance = getInstance();
    int randomValue = singletonInstance->value;

    Strategy chosenStrategy = strategies[rand() % 2];

    executeStrategy(chosenStrategy, randomValue);

    return 0;
}