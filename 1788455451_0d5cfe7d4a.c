#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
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
typedef struct Command {
    void (*execute)(void);
} Command;

void commandExecute(Command* cmd) {
    if (cmd != NULL && cmd->execute != NULL) {
        cmd->execute();
    }
}

void printValue() {
    Singleton* instance = getInstance();
    printf("Value: %d\n", instance->value);
}

int main() {
    srand(time(NULL));
    Command cmd;
    cmd.execute = printValue;
    commandExecute(&cmd);
    return 0;
}