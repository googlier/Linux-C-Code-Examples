#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCES];
    static int instanceCount = 0;

    if (instanceCount < MAX_INSTANCES) {
        instance[instanceCount].data = rand() % 100;
        instanceCount++;
    }

    return &instance[0];
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: %d\n", data * 2);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data + 50);
}

Strategy strategies[] = { {strategyA}, {strategyB} };

// Factory Design Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Strategy* createStrategyA(int data) {
    return &strategies[0];
}

Strategy* createStrategyB(int data) {
    return &strategies[1];
}

Factory factories[] = { {createStrategyA}, {createStrategyB} };

// Command Design Pattern
typedef struct Command {
    void (*execute)(Strategy*);
} Command;

void executeStrategy(Strategy* strategy) {
    strategy->execute(getInstance()->data);
}

Command commands[] = { {executeStrategy}, {executeStrategy} };

int main() {
    srand(time(NULL));

    Factory* factory = factories[rand() % 2];
    Command* command = commands[rand() % 2];

    Strategy* strategy = factory(rand() % 100);
    command->execute(strategy);

    return 0;
}