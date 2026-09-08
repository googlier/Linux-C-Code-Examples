#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data);
}

Strategy strategies[] = { {strategyA}, {strategyB} };

// Factory Design Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Factory factoryA = { strategyA };
Factory factoryB = { strategyB };

Strategy* createStrategyA(int data) {
    return (Strategy*)&factoryA;
}

Strategy* createStrategyB(int data) {
    return (Strategy*)&factoryB;
}

Strategy* (*factories[])(int) = { createStrategyA, createStrategyB };

// Composite Design Pattern
typedef struct Component {
    void (*operation)(int);
} Component;

void compositeOperation(int data) {
    printf("Composite: %d\n", data);
}

Component composite = { compositeOperation };

// Command Design Pattern
typedef struct Command {
    void (*execute)(int);
} Command;

void commandExecute(int data) {
    printf("Command: %d\n", data);
}

Command command = { commandExecute };

int main() {
    srand(time(NULL));
    int randomStrategy = rand() % 2;
    int randomData = rand() % 100;

    Singleton* singleton = getInstance();
    singleton->data = randomData;
    printf("Singleton Data: %d\n", singleton->data);

    Strategy* strategy = strategies[randomStrategy];
    strategy->execute(randomData);

    Factory* factory = (Factory*)factories[randomStrategy];
    Strategy* strategyInstance = factory->createStrategy(randomData);
    strategyInstance->execute(randomData);

    composite.operation(randomData);
    command.execute(randomData);

    return 0;
}