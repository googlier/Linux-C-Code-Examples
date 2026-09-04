#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy design pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void add(int value) {
    getInstance()->value += value;
}

void subtract(int value) {
    getInstance()->value -= value;
}

void multiply(int value) {
    getInstance()->value *= value;
}

void divide(int value) {
    if (value != 0) {
        getInstance()->value /= value;
    }
}

void setStrategy(Strategy *strategy, int operation, int value) {
    switch (operation) {
        case 0: strategy->execute = add; break;
        case 1: strategy->execute = subtract; break;
        case 2: strategy->execute = multiply; break;
        case 3: strategy->execute = divide; break;
    }
    strategy->execute(value);
}

int main() {
    srand(time(NULL));

    int operation = rand() % 4;
    int value = rand() % 100;

    Strategy strategy;
    setStrategy(&strategy, operation, value);

    printf("Initial value: %d\n", getInstance()->value);
    strategy.execute(value);
    printf("Final value: %d\n", getInstance()->value);

    return 0;
}