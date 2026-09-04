#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int *instance = NULL;

int getInstance() {
    if (instance == NULL) {
        instance = (int *)malloc(sizeof(int));
        *instance = rand();
    }
    return *instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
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

void setStrategy(Strategy *strategy, int (*func)(int, int)) {
    strategy->execute = func;
}

// Command Design Pattern
typedef struct Command {
    Strategy *strategy;
    int a;
    int b;
} Command;

void executeCommand(Command *command) {
    int result = command->strategy->execute(command->a, command->b);
    printf("Result: %d\n", result);
}

int main() {
    srand(time(NULL));

    Strategy addStrategy = {add};
    Strategy subtractStrategy = {subtract};

    Command addCommand = {&addStrategy, getInstance(), getInstance()};
    Command subtractCommand = {&subtractStrategy, getInstance(), getInstance()};

    executeCommand(&addCommand);
    executeCommand(&subtractCommand);

    freeInstance();

    return 0;
}