#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*operation)();
} Strategy;

void operationA() {
    printf("Executing operation A\n");
}

void operationB() {
    printf("Executing operation B\n");
}

Strategy strategyA = {operationA};
Strategy strategyB = {operationB};

// Command Design Pattern
typedef struct {
    Strategy* strategy;
} Command;

void executeCommand(Command* command) {
    command->strategy->operation();
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singletonInstance = getInstance();
    singletonInstance->value = 42;
    printf("Singleton Value: %d\n", singletonInstance->value);

    // Strategy Pattern Usage
    Strategy* currentStrategy = rand() % 2 == 0 ? &strategyA : &strategyB;
    Command command = {currentStrategy};
    executeCommand(&command);

    return 0;
}