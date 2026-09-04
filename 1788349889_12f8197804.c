#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Command Design Pattern
typedef struct Command {
    void (*execute)();
} Command;

void executeCommand(Command* cmd) {
    if (cmd != NULL && cmd->execute != NULL) {
        cmd->execute();
    }
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*operation)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

Strategy getStrategy(char op) {
    Strategy strategy;
    if (op == '+') {
        strategy.operation = add;
    } else if (op == '-') {
        strategy.operation = subtract;
    } else {
        strategy.operation = NULL;
    }
    return strategy;
}

int main() {
    srand(time(0));
    int data = rand() % 100;
    Singleton* singleton = getInstance(data);
    printf("Singleton data: %d\n", singleton->data);

    Command* cmd = (Command*) malloc(sizeof(Command));
    cmd->execute = (void (*)()) printf;
    executeCommand(cmd);

    Strategy strategy = getStrategy('+');
    if (strategy.operation != NULL) {
        printf("Operation result: %d\n", strategy.operation(10, 5));
    }

    return 0;
}