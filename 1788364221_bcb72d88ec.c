#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*getInstance)(void);
} Singleton;

Singleton* getInstance(void) {
    static Singleton instance = {0, getInstance};
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: Data = %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B: Data = %d\n", data);
}

Strategy strategies[2] = {strategyA, strategyB};

// Factory Design Pattern
typedef Strategy* (*StrategyFactory)(int);

StrategyFactory getStrategy(int choice) {
    if (choice == 0) {
        return strategyA;
    } else {
        return strategyB;
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    singleton->data = rand() % 100;

    int choice = rand() % 2;
    StrategyFactory factory = getStrategy(choice);
    Strategy* strategy = factory(singleton->data);
    strategy->execute(singleton->data);

    return 0;
}