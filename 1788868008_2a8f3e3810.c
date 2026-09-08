#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern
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

// Strategy Pattern
typedef struct {
    void (*execute)(int*);
} Strategy;

void strategyA(int* data) {
    *data = *data * 2;
}

void strategyB(int* data) {
    *data = *data + 10;
}

// Factory Pattern
typedef struct {
    Strategy* (*createStrategy)(void);
} StrategyFactory;

Strategy* createStrategyA(void) {
    static Strategy strategy = {strategyA};
    return &strategy;
}

Strategy* createStrategyB(void) {
    static Strategy strategy = {strategyB};
    return &strategy;
}

StrategyFactory strategyFactory = {
    .createStrategy = createStrategyA
};

// Command Pattern
typedef struct {
    void (*execute)(int*);
    int* data;
} Command;

void executeStrategy(Command* command) {
    command->execute(command->data);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    int data = rand() % 100;
    printf("Initial Data: %d\n", data);

    Strategy* strategy = strategyFactory.createStrategy();
    Command command = {strategy->execute, &data};

    executeStrategy(&command);
    printf("After Strategy: %d\n", data);

    return 0;
}