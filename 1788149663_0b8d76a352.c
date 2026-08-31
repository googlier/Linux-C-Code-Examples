#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)();
} Strategy;

void executeAddition() {
    Singleton* instance = getInstance();
    printf("Addition Result: %d\n", instance->value + 10);
}

void executeSubtraction() {
    Singleton* instance = getInstance();
    printf("Subtraction Result: %d\n", instance->value - 10);
}

Strategy strategies[] = { {executeAddition}, {executeSubtraction} };
int strategyCount = sizeof(strategies) / sizeof(strategies[0]);

int main() {
    srand(time(NULL));
    int index = rand() % strategyCount;
    strategies[index].execute();
    return 0;
}