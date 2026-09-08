#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct Singleton {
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

// Command design pattern
typedef struct Command {
    void (*execute)(void);
} Command;

void executeCommand(Command* cmd) {
    cmd->execute();
}

void commandAction() {
    printf("Command executed\n");
}

// Strategy design pattern
typedef struct Strategy {
    void (*algorithm)(void);
} Strategy;

void algorithmA(void) {
    printf("Algorithm A\n");
}

void algorithmB(void) {
    printf("Algorithm B\n");
}

void context(Strategy* strategy) {
    strategy->algorithm();
}

int main() {
    srand(time(NULL));

    // Singleton
    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    // Command
    Command cmd;
    cmd.execute = commandAction;
    executeCommand(&cmd);

    // Strategy
    Strategy strategy;
    int choice = rand() % 2;
    if (choice == 0) {
        strategy.algorithm = algorithmA;
    } else {
        strategy.algorithm = algorithmB;
    }
    context(&strategy);

    return 0;
}