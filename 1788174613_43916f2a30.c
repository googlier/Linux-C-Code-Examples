#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int num) {
    printf("Strategy A: %d * 2 = %d\n", num, num * 2);
}

void strategyB(int num) {
    printf("Strategy B: %d + 5 = %d\n", num, num + 5);
}

// Factory Design Pattern
typedef struct {
    Strategy* (*createStrategy)();
} StrategyFactory;

StrategyFactory* getFactory(int type) {
    static StrategyFactory factoryA = {strategyA};
    static StrategyFactory factoryB = {strategyB};
    if (type == 1) return &factoryA;
    else return &factoryB;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    int num = singleton->value;
    int strategyType = rand() % 2 + 1;
    StrategyFactory* factory = getFactory(strategyType);
    Strategy* strategy = factory->createStrategy();
    strategy->execute(num);
    return 0;
}