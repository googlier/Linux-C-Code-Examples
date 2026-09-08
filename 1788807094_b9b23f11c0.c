#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100; // Initialize with a random number
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(void);
} Strategy;

void strategyA() {
    printf("Executing strategy A\n");
}

void strategyB() {
    printf("Executing strategy B\n");
}

Strategy strategies[2] = { {strategyA}, {strategyB} };

// Command Design Pattern
typedef struct {
    Strategy strategy;
    void (*execute)(void);
} Command;

void commandExecute(Command* cmd) {
    cmd->execute();
}

int main() {
    srand(time(NULL));

    // Singleton Usage
    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    // Strategy Usage
    int strategyIndex = rand() % 2;
    strategies[strategyIndex].execute();

    // Command Usage
    Command cmd = { strategies[strategyIndex], strategies[strategyIndex].execute };
    commandExecute(&cmd);

    return 0;
}