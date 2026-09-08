#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Command Design Pattern
typedef struct Command {
    void (*execute)(void);
} Command;

void action1(void) {
    Singleton* instance = getInstance();
    instance->data = 10;
    printf("Action 1 executed. Data: %d\n", instance->data);
}

void action2(void) {
    Singleton* instance = getInstance();
    instance->data = 20;
    printf("Action 2 executed. Data: %d\n", instance->data);
}

void executeCommand(Command* command) {
    command->execute();
}

int main() {
    srand(time(0));

    Command commands[] = { { action1 }, { action2 } };
    int numCommands = sizeof(commands) / sizeof(commands[0]);

    int randomIndex = rand() % numCommands;
    executeCommand(&commands[randomIndex]);

    return 0;
}