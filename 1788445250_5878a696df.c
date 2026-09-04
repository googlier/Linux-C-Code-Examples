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
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data);
}

void executeStrategy(Strategy* strategy, int data) {
    strategy->execute(data);
}

int main() {
    srand(time(0));
    int data = rand() % 100;

    Strategy* strategy = NULL;
    if (data % 2 == 0) {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyA;
    } else {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyB;
    }

    executeStrategy(strategy, data);

    if (data % 2 == 0) {
        free(strategy);
    }

    return 0;
}