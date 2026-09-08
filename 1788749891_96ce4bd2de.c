#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Command Pattern
typedef struct Command {
    void (*execute)(void);
} Command;

void executeCommand(Command* cmd) {
    if (cmd) {
        cmd->execute();
    }
}

// Concrete Command
void concreteCommand() {
    Singleton* instance = getInstance();
    printf("Value from Singleton: %d\n", instance->value);
}

int main() {
    srand(time(0));
    Command cmd = {concreteCommand};
    executeCommand(&cmd);
    return 0;
}