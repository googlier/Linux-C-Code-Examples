#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES) {
        instanceCount++;
        instance.value = rand() % 100;
    }
    return &instance;
}

// Strategy design pattern
typedef struct {
    void (*execute)(void);
} Strategy;

void strategyA(void) {
    printf("Executing Strategy A\n");
}

void strategyB(void) {
    printf("Executing Strategy B\n");
}

void setStrategy(Strategy* strategy, int choice) {
    if (choice == 1) {
        strategy->execute = strategyA;
    } else {
        strategy->execute = strategyB;
    }
}

int main() {
    srand(time(NULL));

    Strategy strategy;
    setStrategy(&strategy, rand() % 2 + 1);

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    strategy.execute();

    return 0;
}