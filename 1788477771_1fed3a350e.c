#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand();
        initialized = 1;
    }
    return &instance;
}

// Command Design Pattern
typedef struct {
    void (*execute)();
} Command;

void commandExecute() {
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);
}

Command* createCommand() {
    Command* cmd = (Command*)malloc(sizeof(Command));
    cmd->execute = commandExecute;
    return cmd;
}

void executeCommand(Command* cmd) {
    if (cmd) {
        cmd->execute();
        free(cmd);
    }
}

int main() {
    srand(time(NULL));
    Command* cmd = createCommand();
    executeCommand(cmd);
    return 0;
}