#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Command Pattern
typedef struct Command {
    void (*execute)(void);
} Command;

void executeCommand(Command *command) {
    command->execute();
}

void printValue() {
    Singleton *instance = getInstance();
    printf("Value: %d\n", instance->value);
}

Command* createCommand() {
    Command *command = (Command*)malloc(sizeof(Command));
    command->execute = printValue;
    return command;
}

int main() {
    srand(time(NULL));
    Command *command = createCommand();
    executeCommand(command);
    free(command);
    return 0;
}