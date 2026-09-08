#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Command Pattern
typedef struct Command {
    void (*execute)(void);
} Command;

void executeCommand(Command* cmd) {
    cmd->execute();
}

// Command Implementation
void commandExecute(void) {
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);
}

int main() {
    srand(time(NULL));

    Command cmd;
    cmd.execute = commandExecute;

    executeCommand(&cmd);

    return 0;
}