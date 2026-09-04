#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int instance = 0;

int getInstance() {
    if (instance == 0) {
        instance = 1;
    }
    return instance;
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

// Factory Design Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(void);
} Factory;

Strategy* createStrategyA(void) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = strategyA;
    return strategy;
}

Strategy* createStrategyB(void) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = strategyB;
    return strategy;
}

Factory factoryA = { createStrategyA };
Factory factoryB = { createStrategyB };

// Command Design Pattern
typedef struct Command {
    void (*execute)(void);
} Command;

void executeCommand(Command* command) {
    command->execute();
}

// Chain of Responsibility Design Pattern
typedef struct Handler {
    void (*handle)(int);
    Handler* next;
} Handler;

void handleRequestA(int request) {
    if (request % 2 == 0) {
        printf("Handler A handling request: %d\n", request);
    } else {
        if (next != NULL) {
            next->handle(request);
        }
    }
}

void handleRequestB(int request) {
    if (request % 2 != 0) {
        printf("Handler B handling request: %d\n", request);
    } else {
        if (next != NULL) {
            next->handle(request);
        }
    }
}

Handler handlerA = { handleRequestA, NULL };
Handler handlerB = { handleRequestB, NULL };

int main() {
    srand(time(NULL));

    int request = rand() % 100;

    Handler* chain = &handlerA;
    handlerA.next = &handlerB;

    executeCommand((Command*)&factoryA.createStrategy());
    executeCommand((Command*)&factoryB.createStrategy());

    chain->handle(request);

    return 0;
}