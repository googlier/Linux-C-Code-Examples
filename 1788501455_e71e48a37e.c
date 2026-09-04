#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef void (*Strategy)(int);

void strategyA(int value) {
    printf("Strategy A: %d * 2 = %d\n", value, value * 2);
}

void strategyB(int value) {
    printf("Strategy B: %d + 10 = %d\n", value, value + 10);
}

// Factory Design Pattern
typedef struct StrategyFactory {
    Strategy getStrategy(char* type);
} StrategyFactory;

StrategyFactory factory = {
    .getStrategy = (StrategyFactory_getStrategy_t)strategyA
};

Strategy getStrategy(char* type) {
    if (type[0] == 'B') {
        factory.getStrategy = strategyB;
    }
    return factory.getStrategy(type);
}

int main() {
    srand(time(NULL));
    struct Singleton* singleton = getInstance();
    int value = singleton->value;
    Strategy strategy = getStrategy("A");
    strategy(value);
    strategy = getStrategy("B");
    strategy(value);
    return 0;
}