#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*getInstance)(void);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstTime = 1;
    if (firstTime) {
        instance.value = rand() % 100;
        firstTime = 0;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void executeStrategyA(int value) {
    printf("Strategy A: %d\n", value * value);
}

void executeStrategyB(int value) {
    printf("Strategy B: %d\n", value + 10);
}

Strategy strategyA = {executeStrategyA};
Strategy strategyB = {executeStrategyB};

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    int choice = rand() % 2;
    Strategy* strategy = (choice == 0) ? &strategyA : &strategyB;
    strategy->execute(singleton->value);

    return 0;
}