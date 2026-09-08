#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(void);
} Strategy;

void strategyA(void) {
    printf("Executing Strategy A\n");
}

void strategyB(void) {
    printf("Executing Strategy B\n");
}

void executeStrategy(Strategy* strategy) {
    strategy->execute();
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    Strategy strategies[2] = {
        {strategyA},
        {strategyB}
    };

    Strategy* strategy = &strategies[choice];
    executeStrategy(strategy);

    Singleton* instance = getInstance();
    instance->value = 42;
    printf("Singleton value: %d\n", instance->value);

    return 0;
}