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
    void (*execute)(void);
} Strategy;

void strategyA(void) {
    printf("Executing Strategy A\n");
}

void strategyB(void) {
    printf("Executing Strategy B\n");
}

void executeStrategy(Strategy *strategy) {
    strategy->execute();
}

int main() {
    srand(time(0));

    Singleton *singleton = getInstance();
    singleton->data = rand() % 100;

    Strategy strategies[] = { {strategyA}, {strategyB} };
    int randomIndex = rand() % 2;

    executeStrategy(&strategies[randomIndex]);

    return 0;
}