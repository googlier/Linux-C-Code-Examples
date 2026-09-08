#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern
typedef struct {
    int (*create)(void);
} Factory;

int createA(void) {
    return 1;
}

int createB(void) {
    return 2;
}

Factory factoryA = {createA};
Factory factoryB = {createB};

Factory* getFactory(int type) {
    switch (type) {
        case 1: return &factoryA;
        case 2: return &factoryB;
        default: return NULL;
    }
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(void);
} Strategy;

void strategyA(void) {
    printf("Executing strategy A\n");
}

void strategyB(void) {
    printf("Executing strategy B\n");
}

Strategy strategyAObj = {strategyA};
Strategy strategyBObj = {strategyB};

Strategy* getStrategy(int type) {
    switch (type) {
        case 1: return &strategyAObj;
        case 2: return &strategyBObj;
        default: return NULL;
    }
}

int main() {
    srand(time(NULL));
    int factoryType = rand() % 2 + 1;
    int strategyType = rand() % 2 + 1;

    Factory* factory = getFactory(factoryType);
    Strategy* strategy = getStrategy(strategyType);

    if (factory && strategy) {
        printf("Factory %d created\n", factory->create());
        strategy->execute();
    }

    return 0;
}