#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }

    return &instance;
}

// Strategy Design Pattern
typedef void (*Strategy)(int);

void strategyA(int data) {
    printf("Strategy A: %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data);
}

void context(Strategy strategy, int data) {
    strategy(data);
}

int main() {
    srand(time(0));

    Singleton* instance = getInstance();
    printf("Singleton Data: %d\n", instance->data);

    Strategy strategies[] = {strategyA, strategyB};
    int strategyIndex = rand() % 2;

    context(strategies[strategyIndex], instance->data);

    return 0;
}