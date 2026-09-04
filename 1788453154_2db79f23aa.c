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
typedef struct Command {
    void (*execute)();
} Command;

void command1() {
    printf("Executing command 1\n");
}

void command2() {
    printf("Executing command 2\n");
}

void executeCommand(Command* cmd) {
    if (cmd != NULL) {
        cmd->execute();
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Command commands[] = { {command1}, {command2} };
    int randomIndex = rand() % 2;
    executeCommand(&commands[randomIndex]);

    return 0;
}