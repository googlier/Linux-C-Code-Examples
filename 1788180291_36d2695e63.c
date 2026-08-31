#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategyA(void) {
    printf("Executing Strategy A\n");
}

void strategyB(void) {
    printf("Executing Strategy B\n");
}

Strategy strategies[] = {strategyA, strategyB};

// Factory Design Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Strategy* createStrategyA(int data) {
    printf("Creating Strategy A with data: %d\n", data);
    return &strategies[0];
}

Strategy* createStrategyB(int data) {
    printf("Creating Strategy B with data: %d\n", data);
    return &strategies[1];
}

Factory factory = {createStrategyA};

// Command Design Pattern
typedef struct Command {
    void (*execute)(void);
} Command;

void commandExecute(Command* cmd) {
    if (cmd != NULL) {
        cmd->execute();
    }
}

int main() {
    srand(time(0));
    int data = rand() % 100;

    Singleton* singletonInstance = getInstance(data);
    printf("Singleton Data: %d\n", singletonInstance->data);

    Factory* factoryInstance = &factory;
    Strategy* strategy = factoryInstance->createStrategy(data);

    Command command = {strategy->execute};
    commandExecute(&command);

    return 0;
}