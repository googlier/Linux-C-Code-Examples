#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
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

Strategy strategies[] = {strategyA, strategyB};
int currentStrategy = 0;

void changeStrategy(void) {
    currentStrategy = (currentStrategy + 1) % 2;
}

void executeStrategy(void) {
    strategies[currentStrategy]();
}

int main(void) {
    srand(time(NULL));

    Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    executeStrategy();
    changeStrategy();
    executeStrategy();

    return 0;
}