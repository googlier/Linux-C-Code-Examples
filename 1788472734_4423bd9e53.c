#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static int instance = 0;

int getInstance() {
    if (instance == 0) {
        instance = 1;
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int num) {
    printf("Strategy A executed with number: %d\n", num * num);
}

void strategyB(int num) {
    printf("Strategy B executed with number: %d\n", num + num);
}

Strategy strategies[] = { {strategyA}, {strategyB} };

void executeStrategy(Strategy strategy, int num) {
    strategy.execute(num);
}

// Factory Pattern
typedef struct Factory {
    Strategy (*createStrategy)(int);
} Factory;

Strategy createStrategyA(int num) {
    return (Strategy){strategyA};
}

Strategy createStrategyB(int num) {
    return (Strategy){strategyB};
}

Factory factoryA = {createStrategyA};
Factory factoryB = {createStrategyB};

Strategy getStrategy(Factory factory, int num) {
    return factory.createStrategy(num);
}

int main() {
    srand(time(0));
    int num = rand() % 10 + 1;
    int strategyType = rand() % 2;

    Factory factory = (strategyType == 0) ? factoryA : factoryB;
    Strategy strategy = getStrategy(factory, num);
    executeStrategy(strategy, num);

    return 0;
}