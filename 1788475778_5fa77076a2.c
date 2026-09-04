#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.instance = &instance;
        instance.value = rand();
        initialized = 1;
    }
    return instance.instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value);
}

Strategy strategies[] = { { strategyA }, { strategyB } };

void executeStrategy(Strategy *strategy, int value) {
    strategy->execute(value);
}

int main() {
    srand(time(0));

    Singleton *singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    int choice = rand() % 2;
    executeStrategy(&strategies[choice], singleton->value);

    return 0;
}