#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getSingletonInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*) malloc(sizeof(struct Singleton));
        instance->data = 0;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

Strategy strategyAdd = { add };
Strategy strategySubtract = { subtract };

// Command Design Pattern
typedef struct Command {
    void (*execute)();
} Command;

void executeStrategy(Strategy* strategy, int a, int b) {
    printf("Result: %d\n", strategy->execute(a, b));
}

// Factory Design Pattern
typedef struct Factory {
    struct Command* (*createCommand)(Strategy*);
} Factory;

struct Command* createCommandAdd(Strategy* strategy) {
    struct Command* cmd = (struct Command*) malloc(sizeof(struct Command));
    cmd->execute = (void (*)(void)) strategy->execute;
    return cmd;
}

Factory factoryAdd = { createCommandAdd };

int main() {
    srand(time(NULL));

    Strategy* strategy = (rand() % 2) ? &strategyAdd : &strategySubtract;
    Command* cmd = factoryAdd.createCommand(strategy);
    executeStrategy(strategy, 10, 5);

    free(cmd);
    return 0;
}