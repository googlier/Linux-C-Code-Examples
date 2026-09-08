#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value);
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);

    // Strategy Pattern Usage
    Strategy strategies[] = { {strategyA}, {strategyB} };
    int choice = rand() % 2;
    strategies[choice].execute(instance->value);

    return 0;
}