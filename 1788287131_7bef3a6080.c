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

// Factory Pattern
typedef struct {
    int type;
    void (*execute)(void);
} Command;

void commandA(void) {
    printf("Executing command A\n");
}

void commandB(void) {
    printf("Executing command B\n");
}

Command* createCommand(int type) {
    Command* cmd = (Command*)malloc(sizeof(Command));
    cmd->type = type;
    if (type == 1) {
        cmd->execute = commandA;
    } else if (type == 2) {
        cmd->execute = commandB;
    }
    return cmd;
}

void freeCommand(Command* cmd) {
    free(cmd);
}

// Strategy Pattern
typedef struct {
    void (*operation)(void);
} Strategy;

void operationA(void) {
    printf("Performing operation A\n");
}

void operationB(void) {
    printf("Performing operation B\n");
}

Strategy strategyA = {operationA};
Strategy strategyB = {operationB};

// Main Function
int main() {
    srand(time(NULL));
    int type = rand() % 2 + 1; // Randomly select command A or B

    Command* cmd = createCommand(type);
    Singleton* instance = getInstance();
    instance->data = type;

    if (type == 1) {
        printf("Command: A\n");
        cmd->execute();
        printf("Data: %d\n", instance->data);
    } else if (type == 2) {
        printf("Command: B\n");
        cmd->execute();
        printf("Data: %d\n", instance->data);
    }

    freeCommand(cmd);
    return 0;
}