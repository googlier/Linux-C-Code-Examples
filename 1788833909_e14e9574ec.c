#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int *singletonInstance = NULL;

int* getInstance() {
    if (singletonInstance == NULL) {
        singletonInstance = (int*)malloc(sizeof(int));
        *singletonInstance = rand() % 100;
    }
    return singletonInstance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing strategy A\n");
}

void strategyB() {
    printf("Executing strategy B\n");
}

Strategy strategies[2] = {strategyA, strategyB};

// Factory Design Pattern
typedef Strategy* (*FactoryFunction)();

Strategy* createStrategy(int type) {
    if (type == 0) {
        return strategies[0];
    } else {
        return strategies[1];
    }
}

int main() {
    srand(time(NULL));

    int instance = *getInstance();
    printf("Singleton Instance Value: %d\n", instance);

    int strategyType = rand() % 2;
    Strategy* strategy = createStrategy(strategyType);
    strategy->execute();

    return 0;
}