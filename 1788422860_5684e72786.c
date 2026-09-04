#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

void freeInstance() {
    free(getInstance(0)->instance);
}

// Strategy Pattern
typedef struct Strategy {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

Strategy* getStrategy(char operation) {
    if (operation == '+') {
        static Strategy* addStrategy = (Strategy*)malloc(sizeof(Strategy));
        addStrategy->execute = add;
        return addStrategy;
    } else if (operation == '-') {
        static Strategy* subtractStrategy = (Strategy*)malloc(sizeof(Strategy));
        subtractStrategy->execute = subtract;
        return subtractStrategy;
    }
    return NULL;
}

void freeStrategy(Strategy* strategy) {
    free(strategy);
}

// Command Pattern
typedef struct Command {
    void (*execute)(int, int);
    int a;
    int b;
} Command;

void commandExecute(Command* cmd) {
    cmd->execute(cmd->a, cmd->b);
}

void setCommand(Command* cmd, int a, int b) {
    cmd->a = a;
    cmd->b = b;
}

void freeCommand(Command* cmd) {
    free(cmd);
}

int main() {
    srand(time(NULL));

    int a = rand() % 100;
    int b = rand() % 100;

    char operation = rand() % 2 ? '+' : '-';

    Singleton* singleton = getInstance(a + b);
    printf("Singleton Data: %d\n", singleton->data);

    Strategy* strategy = getStrategy(operation);
    int result = strategy->execute(a, b);
    printf("Result: %d\n", result);
    freeStrategy(strategy);

    Command* command = (Command*)malloc(sizeof(Command));
    setCommand(command, a, b);
    command->execute = strategy->execute;
    commandExecute(command);
    freeCommand(command);

    freeInstance();

    return 0;
}