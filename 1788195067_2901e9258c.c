#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 100
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_OBJECTS];
    static int index = 0;
    return &instance[index++];
}

// Factory Method Design Pattern
typedef struct {
    void (*create)();
} Creator;

void Creator_create(Creator* creator) {
    creator->create();
}

typedef struct {
    Creator creator;
    void (*specificMethod)();
} ConcreteCreator;

void ConcreteCreator_create(ConcreteCreator* creator) {
    creator->creator.create();
    printf("ConcreteCreator method called\n");
}

// Strategy Design Pattern
typedef struct {
    void (*execute)();
} Strategy;

void Strategy_execute(Strategy* strategy) {
    strategy->execute();
}

typedef struct {
    Strategy strategy;
    void (*specificMethod)();
} ConcreteStrategy;

void ConcreteStrategy_execute(ConcreteStrategy* strategy) {
    strategy->strategy.execute();
    printf("ConcreteStrategy method called\n");
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    singleton->data = 42;
    printf("Singleton data: %d\n", singleton->data);

    // Factory Method Pattern Usage
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    ConcreteCreator concreteCreator = {{ConcreteCreator_create}, NULL};
    creator->create = (void (*)(void))concreteCreator.creator.create;
    Creator_create(creator);
    free(creator);

    // Strategy Pattern Usage
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    ConcreteStrategy concreteStrategy = {{ConcreteStrategy_execute}, NULL};
    strategy->execute = (void (*)(void))concreteStrategy.strategy.execute;
    Strategy_execute(strategy);
    free(strategy);

    return 0;
}