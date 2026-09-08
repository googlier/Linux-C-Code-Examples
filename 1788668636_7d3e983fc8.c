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

void strategyA(int x) {
    printf("Strategy A: %d\n", x * 2);
}

void strategyB(int x) {
    printf("Strategy B: %d\n", x + 5);
}

void executeStrategy(Strategy *strategy, int x) {
    strategy->execute(x);
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    Strategy strategies[] = {
        {strategyA},
        {strategyB}
    };

    executeStrategy(&strategies[choice], 10);

    Singleton *instance = getInstance();
    instance->data = 42;

    printf("Singleton Data: %d\n", instance->data);

    return 0;
}