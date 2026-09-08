#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

Strategy* getStrategy(int choice) {
    static Strategy strategies[2] = {{strategyA}, {strategyB}};
    return &strategies[choice % 2];
}

// Command Pattern
typedef struct Command {
    void (*action)(void);
} Command;

void executeCommand(Command* cmd) {
    if (cmd != NULL) {
        cmd->action();
    }
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Strategy Pattern Usage
    Strategy* strategy = getStrategy(rand() % 2);
    strategy->execute();

    // Command Pattern Usage
    Command cmd;
    cmd.action = strategy->execute;
    executeCommand(&cmd);

    return 0;
}