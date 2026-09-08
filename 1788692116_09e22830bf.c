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
typedef void (*Strategy)(int);

void strategyA(int x) {
    printf("Strategy A: %d\n", x * 2);
}

void strategyB(int x) {
    printf("Strategy B: %d\n", x * 3);
}

void context(Strategy s, int x) {
    s(x);
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    Singleton* instance = getInstance();
    instance->data = rand() % 100;

    Strategy strategy;
    if (choice == 0) {
        strategy = strategyA;
    } else {
        strategy = strategyB;
    }

    context(strategy, instance->data);

    return 0;
}