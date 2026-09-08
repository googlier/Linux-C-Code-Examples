#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }

    return &instance;
}

// Strategy Pattern Implementation
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Executing Strategy A with data: %d\n", data);
}

void strategyB(int data) {
    printf("Executing Strategy B with data: %d\n", data);
}

Strategy strategies[] = {
    {strategyA},
    {strategyB}
};

int getStrategyIndex() {
    return rand() % 2;
}

int main() {
    srand(time(NULL));

    Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    int strategyIndex = getStrategyIndex();
    Strategy currentStrategy = strategies[strategyIndex];

    currentStrategy.execute(singletonInstance->data);

    return 0;
}