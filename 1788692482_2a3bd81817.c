#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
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

// Command Pattern
typedef struct Command {
    void (*execute)(void);
} Command;

void executeCommand(Command* cmd) {
    if (cmd != NULL && cmd->execute != NULL) {
        cmd->execute();
    }
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: Data doubled = %d\n", data * 2);
}

void strategyB(int data) {
    printf("Strategy B: Data squared = %d\n", data * data);
}

Strategy* getStrategy(char* strategyType) {
    if (strcmp(strategyType, "A") == 0) {
        return (Strategy*)strategyA;
    } else if (strcmp(strategyType, "B") == 0) {
        return (Strategy*)strategyB;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern
    Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    // Command Pattern
    Command cmd;
    cmd.execute = (void (*)(void))getInstance;
    executeCommand(&cmd);

    // Strategy Pattern
    char* strategyType = "A";
    Strategy* strategy = getStrategy(strategyType);
    if (strategy != NULL) {
        strategy(42);
    }

    return 0;
}