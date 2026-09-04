#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instanceCount = 0;

    if (instanceCount < MAX_INSTANCE) {
        instance.value = rand() % 100;
        instanceCount++;
    }

    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value);
}

Strategy strategies[2] = {strategyA, strategyB};

// Command Pattern
typedef struct {
    Strategy* strategy;
    int value;
} Command;

void executeCommand(Command* command) {
    command->strategy->execute(command->value);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    int strategyIndex = rand() % 2;
    Command command = {strategies[strategyIndex], singleton->value};
    executeCommand(&command);

    return 0;
}