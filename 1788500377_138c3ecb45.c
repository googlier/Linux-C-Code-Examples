#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Interface
typedef struct Strategy {
    void (*execute)();
} Strategy;

// Concrete Strategy 1
typedef struct ConcreteStrategyA {
    Strategy strategy;
    int data;
    ConcreteStrategyA(int d) : data(d) {}
    void execute() {
        printf("Executing strategy A with data: %d\n", data);
    }
} ConcreteStrategyA;

// Concrete Strategy 2
typedef struct ConcreteStrategyB {
    Strategy strategy;
    int data;
    ConcreteStrategyB(int d) : data(d) {}
    void execute() {
        printf("Executing strategy B with data: %d\n", data);
    }
} ConcreteStrategyB;

// Context
typedef struct Context {
    Strategy* strategy;
    Context(Strategy* s) : strategy(s) {}
    void setStrategy(Strategy* s) {
        strategy = s;
    }
    void executeStrategy() {
        strategy->execute();
    }
} Context;

// Factory to create strategies
Strategy* strategyFactory(int type, int data) {
    if (type == 1) {
        return (Strategy*)malloc(sizeof(ConcreteStrategyA));
        ((ConcreteStrategyA*)strategyFactory(1, data))->data = data;
    } else if (type == 2) {
        return (Strategy*)malloc(sizeof(ConcreteStrategyB));
        ((ConcreteStrategyB*)strategyFactory(2, data))->data = data;
    }
    return NULL;
}

int main() {
    srand(time(0));
    int type = rand() % 2 + 1;
    int data = rand() % 100;
    Strategy* strategy = strategyFactory(type, data);
    Context context(strategy);
    context.executeStrategy();
    free(strategy);
    return 0;
}