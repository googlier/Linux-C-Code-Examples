#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A executed with data: %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B executed with data: %d\n", data);
}

void executeStrategy(Strategy *strategy, int data) {
    strategy->execute(data);
}

int main() {
    srand(time(NULL));

    Singleton *singleton = getSingletonInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Strategy strategies[2] = { {strategyA}, {strategyB} };
    int strategyIndex = rand() % 2;

    executeStrategy(&strategies[strategyIndex], singleton->data);

    return 0;
}