#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int created = 0;
    if (!created) {
        instance.data = rand() % 100;
        instance.instance = &instance;
        created = 1;
    }
    return instance.instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategyA(void) {
    printf("Executing strategy A\n");
}

void strategyB(void) {
    printf("Executing strategy B\n");
}

Strategy strategies[] = { {strategyA}, {strategyB} };

// Command Design Pattern
typedef struct Command {
    Strategy *strategy;
} Command;

void executeCommand(Command *command) {
    command->strategy->execute();
}

int main() {
    srand(time(0));

    Singleton *singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    int choice = rand() % 2;
    Command command;
    command.strategy = &strategies[choice];
    executeCommand(&command);

    return 0;
}