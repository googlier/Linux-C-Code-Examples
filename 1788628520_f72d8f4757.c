#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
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

void commandSetExecute(Command* cmd, void (*func)(void)) {
    if (cmd != NULL) {
        cmd->execute = func;
    }
}

void commandA(void) {
    Singleton* instance = getInstance();
    printf("Command A: Data = %d\n", instance->data);
}

void commandB(void) {
    Singleton* instance = getInstance();
    printf("Command B: Data = %d\n", instance->data);
}

int main() {
    srand(time(0));

    Command cmdA, cmdB;
    commandSetExecute(&cmdA, commandA);
    commandSetExecute(&cmdB, commandB);

    commandExecute(&cmdA);
    commandExecute(&cmdB);

    commandExecute(&cmdA);
    commandExecute(&cmdB);

    return 0;
}