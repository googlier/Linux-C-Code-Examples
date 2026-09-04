#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Command Design Pattern
typedef struct {
    void (*execute)();
} Command;

void printValue() {
    Singleton* instance = getInstance();
    printf("Value: %d\n", instance->value);
}

Command* createCommand() {
    Command* cmd = (Command*)malloc(sizeof(Command));
    cmd->execute = printValue;
    return cmd;
}

void executeCommand(Command* cmd) {
    if (cmd != NULL) {
        cmd->execute();
    }
}

int main() {
    srand(time(0));
    Command* cmd = createCommand();
    executeCommand(cmd);
    free(cmd);
    return 0;
}