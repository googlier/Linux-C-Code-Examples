#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Executing strategy A with data: %d\n", data);
}

void strategyB(int data) {
    printf("Executing strategy B with data: %d\n", data);
}

Strategy* createStrategy(int type) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    if (type == 1) {
        strategy->execute = strategyA;
    } else {
        strategy->execute = strategyB;
    }
    return strategy;
}

// Command Design Pattern
typedef struct {
    void (*action)(int);
    int data;
} Command;

void executeCommand(Command* cmd) {
    cmd->action(cmd->data);
}

int main() {
    srand(time(0));

    // Singleton usage
    Singleton* singletonInstance = getInstance();
    singletonInstance->data = 42;
    printf("Singleton data: %d\n", singletonInstance->data);

    // Strategy usage
    int strategyType = rand() % 2 + 1;
    Strategy* strategy = createStrategy(strategyType);
    strategy->execute(singletonInstance->data);

    // Command usage
    Command cmd;
    cmd.action = strategy->execute;
    cmd.data = singletonInstance->data;
    executeCommand(&cmd);

    free(strategy);
    return 0;
}