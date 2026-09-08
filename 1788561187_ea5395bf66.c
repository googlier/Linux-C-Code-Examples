#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstTime = 1;
    if(firstTime) {
        instance.data = rand() % 100;
        firstTime = 0;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*operation)();
} Strategy;

void operationA() {
    printf("Operation A\n");
}

void operationB() {
    printf("Operation B\n");
}

Strategy strategyA = { operationA };
Strategy strategyB = { operationB };

// Factory Design Pattern
typedef struct {
    Strategy* (*createStrategy)(int);
} StrategyFactory;

Strategy* createStrategyA(int param) {
    return &strategyA;
}

Strategy* createStrategyB(int param) {
    return &strategyB;
}

StrategyFactory factoryA = { createStrategyA };
StrategyFactory factoryB = { createStrategyB };

// Command Design Pattern
typedef struct {
    Strategy* strategy;
} Command;

void executeCommand(Command* command) {
    command->strategy->operation();
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    StrategyFactory* factory;
    int choice = rand() % 2;
    if(choice == 0) {
        factory = &factoryA;
    } else {
        factory = &factoryB;
    }

    Strategy* strategy = factory->createStrategy(choice);
    Command command = { strategy };

    executeCommand(&command);

    return 0;
}