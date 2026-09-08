#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Command Design Pattern
typedef struct {
    void (*execute)(void);
} Command;

void commandExecute(Command* cmd) {
    if (cmd != NULL) {
        cmd->execute();
    }
}

void commandExample() {
    printf("Executing command...\n");
}

int main() {
    srand(time(0));

    Command cmd;
    cmd.execute = commandExample;

    Singleton* singletonInstance = getInstance();
    printf("Singleton data: %d\n", singletonInstance->data);

    commandExecute(&cmd);

    return 0;
}