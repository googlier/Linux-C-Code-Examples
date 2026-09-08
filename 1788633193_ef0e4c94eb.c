#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value * 2);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value + 5);
}

void executeStrategy(Strategy* strategy, int value) {
    strategy->execute(value);
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    
    Singleton* singletonInstance = getInstance(randomValue);
    printf("Singleton Value: %d\n", singletonInstance->value);

    Strategy strategies[2] = {{strategyA}, {strategyB}};
    int randomStrategy = rand() % 2;
    executeStrategy(&strategies[randomStrategy], randomValue);

    return 0;
}