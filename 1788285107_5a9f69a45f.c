#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 0;
        instance->instance = instance;
    }
    return instance;
}

void setValue(Singleton* s, int val) {
    s->value = val;
}

int getValue(Singleton* s) {
    return s->value;
}

// Command Design Pattern
typedef struct Command {
    void (*execute)(void);
} Command;

void commandExecute(Command* cmd) {
    if (cmd != NULL && cmd->execute != NULL) {
        cmd->execute();
    }
}

// Concrete Command
void incrementValue() {
    Singleton* s = getInstance();
    setValue(s, getValue(s) + 1);
}

Command* createIncrementCommand() {
    Command* cmd = (Command*)malloc(sizeof(Command));
    cmd->execute = incrementValue;
    return cmd;
}

int main() {
    Command* cmd = createIncrementCommand();
    commandExecute(cmd);
    printf("Value: %d\n", getValue(getInstance()));
    free(cmd);
    return 0;
}