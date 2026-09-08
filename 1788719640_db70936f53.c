#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

Strategy strategies[] = { {strategyA}, {strategyB} };

// Command Design Pattern
typedef struct Command {
    Strategy strategy;
    void (*executeCommand)(void);
} Command;

void executeCommand(void) {
    getInstance()->data += 1;
    printf("Data: %d\n", getInstance()->data);
}

Command command = {strategies[rand() % 2], executeCommand};

int main() {
    srand(time(0));
    command.executeCommand();
    command.executeCommand();
    return 0;
}