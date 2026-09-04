#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: Value multiplied by 2 = %d\n", value * 2);
}

void strategyB(int value) {
    printf("Strategy B: Value incremented by 10 = %d\n", value + 10);
}

void executeStrategy(Strategy* strategy, int value) {
    strategy->execute(value);
}

int main() {
    srand(time(0));

    // Using Singleton
    Singleton* singletonInstance = getInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    // Using Strategy
    Strategy strategies[] = { {strategyA}, {strategyB} };
    int randomStrategy = rand() % 2;
    executeStrategy(&strategies[randomStrategy], singletonInstance->value);

    return 0;
}