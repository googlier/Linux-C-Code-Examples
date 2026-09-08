#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Command Pattern
typedef void (*Command)(int);

typedef struct CommandWrapper {
    Command cmd;
    int arg;
} CommandWrapper;

void executeCommand(CommandWrapper* wrapper) {
    wrapper->cmd(wrapper->arg);
}

// Strategy Pattern
typedef int (*Strategy)(int, int);

typedef struct StrategyContext {
    Strategy strategy;
} StrategyContext;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

void setStrategy(StrategyContext* context, Strategy strategy) {
    context->strategy = strategy;
}

int executeStrategy(StrategyContext* context, int a, int b) {
    return context->strategy(a, b);
}

int main() {
    srand(time(NULL));

    // Singleton Usage
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Command Pattern Usage
    CommandWrapper wrapper;
    wrapper.cmd = (Command)printf;
    wrapper.arg = 42;
    executeCommand(&wrapper);

    // Strategy Pattern Usage
    StrategyContext context;
    setStrategy(&context, add);
    int result = executeStrategy(&context, 10, 20);
    printf("Addition Result: %d\n", result);

    setStrategy(&context, subtract);
    result = executeStrategy(&context, 10, 20);
    printf("Subtraction Result: %d\n", result);

    return 0;
}