#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Pattern
typedef void (*Strategy)(int);

void strategyA(int data) {
    printf("Strategy A: %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data);
}

// Command Pattern
typedef struct {
    Strategy cmd;
    int data;
} Command;

void executeCommand(Command* cmd) {
    cmd->cmd(cmd->data);
}

int main() {
    srand(time(NULL));

    int choice = rand() % 2;

    Command cmd;
    cmd.data = rand() % 100;

    if (choice == 0) {
        cmd.cmd = strategyA;
    } else {
        cmd.cmd = strategyB;
    }

    executeCommand(&cmd);

    Singleton* instance = getInstance();
    instance->data = cmd.data;
    printf("Singleton Data: %d\n", instance->data);

    return 0;
}