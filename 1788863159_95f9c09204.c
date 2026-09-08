#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int instanceCount = 0;
    if (instance == NULL && instanceCount < MAX_INSTANCE) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instanceCount++;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

int strategyA(int x) {
    return x * x;
}

int strategyB(int x) {
    return x + x;
}

Strategy strategies[] = {strategyA, strategyB};
int strategyCount = sizeof(strategies) / sizeof(strategies[0]);

// Command Design Pattern
typedef struct Command {
    Strategy* strategy;
    int operand;
    int (*execute)(Command*);
} Command;

int commandExecute(Command* cmd) {
    return cmd->strategy->execute(cmd->operand);
}

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    int result = commandExecute((Command){.strategy = &strategies[rand() % strategyCount], .operand = singleton->value, .execute = commandExecute});
    printf("Result: %d\n", result);
    free(singleton);
    return 0;
}