#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
static int instance = 0;

int getInstance() {
    if (instance == 0) {
        instance = 1;
    }
    return instance;
}

// Factory Method Pattern Implementation
typedef struct {
    int (*create)();
} Factory;

Factory* createFactory() {
    Factory* f = (Factory*)malloc(sizeof(Factory));
    f->create = getInstance;
    return f;
}

// Strategy Pattern Implementation
typedef struct {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

Strategy* createStrategyA() {
    Strategy* s = (Strategy*)malloc(sizeof(Strategy));
    s->execute = strategyA;
    return s;
}

Strategy* createStrategyB() {
    Strategy* s = (Strategy*)malloc(sizeof(Strategy));
    s->execute = strategyB;
    return s;
}

int main() {
    srand(time(NULL));

    Factory* factory = createFactory();
    int instance = factory->create();

    Strategy* strategy;
    if (rand() % 2 == 0) {
        strategy = createStrategyA();
    } else {
        strategy = createStrategyB();
    }

    strategy->execute();

    free(strategy);
    free(factory);

    return 0;
}