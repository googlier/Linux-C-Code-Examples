#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Command Design Pattern
typedef void (*CommandFunc)();

typedef struct {
    CommandFunc func;
} Command;

void executeCommand(Command *cmd) {
    if (cmd != NULL && cmd->func != NULL) {
        cmd->func();
    }
}

void printValue() {
    Singleton *singleton = getInstance();
    printf("Value: %d\n", singleton->value);
}

int main() {
    srand(time(NULL));

    Command cmd = {printValue};
    executeCommand(&cmd);

    return 0;
}