#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

void context(Strategy *strategy) {
    strategy->execute();
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);

    // Strategy Pattern Usage
    Strategy* strategies[2] = { {strategyA}, {strategyB} };
    int choice = rand() % 2;
    context(strategies[choice]);

    return 0;
}