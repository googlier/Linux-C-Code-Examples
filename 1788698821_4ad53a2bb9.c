#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void StrategyA(int value) {
    printf("Executing Strategy A with value: %d\n", value);
}

void StrategyB(int value) {
    printf("Executing Strategy B with value: %d\n", value);
}

Strategy strategies[] = { {StrategyA}, {StrategyB} };

// Factory Design Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Factory factoryA = {StrategyA};
Factory factoryB = {StrategyB};

Strategy* createStrategy(int strategyType) {
    if (strategyType == 0) {
        return factoryA.createStrategy(0);
    } else {
        return factoryB.createStrategy(1);
    }
}

int main() {
    srand(time(NULL));

    Singleton *singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    int strategyType = rand() % 2;
    Strategy *strategy = createStrategy(strategyType);
    strategy->execute(singleton->value);

    return 0;
}