#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(void);
} Strategy;

void strategy1() {
    printf("Executing Strategy 1\n");
}

void strategy2() {
    printf("Executing Strategy 2\n");
}

// Factory Design Pattern
typedef struct {
    Strategy* (*createStrategy)(void);
} StrategyFactory;

Strategy* createStrategy1() {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = strategy1;
    return strategy;
}

Strategy* createStrategy2() {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = strategy2;
    return strategy;
}

StrategyFactory factory = {createStrategy1, createStrategy2};

// Observer Design Pattern
typedef struct Observer {
    void (*update)(void*);
} Observer;

Observer* createObserver() {
    Observer* observer = (Observer*)malloc(sizeof(Observer));
    return observer;
}

void addObserver(Observer* observer, void (*update)(void*)) {
    observer->update = update;
}

void notifyObservers() {
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);
}

// Command Design Pattern
typedef struct Command {
    void (*execute)(void);
} Command;

void commandExecute(void (*execute)(void)) {
    execute();
}

int main() {
    srand(time(0));

    Strategy* strategy = factory.createStrategy();
    addObserver(createObserver(), notifyObservers);

    commandExecute(strategy->execute);

    return 0;
}