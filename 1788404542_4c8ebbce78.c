#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* strategy_execute(void* strategy);

typedef struct {
    void* (*execute)(void*);
} Strategy;

typedef struct {
    int data;
} ConcreteStrategyA;

typedef struct {
    int data;
} ConcreteStrategyB;

void* ConcreteStrategyA_execute(void* strategy) {
    ConcreteStrategyA* a = (ConcreteStrategyA*)strategy;
    a->data += 5;
    return strategy;
}

void* ConcreteStrategyB_execute(void* strategy) {
    ConcreteStrategyB* b = (ConcreteStrategyB*)strategy;
    b->data *= 2;
    return strategy;
}

Strategy* create_strategy(char type) {
    if (type == 'A') {
        Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = ConcreteStrategyA_execute;
        ConcreteStrategyA* a = (ConcreteStrategyA*)malloc(sizeof(ConcreteStrategyA));
        a->data = rand() % 10;
        strategy->execute(strategy);
        return strategy;
    } else if (type == 'B') {
        Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = ConcreteStrategyB_execute;
        ConcreteStrategyB* b = (ConcreteStrategyB*)malloc(sizeof(ConcreteStrategyB));
        b->data = rand() % 10;
        strategy->execute(strategy);
        return strategy;
    }
    return NULL;
}

void destroy_strategy(Strategy* strategy) {
    if (strategy) {
        free(strategy);
    }
}

int main() {
    srand(time(NULL));
    char strategy_type = (rand() % 2 == 0) ? 'A' : 'B';
    Strategy* strategy = create_strategy(strategy_type);
    strategy = (Strategy*)strategy_execute(strategy);
    printf("Strategy Type: %c\n", strategy_type);
    printf("Data: %d\n", ((strategy_type == 'A') ? ((ConcreteStrategyA*)strategy)->data : ((ConcreteStrategyB*)strategy)->data));
    destroy_strategy(strategy);
    return 0;
}

void* strategy_execute(void* strategy) {
    return ((Strategy*)strategy)->execute(strategy);
}