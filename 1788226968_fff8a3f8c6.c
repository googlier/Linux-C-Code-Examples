#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int created = 0;
    if (!created) {
        instance.data = rand() % 100;
        created = 1;
    }
    return &instance;
}

// Command Pattern
typedef struct Command {
    void (*execute)(void);
} Command;

void executeInstance() {
    Singleton* instance = getInstance();
    printf("Singleton Data: %d\n", instance->data);
}

Command* createCommand() {
    Command* cmd = (Command*)malloc(sizeof(Command));
    cmd->execute = executeInstance;
    return cmd;
}

void executeCommand(Command* cmd) {
    if (cmd != NULL) {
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