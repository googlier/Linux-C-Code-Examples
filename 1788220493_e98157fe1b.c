#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

// Factory Design Pattern
typedef struct {
    Strategy* (*createStrategy)();
} StrategyFactory;

Strategy* createStrategyA() {
    return (Strategy*)strategyA;
}

Strategy* createStrategyB() {
    return (Strategy*)strategyB;
}

StrategyFactory factoryA = { createStrategyA };
StrategyFactory factoryB = { createStrategyB };

// Command Design Pattern
typedef struct {
    void (*execute)();
} Command;

typedef struct {
    Command* command;
    void (*undo)();
} CommandWrapper;

void executeCommand(CommandWrapper* wrapper) {
    wrapper->command->execute();
}

void undoCommand(CommandWrapper* wrapper) {
    wrapper->undo();
}

// Observer Design Pattern
typedef struct {
    void (*update)(int);
} Observer;

typedef struct {
    Observer** observers;
    int count;
} Subject;

void addObserver(Subject* subject, Observer* observer) {
    subject->observers[subject->count++] = observer;
}

void notifyObservers(Subject* subject, int data) {
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i]->update(data);
    }
}

// Main
int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    StrategyFactory* factory = (rand() % 2 == 0) ? &factoryA : &factoryB;
    Strategy* strategy = factory->createStrategy();
    strategy->execute();

    CommandWrapper wrapper = { strategy, (void (*)(void))strategy };
    executeCommand(&wrapper);
    undoCommand(&wrapper);

    Observer observer = { (void (*)(int))printf };
    Subject subject = { (Observer**)(malloc(sizeof(Observer))), 0 };
    addObserver(&subject, &observer);
    notifyObservers(&subject, singleton->data);

    free(singleton);
    free(subject.observers);
    return 0;
}