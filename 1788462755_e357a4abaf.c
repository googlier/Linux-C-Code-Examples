#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int, int);
} Strategy;

void add(int a, int b) {
    printf("Result: %d\n", a + b);
}

void subtract(int a, int b) {
    printf("Result: %d\n", a - b);
}

void setStrategy(Strategy* strategy, void (*func)(int, int)) {
    strategy->execute = func;
}

int main() {
    srand(time(0));
    int a = rand() % 100;
    int b = rand() % 100;
    Strategy strategy;
    if (rand() % 2 == 0) {
        setStrategy(&strategy, add);
    } else {
        setStrategy(&strategy, subtract);
    }
    strategy.execute(a, b);
    Singleton* instance = getInstance();
    instance->value = a;
    printf("Singleton Value: %d\n", instance->value);
    return 0;
}