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
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: %d\n", data * data);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data * 2);
}

Strategy strategies[2] = {
    {strategyA},
    {strategyB}
};

// Command Design Pattern
typedef struct Command {
    Strategy* strategy;
    int data;
} Command;

void executeCommand(Command* command) {
    command->strategy->execute(command->data);
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    int data = singleton->data;

    Strategy* strategy = strategies[rand() % 2];
    Command command = {strategy, data};
    executeCommand(&command);

    return 0;
}