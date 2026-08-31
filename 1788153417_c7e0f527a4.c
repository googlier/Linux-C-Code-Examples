#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int count;
} Singleton;

Singleton* SingletonGetInstance() {
    static Singleton instance;
    instance.count++;
    if (instance.count > 1) {
        instance.value = rand() % 100;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void StrategyA(int value) {
    printf("Executing Strategy A: %d\n", value);
}

void StrategyB(int value) {
    printf("Executing Strategy B: %d\n", value);
}

void executeStrategy(Strategy* strategy, int value) {
    strategy->execute(value);
}

int main() {
    srand(time(NULL));

    Singleton* singletonInstance = SingletonGetInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    Strategy* strategies[] = { (Strategy){StrategyA}, (Strategy){StrategyB} };
    int randomStrategy = rand() % 2;
    executeStrategy(&strategies[randomStrategy], singletonInstance->value);

    return 0;
}