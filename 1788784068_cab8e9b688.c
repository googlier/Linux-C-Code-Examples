#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Command Design Pattern
typedef struct Command {
    void (*execute)(void);
} Command;

void executeSingletonValue(void) {
    Singleton *singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);
}

Command* createCommand(void (*executeFunction)(void)) {
    Command *command = (Command*)malloc(sizeof(Command));
    command->execute = executeFunction;
    return command;
}

void executeCommand(Command *command) {
    command->execute();
}

int main() {
    srand(time(0));

    Command *command = createCommand(executeSingletonValue);
    executeCommand(command);

    free(command);
    getInstance()->instance = NULL; // Cleanup

    return 0;
}