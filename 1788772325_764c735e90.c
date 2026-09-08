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
        srand(time(NULL));
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void printValue(int value) {
    printf("Value: %d\n", value);
}

void incrementValue(int value) {
    printf("Incremented Value: %d\n", value + 1);
}

Strategy strategies[] = { { printValue }, { incrementValue } };
int strategyCount = sizeof(strategies) / sizeof(strategies[0]);

int main() {
    Singleton* singleton = getInstance();
    int value = singleton->value;

    // Randomly select and execute a strategy
    int strategyIndex = rand() % strategyCount;
    Strategy* strategy = &strategies[strategyIndex];
    strategy->execute(value);

    return 0;
}