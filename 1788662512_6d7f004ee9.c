#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void setValue(Singleton* s, int v) {
    s->value = v;
}

int getValue(Singleton* s) {
    return s->value;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int x) {
    printf("Strategy A: %d\n", x * x);
}

void strategyB(int x) {
    printf("Strategy B: %d\n", x + 10);
}

Strategy strategies[] = {strategyA, strategyB};

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    Singleton* singleton = getInstance();
    setValue(singleton, randomValue);

    int choice = rand() % 2;
    strategies[choice](getValue(singleton));

    return 0;
}