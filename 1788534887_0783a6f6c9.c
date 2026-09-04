#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 0;
    }
    return instance;
}

// Strategy Design Pattern
typedef void (*Strategy)(int);

void strategyA(int x) {
    printf("Strategy A: %d\n", x);
}

void strategyB(int x) {
    printf("Strategy B: %d\n", x * 2);
}

void strategyC(int x) {
    printf("Strategy C: %d\n", x * x);
}

void context(int x, Strategy s) {
    s(x);
}

int main() {
    srand(time(NULL));
    int choice = rand() % 3;

    Singleton* singleton = getInstance();
    singleton->value = rand() % 100;

    Strategy strategies[3] = {strategyA, strategyB, strategyC};
    context(singleton->value, strategies[choice]);

    return 0;
}