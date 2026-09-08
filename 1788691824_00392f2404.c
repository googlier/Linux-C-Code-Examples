#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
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
typedef struct Command {
    void (*execute)();
} Command;

void printValue() {
    Singleton* instance = getInstance();
    printf("Value: %d\n", instance->value);
}

Command* createCommand() {
    Command* cmd = malloc(sizeof(Command));
    cmd->execute = printValue;
    return cmd;
}

int main() {
    srand(time(NULL));

    Command* cmd = createCommand();
    cmd->execute();

    free(cmd);

    return 0;
}