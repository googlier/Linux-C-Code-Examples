#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0};
    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int num) {
    printf("Strategy A: %d\n", num * 2);
}

void strategyB(int num) {
    printf("Strategy B: %d\n", num * 3);
}

void strategyC(int num) {
    printf("Strategy C: %d\n", num * 4);
}

int main() {
    Strategy strategies[] = {strategyA, strategyB, strategyC};
    int num = rand() % 100;

    Singleton* instance = getInstance();
    instance->value = num;

    int choice = rand() % 3;
    strategies[choice](instance->value);

    return 0;
}