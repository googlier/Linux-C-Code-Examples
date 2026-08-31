#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = 0;
        initialized = 1;
    }
    return &instance;
}

void setValue(Singleton* instance, int value) {
    instance->value = value;
}

int getValue(Singleton* instance) {
    return instance->value;
}

// Strategy Design Pattern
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

// Command Design Pattern
typedef struct {
    Strategy* strategy;
    int value;
} Command;

void executeCommand(Command* command) {
    command->strategy->execute(command->value);
}

int main() {
    Singleton* singleton = getInstance();
    setValue(singleton, 42);
    printf("Singleton Value: %d\n", getValue(singleton));

    Strategy* selectedStrategy = strategies[rand() % 2];
    Command command = {selectedStrategy, getValue(singleton)};
    executeCommand(&command);

    return 0;
}