#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 0;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void StrategyA(int value) {
    printf("Executing Strategy A with value: %d\n", value);
}

void StrategyB(int value) {
    printf("Executing Strategy B with value: %d\n", value);
}

Strategy strategies[] = { {StrategyA}, {StrategyB} };

// Command Pattern
typedef struct Command {
    Strategy* strategy;
    int value;
} Command;

void executeCommand(Command* cmd) {
    cmd->strategy->execute(cmd->value);
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;
    Command cmd;
    cmd.strategy = &strategies[choice];
    cmd.value = rand() % 100;
    executeCommand(&cmd);
    return 0;
}